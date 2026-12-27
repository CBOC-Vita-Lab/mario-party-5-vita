// HD texture packs for Melee HD, converted on the console (see vgx_hdtex.h for the switches and the pack layout).
//
// A player drops a Dolphin-format HD texture pack (the PNGs of Dolphin's Load/Textures/GALE01 folder, named tex1_<w>x<h>[_m]_<hash>[_<palette hash>]_<fmt>.png)
// into ux0:data/melee-hd/textures/. At start-up the folder is listed (names only, nothing is opened). When the texture cache uploads a guest
// texture whose size and format occur in the list, its texels are hashed the way Dolphin hashes them (XXH64 of the level-0 bytes as the GameCube holds
// them, seed 0; the palette likewise) and looked up. On a hit:
//   * the first time, a background worker (lowest priority, never the game's or the renderer's thread) decodes the PNG, brings it to a power of two (capped by
//     GXV_HDTEX_MAXDIM), builds the whole mip chain, compresses it to DXT1/DXT5 and writes the result into the card cache (ux0:data/melee-hd/hdtexcache).
//     Until it is done the game's own texture is used; when it is, the texture cache is told (TexReplaceReadyFn) and uploads the HD one at the texture's
//     next use. Nothing here ever waits for the worker, the card or the decoder on the renderer's thread.
//   * the next runs find the converted result in the card cache (checked against the source file's size and time) and only read it.
// Without a pack folder none of this exists: Install() returns after one directory check, no hook is installed, no thread started, no hash taken.
//
// Robustness: a missing, unreadable, damaged, unsupported or too large file is logged once and then ignored (the game's texture stays); a file that changes on the
// card is converted again; the converted textures held in memory (GXV_HDTEX_RAM) and alive on the GPU (GXV_HDTEX_BUDGET) are bounded; past the GPU budget
// the game's own texture is used. A source larger than GXV_HDTEX_SRCMAX megapixels (a 4x / 8x Dolphin pack) is reduced by a whole factor while it is
// decoded (DecodePngFit: a box filter fed row by row, never the whole picture in memory) and then treated as any other.
#include "port/vita_fastclock.h" // (port::SteadyNow)
#include "vgx_hdtex.h"
#include "vgx_hdtex_img.h"
#include "vgx_hdtex_names.h"
#include "vgx_state.h"
#include "vgx_texcomp.h"
#include "vgx_texdecode.h"

#define XXH_INLINE_ALL
#include <xxhash.h>

#ifndef __vita__
#include <pthread.h>
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#ifndef __vita__
#include <condition_variable>
#endif
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_set>
#include <vector>

#ifdef __vita__
#include <psp2/io/dirent.h>
#include <psp2/io/fcntl.h>
#include <psp2/io/stat.h>
#include <psp2/kernel/threadmgr.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

extern "C" void port_log_summary(const char* fmt, ...) __attribute__((weak, format(printf, 1, 2))); // the basic log, when the platform layer has one
extern "C" void melee_vita_log_boot(const char* fmt, ...) __attribute__((weak, format(printf, 1, 2))); // (the boot level, kept in release builds)
extern "C" int port_vita_thread_class(int cls) __attribute__((weak));

namespace vgx::hdtex {

namespace {

constexpr uint8_t kDxt1 = 1, kDxt5 = 3;
enum : uint8_t { kNew = 0, kQueued, kReady, kDisk, kFailed }; // a record's state

struct Rec {
    uint64_t hash, tlut;   // Dolphin's XXH64 of the level-0 texels and of the palette (0 without)
    uint32_t path;         // into g_paths, relative to the root
    uint16_t w, h;         // the original texture's size
    uint8_t fmt;           // its GX format (the number in the name)
    uint8_t mips;          // the name carries _m (the sampler had a mip filter)
    uint8_t wild;          // 0 exact, 1 palette wildcard (_$_ after the texture hash), 2 texture wildcard (_$_ in place of it)
};
struct Blob {
    uint16_t w = 0, h = 0;
    uint8_t format = kDxt1, levels = 0;
    img::Buf data; // all levels, level 0 first, down to 1x1
};

void (*g_log)(const char*, ...) = nullptr;
int g_mode = 0;          // 0 off, 1 replace, 2 dry run (look up, log, upload the originals)
bool g_names = false;    // GXV_HDTEX_NAMES: log the pack name of every texture the game uploads
bool g_sync = false;     // GXV_HDTEX_SYNC (host tests): conversions run in the asking thread, so that a run is the same every time
std::string& g_root = *new std::string;
std::string& g_cache = *new std::string;
// (The shared state below is never destroyed: the worker may still be asleep on it when the process exits, and a condition variable destroyed under a
// waiter hangs the exit.)
std::vector<Rec>& g_recs = *new std::vector<Rec>; // sorted by Less()
std::vector<char>& g_paths = *new std::vector<char>;
std::vector<uint64_t>& g_shapes = *new std::vector<uint64_t>; // sorted ShapeKey()s: the filter in front of the hash
std::atomic<uint8_t>* g_state = nullptr;
std::vector<std::shared_ptr<Blob>>& g_blob = *new std::vector<std::shared_ptr<Blob>>; // (g_mtx)
std::vector<uint64_t>& g_stamp = *new std::vector<uint64_t>;             // (g_mtx) use counter of a held blob
std::vector<uint8_t>& g_cacheOk = *new std::vector<uint8_t>;            // (g_mtx) a valid cache file exists
std::vector<uint32_t>& g_heldList = *new std::vector<uint32_t>;          // (g_mtx) records whose blob is in memory
uint64_t g_heldBytes = 0, g_clock = 0;     // (g_mtx)
#ifdef __vita__
struct FastMtx {
    alignas(8) SceKernelLwMutexWork work{};
    bool ready = false;
    FastMtx() { ready = sceKernelCreateLwMutex(&work, "vgx_hdtex", 0, 0, nullptr) >= 0; }
    void lock() { if (ready) sceKernelLockLwMutex(&work, 1, nullptr); }
    void unlock() { if (ready) sceKernelUnlockLwMutex(&work, 1); }
};
using LockMtx = FastMtx;
FastMtx& g_mtx = *new FastMtx;
SceUID g_sema = -1;
SceUID g_workerTid = -1;
#else
using LockMtx = std::mutex;
std::mutex& g_mtx = *new std::mutex;
std::condition_variable& g_cv = *new std::condition_variable;
#endif
std::deque<uint32_t>& g_queue = *new std::deque<uint32_t>; // (g_mtx)
bool g_busy = false;          // (g_mtx) the worker is converting
bool g_threadStarted = false;
uint64_t g_budget = 48ull << 20, g_ramBudget = 32ull << 20, g_maxPixels = 4000000;
uint64_t g_maxStreamPixels = 8192ull * 8192ull; // (GXV_HDTEX_SRCFIT) larger sources than g_maxPixels up to this are reduced while decoded
constexpr uint64_t kMaxFileBytes = 32ull << 20; // a PNG (or a _mipN level) larger than this is not read (a 8192 x 8192 RGBA8 picture compresses well below it)
uint32_t g_maxDim = 2048;
uint8_t g_mipFilter = FILT_LIN_MIP_NEAR;
long g_logLeft = 64;
std::atomic<uint64_t> g_hashed{0}, g_hits{0}, g_refused{0}, g_bytesRead{0}, g_lookupNs{0}, g_peakLive{0};
std::atomic<uint64_t> g_converted{0}, g_fromCache{0}, g_failed{0}, g_convertNs{0}, g_convertMaxNs{0}, g_cacheWrites{0}, g_pendingNow{0}, g_pendingMax{0};
// why files were refused (g_failed is their sum): too large (pixels or bytes), damaged or unsupported, unreadable or out of memory; and the
// sources larger than GXV_HDTEX_SRCMAX that were reduced while decoded instead of refused
std::atomic<uint64_t> g_rejBig{0}, g_rejBad{0}, g_rejIo{0}, g_downscaled{0};
enum Why : uint8_t { kWhyIo = 0, kWhyBig, kWhyBad };

inline uint64_t ShapeKey(uint32_t fmt, uint32_t w, uint32_t h) { return (static_cast<uint64_t>(fmt) << 32) | (w << 16) | h; }
inline uint64_t NowNs() {
    return static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow().time_since_epoch()).count());
}
inline bool Less(const Rec& a, const Rec& b) {
    if (a.wild != b.wild) return a.wild < b.wild;
    if (a.hash != b.hash) return a.hash < b.hash;
    if (a.tlut != b.tlut) return a.tlut < b.tlut;
    if (a.fmt != b.fmt) return a.fmt < b.fmt;
    if (a.w != b.w) return a.w < b.w;
    if (a.h != b.h) return a.h < b.h;
    return a.mips < b.mips;
}
inline bool SameKey(const Rec& a, const Rec& b) { return a.wild == b.wild && a.hash == b.hash && a.tlut == b.tlut && a.fmt == b.fmt && a.w == b.w && a.h == b.h && a.mips == b.mips; }
inline const char* PathOf(const Rec& r) { return &g_paths[r.path]; }

// A log line: the platform's log file when the host gave a logger, else the basic log, else stderr.
void Basic(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void Basic(const char* fmt, ...) {
    char buf[600];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (g_log) g_log("%s", buf);
    else if (port_log_summary) port_log_summary("%s", buf);
    else std::fprintf(stderr, "%s\n", buf);
}

// A line a player's log must keep (the pack's summary, refused files): the boot level where the platform has one (it is written in release
// builds too), else as Basic().
void Boot(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
void Boot(const char* fmt, ...) {
    char buf[600];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    if (melee_vita_log_boot) melee_vita_log_boot("%s", buf);
    else Basic("%s", buf);
}

// ------------------------------------------------------------------------------------------------------------------ streaming PNG downscale (DecodePngFit)
namespace pngfit {

inline uint32_t Be32(const uint8_t* p) { return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) | (static_cast<uint32_t>(p[2]) << 8) | p[3]; }

struct IdatSrc {
    const uint8_t* d;
    size_t n;
    size_t next;
    bool Next(const uint8_t*& p, const uint8_t*& end) {
        while (next + 12 <= n) {
            const uint32_t len = Be32(d + next);
            if (len > n - next - 12) { next = n; return false; }
            const uint8_t* t = d + next + 4;
            const size_t body = next + 8;
            next = body + static_cast<size_t>(len) + 4;
            if (!std::memcmp(t, "IEND", 4)) { next = n; return false; }
            if (!std::memcmp(t, "IDAT", 4) && len) { p = d + body; end = p + len; return true; }
        }
        return false;
    }
};

constexpr int kFast = 10;
struct Huff {
    uint16_t fast[1 << kFast];
    uint16_t count[16];
    uint16_t sym[320];
};

struct Bits {
    const uint8_t* p;
    const uint8_t* end;
    IdatSrc* src = nullptr;
    uint64_t buf = 0;
    int cnt = 0;
    bool err = false;
    bool More() { return src && src->Next(p, end); }
    void Refill() {
        while (cnt <= 56) {
            if (p == end) { if (!More()) break; continue; }
            buf |= static_cast<uint64_t>(*p++) << cnt;
            cnt += 8;
        }
    }
    void Drop(int n) {
        if (n > cnt) { err = true; buf = 0; cnt = 0; return; }
        buf >>= n;
        cnt -= n;
    }
    uint32_t Get(int n) {
        Refill();
        const uint32_t v = static_cast<uint32_t>(buf & ((1ull << n) - 1));
        Drop(n);
        return v;
    }
};

bool Build(Huff& h, const uint8_t* lens, int n) {
    std::memset(&h, 0, sizeof h);
    for (int i = 0; i < n; ++i) ++h.count[lens[i]];
    h.count[0] = 0;
    int left = 1;
    for (int len = 1; len <= 15; ++len) {
        left <<= 1;
        left -= h.count[len];
        if (left < 0) return false;
    }
    uint16_t offs[16];
    offs[1] = 0;
    for (int len = 1; len < 15; ++len) offs[len + 1] = static_cast<uint16_t>(offs[len] + h.count[len]);
    for (int i = 0; i < n; ++i)
        if (lens[i]) h.sym[offs[lens[i]]++] = static_cast<uint16_t>(i);
    uint32_t next[16] = {};
    uint32_t code = 0;
    for (int len = 1; len <= 15; ++len) {
        code = (code + (len > 1 ? h.count[len - 1] : 0u)) << 1;
        next[len] = code;
    }
    int idx = 0;
    for (int len = 1; len <= 15; ++len) {
        for (int k = 0; k < h.count[len]; ++k, ++idx) {
            const uint32_t c = next[len]++;
            if (len > kFast) continue;
            uint32_t rev = 0;
            for (int b = 0; b < len; ++b) rev |= ((c >> b) & 1u) << (len - 1 - b);
            for (uint32_t r = rev; r < (1u << kFast); r += 1u << len) h.fast[r] = static_cast<uint16_t>((len << 9) | h.sym[idx]);
        }
    }
    return true;
}

inline int Decode(Bits& br, const Huff& h) {
    br.Refill();
    const uint16_t e = h.fast[br.buf & ((1u << kFast) - 1)];
    if (e) {
        br.Drop(e >> 9);
        return e & 511;
    }
    uint64_t b = br.buf;
    int code = 0, first = 0, index = 0;
    for (int len = 1; len <= 15; ++len) {
        code |= static_cast<int>(b & 1);
        b >>= 1;
        const int count = h.count[len];
        if (code - count < first) {
            br.Drop(len);
            return h.sym[index + (code - first)];
        }
        index += count;
        first += count;
        first <<= 1;
        code <<= 1;
    }
    return -1;
}

const uint16_t kLenBase[29] = {3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258};
const uint8_t kLenExtra[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
const uint16_t kDistBase[30] = {1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
const uint8_t kDistExtra[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

template <class Out> bool InflateBlock(Bits& br, const Huff& lit, const Huff& dist, Out& out) {
    for (;;) {
        const int s = Decode(br, lit);
        if (s < 0 || br.err) return false;
        if (s < 256) {
            if (!out.Lit(static_cast<uint8_t>(s))) return false;
        } else if (s == 256) {
            return true;
        } else {
            const int li = s - 257;
            if (li >= 29) return false;
            const uint32_t len = kLenBase[li] + br.Get(kLenExtra[li]);
            const int ds = Decode(br, dist);
            if (ds < 0 || ds >= 30 || br.err) return false;
            const uint32_t d = kDistBase[ds] + br.Get(kDistExtra[ds]);
            if (br.err || !out.Copy(d, len)) return false;
        }
    }
}

template <class Out> bool InflateT(Bits& br, Out& out) {
    static const uint8_t kOrder[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    Huff* lit = static_cast<Huff*>(std::malloc(sizeof(Huff) * 2));
    if (!lit) return false;
    Huff* dist = lit + 1;
    bool ok = false;
    for (;;) {
        const uint32_t fin = br.Get(1), type = br.Get(2);
        if (br.err) break;
        if (type == 0) {
            br.Drop(br.cnt & 7);
            const uint32_t len = br.Get(16), nlen = br.Get(16);
            if (br.err || (len ^ 0xFFFFu) != nlen) break;
            uint32_t left = len;
            bool bad = false;
            while (left && br.cnt >= 8) {
                if (!out.Lit(static_cast<uint8_t>(br.buf))) { bad = true; break; }
                br.buf >>= 8;
                br.cnt -= 8;
                --left;
            }
            while (!bad && left) {
                if (br.p == br.end && !br.More()) { bad = true; break; }
                const size_t take = std::min<size_t>(left, static_cast<size_t>(br.end - br.p));
                if (!out.Bytes(br.p, take)) { bad = true; break; }
                br.p += take;
                left -= static_cast<uint32_t>(take);
            }
            if (bad) break;
        } else if (type == 1) {
            uint8_t l[320];
            for (int i = 0; i < 144; ++i) l[i] = 8;
            for (int i = 144; i < 256; ++i) l[i] = 9;
            for (int i = 256; i < 280; ++i) l[i] = 7;
            for (int i = 280; i < 288; ++i) l[i] = 8;
            Build(*lit, l, 288);
            for (int i = 0; i < 30; ++i) l[i] = 5;
            Build(*dist, l, 30);
            if (!InflateBlock(br, *lit, *dist, out)) break;
        } else if (type == 2) {
            const int nlen = static_cast<int>(br.Get(5)) + 257, ndist = static_cast<int>(br.Get(5)) + 1, ncode = static_cast<int>(br.Get(4)) + 4;
            if (br.err || nlen > 286 || ndist > 30) break;
            uint8_t lens[320] = {};
            for (int i = 0; i < ncode; ++i) lens[kOrder[i]] = static_cast<uint8_t>(br.Get(3));
            Huff* cl = dist;
            if (br.err || !Build(*cl, lens, 19)) break;
            uint8_t all[320] = {};
            int idx = 0;
            bool bad = false;
            while (idx < nlen + ndist) {
                const int s = Decode(br, *cl);
                if (s < 0 || br.err) { bad = true; break; }
                if (s < 16) { all[idx++] = static_cast<uint8_t>(s); continue; }
                int rep, val = 0;
                if (s == 16) {
                    if (idx == 0) { bad = true; break; }
                    val = all[idx - 1];
                    rep = 3 + static_cast<int>(br.Get(2));
                } else if (s == 17) {
                    rep = 3 + static_cast<int>(br.Get(3));
                } else {
                    rep = 11 + static_cast<int>(br.Get(7));
                }
                if (idx + rep > nlen + ndist) { bad = true; break; }
                while (rep--) all[idx++] = static_cast<uint8_t>(val);
            }
            if (bad || br.err || all[256] == 0) break;
            if (!Build(*lit, all, nlen) || !Build(*dist, all + nlen, ndist)) break;
            if (!InflateBlock(br, *lit, *dist, out)) break;
        } else {
            break;
        }
        if (fin) { ok = out.Done(); break; }
    }
    std::free(lit);
    return ok && !br.err;
}

bool ZlibHeader(Bits& br) {
    const uint32_t cmf = br.Get(8), flg = br.Get(8);
    return !br.err && (cmf & 0x0F) == 8 && ((cmf << 8) | flg) % 31 == 0 && !(flg & 0x20);
}

inline int Paeth(int a, int b, int c) {
    const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    return (pa <= pb && pa <= pc) ? a : (pb <= pc ? b : c);
}

inline bool UnfilterRow(uint8_t f, uint8_t* cur, const uint8_t* prev, size_t rowBytes, uint32_t bpp) {
    switch (f) {
    case 0: break;
    case 1: for (size_t i = bpp; i < rowBytes; ++i) cur[i] = static_cast<uint8_t>(cur[i] + cur[i - bpp]); break;
    case 2: if (prev) for (size_t i = 0; i < rowBytes; ++i) cur[i] = static_cast<uint8_t>(cur[i] + prev[i]); break;
    case 3:
        for (size_t i = 0; i < rowBytes; ++i) {
            const int a = i >= bpp ? cur[i - bpp] : 0, b = prev ? prev[i] : 0;
            cur[i] = static_cast<uint8_t>(cur[i] + ((a + b) >> 1));
        }
        break;
    case 4:
        for (size_t i = 0; i < rowBytes; ++i) {
            const int a = i >= bpp ? cur[i - bpp] : 0, b = prev ? prev[i] : 0, c = (prev && i >= bpp) ? prev[i - bpp] : 0;
            cur[i] = static_cast<uint8_t>(cur[i] + Paeth(a, b, c));
        }
        break;
    default: return false;
    }
    return true;
}

struct PngInfo {
    int ctype = 0, depth = 8;
    uint8_t pal[256 * 4];
    int palN = 0;
    bool key = false;
    uint16_t keyV[3] = {0, 0, 0};
};

void ConvertRow(const PngInfo& pi, const uint8_t* s, uint32_t count, uint8_t* d, uint32_t step) {
    const size_t ds = static_cast<size_t>(step) * 4;
    const int depth = pi.depth;
    switch (pi.ctype) {
    case 6:
        if (depth == 8) for (uint32_t i = 0; i < count; ++i, s += 4, d += ds) std::memcpy(d, s, 4);
        else for (uint32_t i = 0; i < count; ++i, s += 8, d += ds) { d[0] = s[0]; d[1] = s[2]; d[2] = s[4]; d[3] = s[6]; }
        break;
    case 2:
        for (uint32_t i = 0; i < count; ++i, d += ds) {
            uint8_t r, g, b;
            uint32_t vr, vg, vb;
            if (depth == 8) { r = s[0]; g = s[1]; b = s[2]; vr = r; vg = g; vb = b; s += 3; }
            else { r = s[0]; g = s[2]; b = s[4]; vr = (static_cast<uint32_t>(s[0]) << 8) | s[1]; vg = (static_cast<uint32_t>(s[2]) << 8) | s[3]; vb = (static_cast<uint32_t>(s[4]) << 8) | s[5]; s += 6; }
            d[0] = r; d[1] = g; d[2] = b;
            d[3] = (pi.key && vr == pi.keyV[0] && vg == pi.keyV[1] && vb == pi.keyV[2]) ? 0 : 255;
        }
        break;
    case 4:
        for (uint32_t i = 0; i < count; ++i, d += ds) {
            if (depth == 8) { d[0] = d[1] = d[2] = s[0]; d[3] = s[1]; s += 2; }
            else { d[0] = d[1] = d[2] = s[0]; d[3] = s[2]; s += 4; }
        }
        break;
    case 0:
        for (uint32_t i = 0; i < count; ++i, d += ds) {
            uint32_t v;
            uint8_t g8;
            if (depth == 16) { v = (static_cast<uint32_t>(s[2 * i]) << 8) | s[2 * i + 1]; g8 = s[2 * i]; }
            else if (depth == 8) { v = s[i]; g8 = static_cast<uint8_t>(v); }
            else {
                const uint32_t bit = i * static_cast<uint32_t>(depth);
                v = (s[bit >> 3] >> (8 - depth - (bit & 7))) & ((1u << depth) - 1);
                g8 = static_cast<uint8_t>(v * 255u / ((1u << depth) - 1));
            }
            d[0] = d[1] = d[2] = g8;
            d[3] = (pi.key && v == pi.keyV[0]) ? 0 : 255;
        }
        break;
    case 3:
        for (uint32_t i = 0; i < count; ++i, d += ds) {
            uint32_t v;
            if (depth == 8) v = s[i];
            else {
                const uint32_t bit = i * static_cast<uint32_t>(depth);
                v = (s[bit >> 3] >> (8 - depth - (bit & 7))) & ((1u << depth) - 1);
            }
            if (v >= static_cast<uint32_t>(pi.palN)) v = 0;
            std::memcpy(d, pi.pal + v * 4, 4);
        }
        break;
    }
}

struct BoxOut {
    static constexpr size_t kWin = 32768;
    uint8_t* win = nullptr;
    size_t o = 0, size = 0;
    const PngInfo* pi = nullptr;
    uint32_t w = 0, h = 0, f = 1, ow = 0, oh = 0, bpp = 1;
    size_t rb = 0;
    uint8_t* cur = nullptr;
    uint8_t* prev = nullptr;
    uint8_t* rgba = nullptr;
    size_t pos = 0;
    uint32_t y = 0;
    bool havePrev = false;
    uint32_t* acc = nullptr;
    uint8_t* dst = nullptr;
    bool EmitRow() {
        if (!UnfilterRow(cur[0], cur + 1, havePrev ? prev + 1 : nullptr, rb, bpp)) return false;
        ConvertRow(*pi, cur + 1, w, rgba, 1);
        for (uint32_t x = 0; x < w; ++x) {
            const uint8_t* px = rgba + static_cast<size_t>(x) * 4;
            uint32_t* a = acc + static_cast<size_t>(x / f) * 4;
            const uint32_t al = px[3];
            a[0] += px[0] * al; a[1] += px[1] * al; a[2] += px[2] * al; a[3] += al;
        }
        std::swap(cur, prev);
        havePrev = true;
        ++y;
        if (y % f == 0 || y == h) {
            const uint32_t rows = (y % f == 0) ? f : y % f;
            uint8_t* out = dst + static_cast<size_t>((y - 1) / f) * ow * 4;
            for (uint32_t ox = 0; ox < ow; ++ox) {
                uint32_t* a = acc + static_cast<size_t>(ox) * 4;
                const uint32_t cols = std::min(f, w - ox * f), n = cols * rows;
                uint8_t* d = out + static_cast<size_t>(ox) * 4;
                if (a[3] == 0) { d[0] = d[1] = d[2] = d[3] = 0; }
                else {
                    d[0] = static_cast<uint8_t>((a[0] + a[3] / 2) / a[3]);
                    d[1] = static_cast<uint8_t>((a[1] + a[3] / 2) / a[3]);
                    d[2] = static_cast<uint8_t>((a[2] + a[3] / 2) / a[3]);
                    d[3] = static_cast<uint8_t>((a[3] + n / 2) / n);
                }
                a[0] = a[1] = a[2] = a[3] = 0;
            }
        }
        return true;
    }
    inline bool Put(uint8_t b) {
        cur[pos++] = b;
        if (pos == rb + 1) { pos = 0; return EmitRow(); }
        return true;
    }
    bool Lit(uint8_t b) {
        if (o >= size) return false;
        win[o & (kWin - 1)] = b;
        ++o;
        return Put(b);
    }
    bool Copy(uint32_t d, uint32_t len) {
        if (d > o || d > kWin || o + len > size) return false;
        for (uint32_t i = 0; i < len; ++i) {
            const uint8_t b = win[(o - d) & (kWin - 1)];
            win[o & (kWin - 1)] = b;
            ++o;
            if (!Put(b)) return false;
        }
        return true;
    }
    bool Bytes(const uint8_t* p, size_t len) {
        for (size_t i = 0; i < len; ++i)
            if (!Lit(p[i])) return false;
        return true;
    }
    bool Done() const { return o == size; }
};

img::Status DecodePngFit(const uint8_t* d, size_t n, uint64_t maxPixels, uint64_t maxStreamPixels, img::Image& out, uint32_t* factor) {
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    out = img::Image{};
    if (factor) *factor = 1;
    if (!d || n < 33 || std::memcmp(d, sig, 8)) return img::Status::BadData;
    PngInfo pi;
    std::memset(pi.pal, 0, sizeof pi.pal);
    for (int i = 0; i < 256; ++i) pi.pal[i * 4 + 3] = 255;
    uint32_t w = 0, h = 0;
    int interlace = 0;
    bool gotHdr = false;
    size_t idatBytes = 0;
    for (size_t p = 8; p + 12 <= n;) {
        const uint32_t len = Be32(d + p);
        const uint8_t* t = d + p + 4;
        const uint8_t* body = d + p + 8;
        if (len > n - p - 12) return img::Status::BadData;
        if (!std::memcmp(t, "IHDR", 4)) {
            if (len != 13) return img::Status::BadData;
            w = Be32(body);
            h = Be32(body + 4);
            pi.depth = body[8];
            pi.ctype = body[9];
            interlace = body[12];
            if (body[10] != 0 || body[11] != 0 || interlace > 1) return img::Status::Unsupported;
            gotHdr = true;
        } else if (!std::memcmp(t, "PLTE", 4)) {
            const int cnt = static_cast<int>(len / 3);
            pi.palN = cnt > 256 ? 256 : cnt;
            for (int i = 0; i < pi.palN; ++i) { pi.pal[i * 4] = body[i * 3]; pi.pal[i * 4 + 1] = body[i * 3 + 1]; pi.pal[i * 4 + 2] = body[i * 3 + 2]; }
        } else if (!std::memcmp(t, "tRNS", 4) && gotHdr) {
            if (pi.ctype == 3) { for (uint32_t i = 0; i < len && i < 256; ++i) pi.pal[i * 4 + 3] = body[i]; }
            else if (pi.ctype == 0 && len >= 2) { pi.key = true; pi.keyV[0] = static_cast<uint16_t>((body[0] << 8) | body[1]); if (pi.depth < 16) pi.keyV[0] &= static_cast<uint16_t>((1u << pi.depth) - 1); }
            else if (pi.ctype == 2 && len >= 6) {
                pi.key = true;
                for (int c = 0; c < 3; ++c) { pi.keyV[c] = static_cast<uint16_t>((body[c * 2] << 8) | body[c * 2 + 1]); if (pi.depth < 16) pi.keyV[c] &= 0xFF; }
            }
        } else if (!std::memcmp(t, "IDAT", 4)) {
            idatBytes += len;
        } else if (!std::memcmp(t, "IEND", 4)) {
            break;
        }
        p += 12 + static_cast<size_t>(len);
    }
    if (!gotHdr || w == 0 || h == 0 || idatBytes == 0) return img::Status::BadData;
    int ch = 0;
    switch (pi.ctype) {
    case 0: ch = 1; if (pi.depth != 1 && pi.depth != 2 && pi.depth != 4 && pi.depth != 8 && pi.depth != 16) return img::Status::BadData; break;
    case 2: ch = 3; if (pi.depth != 8 && pi.depth != 16) return img::Status::BadData; break;
    case 3: ch = 1; if (pi.depth != 1 && pi.depth != 2 && pi.depth != 4 && pi.depth != 8) return img::Status::BadData; if (pi.palN == 0) return img::Status::BadData; break;
    case 4: ch = 2; if (pi.depth != 8 && pi.depth != 16) return img::Status::BadData; break;
    case 6: ch = 4; if (pi.depth != 8 && pi.depth != 16) return img::Status::BadData; break;
    default: return img::Status::BadData;
    }
    if (w > 16384 || h > 16384) return img::Status::TooBig;
    const uint64_t pixels = static_cast<uint64_t>(w) * h;
    if (pixels <= maxPixels) return img::DecodePng(d, n, maxPixels, out);
    // too large to hold at full size: reduced while it is decoded (not interlaced, within maxStreamPixels), else refused
    if (interlace || pixels > maxStreamPixels || maxPixels == 0) return img::Status::TooBig;
    const uint32_t bitsPerPx = static_cast<uint32_t>(ch * pi.depth), bpp = std::max(1u, bitsPerPx / 8);
    uint32_t f = 2;
    while (static_cast<uint64_t>((w + f - 1) / f) * ((h + f - 1) / f) > maxPixels && f < 64) ++f;
    const uint32_t ow = (w + f - 1) / f, oh = (h + f - 1) / f;
    if (static_cast<uint64_t>(ow) * oh > maxPixels) return img::Status::TooBig;
    IdatSrc src{d, n, 8};
    Bits br{nullptr, nullptr};
    br.src = &src;
    br.p = br.end = d;
    BoxOut bo;
    bo.pi = &pi; bo.w = w; bo.h = h; bo.f = f; bo.ow = ow; bo.oh = oh; bo.bpp = bpp;
    bo.rb = (static_cast<size_t>(w) * bitsPerPx + 7) / 8;
    bo.size = static_cast<size_t>(h) * (bo.rb + 1);
    img::Buf win, rows, rgba, acc, dst;
    if (!win.Alloc(BoxOut::kWin) || !rows.Alloc(2 * (bo.rb + 1)) || !rgba.Alloc(static_cast<size_t>(w) * 4) ||
        !acc.Alloc(static_cast<size_t>(ow) * 4 * sizeof(uint32_t)) || !dst.Alloc(static_cast<size_t>(ow) * oh * 4))
        return img::Status::NoMem;
    std::memset(acc.p, 0, acc.n);
    bo.win = win.p; bo.cur = rows.p; bo.prev = rows.p + bo.rb + 1; bo.rgba = rgba.p;
    bo.acc = reinterpret_cast<uint32_t*>(acc.p);
    bo.dst = dst.p;
    if (!ZlibHeader(br) || !InflateT(br, bo) || bo.y != h) return img::Status::BadData;
    out.w = ow;
    out.h = oh;
    out.rgba = std::move(dst);
    if (factor) *factor = f;
    return img::Status::Ok;
}

} // namespace pngfit

// ------------------------------------------------------------------------------------------------------------------ files
struct FInfo {
    uint64_t size = 0, mtime = 0;
    bool dir = false;
};
bool StatPath(const char* p, FInfo& f) {
#ifdef __vita__
    SceIoStat st;
    if (sceIoGetstat(p, &st) < 0) return false;
    f.size = static_cast<uint64_t>(st.st_size);
    f.dir = SCE_S_ISDIR(st.st_mode) != 0;
    const SceDateTime& t = st.st_mtime;
    f.mtime = ((((static_cast<uint64_t>(t.year) * 13 + t.month) * 32 + t.day) * 24 + t.hour) * 60 + t.minute) * 60 + t.second;
    f.mtime = f.mtime * 1000000ull + t.microsecond;
    return true;
#else
    struct stat st;
    if (stat(p, &st) != 0) return false;
    f.size = static_cast<uint64_t>(st.st_size);
    f.dir = S_ISDIR(st.st_mode);
#ifdef __APPLE__
    f.mtime = static_cast<uint64_t>(st.st_mtimespec.tv_sec) * 1000000000ull + static_cast<uint64_t>(st.st_mtimespec.tv_nsec);
#else
    f.mtime = static_cast<uint64_t>(st.st_mtim.tv_sec) * 1000000000ull + static_cast<uint64_t>(st.st_mtim.tv_nsec);
#endif
    return true;
#endif
}

// Calls fn(name, isDir) for every entry of a folder (not . and ..); false when it cannot be opened.
template <class F> bool ListDir(const std::string& dir, F&& fn) {
#ifdef __vita__
    const SceUID d = sceIoDopen(dir.c_str());
    if (d < 0) return false;
    SceIoDirent e;
    for (;;) {
        std::memset(&e, 0, sizeof e);
        if (sceIoDread(d, &e) <= 0) break;
        fn(e.d_name, SCE_S_ISDIR(e.d_stat.st_mode) != 0);
    }
    sceIoDclose(d);
    return true;
#else
    DIR* d = opendir(dir.c_str());
    if (!d) return false;
    while (const dirent* e = readdir(d)) {
        bool isDir;
        if (e->d_type == DT_DIR) isDir = true;
        else if (e->d_type == DT_REG) isDir = false;
        else { FInfo fi; isDir = StatPath((dir + "/" + e->d_name).c_str(), fi) && fi.dir; }
        fn(e->d_name, isDir);
    }
    closedir(d);
    return true;
#endif
}

// Folder and its parents (the part after "ux0:" or the leading "/" onward), each made when missing.
void MakeDirs(const std::string& path) {
    for (size_t i = 1; i <= path.size(); ++i) {
        if (i != path.size() && path[i] != '/') continue;
        if (i > 0 && path[i - 1] == ':') continue;
        const std::string part = path.substr(0, i);
#ifdef __vita__
        sceIoMkdir(part.c_str(), 0777);
#else
        mkdir(part.c_str(), 0777);
#endif
    }
}

bool ReadFile(const std::string& path, uint64_t maxBytes, img::Buf& out, const char** why) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) { *why = "cannot be opened"; return false; }
    std::fseek(f, 0, SEEK_END);
    const long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz <= 0 || static_cast<uint64_t>(sz) > maxBytes) { std::fclose(f); *why = sz <= 0 ? "is empty" : "is too large"; return false; }
    if (!out.Alloc(static_cast<size_t>(sz))) { std::fclose(f); *why = "does not fit in memory"; return false; }
    const size_t got = std::fread(out.p, 1, static_cast<size_t>(sz), f);
    std::fclose(f);
    if (got != static_cast<size_t>(sz)) { *why = "could not be read to the end"; return false; }
    return true;
}

// ------------------------------------------------------------------------------------------------------------------ names (vgx_hdtex_names.h)

void Scan(const std::string& rel, int depth, uint64_t& files, uint64_t& skipped) {
    const std::string dir = rel.empty() ? g_root : g_root + "/" + rel;
    ListDir(dir, [&](const char* name, bool isDir) {
        if (!name[0] || name[0] == '.') return;
        if (isDir) {
            if (depth < 6) Scan(rel.empty() ? std::string(name) : rel + "/" + name, depth + 1, files, skipped);
            return;
        }
        ++files;
        Rec r{};
        names::Name nm;
        if (names::IsMipFile(name) || !names::Parse(name, nm)) { ++skipped; return; } // (<stem>_mipN.png are mip levels of <stem>.png, found when it is converted)
        r.hash = nm.hash; r.tlut = nm.tlut; r.w = nm.w; r.h = nm.h; r.fmt = nm.fmt; r.mips = nm.mips; r.wild = nm.wild;
        if (g_recs.size() >= 200000) return;
        const std::string full = rel.empty() ? std::string(name) : rel + "/" + name;
        r.path = static_cast<uint32_t>(g_paths.size());
        g_paths.insert(g_paths.end(), full.begin(), full.end());
        g_paths.push_back(0);
        g_recs.push_back(r);
    });
}

// The record for exactly this key (wild: 0 exact, 1 palette wildcard, 2 texture wildcard).
const Rec* Find(uint8_t wild, uint64_t hash, uint64_t tlut, uint32_t fmt, uint32_t w, uint32_t h, bool mips) {
    Rec key{};
    key.wild = wild; key.hash = hash; key.tlut = tlut; key.fmt = static_cast<uint8_t>(fmt); key.w = static_cast<uint16_t>(w); key.h = static_cast<uint16_t>(h); key.mips = mips ? 1 : 0;
    auto it = std::lower_bound(g_recs.begin(), g_recs.end(), key, Less);
    return (it != g_recs.end() && SameKey(*it, key)) ? &*it : nullptr;
}

// ------------------------------------------------------------------------------------------------------------------ the converter
#pragma pack(push, 1)
struct CacheHdr {
    char magic[4];       // "HDC1"
    uint32_t version;
    uint64_t srcSize, srcMtime;
    uint32_t cfg;        // maxDim
    uint16_t w, h;
    uint8_t format, levels;
    uint16_t pad;
    uint32_t payload;
    uint64_t payloadHash;
};
#pragma pack(pop)
static_assert(sizeof(CacheHdr) == 48, "cache header");
constexpr uint32_t kCacheVersion = 1;

inline uint32_t BlockBytes(uint8_t f) { return f == kDxt5 ? 16u : 8u; }
inline uint32_t LevelBytes(uint8_t f, uint32_t w, uint32_t h) { return ((w + 3) / 4) * ((h + 3) / 4) * BlockBytes(f); }
uint32_t LevelCount(uint32_t w, uint32_t h) {
    uint32_t n = 1;
    while (w > 1 || h > 1) { w = w > 1 ? w / 2 : 1; h = h > 1 ? h / 2 : 1; ++n; }
    return n;
}
uint32_t ChainBytes(uint8_t f, uint32_t w, uint32_t h, uint32_t levels) {
    uint32_t total = 0;
    for (uint32_t l = 0; l < levels; ++l) { total += LevelBytes(f, w, h); w = w > 1 ? w / 2 : 1; h = h > 1 ? h / 2 : 1; }
    return total;
}

std::string CachePath(const Rec& r) {
    char name[96];
    std::snprintf(name, sizeof name, "/%016llx_%016llx_%u_%ux%u%s%s.hdc", static_cast<unsigned long long>(r.hash), static_cast<unsigned long long>(r.tlut), r.fmt, r.w, r.h, r.mips ? "m" : "",
                  r.wild == 1 ? "_pw" : (r.wild == 2 ? "_tw" : ""));
    return g_cache + name;
}

std::shared_ptr<Blob> ReadCache(const std::string& path, const FInfo& src) {
    img::Buf f;
    const char* why = nullptr;
    const uint64_t maxBytes = sizeof(CacheHdr) + ChainBytes(kDxt5, g_maxDim, g_maxDim, LevelCount(g_maxDim, g_maxDim));
    if (!ReadFile(path, maxBytes, f, &why) || f.n < sizeof(CacheHdr)) return nullptr;
    CacheHdr h;
    std::memcpy(&h, f.p, sizeof h);
    if (std::memcmp(h.magic, "HDC1", 4) || h.version != kCacheVersion || h.srcSize != src.size || h.srcMtime != src.mtime || h.cfg != g_maxDim) return nullptr;
    if ((h.format != kDxt1 && h.format != kDxt5) || h.w < 4 || h.h < 4 || h.w > g_maxDim || h.h > g_maxDim ||
        (h.w & (h.w - 1)) != 0 || (h.h & (h.h - 1)) != 0 || h.levels != LevelCount(h.w, h.h)) return nullptr;
    if (h.payload != ChainBytes(h.format, h.w, h.h, h.levels) || f.n != sizeof h + h.payload) return nullptr;
    if (XXH3_64bits(f.p + sizeof h, h.payload) != h.payloadHash) return nullptr;
    auto b = std::make_shared<Blob>();
    b->w = h.w; b->h = h.h; b->format = h.format; b->levels = h.levels;
    if (!b->data.Alloc(h.payload)) return nullptr;
    std::memcpy(b->data.p, f.p + sizeof h, h.payload);
    return b;
}

bool WriteCache(const std::string& path, const FInfo& src, const Blob& b) {
    CacheHdr h{};
    std::memcpy(h.magic, "HDC1", 4);
    h.version = kCacheVersion; h.srcSize = src.size; h.srcMtime = src.mtime; h.cfg = g_maxDim;
    h.w = b.w; h.h = b.h; h.format = b.format; h.levels = b.levels;
    h.payload = static_cast<uint32_t>(b.data.n);
    h.payloadHash = XXH3_64bits(b.data.p, b.data.n);
    const std::string tmp = path + ".tmp";
    FILE* f = std::fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = std::fwrite(&h, 1, sizeof h, f) == sizeof h && std::fwrite(b.data.p, 1, b.data.n, f) == b.data.n;
    ok = (std::fclose(f) == 0) && ok;
    if (ok) { std::remove(path.c_str()); ok = std::rename(tmp.c_str(), path.c_str()) == 0; }
    if (!ok) std::remove(tmp.c_str());
    return ok;
}

// A decoded picture to a blob: power-of-two size within GXV_HDTEX_MAXDIM, DXT1 (opaque) or DXT5, every level down to 1x1.
// `stem`/`ext`: the source file's path without and with its extension, for the pack's own mip levels (<stem>_mip1<ext>, ...: Dolphin's LoadMips). They are used
// while each is exactly half the size of the level before and the picture itself was not rescaled; the rest of the chain is made by filtering.
const char* MakeBlob(img::Image& im, Blob& out, const std::string& stem, const std::string& ext, bool reduced) {
    uint32_t tw = img::Pow2Near(im.w), th = img::Pow2Near(im.h);
    while (tw > g_maxDim) tw >>= 1;
    while (th > g_maxDim) th >>= 1;
    tw = std::max(tw, 4u);
    th = std::max(th, 4u);
    img::Image scaled;
    img::Image* src = &im;
    if (tw != im.w || th != im.h) {
        if (!img::Resize(im, tw, th, scaled)) return "does not fit in memory (resize)";
        im.rgba.Reset();
        src = &scaled;
    }
    const size_t texels = static_cast<size_t>(tw) * th;
    bool opaque = true;
    for (size_t i = 0; i < texels && opaque; ++i) opaque = src->rgba.p[i * 4 + 3] == 255;
    out.format = opaque ? kDxt1 : kDxt5;
    out.w = static_cast<uint16_t>(tw);
    out.h = static_cast<uint16_t>(th);
    out.levels = static_cast<uint8_t>(LevelCount(tw, th));
    if (!out.data.Alloc(ChainBytes(out.format, tw, th, out.levels))) return "does not fit in memory (texture)";
    std::vector<uint8_t> cur, next;
    bool packMips = src == &im && !stem.empty() && !reduced; // (a source reduced while decoded is not the size its _mipN files halve)
    const uint8_t* lv = src->rgba.p;
    uint8_t* dst = out.data.p;
    uint32_t lw = tw, lh = th;
    for (uint32_t l = 0; l < out.levels; ++l) {
        if (opaque) texcomp::EncodeDxt1(lv, lw, lh, dst); else texcomp::EncodeDxt5(lv, lw, lh, dst);
        dst += LevelBytes(out.format, lw, lh);
        if (l + 1 == out.levels) break;
        uint32_t nw = lw > 1 ? lw / 2 : 1, nh = lh > 1 ? lh / 2 : 1;
        bool got = false;
        if (packMips) {
            img::Buf mf;
            const char* why = nullptr;
            img::Image mip;
            if (ReadFile(stem + "_mip" + std::to_string(l + 1) + ext, kMaxFileBytes, mf, &why) &&
                img::DecodePng(mf.p, mf.n, g_maxPixels, mip) == img::Status::Ok && mip.w == nw && mip.h == nh) {
                next.assign(mip.rgba.p, mip.rgba.p + static_cast<size_t>(nw) * nh * 4);
                got = true;
            } else {
                packMips = false; // (first missing or wrong-sized level: the rest is filtered, as Dolphin drops the later ones)
            }
        }
        if (!got) Downsample(lv, lw, lh, next, nw, nh);
        cur.swap(next);
        lv = cur.data();
        lw = nw;
        lh = nh;
    }
    return nullptr;
}

void HoldBlob(uint32_t idx, std::shared_ptr<Blob> b, bool cacheOk) {
    std::lock_guard<LockMtx> l(g_mtx);
    if (g_blob[idx]) g_heldBytes -= g_blob[idx]->data.n;
    else g_heldList.push_back(idx);
    g_heldBytes += b->data.n;
    g_blob[idx] = std::move(b);
    g_stamp[idx] = ++g_clock;
    g_cacheOk[idx] = cacheOk ? 1 : 0;
    g_state[idx].store(kReady, std::memory_order_release);
    // the memory bound: the least recently used blobs (not this one) go back to the card (or to "not made" without a cache file)
    while (g_heldBytes > g_ramBudget && g_heldList.size() > 1) {
        size_t vi = 0;
        uint64_t best = ~0ull;
        for (size_t i = 0; i < g_heldList.size(); ++i)
            if (g_heldList[i] != idx && g_stamp[g_heldList[i]] < best) { best = g_stamp[g_heldList[i]]; vi = i; }
        const uint32_t v = g_heldList[vi];
        if (v == idx) break;
        g_heldBytes -= g_blob[v]->data.n;
        g_blob[v].reset();
        g_heldList[vi] = g_heldList.back();
        g_heldList.pop_back();
        g_state[v].store(g_cacheOk[v] ? kDisk : kNew, std::memory_order_release);
    }
}

void Fail(uint32_t idx, const Rec& r, const char* why, Why kind) {
    g_state[idx].store(kFailed, std::memory_order_release);
    (kind == kWhyBig ? g_rejBig : kind == kWhyBad ? g_rejBad : g_rejIo).fetch_add(1, std::memory_order_relaxed);
    const uint64_t n = g_failed.fetch_add(1, std::memory_order_relaxed);
    if (n < 24) Boot("hdtex: %s %s: the game's own texture stays", PathOf(r), why);
    else if (n == 24) Boot("hdtex: further refused files are not logged one by one (the summary line counts them)");
}

// Brings one record to kReady (or kFailed). Runs on the worker (or, GXV_HDTEX_SYNC, in the asking thread). Never holds the lock across IO.
void Convert(uint32_t idx) {
    const Rec& r = g_recs[idx];
    const uint64_t t0 = NowNs();
    const std::string srcPath = g_root + "/" + PathOf(r);
    FInfo fi;
    if (!StatPath(srcPath.c_str(), fi) || fi.dir) { Fail(idx, r, "cannot be found on the card", kWhyIo); return; }
    const std::string cpath = CachePath(r);
    if (std::shared_ptr<Blob> b = ReadCache(cpath, fi)) {
        const uint64_t ns = NowNs() - t0;
        HoldBlob(idx, std::move(b), true);
        g_fromCache.fetch_add(1, std::memory_order_relaxed);
        if (g_logLeft > 0) { --g_logLeft; Basic("hdtex: %s read from the cache in %.1f ms", PathOf(r), ns / 1e6); }
        return;
    }
    img::Buf file;
    const char* why = nullptr;
    if (!ReadFile(srcPath, kMaxFileBytes, file, &why)) {
        char msg[160];
        const bool big = fi.size > kMaxFileBytes;
        std::snprintf(msg, sizeof msg, "%s%s", why, big ? " (more than 32 MiB)" : "");
        Fail(idx, r, msg, big ? kWhyBig : kWhyIo);
        return;
    }
    img::Image im;
    uint32_t factor = 1;
    // (a source over GXV_HDTEX_SRCMAX megapixels is reduced by a whole factor while it is decoded - a box filter, never the full picture in
    // memory - instead of refused: 4x / 8x Dolphin packs work; only one over GXV_HDTEX_SRCFIT megapixels or interlaced is refused)
    const img::Status st = pngfit::DecodePngFit(file.p, file.n, g_maxPixels, g_maxStreamPixels, im, &factor);
    file.Reset();
    if (st != img::Status::Ok) {
        char msg[160];
        std::snprintf(msg, sizeof msg, "%s%s", img::StatusName(st),
                      st == img::Status::TooBig ? " (over GXV_HDTEX_SRCFIT megapixels or 16384 pixels a side, or interlaced and over GXV_HDTEX_SRCMAX)" : "");
        Fail(idx, r, msg, st == img::Status::TooBig ? kWhyBig : (st == img::Status::NoMem ? kWhyIo : kWhyBad));
        return;
    }
    if (factor > 1) g_downscaled.fetch_add(1, std::memory_order_relaxed);
    const uint32_t sw = im.w * factor, sh = im.h * factor; // (the source's size, up to the last partial box)
    auto b = std::make_shared<Blob>();
    const size_t dot = srcPath.size() > 4 ? srcPath.size() - 4 : 0;
    if (const char* e = MakeBlob(im, *b, srcPath.substr(0, dot), srcPath.substr(dot), factor > 1)) { Fail(idx, r, e, kWhyIo); return; }
    im.rgba.Reset();
    bool wrote = false;
    if (!g_cache.empty()) {
        MakeDirs(g_cache);
        wrote = WriteCache(cpath, fi, *b);
        if (wrote) g_cacheWrites.fetch_add(1, std::memory_order_relaxed);
    }
    const uint64_t ns = NowNs() - t0;
    g_converted.fetch_add(1, std::memory_order_relaxed);
    g_convertNs.fetch_add(ns, std::memory_order_relaxed);
    if (ns > g_convertMaxNs.load(std::memory_order_relaxed)) g_convertMaxNs.store(ns, std::memory_order_relaxed);
    if (g_logLeft > 0) {
        --g_logLeft;
        Basic("hdtex: %s %ux%u%s -> %ux%u %s, %u levels, %u KiB, converted in %.1f ms%s", PathOf(r), sw, sh, factor > 1 ? " (reduced while decoded)" : "", b->w, b->h,
              b->format == kDxt5 ? "DXT5" : "DXT1", b->levels, static_cast<unsigned>(b->data.n >> 10), ns / 1e6,
              wrote ? ", cached" : (g_cache.empty() ? "" : ", cache not written"));
    }
    HoldBlob(idx, std::move(b), wrote);
}

void LogProgress(bool force) {
    static uint64_t lastNs = 0, lastDone = ~0ull;
    const uint64_t now = NowNs(), done = g_converted.load() + g_fromCache.load() + g_failed.load();
    if (done == lastDone || (!force && now - lastNs < 10ull * 1000000000ull)) return;
    lastNs = now; lastDone = done;
    uint64_t held;
    {
        std::lock_guard<LockMtx> l(g_mtx);
        held = g_heldBytes;
    }
    Boot("hdtex: %llu converted (%llu reduced from oversized sources; %llu files written to the cache, slowest %.0f ms), %llu read from the cache, "
         "%llu refused (%llu too large, %llu damaged/unsupported, %llu unreadable/no memory), %llu waiting; %llu KiB of converted textures in memory",
         static_cast<unsigned long long>(g_converted.load()), static_cast<unsigned long long>(g_downscaled.load()), static_cast<unsigned long long>(g_cacheWrites.load()),
         g_convertMaxNs.load() / 1e6, static_cast<unsigned long long>(g_fromCache.load()), static_cast<unsigned long long>(g_failed.load()),
         static_cast<unsigned long long>(g_rejBig.load()), static_cast<unsigned long long>(g_rejBad.load()), static_cast<unsigned long long>(g_rejIo.load()),
         static_cast<unsigned long long>(g_pendingNow.load()), static_cast<unsigned long long>(held >> 10));
}

#ifdef __vita__
int WorkerMain(SceSize, void*) {
    sceKernelChangeThreadPriority(0, 0xBF); // the lowest a user thread may have: the game and the renderer always come first
    if (port_vita_thread_class) port_vita_thread_class(4);
    for (;;) {
        uint32_t idx;
        for (;;) {
            bool idle = false;
            {
                std::lock_guard<LockMtx> l(g_mtx);
                g_busy = false;
                if (!g_queue.empty()) {
                    idx = g_queue.front();
                    g_queue.pop_front();
                    g_busy = true;
                    break;
                }
                idle = true;
            }
            if (idle) LogProgress(true);
            sceKernelWaitSema(g_sema, 1, nullptr);
        }
        const uint8_t s = g_state[idx].load(std::memory_order_acquire);
        if (s == kQueued) Convert(idx);
        size_t qsize;
        {
            std::lock_guard<LockMtx> l(g_mtx);
            qsize = g_queue.size();
        }
        g_pendingNow.store(qsize, std::memory_order_relaxed);
        LogProgress(false);
    }
    return 0;
}

bool StartWorker() {
    if (g_threadStarted) return true;
    if (g_sema < 0) g_sema = sceKernelCreateSema("vgx_hdtex_sem", 0, 0, 1 << 20, nullptr);
    if (g_sema < 0) { Basic("hdtex: the conversion semaphore could not be created (%d): the game's own textures", g_sema); return false; }
    g_workerTid = sceKernelCreateThread("vgx_hdtex", &WorkerMain, 0xBF, 128u << 10, 0, 0x60000, nullptr);
    if (g_workerTid < 0) g_workerTid = sceKernelCreateThread("vgx_hdtex", &WorkerMain, 0xBF, 128u << 10, 0, SCE_KERNEL_CPU_MASK_USER_ALL, nullptr);
    const int startRc = (g_workerTid >= 0) ? sceKernelStartThread(g_workerTid, 0, nullptr) : g_workerTid;
    if (g_workerTid < 0 || startRc < 0) {
        if (g_workerTid >= 0) { sceKernelDeleteThread(g_workerTid); g_workerTid = -1; }
        if (g_sema >= 0) { sceKernelDeleteSema(g_sema); g_sema = -1; }
        Basic("hdtex: the conversion thread could not be started (%d): the game's own textures", startRc);
        return false;
    }
    g_threadStarted = true;
    return true;
}
#else
void* WorkerMain(void*) {
    if (port_vita_thread_class) port_vita_thread_class(4);
    for (;;) {
        uint32_t idx;
        {
            std::unique_lock<std::mutex> l(g_mtx);
            g_busy = false;
            const bool idle = g_queue.empty();
            l.unlock();
            if (idle) LogProgress(true);
            l.lock();
            g_cv.wait(l, [] { return !g_queue.empty(); });
            idx = g_queue.front();
            g_queue.pop_front();
            g_busy = true;
        }
        const uint8_t s = g_state[idx].load(std::memory_order_acquire);
        if (s == kQueued) Convert(idx);
        size_t qsize;
        {
            std::lock_guard<LockMtx> l(g_mtx);
            qsize = g_queue.size();
        }
        g_pendingNow.store(qsize, std::memory_order_relaxed);
        LogProgress(false);
    }
    return nullptr;
}

bool StartWorker() {
    if (g_threadStarted) return true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256u << 10);
    pthread_t th;
    const int rc = pthread_create(&th, &attr, &WorkerMain, nullptr);
    pthread_attr_destroy(&attr);
    if (rc != 0) { Basic("hdtex: the conversion thread could not be started (%d): the game's own textures", rc); return false; }
    pthread_detach(th);
    g_threadStarted = true;
    return true;
}
#endif

// Asks for record idx to be made (the state changes from kNew / kDisk to kQueued). False when no worker exists.
bool Enqueue(uint32_t idx) {
    if (!StartWorker()) { g_state[idx].store(kFailed, std::memory_order_release); return false; }
    {
        std::lock_guard<LockMtx> l(g_mtx);
        g_state[idx].store(kQueued, std::memory_order_release);
        g_queue.push_back(idx);
        g_pendingNow.store(g_queue.size() + (g_busy ? 1 : 0), std::memory_order_relaxed);
        if (g_queue.size() > g_pendingMax.load(std::memory_order_relaxed)) g_pendingMax.store(g_queue.size(), std::memory_order_relaxed);
    }
#ifdef __vita__
    sceKernelSignalSema(g_sema, 1);
#else
    g_cv.notify_one();
#endif
    return true;
}

// ------------------------------------------------------------------------------------------------------------------ the texture cache's hooks
std::unordered_set<uint64_t> g_namesSeen;
long g_namesLeft = 4096;

void NoteName(uint64_t hash, uint64_t tlut, const TexReplaceQuery& q, bool found) {
    if (g_namesLeft <= 0) return;
    const uint64_t k = hash ^ (tlut * 0x9E3779B97F4A7C15ull) ^ (static_cast<uint64_t>(q.fmt) << 56);
    if (!g_namesSeen.insert(k).second) return;
    --g_namesLeft;
    const std::string name = names::Make(q.width, q.height, q.hasMips, hash, tlut, names::IsPaletted(q.fmt), q.fmt);
    Basic("hdtex: want %s.png%s", name.c_str(), found ? " (in the pack)" : "");
}

bool Replace(const TexReplaceQuery& q, TexUpload& up) {
    const bool shapeIn = std::binary_search(g_shapes.begin(), g_shapes.end(), ShapeKey(q.fmt, q.width, q.height));
    if (!shapeIn && !g_names) return false;
    const uint32_t size = TexLevelSize(q.width, q.height, q.fmt);
    uint64_t tlutHash = 0;
    if (names::IsPaletted(q.fmt)) {
        if (!q.tlut || !q.tlutBytes) return false; // (a paletted texture without its palette: nothing to match)
        tlutHash = names::PaletteHash(q.fmt, static_cast<const uint8_t*>(q.data), size, q.tlut, q.tlutBytes); // (Dolphin: only the used index range)
    }
    const uint64_t t0 = NowNs();
    g_hashed.fetch_add(1, std::memory_order_relaxed);
    const uint64_t hash = XXH64(q.data, size, 0);
    // Dolphin's lookup order: the exact name, then the palette wildcard (<texhash>_$_<fmt>), then the texture wildcard ($_<palhash>_<fmt>, or $_<fmt>)
    const Rec* r = nullptr;
    if (shapeIn) {
        r = Find(0, hash, tlutHash, q.fmt, q.width, q.height, q.hasMips);
        if (!r) r = Find(1, hash, 0, q.fmt, q.width, q.height, q.hasMips);
        if (!r) r = Find(2, 0, tlutHash, q.fmt, q.width, q.height, q.hasMips);
        if (!r && tlutHash) r = Find(2, 0, 0, q.fmt, q.width, q.height, q.hasMips);
    }
    g_lookupNs.fetch_add(NowNs() - t0, std::memory_order_relaxed);
    if (g_names) NoteName(hash, tlutHash, q, r != nullptr);
    if (!r) return false;
    const uint32_t idx = static_cast<uint32_t>(r - g_recs.data());
    if (g_mode == 2) { // dry run
        g_hits.fetch_add(1, std::memory_order_relaxed);
        if (g_logLeft > 0) { --g_logLeft; Basic("hdtex: %s matches (dry run)", PathOf(*r)); }
        return false;
    }
    uint8_t s = g_state[idx].load(std::memory_order_acquire);
    if (s == kFailed) return false;
    if (g_sync && (s == kNew || s == kDisk)) { g_state[idx].store(kQueued, std::memory_order_relaxed); Convert(idx); s = g_state[idx].load(std::memory_order_acquire); }
    std::shared_ptr<Blob> b;
    if (s == kReady) {
        std::lock_guard<LockMtx> l(g_mtx);
        b = g_blob[idx];
        if (b) g_stamp[idx] = ++g_clock;
    }
    if (!b) {
        if (s == kFailed) return false;
        if (s == kNew || s == kDisk) { if (!Enqueue(idx)) return false; }
        else if (s == kReady) { if (!Enqueue(idx)) return false; } // (it was given back to the card between the two reads)
        if (q.pending) *q.pending = idx + 1;
        return false; // the game's texture now; the cache is told when the HD one is ready
    }
    // the levels to hand over: all of them, or (a back end that cannot take compressed levels below one block: Caps::mipClamp, the Vita) down to 4x4
    uint32_t levels = 1, bytes = LevelBytes(b->format, b->w, b->h);
    for (uint32_t lw = b->w, lh = b->h; levels < b->levels; ++levels) {
        if (q.mipClamp && ((lw >> 1) < 4 || (lh >> 1) < 4)) break;
        lw = lw > 1 ? lw >> 1 : 1;
        lh = lh > 1 ? lh >> 1 : 1;
        bytes += LevelBytes(b->format, lw, lh);
    }
    if (q.liveBytes + bytes > g_budget) {
        if (g_refused.fetch_add(1, std::memory_order_relaxed) < 8)
            Basic("hdtex: %s not used: %llu KiB of HD textures alive, budget %llu KiB (GXV_HDTEX_BUDGET)", PathOf(*r), static_cast<unsigned long long>(q.liveBytes >> 10),
                  static_cast<unsigned long long>(g_budget >> 10));
        return false;
    }
    up.levels.clear();
    up.levels.reserve(levels);
    const uint8_t* src = b->data.p;
    for (uint32_t l = 0, lw = b->w, lh = b->h; l < levels; ++l) {
        const uint32_t n = LevelBytes(b->format, lw, lh);
        up.levels.emplace_back(src, src + n);
        src += n;
        lw = lw > 1 ? lw >> 1 : 1;
        lh = lh > 1 ? lh >> 1 : 1;
    }
    g_hits.fetch_add(1, std::memory_order_relaxed);
    g_bytesRead.fetch_add(bytes, std::memory_order_relaxed);
    up.width = b->w;
    up.height = b->h;
    up.format = b->format == kDxt5 ? TF_DXT5 : TF_DXT1;
    up.genMips = false;
    up.authored = static_cast<uint8_t>(levels);
    const uint64_t live = q.liveBytes + bytes;
    if (live > g_peakLive.load(std::memory_order_relaxed)) g_peakLive.store(live, std::memory_order_relaxed);
    return true;
}

bool Ready(uint32_t id) { return id >= 1 && id <= g_recs.size() && g_state[id - 1].load(std::memory_order_acquire) == kReady; }

} // namespace

void Install(void (*log)(const char* fmt, ...)) {
    g_log = log;
    g_mode = static_cast<int>(EnvInt("GXV_HDTEX", 1));
    if (g_mode <= 0) { Basic("hdtex: off (GXV_HDTEX=0): the game's own textures"); return; } // (nothing is read, no hook, no thread)
    if (g_mode != 2) g_mode = 1;
    g_names = EnvInt("GXV_HDTEX_NAMES", 0) != 0;
    g_sync = EnvInt("GXV_HDTEX_SYNC", 0) != 0;
    const uint64_t t0 = NowNs();
    std::vector<std::string> roots;
    if (const char* e = std::getenv("GXV_HDTEX_PATH"); e && *e) roots.emplace_back(e);
#ifdef __vita__
    else { roots.emplace_back("ux0:data/melee-hd/textures"); roots.emplace_back("uma0:data/melee-hd/textures"); }
#endif
    for (std::string& s : roots) while (s.size() > 1 && s.back() == '/') s.pop_back();
    bool found = false;
    for (const std::string& c : roots) {
        FInfo fi;
        if (StatPath(c.c_str(), fi) && fi.dir) { g_root = c; found = true; break; }
    }
    if (!found && !g_names) {
        if (!roots.empty()) Basic("hdtex: no texture pack folder (%s): the game's own textures. A Dolphin HD pack goes in ux0:data/melee-hd/textures", roots[0].c_str());
        g_mode = 0;
        return;
    }
    if (const char* e = std::getenv("GXV_HDTEX_CACHE"); e && *e) g_cache = e;
#ifdef __vita__
    else g_cache = "ux0:data/melee-hd/hdtexcache";
#else
    else if (found) g_cache = g_root + ".cache";
#endif
    while (g_cache.size() > 1 && g_cache.back() == '/') g_cache.pop_back();
    if (g_cache == "0") g_cache.clear();
    g_budget = static_cast<uint64_t>(std::max<long>(1, EnvInt("GXV_HDTEX_BUDGET", 48))) << 20;
    g_ramBudget = static_cast<uint64_t>(std::max<long>(1, EnvInt("GXV_HDTEX_RAM", 32))) << 20;
#ifdef __vita__
    g_maxPixels = static_cast<uint64_t>(std::max<long>(1, EnvInt("GXV_HDTEX_SRCMAX", 4))) * 1000000ull + 304000ull; // (4 megapixels holds a 2048 x 2048 picture)
    g_maxStreamPixels = static_cast<uint64_t>(std::min<long>(268, std::max<long>(0, EnvInt("GXV_HDTEX_SRCFIT", 67)))) * 1000000ull + 108864ull; // (67: 8192 x 8192)
#else
    g_maxPixels = static_cast<uint64_t>(std::max<long>(1, EnvInt("GXV_HDTEX_SRCMAX", 16))) * 1000000ull + 777216ull;
    g_maxStreamPixels = static_cast<uint64_t>(std::min<long>(268, std::max<long>(0, EnvInt("GXV_HDTEX_SRCFIT", 268)))) * 1000000ull + 435456ull; // (268: 16384 x 16384)
#endif
    g_maxDim = static_cast<uint32_t>(std::min<long>(4096, std::max<long>(4, EnvInt("GXV_HDTEX_MAXDIM", 2048))));
    g_mipFilter = EnvInt("GXV_HDTEX_TRILINEAR", 0) ? FILT_LIN_MIP_LIN : FILT_LIN_MIP_NEAR;
    g_logLeft = EnvInt("GXV_HDTEX_LOG", 64);
    uint64_t files = 0, skipped = 0;
    if (found) Scan(std::string(), 0, files, skipped);
    std::sort(g_recs.begin(), g_recs.end(), Less);
    // (two files of one texture, e.g. in two folders: the first stays)
    g_recs.erase(std::unique(g_recs.begin(), g_recs.end(), [](const Rec& a, const Rec& b) { return SameKey(a, b) && a.mips == b.mips; }), g_recs.end());
    for (const Rec& r : g_recs) g_shapes.push_back(ShapeKey(r.fmt, r.w, r.h));
    std::sort(g_shapes.begin(), g_shapes.end());
    g_shapes.erase(std::unique(g_shapes.begin(), g_shapes.end()), g_shapes.end());
    if (g_recs.empty() && !g_names) {
        Basic("hdtex: %s holds no Dolphin texture names (tex1_<w>x<h>_<hash>_<fmt>.png; %llu files, %llu not matching): the game's own textures", g_root.c_str(),
              static_cast<unsigned long long>(files), static_cast<unsigned long long>(skipped));
        g_mode = 0;
        g_recs.clear();
        g_paths.clear();
        return;
    }
    const size_t n = g_recs.size();
    g_state = new std::atomic<uint8_t>[n ? n : 1];
    for (size_t i = 0; i < n; ++i) g_state[i].store(kNew, std::memory_order_relaxed);
    g_blob.assign(n, nullptr);
    g_stamp.assign(n, 0);
    g_cacheOk.assign(n, 0);
    SetTextureReplaceHook(&Replace, g_mipFilter, &Ready);
    Boot("hdtex: pack %s: %llu textures of %llu shapes (%llu files, %llu not Dolphin names), listed in %.1f ms; cache %s; GPU budget %llu KiB, memory %llu KiB, up to %ux%u, "
         "source decoded whole up to %.1f megapixels, reduced while decoded up to %.1f, files up to %llu MiB%s%s%s",
         g_root.empty() ? "(none)" : g_root.c_str(), static_cast<unsigned long long>(n), static_cast<unsigned long long>(g_shapes.size()), static_cast<unsigned long long>(files),
         static_cast<unsigned long long>(skipped), (NowNs() - t0) / 1e6, g_cache.empty() ? "off" : g_cache.c_str(), static_cast<unsigned long long>(g_budget >> 10),
         static_cast<unsigned long long>(g_ramBudget >> 10), g_maxDim, g_maxDim, g_maxPixels / 1e6, g_maxStreamPixels / 1e6,
         static_cast<unsigned long long>(kMaxFileBytes >> 20), g_mode == 2 ? "; DRY RUN (GXV_HDTEX=2): originals uploaded" : "",
         g_sync ? "; SYNC (GXV_HDTEX_SYNC)" : "", g_names ? "; NAMES (GXV_HDTEX_NAMES)" : "");
}

bool SceneLine(char* buf, size_t n) {
    if (g_mode == 0 || g_recs.empty()) return false;
    static uint64_t lastHashed = 0, lastHits = 0, lastConv = 0;
    static HdTexStats last;
    HdTexStats s;
    HdTextureStats(s);
    const uint64_t hashed = g_hashed.load(), hits = g_hits.load(), conv = g_converted.load() + g_fromCache.load();
    if (hashed == lastHashed && hits == lastHits && conv == lastConv && s.uploads == last.uploads && s.freed == last.freed) return false;
    std::snprintf(buf, n, "hdtex: %llu HD textures uploaded since the last line (%llu KiB), %llu alive (%llu KiB of %llu); %llu candidates hashed, %llu converted or read from the cache, %llu waiting, %llu failed",
                  static_cast<unsigned long long>(s.uploads - last.uploads), static_cast<unsigned long long>((s.bytes - last.bytes) >> 10), static_cast<unsigned long long>(s.alive),
                  static_cast<unsigned long long>(s.aliveBytes >> 10), static_cast<unsigned long long>(g_budget >> 10), static_cast<unsigned long long>(hashed - lastHashed),
                  static_cast<unsigned long long>(conv - lastConv), static_cast<unsigned long long>(g_pendingNow.load()), static_cast<unsigned long long>(g_failed.load()));
    lastHashed = hashed; lastHits = hits; lastConv = conv; last = s;
    return true;
}

void GetCounters(Counters& c) {
    c.hashed = g_hashed.load(std::memory_order_relaxed);
    c.hits = g_hits.load(std::memory_order_relaxed);
    c.refused = g_refused.load(std::memory_order_relaxed);
    c.bytesRead = g_bytesRead.load(std::memory_order_relaxed);
    c.lookupNs = g_lookupNs.load(std::memory_order_relaxed);
    c.peakLive = g_peakLive.load(std::memory_order_relaxed);
    c.entries = static_cast<uint32_t>(g_recs.size());
    c.converted = g_converted.load(std::memory_order_relaxed);
    c.fromCache = g_fromCache.load(std::memory_order_relaxed);
    c.failed = g_failed.load(std::memory_order_relaxed);
    c.convertNs = g_convertNs.load(std::memory_order_relaxed);
    c.convertMaxNs = g_convertMaxNs.load(std::memory_order_relaxed);
    c.pending = g_pendingNow.load(std::memory_order_relaxed);
}

} // namespace vgx::hdtex

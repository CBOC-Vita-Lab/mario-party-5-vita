// See vgx_hdtex_img.h.
#include "vgx_hdtex_img.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace vgx::hdtex::img {

const char* StatusName(Status s) {
    switch (s) {
    case Status::Ok: return "ok";
    case Status::BadData: return "damaged or not a PNG";
    case Status::Unsupported: return "unsupported PNG variant";
    case Status::TooBig: return "image too large";
    case Status::NoMem: return "out of memory";
    }
    return "?";
}

uint32_t Pow2Near(uint32_t n) {
    if (n <= 1) return 1;
    uint32_t lo = 1;
    while (lo * 2 <= n && lo < (1u << 30)) lo *= 2;
    if (lo == n) return n;
    // n in (lo, 2 lo): the upper power when n >= lo * sqrt(2)
    return static_cast<uint64_t>(n) * n >= 2ull * lo * lo ? lo * 2 : lo;
}

// ------------------------------------------------------------------------------------------------------------------ inflate
namespace {

constexpr int kFast = 10;
struct Huff {
    uint16_t fast[1 << kFast]; // (length << 9) | symbol for codes up to kFast bits (index: the code's bits, first bit lowest); 0: longer
    uint16_t count[16];
    uint16_t sym[320];
};

struct Bits {
    const uint8_t* p;
    const uint8_t* end;
    uint64_t buf = 0;
    int cnt = 0;
    bool err = false;
    void Refill() {
        while (cnt <= 56 && p < end) { buf |= static_cast<uint64_t>(*p++) << cnt; cnt += 8; }
    }
    void Drop(int n) {
        if (n > cnt) { err = true; buf = 0; cnt = 0; return; }
        buf >>= n;
        cnt -= n;
    }
    uint32_t Get(int n) { // n <= 32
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
        if (left < 0) return false; // over-subscribed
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

bool InflateBlock(Bits& br, const Huff& lit, const Huff& dist, uint8_t* out, size_t outSize, size_t& o) {
    for (;;) {
        const int s = Decode(br, lit);
        if (s < 0 || br.err) return false;
        if (s < 256) {
            if (o >= outSize) return false;
            out[o++] = static_cast<uint8_t>(s);
        } else if (s == 256) {
            return true;
        } else {
            const int li = s - 257;
            if (li >= 29) return false;
            const uint32_t len = kLenBase[li] + br.Get(kLenExtra[li]);
            const int ds = Decode(br, dist);
            if (ds < 0 || ds >= 30 || br.err) return false;
            const uint32_t d = kDistBase[ds] + br.Get(kDistExtra[ds]);
            if (br.err || d > o || o + len > outSize) return false;
            uint8_t* dst = out + o;
            const uint8_t* src = dst - d;
            if (d >= len) std::memcpy(dst, src, len);
            else for (uint32_t i = 0; i < len; ++i) dst[i] = src[i];
            o += len;
        }
    }
}

} // namespace

bool InflateZlib(const uint8_t* in, size_t n, uint8_t* out, size_t outSize) {
    if (n < 2 || (in[0] & 0x0F) != 8 || ((in[0] << 8) | in[1]) % 31 != 0 || (in[1] & 0x20)) return false;
    Bits br{in + 2, in + n};
    size_t o = 0;
    static const uint8_t kOrder[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
    Huff* lit = static_cast<Huff*>(std::malloc(sizeof(Huff) * 2));
    if (!lit) return false;
    Huff* dist = lit + 1;
    bool ok = false;
    for (;;) {
        const uint32_t fin = br.Get(1), type = br.Get(2);
        if (br.err) break;
        if (type == 0) {
            const int drop = br.cnt & 7;
            br.Drop(drop);
            const uint32_t len = br.Get(16), nlen = br.Get(16);
            if (br.err || (len ^ 0xFFFFu) != nlen) break;
            // give the whole bytes back to the input and copy
            const size_t back = static_cast<size_t>(br.cnt / 8);
            br.p -= back;
            br.buf = 0;
            br.cnt = 0;
            if (static_cast<size_t>(br.end - br.p) < len || o + len > outSize) break;
            std::memcpy(out + o, br.p, len);
            br.p += len;
            o += len;
        } else if (type == 1) {
            uint8_t l[320];
            for (int i = 0; i < 144; ++i) l[i] = 8;
            for (int i = 144; i < 256; ++i) l[i] = 9;
            for (int i = 256; i < 280; ++i) l[i] = 7;
            for (int i = 280; i < 288; ++i) l[i] = 8;
            Build(*lit, l, 288);
            for (int i = 0; i < 30; ++i) l[i] = 5;
            Build(*dist, l, 30);
            if (!InflateBlock(br, *lit, *dist, out, outSize, o)) break;
        } else if (type == 2) {
            const int nlen = static_cast<int>(br.Get(5)) + 257, ndist = static_cast<int>(br.Get(5)) + 1, ncode = static_cast<int>(br.Get(4)) + 4;
            if (br.err || nlen > 286 || ndist > 30) break;
            uint8_t lens[320] = {};
            for (int i = 0; i < ncode; ++i) lens[kOrder[i]] = static_cast<uint8_t>(br.Get(3));
            Huff* cl = dist; // (the distance table is free until it is built below)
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
            if (!InflateBlock(br, *lit, *dist, out, outSize, o)) break;
        } else {
            break;
        }
        if (fin) { ok = o == outSize; break; }
    }
    std::free(lit);
    return ok && !br.err;
}

// ------------------------------------------------------------------------------------------------------------------ PNG
namespace {

inline uint32_t Be32(const uint8_t* p) { return (static_cast<uint32_t>(p[0]) << 24) | (static_cast<uint32_t>(p[1]) << 16) | (static_cast<uint32_t>(p[2]) << 8) | p[3]; }

inline int Paeth(int a, int b, int c) {
    const int p = a + b - c, pa = std::abs(p - a), pb = std::abs(p - b), pc = std::abs(p - c);
    return (pa <= pb && pa <= pc) ? a : (pb <= pc ? b : c);
}

// Undoes the row filters of `rows` rows (each a filter byte and rowBytes bytes) in place.
bool Unfilter(uint8_t* raw, uint32_t rows, size_t rowBytes, uint32_t bpp) {
    const uint8_t* prev = nullptr;
    for (uint32_t r = 0; r < rows; ++r) {
        uint8_t* row = raw + static_cast<size_t>(r) * (rowBytes + 1);
        const uint8_t f = row[0];
        uint8_t* cur = row + 1;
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
        prev = cur;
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

// One row of `count` pixels of the file's layout to RGBA, written every `step` pixels.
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

} // namespace

Status DecodePng(const uint8_t* d, size_t n, uint64_t maxPixels, Image& out) {
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    out = Image{};
    if (n < 33 || std::memcmp(d, sig, 8)) return Status::BadData;
    PngInfo pi;
    std::memset(pi.pal, 0, sizeof pi.pal);
    for (int i = 0; i < 256; ++i) pi.pal[i * 4 + 3] = 255;
    uint32_t w = 0, h = 0;
    int interlace = 0;
    bool gotHdr = false, gotEnd = false;
    size_t idatBytes = 0;
    // first pass: the header, palette and the size of the compressed data
    for (size_t p = 8; p + 12 <= n;) {
        const uint32_t len = Be32(d + p);
        const uint8_t* t = d + p + 4;
        const uint8_t* body = d + p + 8;
        if (len > n - p - 12) return Status::BadData;
        if (!std::memcmp(t, "IHDR", 4)) {
            if (len != 13) return Status::BadData;
            w = Be32(body);
            h = Be32(body + 4);
            pi.depth = body[8];
            pi.ctype = body[9];
            interlace = body[12];
            if (body[10] != 0 || body[11] != 0 || interlace > 1) return Status::Unsupported;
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
            gotEnd = true;
            break;
        }
        p += 12 + static_cast<size_t>(len);
    }
    (void)gotEnd; // (a stream cut after its IDATs is judged by the inflate)
    if (!gotHdr || w == 0 || h == 0 || idatBytes == 0) return Status::BadData;
    int ch = 0;
    switch (pi.ctype) {
    case 0: ch = 1; if (pi.depth != 1 && pi.depth != 2 && pi.depth != 4 && pi.depth != 8 && pi.depth != 16) return Status::BadData; break;
    case 2: ch = 3; if (pi.depth != 8 && pi.depth != 16) return Status::BadData; break;
    case 3: ch = 1; if (pi.depth != 1 && pi.depth != 2 && pi.depth != 4 && pi.depth != 8) return Status::BadData; if (pi.palN == 0) return Status::BadData; break;
    case 4: ch = 2; if (pi.depth != 8 && pi.depth != 16) return Status::BadData; break;
    case 6: ch = 4; if (pi.depth != 8 && pi.depth != 16) return Status::BadData; break;
    default: return Status::BadData;
    }
    if (w > 16384 || h > 16384 || static_cast<uint64_t>(w) * h > maxPixels) return Status::TooBig;
    const uint32_t bitsPerPx = static_cast<uint32_t>(ch * pi.depth), bpp = std::max(1u, bitsPerPx / 8);
    struct Pass { uint32_t x0, y0, dx, dy; };
    static const Pass kPasses[7] = {{0, 0, 8, 8}, {4, 0, 8, 8}, {0, 4, 4, 8}, {2, 0, 4, 4}, {0, 2, 2, 4}, {1, 0, 2, 2}, {0, 1, 1, 2}};
    const Pass one = {0, 0, 1, 1};
    const int nPass = interlace ? 7 : 1;
    uint32_t pw[7], ph[7];
    uint64_t rawSize = 0;
    for (int i = 0; i < nPass; ++i) {
        const Pass& ps = interlace ? kPasses[i] : one;
        pw[i] = w > ps.x0 ? (w - ps.x0 + ps.dx - 1) / ps.dx : 0;
        ph[i] = h > ps.y0 ? (h - ps.y0 + ps.dy - 1) / ps.dy : 0;
        if (pw[i] && ph[i]) rawSize += static_cast<uint64_t>(ph[i]) * (1 + (static_cast<uint64_t>(pw[i]) * bitsPerPx + 7) / 8);
    }
    if (rawSize > (1ull << 30)) return Status::TooBig;
    // the compressed stream: one piece
    Buf z;
    if (!z.Alloc(idatBytes)) return Status::NoMem;
    {
        size_t o = 0;
        for (size_t p = 8; p + 12 <= n && o < idatBytes;) {
            const uint32_t len = Be32(d + p);
            if (len > n - p - 12) return Status::BadData;
            if (!std::memcmp(d + p + 4, "IDAT", 4)) { std::memcpy(z.p + o, d + p + 8, len); o += len; }
            p += 12 + static_cast<size_t>(len);
        }
    }
    Buf raw;
    if (!raw.Alloc(static_cast<size_t>(rawSize))) return Status::NoMem;
    if (!InflateZlib(z.p, z.n, raw.p, raw.n)) return Status::BadData;
    z.Reset();
    const bool direct = !interlace && pi.ctype == 6 && pi.depth == 8; // (the unfiltered rows are the pixels: compacted in place)
    Buf rgba;
    if (!direct && !rgba.Alloc(static_cast<size_t>(w) * h * 4)) return Status::NoMem;
    size_t off = 0;
    for (int i = 0; i < nPass; ++i) {
        if (!pw[i] || !ph[i]) continue;
        const Pass& ps = interlace ? kPasses[i] : one;
        const size_t rb = (static_cast<size_t>(pw[i]) * bitsPerPx + 7) / 8;
        if (!Unfilter(raw.p + off, ph[i], rb, bpp)) return Status::BadData;
        if (direct) {
            for (uint32_t y = 0; y < h; ++y) std::memmove(raw.p + static_cast<size_t>(y) * rb, raw.p + static_cast<size_t>(y) * (rb + 1) + 1, rb);
        } else {
            for (uint32_t y = 0; y < ph[i]; ++y) {
                const uint8_t* src = raw.p + off + static_cast<size_t>(y) * (rb + 1) + 1;
                uint8_t* dst = rgba.p + ((static_cast<size_t>(ps.y0) + static_cast<size_t>(y) * ps.dy) * w + ps.x0) * 4;
                ConvertRow(pi, src, pw[i], dst, ps.dx);
            }
        }
        off += static_cast<size_t>(ph[i]) * (rb + 1);
    }
    out.w = w;
    out.h = h;
    if (direct) { out.rgba = std::move(raw); out.rgba.n = static_cast<size_t>(w) * h * 4; }
    else out.rgba = std::move(rgba);
    return Status::Ok;
}

// ------------------------------------------------------------------------------------------------------------------ resize
namespace {
struct Taps {
    std::vector<uint32_t> first;
    std::vector<uint32_t> count;
    std::vector<float> w;  // count * stride
    uint32_t stride = 0;
};
void MakeTaps(uint32_t src, uint32_t dst, Taps& t) {
    const double s = static_cast<double>(src) / dst;
    t.stride = s >= 1.0 ? static_cast<uint32_t>(std::ceil(s)) + 2 : 2;
    t.first.assign(dst, 0);
    t.count.assign(dst, 0);
    t.w.assign(static_cast<size_t>(dst) * t.stride, 0.0f);
    for (uint32_t i = 0; i < dst; ++i) {
        float* w = &t.w[static_cast<size_t>(i) * t.stride];
        if (s >= 1.0) { // area
            const double a = i * s, b = (i + 1) * s;
            uint32_t x0 = static_cast<uint32_t>(a), x1 = static_cast<uint32_t>(std::ceil(b));
            if (x1 > src) x1 = src;
            if (x0 >= x1) x0 = x1 - 1;
            t.first[i] = x0;
            t.count[i] = x1 - x0;
            double sum = 0;
            for (uint32_t x = x0; x < x1; ++x) {
                const double lo = std::max<double>(a, x), hi = std::min<double>(b, x + 1);
                const double ww = std::max(0.0, hi - lo);
                w[x - x0] = static_cast<float>(ww);
                sum += ww;
            }
            if (sum <= 0) { w[0] = 1; sum = 1; t.count[i] = 1; }
            for (uint32_t k = 0; k < t.count[i]; ++k) w[k] = static_cast<float>(w[k] / sum);
        } else { // triangle (bilinear)
            const double c = (i + 0.5) * s - 0.5;
            int x0 = static_cast<int>(std::floor(c));
            const double f = c - x0;
            int x1 = x0 + 1;
            double w0 = 1.0 - f, w1 = f;
            if (x0 < 0) { x0 = 0; }
            if (x1 < 0) x1 = 0;
            if (x0 >= static_cast<int>(src)) x0 = static_cast<int>(src) - 1;
            if (x1 >= static_cast<int>(src)) x1 = static_cast<int>(src) - 1;
            if (x1 == x0) { t.first[i] = static_cast<uint32_t>(x0); t.count[i] = 1; w[0] = 1.0f; }
            else { t.first[i] = static_cast<uint32_t>(x0); t.count[i] = 2; w[0] = static_cast<float>(w0); w[1] = static_cast<float>(w1); }
        }
    }
}
} // namespace

bool Resize(const Image& s, uint32_t dw, uint32_t dh, Image& d) {
    if (!s.w || !s.h || !dw || !dh || !s.rgba.p) return false;
    if (dw == s.w && dh == s.h) {
        if (!d.rgba.Alloc(s.rgba.n)) return false;
        std::memcpy(d.rgba.p, s.rgba.p, s.rgba.n);
        d.w = dw; d.h = dh;
        return true;
    }
    Taps tx, ty;
    MakeTaps(s.w, dw, tx);
    MakeTaps(s.h, dh, ty);
    // horizontal pass: premultiplied colour (c * a, 0..65025) and a * 255 in 16 bits, dw x s.h
    Buf tmp;
    if (!tmp.Alloc(static_cast<size_t>(dw) * s.h * 8)) return false;
    uint16_t* t16 = reinterpret_cast<uint16_t*>(tmp.p);
    for (uint32_t y = 0; y < s.h; ++y) {
        const uint8_t* row = s.rgba.p + static_cast<size_t>(y) * s.w * 4;
        uint16_t* o = t16 + static_cast<size_t>(y) * dw * 4;
        for (uint32_t x = 0; x < dw; ++x, o += 4) {
            const float* w = &tx.w[static_cast<size_t>(x) * tx.stride];
            float r = 0, g = 0, b = 0, a = 0;
            for (uint32_t k = 0; k < tx.count[x]; ++k) {
                const uint8_t* px = row + static_cast<size_t>(tx.first[x] + k) * 4;
                const float aa = px[3] * w[k];
                r += px[0] * aa; g += px[1] * aa; b += px[2] * aa; a += aa * 255.0f;
            }
            o[0] = static_cast<uint16_t>(r + 0.5f); o[1] = static_cast<uint16_t>(g + 0.5f); o[2] = static_cast<uint16_t>(b + 0.5f); o[3] = static_cast<uint16_t>(a + 0.5f);
        }
    }
    if (!d.rgba.Alloc(static_cast<size_t>(dw) * dh * 4)) return false;
    for (uint32_t y = 0; y < dh; ++y) {
        const float* w = &ty.w[static_cast<size_t>(y) * ty.stride];
        uint8_t* o = d.rgba.p + static_cast<size_t>(y) * dw * 4;
        for (uint32_t x = 0; x < dw; ++x, o += 4) {
            float r = 0, g = 0, b = 0, a = 0;
            for (uint32_t k = 0; k < ty.count[y]; ++k) {
                const uint16_t* px = t16 + (static_cast<size_t>(ty.first[y] + k) * dw + x) * 4;
                r += px[0] * w[k]; g += px[1] * w[k]; b += px[2] * w[k]; a += px[3] * w[k];
            }
            if (a < 1.0f) { o[0] = o[1] = o[2] = o[3] = 0; continue; }
            const float inv = 255.0f / a;
            o[0] = static_cast<uint8_t>(std::min(255.0f, r * inv + 0.5f));
            o[1] = static_cast<uint8_t>(std::min(255.0f, g * inv + 0.5f));
            o[2] = static_cast<uint8_t>(std::min(255.0f, b * inv + 0.5f));
            o[3] = static_cast<uint8_t>(std::min(255.0f, a / 255.0f + 0.5f));
        }
    }
    d.w = dw;
    d.h = dh;
    return true;
}

} // namespace vgx::hdtex::img

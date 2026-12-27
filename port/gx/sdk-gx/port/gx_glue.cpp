// gx_glue.cpp - drives the vgx front end and GL back end from the Dolphin GX SDK's FIFO bytes, independent of any game.
// The generic core it uses: vgx/vgx/src/*.cpp (except vgx_backend_null.cpp) + vgx/vgx/host/vgx_host_egl.cpp. Pattern from
// Galaxy's tests/bloom_fast_gl_{main,gx}.cpp (the synchronous in-process driver) and platform/src/gx/vgx_galaxy.cpp (Resolve,
// PE hooks, display-copy hook), reduced to what a game without Galaxy's pacing/thread machinery needs.
#include "gxglue.h"
#include "hsd_native.h"
#include "vgx_state.h"
#include "vgx_jobshare.h"   // vgx::share (GXV_JOBSHARE: a thread that waits does the renderer's waiting jobs)
#include "vgx_fepar.h"      // vgx::fepar::SettleSources (GXV_PARDEC: decodes still reading the game's arrays)
#include "vgx_cmd.h"
#include "vgx_hle.h"
#include "vgx_guestmem.h"
#include "vgx_hdtex.h"      // vgx::hdtex::Install (HD texture packs)
#include "port/melee_vgx_defaults.h"   // (melee_vgx_defaults: Melee HD's generic speed switches, groups picked by MP5_VGX_DEFAULTS below)
#include "vgx_twocore.h"   // vgx::two::On (GXV_FE_TWOCORE: FeMain hands the front end whole runs of the published stream)

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <string>
#include <vector>
#include <pthread.h>

#include "port/vita_fastclock.h"   // (port::NapUs)
#include "port/vita_lwcond.h"      // (port::LwMutex / LwCond: native on the console, std:: elsewhere)
#include "vgx_arena.h"
#include "vgx_fesplit.h"     // vgx::split::Counters
#include "../../../include/port/perfwait.h"   // (MP5_PERF: blocked time by cause; off = one load and a branch per wait)
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#endif

extern "C" void port_log(const char* format, ...) __attribute__((weak));   // the platform log (the console build has it; the host harness may not)

#if defined(MELEE_FETWO) && MELEE_FETWO
// GXV_FE_TWOCORE: vgx's second front-end instance (vgx_twocore_b*.cpp, namespace vgxb) is only REFERENCED WEAKLY by the player's side
// (vgx_twocore_impl.h), and a weak reference never pulls a member out of the static archive: the first console build linked without it and logged
// "fetwo: this build has no second instance of the front end".  Galaxy pulls it with --require-defined at its link; here the glue (always linked)
// holds strong references, so any link line works.  -DMELEE_FETWO=1: melee/build/hd/fetwo.patch (gen_ninja.py), sdk-gx/CMakeLists.txt for the host.
extern "C" void vgx2_b_thread_main(void);
extern "C" void vgx2_b_picture_state(const void*, uint32_t, const void*, uint32_t, uint64_t);
extern "C" int vgx2_b_state_objs(void*);
extern "C" const void* const gxglue_fetwo_keep[] __attribute__((used)) = {
    reinterpret_cast<const void*>(&vgx2_b_thread_main), reinterpret_cast<const void*>(&vgx2_b_picture_state), reinterpret_cast<const void*>(&vgx2_b_state_objs)};
#endif

extern "C" void __PortGXFifoFlush(void);
extern "C" void (*__PortGXCopyHook)(void);                          // gx_fifo_gc.c: called by GXCopyDisp (game thread) before it writes the copy
extern "C" int __PortGXFifoMarker(uint32_t kind, uint32_t payload);   // gx_fifo_gc.c: a marker in the stream (0: no linked FIFO to write it into)

extern "C" volatile uint32_t __PortGXPIRegs[0x400], __PortGXCPRegs[0x400], __PortGXPERegs[0x400], __PortGXMEMRegs[0x400];
volatile uint32_t __PortGXPIRegs[0x400], __PortGXCPRegs[0x400], __PortGXPERegs[0x400], __PortGXMEMRegs[0x400];

static std::atomic<uint64_t> gBackNs{0};   // (the back end's thread in the threaded pipeline, the game's otherwise)
static std::atomic<void (*)(int)> gSkinFenceWait{nullptr};   // (MP5 skinning helper: waits for one job; called by the front end at marker op 9)
// GXGLUE_DUMP and GXV_LOG, read once.  The console's newlib getenv walks the whole environment (several hundred GXV_* names once config.txt has
// forwarded them) with strncmp and takes the environment lock: about 2 us a call on the Cortex-A9 (Galaxy TECHNICAL.md, GXV_ENVCACHE), and
// Resolve() runs for every texture bind, palette load, array sync and display list.  gxglue_init() reads GXGLUE_DUMP (Resolve is not reached before
// it); LogEnabled() reads GXV_LOG on its first call (it is called from the vgx code before gxglue_init, and the answer never changes after the
// config has been loaded).  Relaxed atomics: no guard variable, so no `dmb` on the ARM.
static std::atomic<int> gDump{0};
namespace vgx {
bool LogEnabled() {
    static std::atomic<int> v{-1};
    int x = v.load(std::memory_order_relaxed);
    if (__builtin_expect(x < 0, 0)) { x = std::getenv("GXV_LOG") != nullptr ? 1 : 0; v.store(x, std::memory_order_relaxed); }
    return x != 0;
}
void SubmitToBackend(CmdBuf& b) {
    if (gDump.load(std::memory_order_relaxed)) {
        for (size_t i = 0; i < b.cmds.size(); ++i) {
            const Cmd& c = b.cmds[i];
            if (c.type == CMD_DRAW) {
                const DrawRec& d = b.draws[c.arg];
                std::fprintf(stderr, "  %3u draw: %u idx, ex %d,%d %dx%d, blend %u zt %u tex %u\n", static_cast<unsigned>(i), d.idxCount, d.exX, d.exY, d.exW, d.exH, d.rs.blend, d.rs.depthTest, d.texMask ? d.tex[0].texId : 0u);
            } else std::fprintf(stderr, "  %3u command %u\n", static_cast<unsigned>(i), static_cast<unsigned>(c.type));
        }
    }
    const auto t0 = port::SteadyNow();
    backend::Execute(b);
    gBackNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow() - t0).count()), std::memory_order_relaxed);
}
} // namespace vgx

extern "C" void gxglue_fatal(const char* msg) {
    std::fprintf(stderr, "gxglue: fatal: %s\n", msg);
    std::abort();
}

// ------------------------------------------------------------------------------------------------ memory regions
namespace {
struct Region { uint8_t* host; uint32_t size, phys; };
constexpr int kMaxRegions = 256;
static_assert(kMaxRegions <= 256, "4-entry MRU packs region indices into uint8_t");
constexpr uint32_t kPhysLimit = 64u << 20;   // the registers' 21-bit (address >> 5) fields
Region sReg[kMaxRegions];
int sRegN;
std::atomic<int> sRegPub{0};   // regions the front end's thread may look at (release / acquire with add())
std::atomic<uint32_t> sResMru{0x03020100u};  // 4-entry MRU packed as bytes (0 = newest)
uint32_t sPhysNext = 0x00010000;             // 0 stays "no image"
bool sAuto;
Region* sLast;
bool sGuestBanks = true;

const Region* ResolveRegion(uint32_t addr, int n) {
    if (__builtin_expect(n <= 0, 0)) return nullptr;
    const uint32_t mru = sResMru.load(std::memory_order_relaxed);
    const uint8_t i0 = static_cast<uint8_t>(mru);
    if (__builtin_expect(i0 < n && addr - sReg[i0].phys < sReg[i0].size, 1)) return &sReg[i0];
    const uint8_t i1 = static_cast<uint8_t>(mru >> 8);
    if (i1 < n && addr - sReg[i1].phys < sReg[i1].size) {
        sResMru.store((mru & 0xFFFF0000u) | (static_cast<uint32_t>(i0) << 8) | i1, std::memory_order_relaxed);
        return &sReg[i1];
    }
    const uint8_t i2 = static_cast<uint8_t>(mru >> 16);
    if (i2 < n && addr - sReg[i2].phys < sReg[i2].size) {
        sResMru.store((mru & 0xFF000000u) | (static_cast<uint32_t>(i1) << 16) | (static_cast<uint32_t>(i0) << 8) | i2, std::memory_order_relaxed);
        return &sReg[i2];
    }
    const uint8_t i3 = static_cast<uint8_t>(mru >> 24);
    if (i3 < n && addr - sReg[i3].phys < sReg[i3].size) {
        sResMru.store((static_cast<uint32_t>(i2) << 24) | (static_cast<uint32_t>(i1) << 16) | (static_cast<uint32_t>(i0) << 8) | i3, std::memory_order_relaxed);
        return &sReg[i3];
    }
    // add() allocates phys monotonically from sPhysNext, so sReg[0..n-1] is sorted by phys ascending.
    int lo = 0, hi = n;
    while (lo < hi) {
        const int mid = lo + ((hi - lo) >> 1);
        if (sReg[mid].phys <= addr) lo = mid + 1;
        else hi = mid;
    }
    const int idx = lo - 1;
    if (idx >= 0) {
        const uint32_t off = addr - sReg[idx].phys;
        if (off < sReg[idx].size) {
            sResMru.store(((mru << 8) & 0xFFFFFF00u) | static_cast<uint32_t>(idx), std::memory_order_relaxed);
            return &sReg[idx];
        }
    }
    return nullptr;
}

Region* find(uintptr_t p) {
    if (sLast && p - reinterpret_cast<uintptr_t>(sLast->host) < sLast->size) return sLast;
    for (int i = 0; i < sRegN; ++i)
        if (p - reinterpret_cast<uintptr_t>(sReg[i].host) < sReg[i].size) return sLast = &sReg[i];
    return nullptr;
}
uint32_t add(void* host, uint32_t size, bool track) {
    if (sRegN >= kMaxRegions || !size) return 0xFFFFFFFFu;
    const uint32_t phys = (sPhysNext + 31u) & ~31u;
    if (phys + size > kPhysLimit) return 0xFFFFFFFFu;
    sReg[sRegN++] = Region{static_cast<uint8_t*>(host), size, phys};
    sRegPub.store(sRegN, std::memory_order_release);
    sPhysNext = phys + ((size + 0xFFFu) & ~0xFFFu);
    if (track && sGuestBanks) vgx::hle::RegisterGuestRam(host, size);
    return phys;
}
// Not registered: map a window (1 MiB aligned) around the pointer, clipped against neighbours.
Region* autoMap(uintptr_t p) {
    uintptr_t lo = p & ~uintptr_t(0xFFFFF), hi = lo + 0x100000;
    for (int i = 0; i < sRegN; ++i) {
        const uintptr_t a = reinterpret_cast<uintptr_t>(sReg[i].host), b = a + sReg[i].size;
        if (a < hi && b > lo) { if (b <= p) lo = b > lo ? b : lo; else hi = a < hi ? a : hi; }
    }
    if (add(reinterpret_cast<void*>(lo), static_cast<uint32_t>(hi - lo), true) == 0xFFFFFFFFu) return nullptr;
    sLast = &sReg[sRegN - 1];
    return sLast;
}
// 4 KiB page bitmap over logical physical space (64 MiB -> 16384 pages = 2 KiB) tracking pages ever passed to port_host_to_phys.
// Any freed block with no touched pages was never referenced by GX (e.g. HEAP_DVD / audio / decode buffers) and needs no WaitFeIdle().
constexpr uint32_t kGxTouchShift = 12u;
constexpr uint32_t kGxTouchPages = kPhysLimit >> kGxTouchShift;
uint64_t sGxTouchedPages[kGxTouchPages >> 6];

inline void MarkGxTouchedPhys(uint32_t phys) {
    const uint32_t pg = phys >> kGxTouchShift;
    if (pg < kGxTouchPages) {
        const uint64_t bit = 1ull << (pg & 63u);
        uint64_t& word = sGxTouchedPages[pg >> 6];
        if (__builtin_expect((word & bit) == 0, 0)) word |= bit;
    }
}

bool RangeTouchedByGx(const void* p, size_t n) {
    if (!p || !n) return false;
    const uintptr_t a = reinterpret_cast<uintptr_t>(p);
    const uintptr_t b = (a + n > a) ? (a + n) : ~uintptr_t(0);
    for (int i = 0; i < sRegN; ++i) {
        const uintptr_t rLo = reinterpret_cast<uintptr_t>(sReg[i].host);
        const uintptr_t rHi = rLo + sReg[i].size;
        if (b <= rLo || a >= rHi) continue;
        const uintptr_t lo = a > rLo ? a : rLo;
        const uintptr_t hi = b < rHi ? b : rHi;
        const uint32_t physLo = sReg[i].phys + static_cast<uint32_t>(lo - rLo);
        const uint32_t physHi = sReg[i].phys + static_cast<uint32_t>(hi - rLo);
        const uint32_t pg0 = physLo >> kGxTouchShift;
        uint32_t pg1 = (physHi - 1u) >> kGxTouchShift;
        if (pg1 >= kGxTouchPages) pg1 = kGxTouchPages - 1u;
        if (pg0 > pg1) continue;
        const uint32_t w0 = pg0 >> 6, w1 = pg1 >> 6;
        if (w0 == w1) {
            const uint32_t cnt = pg1 - pg0 + 1u;
            const uint64_t mask = (cnt == 64u) ? ~0ull : (((1ull << cnt) - 1ull) << (pg0 & 63u));
            if (sGxTouchedPages[w0] & mask) return true;
        } else {
            if (sGxTouchedPages[w0] & (~0ull << (pg0 & 63u))) return true;
            for (uint32_t w = w0 + 1u; w < w1; ++w) {
                if (sGxTouchedPages[w]) return true;
            }
            const uint32_t tailBits = (pg1 & 63u) + 1u;
            const uint64_t lastMask = (tailBits == 64u) ? ~0ull : ((1ull << tailBits) - 1ull);
            if (sGxTouchedPages[w1] & lastMask) return true;
        }
    }
    return false;
}

void ClearRangeTouchedByGx(const void* p, size_t n) {
    if (!p || !n) return;
    const uintptr_t a = reinterpret_cast<uintptr_t>(p);
    const uintptr_t b = (a + n > a) ? (a + n) : ~uintptr_t(0);
    for (int i = 0; i < sRegN; ++i) {
        const uintptr_t rLo = reinterpret_cast<uintptr_t>(sReg[i].host);
        const uintptr_t rHi = rLo + sReg[i].size;
        if (b <= rLo || a >= rHi) continue;
        const uintptr_t lo = a > rLo ? a : rLo;
        const uintptr_t hi = b < rHi ? b : rHi;
        const uint32_t physLo = sReg[i].phys + static_cast<uint32_t>(lo - rLo);
        const uint32_t physHi = sReg[i].phys + static_cast<uint32_t>(hi - rLo);
        // Only clear strictly interior 4 KiB pages so partial boundary pages shared with live neighbors stay conservative.
        const uint32_t pg0 = (physLo + 4095u) >> kGxTouchShift;
        uint32_t pg1Excl = physHi >> kGxTouchShift;
        if (pg1Excl > kGxTouchPages) pg1Excl = kGxTouchPages;
        if (pg0 >= pg1Excl) continue;
        const uint32_t pg1 = pg1Excl - 1u;
        const uint32_t w0 = pg0 >> 6, w1 = pg1 >> 6;
        if (w0 == w1) {
            const uint32_t cnt = pg1 - pg0 + 1u;
            const uint64_t mask = (cnt == 64u) ? ~0ull : (((1ull << cnt) - 1ull) << (pg0 & 63u));
            sGxTouchedPages[w0] &= ~mask;
        } else {
            sGxTouchedPages[w0] &= ~(~0ull << (pg0 & 63u));
            for (uint32_t w = w0 + 1u; w < w1; ++w) sGxTouchedPages[w] = 0;
            const uint32_t tailBits = (pg1 & 63u) + 1u;
            const uint64_t lastMask = (tailBits == 64u) ? ~0ull : ((1ull << tailBits) - 1ull);
            sGxTouchedPages[w1] &= ~lastMask;
        }
    }
}
} // namespace

extern "C" uint32_t gxglue_add_region(void* host, uint32_t size) { return add(host, size, true); }

extern "C" uint32_t port_host_to_phys(const void* p) {
    if (!p) return 0;
    Region* r = find(reinterpret_cast<uintptr_t>(p));
    if (!r && sAuto) r = autoMap(reinterpret_cast<uintptr_t>(p));
    if (!r) {
        std::fprintf(stderr, "gxglue: pointer %p given to GX is in no registered region (gxglue_add_region / auto_regions)\n", p);
        std::abort();
    }
    const uint32_t phys = r->phys + static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(p) - r->host);
    MarkGxTouchedPhys(phys);
    return phys;
}
extern "C" void* port_phys_to_host(uint32_t phys) {
    const int n = sRegPub.load(std::memory_order_acquire);
    const Region* r = ResolveRegion(phys, n);
    return r ? r->host + (phys - r->phys) : nullptr;
}

namespace {
const uint8_t* Resolve(uint32_t addr, uint32_t* avail) {
    *avail = 0;
    addr &= 0x3FFFFFFFu;
    if (__builtin_expect(gDump.load(std::memory_order_relaxed) != 0, 0)) std::fprintf(stderr, "resolve %08x\n", addr);
    const int n = sRegPub.load(std::memory_order_acquire);   // (the front end's thread: the regions the game thread has published)
    const Region* r = ResolveRegion(addr, n);
    if (!r) return nullptr;
    const uint32_t off = addr - r->phys;
    *avail = r->size - off;
    return r->host + off;
}

// ------------------------------------------------------------------------------------------------ array byte order
std::atomic<uint8_t> sArrayLE[16];   // (written by the front end at the marker, or by the game thread when no FIFO is linked)
}   // (leave the anonymous namespace: an extern "C" object declared inside it gets internal C++ linkage with GCC 15)
extern "C" uint8_t __PortGXShLive;
namespace {
static uint8_t sArraySent[16];   // fecut: 0 unknown, 1 big, 2 little: what the stream last carried (the register shadow forgets it with everything else)
extern "C" void gxglue_array_le_forget(void) { std::memset(sArraySent, 0, sizeof sArraySent); }
static bool ArrayLeSkipSame() {
    static std::atomic<int> v{-1};
    int x = v.load(std::memory_order_relaxed);
    if (__builtin_expect(x < 0, 0)) {
        const char* e = std::getenv("MELEE_GX_ARRAYLE_SAME");
        x = !(e && *e && std::atoi(e) == 0) ? 1 : 0;
        v.store(x, std::memory_order_relaxed);
    }
    return x != 0;
}
bool ArrayLE(int n) { return sArrayLE[n & 15].load(std::memory_order_relaxed) != 0; }

// ------------------------------------------------------------------------------------------------ the pipeline's mode
// MELEE_VGX_THREADS: 0 the front end and back end run inline on the game thread (inside GXFlush, as before); 1 the game thread only writes the
// FIFO: the front end runs on its own thread, the back end on a third, the interrupts the stream raises (PE finish / token) are delivered to the
// game thread when it waits for them or at the platform's interrupt points; 2 as 1, but every GXFlush waits for the front end and delivers the
// interrupts there (the order of events of mode 0, with the back end still on its own thread): same pictures as mode 0, for tests.
// Default: 1 on the console, 0 elsewhere.
int sMode = -1;
int Mode() {
    if (sMode < 0) {
#if defined(__VGX_VITA__) || defined(__vita__)
        long v = 1;
#else
        long v = 0;
#endif
        if (const char* e = std::getenv("MELEE_VGX_THREADS")) if (*e) v = std::strtol(e, nullptr, 0);
        sMode = v <= 0 ? 0 : v >= 2 ? 2 : 1;
    }
    return sMode;
}
bool Threaded() { return Mode() != 0; }

port::LwMutex& sMtx = *new port::LwMutex("gxglue_m");      // (never destroyed: the threads may still wait on them when the process exits)
port::LwCond& sCvGame = *new port::LwCond(sMtx, "gxglue_c");  // (the game thread's waits: ring space, the segment, the tail, events, the drain; and the main thread at the back end's start)
// GXV_GLUE_SPLITCV (default 1; 0: one condition variable for every wait, as before): a wake-up goes to the thread that waits for what changed, not to all three.
static bool SplitCv() { const char* e = std::getenv("GXV_GLUE_SPLITCV"); return !(e && *e && std::atoi(e) == 0); }
port::LwCond& sCvFe = SplitCv() ? *new port::LwCond(sMtx, "gxglue_fe") : sCvGame;     // the front end waits for published chunks
port::LwCond& sCvBe = SplitCv() ? *new port::LwCond(sMtx, "gxglue_be") : sCvGame;     // the back end waits for frames
port::LwCond& sCvFree = SplitCv() ? *new port::LwCond(sMtx, "gxglue_fr") : sCvGame;   // the front end waits for an empty buffer

// GXV_GLUE_SPSC (default 1; 0: fallback to sMtx + split CVs): lock-free SPSC rings for the 3 hot channels
// (Core 0->2 chunk ring, Core 2->0 IRQ event ring, Core 2<->1 frame job / free buffer rings).
bool SpscOn() {
    static std::atomic<int> v{-1};
    int x = v.load(std::memory_order_relaxed);
    if (__builtin_expect(x < 0, 0)) {
        const char* e = std::getenv("GXV_GLUE_SPSC");
        x = (e && *e && std::atoi(e) == 0) ? 0 : 1;
        v.store(x, std::memory_order_relaxed);
    }
    return x != 0;
}

struct SpscWake {
    alignas(64) std::atomic<uint32_t> sleeping{0};
    port::LwMutex mtx{"gxglue_wm"};
    port::LwCond cv{mtx, "gxglue_wc"};
#ifdef __vita__
    SceUID sem = -1;
    void Init(const char* name) {
        if (sem < 0) sem = sceKernelCreateSema(name, 0, 0, 1, nullptr);
        std::fprintf(stderr, "gxglue: sema %s = 0x%08X\n", name, static_cast<unsigned>(sem));   // (names the waitId of [WATCHDOG] / sampler wait lines)
    }
#else
    void Init(const char*) {}
#endif
    void WakeIfSleeping() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        if (sleeping.load(std::memory_order_relaxed)) {
#ifdef __vita__
            if (sem >= 0) { sceKernelSignalSema(sem, 1); return; }
#endif
            std::lock_guard<port::LwMutex> lk(mtx);
            cv.notify_all();
        }
    }
    void ForceWake() {
#ifdef __vita__
        if (sem >= 0) { sceKernelSignalSema(sem, 1); return; }
#endif
        std::lock_guard<port::LwMutex> lk(mtx);
        cv.notify_all();
    }
    template <class Pred>
    void WaitMs(uint32_t ms, Pred ready) { WaitUs(ms * 1000u, ready); }
    template <class Pred>
    void WaitUs(uint32_t us, Pred ready) {
        if (ready()) return;
        sleeping.store(1, std::memory_order_seq_cst);
        if (!ready()) {
#ifdef __vita__
            if (sem >= 0) {
                SceUInt to = us;
                sceKernelWaitSema(sem, 1, &to);
            } else
#endif
            {
                std::unique_lock<port::LwMutex> lk(mtx);
                if (!ready()) cv.wait_for(lk, std::chrono::microseconds(us));
            }
        }
        sleeping.store(0, std::memory_order_relaxed);
    }
};
SpscWake* sWakeGame = new SpscWake();
SpscWake* sWakeFe = new SpscWake();
SpscWake* sWakeBe = new SpscWake();
SpscWake* sWakeFree = new SpscWake();
std::atomic<bool> sStopAt{false};

// (GXV_JOBSHARE) A turn of a loop that waits for `ready`: one of the renderer's waiting jobs when there is one, else a sleep, short while a picture is being
// made (nobody signals a job: the sleeper looks for itself). The caller's loop tests again.
template <class Pred> void WaitOrHelp(SpscWake* w, vgx::share::Who who, Pred ready) {
    if (!vgx::share::Helps(who)) { w->WaitMs(2, ready); return; }
    if (ready() || vgx::share::RunOne(who) || vgx::share::HelpCopy()) return;
    w->WaitUs(vgx::share::Active() ? vgx::share::kNapUs : vgx::share::kIdleNapUs, ready);
}

void (*sThreadInit)(int role) = nullptr;                    // (the host's placement: role 0 front end, 1 back end)

// ------------------------------------------------------------------------------------------------ interrupts
gxglue_irq_handler sIrq[0x20];
void Raise(int irq) { if (sIrq[irq]) sIrq[irq](static_cast<int16_t>(irq), nullptr); }

// Threaded: the front end queues what the stream raised (in the stream's order); the game thread runs the handlers.
struct Evt { uint16_t irq, token; uint8_t interrupt; };
std::deque<Evt> sEvtQ;             // (under sMtx when GXV_GLUE_SPSC=0)
std::atomic<uint32_t> sEvtPending{0};
constexpr uint32_t kEvtRing = 1024;
Evt sEvtRing[kEvtRing];
alignas(64) std::atomic<uint32_t> sEvtHead{0};
alignas(64) std::atomic<uint32_t> sEvtTail{0};

void PushEvt(uint16_t irq, uint16_t token, bool interrupt) {
    if (SpscOn()) {
        const uint32_t h = sEvtHead.load(std::memory_order_relaxed);
        while (h - sEvtTail.load(std::memory_order_acquire) >= kEvtRing) {
            if (sStopAt.load(std::memory_order_acquire)) return;
            sWakeGame->ForceWake();
            port::NapUs(50);
        }
        sEvtRing[h & (kEvtRing - 1)] = Evt{irq, token, static_cast<uint8_t>(interrupt)};
        sEvtHead.store(h + 1u, std::memory_order_release);
        sWakeGame->WakeIfSleeping();
        return;
    }
    std::unique_lock<port::LwMutex> lk(sMtx);
    sEvtQ.push_back(Evt{irq, token, static_cast<uint8_t>(interrupt)});
    sEvtPending.store(static_cast<uint32_t>(sEvtQ.size()), std::memory_order_release);
    sCvGame.notify_all();
}
void PeFinish() { if (Threaded()) PushEvt(0x13, 0, true); else Raise(0x13); }
void PeToken(uint16_t token, bool interrupt) {
    if (Threaded()) { PushEvt(0x12, token, interrupt); return; }
    reinterpret_cast<volatile uint16_t*>(__PortGXPERegs)[7] = token;
    if (interrupt) Raise(0x12);
}

// ------------------------------------------------------------------------------------------------ frames / capture
bool sCapWanted;                       // (inline: a picture is wanted from the next display copy)
std::string* sCapPath;
std::atomic<uint64_t> sFrames{0};
std::vector<uint8_t> sLastFrame;
int sLastW, sLastH;
std::atomic<uint64_t> sFeNs{0}, sBytes{0};
std::atomic<uint64_t> sFeBufNs{0};          // of sFeNs: waiting for the back end to give a command buffer back
std::deque<std::string> sCapQueue;     // (under sMtx) screenshot requests the game made, in order; each has a marker in the stream
std::string* sFeCap = nullptr;         // (under sMtx) threaded: the request the front end has reached; the next picture it hands over carries it

void WritePng(const char* path, const uint8_t* rgba, int w, int h);

// What the game thread knew about a picture when it wrote the display copy (gxglue_tag_picture): the platform's per-picture facts (the widescreen
// shape, a movie overlay) that the back end's present hook needs about THIS picture, not about whatever the game is doing by then.
struct Tag { uint32_t flags = 0; void* ptr = nullptr; uint32_t due = 0, start = 0, seq = 0; bool timed = false; };   // the refresh the picture's step was due on / began on; its number
std::deque<Tag> sTagQ;                 // (under sMtx) tags the game wrote, in order; each has a marker in the stream
bool sSplitting = false;                // (readback2) front end thread: FrontSplit is handing a buffer over
Tag sFeTag;                            // the tag the front end has reached (front end thread; inline: the game's); the picture it hands over takes it
Tag sBeTag;                            // the tag of the picture the back end is drawing (back end thread only; inline: unused)
struct Range { const void* p; size_t n; };
std::deque<Range> sFreeQ;              // (under sMtx) heap frees the game made, in order; each has a marker in the stream

// A frame buffer on its way to the back end (threaded).
struct Job { vgx::CmdBuf* buf; std::string* cap; Tag tag; };
std::vector<vgx::CmdBuf*> sFree;       // (under sMtx when GXV_GLUE_SPSC=0) empty buffers the front end may take
std::deque<Job> sJobs;                 // (under sMtx when GXV_GLUE_SPSC=0) frames waiting for the back end
constexpr uint32_t kJobRing = 8;       // depth <= 6 < 8
vgx::CmdBuf* sFreeRing[kJobRing];
Job sJobRing[kJobRing];
alignas(64) std::atomic<uint32_t> sFreeHead{0};
alignas(64) std::atomic<uint32_t> sFreeTail{0};
alignas(64) std::atomic<uint32_t> sJobHead{0};
alignas(64) std::atomic<uint32_t> sJobTail{0};
alignas(64) std::atomic<bool> sBeBusyAt{false};
std::atomic<bool> sBeStartedAt{false};
bool sBeBusy;
bool sBeStarted, sBeOk;
uint64_t sBeFrames;

bool sTagCheck;                        // gxglue_tag_selftest: every picture's tag must arrive with that picture, in order
uint32_t sTagExpect, sTagBad;

// E3 (host pictures): MP5_HOST_PRESENT=1 makes the screenshot what the Vita screen shows: always 960x544; a picture tagged wide (bit 0) fills it, a 4:3 one is
// centred (726x544) with the pillar bars (bit 1 forces black bars; else port_present_pillar_style: edge-extend + vertical blur + darkened, or black).
extern "C" int port_present_pillar_style(void) __attribute__((weak));
extern "C" int port_present_is_pillar_black(void) __attribute__((weak));
std::vector<uint8_t> ComposeHostPicture(const std::vector<uint8_t>& px, int w, int h, bool wide, bool pillarBlack, int& ow, int& oh) {
    constexpr int kW = 960, kH = 544, kPicW = (kH * 4 + 1) / 3, kPicX = (kW - kPicW) / 2;
    ow = kW; oh = kH;
    std::vector<uint8_t> o(static_cast<size_t>(kW) * kH * 4, 0);
    const int dx0 = wide ? 0 : kPicX, dw = wide ? kW : kPicW;
    for (int y = 0; y < kH; ++y) {
        const float fy = (y + 0.5f) * h / kH - 0.5f;
        const int y0 = fy < 0 ? 0 : static_cast<int>(fy), y1 = y0 + 1 < h ? y0 + 1 : y0;
        const float ty = fy < 0 ? 0.f : fy - y0;
        for (int x = 0; x < dw; ++x) {
            const float fx = (x + 0.5f) * w / dw - 0.5f;
            const int x0 = fx < 0 ? 0 : static_cast<int>(fx), x1 = x0 + 1 < w ? x0 + 1 : x0;
            const float tx = fx < 0 ? 0.f : fx - x0;
            uint8_t* d = &o[(static_cast<size_t>(y) * kW + dx0 + x) * 4];
            for (int c = 0; c < 3; ++c) {
                const float a = px[(static_cast<size_t>(y0) * w + x0) * 4 + c] * (1 - tx) + px[(static_cast<size_t>(y0) * w + x1) * 4 + c] * tx;
                const float b = px[(static_cast<size_t>(y1) * w + x0) * 4 + c] * (1 - tx) + px[(static_cast<size_t>(y1) * w + x1) * 4 + c] * tx;
                d[c] = static_cast<uint8_t>(a * (1 - ty) + b * ty + 0.5f);
            }
            d[3] = 255;
        }
    }
    for (size_t i = 3; i < o.size(); i += 4) o[i] = 255;
    if (!wide && !pillarBlack && (!port_present_pillar_style || port_present_pillar_style() == 1)) {
        // edge-extend: each bar row takes the picture's outer columns of that row, blurred vertically (radius 14), darkened, fading to black at the outer screen edge
        for (int side = 0; side < 2; ++side) {
            const int srcX = side == 0 ? kPicX : kPicX + kPicW - 1;
            for (int y = 0; y < kH; ++y) {
                float acc[3] = {0, 0, 0};
                int n = 0;
                for (int k = -14; k <= 14; ++k) {
                    const int yy = y + k < 0 ? 0 : (y + k >= kH ? kH - 1 : y + k);
                    for (int c = 0; c < 3; ++c) acc[c] += o[(static_cast<size_t>(yy) * kW + srcX) * 4 + c];
                    ++n;
                }
                for (int x = 0; x < kPicX; ++x) {
                    const int px_ = side == 0 ? x : kPicX + kPicW + x;
                    const float dist = side == 0 ? static_cast<float>(kPicX - x) / kPicX : static_cast<float>(x + 1) / kPicX;   // 0 at the picture, 1 at the screen edge
                    const float k = 0.6f * (1.0f - 0.55f * dist);
                    uint8_t* d = &o[(static_cast<size_t>(y) * kW + px_) * 4];
                    for (int c = 0; c < 3; ++c) d[c] = static_cast<uint8_t>(acc[c] / n * k);
                }
            }
        }
    }
    return o;
}

// Writes the picture the back end just drew (threaded: on the back end's thread; inline: on the game's).
void KeepPicture(std::string* cap) {
    if (sTagCheck) {
        const Tag& t = Threaded() ? sBeTag : sFeTag;
        if (t.flags != ++sTagExpect) { if (++sTagBad <= 5) std::fprintf(stderr, "gxglue: TAG MISMATCH: picture %u carries tag %u\n", sTagExpect, t.flags); sTagExpect = t.flags; }
    }
    int w = 0, h = 0;
    const std::vector<uint8_t>& px = vgx::backend::LastDisplayCopy(w, h);
    if (w > 0 && h > 0) { sLastFrame = px; sLastW = w; sLastH = h; }
    if (cap && w > 0 && h > 0) {
        std::vector<uint8_t> o(px);
        for (size_t i = 3; i < o.size(); i += 4) o[i] = 255;
        static std::atomic<int> sCompose{-1};
        int compose = sCompose.load(std::memory_order_relaxed);
        if (__builtin_expect(compose < 0, 0)) {
            compose = std::getenv("MP5_HOST_PRESENT") != nullptr ? 1 : 0;
            sCompose.store(compose, std::memory_order_relaxed);
        }
        if (compose) {
            const Tag& t = Threaded() ? sBeTag : sFeTag;
            int ow = 0, oh = 0;
            const std::vector<uint8_t> c = ComposeHostPicture(o, w, h, (t.flags & 1u) != 0, (t.flags & 2u) != 0, ow, oh);
            WritePng(cap->c_str(), c.data(), ow, oh);
        } else {
            WritePng(cap->c_str(), o.data(), w, h);
        }
    }
}

void FrameSink(vgx::CmdBuf& buf) {
    if (SpscOn()) {
        const uint32_t ft = sFreeTail.load(std::memory_order_relaxed);
        if (sFreeHead.load(std::memory_order_acquire) == ft) {
            const uint64_t pw = port_perf_begin();
            const auto w0 = port::SteadyNow();
            while (sFreeHead.load(std::memory_order_acquire) == ft) {
                sWakeFree->WaitMs(2, [ft] { return sFreeHead.load(std::memory_order_acquire) != ft; });
            }
            sFeBufNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow() - w0).count()), std::memory_order_relaxed);
            port_perf_end(PW_FE_BUF, pw);
        }
        vgx::CmdBuf* b = sFreeRing[ft & (kJobRing - 1)];
        sFreeTail.store(ft + 1u, std::memory_order_release);
        std::swap(*b, buf);
        const Job j{b, sSplitting ? nullptr : sFeCap, sSplitting ? Tag() : sFeTag};
        if (!sSplitting) { sFeCap = nullptr; sFeTag = Tag(); } // (readback2: a buffer that ends inside the picture carries neither the capture request nor the tag)
        const uint32_t jh = sJobHead.load(std::memory_order_relaxed);
        sJobRing[jh & (kJobRing - 1)] = j;
        sJobHead.store(jh + 1u, std::memory_order_release);
        sWakeBe->WakeIfSleeping();
        return;
    }
    std::unique_lock<port::LwMutex> lk(sMtx);
    while (sFree.empty()) sCvFree.wait_for(lk, std::chrono::milliseconds(2));
    vgx::CmdBuf* b = sFree.back();
    sFree.pop_back();
    std::swap(*b, buf);
    Job j{b, sSplitting ? nullptr : sFeCap, sSplitting ? Tag() : sFeTag};
    if (!sSplitting) { sFeCap = nullptr; sFeTag = Tag(); }
    sJobs.push_back(j);
    sCvBe.notify_all();
}

extern "C" void port_autoq_front_picture(void) __attribute__((weak));

void DisplayCopy() {
    vgx::FrontPresent(false, nullptr);   // (threaded: hands the picture to FrameSink; inline: presents it, with sFeTag)
    sFrames.fetch_add(1, std::memory_order_relaxed);
    if (Threaded()) {
        if (port_autoq_front_picture) port_autoq_front_picture();
        return;
    }
    int w = 0, h = 0;
    vgx::backend::LastDisplayCopy(w, h);
    KeepPicture(sCapWanted ? sCapPath : nullptr);
    sFeTag = Tag();
    if (sCapWanted && w > 0 && h > 0) {
        sCapWanted = false;
        vgx::backend::RequestCapture(false);
    }
}

// An EFB copy (shadow / reflection / water capture) wins over the guest bytes at its address, so it must die with the buffer it was made for.
// Front-end thread (or the game thread when no front-end thread exists).
static void FreeCopiesIn(const void* p, size_t n) {
    if (!p || !n) return;
    const char* lo = static_cast<const char*>(p);
    const unsigned dropped = vgx::CopyTexturesInRange(lo, lo + n, true);
    static std::atomic<int> sLog{-1};
    int log = sLog.load(std::memory_order_relaxed);
    if (__builtin_expect(log < 0, 0)) {
        log = std::getenv("MP5_COPYFREE_LOG") != nullptr ? 1 : 0;
        sLog.store(log, std::memory_order_relaxed);
    }
    if (log && dropped) std::fprintf(stderr, "[copyfree] block %p+%u freed: %u EFB-copy texture(s) dropped\n", p, static_cast<unsigned>(n), dropped);
}

// The host's ordered metadata (GuestHooks::hostMarker), on the front end's thread. op 0: a vertex array's byte order; op 1: a screenshot request;
// op 2: the picture tag of the display copy that follows; op 3: a heap block was freed (its cache entries are stale from here on).
void HostMarker(uint32_t payload) {
    const uint32_t op = (payload >> 8) & 0xFF, arg = payload & 0xFF;
    if (op == 0) {
        // (fecut, MELEE_GX_ARRAYLE_SAME=0 restores the old behaviour: the arrays are re-synced only when the byte order of the array really changed)
        const uint8_t le = static_cast<uint8_t>((arg >> 4) & 1);
        const bool changed = sArrayLE[arg & 15].load(std::memory_order_relaxed) != le;
        sArrayLE[arg & 15].store(le, std::memory_order_relaxed);
        if (changed || !ArrayLeSkipSame()) vgx::g.cpArrayStale |= static_cast<uint16_t>(1u << (arg & 15));
    } else if (op == 2) {
        std::unique_lock<port::LwMutex> lk(sMtx);
        if (sTagQ.empty()) return;
        sFeTag = sTagQ.front();
        sTagQ.pop_front();
    } else if (op == 3) {
        Range r;
        {
            std::unique_lock<port::LwMutex> lk(sMtx);
            if (sFreeQ.empty()) return;
            r = sFreeQ.front();
            sFreeQ.pop_front();
        }
        vgx::hle::NotifyGuestWrite(r.p, static_cast<uint32_t>(r.n > 0xFFFFFFF0u ? 0xFFFFFFF0u : r.n));
        FreeCopiesIn(r.p, r.n);
    } else if (op == 4) {
        // a big block's free (its cache entries were already invalidated by the game thread): only the EFB-copy textures in it die here, in stream order
        Range r;
        {
            std::unique_lock<port::LwMutex> lk(sMtx);
            if (sFreeQ.empty()) return;
            r = sFreeQ.front();
            sFreeQ.pop_front();
        }
        FreeCopiesIn(r.p, r.n);
    } else if (op == 5) {
        // overlay killed: every EFB-copy texture goes (the new overlay's captures are made anew; a stale one must never shadow a texture)
        const unsigned dropped = vgx::CopyTexturesInRange(reinterpret_cast<const void*>(uintptr_t(1)), reinterpret_cast<const void*>(~uintptr_t(0)), true);
        if (dropped && std::getenv("MP5_COPYFREE_LOG")) std::fprintf(stderr, "[copyfree] overlay reset: %u EFB-copy texture(s) dropped\n", dropped);
    } else if (op == 6) {
        vgx::CpuCopyMarker(); // (readback1: the next EFB copy is read by the CPU)
    } else if (op == 8) {
        vgx_skip_draws = static_cast<int>(arg); // (MP5 undrawn steps)
    } else if (op == 9) {
        if (auto* wait = gSkinFenceWait.load(std::memory_order_acquire)) wait(static_cast<int>(arg)); // the vertices the next draws read are still being skinned
    } else if (op == 7) {
        sSplitting = true;
        vgx::FrontSplit();
        sSplitting = false; // (readback2: the game waits for the marked copies recorded so far: the picture's commands up to here run now)
    } else if (op == 1) {
        std::unique_lock<port::LwMutex> lk(sMtx);
        if (sCapQueue.empty()) return;
        std::string path = sCapQueue.front();
        sCapQueue.pop_front();
        if (Threaded()) {
            delete sFeCap;
            sFeCap = new std::string(path);
        } else {
            delete sCapPath;
            sCapPath = new std::string(path);
            sCapWanted = true;
            lk.unlock();
            vgx::backend::RequestCapture(true);
        }
    }
}

// minimal PNG writer (stored deflate blocks: no zlib needed)
uint32_t crcT[256];
uint32_t crc32(uint32_t c, const uint8_t* p, size_t n) {
    if (!crcT[1]) for (uint32_t i = 0; i < 256; ++i) { uint32_t v = i; for (int k = 0; k < 8; ++k) v = v & 1 ? 0xEDB88320u ^ (v >> 1) : v >> 1; crcT[i] = v; }
    c = ~c;
    while (n--) c = crcT[(c ^ *p++) & 255] ^ (c >> 8);
    return ~c;
}
void put32(std::vector<uint8_t>& v, uint32_t x) { for (int i = 3; i >= 0; --i) v.push_back(uint8_t(x >> (i * 8))); }
void chunk(FILE* f, const char* type, const std::vector<uint8_t>& d) {
    std::vector<uint8_t> b; put32(b, uint32_t(d.size()));
    b.insert(b.end(), type, type + 4); b.insert(b.end(), d.begin(), d.end());
    put32(b, crc32(0, b.data() + 4, b.size() - 4));
    std::fwrite(b.data(), 1, b.size(), f);
}
void WritePng(const char* path, const uint8_t* rgba, int w, int h) {
    FILE* f = std::fopen(path, "wb");
    if (!f) return;
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    std::fwrite(sig, 1, 8, f);
    std::vector<uint8_t> ihdr; put32(ihdr, w); put32(ihdr, h);
    ihdr.insert(ihdr.end(), {8, 6, 0, 0, 0});
    chunk(f, "IHDR", ihdr);
    std::vector<uint8_t> raw;
    for (int y = 0; y < h; ++y) { raw.push_back(0); raw.insert(raw.end(), rgba + size_t(y) * w * 4, rgba + size_t(y + 1) * w * 4); }
    std::vector<uint8_t> z = {0x78, 0x01};
    uint32_t a = 1, b = 0;
    for (uint8_t c : raw) { a = (a + c) % 65521; b = (b + a) % 65521; }
    for (size_t o = 0; o < raw.size(); o += 65535) {
        const size_t n = raw.size() - o < 65535 ? raw.size() - o : 65535;
        z.push_back(o + n >= raw.size());
        z.push_back(n & 255); z.push_back(n >> 8); z.push_back(~n & 255); z.push_back((~n >> 8) & 255);
        z.insert(z.end(), raw.begin() + o, raw.begin() + o + n);
    }
    put32(z, (b << 16) | a);
    chunk(f, "IDAT", z);
    chunk(f, "IEND", {});
    std::fclose(f);
}
} // namespace

// ------------------------------------------------------------------------------------------------ the threaded pipeline
// game thread --(chunks of the FIFO)--> front end thread --(frame buffers)--> back end thread
namespace {
constexpr uint32_t kSegSize = 2u << 20;      // two segments, as much as the inline staging FIFO (4 MiB)
constexpr uint32_t kRing = 1024;             // chunks in flight (a chunk is at most 32 KiB, see gx_fifo_gc.c)
uint8_t* sSeg[2];
struct Chunk { const uint8_t* p; uint32_t n; uint32_t seg; bool reset; };   // reset: no data; the front end drops the cut command it holds (GXAbortFrame)
Chunk sChunks[kRing];
uint32_t sChHead, sChTail;                   // (under sMtx when GXV_GLUE_SPSC=0)
uint32_t sSegPending[2];                     // (under sMtx when GXV_GLUE_SPSC=0) published chunks of the segment the front end has not finished
bool sFeBusy, sStop;
alignas(64) std::atomic<uint32_t> sChHeadAt{0};
alignas(64) std::atomic<uint32_t> sChTailAt{0};
alignas(64) std::atomic<uint32_t> sSegProd[2]{};
alignas(64) std::atomic<uint32_t> sSegCons[2]{};
alignas(64) std::atomic<bool> sFeBusyAt{false};
int sRenderW, sRenderH;
uint64_t sGameWaitNs;                        // game thread: time waiting for a segment / the front end (counted for the log)
int64_t sLastLogNs;
bool sInDeliver;                             // game thread
#ifdef __vita__
std::atomic<SceUID> sGameTid{-1};            // the thread that called gxglue_init: native SceUID avoids pthread_self() TLS allocation on sceKernelCreateThread callers
#else
pthread_t sGameThread;                       // the thread that called gxglue_init: the only one that runs interrupt handlers
#endif
int (*sOnGameThread)(void) = nullptr;        // the platform's test (a thread-register token on the console; the main thread there is not a pthread of the library's making)
bool OnGameThread() {
#ifdef __vita__
    return sOnGameThread ? sOnGameThread() != 0 : (sceKernelGetThreadId() == sGameTid.load(std::memory_order_relaxed));
#else
    return sOnGameThread ? sOnGameThread() != 0 : pthread_equal(pthread_self(), sGameThread) != 0;
#endif
}

int64_t NowNs() {
#ifdef __vita__
    return static_cast<int64_t>(sceKernelGetProcessTimeWide()) * 1000ll;
#else
    return std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow().time_since_epoch()).count();
#endif
}

// GXV_FE_TWOCORE (vgx_twocore.h): B decodes ahead of this thread in the bytes the game has published, in the memory they were written to, so the front end
// (the "player") is handed everything published and contiguous in one ProcessStream call instead of one chunk, and a command cut by the end of what was
// published stays where it is (`left`) instead of being copied to `carry`, which would be other memory than the picture's and end B's picture
// (vgx2_twocore Published: p outside the picture).  The leftover's segment keeps one extra pending count until the next call has it, so the game cannot
// recycle the segment under it (the game recycles a segment only after filling the other one; the chunk that completes the command is published first).
// Off (GXV_FE_TWOCORE=0): the path below is the one before, chunk by chunk with `carry`.
// (GXV_PARDEC) The game may rewrite what a decode on the finishing thread reads once it is told the front end is idle (a big
// free, WaitFeIdle), so the decodes are settled before the chunk that empties the ring is given back. `next` = the tail after it;
// the game cannot be waiting for idleness while it still publishes.
void SettleIfIdle(uint32_t next) {
    if (sChHeadAt.load(std::memory_order_acquire) == next) vgx::fepar::SettleSources();
}

void* FeMain(void*) {
    if (sThreadInit) sThreadInit(0);
    std::vector<uint8_t> carry;     // the start of a command that was cut by the end of a chunk
    struct Left { const uint8_t* p; size_t n; uint32_t seg; } left{nullptr, 0, 0};   // (two-core input) the cut command's start, in the staging memory; its segment's count is held
    // (test knob, off by default: GXV_FE_LAG_US=n makes the front end start each run n us late, so that the game's output piles up the way it
    // does on the console, where the front end is the slow side.  The host's front end is fast, so B (vgx2_twocore) has nothing to decode ahead of.)
    const char* lagEnv = std::getenv("GXV_FE_LAG_US");
    const long sLagUs = lagEnv ? std::atol(lagEnv) : 0L;
    const bool spsc = SpscOn();
    for (;;) {
        if (sLagUs > 0) port::NapUs(static_cast<unsigned>(sLagUs));
        Chunk c;
        const uint8_t* runP = nullptr;  // (two-core input) the run: [runP, runP + runN), k chunks of the ring (and `left` before them)
        size_t runN = 0;
        uint32_t k = 1;
        bool hadLeft = false;
        uint32_t spscTail = 0;
        if (spsc) {
            spscTail = sChTailAt.load(std::memory_order_relaxed);
            uint32_t head = sChHeadAt.load(std::memory_order_acquire);
            if (head == spscTail) {
                const uint64_t pw = port_perf_begin();
                while (head == spscTail && !sStopAt.load(std::memory_order_acquire)) {
                    WaitOrHelp(sWakeFe, vgx::share::PLAYER, [spscTail] { return sChHeadAt.load(std::memory_order_acquire) != spscTail || sStopAt.load(std::memory_order_acquire); });
                    head = sChHeadAt.load(std::memory_order_acquire);
                }
                port_perf_end(PW_FE_IN, pw);
            }
            if (sStopAt.load(std::memory_order_acquire)) return nullptr;
            c = sChunks[spscTail & (kRing - 1)];
            sFeBusyAt.store(true, std::memory_order_relaxed);
            if (c.reset) {
                if (left.n) {
                    sSegCons[left.seg].store(sSegCons[left.seg].load(std::memory_order_relaxed) + 1u, std::memory_order_release);
                    left.n = 0;
                    sWakeGame->WakeIfSleeping();
                }
            } else if (carry.empty() && vgx::two::On()) {
                const uint8_t* endP = c.p + c.n;
                runP = c.p;
                if (left.n) {
                    if (left.p + left.n == c.p && left.seg == c.seg) { runP = left.p; hadLeft = true; }
                    else {
                        carry.assign(left.p, left.p + left.n);
                        sSegCons[left.seg].store(sSegCons[left.seg].load(std::memory_order_relaxed) + 1u, std::memory_order_release);
                        left.n = 0;
                        runP = nullptr;
                        sWakeGame->WakeIfSleeping();
                    }
                }
                if (runP) {
                    while (spscTail + k < head) {
                        const Chunk& d = sChunks[(spscTail + k) & (kRing - 1)];
                        if (d.reset || d.seg != c.seg || d.p != endP) break;
                        endP += d.n;
                        ++k;
                    }
                    runN = static_cast<size_t>(endP - runP);
                }
            }
        } else {
            std::unique_lock<port::LwMutex> lk(sMtx);
            while (sChHead == sChTail && !sStop) sCvFe.wait_for(lk, std::chrono::milliseconds(2));
            if (sStop) return nullptr;
            c = sChunks[sChTail % kRing];
            sFeBusy = true;
            if (c.reset) {
                if (left.n) { --sSegPending[left.seg]; left.n = 0; sCvGame.notify_all(); }
            } else if (carry.empty() && vgx::two::On()) {
                const uint8_t* endP = c.p + c.n;
                runP = c.p;
                if (left.n) {
                    if (left.p + left.n == c.p && left.seg == c.seg) { runP = left.p; hadLeft = true; }
                    else { carry.assign(left.p, left.p + left.n); --sSegPending[left.seg]; left.n = 0; runP = nullptr; sCvGame.notify_all(); }   // (another segment: copied, as before)
                }
                if (runP) {
                    while (sChTail + k < sChHead) {
                        const Chunk& d = sChunks[(sChTail + k) % kRing];
                        if (d.reset || d.seg != c.seg || d.p != endP) break;
                        endP += d.n;
                        ++k;
                    }
                    runN = static_cast<size_t>(endP - runP);
                }
            }
        }
        const auto t0 = port::SteadyNow();
        if (runP) {
            // ---- the run, in place
            size_t usedAll = 0;
            while (usedAll < runN) {
                const size_t used = vgx::ProcessStream(runP + usedAll, static_cast<uint32_t>(runN - usedAll), false);
                if (!used) break;
                usedAll += used;
            }
            sFeNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow() - t0).count()), std::memory_order_relaxed);
            if (spsc) {
                SettleIfIdle(spscTail + k);
                uint32_t rel = k + (hadLeft ? 1u : 0u);
                if (usedAll < runN) { left = Left{runP + usedAll, runN - usedAll, c.seg}; --rel; }
                else left.n = 0;
                if (rel) sSegCons[c.seg].store(sSegCons[c.seg].load(std::memory_order_relaxed) + rel, std::memory_order_release);
                sFeBusyAt.store(false, std::memory_order_release);
                sChTailAt.store(spscTail + k, std::memory_order_release);
                sWakeGame->WakeIfSleeping();
                continue;
            }
            vgx::fepar::SettleSources();
            std::unique_lock<port::LwMutex> lk(sMtx);
            if (usedAll < runN) { left = Left{runP + usedAll, runN - usedAll, c.seg}; ++sSegPending[c.seg]; }   // (held until the next call has it)
            else left.n = 0;
            if (hadLeft) --sSegPending[c.seg];                                                                   // (the old hold: its bytes were part of this run)
            sChTail += k;
            sSegPending[c.seg] -= k;
            sFeBusy = false;
            sCvGame.notify_all();
            continue;
        }
        if (c.reset) carry.clear();
        const uint8_t* p = c.p;
        size_t n = c.n;
        if (!carry.empty()) {           // (rare: a chunk ended inside a command)
            carry.insert(carry.end(), p, p + n);
            p = carry.data();
            n = carry.size();
        }
        size_t usedAll = 0;
        while (usedAll < n) {
            const size_t used = vgx::ProcessStream(p + usedAll, static_cast<uint32_t>(n - usedAll), false);
            if (!used) break;
            usedAll += used;
        }
        if (usedAll < n) {
            if (p == carry.data()) { std::memmove(carry.data(), carry.data() + usedAll, n - usedAll); carry.resize(n - usedAll); }
            else carry.assign(p + usedAll, p + n);
        } else {
            carry.clear();
        }
        sFeNs.fetch_add(static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow() - t0).count()), std::memory_order_relaxed);
        if (spsc) {
            SettleIfIdle(spscTail + 1u);
            if (!c.reset) sSegCons[c.seg].store(sSegCons[c.seg].load(std::memory_order_relaxed) + 1u, std::memory_order_release);
            sFeBusyAt.store(false, std::memory_order_release);
            sChTailAt.store(spscTail + 1u, std::memory_order_release);
            sWakeGame->WakeIfSleeping();
        } else {
            vgx::fepar::SettleSources();
            std::unique_lock<port::LwMutex> lk(sMtx);
            ++sChTail;
            if (!c.reset) --sSegPending[c.seg];
            sFeBusy = false;
            sCvGame.notify_all();
        }
    }
}

void* BeMain(void*) {
    if (sThreadInit) sThreadInit(1);
    bool ok = vgx::host::CreateContext();
    if (ok) ok = vgx::backend::Init(sRenderW, sRenderH);
    const bool spsc = SpscOn();
    if (spsc) {
        sBeOk = ok;
        sBeStartedAt.store(true, std::memory_order_release);
        sWakeGame->WakeIfSleeping();
    } else {
        std::unique_lock<port::LwMutex> lk(sMtx);
        sBeStarted = true;
        sBeOk = ok;
        sCvGame.notify_all();
    }
    if (!ok) return nullptr;
    for (;;) {
        Job j;
        uint32_t jt = 0;
        if (spsc) {
            jt = sJobTail.load(std::memory_order_relaxed);
            if (sJobHead.load(std::memory_order_acquire) == jt) {
                const uint64_t pw = port_perf_begin();
                while (sJobHead.load(std::memory_order_acquire) == jt && !sStopAt.load(std::memory_order_acquire)) {
                    if (vgx::backend::WarmPending()) { vgx::backend::WarmIdle(); continue; }      // (a scene is being loaded: its programs are made meanwhile, one a turn)
                    WaitOrHelp(sWakeBe, vgx::share::BACKEND, [jt] { return sJobHead.load(std::memory_order_acquire) != jt || sStopAt.load(std::memory_order_acquire); });
                }
                port_perf_end(PW_BE_IN, pw);
            }
            if (sStopAt.load(std::memory_order_acquire)) return nullptr;
            sBeBusyAt.store(true, std::memory_order_release);
            j = sJobRing[jt & (kJobRing - 1)];
        } else {
            std::unique_lock<port::LwMutex> lk(sMtx);
            while (sJobs.empty() && !sStop) sCvBe.wait_for(lk, std::chrono::milliseconds(2));
            if (sStop) return nullptr;
            j = sJobs.front();
            sBeBusy = true;
        }
        if (j.cap) vgx::backend::RequestCapture(true);
        sBeTag = j.tag;
        vgx::SubmitToBackend(*j.buf);                // (counts the back end's time)
        KeepPicture(j.cap);
        sBeTag = Tag();
        if (j.cap) { vgx::backend::RequestCapture(false); delete j.cap; }
        j.buf->clear();
        if (spsc) {
            const uint32_t fh = sFreeHead.load(std::memory_order_relaxed);
            sFreeRing[fh & (kJobRing - 1)] = j.buf;
            sFreeHead.store(fh + 1u, std::memory_order_release);
            ++sBeFrames;
            sBeBusyAt.store(false, std::memory_order_release);
            sJobTail.store(jt + 1u, std::memory_order_release);
            sWakeFree->WakeIfSleeping();
            sWakeGame->WakeIfSleeping();
        } else {
            std::unique_lock<port::LwMutex> lk(sMtx);
            sJobs.pop_front();
            sFree.push_back(j.buf);
            ++sBeFrames;
            sBeBusy = false;
            sCvFree.notify_all(); sCvGame.notify_all();
        }
    }
}

pthread_t sFeT, sBeT;
bool sFeMade, sBeMade;
bool StartThread(void* (*fn)(void*), size_t stack) {
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, stack);
    pthread_t t;
    const int rc = pthread_create(&t, &attr, fn, nullptr);
    pthread_attr_destroy(&attr);
    if (rc != 0) return false;
    if (fn == &FeMain) { sFeT = t; sFeMade = true; } else { sBeT = t; sBeMade = true; }
    return true;
}

// Delivers what the stream raised to the interrupt handlers, on the calling (game) thread. Handlers may raise nothing themselves.
int DeliverEvents() {
    if (sInDeliver) return 0;
    int done = 0;
    sInDeliver = true;
    if (SpscOn()) {
        uint32_t tail = sEvtTail.load(std::memory_order_relaxed);
        for (;;) {
            const uint32_t head = sEvtHead.load(std::memory_order_acquire);
            if (tail == head) break;
            const Evt e = sEvtRing[tail & (kEvtRing - 1)];
            ++tail;
            sEvtTail.store(tail, std::memory_order_release);
            if (e.irq == 0x12) reinterpret_cast<volatile uint16_t*>(__PortGXPERegs)[7] = e.token;
            if (e.irq != 0x12 || e.interrupt) Raise(e.irq);
            ++done;
        }
        sInDeliver = false;
        return done;
    }
    for (;;) {
        Evt e;
        {
            std::unique_lock<port::LwMutex> lk(sMtx);
            if (sEvtQ.empty()) { sEvtPending.store(0, std::memory_order_release); break; }
            e = sEvtQ.front();
            sEvtQ.pop_front();
            sEvtPending.store(static_cast<uint32_t>(sEvtQ.size()), std::memory_order_release);
        }
        if (e.irq == 0x12) reinterpret_cast<volatile uint16_t*>(__PortGXPERegs)[7] = e.token;
        if (e.irq != 0x12 || e.interrupt) Raise(e.irq);
        ++done;
    }
    sInDeliver = false;
    return done;
}

// Waits (game thread) until the front end has parsed everything published.
void WaitFeIdle() {
    if (SpscOn()) {
        auto idle = [] {
            return sChHeadAt.load(std::memory_order_acquire) == sChTailAt.load(std::memory_order_acquire) &&
                   !sFeBusyAt.load(std::memory_order_acquire);
        };
        if (idle()) return;
        const int64_t t0 = NowNs();
        const uint64_t pw = port_perf_begin();
        while (!idle()) WaitOrHelp(sWakeGame, vgx::share::GAME, idle);
        port_perf_end(PW_FEIDLE, pw);
        sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
        return;
    }
    const int64_t t0 = NowNs();
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        while (sChHead != sChTail || sFeBusy) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
    }
    sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
}

// Late settle (hsfman.c): the game's logic runs while the front end still reads the last picture's arrays, textures and display lists.
// gxglue_tag_picture notes where that picture ends in the stream (game thread); a heap free waits for the front end to get there, so that
// the memory is not handed out again under it.
uint32_t sFrameEndChunk;                     // game thread only
std::atomic<uint32_t> sFrameEndMark{0};      // the same, for other threads (gxglue_fe_behind_frame_end)
uint32_t sFreeWaits, sFreeWaitPics;          // game thread only (the log line)
uint64_t sFreeWaitNs;
bool FeBehindFrameEnd() {
    if (SpscOn()) return static_cast<int32_t>(sChTailAt.load(std::memory_order_acquire) - sFrameEndChunk) < 0;
    std::unique_lock<port::LwMutex> lk(sMtx);
    return static_cast<int32_t>(sChTail - sFrameEndChunk) < 0;
}
void WaitFrameEndParsed() {
    if (!FeBehindFrameEnd()) return;
    const int64_t t0 = NowNs();
    if (SpscOn()) {
        while (FeBehindFrameEnd()) WaitOrHelp(sWakeGame, vgx::share::GAME, [] { return !FeBehindFrameEnd(); });
    } else {
        std::unique_lock<port::LwMutex> lk(sMtx);
        while (static_cast<int32_t>(sChTail - sFrameEndChunk) < 0) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
    }
    const uint64_t ns = static_cast<uint64_t>(NowNs() - t0);
    sGameWaitNs += ns;
    sFreeWaitNs += ns;
    ++sFreeWaits;
}
} // namespace

extern "C" int gxglue_threaded(void) { return Threaded() ? 1 : 0; }
extern "C" uint8_t* gxglue_pipe_segment(int i) { return sSeg[i & 1]; }
extern "C" uint32_t gxglue_pipe_segment_size(void) { return kSegSize; }

static uint8_t* sHsdnSeg[2] = {nullptr, nullptr};
extern "C" void gxglue_hsdn_set_segments(uint8_t* s0, uint8_t* s1) {
    sHsdnSeg[0] = s0;
    sHsdnSeg[1] = s1;
    vgx::hsdn::SetSegments(s0, s1);
}

// The game thread is about to write into segment `seg`: the front end must be done with what it held before.
extern "C" void gxglue_pipe_acquire(int seg) {
    if (SpscOn()) {
        const uint32_t s = static_cast<uint32_t>(seg & 1);
        const uint32_t prod = sSegProd[s].load(std::memory_order_relaxed);
        if (sSegCons[s].load(std::memory_order_acquire) == prod) return;
        const int64_t t0 = NowNs();
        const uint64_t pw = port_perf_begin();
        while (sSegCons[s].load(std::memory_order_acquire) != prod) {
            WaitOrHelp(sWakeGame, vgx::share::GAME, [s, prod] { return sSegCons[s].load(std::memory_order_acquire) == prod; });
        }
        port_perf_end(PW_SEG, pw);
        sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
        return;
    }
    const int64_t t0 = NowNs();
    bool waited = false;
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        while (sSegPending[seg & 1]) { waited = true; sCvGame.wait_for(lk, std::chrono::milliseconds(2)); }
    }
    if (waited) sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
}

// Bytes [from, to) of segment `seg` are the front end's now.
extern "C" void gxglue_pipe_publish(int seg, uint32_t from, uint32_t to) {
    if (SpscOn()) {
        const uint32_t s = static_cast<uint32_t>(seg & 1);
        const uint32_t h = sChHeadAt.load(std::memory_order_relaxed);
        if (h - sChTailAt.load(std::memory_order_acquire) >= kRing) {
            const uint64_t pw = port_perf_begin();
            while (h - sChTailAt.load(std::memory_order_acquire) >= kRing) {
                sWakeGame->WaitMs(2, [h] { return h - sChTailAt.load(std::memory_order_acquire) < kRing; });
            }
            port_perf_end(PW_SEG, pw);
        }
        sChunks[h & (kRing - 1)] = Chunk{sSeg[s] + from, to - from, s, false};
        sSegProd[s].store(sSegProd[s].load(std::memory_order_relaxed) + 1u, std::memory_order_relaxed);
        sChHeadAt.store(h + 1u, std::memory_order_release);
        sBytes.fetch_add(to - from, std::memory_order_relaxed);
        sWakeFe->WakeIfSleeping();
        return;
    }
    std::unique_lock<port::LwMutex> lk(sMtx);
    while (sChHead - sChTail >= kRing) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
    sChunks[sChHead++ % kRing] = Chunk{sSeg[seg & 1] + from, to - from, static_cast<uint32_t>(seg & 1), false};
    ++sSegPending[seg & 1];
    sBytes.fetch_add(to - from, std::memory_order_relaxed);
    sCvFe.notify_all();
}

// GXAbortFrame threw the unpublished tail away: what the front end holds of a command that was cut at the end of the last chunk is not part of the stream now.
extern "C" void gxglue_pipe_reset(void) {
    if (SpscOn()) {
        const uint32_t h = sChHeadAt.load(std::memory_order_relaxed);
        while (h - sChTailAt.load(std::memory_order_acquire) >= kRing) {
            sWakeGame->WaitMs(2, [h] { return h - sChTailAt.load(std::memory_order_acquire) < kRing; });
        }
        sChunks[h & (kRing - 1)] = Chunk{nullptr, 0, 0, true};
        sChHeadAt.store(h + 1u, std::memory_order_release);
        sWakeFe->WakeIfSleeping();
        return;
    }
    std::unique_lock<port::LwMutex> lk(sMtx);
    while (sChHead - sChTail >= kRing) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
    sChunks[sChHead++ % kRing] = Chunk{nullptr, 0, 0, true};
    sCvFe.notify_all();
}

// GXFlush's end (everything written was published). Mode 2: the order of events of the inline mode.
extern "C" void gxglue_pipe_flushed(void) {
    if (Mode() == 2) {
        WaitFeIdle();
        DeliverEvents();
    }
}

// Explicit front-end drain before freeing dynamic vertex/display-list memory (e.g. grStaticBake_FreeGObj) in Mode 1.
extern "C" void gxglue_wait_fe_idle(void) {
    if (!Threaded() || !OnGameThread()) return;
    __PortGXFifoFlush();
    WaitFeIdle();
}

// Pacing for hosts with no display clock (the host harness runs a virtual one, so the game would run frames far ahead of a slow front end and skip their
// drawing): wait until the front end has parsed everything the game published (the frame's draw-done is then delivered at this boundary, as a console's retrace would find it).
extern "C" void gxglue_pace(void) {
    if (!Threaded()) return;
    if (SpscOn()) {
        const uint32_t target = sChHeadAt.load(std::memory_order_relaxed);
        if (static_cast<int32_t>(sChTailAt.load(std::memory_order_acquire) - target) >= 0) return;
        const int64_t t0 = NowNs();
        while (static_cast<int32_t>(sChTailAt.load(std::memory_order_acquire) - target) < 0) {
            sWakeGame->WaitMs(2, [target] { return static_cast<int32_t>(sChTailAt.load(std::memory_order_acquire) - target) >= 0; });
        }
        sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
        return;
    }
    uint32_t target;
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        target = sChHead;
    }
    const int64_t t0 = NowNs();
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        while (static_cast<int32_t>(sChTail - target) < 0) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
    }
    sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
}

extern "C" void gxglue_deliver(void) {
    if (SpscOn()) {
        if (__builtin_expect(sEvtHead.load(std::memory_order_relaxed) == sEvtTail.load(std::memory_order_relaxed), 1)) return;
        if (OnGameThread()) DeliverEvents();
        return;
    }
    if (sEvtPending.load(std::memory_order_acquire) && OnGameThread()) DeliverEvents();
}

// OSSleepThread's replacement while the game waits for an interrupt (GXWaitDrawDone): returns after the handlers of the events that came ran.
extern "C" void gxglue_irq_wait(void) {
    const int64_t t0 = NowNs();
    int64_t lastNote = t0;
    const bool spsc = SpscOn();
    const uint64_t pw = port_perf_begin();
    for (;;) {
        if (DeliverEvents()) break;
        if (spsc) {
            WaitOrHelp(sWakeGame, vgx::share::GAME, [] { return sEvtHead.load(std::memory_order_acquire) != sEvtTail.load(std::memory_order_relaxed); });
        } else {
            std::unique_lock<port::LwMutex> lk(sMtx);
            if (sEvtQ.empty()) sCvGame.wait_for(lk, std::chrono::milliseconds(2));
        }
        const int64_t now = NowNs();
        if (now - lastNote > 5000000000ll) {
            lastNote = now;
            if (spsc) {
                std::fprintf(stderr, "gxglue: the game has waited %.0f s for a GX interrupt (front end busy %d, chunks %u, jobs %u)\n", (now - t0) / 1e9,
                             sFeBusyAt.load(std::memory_order_relaxed) ? 1 : 0,
                             sChHeadAt.load(std::memory_order_relaxed) - sChTailAt.load(std::memory_order_relaxed),
                             sJobHead.load(std::memory_order_relaxed) - sJobTail.load(std::memory_order_relaxed));
            } else {
                std::unique_lock<port::LwMutex> lk(sMtx);
                std::fprintf(stderr, "gxglue: the game has waited %.0f s for a GX interrupt (front end busy %d, chunks %u, jobs %u)\n", (now - t0) / 1e9, sFeBusy ? 1 : 0, sChHead - sChTail, static_cast<unsigned>(sJobs.size()));
            }
        }
    }
    port_perf_end(PW_DRAWDONE, pw);
    sGameWaitNs += static_cast<uint64_t>(NowNs() - t0);
}

// Waits until the front end and the back end have finished everything the game wrote (tests, shutdown).
extern "C" void gxglue_drain(void) {
    const bool spsc = SpscOn();
    if (!Threaded() || !(spsc ? sBeStartedAt.load(std::memory_order_acquire) : sBeStarted)) return;
    if (OnGameThread()) __PortGXFifoFlush();   // (what the game wrote and has not published; another thread must not touch the game's write pointer)
    const int64_t t0 = NowNs();
    if (spsc) {
        auto drained = [] {
            return sChHeadAt.load(std::memory_order_acquire) == sChTailAt.load(std::memory_order_acquire) &&
                   !sFeBusyAt.load(std::memory_order_acquire) &&
                   sJobHead.load(std::memory_order_acquire) == sJobTail.load(std::memory_order_acquire) &&
                   !sBeBusyAt.load(std::memory_order_acquire);
        };
        while (!drained()) {
            sWakeGame->WaitMs(2, drained);
            if (NowNs() - t0 > 30000000000ll) { std::fprintf(stderr, "gxglue: drain gave up after 30 s\n"); break; }
        }
        return;
    }
    std::unique_lock<port::LwMutex> lk(sMtx);
    while (sChHead != sChTail || sFeBusy || !sJobs.empty() || sBeBusy) {
        sCvGame.wait_for(lk, std::chrono::milliseconds(2));
        if (NowNs() - t0 > 30000000000ll) { std::fprintf(stderr, "gxglue: drain gave up after 30 s\n"); break; }
    }
}
extern "C" void gxglue_set_thread_init(void (*fn)(int role)) { sThreadInit = fn; }
extern "C" void gxglue_set_game_thread_check(int (*fn)(void)) { sOnGameThread = fn; }
extern "C" void gxglue_set_copy_hook(void (*fn)(void)) { __PortGXCopyHook = fn; }
extern "C" int gxglue_tag_selftest(int on) { if (on >= 0) sTagCheck = on != 0; return static_cast<int>(sTagBad); }

// The display copy's tag. The platform's copy hook (game thread, called by GXCopyDisp before it writes the copy) says what is true of the picture
// being finished; the facts travel in the stream with the copy and reach the back end's present hook with the picture (gxglue_picture_tag).
extern "C" int port_pace_picture_due(uint32_t* due, uint32_t* start) __attribute__((weak));   // vita_pace.c (MP5_PACE_EVEN)
static uint32_t sPictureSeq;                                                                     // game thread only
extern "C" uint32_t gxglue_pictures_sent(void) { return sPictureSeq; }
extern "C" void gxglue_tag_picture(uint32_t flags, void* ptr) {
    if (port_present_is_pillar_black && port_present_is_pillar_black()) flags |= 2u;
    if (Threaded()) {
        // (the picture's draws are published: GXSetDrawDone flushed them before GXCopyDisp)
        sFrameEndChunk = SpscOn() ? sChHeadAt.load(std::memory_order_relaxed) : sChHead;
        sFrameEndMark.store(sFrameEndChunk, std::memory_order_release);
        if (++sFreeWaitPics >= 600) {
            if (sFreeWaits) std::fprintf(stderr, "[pipe] %u heap frees waited for the front end in %u pictures, %.1f ms in all\n", sFreeWaits, sFreeWaitPics, sFreeWaitNs / 1e6);
            sFreeWaits = sFreeWaitPics = 0;
            sFreeWaitNs = 0;
        }
    }
    {
        Tag t;
        t.flags = flags; t.ptr = ptr;
        t.timed = port_pace_picture_due && port_pace_picture_due(&t.due, &t.start) != 0;
        if (++sPictureSeq == 0) sPictureSeq = 1;
        t.seq = sPictureSeq;
        std::unique_lock<port::LwMutex> lk(sMtx);
        sTagQ.push_back(t);
    }
    if (!__PortGXFifoMarker(200, 2u << 8)) {   // (no linked FIFO: nothing to tag)
        std::unique_lock<port::LwMutex> lk(sMtx);
        sTagQ.pop_back();
    }
}
// The tag of the picture being presented (the present hook's thread).
extern "C" void gxglue_picture_tag(uint32_t* flags, void** ptr) {
    const Tag& t = Threaded() ? sBeTag : sFeTag;
    if (flags) *flags = t.flags;
    if (ptr) *ptr = t.ptr;
}
extern "C" int gxglue_picture_due(uint32_t* due, uint32_t* start, uint32_t* seq) {
    const Tag& t = Threaded() ? sBeTag : sFeTag;
    *due = t.due;
    *start = t.start;
    *seq = t.seq;
    return t.timed ? 1 : 0;
}
// Time the front end and its finishing thread have worked (their waits for the back end taken out), since the start.
extern "C" void gxglue_stage_us(uint64_t* frontEnd, uint64_t* finisher) {
    int64_t cpuUs = 0, waitNs = 0;
    uint32_t frames = 0;
    vgx::split::Counters(cpuUs, waitNs, frames);
    const uint64_t fe = sFeNs.load(std::memory_order_relaxed), w = sFeBufNs.load(std::memory_order_relaxed);
    *frontEnd = (fe > w ? fe - w : 0) / 1000u;
    *finisher = static_cast<uint64_t>(cpuUs);
}

// A heap block was freed: what vgx cached of it is stale. The front end may still be parsing a picture that read it, so the notification takes its
// place in the stream (it must not re-validate an entry after the free); a big block (an archive, a scene's data) waits for the parser instead.
static void NotifyFree(const void* p, size_t n, bool wait) {
    if (!Threaded() || !OnGameThread()) { gxglue_notify_write(p, n); FreeCopiesIn(p, n); return; }
    if (wait) WaitFrameEndParsed();   // (before the range test: the front end marks a range only when it has read the reference)
    if (!RangeTouchedByGx(p, n)) return;  // never referenced by GX (e.g. HEAP_DVD / audio / decode buffer): no WaitFeIdle() or stream marker needed
    if (n >= (256u << 10)) {
        __PortGXFifoFlush();
        WaitFeIdle();
        gxglue_notify_write(p, n);
        ClearRangeTouchedByGx(p, n);
        {
            std::unique_lock<port::LwMutex> lk(sMtx);
            sFreeQ.push_back(Range{p, n});
        }
        if (!__PortGXFifoMarker(200, 4u << 8)) { // (no marker: the overlay reset is the backstop)
            std::unique_lock<port::LwMutex> lk(sMtx);
            sFreeQ.pop_back();
        }
        return;
    }
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        sFreeQ.push_back(Range{p, n});
    }
    if (!__PortGXFifoMarker(200, 3u << 8)) {
        {
            std::unique_lock<port::LwMutex> lk(sMtx);
            sFreeQ.pop_back();
        }
        gxglue_notify_write(p, n);
    }
}
extern "C" void gxglue_notify_free(const void* p, size_t n) { NotifyFree(p, n, true); }
// (MP5_DEFER_FREE) a block that was allocated after the last picture was submitted: no picture before this one can have read it.
extern "C" void gxglue_notify_free_new(const void* p, size_t n) { NotifyFree(p, n, false); }
// readback1: EFB copies that the game's CPU reads (m505's photo keying). mark: just before the GXCopyTex into [dest, dest+size): the back end reads that copy's pixels back
// into the guest buffer after the picture ran. sync: before the CPU reads or changes the buffer: waits for the pipeline (only when a marked copy to it is outstanding), then
// tells the texture cache that the bytes are new and drops the copy texture there, so that draws from now on decode the guest bytes (the CPU's edits included; the game's
// own DCFlushRange after an edit is the write notification). Game thread only.
namespace {
struct CpuCopyRec { const void* p; size_t n; uint64_t seq; };
std::vector<CpuCopyRec> sCpuCopies;   // (no fixed size: m505 marks 100 photos before it reads the first.  With 64 places the last one was overwritten: the sync of
                                      // the penguins' first photo found nothing outstanding, did not wait and left the copy texture, black background and all, in place for good)
unsigned sCpuCopyN = 0;
uint64_t sCpuMarked = 0, sCpuSyncs = 0, sCpuStale = 0, sCpuSplits = 0, sCpuSplitNs = 0, sCpuMarkSeq = 0, sCpuSplitSeq = 0;
}
static bool CpuCopyLog() {
    static std::atomic<int> v{-1};
    int x = v.load(std::memory_order_relaxed);
    if (__builtin_expect(x < 0, 0)) {
        x = std::getenv("MP5_CPUCOPY_LOG") != nullptr ? 1 : 0;
        v.store(x, std::memory_order_relaxed);
    }
    return x != 0;
}
extern "C" void gxglue_cpu_copy_mark(const void* dest, size_t size) {
    if (!dest || !size) return;
    unsigned i = 0;
    while (i < sCpuCopyN && sCpuCopies[i].p != dest) ++i;
    if (i == sCpuCopyN) {
        ++sCpuCopyN;
        if (sCpuCopies.size() < sCpuCopyN) sCpuCopies.resize(sCpuCopyN);
    }
    sCpuCopies[i] = CpuCopyRec{dest, size, ++sCpuMarkSeq};
    ++sCpuMarked;
    if (CpuCopyLog()) std::fprintf(stderr, "[cpucopy] mark %p+%u (frames %llu)\n", dest, static_cast<unsigned>(size), static_cast<unsigned long long>(sFrames.load(std::memory_order_relaxed)));
    if (!__PortGXFifoMarker(200, 6u << 8)) HostMarker(6u << 8);
}
extern "C" void gxglue_cpu_copy_sync(const void* p, size_t n) {
    if (!sCpuCopyN || !p || !n) return;
    const char* lo = static_cast<const char*>(p);
    const char* hi = lo + n;
    bool any = false;
    for (unsigned i = 0; i < sCpuCopyN; ++i) {
        const char* a = static_cast<const char*>(sCpuCopies[i].p);
        if (a < hi && a + sCpuCopies[i].n > lo) { any = true; break; }
    }
    if (CpuCopyLog()) std::fprintf(stderr, "[cpucopy] sync %p+%u pending=%d (frames %llu)\n", p, static_cast<unsigned>(n), any ? 1 : 0, static_cast<unsigned long long>(sFrames.load(std::memory_order_relaxed)));
    if (!any) return;
    // readback2: a copy is done when the game has waited for it. The picture's commands up to the marked copy go to the back end now (op 7: the front end hands the open buffer
    // over as a buffer that ends inside the picture), the back end runs them and reads the copy back into the guest buffer, and what is recorded after this is the rest of the
    // picture. A copy that an earlier split of this picture already covered costs no wait. The copy texture is freed (below, in stream order) only after that.
    bool need = false;
    for (unsigned i = 0; i < sCpuCopyN; ++i) {
        const char* a = static_cast<const char*>(sCpuCopies[i].p);
        if (a < hi && a + sCpuCopies[i].n > lo && sCpuCopies[i].seq > sCpuSplitSeq) { need = true; break; }
    }
    if (need) {
        sCpuSplitSeq = sCpuMarkSeq;
        ++sCpuSplits;
        const int64_t t0 = NowNs();
        if (!__PortGXFifoMarker(200, 7u << 8)) HostMarker(7u << 8);
        __PortGXFifoFlush(); // (inline mode: the front end runs here; threaded: published to it)
        const uint64_t pw = port_perf_begin();
        gxglue_drain();      // (the front end and the back end have run everything written so far: the read-back is in the guest buffer)
        port_perf_end(PW_CPUCOPY, pw);
        sCpuSplitNs += static_cast<uint64_t>(NowNs() - t0);
        if (CpuCopyLog()) std::fprintf(stderr, "[cpucopy] split %llu: %.2f ms\n", static_cast<unsigned long long>(sCpuSplits), (NowNs() - t0) / 1e6);
    }
    ++sCpuSyncs;
    for (unsigned i = 0; i < sCpuCopyN;) {
        const char* a = static_cast<const char*>(sCpuCopies[i].p);
        const size_t an = sCpuCopies[i].n;
        if (!(a < hi && a + an > lo)) { ++i; continue; }
        gxglue_notify_write(a, an);
        if (!Threaded() || !OnGameThread()) FreeCopiesIn(a, an);
        else {
            {
                std::unique_lock<port::LwMutex> lk(sMtx);
                sFreeQ.push_back(Range{a, an});
            }
            if (!__PortGXFifoMarker(200, 4u << 8)) {
                { std::unique_lock<port::LwMutex> lk(sMtx); sFreeQ.pop_back(); }
                FreeCopiesIn(a, an);
            }
        }
        sCpuCopies[i] = sCpuCopies[--sCpuCopyN];
    }
}
// readback1: the CPU wrote [p, p+n) (a buffer that an EFB copy once filled): the copy texture there must not shadow the new bytes. No wait: in stream order, draws after this
// decode the guest bytes (the game's DCFlushRange after its write is the notification for the cache).
extern "C" void gxglue_cpu_copy_drop(const void* p, size_t n) {
    if (!p || !n) return;
    gxglue_notify_write(p, n);
    if (!Threaded() || !OnGameThread()) { FreeCopiesIn(p, n); return; }
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        sFreeQ.push_back(Range{p, n});
    }
    if (!__PortGXFifoMarker(200, 4u << 8)) {
        { std::unique_lock<port::LwMutex> lk(sMtx); sFreeQ.pop_back(); }
        FreeCopiesIn(p, n);
    }
}
// MP5 undrawn steps (port/runtime/skip_draw.c): from here in the stream the front end builds no draws and makes no EFB texture copies (on = 0: again).
extern "C" void gxglue_set_skip_draws(int on) {
    const uint32_t payload = (8u << 8) | (on ? 1u : 0u);
    if (!__PortGXFifoMarker(200, payload)) HostMarker(payload);
}
// An undrawn step has no display copy, so gxglue_tag_picture does not mark its end: mark it here (after GXFlush), or a heap free or
// overlay kill in the next step would not wait for the front end still reading that step's lists.
extern "C" void gxglue_mark_frame_end(void) {
    if (!Threaded()) return;
    sFrameEndChunk = SpscOn() ? sChHeadAt.load(std::memory_order_relaxed) : sChHead;
    sFrameEndMark.store(sFrameEndChunk, std::memory_order_release);
}
// (MP5_LAZY_SETTLE) any thread: may the front end still be reading the last marked picture?
extern "C" int gxglue_fe_behind_frame_end(void) {
    if (!Threaded()) return 0;
    const uint32_t mark = sFrameEndMark.load(std::memory_order_acquire);
    if (SpscOn()) return static_cast<int32_t>(sChTailAt.load(std::memory_order_acquire) - mark) < 0;
    std::unique_lock<port::LwMutex> lk(sMtx);
    return static_cast<int32_t>(sChTail - mark) < 0;
}
// MP5 skinning helper (src/game/EnvelopeExec.c): from here in the stream the front end may read what job `slot` writes.
extern "C" void gxglue_set_skin_fence_wait(void (*wait)(int)) { gSkinFenceWait.store(wait, std::memory_order_release); }
extern "C" void gxglue_skin_fence(int slot) {
    const uint32_t payload = (9u << 8) | (static_cast<uint32_t>(slot) & 0xFFu);
    if (!__PortGXFifoMarker(200, payload)) HostMarker(payload);
}
// Overlay killed (omOvlKill): drop every EFB-copy texture, in stream order.
extern "C" void gxglue_overlay_reset(void) {
    if (!Threaded() || !OnGameThread()) { vgx::CopyTexturesInRange(reinterpret_cast<const void*>(uintptr_t(1)), reinterpret_cast<const void*>(~uintptr_t(0)), true); return; }
    WaitFrameEndParsed();   // (the next overlay's data replaces this one's)
    if (!__PortGXFifoMarker(200, 5u << 8)) return;
}
extern "C" uint64_t gxglue_game_wait_ns(void) { return sGameWaitNs; }

// ------------------------------------------------------------------------------------------------ the inline path
extern "C" size_t gxglue_consume(const uint8_t* data, size_t len) {
    const auto t0 = port::SteadyNow();
    const uint64_t back0 = gBackNs.load(std::memory_order_relaxed);
    const size_t used = vgx::ProcessStream(data, static_cast<uint32_t>(len), false);
    vgx::fepar::SettleSources(); // (GXV_PARDEC: inline, the game runs on after this call)
    // (a display copy inside the stream runs the back end inline: its time is counted apart)
    const uint64_t ns = static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::nanoseconds>(port::SteadyNow() - t0).count());
    const uint64_t be = gBackNs.load(std::memory_order_relaxed) - back0;
    sFeNs.fetch_add(ns > be ? ns - be : 0, std::memory_order_relaxed);
    sBytes.fetch_add(used, std::memory_order_relaxed);
    return used;
}

// ------------------------------------------------------------------------------------------------ public API
// Melee HD's picture-quality defaults for vgx: a fixed render size (960x544) turns the quality ladder off, so everything the ladder would have
// chosen is set here, once, before vgx reads its switches.  Each is a default only (setenv without overwrite): config.txt / the environment win.
// One line per feature (docs: reports/p1-gfx.md).
extern "C" void melee_options_gfx_env(void) __attribute__((weak));   // platforms/vita-hd/src/options.c: the player's graphics options (HD Settings)
extern "C" int mp5_gxm_is_active(void) __attribute__((weak));   // port/gxm: 1 when the direct-GXM back end is up (the stub of the vitaGL / host builds answers 0)
static constexpr int kMp5VgxDefaultsMask = 1;   // Group 1 (kFrontEnd, 22 switches) on by default; bit 16 stays off so GXV_FS_HALF=3 in kGxm stays enabled
static void Mp5VgxDefaults23() {
    // Takeaway #23: Melee's generic speed switches, groups 1 (front end) and 16 (shader text) ONLY (mask 17); never 2/4/8/32/256 (vitaGL-only or GL-only; TEX16 is its own line below).
    // The back end has no half-precision conversion, so when group 16 is requested the FS_HALF family is forced OFF first (setenv without overwrite: a config.txt / environment line still wins).
    // Called on the host too (whose render size is 0, so MeleeGfxDefaults is skipped there): that is how the host proves the picture identical.
    // MP5_VGX_DEFAULTS=<mask> in the environment / config.txt picks the groups (0 = none); kMp5VgxDefaultsMask is the built-in default.
    {
        static const char* const kHalfOff[] = {"GXV_FS_HALF", "GXV_FS_HALF_FOG", "GXV_FS_HALF_MINOR", "GXV_FS_FINCLAMP", "GXV_FXHALF", "GXV_MASKFULL"};   // (MASKFULL: GL back end only)
        const char* me = std::getenv("MP5_VGX_DEFAULTS");
        const int mask = (me && *me ? std::atoi(me) : kMp5VgxDefaultsMask) & 17;
        if (mask) {
            if (mask & 16) {
                for (const char* k : kHalfOff) setenv(k, "0", 0);
            }
            char mb[16];
            std::snprintf(mb, sizeof mb, "%d", mask);
            setenv("MELEE_VGX_DEFAULTS", mb, 1);
            melee_vgx_defaults();
        }
    }
}
static void MeleeGfxDefaults() {
    // The player's options first (setenv without overwrite: config.txt / the environment still win), then the built-in defaults below, which equal the
    // options' own defaults.
    if (melee_options_gfx_env) melee_options_gfx_env();
    // MP5 (P6): what MP5 does not use or the direct-GXM back end (port/gxm) does not implement is switched OFF here, explicitly, so no front-end pass spends time
    // on it and no command arrives that the back end would have to ignore. All of it "default only": config.txt / the environment still win.
    static const char* const kMp5Off[][2] = {
        {"GXV_CORNERPASS", "0"}, {"GXV_HOIST_GRID", "0"}, {"GXV_SILH_GATE", "0"}, {"GXV_SILH_OCC", "0"}, {"GXV_SILH_FUSE", "0"},     // Galaxy-only: silhouette / corner shadow passes
        {"GXV_INDCAP_SKIP", "0"}, {"GXV_INDCAP_HALFRATE", "0"}, {"GXV_INDCAP_PEEK", "0"}, {"GXV_INDCAP_PREDICT", "0"}, {"GXV_INDCAP_EARLY", "0"},
        {"GXV_INDCAP_VIS", "0"}, {"GXV_INDCAP_CAMGATE", "0"},
        {"GXV_SS_TILEBOUND", "0"}, {"GXV_SS_NOMASK", "0"}, {"GXV_SS_FOGALPHA", "0"}, {"GXV_SS_FILLFOG", "0"}, {"GXV_SS_ATRESET", "0"},   // Galaxy's shadow-volume scene work
        {"GXV_SHADOW_RECT", "0"}, {"GXV_SHADOW_STENCIL", "0"}, {"GXV_SHADOWFETCH", "0"}, {"GXV_SHADOWFILL_BOUNDS", "0"}, {"GXV_TILESAVE", "0"}, {"GXV_PREVCAP", "0"},
        {"GXV_FE_TWOCORE", "0"},                                                                                                   // stays off (the second front-end worker is not for MP5)
        {"GXV_ABSIDX", "1"},                                                                                                       // absolute indices: what the direct-GXM draw merging needs
    };
    for (const auto& kv : kMp5Off) setenv(kv[0], kv[1], 0);
    // The direct-GXM back end (no passes / atlases / HRW warp / edge AA / aniso / alpha-to-coverage yet): the front-end switches that would hand it commands it ignores.
    static const char* const kGxm[][2] = {
        {"GXV_ATOC", "0"},
        {"GXV_MASKFULL_RGB8", "1"},                          // takeaway #24: full colour mask on unblended RGB8-EFB draws (host-proven pixel-identical, tk_vgxsw): keeps the GPU's hidden-surface removal
        {"GXV_PASSISO", "0"}, {"GXV_ATLAS", "0"}, {"GXV_EFBSWAP", "0"}, {"GXV_EFBSWAP2", "0"}, {"GXV_PASSDIRECT2", "0"}, {"GXV_PASSHOIST", "0"},   // offscreen passes / atlases / swap marks
        {"GXV_HRW", "0"}, {"GXV_HUD_NATIVE", "0"}, {"GXV_DIRECT_DISPLAY", "0"}, {"GXV_FXHALF", "0"}, {"GXV_CHARAA", "0"},
        {"GXV_FS_HALF", "3"}, {"GXV_FS_HALF_MINOR", "1"}, {"GXV_FS_TRIM", "1"}, {"GXV_FS_TRIM_PARTS", "1"}, {"GXV_FS_FINCLAMP", "1"},
        {"GXV_FS_ADEAD", "1"}, {"GXV_FS_NOCOLOR", "1"}, {"GXV_FS_REGS", "1"}, {"GXV_FS_ATEARLY", "1"}, {"GXV_FS_ATFAST", "2"},
        {"GXV_FS_TEXREUSE", "1"}, {"GXV_FS_MIXFOLD", "1"}, {"GXV_FS_PROJ", "1"}, {"GXV_VSOUT", "1"}, {"GXV_LTMERGE", "1"},
        {"GXV_VS_TRIM", "1"}, {"GXV_VS_LTSKIP", "1"}, {"GXV_TEXVEC2", "1"}, {"GXV_NODISCARD", "1"}, {"GXV_DISCARD_BLEND", "1"}, {"GXV_IND_VS", "1"},
        {"GXV_EDGE_AA", "0"}, {"GXV_EDGE_AA_NATIVE", "0"}, {"GXV_EDGE_WITH_MSAA", "0"}, {"GXV_PRESENT_FAST", "0"},                 // the back end has no present passes
        {"GXV_ANISO", "0"}, {"GXV_VGL_ANISO_SCOPE", "0"},
        // (8, not Melee's 32: measured on the console in board play, front end 34.7 -> 26.0 ms a picture, wall 48 -> 34.8)
        {"GXV_SOFTXFORM", "8"}, {"GXV_STATICBUF_SMALL", "1"},                                                                       // promote 9..128-vert rigid board DLs to static VBOs for PcGet (sceGxmDrawPrecomputed)
    };
    if (mp5_gxm_is_active && mp5_gxm_is_active()) for (const auto& kv : kGxm) setenv(kv[0], kv[1], 0);
    static const char* const kDefaults[][2] = {
        {"GXV_DL_CHURNBYPASS", "2"},  // a mesh rewritten two pictures in a row is not cached (it was built, promoted and thrown away in every picture: over half of m512's front end, host callgrind)
        {"GXV_DL_SHARE", "1"},        // ... and its second call in a picture (shadow map, then the picture) draws the first one's vertices
        {"GXV_SPLIT_WAKE_JOBS", "32"}, // the finishing thread is woken every 32 jobs, not 16 (a kernel call on the front end each time it sleeps)
        {"GXV_ENVCACHE", "1"},        // getenv answered from a table while the environment is unchanged (vgx/include/port/env_cache.h; the Vita link wraps it)
        {"GXV_RENDER_MSAA", "2"},      // EFB 2x multisampling, fixed (EFB only; offscreen copies stay single-sampled)
        {"GXV_EDGE_WITH_MSAA", "1"},   // run whole-picture edge smoothing on 2x MSAA EFB as well (HD Settings 1-10 slider)
        {"GXV_SHADOW_SCALE_X100", "100"}, // MP5 has no fighter-shadow passes (Melee's 200 made 2x passes); 1:1
        {"GXV_EDGE_AA", "1"},          // whole-picture edge smoothing at the present
        {"GXV_EDGE_AA_NATIVE", "1"},   // ... also when the picture is shown 1:1 (960x544)
        {"GXV_FIX_LINES", "1"},        // GX_POINTS / lines as quads of GX's size (Fountain's star particles: the console drew them as big flat squares)
        {"GXV_POINT_SIZE", "1"},       // static point runs (cached display lists of GX_POINTS: Fountain's star model) get a vertex shader that writes gl_PointSize / PSIZE (GX's size, in render pixels)
        {"GXV_FIX_LINES_DL", "2"},     // cached lists holding lines are not kept (drawn widened); bit 0 = the same for points (the fallback of GXV_POINT_SIZE), 0 = none
        {"GXV_REFLECT_SCALE_X100", "400"}, // the tiniest isolated passes (Fountain's 80x60 water reflection) drawn at 4x the render scale (480x272), not 2x; up to 800
        {"GXV_REFLECT_LINEAR", "0"},   // takeaway #31: Melee forced bilinear on small copies; on MP5 it changed the board picture (1431 px, up to 130 levels, tk_vgxsw), so the game's own texture filter stands
        {"GXV_PRESENT_FAST", "1"},
        {"GXV_PRESENT_FAST_EDGE", "100"}, // default fast-present edge threshold (HD Settings strength 6)
        {"GXV_AUTOMIP", "1"},          // mip chains for textures the game declares without mips (stage floors and far surfaces stop shimmering)
        {"GXV_LA88_MIPS", "1"},        // ... also for I4 / I8 / IA4 / IA8 (gated: the back end's probe)
        {"GXV_ANISO", "2"},            // anisotropic filtering (vitaGL ANISO_SWITCH), ...
        {"GXV_VGL_ANISO_SCOPE", "1"},  // ... only on opaque depth-writing draws (floors, walls), not on blended particles
        {"GXV_ANISO_MINSIZE", "64"},   // ... and not on textures under 64 texels a side
        {"GXV_ATOC", "1"},             // alpha-to-coverage for alpha-tested cut-outs on the multisampled EFB (probe-gated: the hard test where the GL refuses; the direct-GXM back end sets 0 above)
    };
    for (const auto& kv : kDefaults) setenv(kv[0], kv[1], 0);
}

#if !defined(__vita__)
static void StopAtExit();
#endif

namespace vgx { void VisfixLog(const char* line); }
// visfix: one log line (log.txt on the console) with the switches that decide how the console draws differently from the host harness: the console writes
// only GXV_* lines of config.txt into the environment, everything else is a vgx default ("-" = not set, the code's own default applies: GXV_SPLIT is on
// for the console, GXV_UNI_SHADOW / GXV_UNI_SMALL come from melee_vgx_defaults group 8).
static void LogVisfixSwitches(const gxglue_config& c) {
    static const char* const kNames[] = {"GXV_SPLIT", "GXV_UNI_SHADOW", "GXV_UNI_SMALL", "GXV_RIGIDMERGE", "GXV_TEXBAKE", "GXV_DYNCULL", "GXV_CORNERPASS", "GXV_HOIST_GRID",
                                         "GXV_PASSHOIST", "GXV_RENDER_MSAA", "GXV_EDGE_AA", "GXV_VGL_TILED_RT", "GXV_VGL_TILED_DEPTH", "GXV_FIX_LINES", "GXV_FIX_LINES_DL", "GXV_POINT_SIZE",
                                         "GXV_SMALLPASS_SCALE_X100", "GXV_REFLECT_SCALE_X100", "GXV_REFLECT_LINEAR", "GXV_DROP_POINTS"};
    char line[480];
    int n = std::snprintf(line, sizeof line, "visfix: render %dx%d, caches %s;", c.render_width, c.render_height, c.hash_always ? "hash_always (no static lists)" : "write-tracked (static lists on)");
    for (const char* k : kNames) {
        const char* v = std::getenv(k);
        if (n < static_cast<int>(sizeof line) - 40) n += std::snprintf(line + n, sizeof line - static_cast<size_t>(n), " %s=%s", k + 4, v && *v ? v : "-");
    }
    vgx::VisfixLog(line);
}

extern "C" int gxglue_init(const gxglue_config* cfg) {
    gxglue_config c{};
    if (cfg) c = *cfg;
#ifdef __vita__
    sGameTid.store(sceKernelGetThreadId(), std::memory_order_relaxed);
#else
    sGameThread = pthread_self();
#endif
    const char* aqEnv = std::getenv("GXV_AUTOQ");
    const bool autoqOn = aqEnv && std::atoi(aqEnv) == 1;
    Mp5VgxDefaults23();
    if ((c.render_width > 0 && c.render_height > 0) || autoqOn) MeleeGfxDefaults();
    sAuto = c.auto_regions != 0;
    gDump.store(std::getenv("GXGLUE_DUMP") != nullptr ? 1 : 0, std::memory_order_relaxed);
    sGuestBanks = !c.hash_always;
    if (Threaded()) {
        // The back end's thread makes the context and the back end (the thread that does it is the one that draws).
        const bool spsc = SpscOn();
        if (spsc) {
            sWakeGame->Init("gxglue_gm");
            sWakeFe->Init("gxglue_fe");
            sWakeBe->Init("gxglue_be");
            sWakeFree->Init("gxglue_fr");
        }
        sRenderW = c.render_width;
        sRenderH = c.render_height;
        const vgx::arena::Floors& floors = vgx::arena::Get();
        // MELEE_VGX_QUEUE: picture buffers between the front end and the back end.  2 = one being drawn, one waiting: when the back end is the
        // slow side a third only adds a picture of input latency (Melee HD measured 3 buffers ~5 % faster in such a scene).
        long depth = 2;
        if (const char* e = std::getenv("MELEE_VGX_QUEUE")) if (*e) depth = std::strtol(e, nullptr, 0);
        if (depth < 1) depth = 1;
        if (depth > 6) depth = 6;
        for (long i = 0; i < depth; ++i) {
            vgx::CmdBuf* b = new vgx::CmdBuf();
            vgx::arena::Reserve(*b, floors);
            if (spsc) sFreeRing[i] = b;
            else sFree.push_back(b);
        }
        if (spsc) sFreeHead.store(static_cast<uint32_t>(depth), std::memory_order_release);
        vgx::arena::Reserve(vgx::Pending(), floors);
        sSeg[0] = static_cast<uint8_t*>(std::malloc(2u * kSegSize));
        if (!sSeg[0]) return 3;
        sSeg[1] = sSeg[0] + kSegSize;
        if (!StartThread(&BeMain, 4u << 20)) return 1;
        if (spsc) {
            while (!sBeStartedAt.load(std::memory_order_acquire)) {
                sWakeGame->WaitMs(20, [] { return sBeStartedAt.load(std::memory_order_acquire); });
            }
        } else {
            std::unique_lock<port::LwMutex> lk(sMtx);
            while (!sBeStarted) sCvGame.wait_for(lk, std::chrono::milliseconds(20));
        }
        if (!sBeOk) return 1;
    } else {
        if (!vgx::host::CreateContext()) return 1;
        if (!vgx::backend::Init(c.render_width, c.render_height)) return 2;
    }
    vgx::ResetState();
    vgx::hsdn::Reset();
    vgx::hsdn::SetSegments(sHsdnSeg[0], sHsdnSeg[1]);
    vgx::GuestHooks h;
    h.arrayLE = &ArrayLE; h.resolve = &Resolve; h.peFinish = &PeFinish; h.peToken = &PeToken; h.displayCopy = &DisplayCopy; h.hostMarker = &HostMarker;
    vgx::SetGuestHooks(h);
    vgx::hdtex::Install(port_log ? &port_log : nullptr);   // HD texture pack (ux0:data/melee-hd/textures): nothing happens without the folder
    LogVisfixSwitches(c);
    if (c.render_width > 0 && c.render_height > 0) {
        vgx::SetPointRenderScale(std::sqrt(static_cast<float>(c.render_width) / static_cast<float>(c.efb_width ? c.efb_width : 640) * static_cast<float>(c.render_height) / static_cast<float>(c.efb_height ? c.efb_height : 480)));
    } else if (autoqOn) {
        int qw = 960, qh = 544, qs = 1;
        vgx::backend::QualityRungSize(qw, qh, qs);
        if (qw <= 0 || qh <= 0) { qw = 960; qh = 544; }
        vgx::SetPointRenderScale(std::sqrt(static_cast<float>(qw) / static_cast<float>(c.efb_width ? c.efb_width : 640) * static_cast<float>(qh) / static_cast<float>(c.efb_height ? c.efb_height : 480)));
    }
    vgx::g.efbW = static_cast<uint16_t>(c.efb_width ? c.efb_width : 640);
    vgx::g.efbH = static_cast<uint16_t>(c.efb_height ? c.efb_height : 456);
    vgx::QueueSetTarget();
    if (Threaded()) {
        vgx::SetFrameSink(&FrameSink);
        if (!StartThread(&FeMain, 2u << 20)) return 1;
#if !defined(__vita__)
        std::atexit(&StopAtExit);
#endif
    }
    return 0;
}
#if !defined(__vita__)
// Process exit on a host: the threads end first, so that nothing of the pipeline runs while the C library destroys the statics the front end
// still uses (a function-local static of vgx that was built after this was registered is destroyed before an atexit handler of ours runs, so
// the host calls gxglue_shutdown() itself ahead of exit(); the atexit hook is only the fallback).
static void StopAtExit() {
    const bool spsc = SpscOn();
    if (!Threaded() || !(spsc ? sBeStartedAt.load(std::memory_order_acquire) : sBeStarted)) return;
    gxglue_drain();
    if (spsc) {
        sStopAt.store(true, std::memory_order_release);
        sWakeFe->ForceWake();
        sWakeBe->ForceWake();
        sWakeFree->ForceWake();
        sWakeGame->ForceWake();
    } else {
        std::unique_lock<port::LwMutex> lk(sMtx);
        sStop = true;
        sCvFe.notify_all(); sCvBe.notify_all(); sCvFree.notify_all(); sCvGame.notify_all();
    }
    if (sFeMade) pthread_join(sFeT, nullptr);
    if (sBeMade) pthread_join(sBeT, nullptr);
    sFeMade = sBeMade = false;
    sBeStarted = false;
    sBeStartedAt.store(false, std::memory_order_release);
}
#endif
extern "C" void gxglue_shutdown(void) {
    gxglue_drain();
#if !defined(__vita__)
    StopAtExit();
#endif
}
extern "C" void gxglue_set_array_le(int cp_array_index, int little_endian) {
    cp_array_index &= 15;
    // In the stream, so that the front end applies it between the same two commands as the game wrote it, whichever thread it runs on.
    // fecut: a marker that repeats what the front end was last told for this array says nothing new (MELEE_GX_ARRAYLE_SAME=0: always send)
    const uint8_t want = little_endian ? 2 : 1;
    if (sArraySent[cp_array_index] == want && ArrayLeSkipSame() && __PortGXShLive) return;
    if (__PortGXFifoMarker(200, static_cast<uint32_t>(cp_array_index | (little_endian ? 16 : 0)))) { sArraySent[cp_array_index] = want; return; }
    sArraySent[cp_array_index] = 0;
    // (no linked FIFO to write it into, a display list being recorded: out of band, as before)
    sArrayLE[cp_array_index].store(little_endian ? 1 : 0, std::memory_order_relaxed);
    if (!Threaded()) vgx::g.cpArrayStale |= static_cast<uint16_t>(1u << cp_array_index);
}
extern "C" void gxglue_set_all_arrays_le(int little_endian) { for (int i = 0; i < 16; ++i) gxglue_set_array_le(i, little_endian); }
extern "C" void __PortGXShDlWrite(const void* p, size_t n);
extern "C" void gxglue_notify_write(const void* p, size_t n) {
    __PortGXShDlWrite(p, n); vgx::hle::NotifyGuestWrite(p, static_cast<uint32_t>(n > 0xFFFFFFF0u ? 0xFFFFFFF0u : n)); }
// (data only: thread-safe, for the skinning helper's vertex buffers)
extern "C" uint32_t gxglue_write_generation(const void* p, size_t n) { return static_cast<uint32_t>(vgx::GuestWriteGeneration(p, static_cast<uint32_t>(n))); }
extern "C" void gxglue_notify_write_data(const void* p, size_t n) { vgx::hle::NotifyGuestWrite(p, static_cast<uint32_t>(n > 0xFFFFFFF0u ? 0xFFFFFFF0u : n)); }
// (hsfdirect: moves with every reported write, wherever it is)
extern "C" uint32_t gxglue_write_epoch(void) { return static_cast<uint32_t>(vgx::GuestWriteEpoch()); }
extern "C" void gxglue_invalidate_all(void) { for (int i = 0; i < sRegN; ++i) vgx::hle::NotifyGuestWrite(sReg[i].host, sReg[i].size); }
extern "C" void gxglue_irq_register(int irq, gxglue_irq_handler fn) { if (irq >= 0 && irq < 0x20) sIrq[irq] = fn; }
extern "C" void gxglue_request_png(const char* path) {
    {
        std::unique_lock<port::LwMutex> lk(sMtx);
        sCapQueue.push_back(path);
    }
    if (!__PortGXFifoMarker(200, 1u << 8)) HostMarker(1u << 8);   // (the same, outside the stream when none is linked)
}
extern "C" uint64_t gxglue_frames(void) { return sFrames.load(std::memory_order_relaxed); }
extern "C" int gxglue_last_frame(const uint8_t** px, int* w, int* h) { gxglue_drain(); if (sLastFrame.empty()) return 0; *px = sLastFrame.data(); *w = sLastW; *h = sLastH; return 1; }
extern "C" uint64_t gxglue_frontend_ns(void) { return sFeNs.load(std::memory_order_relaxed); }
extern "C" uint64_t gxglue_stream_bytes(void) { return sBytes.load(std::memory_order_relaxed); }
extern "C" uint64_t gxglue_backend_ns(void) { return gBackNs.load(std::memory_order_relaxed); }
extern "C" void gxglue_reset_stats(void) { sFeNs = 0; sFeBufNs = 0; sBytes = 0; gBackNs = 0; }

extern "C" uint32_t __PortGXPeekARGB(uint16_t, uint16_t) { return 0xFFFFFFFFu; }  // no read-back: "fully visible", as Galaxy's vgx path
extern "C" uint32_t __PortGXPeekZ(uint16_t, uint16_t) { return 0x00FFFFFFu; }

// (GXV_FE_TWOCORE: vgx's second worker asks, at a byte-order marker, whether the table already holds the value; vgx_state.cpp, kind 200 op 0)
extern "C" int vgx2_host_array_le(int index) { return sArrayLE[index & 15].load(std::memory_order_relaxed) != 0 ? 1 : 0; }

// (fecut: the game's register shadow, gx_fifo_gc.c: the display lists the front end found writing registers, and a line for log.txt)
namespace vgx { uint32_t DlStateSeen(); void SetHsdStateListPool(const void* p, uint32_t n); void VisfixLog(const char* line); }
extern "C" void gxglue_set_statelist_pool(const void* p, uint32_t n) { vgx::SetHsdStateListPool(p, n); }
extern "C" uint32_t gxglue_dl_state_seen(void) { return vgx::DlStateSeen(); }
extern "C" void gxglue_log_line(const char* line) { vgx::VisfixLog(line); }

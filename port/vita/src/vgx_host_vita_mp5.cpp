// SPDX-License-Identifier: Unlicense
// Mario Party 5 Vita port: the Vita host of vgx.  Starts vitaGL (960x544), is the present of the back end, and places the renderer's threads
// (core table in vita_cores.h).  Reduced from Melee HD's platforms/vita-hd/src/vgx_host_vita_hd.cpp (itself reduced from Galaxy 3.1.2's
// vgx_host_galaxy_vita.cpp): no loading screen, no movie overlay, no net dialogs, no present governor, no shader pack.  What is kept is the vitaGL
// start-up (pools sized from the free memory, fixed semantic bindings, shader patcher, collector thread, Galaxy's vp34/wave7 switches) and the present
// (the finished EFB is blitted to the 960x544 display, vglSwapBuffers).
//
// How the game reaches it: runtime/gx_game.c's host_gx_init() calls gxglue_init(); the link wraps that call (-Wl,--wrap=gxglue_init) so that
// __wrap_gxglue_init below sets the render size (960x544; vgx multisamples the EFB 2x: GXV_RENDER_MSAA default 2), installs the thread-placement
// hooks and turns the headless flag off before calling the real one.  gxglue_init then asks vgx::host::CreateContext() (here) for the GL context
// on the thread that owns it: StartVitaGl.
//
// NOT RUN: compiled and linked only.
#define VGX_VITA_NO_GL_ROUTING 1
#include "../../include/port/test_env.h"
#include "ui/ui.h"
#ifndef MP5_VITA_GXM
#define MP5_VITA_GXM 0
#endif
#if !MP5_VITA_GXM
#include <GLES2/gl2.h>
#include <vitaGL.h>
#endif


#include <psp2/display.h>
#include <psp2/gxm.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/types.h>

#include <atomic>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <malloc.h>

#include "gxglue.h"
#include "vgx_cmd.h"
#include "vgx_directdisplay.h"
#include "vgx_fesplit.h"
#include "vgx_fepar.h"      // vgx::fepar::SetOwnCore (GXV_PARDEC)
#include "vgx_shadergen.h"
#include "vgx_state.h"   // vgx::SetTextureBudget
#include "vgx_twocore.h"  // vgx::two::SetThreadInit (GXV_FE_TWOCORE)
#include "vita_cores.h"
#include "vita_fpu.h"
extern "C" {
#include "vita_log.h"
#include "vita_sampler.h"
}
#include "vita_options.h"
#include "vita_paths.h"
#include "vita_io.h"
#include "gxm_backend.h"   // port/gxm (stubs when the vitaGL back end is built)

// shader compiler options (Melee HD hd_shaderpack.h: they decide what a compiled shader looks like)
#define HD_SHARK_OPT 3           /* SHARK_OPT_FAST */
#define HD_SHARK_FASTMATH 1
#define HD_SHARK_FRAG_FASTPREC 1
#define HD_SHARK_FRAG_FASTINT 1

#if !MP5_VITA_GXM
// vitaGL entry points of Galaxy's patched libvitaGL.a (vdeps; the same archive is linked here).  Weak, as in Galaxy's host: an archive without one
// leaves the pointer null and the switch is logged as absent instead of failing the link.  Some of these are also declared (non-weak) by vitaGL.h.
extern "C" {
void vglSetMaskKeep(GLboolean on) __attribute__((weak));              // patches/0018 (MASK_KEEP)
void vglSetMaskKeepDisplay(GLboolean on) __attribute__((weak));       // patches/0022
GLboolean vglColorLoadSkip(GLboolean arm) __attribute__((weak));      // patches/0021
GLboolean vglColorLoadSkipColor(GLboolean arm, uint32_t rgba) __attribute__((weak));   // patches/0028 (vp26)
GLboolean vglColorLoadFrom(GLuint tex) __attribute__((weak));         // patches/0019 (COLOR_LOAD_FROM)
GLboolean vglSetNextSceneValidRegion(GLint xMax, GLint yMax) __attribute__((weak));    // patches/0028 (VP26_VALID_REGION)
void vglUseVramForUSSE(GLboolean usage) __attribute__((weak));
void vglSetFramebufferDetachKeep(GLboolean on) __attribute__((weak));  // vp34 patches 0040/0041/0043
void vglSetWriteCopy(int mode) __attribute__((weak));
void vglSetWriteCopyFallback(int on) __attribute__((weak));
void vglSetTextureCopyDma(int mode) __attribute__((weak));
void vglSetRenderTargetPool(uint32_t count, uint32_t kib) __attribute__((weak));
void vglSetTiledTargets(int mode) __attribute__((weak));               // wave7 patches 0044/0047
void vglSetTiledOffscreenDepth(GLboolean enable) __attribute__((weak));
void vglReserveCompressedMips(GLboolean enable) __attribute__((weak));
void vglPrecompDirectDraws(int enable, uint32_t max_records) __attribute__((weak));
void vglSetupCachedStream(uint32_t slice_bytes, void (*flush)(void*, uint32_t)) __attribute__((weak));
void vglSetStreamFlushAtScene(GLboolean on) __attribute__((weak));
void vglSetCircularPoolSize(uint32_t size) __attribute__((weak));
void vglSetDisplayCallback(void (*cb)(void*)) __attribute__((weak));   // vitaGL: called on the display queue thread with each buffer as the panel takes it
int vglSetNextFlip(GLuint name) __attribute__((weak));                 // vitaGL patch 0030 (GXV_DIRECT_DISPLAY)
uint32_t vglGetDisplayFailure(uint32_t* out) __attribute__((weak));
void vglSetNextSceneDepthModes(GLboolean load, GLboolean store) __attribute__((weak)); // DEPTH_HINT
uint32_t vglSetStateCache(uint32_t mask) __attribute__((weak));
void vglSetLazyClear(GLboolean on) __attribute__((weak));
void vglSetUniformRingMem(int cdram) __attribute__((weak));
// kubridge (libkubridge_stub_weak.a): without kubridge.skprx the stubs answer -1 instead of failing the load (Galaxy's probe, StartGl).
// These two are STRONG references on purpose (becut): a weak undefined reference never makes ld extract a member from an archive, so with
// __attribute__((weak)) both stayed NULL and the probe below always said "missing" (build 23: "-> -2", ordinary stream allocations), even on a console
// with kubridge.skprx.  The archive's own imports are weak, so without the module the stubs answer -1 and the load still works (Galaxy links them with
// --require-defined for the same reason; hd-link.sh gets the same through becut.patch).
void kuKernelFlushCaches(const void* ptr, SceSize len);
int kuPowerGetSysClockFrequency(void);
}
#endif // !MP5_VITA_GXM
#if MP5_VITA_GXM && defined(MP5_VITA_KUBRIDGE)
extern "C" {   // kubridge (weak imports behind vita_kubridge_guard.c's wrappers): only MP5_GXM_ARENA=1 asks for it
void kuKernelFlushCaches(const void* ptr, SceSize len);
int kuPowerGetSysClockFrequency(void);
}
#endif
// CPU time the calling thread has used (the back end's GXV_BE_PROF "ms CPU" column, the controller's load estimate): weak in vgx, never defined here before, so
// be-prof printed 0.00 for CPU.  runClocks is brought up to date when a thread leaves its core: over a 5 s window the sums hold (Galaxy's definition).
extern "C" int64_t port_thread_cpu_us(void) {
    SceKernelThreadInfo info{};
    info.size = sizeof(info);
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0) return 0;
    return static_cast<int64_t>(info.runClocks);
}

// The basic log line sink the vgx back end calls through a weak symbol (vgx_backend_gl.cpp, vgx_autoq.cpp): this port never defined it, so every
// "gpu-scenes:", "pace23:", "autoq" summary line, ... was silently dropped (build 23: GXV_GPU_SCENES=1 printed nothing).  Forwards to the platform log.
extern "C" void port_log_summary(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
extern "C" void port_log_summary(const char* fmt, ...) {
    // melee_vita_log_info has a 512-byte line buffer: a longer line (be-census, be-prof, gpu-scenes, fecut's) is written in pieces of at most 440 bytes,
    // the later ones starting with "+ " so a reader can join them.  Pieces are cut at a space where there is one.
    // Which lines: the vgx back end writes dozens of kinds (some every few hundred pictures: "maskfull-fix:" was a fifth of the build-23 log).  By default a line
    // goes to the log when it starts with one of kShown (the ones the owner's tests read) or "[" (tagged subsystem lines); MELEE_LOG_SUMMARY=1 (config.txt)
    // writes every line.
    // Native Vita LwMutex with atomic 3-state init (never std::mutex / __cxa_guard_acquire, so sceKernelCreateThread callers never touch pthread TLS).
    struct NativeSummaryLock {
        alignas(8) SceKernelLwMutexWork work{};
        std::atomic<int> state{0};   // 0 = uninit, 1 = initing, 2 = LwMutex ready, 3 = spin fallback
        std::atomic<int> spin{0};
        void lock() {
            int st = state.load(std::memory_order_acquire);
            if (__builtin_expect(st < 2, 0)) {
                int expected = 0;
                if (state.compare_exchange_strong(expected, 1, std::memory_order_acq_rel, std::memory_order_acquire)) {
                    const int rc = sceKernelCreateLwMutex(&work, "mp5_logsum", 0, 0, nullptr);
                    st = rc >= 0 ? 2 : 3;
                    state.store(st, std::memory_order_release);
                } else {
                    while ((st = state.load(std::memory_order_acquire)) == 1) sceKernelDelayThread(50);
                }
            }
            if (st == 2) sceKernelLockLwMutex(&work, 1, nullptr);
            else while (spin.exchange(1, std::memory_order_acquire) != 0) sceKernelDelayThread(50);
        }
        void unlock() {
            if (state.load(std::memory_order_relaxed) == 2) sceKernelUnlockLwMutex(&work, 1);
            else spin.store(0, std::memory_order_release);
        }
    };
    struct LockGuard {
        NativeSummaryLock& m;
        explicit LockGuard(NativeSummaryLock& mtx) : m(mtx) { m.lock(); }
        ~LockGuard() { m.unlock(); }
    };
    static char line[4096];
    static NativeSummaryLock mu;
    static int all = -1;
    LockGuard lock(mu);
    va_list ap;
    va_start(ap, fmt);
    const int n = std::vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    if (all < 0) { const char* e = std::getenv("MELEE_LOG_SUMMARY"); all = (e && *e == '1') ? 1 : 0; }
    if (!all && line[0] != '[') {
        static const char* const kShown[] = {"gpu-scenes", "gpucensus", "be-", "stutter", "autoq", "pace", "present", "fetwo", "feprof", "fecut", "shaderpack", "vram",
                                             "loading", "load-split", "boot", "warn", "error", "fatal", "scene", "hitch", "texbudget", "tex-", "uni-", "sharp", "pix23", "gpu960"};
        bool shown = false;
        for (const char* p : kShown) if (std::strncmp(line, p, std::strlen(p)) == 0) { shown = true; break; }
        if (!shown) return;
    }
    size_t len = n < 0 ? 0 : (static_cast<size_t>(n) < sizeof line ? static_cast<size_t>(n) : sizeof line - 1);
    constexpr size_t kPiece = 440;
    size_t at = 0;
    bool first = true;
    while (at < len || first) {
        size_t take = len - at;
        if (take > kPiece) {
            take = kPiece;
            for (size_t k = take; k > kPiece / 2; --k)
                if (line[at + k] == ' ') { take = k; break; }
        }
        melee_vita_log_info("%s%.*s", first ? "" : "+ ", static_cast<int>(take), line + at);
        at += take;
        while (at < len && line[at] == ' ') ++at;
        first = false;
    }
}
#if !MP5_VITA_GXM
extern "C" void np_vita_radio_dialog_render(void) __attribute__((weak));
extern "C" bool np_vita_radio_dialog_active(void) __attribute__((weak));
extern "C" int np_vita_radio_dialog_prepare(bool surface_ready) __attribute__((weak));
namespace {

constexpr int kScreenW = 960, kScreenH = 544;

std::atomic<uint32_t> g_swaps{0};

void BlitRect(GLuint readFbo, int sx, int sy, int sw, int sh, int dx, int dy, int dw, int dh) {
    glBindFramebuffer(GL_READ_FRAMEBUFFER, readFbo);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    // rows are given bottom-up: GL row 0 holds the top row of the picture
    glBlitFramebuffer(sx, sy + sh, sx + sw, sy, dx, dy, dx + dw, dy + dh, GL_COLOR_BUFFER_BIT, GL_LINEAR);
}

// E3 (port/include/port/aspect.h): the game tags every display copy "wide" (a 960:544 picture in the 640x480 EFB: fill the screen) or not (a 4:3 picture: shown whole
// at the screen's height, centred, side bars).  MP5_VITA_STRETCH=1 (or GXV_VITA_WIDE=1; the Settings page's "Full screen") stretches 4:3 pictures over the screen too.
extern "C" int port_present_pillar_style(void);   // runtime/widescreen.c: 1 = edge-extend bars (default), 0 = black (MP5_PILLAR=black)
bool WantStretch() {
    static std::atomic<int> s{-1};   /* a player setting (Settings > Screen > Full screen, mp5_settings.c env_put), not a test hook: keep it in release builds */
    int v = s.load(std::memory_order_relaxed);
    if (__builtin_expect(v < 0, 0)) {
        const char* e = std::getenv("MP5_VITA_STRETCH");
        if (!e) e = std::getenv("GXV_VITA_WIDE");
        v = (e && *e == '1') ? 1 : 0;
        s.store(v, std::memory_order_relaxed);
    }
    if (v != 0) return true;
    uint32_t flags = 0;
    gxglue_picture_tag(&flags, nullptr);
    return (flags & 1u) != 0;
}

void PresentPicture(unsigned efb, int x, int y, int w, int h, int& outDx, int& outDw) {
    const bool wide = WantStretch();
    constexpr int kPicW = (kScreenH * 4 + 1) / 3, kPicX = (kScreenW - kPicW) / 2;
    const int dx = wide ? 0 : kPicX, dw = wide ? kScreenW : kPicW;
    outDx = dx;
    outDw = dw;
    const float sharpen = vgx::backend::SharpenAmount(w, h, dw, kScreenH);
    const float sharpArg = sharpen < 0.05f ? 0.0f : sharpen;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    if (vglSetNextSceneDepthModes) vglSetNextSceneDepthModes(GL_FALSE, GL_FALSE);
    if (!wide) {
        glClearColor(0.f, 0.f, 0.f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);   // every buffer of the swap chain: the side bars
        if (port_present_pillar_style() == 1 && w > 2) {   // edge-extend: the picture's outer column stretched over each bar (the host's reference also blurs and darkens)
            BlitRect(efb, x, y, 1, h, 0, 0, kPicX, kScreenH);
            BlitRect(efb, x + w - 1, y, 1, h, kPicX + kPicW, 0, kScreenW - kPicX - kPicW, kScreenH);
        }
    }
    if (!vgx::backend::PresentEdgeAA(0, x, y, w, h, dx, 0, dw, kScreenH, sharpArg, true)) {
        if (sharpArg <= 0.0f || !vgx::backend::PresentSharpened(0, x, y, w, h, dx, 0, dw, kScreenH, sharpArg, true))
            BlitRect(efb, x, y, w, h, dx, 0, dw, kScreenH);
    }
}

// The back end's present hook (vgx_cmd.h): called at every display copy with the EFB framebuffer still bound.
bool PresentDisplayCopy(unsigned efb, int x, int y, int w, int h) {
    if (mp5_ui_present_filter()) return true;   // the boot / loading screen still owns the display: drop this picture (no blit, no swap)
    const int phase = vgx::backend::PresentPhase(); // GXV_HUD_NATIVE: 0 whole present, 1 picture only (leave FBO 0 bound), 2 swap only
    const GLboolean scissor = glIsEnabled(GL_SCISSOR_TEST);
    if (scissor) glDisable(GL_SCISSOR_TEST);
    if (phase == 1) {
        int px = 0, pw = kScreenW;
        PresentPicture(efb, x, y, w, h, px, pw);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        vgx::backend::SetHudNativeTarget(0, px, 0, pw, kScreenH, true);
        return true; // display stays bound and scissor is the back end's to set
    }
    bool directFlip = false, directOffered = false;
    if (phase == 0) {
        if (vgx::backend::DirectDisplayMode() == 1 && vglSetNextFlip != nullptr && WantStretch()) {
            const unsigned id = vgx::backend::DirectDisplayOffer(x, y, w, h, 0, kScreenW, kScreenW, kScreenH, true);
            directOffered = id != 0;
            directFlip = directOffered && vglSetNextFlip(id) != 0;
        }
        if (!directFlip) {
            int px = 0, pw = kScreenW;
            PresentPicture(efb, x, y, w, h, px, pw);
        }
    }
    if (np_vita_radio_dialog_render) np_vita_radio_dialog_render();                       // M2-5: system dialogs (Nearby's NetCheck, the name keyboard) are drawn by the swap
    vglSwapBuffers(np_vita_radio_dialog_active && np_vita_radio_dialog_active() ? GL_TRUE : GL_FALSE);
    g_swaps.fetch_add(1, std::memory_order_relaxed);
    if (directOffered) vgx::backend::DirectDisplayResult(directFlip, directFlip ? vgx::dd::kDirect : vgx::dd::kRefused);
    vgx::backend::AutoQualitySwapped();
    glBindFramebuffer(GL_FRAMEBUFFER, efb);
    if (scissor) glEnable(GL_SCISSOR_TEST);
    return true;
}

// ---- vitaGL start-up -----------------------------------------------------------------------------------------------------------------
bool g_started = false;

long EnvL(const char* name, long def, long lo, long hi) {
    const char* e = std::getenv(name);
    if (!e || !*e) return def;
    long v = std::atol(e);
    return v < lo ? lo : (v > hi ? hi : v);
}

// One log line with what the system has left and what newlib's heap (the 160 MiB _newlib_heap_size_user) holds: the numbers for the memory budget.
void LogMemory(const char* when) {
    SceKernelFreeMemorySizeInfo f;
    std::memset(&f, 0, sizeof f);
    f.size = sizeof f;
    sceKernelGetFreeMemorySize(&f);
    const struct mallinfo mi = mallinfo();
    melee_vita_log_info("[vgx-vita] memory %s: free user %u KiB, cdram %u KiB, phycont %u KiB; newlib heap: arena %u KiB, in use %u KiB, free %u KiB",
                        when, static_cast<unsigned>(f.size_user / 1024), static_cast<unsigned>(f.size_cdram / 1024), static_cast<unsigned>(f.size_phycont / 1024),
                        static_cast<unsigned>(mi.arena / 1024), static_cast<unsigned>(mi.uordblks / 1024), static_cast<unsigned>(mi.fordblks / 1024));
}

void (*g_kuFlush)(const void*, SceSize) = nullptr;   // set by the kubridge probe only when kubridge answered

bool StartVitaGl() {
    if (g_started) return true;
    LogMemory("before vitaGL");
    SceKernelFreeMemorySizeInfo fr;
    std::memset(&fr, 0, sizeof fr);
    fr.size = sizeof fr;
    sceKernelGetFreeMemorySize(&fr);
    // Stream-buffer strategy, decided before vitaGL's pools are sized (Galaxy StartGl).  The shipped libvitaGL.a is built with HAVE_SCRATCH_MEMORY and both
    // vgl_dynamic_wants_scratch and vgl_stream_wants_scratch default to 1: GL_DYNAMIC_DRAW and GL_STREAM_DRAW buffers then live in the per-picture
    // circular pool and are overwritten two to three pictures later - wrong for any buffer that must outlive the picture (GXV_STATIC_USAGE=dynamic gives vgx's
    // static display-list buffers that hint).  So: dynamic never uses it; stream uses it only through a cached arena (cacheable memory written fast on the
    // A9, one kuKernelFlushCaches per scene), which needs kubridge.skprx (probed: its stubs answer -1 without it).
    // GXV_GXM_DIRECT=1 by default (becut; config.txt wins, 0 = the ordinary GL path).  The vgx back end reads it at the first draw.  Each scene draw is then ONE
    // vglDrawElementsDirect call (tools/vitagl patch 0013, in the linked libvitaGL.a) instead of SetLayout's glBindBuffer / glEnableVertexAttribArray /
    // up to fourteen glVertexAttribPointer calls and a vertex-program lookup keyed on the whole attribute set, and a draw's first-vertex offset is a parameter
    // of that call.  This build compiles vgx with GXV_ABSIDX_DEFAULT=0 (draw indices relative to the draw's own first vertex, a byte offset per draw), which on
    // the ordinary path made SetLayout re-point every attribute at (almost) every draw and kept GXV_BE_MERGE's draws apart; the direct call is what that profile
    // was meant to run with (Galaxy 3.1.2 ships it: GXV_GXM_DIRECT=1).  Host pictures cannot show it (no vitaGL there): see reports/p1-becut.md.
    setenv("GXV_GXM_DIRECT", "1", 0);
    long streamCached = 1, streamCachedKib = 1024;
    streamCached = EnvL("GXV_VGL_STREAM_CACHED", streamCached, 0, 1);
    streamCachedKib = EnvL("GXV_VGL_STREAM_CACHED_KIB", streamCachedKib, 256, 8192);
    // The two ku* calls are made ONLY when GXV_KUBRIDGE (default 1) allows it; GXV_KUBRIDGE=0 is the "no kubridge.skprx" path with no ku* call at all
    // (a way to test it without touching the tai config).  The function pointers go through an empty asm so that the compiler cannot fold the
    // null tests (the references are strong now, -Waddress): a stub that the loader left unresolved would still be seen as null here.
    // A weak import whose module is missing answers an error (Galaxy's probe relies on the same; <= 0 means absent).
    const bool kuAllowed = EnvL("GXV_KUBRIDGE", 1, 0, 1) != 0;
    void (*kuFlushP)(const void*, SceSize) = &kuKernelFlushCaches;
    int (*kuClockP)(void) = &kuPowerGetSysClockFrequency;
    __asm__ volatile("" : "+r"(kuFlushP), "+r"(kuClockP));
    const int kuClock = (kuAllowed && kuClockP != nullptr) ? kuClockP() : -2;
    const bool kubridgeReady = kuAllowed && kuFlushP != nullptr && kuClock > 0;
    g_kuFlush = kubridgeReady ? kuFlushP : nullptr;
    melee_vita_log_info("[vgx-vita] kubridge probe (GXV_KUBRIDGE=%d): kuKernelFlushCaches %s, kuPowerGetSysClockFrequency %s -> %d",
                        kuAllowed ? 1 : 0, kuFlushP != nullptr ? "linked" : "missing", kuClockP != nullptr ? "linked" : "missing", kuClock);
    const bool useCachedStream = streamCached && vglSetupCachedStream && kubridgeReady;
    const long scratchStream = EnvL("GXV_VITA_SCRATCH", useCachedStream ? 1 : 0, 0, 1);
    // vitaGL's default circular pool is 32 MiB of VGL_MEM_RAM, mostly unused when the stream buffers come from the cached arena or ordinary allocations;
    // Galaxy ships 6 MiB (a 2 MiB slice per display buffer) because its picture's vertex data goes to the cached arena.  Melee HD's first console match (hd-link-10,
    // the library's default of stream data in the pool, 6 MiB) logged "Circular pool overrun on frame N (Total of ~584 KB)" on EVERY frame: a picture needs about
    // 2.6 MiB of the pool, over the 2 MiB slice.  So 12 MiB (a 4 MiB slice per display buffer; GXV_VITA_CIRCULAR_MIB) unless the stream is driven from the pool
    // itself (16, as Galaxy).  Watch "Circular pool overrun" in the log (rate-limited by msc_vgl_printf: the first three, then every 600th).
    const bool circularDrivesStream = scratchStream != 0 && !useCachedStream;
    const long circularMib = EnvL("GXV_VITA_CIRCULAR_MIB", circularDrivesStream ? 16 : 12, 2, 64);
    if (vglSetCircularPoolSize) vglSetCircularPoolSize(static_cast<uint32_t>(circularMib) * 1024u * 1024u);
    else melee_vita_log_info("[vgx-vita] vglSetCircularPoolSize missing in this vitaGL: the default circular pool stays");

    // vitaGL's general pool: free main memory minus a reserve for the system, capped (Galaxy: 48 MiB, reserve 40).
    // MELEE_VGL_RAM_MIB / MELEE_VGL_RAM_RESERVE_MIB are this port's names (Galaxy: GXV_VITA_VGL_RAM_MIB / GXV_VITA_RAM_RESERVE_MIB, also read).
    const long ramLimitMib = EnvL("GXV_VITA_VGL_RAM_MIB", EnvL("MELEE_VGL_RAM_MIB", circularDrivesStream ? 64 : 48, 16, 192), 16, 192),
               reserveMib = EnvL("GXV_VITA_RAM_RESERVE_MIB", EnvL("MELEE_VGL_RAM_RESERVE_MIB", 40, 4, 200), 4, 200);
    int64_t ram = static_cast<int64_t>(fr.size_user) - reserveMib * 1024 * 1024;
    if (ram > ramLimitMib * 1024 * 1024) ram = ramLimitMib * 1024 * 1024;
    if (ram < 16ll * 1024 * 1024) ram = 16ll * 1024 * 1024;
    // video memory: what is free minus what sceGxm takes for itself (16 MiB parameter buffer + 2), minus what the hardware JPEG decoder takes when a movie
    // starts: jpeg_hw.c allocates its probe block (512 KiB) and its decode block (JPEG stream + YUV + coefficient buffers) from CDRAM
    // (SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW), after vitaGL has taken every other byte of it, and the 2 MiB spare above is thin for that.  So the decoder's
    // share is left out of vitaGL's request (GXV_THPHW_CDRAM_MIB, default 4, 0 = as before; GXV_VITA_CDRAM_RESERVE_MIB = Galaxy's name for the whole reserve).
    const long jpegCdramMib = EnvL("GXV_THPHW_CDRAM_MIB", 4, 0, 32);
    const long cdramReserveMib = EnvL("GXV_VITA_CDRAM_RESERVE_MIB", 18 + jpegCdramMib, 1, 100);
    int64_t cdram = static_cast<int64_t>(fr.size_cdram) - cdramReserveMib * 1024 * 1024;
    cdram &= ~static_cast<int64_t>(256 * 1024 - 1);
    if (cdram < 0) cdram = 0;
    int64_t phycont = fr.size_phycont > 0 ? fr.size_phycont : 0;
    // The hardware JPEG decoder (opening movie) wants physically contiguous memory of its own: leave 8 MiB out of vitaGL's request.
    const int64_t keep = EnvL("GXV_THPHW_PHYCONT_MIB", 8, 0, 64) * 1024ll * 1024ll;
    phycont = phycont > keep ? phycont - keep : 0;
    melee_vita_log_info("[vgx-vita] vitaGL pools requested: ram %u KiB, cdram %u KiB, phycont %u KiB (free: user %u KiB, cdram %u KiB, phycont %u KiB), circular pool %ld MiB, stream: %s",
                        static_cast<unsigned>(ram / 1024), static_cast<unsigned>(cdram / 1024), static_cast<unsigned>(phycont / 1024),
                        static_cast<unsigned>(fr.size_user / 1024), static_cast<unsigned>(fr.size_cdram / 1024), static_cast<unsigned>(fr.size_phycont / 1024),
                        circularMib, useCachedStream && scratchStream ? "cached arena (kuKernelFlushCaches)" : (scratchStream ? "per-picture pool" : "ordinary allocations"));

    // vgx compiles vertex and fragment shaders independently and links them in many combinations: fixed varying semantics (Galaxy StartGl).
    melee_vita_log_info("[vgx-vita] start: semantic bindings");
    vglSetSemanticBindingMode(VGL_MODE_GLOBAL);
    static const char* const kTex[8] = {"v_tex0", "v_tex1", "v_tex2", "v_tex3", "v_tex4", "v_tex5", "v_tex6", "v_tex7"};
    for (int i = 0; i < 8; ++i) vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>(kTex[i]), i, VGL_TYPE_TEXCOORD);
    vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>("v_col0"), 8, VGL_TYPE_TEXCOORD);
    vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>("v_col1"), 9, VGL_TYPE_TEXCOORD);
    vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>("v_uv"), 0, VGL_TYPE_TEXCOORD);
    vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>("v_fogc"), 0, VGL_TYPE_FOG);
    if (vgx::FogBindMode() == 2)
        vglAddSemanticBinding(reinterpret_cast<const GLchar* const*>(vgx::FogVaryingName()), vgx::FogBindSlot(), VGL_TYPE_TEXCOORD);

    melee_vita_log_info("[vgx-vita] start: scenes");
    // display: one scene per swap; framebuffer objects: the maximum (the EFB returns after every copy).  Galaxy: GXV_VITA_DISPLAY_SCENES / _FBO_SCENES.
    vglSetupRenderTargetScenesNum(static_cast<uint8_t>(EnvL("GXV_VITA_DISPLAY_SCENES", 1, 1, 8)), static_cast<uint8_t>(EnvL("GXV_VITA_FBO_SCENES", 8, 1, 8)));
    const long patcherMib = EnvL("GXV_VITA_PATCHER_MIB", 8, 1, 16);
    // GXV_VITA_USSE_CDRAM=1 (default 0; console A/B): the shader code pools and the fragment USSE ring in video memory (before vglInit).
    if (EnvL("GXV_VITA_USSE_CDRAM", 0, 0, 1)) {
        if (vglUseVramForUSSE) { vglUseVramForUSSE(GL_TRUE); melee_vita_log_info("[vgx-vita] GXV_VITA_USSE_CDRAM=1: shader code pools and the fragment USSE ring in video memory"); }
        else melee_vita_log_info("[vgx-vita] GXV_VITA_USSE_CDRAM=1 ignored: this vitaGL has no vglUseVramForUSSE");
    }
    {
        const long ringCdram = EnvL("GXV_VGL_RING_MEM_CDRAM", 1, 0, 1);
        if (vglSetUniformRingMem) {
            vglSetUniformRingMem(ringCdram != 0 ? 1 : 0);
            melee_vita_log_info("[vgx-vita] GXV_VGL_RING_MEM_CDRAM=%ld: vglSetUniformRingMem(%d)", ringCdram, ringCdram != 0 ? 1 : 0);
        } else {
            melee_vita_log_info("[vgx-vita] GXV_VGL_RING_MEM_CDRAM=%ld ignored: this vitaGL has no vglSetUniformRingMem", ringCdram);
        }
    }
    // The vitaGL scene features of Galaxy's host (vgx_host_galaxy_vita.cpp StartGl), each behind Galaxy's own switch and with Galaxy's shipped default.
    // All are weak symbols: a vitaGL without one logs "ignored".
    //  GXV_VGL_MASKKEEP=1 (Galaxy ships 1): a framebuffer-object scene that loads no depth begins with its scissor mask set instead of drawing a full-target
    //    mask quad (the EFB scenes of vgx's depth plan, pass and copy scenes).  GXV_VGL_MASKKEEP_DISPLAY=1 (default 1) does the same for the display's own
    //    scene, but only when that scene was hinted vglSetNextSceneDepthModes(load = GL_FALSE): without the hint it does nothing (patch 0022, gxm.c).
    //  GXV_VGL_LOADFROM / GXV_VGL_VALIDREGION / GXV_COLOR_LOADSKIP: all default to 0 (retail libSceGxm rejects color load-skip
    //    with 0x805B0000 and latches it off after the first frames; wired here for explicit opt-in console A/B only).
    {
        const long maskKeep = EnvL("GXV_VGL_MASKKEEP", 1, 0, 1);
        if (maskKeep && vglSetMaskKeep) {
            vglSetMaskKeep(GL_TRUE);
            const long maskKeepDisplay = EnvL("GXV_VGL_MASKKEEP_DISPLAY", 1, 0, 1);
            if (maskKeepDisplay && vglSetMaskKeepDisplay) vglSetMaskKeepDisplay(GL_TRUE);
            melee_vita_log_info("[vgx-vita] GXV_VGL_MASKKEEP=1 (display %ld): unloaded framebuffer-object scenes start with their scissor mask set", maskKeepDisplay);
        } else if (maskKeep) {
            melee_vita_log_info("[vgx-vita] GXV_VGL_MASKKEEP=1 ignored: this vitaGL has no vglSetMaskKeep");
        }
        if (EnvL("GXV_VGL_LOADFROM", 0, 0, 1)) {
            if (vglColorLoadFrom) {
                vgx::backend::SetColorLoadHook([](unsigned tex) { return vglColorLoadFrom(static_cast<GLuint>(tex)) == GL_TRUE; });
                melee_vita_log_info("[vgx-vita] GXV_VGL_LOADFROM=1: a swapped EFB colour buffer is loaded by the next EFB scene");
            } else melee_vita_log_info("[vgx-vita] GXV_VGL_LOADFROM=1 ignored: this vitaGL has no vglColorLoadFrom");
        }
        const long skip = EnvL("GXV_COLOR_LOADSKIP", 0, 0, 31);
        if (skip) {
            if (vglColorLoadSkip) {
                vgx::backend::SetColorSkipHook([](bool arm) { return vglColorLoadSkip(arm ? GL_TRUE : GL_FALSE) == GL_TRUE; });
                if ((skip & 16) && vglColorLoadSkipColor)
                    vgx::backend::SetColorSkipColorHook([](bool arm, uint32_t rgba) { return vglColorLoadSkipColor(arm ? GL_TRUE : GL_FALSE, rgba) == GL_TRUE; });
                melee_vita_log_info("[vgx-vita] GXV_COLOR_LOADSKIP=%ld (bits 1 EFB, 2 passes, 4 display, 8 copy scenes, 16 clear colour)%s", skip,
                                    (skip & 16) && !vglColorLoadSkipColor ? " - no vglColorLoadSkipColor: bits 1, 2 off" : "");
            } else melee_vita_log_info("[vgx-vita] GXV_COLOR_LOADSKIP=%ld ignored: this vitaGL has no vglColorLoadSkip", skip);
        }
        if (EnvL("GXV_VGL_VALIDREGION", 0, 0, 1)) {
            if (vglSetNextSceneValidRegion) {
                vgx::backend::SetValidRegionHook([](int, int, int x1, int y1) { return vglSetNextSceneValidRegion(x1, y1) == GL_TRUE; });
                melee_vita_log_info("[vgx-vita] GXV_VGL_VALIDREGION=1: small isolated passes begin with a GXM valid region");
            } else melee_vita_log_info("[vgx-vita] GXV_VGL_VALIDREGION=1 ignored: this vitaGL has no vglSetNextSceneValidRegion");
        }
    }
    vglSetupShaderPatcher(static_cast<unsigned>(patcherMib) * 1024u * 1024u, static_cast<unsigned>((patcherMib + 1) / 2) * 1024u * 1024u,
                          static_cast<unsigned>((patcherMib + 1) / 2) * 1024u * 1024u);
    // vitaGL's collector thread on the helper cores (not the game's core 0)
    melee_vita_log_info("[vgx-vita] start: patcher set; garbage collector");
    // The priority must stay inside the user range (0x40..0xBF absolute): 0x10000100 + 0x40 = 224 made vitaGL's thread creation fail, and
    // vitaGL then ends the process from gc_failure (sceKernelExitProcess(1), no dump) - the first console boot of 13 Dec.  Galaxy uses the default.
    vglSetupGarbageCollector(melee_cores_priority(MELEE_ROLE_HELPER), melee_cores_mask(MELEE_ROLE_HELPER));
    // The game paces itself (VIWaitForRetrace waits on the display's vblank counter): no second wait in the swap.
    vglWaitVblankStart(GL_FALSE);
    // Display buffers: vitaGL's default is three (two pictures may wait for the scan-out: up to two refreshes more input latency when the GPU is the
    // slower side).  config.txt MELEE_VITA_BUFFERS=2 asks for double buffering (the CPU then waits for the GPU at the swap): a tester switch to
    // measure the latency / frame time trade-off on the console; the default stays three until that is measured.
    if (melee_cfg_int("MP5_VITA_BUFFERS", 3) == 2) vglUseTripleBuffering(GL_FALSE);
    vglSetupScratchMemory(GL_FALSE, scratchStream ? GL_TRUE : GL_FALSE);   // (circular pool: sized above, before the RAM pool)
    if (useCachedStream && scratchStream) {
        vglSetupCachedStream(static_cast<uint32_t>(streamCachedKib) * 1024u,
                             +[](void* addr, uint32_t size) { if (g_kuFlush) g_kuFlush(addr, static_cast<SceSize>(size)); });
        if (vglSetStreamFlushAtScene) vglSetStreamFlushAtScene(GL_TRUE);
    }
    melee_vita_log_info("[vgx-vita] stream buffers: %s (kubridge %s, GXV_VITA_SCRATCH=%ld, GXV_VGL_STREAM_CACHED=%ld/%ld KiB)",
                        (useCachedStream && scratchStream) ? "cached stream arena" : (scratchStream ? "vitaGL's per-picture pool" : "ordinary allocations"),
                        kubridgeReady ? "ready" : "absent", scratchStream, streamCached, streamCachedKib);
    // fragment-only fast precision, as Galaxy 3.1.2 (GXV_FS_FASTPREC, default 1; the call only stores the compiler's options, it works before or after vglInit)
    melee_vita_log_info("[vgx-vita] start: shader compiler options");
    // (the options are part of the shader pack's ABI: hd_shaderpack.h)
    vglSetupRuntimeShaderCompilerFrag(static_cast<shark_opt>(HD_SHARK_OPT), HD_SHARK_FASTMATH, HD_SHARK_FRAG_FASTPREC, HD_SHARK_FRAG_FASTINT);
    melee_vita_log_info("[vgx-vita] start: vglInitWithCustomSizes");
    const GLboolean fellBack = vglInitWithCustomSizes(0, kScreenW, kScreenH, static_cast<int>(ram), static_cast<int>(cdram), static_cast<int>(phycont), 0,
                                                       SCE_GXM_MULTISAMPLE_NONE);
    melee_vita_log_info("[vgx-vita] start: vglInit returned %d (vram %d KiB, ram %d KiB)", static_cast<int>(fellBack),
                        static_cast<int>(vglMemTotal(VGL_MEM_VRAM) / 1024), static_cast<int>(vglMemTotal(VGL_MEM_RAM) / 1024));
    if (fellBack) melee_vita_log_info("[vgx-vita] vitaGL could not set %dx%d and fell back to a smaller display mode", kScreenW, kScreenH);
    if (vglMemTotal(VGL_MEM_VRAM) == 0 && vglMemTotal(VGL_MEM_RAM) == 0) {
        melee_vita_log_info("[vgx-vita] vitaGL started without any memory pool");
        return false;
    }
    // vitaGL vp34 / wave7 settings (Galaxy StartGl, "vp34 wins" and "vitaGL wave7"; Galaxy's shipped defaults, each switch as there):
    //   GXV_VGL_FBO_KEEP=1      detaching a framebuffer's colour texture keeps its render target and depth surface (no sceGxmCreateRenderTarget churn)
    //   GXV_VGL_RT_POOL=16/_KIB=8192   render-target pool: slot cap (0 = off) and driver KiB cap
    //   GXV_VGL_WRCOPY=3        write-combining copies into the uncached stream / uniform pools (3 = DMA from 8 KiB, NEON below); _FB=1 the fallback
    //   GXV_VGL_TEXCOPY_DMA=1   DMA engine for contiguous level-0 texture uploads of 8 KiB or more (2 = verify)
    //   GXV_VGL_TILED_RT=1      the framebuffer objects' colour targets in the GPU's tiled layout (0 off, 2 other mode); GXV_VGL_TILED_DEPTH=1 the same for
    //                           offscreen depth that is never sampled
    // vglReserveCompressedMips is armed per multi-level compressed upload by the library itself, so Galaxy leaves it off here too.
    {
        long fboKeep = EnvL("GXV_VGL_FBO_KEEP", 1, 0, 1), rtPool = EnvL("GXV_VGL_RT_POOL", 16, 0, 48), rtPoolKib = EnvL("GXV_VGL_RT_POOL_KIB", 8192, 0, 32768);
        long wrCopy = EnvL("GXV_VGL_WRCOPY", 3, 0, 3), wrCopyFb = EnvL("GXV_VGL_WRCOPY_FB", 1, 0, 1), texDma = EnvL("GXV_VGL_TEXCOPY_DMA", 1, 0, 2);
        long tiledRt = EnvL("GXV_VGL_TILED_RT", 1, 0, 2), tiledDepth = EnvL("GXV_VGL_TILED_DEPTH", 1, 0, 1), precomp = EnvL("GXV_VGL_PRECOMP", 1, 0, 1);
        long stateCache = EnvL("GXV_VGL_STATE_CACHE", 0x3F, 0, 0x3F), lazyClear = EnvL("GXV_VGL_LAZYCLEAR", 1, 0, 1);
        if (vglSetFramebufferDetachKeep) vglSetFramebufferDetachKeep(fboKeep ? GL_TRUE : GL_FALSE);
        if (vglSetRenderTargetPool) vglSetRenderTargetPool(static_cast<uint32_t>(rtPool), static_cast<uint32_t>(rtPoolKib));
        if (vglSetWriteCopyFallback) vglSetWriteCopyFallback(static_cast<int>(wrCopyFb));
        if (vglSetWriteCopy) vglSetWriteCopy(static_cast<int>(wrCopy));
        if (vglSetTextureCopyDma) vglSetTextureCopyDma(static_cast<int>(texDma));
        if (vglSetTiledTargets) vglSetTiledTargets(static_cast<int>(tiledRt));
        if (vglSetTiledOffscreenDepth) vglSetTiledOffscreenDepth(tiledDepth ? GL_TRUE : GL_FALSE);
        if (vglReserveCompressedMips) vglReserveCompressedMips(GL_FALSE);
        if (vglPrecompDirectDraws) vglPrecompDirectDraws(static_cast<int>(precomp), 4096u);
        if (vglSetStateCache) vglSetStateCache(static_cast<uint32_t>(stateCache));
        if (vglSetLazyClear) vglSetLazyClear(lazyClear ? GL_TRUE : GL_FALSE);
        melee_vita_log_info("[vgx-vita] vp34/wave7 vitaGL: fboKeep=%ld(%s) rtPool=%ld/%ldKiB(%s) wrcopy=%ld/fb=%ld(%s) texDma=%ld(%s) tiledRt=%ld(%s) tiledDepth=%ld(%s) precomp=%ld/4096(%s) stateCache=0x%lX(%s) lazyClear=%ld(%s) fsFastPrec=%ld",
                            fboKeep, vglSetFramebufferDetachKeep ? "on" : "absent", rtPool, rtPoolKib, vglSetRenderTargetPool ? "on" : "absent",
                            wrCopy, wrCopyFb, vglSetWriteCopy ? "on" : "absent", texDma, vglSetTextureCopyDma ? "on" : "absent",
                            tiledRt, vglSetTiledTargets ? "on" : "absent", tiledDepth, vglSetTiledOffscreenDepth ? "on" : "absent",
                            precomp, vglPrecompDirectDraws ? "on" : "absent", stateCache, vglSetStateCache ? "on" : "absent",
                            lazyClear, vglSetLazyClear ? "on" : "absent", static_cast<long>(HD_SHARK_FRAG_FASTPREC));
    }
    LogMemory("after vitaGL");
    melee_vita_log_info("[vgx-vita] GL: %s / %s / %s", reinterpret_cast<const char*>(glGetString(GL_VENDOR)), reinterpret_cast<const char*>(glGetString(GL_RENDERER)),
                        reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    glClearColor(0.f, 0.f, 0.f, 1.f);
    for (int i = 0; i < 3; ++i) {   // every buffer of the swap chain starts black (not while the loading screen holds the display: it would flash black over it)
        glClear(GL_COLOR_BUFFER_BIT);
        vglSwapBuffers(GL_FALSE);
        g_swaps.fetch_add(1, std::memory_order_relaxed);
    }
    // Texture memory: the cache otherwise only grows (menus, both teams' models, every stage visited) until video memory is gone.  Galaxy keeps 32 MiB of
    // RGBA8-equivalent guest textures (kTextureBudget); the least recently bound go first at a frame's end and a texture bound in the last few frames is never
    // freed, so a working set larger than the budget wins.  GXV_TEXBUDGET=<MiB> (0 = unlimited) is the renderer's own switch and wins over the default.
    if (!std::getenv("GXV_TEXBUDGET")) vgx::SetTextureBudget(32ull * 1024 * 1024);
    // vgx's static display-list buffers (GXV_STATICBUF; only with a display-list cache) take their memory from the pool the usage hint picks: Galaxy gives them
    // GL_DYNAMIC_DRAW (main memory) because the video pool is the scarcer one.  Nothing is created with it while hash_always keeps the cache off.
    setenv("GXV_STATIC_USAGE", "dynamic", 0);
    vgx::backend::SetPresentHook(PresentDisplayCopy);
    vgx::backend::SetProgressDisplay(0, kScreenW, kScreenH, nullptr);
    vgx::backend::SetHudNativeHost(kScreenW, kScreenH);
    vgx::backend::SetHudNativeDepth(true);
    g_started = true;
    return true;
}

} // namespace
#endif // !MP5_VITA_GXM
// ---- thread placement (vita_cores.h: one table for every thread of the platform) ------------------------------------------------------
// The threaded pipeline's front end (role 0) and back end (role 1), and vgx's finishing thread, place themselves first thing.  A role that the table lets
// onto the fourth core (CapUnlocker, proven: melee_cores_place_self, the core-3 policy of vita_cores.cpp) goes there; otherwise it gets its user core.
extern "C" {
void port_vita_rend_arena_register_player(void) __attribute__((weak));
void port_vita_rend_arena_register_render(void) __attribute__((weak));
}

void PlaceRole(MeleeRole role, const char* what) {
    port_sampler_note_thread(what);   // (tk_prof: the sampler finds this thread by its label, "vgx ...")
    int mask = melee_cores_place_self(role);
    const bool core3 = mask != 0;
    int rc = 0;
    if (!mask) {
        mask = melee_cores_mask(role);
        rc = sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), mask);
    }
    melee_vita_log_info("[vgx-vita] %s thread: affinity 0x%05X%s%s, priority 0x%X", what, static_cast<unsigned>(mask), core3 ? " (the fourth core)" : "", rc < 0 ? " (REFUSED)" : "",
                        static_cast<unsigned>(sceKernelGetThreadCurrentPriority()));
}
void PlaceGxThread(int role) {
    if (role == 0) {
        if (port_vita_rend_arena_register_player) port_vita_rend_arena_register_player();
    } else {
        if (port_vita_rend_arena_register_render) port_vita_rend_arena_register_render();
    }
    PlaceRole(role == 0 ? MELEE_ROLE_VGX_FRONT : MELEE_ROLE_VGX_BACK, role == 0 ? "vgx front end" : "vgx back end");
}
void PlaceFinisher(int /*core*/) {
    PlaceRole(MELEE_ROLE_VGX_FINISH, "vgx finishing");
    // (GXV_PARDEC: vertex decodes go to this thread only when the fourth core is its own)
    vgx::fepar::SetOwnCore(melee_cores_fourth_available() && melee_cores_role_wants_core3(MELEE_ROLE_VGX_FINISH));
    // one step above the back end that shares its core (Galaxy 3.1.2 SplitThreadInit): its records are waited for at the end of the picture
    const int cur = sceKernelGetThreadCurrentPriority();
    if (cur - 1 >= 0x40 && cur - 1 <= 0xBF) sceKernelChangeThreadPriority(0, cur - 1);
}

// GXV_FE_TWOCORE's second worker ("B", vgx_twocore_b*.cpp): vgx starts its thread when GXV_FE_TWOCORE=1|2 and asks here for the core.  Config picks it:
//   fe2_core=3 (default)  the fourth core (CapUnlocker, proven), shared with the finisher / skin worker / audio when those asked for it
//   fe2_core=1 | 2        that user core (1 = the back end's, 2 = the front end's "player" core)
// Returns 1 when placed, 0 when the core is not to be had: vgx then leaves the switch off ("the second worker could not have core N").  B runs below every
// thread whose work someone waits for: at least 0xA0 and two steps under the priority it started with (GXV_FE_TWOCORE_PRIO=0xNN sets an absolute one).
std::atomic<int> g_feTwoTid{-1};
int g_feTwoPrio = 0xA0, g_feTwoBoost = 0x8E;
int PlaceFeTwo(int core) {
    const int want = melee_cfg_int("fe2_core", core);
    int mask = 0;
    if (want == 3) {
        mask = melee_cores_place_self(MELEE_ROLE_VGX_FE2);
        if (!mask) { melee_vita_log_info("[vgx-vita] fe2: fe2_core=3 but the fourth core is not available (GXV_CORE3=0 or the probe failed)"); return 0; }
    } else if (want == 1 || want == 2) {
        melee_fpu_thread_init();
        mask = want == 1 ? 0x20000 : 0x40000;
        if (sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), mask) < 0) { melee_vita_log_info("[vgx-vita] fe2: core %d REFUSED", want); return 0; }
    } else {
        melee_vita_log_info("[vgx-vita] fe2: fe2_core=%d is not 1, 2 or 3", want);
        return 0;
    }
    int prio = sceKernelGetThreadCurrentPriority() + 2;
    if (prio < 0xA0) prio = 0xA0;   // (Galaxy's value: below the back end and the finisher, which run at the renderer threads' class)
    if (const char* e = std::getenv("GXV_FE_TWOCORE_PRIO")) if (*e) prio = static_cast<int>(std::strtol(e, nullptr, 0));
    if (prio > 0xBF) prio = 0xBF;
    int rc = 0;
    if (prio >= 0x40) rc = sceKernelChangeThreadPriority(0, prio);
    g_feTwoPrio = sceKernelGetThreadCurrentPriority();
    int boost = 0x8E;   // while the player waits for B's lock (port_vgx2_boost)
    if (const char* e = std::getenv("GXV_FE_TWOCORE_BOOST")) if (*e) boost = static_cast<int>(std::strtol(e, nullptr, 0));
    g_feTwoBoost = boost >= 0x40 && boost <= 0xBF ? boost : g_feTwoPrio;
    g_feTwoTid.store(sceKernelGetThreadId(), std::memory_order_relaxed);
    melee_vita_log_info("[vgx-vita] vgx second front-end worker (B): affinity 0x%05X%s, priority 0x%X%s, raised to 0x%X while the player waits for its lock", static_cast<unsigned>(mask),
                        want == 3 ? " (the fourth core)" : "", static_cast<unsigned>(g_feTwoPrio), rc < 0 ? " (GXV_FE_TWOCORE_PRIO REFUSED)" : "", static_cast<unsigned>(g_feTwoBoost));
    return 1;
}
// (vgx_twocore_impl.h) 1: the player raises B while it waits for the tables' lock B holds (priority inversion on the shared fourth core); 0: B gives the raise back at its next unlock
extern "C" void port_vgx2_boost(int on) {
    const int tid = g_feTwoTid.load(std::memory_order_relaxed);
    if (tid < 0) return;
    if (on) sceKernelChangeThreadPriority(tid, g_feTwoBoost);
    else sceKernelChangeThreadPriority(0, g_feTwoPrio);
}

// GXV_FEPROF=1|2 (vgx_feprof.h): the sampler thread wakes every ~100 us and reads two words; it goes on the fourth core when that is proven (the role of B), else on the
// helper cores, where its wake-ups cost the front end and the back end a context switch now and then.  Priority: the helpers'.
extern "C" void port_feprof_sampler_place(void) {
    int mask = melee_cores_place_self(MELEE_ROLE_VGX_FE2);
    const bool core3 = mask != 0;
    int rc = 0;
    if (!mask) { mask = melee_cores_mask(MELEE_ROLE_HELPER); rc = sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), mask); }
    // fecut: the thread is created at the default user priority (0x9F is what the console log of build 23 showed for it) and nothing lowered it, so a 10 kHz sleeper
    // (sceKernelDelayThread(100) = a timer interrupt and a switch every 100 us) competed with the threads that share its core, and the game hung at match start with
    // GXV_FEPROF=2.  It now sits at the lowest priority a thread can have here (it only counts; a late sample costs nothing) and wakes at 5 kHz unless GXV_FEPROF_US says
    // otherwise (config.txt GXV_FEPROF_US=100 restores the old rate).
    const int cur = sceKernelGetThreadCurrentPriority();
    int prc = 0;
    if (cur >= 0x40 && cur < 0xBF) prc = sceKernelChangeThreadPriority(0, 0xBF);
    if (!std::getenv("GXV_FEPROF_US")) setenv("GXV_FEPROF_US", "200", 0);
    melee_vita_log_info("[vgx-vita] GXV_FEPROF sampler thread: affinity 0x%05X%s%s, priority 0x%X -> 0x%X%s", static_cast<unsigned>(mask), core3 ? " (the fourth core)" : "", rc < 0 ? " (REFUSED)" : "",
                        static_cast<unsigned>(cur), static_cast<unsigned>(sceKernelGetThreadCurrentPriority()), prc < 0 ? " (REFUSED)" : "");
}

#if !MP5_VITA_GXM
// vgx_host_egl.cpp's counterpart: gxglue_init asks for the context on the calling (GX) thread.
namespace vgx::host {
bool CreateContext() {
    const bool ok = StartVitaGl();
    if (ok && np_vita_radio_dialog_prepare) np_vita_radio_dialog_prepare(true);   // M2-5: system dialogs of the net stack
    return ok;
}
} // namespace vgx::host
#endif
// M2-5 (multiplayer): vita_net.c draws the stall banner in the display callback; the VLink radio (vlink_vita_radio.cpp) asks the display path for its system dialog (weak: the net
// stack is always linked in this build, the weak form keeps a no-net link working)
extern "C" void mp5_vita_net_display_hook(void* framebuffer, int width, int height, int stride_pixels);
extern "C" int np_vita_radio_dialog_prepare(bool surface_ready) __attribute__((weak));
// ---- the glue's init, wrapped (see the head of this file) ------------------------------------------------------------------------------
static constexpr int kDisplayW = 960, kDisplayH = 544;
#if MP5_VITA_GXM && !defined(MELEE_VITA_RELEASE)
// Harvest mode (config.txt MP5_HARVEST_COMPILE=1, test builds only): the first console run that produces the shader pack in one go.
//   in : ux0:data/mp5/shaderpack/keys.dump (or app0:shaderpack/keys.dump) = port/vita/shaderpack/keys.dump, the texts the host tours harvested (MHSHTXT1)
//   out: ux0:data/mp5/shaderpack/mp5_gxp.pack (pack + the card cache's entries, stamped with this build's ABI), then the app quits; copy the pack to port/vita/shaderpack/ and
//        into the VPK as shaders/mp5_gxp.pack.  A list harvested under other GXV_* text switches or another generator version is refused (-3), nothing is written.
static void HarvestProgress(uint32_t done, uint32_t total) {
    sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);   // a long run must not be suspended
    mp5_ui_shader_compiled(done);
    if (done % 25 == 0 || done == total) melee_vita_log_info("[harvest] %u / %u shader texts", done, total);
}
static void mp5_harvest_compile_and_exit(void) {
    const char* kIn[2] = {MELEE_HD_ROOT "/shaderpack/keys.dump", "app0:shaderpack/keys.dump"};
    mio_mkdir(MELEE_HD_ROOT); mio_mkdir(MELEE_HD_ROOT "/shaderpack");
    const char* in = nullptr;
    for (const char* p : kIn) if (FILE* f = std::fopen(p, "rb")) { std::fclose(f); in = p; break; }
    if (!in) { melee_vita_log_boot("[harvest] MP5_HARVEST_COMPILE=1 but no keys.dump (looked in %s, %s): nothing to do", kIn[0], kIn[1]); sceKernelExitProcess(2); return; }
    melee_vita_log_boot("[harvest] compiling the key list %s (a few minutes) ...", in);
    // libshacccg recurses deeply: a thread of its own with 1 MiB of stack, on cores 1-2 (never core 3, which freezes the console)
    static const char* s_in;
    static int s_built;
    s_in = in; s_built = -1;
    const SceUID th = sceKernelCreateThread("mp5_harvest", [](SceSize, void*) -> int { s_built = mp5_gxm_precompile_dump(s_in, HarvestProgress); return 0; },
                                            0x10000100, 1024 * 1024, 0, 0x60000, nullptr);
    if (th >= 0 && sceKernelStartThread(th, 0, nullptr) >= 0) sceKernelWaitThreadEnd(th, nullptr, nullptr);
    else s_built = mp5_gxm_precompile_dump(in, HarvestProgress);
    if (th >= 0) sceKernelDeleteThread(th);
    const int built = s_built;
    if (built < 0) { melee_vita_log_boot("[harvest] FAILED: precompile -> %d (-2 bad file, -3 profile word / generator mismatch: see the [gxm] line)", built); sceKernelExitProcess(3); return; }
    const int n = mp5_gxm_export_pack(MELEE_HD_ROOT "/shaderpack/mp5_gxp.pack");
    melee_vita_log_boot("[harvest] compiled %d new shaders; pack %s: %d entries (-1 = write failed)", built, MELEE_HD_ROOT "/shaderpack/mp5_gxp.pack", n);
    sceKernelExitProcess(n >= 0 ? 0 : 4);
}
#endif
extern "C" int __real_gxglue_init(const gxglue_config* cfg);
extern "C" int __wrap_gxglue_init(const gxglue_config* cfg) {
    gxglue_config c;
    std::memset(&c, 0, sizeof c);
    if (cfg) c = *cfg;
    int rw = kDisplayW, rh = kDisplayH;
    if (const char* rs = std::getenv("GXV_RENDER_SIZE")) {
        int pw = 0, ph = 0;
        if (std::sscanf(rs, "%dx%d", &pw, &ph) == 2 && pw >= 0 && ph >= 0) { rw = pw; rh = ph; }
    }
    c.render_width = rw;
    c.render_height = rh;      // 960x544 EFB target, multisampled by vgx (GXV_RENDER_MSAA, default 2: the 2x MSAA of the port rules)
    c.headless = 0;
    c.auto_regions = 1;
    // HD texture packs (Dolphin format, GP5E01 names): MP5's own folders, never Melee HD's (a console with both games must not mix the two packs or caches).
    // A drop-in of Dolphin's Load/Textures/GP5E01 works.  Defaults only: GXV_HDTEX_PATH / GXV_HDTEX_CACHE / GXV_HDTEX=0 in config.txt win.  Oversized pictures
    // are refused by the loader (GXV_HDTEX_SRCMAX megapixels, default 4 on the Vita); the converter brings the rest down to GXV_HDTEX_MAXDIM.
    setenv("GXV_HDTEX_PATH", MP5_HDTEX_DIR, 0);
    setenv("GXV_HDTEX_CACHE", MP5_HDTEX_CACHE_DIR, 0);
    // The loader's own limits (48 MB of video memory, 32 MB of program memory) are Melee HD's: here the video pool holds about 50 MB free and the game's
    // heap runs a few MB short on boards.  They only matter with a pack installed (without one nothing is allocated and no thread starts).
    setenv("GXV_HDTEX_BUDGET", "16", 0);
    setenv("GXV_HDTEX_RAM", "8", 0);
    {
        const char* hp = std::getenv("GXV_HDTEX_PATH");
        if (hp && !std::strcmp(hp, MP5_HDTEX_DIR)) { mio_mkdir(MELEE_HD_ROOT); mio_mkdir(MP5_HDTEX_DIR); }   // so the player finds the folder
        melee_vita_log_boot("[hdtex] HD texture pack folder %s (cache %s): a Dolphin pack (Load/Textures/GP5E01) goes there; GXV_HDTEX=0 turns it off", hp ? hp : "?",
                            std::getenv("GXV_HDTEX_CACHE") ? std::getenv("GXV_HDTEX_CACHE") : "?");
    }
    // The runtime's write hooks are proven (19 Dec host verify sweep, MP5_GX_VERIFY=1 with hash_always=0: menus, party setup, 7 boards, a movie, results,
    // 42 minigames: 0 stale display lists / textures), so the cache trusts them by default; MP5_GX_HASH_ALWAYS=1 (and Safe Start) go back to content-hashing.
    c.hash_always = melee_cfg_int("MP5_GX_HASH_ALWAYS", 0) != 0;
    mp5_ui_stage(MP5_UI_STAGE_GRAPHICS);
    gxglue_set_thread_init(&PlaceGxThread);
    vgx::split::SetThreadInit(&PlaceFinisher);
    vgx::two::SetThreadInit(&PlaceFeTwo);
#if MP5_VITA_GXM
    // Direct-GXM back end (port/gxm): sceGxm is brought up here, before the glue's backend::Init (which only checks that it is up).  A failure is
    // final in this build (the vitaGL back end is another link: build with -DMP5_VITA_BACKEND=vitagl); the reason is in the log.
    {
        Mp5GxmConfig g;
        mp5_gxm_config_defaults(&g);
        g.display_width = kDisplayW; g.display_height = kDisplayH;
        g.render_width = c.render_width; g.render_height = c.render_height;
        g.msaa = melee_cfg_int("MP5_MSAA", 2);
        g.vsync_interval = 1;
        g.shader_pack_path = "app0:shaders/mp5_gxp.pack";                // inside the VPK (optional file)
        g.shader_cache_path = MELEE_HD_ROOT "/shader_cache.gxc";         // memory card; then compile with libshacccg
        g.sizing_path = MELEE_HD_ROOT "/gxm_sizing.txt";                 // measured per-frame uniform need kept between runs (ring sizes)
        g.compile_shaders = melee_cfg_int("MP5_COMPILE_SHADERS", 1);
        g.harvest_log = melee_cfg_int("MP5_HARVEST_LOG", 0);
#ifndef MELEE_VITA_RELEASE
        if (melee_cfg_int("MP5_MISS_LOG", 1)) g.miss_log_path = MELEE_HD_ROOT "/shader_miss.log";   // test builds: first miss of each shader vs the pack, key + scene (tools: port/vita/shaderpack)
#endif
        g.display_hook = mp5_vita_net_display_hook;                                        // M2-5: the multiplayer stall banner (vita_net.c); does nothing outside a stall
        g.present_filter = [] { return mp5_ui_present_filter(); };                         // the boot / loading screen owns the display until the game is ready
        g.shader_compiled_hook = [](uint32_t total) { mp5_ui_shader_compiled(total); };    // "N shaders compiled" on the loading screen
        g.log = [](const char* line) { melee_vita_log_info("[gxm] %s", line); };
#ifdef MP5_VITA_KUBRIDGE   // off by default (port/cmake/vita.cmake): without a cache_flush the back end refuses MP5_GXM_ARENA=1
        // the cache write-back for MP5_GXM_ARENA=1 (vita_kubridge_guard.c answers -1 and calls nothing without a usable kubridge)
        if (melee_cfg_int("MP5_GXM_ARENA", 0) > 0 || melee_cfg_int("MP5_GXM_COPYBENCH", 0) > 0)
            g.cache_flush = kuPowerGetSysClockFrequency() > 0 ? [](const void* p, uint32_t n) { kuKernelFlushCaches(p, n); } : static_cast<void (*)(const void*, uint32_t)>(nullptr);
#endif
        // front-end switches the GXM back end does not implement stay off (port/reports/p4-gxm.md)
        static const char* const kOff[] = {"GXV_HRW", "GXV_HUD_NATIVE", "GXV_DIRECT_DISPLAY"};
        for (const char* k : kOff) setenv(k, "0", 1);
        // Second round of shorter programs (set before the list below, which then leaves them alone): projected coordinates and indirect lookups (64 + 128),
        // D + mix(0, B, C) as D + B * C, and no per-light "is it black" branch in the vertex shaders: MP5's lights are lit, the branch cost more than the light.
        static const char* const kGxmShaderCuts2[][2] = {{"GXV_FS_TIGHT", "255"}, {"GXV_FS_MIXFOLD", "2"}, {"GXV_VS_LTSKIP", "0"}};
        for (const auto& kv : kGxmShaderCuts2) setenv(kv[0], kv[1], 0);
        // Safe GXM-compatible shader/ALU cuts (config.txt overrides via setenv(..., 0)).
        static const char* const kGxmShaderCuts[][2] = {
            {"GXV_FS_HALF", "3"}, {"GXV_FS_HALF_MINOR", "1"}, {"GXV_FS_TRIM", "1"}, {"GXV_FS_TRIM_PARTS", "1"}, {"GXV_FS_FINCLAMP", "1"},
            {"GXV_FS_ADEAD", "1"}, {"GXV_FS_NOCOLOR", "1"}, {"GXV_FS_REGS", "1"}, {"GXV_FS_ATEARLY", "1"}, {"GXV_FS_ATFAST", "2"},
            {"GXV_FS_TEXREUSE", "1"}, {"GXV_FS_MIXFOLD", "1"}, {"GXV_FS_PROJ", "1"}, {"GXV_VSOUT", "1"}, {"GXV_LTMERGE", "1"},
            {"GXV_VS_TRIM", "1"}, {"GXV_VS_LTSKIP", "1"}, {"GXV_TEXVEC2", "1"}, {"GXV_NODISCARD", "1"}, {"GXV_DISCARD_BLEND", "1"}, {"GXV_IND_VS", "1"},
            {"GXV_FS_TIGHT", "63"}, {"GXV_AT_TINY", "1"}, {"GXV_FOGVTX", "3"}, {"GXV_PIX_BLENDOFF", "2"}, {"GXV_PIX_ATPASS", "1"},   // (opaque solid models: mg78 18.2 -> 12.4 ms GPU) // measured 22 Dec: mg78 23.7 -> 19.3 ms GPU, mg36 18.7 -> 14.5, board 11.5 -> 9.5, same pictures
        };
        for (const auto& kv : kGxmShaderCuts) setenv(kv[0], kv[1], 0);
        mp5_boot_mark("graphics: sceGxm init begins");
        const int grc = mp5_gxm_init(&g);
        melee_vita_log_boot("[gxm] mp5_gxm_init -> %d (0 ok, -1 not built, -2 sceGxm failed, -3 no shader compiler and no pack)", grc);
        if (grc != 0) return grc;
        if (np_vita_radio_dialog_prepare) np_vita_radio_dialog_prepare(true);   // M2-5: the system's ad hoc dialog (Nearby) may now be drawn by the display path
#ifndef MELEE_VITA_RELEASE
        if (melee_cfg_int("MP5_HARVEST_COMPILE", 0)) mp5_harvest_compile_and_exit();   // test builds: compile the host-harvested key list, write the pack, quit (port/vita/shaderpack/README.md)
#endif
    }
#endif
    if (!std::getenv("GXV_TEXBUDGET")) {
        uint64_t budgetBytes = 32ull * 1024 * 1024;
        if (mp5_gxm_is_active()) {
            Mp5GxmInfo gi{};
            mp5_gxm_get_info(&gi);
            const uint64_t freeKb = gi.cdram_free_kb;
            const uint64_t availKb = freeKb > (12u << 10) ? (freeKb - (12u << 10)) : 0;
            constexpr uint64_t kMinKb = 24ull << 10, kMaxKb = 64ull << 10;
            const uint64_t clampedKb = availKb < kMinKb ? kMinKb : (availKb > kMaxKb ? kMaxKb : availKb);
            budgetBytes = clampedKb * 1024ull;
            melee_vita_log_info("[vgx-vita] texture budget: %llu MiB (CDRAM free %u KiB)", static_cast<unsigned long long>(clampedKb >> 10), gi.cdram_free_kb);
        }
        vgx::SetTextureBudget(budgetBytes);
    }
    mp5_boot_mark("graphics: sceGxm up, renderer glue starts");
    const int rc = __real_gxglue_init(&c);
    mp5_boot_mark("graphics: renderer glue ready");
    melee_vita_log_info("[vgx-vita] gxglue_init(%dx%d, hash_always=%d) -> %d; %s", c.render_width, c.render_height, c.hash_always, rc,
                        gxglue_threaded() ? "threaded: game -> front end -> back end" : "inline on the game thread");
    return rc;
}

extern "C" void mp5_vita_renderer_shutdown(void) { gxglue_shutdown(); }

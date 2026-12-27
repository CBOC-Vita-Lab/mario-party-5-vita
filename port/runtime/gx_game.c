/* MP5 host runtime: GX boundary. The game is compiled against its own TARGET_PC GX headers (aurora layout); the retail
 * SDK (mp5_gxsdk) writes the command stream. No dolphin headers here (they disagree with the SDK's). */
#undef GXSetArray
#include "port/test_env.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gxglue.h"
#include "host.h"

void GXSetArray(int attr, const void *data, uint8_t stride);   /* the SDK's (sdk/dolphin GXAttr.c) */

void port_GXSetArray(int attr, const void *data, uint8_t stride) {
    GXSetArray(attr, data, stride);
    gxglue_set_array_le(attr - 9, 1);      /* GX_VA_POS = 9 ... game arrays are host order (run time) or swapped at load */
}
void port_GXSetArrayLE(int attr, const void *data, uint32_t size, uint8_t stride, int le) {
    (void)size;
    GXSetArray(attr, data, stride);
    gxglue_set_array_le(attr - 9, le ? 1 : 0);
}
void GXInsertDebugMarker(const char *s) {}

/* E3: every display copy carries "this picture is wide" (port/aspect.h) to the present side, on the game thread, in stream order. */
#include "port/aspect.h"
static void e3_copy_hook(void) { gxglue_tag_picture(port_present_is_wide() ? 1u : 0u, 0); }

static int s_inited;
extern void Hu3DBakeWrite(const void *p, unsigned n); /* static baking (src/game/hsfbake.inc): was a baked mesh rewritten? */
extern int port_audio_on_mix_thread(void) __attribute__((weak));
void host_gx_notify_write(const void *p, size_t n) {
    if (port_audio_on_mix_thread && port_audio_on_mix_thread()) return;   /* audio stream buffers: never graphics data, and vgx is the game thread's */
    if (s_inited && n) { gxglue_notify_write(p, n); Hu3DBakeWrite(p, (unsigned)n); }
}
/* vertex data written by the skinning helper (never a display list, so none of the game thread's display-list tracking) */
extern void gxglue_notify_write_data(const void *p, size_t n);
void host_gx_notify_write_data(const void *p, size_t n) {
    if (s_inited && n) { gxglue_notify_write_data(p, n); Hu3DBakeWrite(p, (unsigned)n); }
}
/* changes whenever a write inside [p, p+n) was reported (4 KiB pages: also for a neighbour's) */
extern uint32_t gxglue_write_generation(const void *p, size_t n);
uint32_t host_gx_write_generation(const void *p, size_t n) { return s_inited && n ? gxglue_write_generation(p, n) : 0; }
void host_gx_notify_free(const void *p, size_t n) { if (s_inited && n) gxglue_notify_free(p, n); }

/* M0-8 slim host. MP5_GX = full | slim | off (host builds only; the Vita ignores it).
 *   null back end (build/host32): nothing to slim, the run is ~60 MB RSS whatever the value.
 *   gl back end (build/host32gl, Mesa llvmpipe): the default of ~1.4-2.6 GB RSS is llvmpipe's own rasteriser threads queueing
 *     scenes (port/reports/mp_m0_8.md), not vgx or the game. slim (the DEFAULT) = LP_NUM_THREADS=0 (rasterise on the game thread:
 *     ~220 MB, same pictures, faster on a loaded 2-core box); full = Mesa's default threading (an explicit LP_NUM_THREADS wins
 *     in every mode); off = slim plus a 160x120 render target unless --render was given (no picture checks, smallest GL run).
 *   Netplay tests with several instances: use the null build. */
#ifndef TARGET_VITA
extern void *eglGetProcAddress(const char *) __attribute__((weak));
static void host_gx_mode(void) {
    const char *m = MP5_TEST_ENV("MP5_GX");
    int full = m && !strcmp(m, "full"), off = m && !strcmp(m, "off");
    if (eglGetProcAddress) {
        if (!full) setenv("LP_NUM_THREADS", "0", 0);
        extern int host_gfx_render_w, host_gfx_render_h;
        if (off && !host_gfx_render_w) { host_gfx_render_w = 160; host_gfx_render_h = 120; }
    }
    host_log("GX: MP5_GX=%s backend=%s", m && *m ? m : "(slim)", eglGetProcAddress ? "gl (llvmpipe)" : "null");
}
#else
static void host_gx_mode(void) {}
#endif

void host_gx_init(void) {
    if (s_inited) return;
    host_gx_mode();
    gxglue_config cfg = {0};
    cfg.efb_width = 640; cfg.efb_height = 480;
    cfg.auto_regions = 1;
    /* Write-notify coherence (P6): DC*Range, DVD/ARAM reads, HuDecodeData and HuMemMemoryFree report writes. hash_always
     * (content-hash everything, no static lists) is the fallback: MP5_GX_HASH_ALWAYS=1. MP5_GX_VERIFY=1 keeps notify
     * mode but makes vgx re-hash trusted data and report anything that changed without a notification (see the
     * vgx stats report: "changed without a write notification"). */
    {
        const char *ha = MP5_TEST_ENV("MP5_GX_HASH_ALWAYS");
        const char *vf = MP5_TEST_ENV("MP5_GX_VERIFY");
        cfg.hash_always = (ha && *ha && *ha != '0') ? 1 : 0;
        if (vf && *vf && *vf != '0' && !cfg.hash_always) {
            setenv("GXV_DLCACHE", "verify", 0);
            setenv("GXV_TEXTRUST", "verify", 0);
            setenv("GXV_STATS", "1", 0);
        }
    }
    cfg.headless = 1;
    { extern int host_gfx_render_w, host_gfx_render_h; cfg.render_width = host_gfx_render_w; cfg.render_height = host_gfx_render_h; }
    int rc = gxglue_init(&cfg);
    if (rc) {
        fprintf(stderr, "host: gxglue_init failed (%d)\n", rc);
#ifdef __vita__
        {   /* (the app just closed before, with nothing on the screen) */
            char m[96];
            snprintf(m, sizeof m, rc == -3 ? "graphics: no shader compiler (libshacccg.suprx) and no shader pack" : "graphics could not start (%d): restart the console and try again", rc);
            host_fatal_exit(m);
        }
#endif
        exit(3);
    }
    s_inited = 1;
    gxglue_set_copy_hook(e3_copy_hook);
    /* P5: GX's logical physical space is 64 MiB (21-bit address>>5 fields) and the glue starts at 0x10000, so a 64 MB MEM1 does NOT fit: add() failed
     * silently and every array/display list/texture went through the 1 MiB auto-map windows, which cut a model's arrays at each 1 MiB boundary
     * ("[vgx] vertex array read out of range: attr 13 ..."). Register what fits (the tail, if any, still auto-maps). */
    {
        u32 sz = host_mem1_size(), room = (64u << 20) - 0x20000u;
        if (sz > room) sz = room;
        if (gxglue_add_region(host_mem1_base(), sz) == 0xFFFFFFFFu) fprintf(stderr, "[host] GX: MEM1 region not registered (falls back to auto-map windows)\n");
    }
    host_log("GX: gxglue up (backend per MP5_GX_BACKEND)");
}

/* ---- OS hooks the retail GX SDK needs (see sdk-gx README "Platform must provide") ---- */
void *__OSSetInterruptHandler(int irq, void *handler) { gxglue_irq_register(irq, (gxglue_irq_handler)handler); return 0; }
uint32_t __OSUnmaskInterrupts(uint32_t m) { return m; }
uint32_t __OSMaskInterrupts(uint32_t m) { return m; }
void OSClearContext(void *c) {}
void OSSetCurrentContext(void *c) {}
uint32_t PPCMfhid2(void) { return 0; }
void PPCMthid2(uint32_t v) {}
uint32_t PPCMfwpar(void) { return 0; }
void PPCMtwpar(uint32_t v) {}
void PPCSync(void) { __sync_synchronize(); }
/* real versions: runtime/os_thread_host.c (cooperative threads); removed here to avoid duplicates */

void port_gx_notify_free(const void *p, unsigned n) { host_gx_notify_free(p, n); }
extern void gxglue_notify_free_new(const void *p, size_t n);
void port_gx_notify_free_new(const void *p, unsigned n) { if (s_inited && n) gxglue_notify_free_new(p, n); }
void port_gx_cpu_copy(void *dest, unsigned size) { if (s_inited && size) gxglue_cpu_copy_mark(dest, size); }
void port_gx_cpu_sync(const void *p, unsigned size) { if (s_inited && size) gxglue_cpu_copy_sync(p, size); }
void port_gx_cpu_drop(const void *p, unsigned size) { if (s_inited && size) gxglue_cpu_copy_drop(p, size); }
void port_gx_overlay_reset(void) { if (s_inited) gxglue_overlay_reset(); }

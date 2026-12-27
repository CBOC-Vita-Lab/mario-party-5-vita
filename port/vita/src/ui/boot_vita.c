/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Vita side of the boot / loading / error screens: display buffers and thread, start-up probes (disc, save folder), the glue the rest of the platform calls.
 * Pixels and logic are bootui.c / bootui_ctl.c (also run by the host tests).  Design: docs/BOOTUI.md.
 *
 * How the screen holds the display: it owns two CDRAM framebuffers and shows them with sceDisplaySetFrameBuf (one picture per vblank, waiting for it,
 * the Strikers port's flicker lesson).  While it owns the display the renderer's present hook drops the game's pictures (melee_bootui_present_filter),
 * so vitaGL never swaps a black frame over the loading picture; at the end the picture fades to black and the first real swap replaces it. */
#include "ui.h"
#include "boot.h"
#include "boot_ctl.h"
#include "../vita_cores.h"
#include "../vita_log.h"
#include "../vita_options.h"
#include "../vita_paths.h"
#include "../vita_pace.h"
#include "../vita_power.h"
#include "../launch_guard.h"

#include <psp2/appmgr.h>
#include <psp2/ctrl.h>
#include <psp2/display.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#ifdef __vita__
#include <psp2/apputil.h>
#include <psp2/system_param.h>
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* boot_titleart.cpp: weak, so this file links with or without it */
const uint8_t* mp5_titleart_backdrop(int* width, int* height) __attribute__((weak));
unsigned mp5_titleart_backdrop_dim(unsigned screen_row) __attribute__((weak));
void mp5_titleart_set_blocked(int blocked) __attribute__((weak));

static void* s_buf[2];
static SceUID s_blk[2] = { -1, -1 };
static int s_cur;
static SceUID s_thread = -1;
static volatile int s_stop;
static int s_up;
static int s_test_run;                 /* an unattended run (boot-scene / debug switches): an error screen must not wait for a button forever */
static unsigned s_buttons_prev;
static int s_cache_peak;
static volatile int s_thread_done;   /* the screen thread has left its loop (it ends itself once the boot screen is finished and stall screens are off) */
static int s_free_countdown = -1;    /* game pictures to let pass before the display buffers are freed (the last frame we showed must be off the screen) */
static void set_fatal_noop(int on) { (void) on; }

static double ops_now(void) { return (double) sceKernelGetProcessTimeWide() / 1e6; }
static void ops_sleep(unsigned ms) { sceKernelDelayThread(ms * 1000u); }
static void ops_power(void) { mp5_power_ui_tick(); }
static void ops_hold(void) { mp5_power_hold_awake(); }
static void ops_log(const char* line) { melee_vita_log_info("%s", line); }

static void ops_show(const uint32_t* px)
{
    SceDisplayFrameBuf fb;
    if (!s_buf[0]) return;
    s_cur ^= 1;
    memcpy(s_buf[s_cur], px, (size_t) BOOTUI_W * BOOTUI_H * 4u);   /* one write-only copy from cached memory into the display buffer */
    memset(&fb, 0, sizeof fb);
    fb.size = sizeof fb;
    fb.base = s_buf[s_cur];
    fb.pitch = BOOTUI_W;
    fb.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;
    fb.width = BOOTUI_W;
    fb.height = BOOTUI_H;
    sceDisplaySetFrameBuf(&fb, SCE_DISPLAY_SETBUF_NEXTFRAME);
    mp5_vita_ui_wait_vblank();   /* not sceDisplayWaitSetFrameBuf: like sceDisplayWaitVblankStart it never returns while the panel is not scanning out (screen off / OLED-safe tests) */
}

static int circle_enter(void)
{
#ifdef __vita__
    static int s_cached = -1;
    if (s_cached < 0) {
        int v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &v) < 0) {
            SceAppUtilInitParam init = { 0 };
            SceAppUtilBootParam boot = { 0 };
            (void) sceAppUtilInit(&init, &boot);
            if (sceAppUtilSystemParamGetInt(SCE_SYSTEM_PARAM_ID_ENTER_BUTTON, &v) < 0)
                v = SCE_SYSTEM_PARAM_ENTER_BUTTON_CROSS;
        }
        s_cached = (v == SCE_SYSTEM_PARAM_ENTER_BUTTON_CIRCLE) ? 1 : 0;
    }
    return s_cached;
#else
    return 0;
#endif
}

static int ops_buttons(void)
{
    static int s_pstv = -1;
    SceCtrlData pad;
    unsigned down, now = 0;
    const unsigned confirm_btn = circle_enter() ? SCE_CTRL_CIRCLE : SCE_CTRL_CROSS;
    const unsigned cancel_btn = circle_enter() ? SCE_CTRL_CROSS : SCE_CTRL_CIRCLE;
#ifdef __vita__
    if (s_pstv < 0) s_pstv = (sceKernelIsPSVitaTV() > 0 && sceKernelGetModelForCDialog() == SCE_KERNEL_MODEL_VITATV) ? 1 : 0;
#else
    if (s_pstv < 0) s_pstv = sceKernelIsPSVitaTV() > 0 ? 1 : 0;
#endif
    if (s_pstv) {
        int port, any = 0;
        for (port = 1; port <= 4; ++port) {
            memset(&pad, 0, sizeof pad);
            if (sceCtrlPeekBufferPositiveExt2(port, &pad, 1) >= 1) {
                if ((pad.buttons & 0x00010000u) == 0u) now |= pad.buttons;
                any = 1;
            }
        }
        if (!any) {
            memset(&pad, 0, sizeof pad);
            if (sceCtrlPeekBufferPositiveExt2(0, &pad, 1) >= 1 && (pad.buttons & 0x00010000u) == 0u)
                now |= pad.buttons;
        }
    } else {
        memset(&pad, 0, sizeof pad);
        if (sceCtrlPeekBufferPositive(0, &pad, 1) < 1) return 0;
        if ((pad.buttons & 0x00010000u) == 0u) now = pad.buttons;
    }
    down = now & ~s_buttons_prev;
    s_buttons_prev = now;
    return ((down & confirm_btn) ? 1 : 0) | ((down & cancel_btn) ? 2 : 0) | ((down & SCE_CTRL_TRIANGLE) ? 4 : 0) | ((down & SCE_CTRL_UP) ? 8 : 0) | ((down & SCE_CTRL_DOWN) ? 16 : 0);
}

static float ops_cache_fraction(void) { return -1.f; }   /* no disc-cache warm-up stage in the MP5 port (yet): the boot screen ends when the game is ready */

static void ops_abort(const char* why)
{
    melee_vita_log_err("[bootui] %s: exiting", why ? why : "aborted");
    melee_launch_guard_disarm();   /* the player chose Exit on the stuck screen: a deliberate stop */
    melee_vita_log_stop();
    sceKernelExitProcess(-1);
}

static const BootUiOps k_ops = { ops_now, ops_show, ops_buttons, ops_sleep, ops_power, set_fatal_noop, ops_cache_fraction, ops_log, ops_abort, ops_hold };

static int screen_thread(SceSize args, void* argp)
{
    (void) args; (void) argp;
    int blocked = 0;
    while (!s_stop) {
        if (!bootui_ctl_active()) break;
        bootui_ctl_tick();
        if (mp5_titleart_set_blocked && bootui_ctl_owned() != blocked) { blocked = bootui_ctl_owned(); mp5_titleart_set_blocked(blocked); }   /* no title capture while we hold the display */
        if (!bootui_ctl_owned()) sceKernelDelayThread(50 * 1000);   /* watching for a stall: no need to run often */
    }
    if (mp5_titleart_set_blocked) mp5_titleart_set_blocked(0);
    s_thread_done = 1;
    return 0;
}


int mp5_ui_art_source(void)
{
    const char* v = melee_cfg_get("MP5_ART_SOURCE");
    if (v && (v[0] == 'g' || v[0] == 'G')) return MP5_ART_GENERIC;
    if (v && (v[0] == 'b' || v[0] == 'B')) return MP5_ART_BANNER;
    return MP5_ART_CAPTURE;
}

void mp5_ui_start(void)
{
    BootUiConfig cfg;
    const SceSize size = (BOOTUI_W * BOOTUI_H * 4 + 0x3FFFF) & ~0x3FFFFu;   /* CDRAM blocks come in 256 KiB steps */
    int i;
    if (s_up) return;
    s_test_run = melee_cfg_get("MP5_BOOT_SCENE") != NULL || melee_cfg_int("MP5_KEEP_AWAKE", 0) != 0 || melee_cfg_get("MP5_AUTOEXIT") != NULL;
    if (melee_cfg_int("MP5_BOOTUI", 1) == 0) { melee_vita_log_info("[bootui] off (MP5_BOOTUI=0): no loading or error screens"); return; }
    for (i = 0; i < 2; ++i) {
        s_blk[i] = sceKernelAllocMemBlock("mp5_bootui_fb", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, size, NULL);
        if (s_blk[i] < 0 || sceKernelGetMemBlockBase(s_blk[i], &s_buf[i]) < 0) {
            int j;
            melee_vita_log_info("[bootui] display buffer %d: 0x%08X: no loading or error screens", i, (unsigned) s_blk[i]);
            for (j = 0; j <= i; ++j) {
                if (s_blk[j] >= 0) { sceKernelFreeMemBlock(s_blk[j]); s_blk[j] = -1; }
                s_buf[j] = NULL;
            }
            return;
        }
        memset(s_buf[i], 0, size);
    }
    /* The art source: capture = the player's own title screen from an earlier start (the banner picture stays the first-boot fallback);
     * banner / generic = never use a capture. */
    if (mp5_ui_art_source() == MP5_ART_CAPTURE && mp5_titleart_backdrop) {
        int bw = 0, bh = 0;
        const uint8_t* bd = mp5_titleart_backdrop(&bw, &bh);
        if (bd && bootui_set_backdrop(bd, bw, bh, mp5_titleart_backdrop_dim)) melee_vita_log_info("[bootui] backdrop from the title capture (%dx%d)", bw, bh);
    }
    bootui_ctl_defaults(&cfg);
    { const int v = melee_cfg_int("MP5_BOOT_HINT", 90); cfg.hint_after_s = v > 0 ? (double) v : 1e9; }
    cfg.compile_awake = melee_cfg_int("MP5_COMPILE_AWAKE", 1) != 0;
    cfg.stalls = melee_cfg_int("MP5_BOOTUI_STALL", 1) != 0;
    { const int v = melee_cfg_int("MP5_BOOTUI_STALL_MS", 1000); if (v >= 300) cfg.stall_after_s = (double) v / 1000.0; }
    /* P5: no progress at all for 45 s: "Waiting... 0:45 without progress"; for 240 s (below 20 = never): "not getting anywhere", X keep waiting / O exit */
    { const int v = melee_cfg_int("MP5_BOOT_SLOW_S", 45); cfg.slow_note_s = v > 0 ? (double) v : 0.0; }
    { const int v = melee_cfg_int("MP5_BOOT_STUCK_S", 240); cfg.stuck_after_s = v >= 20 ? (double) v : 0.0; }
    cfg.stuck_answer_s = s_test_run ? 6.0 : 600.0;
    bootui_set_circle_enter(circle_enter());
    bootui_ctl_init(&k_ops, &cfg);
    s_thread = sceKernelCreateThread("mp5_bootui", screen_thread, melee_cores_priority(MELEE_ROLE_HELPER), 0x10000, 0, melee_cores_mask(MELEE_ROLE_HELPER), NULL);
    if (s_thread < 0 || sceKernelStartThread(s_thread, 0, NULL) < 0) {
        melee_vita_log_info("[bootui] thread: 0x%08X: no loading or error screens", (unsigned) s_thread);
        bootui_ctl_shutdown();
        s_buf[0] = NULL;   /* the thread never ran: the blocks can go at once */
        for (i = 0; i < 2; ++i) if (s_blk[i] >= 0) { sceKernelFreeMemBlock(s_blk[i]); s_blk[i] = -1; }
        return;
    }
    s_up = 1;
    melee_vita_log_info("[bootui] up at +%u ms (hint after %.0f s, stall screens %s, art source %d)", (unsigned) (sceKernelGetProcessTimeWide() / 1000u), cfg.hint_after_s, cfg.stalls ? "on" : "off", mp5_ui_art_source());
}

void mp5_ui_stage(int stage) { if (s_up) bootui_ctl_stage(stage); }
void mp5_ui_fraction(float f) { if (s_up) bootui_ctl_fraction(f); }
void mp5_ui_shader_compiled(unsigned total) { if (s_up) bootui_ctl_shader_compiled(total); }
void mp5_ui_activity(void) { if (s_up) bootui_ctl_activity(); }   /* P5: the no-progress clocks start again (vita_watchdog.c's progress pings) */

void mp5_ui_game_ready(void)
{
    static int said;
    if (!s_up) return;
    if (!said) { said = 1; melee_vita_log_info("[bootui] game ready at +%u ms", (unsigned) (sceKernelGetProcessTimeWide() / 1000u)); }
    bootui_ctl_game_ready();
}

/* Frees what the screen held, once its thread has ended (the lesson of the Galaxy cold-start crashes: a buffer freed under a running thread).
 * The last picture we showed stays on the display until the game's first swap replaces it: three game pictures are let through first. */
static void release_when_done(void)
{
    if (s_free_countdown < 0 || !s_up) return;
    if (!s_thread_done) {
        if (s_stop) return;
        return;
    }
    if (--s_free_countdown > 0) return;
    {
        int i;
        sceKernelWaitThreadEnd(s_thread, NULL, NULL);
        sceKernelDeleteThread(s_thread);
        s_thread = -1;
        bootui_ctl_shutdown();
        for (i = 0; i < 2; ++i) if (s_blk[i] >= 0) { sceKernelFreeMemBlock(s_blk[i]); s_blk[i] = -1; s_buf[i] = NULL; }
        s_up = 0;
        s_free_countdown = -1;
        melee_vita_log_info("[bootui] display buffers freed (thread had ended)");
    }
}

int mp5_ui_present_filter(void)
{
    int r;
    if (!s_up) return 0;
    r = bootui_ctl_present_filter();
    if (!r && !bootui_ctl_active()) {
        if (s_free_countdown < 0) s_free_countdown = 3;
        release_when_done();
    }
    return r;
}

int mp5_ui_can_prompt(void) { return s_up && bootui_ctl_active(); }   /* P5: the screen thread is alive, an error screen can be shown now */
int mp5_ui_owned(void) { return s_up ? bootui_ctl_owned() : 0; }
void mp5_ui_scene(int in_game_loop) { if (s_up) { bootui_ctl_scene(in_game_loop); mp5_ui_game_ready(); } }

void mp5_ui_shutdown(void)
{
    int i;
    if (!s_up) return;
    s_stop = 1;
    bootui_ctl_shutdown();
    if (s_thread >= 0) { sceKernelWaitThreadEnd(s_thread, NULL, NULL); sceKernelDeleteThread(s_thread); s_thread = -1; }   /* thread first, then the buffers */
    for (i = 0; i < 2; ++i) if (s_blk[i] >= 0) { sceKernelFreeMemBlock(s_blk[i]); s_blk[i] = -1; s_buf[i] = NULL; }
    s_up = 0;
}

void mp5_ui_set_banner_bytes(const unsigned char* bytes, unsigned size)
{
    if (mp5_ui_art_source() == MP5_ART_GENERIC) { melee_vita_log_info("[bootui] generic art: the disc banner is not used"); return; }
    if (bootui_set_banner(bytes, size)) melee_vita_log_info("[bootui] banner decoded (%u bytes)", size);
    else melee_vita_log_info("[bootui] banner not usable (%u bytes): plain title", size);
}

int mp5_ui_error(int err, const char* detail, int can_continue)
{
    int cont;
    melee_vita_log_err("[bootui] error screen %d (%s): %s", err, bootui_err_title(err), detail ? detail : "");
    melee_vita_log_flush();
    if (!s_up) return -1;   /* UI unavailable: no screen to ask on */
    /* an unattended run (a tester with vitacompanion) must not wait for a button: it gets the default answer after 4 s; a person gets 10 minutes */
    cont = bootui_ctl_error(err, detail, can_continue, s_test_run ? 4.0 : 600.0);
    if (cont == 0 && err != BUI_ERR_FATAL && err != BUI_ERR_OUT_OF_MEMORY && err != BUI_ERR_SAVE_READ)
        melee_launch_guard_disarm();   /* the player chose Exit on a non-fatal error screen: a deliberate stop */
    return cont;
}

void mp5_ui_fatal(const char* message)
{
    int err = BUI_ERR_FATAL;
    melee_vita_log_err("FATAL: %s", message ? message : "(no message)");
    melee_vita_log_flush();
    if (message && (strstr(message, "unable to allocate") || strstr(message, "out of memory") || strstr(message, "Out of memory") || strstr(message, "malloc")))
        err = BUI_ERR_OUT_OF_MEMORY;
    (void) mp5_ui_error(err, message, 0);
}

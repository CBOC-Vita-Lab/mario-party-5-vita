/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Hang watch and freeze button (P5).  Model: Melee HD's watchdog.c (platforms/vita-hd/src, thread-state line every 2 s, MELEE_WATCHDOG_DUMP).
 *
 * A low-priority thread wakes 10 times a second:
 *   - every tick it reads the pad (any port, PS TV too) for the freeze button: L + R + SELECT held 3 s.  That writes a "[FREEZE]" marker (with FATAL, so
 *     the previous-run log is also kept as log.txt.crash), copies log.txt to log.txt.freeze and offers "Close the game?" on the game's own screen
 *     (X keep playing, O close).  It reads the pad itself: the game thread may be the thing that is stuck.  Not armed during the first 5 s of the process
 *     (L + R at start is Safe Start, launch_guard.h).
 *   - every 2 s it looks whether anything moved (game frames, disc reads, loading steps: mp5_watchdog_note_progress) and
 *       test builds: log a "[WATCHDOG]" line with the game thread's state; at MP5_WATCHDOG_NOTE_S (45) of quiet a "no progress" note;
 *       all builds: at MP5_WATCHDOG_FATAL_S (240) of quiet ONE line "FATAL [WATCHDOG] no frame or progress for N s" (that is what a bug report is matched on);
 *       test builds: MP5_WATCHDOG_DUMP=<s> then crashes this thread on purpose so the system writes a core dump with every thread (ux0:data/psp2core-*.psp2dmp).
 * The loading screen's own "no progress" / "not getting anywhere" screens (ui/boot_ctl.c) use the same 45 / 240 s rules for start-up and loads.
 * On by default; MP5_WATCHDOG=0 turns it off.  The pure logic is vita_watchdog_core.h (tests/watchdog_test.c). */
#include "vita_watchdog.h"
#include "vita_watchdog_core.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_paths.h"
#include "ui/boot.h"

#include <stdio.h>
#include <string.h>

#ifndef MP5_WATCHDOG_TEST
#include "vita_cores.h"
#include "launch_guard.h"
#include <psp2/ctrl.h>
#include <psp2/io/fcntl.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#endif

/* ui/boot_vita.c (declared here: ui.h only declares them for the console build) */
int mp5_ui_error(int err, const char* detail, int can_continue);
int mp5_ui_can_prompt(void);

extern int host_card_sleep_barrier(unsigned ms) __attribute__((weak));   /* card_host.c */

#define WD_FREEZE_HOLD_S 3.0
#define WD_ARM_AFTER_S   5.0     /* the freeze button is ignored in the first seconds: L + R at start is Safe Start */
#define WD_STAT_EVERY_S  2.0

static volatile unsigned s_progress;
void mp5_watchdog_frame(void) { __atomic_add_fetch(&s_progress, 1u, __ATOMIC_RELAXED); }
void mp5_watchdog_note_progress(void) { __atomic_add_fetch(&s_progress, 1u, __ATOMIC_RELAXED); }
unsigned mp5_watchdog_progress(void) { return __atomic_load_n(&s_progress, __ATOMIC_RELAXED); }

static Mp5WdProgress s_prog;
static Mp5WdCombo s_combo;
static double s_note_s = 45.0, s_fatal_s = 240.0, s_dump_s;
static double s_next_stat;
static unsigned s_ticks_fatal;     /* how many FATAL lines were written (the test reads it through mp5_watchdog_test_fatal_lines) */

/* the log copy of the freeze button: log.txt -> log.txt.freeze (the log is flushed first) */
static void copy_log_for_freeze(void)
{
    melee_vita_log_flush();
#ifdef __vita__
    {
        char buf[2048];
        SceUID in = sceIoOpen(MELEE_HD_ROOT "/log.txt", SCE_O_RDONLY, 0);
        SceUID out;
        int n;
        if (in < 0) return;
        out = sceIoOpen(MELEE_HD_ROOT "/log.txt.freeze", SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666);
        if (out < 0) { sceIoClose(in); return; }
        while ((n = sceIoRead(in, buf, sizeof buf)) > 0) {
            int off = 0;
            while (off < n) {
                int w = sceIoWrite(out, buf + off, n - off);
                if (w <= 0) break;
                off += w;
            }
            if (off < n) break;
        }
        sceIoClose(out);
        sceIoClose(in);
    }
#else
    {
        FILE* in; FILE* out;
        char buf[2048];
        size_t n;
        in = fopen(MELEE_HD_ROOT "/log.txt", "rb");
        if (!in) return;
        out = fopen(MELEE_HD_ROOT "/log.txt.freeze", "wb");
        if (!out) { fclose(in); return; }
        while ((n = fread(buf, 1, sizeof buf, in)) > 0) fwrite(buf, 1, n, out);
        fclose(out); fclose(in);
    }
#endif
}

static void freeze_action(double now_s, unsigned quiet_frames_hint)
{
    char detail[96];
    int ans;
    (void) quiet_frames_hint;
    melee_vita_log_err("FATAL [FREEZE] L+R+SELECT held %.0f s at +%.0f s, progress counter %u", WD_FREEZE_HOLD_S, now_s, mp5_watchdog_progress());
    copy_log_for_freeze();
    melee_vita_log_boot("[FREEZE] log copied to log.txt.freeze; offering Close / Keep playing");
    snprintf(detail, sizeof detail, "note: %s/log.txt.freeze", MELEE_HD_ROOT);
    if (!mp5_ui_can_prompt()) {   /* the screen thread has ended (loading screens off): nothing to show it on, the marker and the copy are what we can do */
        melee_vita_log_boot("[FREEZE] no screen to ask on: leave with the PS button (the log has the note)");
        return;
    }
    ans = mp5_ui_error(BUI_ERR_FREEZE, detail, 1);
    if (ans == 0) {
        melee_vita_log_err("[FREEZE] the player chose Close: exiting");
        melee_vita_log_stop();
#ifndef MP5_WATCHDOG_TEST
        melee_launch_guard_disarm();
        if (host_card_sleep_barrier) (void) host_card_sleep_barrier(3000u);   /* a save on its way to the card: the writer has its own thread */
        sceKernelExitProcess(0);
#endif
    } else if (ans > 0) {
        melee_vita_log_boot("[FREEZE] the player chose Keep playing");
    } else {
        melee_vita_log_boot("[FREEZE] UI unavailable or shut down: not exiting");
    }
}

/* One step of the thread (also the host test's entry): `held` = L, R and SELECT all down now. */
void mp5_watchdog_step(double now_s, int held)
{
    unsigned ev;
    double still = 0.0;
    if (now_s >= WD_ARM_AFTER_S && mp5_wd_combo_step(&s_combo, held, now_s, WD_FREEZE_HOLD_S)) freeze_action(now_s, 0);
    else if (now_s < WD_ARM_AFTER_S) s_combo.since = -1.0;
    if (now_s < s_next_stat) return;
    s_next_stat = now_s + WD_STAT_EVERY_S;
    ev = mp5_wd_progress_step(&s_prog, mp5_watchdog_progress(), now_s, s_note_s, s_fatal_s, s_dump_s, &still);
    if (ev & MP5_WD_EV_NOTE) melee_vita_log_info("[WATCHDOG] no frame or progress for %.0f s (progress counter %u)", still, mp5_watchdog_progress());
    if (ev & MP5_WD_EV_FATAL) { ++s_ticks_fatal; melee_vita_log_err("FATAL [WATCHDOG] no frame or progress for %.0f s", still); melee_vita_log_flush(); }
#if !defined(MELEE_VITA_RELEASE) && !defined(MP5_WATCHDOG_TEST)
    if (ev & MP5_WD_EV_DUMP) {
        melee_vita_log_err("FATAL [WATCHDOG] no progress for %.0f s: crashing the watchdog thread for a core dump", still);
        melee_vita_log_stop();
        *(volatile unsigned*) 0x4 = 0xDEAD;
    }
#endif
}

#ifdef MP5_WATCHDOG_TEST
void mp5_watchdog_test_reset(double note_s, double fatal_s, double dump_s)
{
    memset(&s_prog, 0, sizeof s_prog); memset(&s_combo, 0, sizeof s_combo);
    s_note_s = note_s; s_fatal_s = fatal_s; s_dump_s = dump_s; s_next_stat = 0.0; s_ticks_fatal = 0; s_progress = 0;
}
unsigned mp5_watchdog_test_fatal_lines(void) { return s_ticks_fatal; }
void mp5_watchdog_start(void) {}
#else

static SceUID s_game_thread = -1;
static SceUID s_thread = -1;

/* L + R + SELECT held on the handheld's controls or any PS TV pad (ports 1-4); a pad the system has intercepted for itself is ignored (bit 16) */
static int combo_held(void)
{
    static int s_pstv = -1;
    const unsigned want = SCE_CTRL_LTRIGGER | SCE_CTRL_RTRIGGER | SCE_CTRL_SELECT;
    SceCtrlData pad;
    int port;
    if (s_pstv < 0) s_pstv = sceKernelIsPSVitaTV() > 0 ? 1 : 0;
    if (s_pstv) {
        for (port = 0; port <= 4; ++port) {
            memset(&pad, 0, sizeof pad);
            if (sceCtrlPeekBufferPositiveExt2(port, &pad, 1) >= 1 && (pad.buttons & 0x00010000u) == 0u && (pad.buttons & want) == want) return 1;
        }
        return 0;
    }
    memset(&pad, 0, sizeof pad);
    if (sceCtrlPeekBufferPositive(0, &pad, 1) < 1) return 0;
    return (pad.buttons & 0x00010000u) == 0u && (pad.buttons & want) == want;
}

static void log_thread_state(double now_s)
{
#ifndef MELEE_VITA_RELEASE
    SceKernelThreadInfo info;
    int st;
    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    st = s_game_thread >= 0 ? sceKernelGetThreadInfo(s_game_thread, &info) : -1;
    melee_vita_log_info("[WATCHDOG] t=%.0fs progress=%u game: status=0x%X waitType=0x%X waitId=0x%X runClocks=%llu cpu=%d", now_s, mp5_watchdog_progress(),
                        st >= 0 ? (unsigned) info.status : 0u, st >= 0 ? (unsigned) info.waitType : 0u, st >= 0 ? (unsigned) info.waitId : 0u,
                        st >= 0 ? (unsigned long long) info.runClocks : 0ull, st >= 0 ? info.currentCpuId : -1);
#else
    (void) now_s;
#endif
}

static int watchdog_main(SceSize args, void* argp)
{
    double next_state = 2.0;
    (void) args; (void) argp;
    for (;;) {
        double now_s;
        sceKernelDelayThread(100 * 1000);
        now_s = (double) sceKernelGetProcessTimeWide() / 1e6;
        mp5_watchdog_step(now_s, combo_held());
        if (now_s >= next_state) { next_state = now_s + WD_STAT_EVERY_S; log_thread_state(now_s); }
    }
    return 0;
}

void mp5_watchdog_start(void)
{
    SceUID t;
    if (melee_cfg_int("MP5_WATCHDOG", 1) == 0) { melee_vita_log_boot("[WATCHDOG] off (MP5_WATCHDOG=0)"); return; }
    if (s_thread >= 0) return;
    { const int v = melee_cfg_int("MP5_WATCHDOG_NOTE_S", 45); s_note_s = v > 0 ? (double) v : 0.0; }
    { const int v = melee_cfg_int("MP5_WATCHDOG_FATAL_S", 240); s_fatal_s = v >= 20 ? (double) v : 0.0; }   /* below 20: never (a slow load must not be called a hang) */
    { const int v = melee_cfg_int("MP5_WATCHDOG_DUMP", 0); s_dump_s = v > 0 ? (double) v : 0.0; }
    s_game_thread = sceKernelGetThreadId();
    t = sceKernelCreateThread("mp5_watchdog", watchdog_main, 0x10000100 + 20, 128 * 1024, 0, melee_cores_mask(MELEE_ROLE_HELPER), NULL);
    if (t >= 0) {
        if (sceKernelStartThread(t, 0, NULL) >= 0) s_thread = t;
        else sceKernelDeleteThread(t);
    }
    /* (no "FATAL" in this line: vita_log.c takes a log with that word for the log of a crash) */
    melee_vita_log_boot("[WATCHDOG] %s (thread 0x%X, note %.0f s, gives up at %.0f s, freeze button L+R+SELECT %.0f s)", s_thread >= 0 ? "started" : "could not start", (unsigned) t,
                        s_note_s, s_fatal_s, WD_FREEZE_HOLD_S);
}
#endif

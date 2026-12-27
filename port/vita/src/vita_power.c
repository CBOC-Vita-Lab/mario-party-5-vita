/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Keep-awake + sleep/resume handling (P4).  Two threads:
 *  - mp5_powertick: sceKernelPowerTick every 5 s (auto-suspend off; MP5_KEEP_BRIGHT=1 also the default tick);
 *  - mp5_power: registers the ScePower callback (it runs inside this thread's sceKernelDelayThreadCB), watches for a silent standby (wall - process clock
 *    gap > 3 s) and, once per genuine system resume (flag logic in vita_power_core.h, ported from Melee HD clocks.c), re-asserts the clocks at once,
 *    asks the 4th-core re-probe, asks the audio sink to reopen its SceAudio port, and runs the resume hooks (vita_resume.h).  A plain APP_RESUME only
 *    re-asserts the clocks and tells the audio sink.  Suspend hooks (rumble off, ...) run inside the callback: callback-safe code only.
 *
 * KEEP-AWAKE POLICY (OLED-safe; the hardware test harness runs vitacompanion `screen off` + `nosleep on`):
 *  - the game never turns the screen on, never calls scePowerRequestDisplayOn / sceAppUtil display calls, and never forces a wake: the only things it does are
 *    sceKernelPowerTick(DISABLE_AUTO_SUSPEND) every 5 s (so a long scene or movie does not auto-suspend; it does not touch the panel) and, for the player's
 *    sake in the boot / settings screens and with MP5_KEEP_BRIGHT=1, the default tick (resets the dim / display-off idle timers);
 *  - the default tick is only sent while the panel is scanning out (the hardware vcount moved in the last 100 ms): with the screen off the idle timers do not matter
 *    and nothing here should poke the display path (mp5_power_ui_tick);
 *  - the frame clock (vita_pace.c) and the GXM display callback (gxm_core.cpp) cope with a stopped vcount: no vblank wait is made on a stopped panel.
 * Log lines: "power: resume ..." / "power: app resume ..." / "power: suspend ...". */
#include "vita_power.h"
#include "vita_power_core.h"
#include "vita_resume.h"
#include "vita_clocks.h"
#include "vita_cores.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_audio_sink.h"
#include "vita_pad_hw.h"
#include "vita_pace.h"

#ifndef MP5_POWER_TEST
#include <psp2/display.h>
#endif
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>

#include <string.h>
#include <time.h>

#ifndef MP5_POWER_TEST
_Static_assert(MP5PW_CB_AFTER_SYSTEM_RESUME == SCE_POWER_CB_AFTER_SYSTEM_RESUME && MP5PW_CB_SYSTEM_RESUMING == SCE_POWER_CB_SYSTEM_RESUMING &&
               MP5PW_CB_SYSTEM_RESUME == SCE_POWER_CB_SYSTEM_RESUME && MP5PW_CB_SYSTEM_SUSPEND == SCE_POWER_CB_SYSTEM_SUSPEND &&
               MP5PW_CB_APP_RESUME == SCE_POWER_CB_APP_RESUME && MP5PW_CB_APP_RESUMING == SCE_POWER_CB_APP_RESUMING &&
               MP5PW_CB_APP_SUSPEND == SCE_POWER_CB_APP_SUSPEND && MP5PW_CB_THERMAL_SUSPEND == SCE_POWER_CB_THERMAL_SUSPEND &&
               MP5PW_CB_LOW_BATTERY_SUSPEND == SCE_POWER_CB_LOW_BATTERY_SUSPEND, "power_core flag values differ from psp2common/power.h");
#endif

/* ---- hook list ---------------------------------------------------------------------------------------------------------------------- */
static struct { mp5_suspend_fn susp; mp5_resume_fn res; void* user; } s_hooks[MP5_RESUME_MAX_HOOKS];
static volatile int s_nhooks;
static mp5pw_state s_pw;

/* hooks of other layers; weak so the host test and builds without them link */
extern void mp5net_note_sleep(void) __attribute__((weak));                 /* port/net: a sleep ends the lobby / session (mp-design 4) */
extern int host_card_sleep_barrier(unsigned ms) __attribute__((weak));     /* port/runtime/card_host.c: wait for a save in flight */
extern void mp5_vita_pad_power_resume(void) __attribute__((weak));         /* port/vita/src/pad_map.c: clear motor state & re-arm sampling */
extern void mp5_vita_fastclock_on_resume(void) __attribute__((weak));      /* port/vita/src/vita_cores.cpp: reseed fast steady clock */

#ifndef MP5_POWER_TEST
/* inside Sony's callback: callback-safe only.  Rumble off; let a save that is mid-write finish (bounded 250 ms; the write is synchronous on the game thread
 * and also survives a freeze, see card_host.c); the net layer is told on the resume (mp5net_note_sleep, run from power_step): its sockets are dead until then anyway. */
static void pad_suspend_hook(void* user)
{
    (void) user;
    mp5_vita_pad_power_suspend();
    if (host_card_sleep_barrier) (void) host_card_sleep_barrier(250u);
}

static void pad_resume_hook(void* user, uint32_t epoch)
{
    (void) user; (void) epoch;
    if (mp5_vita_pad_power_resume) mp5_vita_pad_power_resume();
}
#endif

int mp5_resume_register(mp5_suspend_fn on_suspend, mp5_resume_fn on_resume, void* user)
{
    int n = __atomic_load_n(&s_nhooks, __ATOMIC_ACQUIRE);
    if (n >= MP5_RESUME_MAX_HOOKS) return -1;
    s_hooks[n].susp = on_suspend; s_hooks[n].res = on_resume; s_hooks[n].user = user;
    __atomic_store_n(&s_nhooks, n + 1, __ATOMIC_RELEASE);
    return 0;
}
uint32_t mp5_resume_epoch(void) { return __atomic_load_n(&s_pw.resume_epoch, __ATOMIC_ACQUIRE); }
uint32_t mp5_app_resume_epoch(void) { return __atomic_load_n(&s_pw.app_epoch, __ATOMIC_ACQUIRE); }

static void run_suspend_hooks(void)
{
    int i, n = __atomic_load_n(&s_nhooks, __ATOMIC_ACQUIRE);
    for (i = 0; i < n; ++i) if (s_hooks[i].susp) s_hooks[i].susp(s_hooks[i].user);
}
static void run_resume_hooks(uint32_t epoch)
{
    int i, n = __atomic_load_n(&s_nhooks, __ATOMIC_ACQUIRE);
    for (i = 0; i < n; ++i) if (s_hooks[i].res) s_hooks[i].res(s_hooks[i].user, epoch);
}

/* ---- callback and the thread's step --------------------------------------------------------------------------------------------------- */
static volatile unsigned s_flags_seen;   /* OR of the flags since the thread last logged them */

static int power_callback(int notify_id, int count, int arg, void* common)
{
    int act = 0;
    const unsigned flags = (unsigned) arg;
    (void) notify_id; (void) common;
    __atomic_fetch_or(&s_flags_seen, flags, __ATOMIC_ACQ_REL);
    if (mp5pw_on_callback(&s_pw, count, flags, (uint64_t) sceKernelGetProcessTimeWide(), &act) == MP5PW_EV_SUSPEND) run_suspend_hooks();
    return 0;
}

typedef struct { uint32_t seen_cb, seen_sys, seen_app; uint64_t last_wall, last_proc; } power_step_state;

/* one 100 ms tick of the power thread; wall_us / proc_us are the clocks now */
static void power_step(power_step_state* st, uint64_t wall_us, uint64_t proc_us)
{
    unsigned flags = __atomic_exchange_n(&s_flags_seen, 0u, __ATOMIC_ACQ_REL);
    const uint32_t cb = __atomic_load_n(&s_pw.cb_gen, __ATOMIC_ACQUIRE);
    const int cb_resumed = cb != st->seen_cb;
    uint32_t sys, app;
    int did_sys = 0, by_clock = 0;
    st->seen_cb = cb;
    if (flags) melee_vita_log_boot("power: cb flags=0x%08X epoch=%u app_epoch=%u", flags, (unsigned) mp5_resume_epoch(), (unsigned) mp5_app_resume_epoch());
    if (mp5pw_on_standby_gap(&s_pw, (int64_t) (wall_us - st->last_wall), (int64_t) (proc_us - st->last_proc), proc_us, cb_resumed)) {
        by_clock = 1;
        melee_vita_log_boot("power: silent standby gap wall=%u ms proc=%u ms (epoch=%u)", (unsigned) ((wall_us - st->last_wall) / 1000u),
                            (unsigned) ((proc_us - st->last_proc) / 1000u), (unsigned) mp5_resume_epoch());
    }
    st->last_wall = wall_us; st->last_proc = proc_us;
    mp5_clocks_poll();   /* the +0.5 / +1.5 / +3 s clock retries of an earlier resume */
    sys = __atomic_load_n(&s_pw.sys_gen, __ATOMIC_ACQUIRE);
    if (sys != st->seen_sys) {
        st->seen_sys = sys; did_sys = 1;
        melee_vita_log_boot("power: resume epoch=%u: clocks re-asserted (+retries), audio reopen, 4th-core re-probe, pacer re-anchor%s", (unsigned) mp5_resume_epoch(), by_clock ? "" : ", net layer told");
        mp5_clocks_restore_now("resume");
        melee_vita_cores_on_resume();
        if (mp5_vita_fastclock_on_resume) mp5_vita_fastclock_on_resume();
        mp5_vita_audio_request_reopen();
        mp5_vita_pace_reanchor();
        /* Seen by the wall clock alone, it may be the console setting its clock (it does when the Wi-Fi comes up): that must not end a network party.  After a real sleep
         * without a callback the dead sockets and the other consoles' silence end it. */
        if (mp5net_note_sleep && !by_clock) mp5net_note_sleep();
        run_resume_hooks(mp5_resume_epoch());
    }
    app = __atomic_load_n(&s_pw.app_gen, __ATOMIC_ACQUIRE);
    if (app != st->seen_app) {
        st->seen_app = app;
        if (!did_sys) {
            melee_vita_log_boot("power: app resume app_epoch=%u: clocks re-asserted", (unsigned) mp5_app_resume_epoch());
            mp5_clocks_restore_now("app resume");
            mp5_vita_audio_on_app_resume();
#ifndef MP5_POWER_TEST
            if (mp5_vita_pad_power_resume) mp5_vita_pad_power_resume();
#endif
        }
    }
}

#ifndef MP5_POWER_TEST
static uint64_t wall_now_us(void)
{
    struct timespec ts = { 0, 0 };
    clock_gettime(CLOCK_REALTIME, &ts);
    return (uint64_t) ts.tv_sec * 1000000ull + (uint64_t) (ts.tv_nsec / 1000);
}

static int power_cb_thread(SceSize args, void* argp)
{
    power_step_state st;
    int cb, rc;
    (void) args; (void) argp;
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_CLOCK));
    cb = sceKernelCreateCallback("mp5_power", 0, power_callback, NULL);
    __atomic_store_n(&s_pw.reg_us, (uint64_t) sceKernelGetProcessTimeWide(), __ATOMIC_RELEASE);
    rc = cb >= 0 ? scePowerRegisterCallback(cb) : cb;
    if (rc < 0 && cb >= 0) sceKernelDeleteCallback(cb);
    melee_vita_log_boot("power: callback 0x%08X, registered 0x%08X (sleep/resume and silent standby watcher active)", (unsigned) cb, (unsigned) rc);
    st.seen_cb = __atomic_load_n(&s_pw.cb_gen, __ATOMIC_ACQUIRE);
    st.seen_sys = __atomic_load_n(&s_pw.sys_gen, __ATOMIC_ACQUIRE);
    st.seen_app = __atomic_load_n(&s_pw.app_gen, __ATOMIC_ACQUIRE);
    st.last_wall = wall_now_us(); st.last_proc = (uint64_t) sceKernelGetProcessTimeWide();
    for (;;) {
        sceKernelDelayThreadCB(100u * 1000u);   /* the callback runs inside this wait */
        power_step(&st, wall_now_us(), (uint64_t) sceKernelGetProcessTimeWide());
    }
    return 0;
}

static int s_bright;

/* 1 while the panel scans out: the hardware vcount moved within the last 100 ms (atomic so mp5_powertick and UI threads never tear) */
static int panel_scanning(void)
{
    static int last_vc = -1;
    static uint64_t last_move_us;
    const int vc = sceDisplayGetVcount();
    const uint64_t now = (uint64_t) sceKernelGetProcessTimeWide();
    int prev;
    uint64_t moved;
    if (vc < 0) return 0;
    prev = __atomic_load_n(&last_vc, __ATOMIC_RELAXED);
    if (prev == -1) {
        __atomic_store_n(&last_vc, vc, __ATOMIC_RELAXED);
        return 0;   /* first look: nothing has been seen moving yet (a panel that is already off must not get a tick) */
    }
    if (vc != prev) {
        __atomic_store_n(&last_vc, vc, __ATOMIC_RELAXED);
        __atomic_store_n(&last_move_us, now ? now : 1u, __ATOMIC_RELEASE);
        return 1;
    }
    moved = __atomic_load_n(&last_move_us, __ATOMIC_ACQUIRE);
    return moved != 0u && now >= moved && (now - moved) < 100000u;
}

/* the boot / settings screens' per-frame "do not dim" tick: skipped while the screen is off */
void mp5_power_ui_tick(void)
{
    if (panel_scanning()) sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
}

/* The disc conversion (vita_disc_prep.c) runs for many minutes under a boot panel: keep the console from auto-suspending, whatever MP5_POWERTICK says, and leave the
 * display alone (no default tick: the panel follows the system dim / off settings; with the screen off the job simply goes on). */
void mp5_power_hold_awake(void)
{
    sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
}

static int power_thread(SceSize args, void* argp)
{
    (void) args; (void) argp;
    sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_CLOCK));
    for (;;) {
        sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DISABLE_AUTO_SUSPEND);
        if (s_bright && panel_scanning()) sceKernelPowerTick(SCE_KERNEL_POWER_TICK_DEFAULT);
        sceKernelDelayThread(5u * 1000u * 1000u);
    }
    return 0;
}

void mp5_power_start(void)
{
    static int s_started;
    const int aff = melee_cores_mask(MELEE_ROLE_CLOCK);
    const int prio = melee_cores_priority(MELEE_ROLE_CLOCK);
    SceUID t;
    if (s_started) return;
    s_started = 1;
    s_bright = melee_cfg_int("MP5_KEEP_BRIGHT", 0);
    mp5_resume_register(pad_suspend_hook, pad_resume_hook, NULL);
    t = sceKernelCreateThread("mp5_power", power_cb_thread, prio, 0x10000, 0, aff, NULL);
    if (t >= 0) {
        if (sceKernelStartThread(t, 0, NULL) < 0) {
            sceKernelDeleteThread(t);
            melee_vita_log_warn("power: callback thread failed to start");
        }
    } else {
        melee_vita_log_warn("power: callback thread failed to create (0x%08X)", (unsigned) t);
    }
    if (!melee_cfg_int("MP5_POWERTICK", 1)) {
        melee_vita_log_boot("power: keep-awake tick thread off (MP5_POWERTICK=0); sleep/resume watcher still active");
        return;
    }
    t = sceKernelCreateThread("mp5_powertick", power_thread, prio, 0x8000, 0, aff, NULL);
    if (t >= 0) {
        if (sceKernelStartThread(t, 0, NULL) >= 0) {
            melee_vita_log_boot("power: keep-awake thread running (auto-suspend off%s; never turns the screen on, default tick only while the panel scans out)", s_bright ? ", display kept bright" : "");
            return;
        }
        sceKernelDeleteThread(t);
    }
    melee_vita_log_warn("power: keep-awake thread failed to start");
}
#else   /* MP5_POWER_TEST: the host test drives the callback and the step directly */
static power_step_state s_test_st;
void mp5_power_test_reset(uint64_t wall, uint64_t proc) { memset(&s_pw, 0, sizeof s_pw); memset(&s_test_st, 0, sizeof s_test_st); s_test_st.last_wall = wall; s_test_st.last_proc = proc; s_pw.reg_us = proc; s_nhooks = 0; }
int mp5_power_test_callback(int count, unsigned flags) { return power_callback(0, count, (int) flags, NULL); }
void mp5_power_test_step(uint64_t wall, uint64_t proc) { power_step(&s_test_st, wall, proc); }
#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The sleep / resume decision logic of the power callback, kernel-free (so the host test can replay Melee HD's flag sequences).
 * Ported from Melee HD platforms/vita-hd/src/clocks.c power_callback / power_thread (Galaxy g314, nhl3on3 vita_powerwatch):
 *  - the status callback Sony sends at registration (count <= 1, or < 2.5 s after registering) is ignored unless it carries an explicit resume bit;
 *  - SYSTEM_RESUMING / SYSTEM_RESUME, or AFTER_SYSTEM_RESUME following a real suspend, is a genuine system resume: both epochs +1; the action
 *    generation moves only when more than 1.5 s passed since the previous genuine resume (the three phases of one wake count once);
 *  - a plain APP_RESUME (PS button return) bumps only the app epoch and the app generation;
 *  - a wall-clock vs process-clock gap > 3 s the callback did not handle is a silent standby: a system resume without a callback.
 * The callback part touches atomics only. */
#pragma once
#include <stdint.h>

/* values of SCE_POWER_CB_* (psp2common/power.h), repeated so the host test needs no SDK header; vita_power.c static-asserts they match */
#define MP5PW_CB_AFTER_SYSTEM_RESUME 0x00000080u
#define MP5PW_CB_THERMAL_SUSPEND     0x00000200u
#define MP5PW_CB_LOW_BATTERY_SUSPEND 0x00000400u
#define MP5PW_CB_SYSTEM_SUSPEND      0x00010000u
#define MP5PW_CB_SYSTEM_RESUMING     0x00020000u
#define MP5PW_CB_SYSTEM_RESUME       0x00040000u
#define MP5PW_CB_APP_RESUME          0x00200000u
#define MP5PW_CB_APP_SUSPEND         0x00400000u
#define MP5PW_CB_APP_RESUMING        0x00800000u

#define MP5PW_SUSPEND_MASK  (MP5PW_CB_SYSTEM_SUSPEND | MP5PW_CB_APP_SUSPEND | MP5PW_CB_THERMAL_SUSPEND | MP5PW_CB_LOW_BATTERY_SUSPEND)
#define MP5PW_SYSRES_MASK   (MP5PW_CB_SYSTEM_RESUMING | MP5PW_CB_SYSTEM_RESUME)
#define MP5PW_APPRES_MASK   (MP5PW_CB_APP_RESUME | MP5PW_CB_APP_RESUMING)
#define MP5PW_EXPLICIT_MASK (MP5PW_SYSRES_MASK | MP5PW_APPRES_MASK)

typedef struct {
    volatile uint64_t reg_us;        /* process time when the callback was registered */
    volatile uint64_t last_res_us;   /* process time of the last genuine system resume (0 = none) */
    volatile int saw_suspend;
    volatile uint32_t resume_epoch, app_epoch, cb_gen;
    volatile uint32_t suspend_gen, sys_gen, app_gen;   /* action generations: the power thread acts when one moves */
} mp5pw_state;

enum { MP5PW_EV_NONE = 0, MP5PW_EV_SUSPEND = 1, MP5PW_EV_SYS_RESUME = 2, MP5PW_EV_APP_RESUME = 3 };

/* One callback invocation.  Returns the event class; *new_sys_action is 1 when a system-resume action (clocks, audio reopen, re-probe, hooks) is now due. */
static inline int mp5pw_on_callback(mp5pw_state* s, int count, unsigned flags, uint64_t now_us, int* new_sys_action)
{
    const int explicit_resume = (flags & MP5PW_EXPLICIT_MASK) != 0u;
    const uint64_t reg = __atomic_load_n(&s->reg_us, __ATOMIC_ACQUIRE);
    const int boot_grace = (count <= 1) || (reg != 0u && now_us >= reg && (now_us - reg) < 2500000ull);
    int has_suspend, has_after, has_sysres, has_appres, sys, ev = MP5PW_EV_NONE;
    *new_sys_action = 0;
    if (boot_grace && !explicit_resume) return MP5PW_EV_NONE;
    has_suspend = (flags & MP5PW_SUSPEND_MASK) != 0u;
    has_after = (flags & MP5PW_CB_AFTER_SYSTEM_RESUME) != 0u;
    has_sysres = (flags & MP5PW_SYSRES_MASK) != 0u;
    has_appres = (flags & MP5PW_APPRES_MASK) != 0u;
    if (has_suspend && !explicit_resume && !has_after) {
        __atomic_store_n(&s->saw_suspend, 1, __ATOMIC_RELEASE);
        __atomic_fetch_add(&s->suspend_gen, 1u, __ATOMIC_ACQ_REL);
        ev = MP5PW_EV_SUSPEND;
    }
    sys = has_sysres || (has_after && !has_suspend && __atomic_load_n(&s->saw_suspend, __ATOMIC_ACQUIRE) != 0);
    if (sys) {
        const uint64_t prev = __atomic_exchange_n(&s->last_res_us, now_us ? now_us : 1u, __ATOMIC_ACQ_REL);
        __atomic_fetch_add(&s->resume_epoch, 1u, __ATOMIC_ACQ_REL);
        __atomic_fetch_add(&s->app_epoch, 1u, __ATOMIC_ACQ_REL);
        __atomic_fetch_add(&s->cb_gen, 1u, __ATOMIC_ACQ_REL);
        if (flags & (MP5PW_CB_SYSTEM_RESUME | MP5PW_CB_AFTER_SYSTEM_RESUME)) __atomic_store_n(&s->saw_suspend, 0, __ATOMIC_RELEASE);
        if (prev == 0u || (now_us >= prev && (now_us - prev) > 1500000ull)) {
            __atomic_fetch_add(&s->sys_gen, 1u, __ATOMIC_ACQ_REL);
            *new_sys_action = 1;
        }
        ev = MP5PW_EV_SYS_RESUME;
    } else if (has_appres && (flags & MP5PW_CB_APP_RESUME) != 0u) {
        __atomic_store_n(&s->saw_suspend, 0, __ATOMIC_RELEASE);
        __atomic_fetch_add(&s->app_epoch, 1u, __ATOMIC_ACQ_REL);
        __atomic_fetch_add(&s->app_gen, 1u, __ATOMIC_ACQ_REL);
        ev = MP5PW_EV_APP_RESUME;
    }
    return ev;
}

/* Silent standby check, from the power thread every 100 ms: wall minus process time grew by more than 3 s and the callback did not just handle it.
 * Returns 1 when a system resume was synthesised (epochs and generation bumped). */
static inline int mp5pw_on_standby_gap(mp5pw_state* s, int64_t wall_delta_us, int64_t proc_delta_us, uint64_t now_us, int cb_resumed)
{
    const uint64_t last = __atomic_load_n(&s->last_res_us, __ATOMIC_ACQUIRE);
    const int handled = cb_resumed || (last != 0u && now_us >= last && (now_us - last) < 2000000ull);
    if (!(wall_delta_us > 0 && wall_delta_us - proc_delta_us > 3000000ll) || handled) return 0;
    __atomic_fetch_add(&s->resume_epoch, 1u, __ATOMIC_ACQ_REL);
    __atomic_fetch_add(&s->app_epoch, 1u, __ATOMIC_ACQ_REL);
    __atomic_fetch_add(&s->sys_gen, 1u, __ATOMIC_ACQ_REL);
    __atomic_store_n(&s->saw_suspend, 0, __ATOMIC_RELEASE);
    return 1;
}

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* 60 Hz pacing logic of the MP5 Vita port, taken unchanged from Melee HD (platforms/vita-hd/src/vita_pace_core.h; pure logic, no kernel calls).
 * MP5 differences are only in the glue (vita_pace.c): the game does not run a pad-sampler alarm, one VIWaitForRetrace call is one tick, so
 * "samples due" = ticks owed: 1 = on time, 2 = late and one extra tick runs at once (cap MELEE_PACE_MAX_BATCH), a stall of more than 5 refreshes is forgiven.
 *
 * 1. DISPLAY CLOCK (MeleeDisplayClock): follows sceDisplayGetVcount (one tick per panel refresh, 59.94 Hz, no 60.00-vs-59.94 beat); when the count stops (panel
 *    off, vitacompanion `screen off`) it counts by wall time until the hardware moves again, then follows it 1:1 (one made-up count absorbed).
 * 2. PACER (MeleePace): behind = counts since the last delivery: 1 on time -> 1 tick; 2..5 late -> min(behind, 2) ticks (catch-up cap 2, the rest is forgiven,
 *    never owed: no spiral); > 5 stall -> 1 tick, nothing owed.  With catch_up = 0 a late frame is one tick (the game slows down like a GameCube that missed frames).
 * Refresh phase pinned to the vblank and MELEE_PACE_SPIN_US 600 taken from Melee 0f75a27b / 04a0f1d4; its frame-rate-30 `div` is inert here (0 = 1). */
#ifndef MELEE_HD_VITA_PACE_CORE_H
#define MELEE_HD_VITA_PACE_CORE_H

#include <stdint.h>

#define MELEE_PACE_REFRESH_US 16683u          /* Vita panel: 59.94 Hz */
#define MELEE_PACE_STALL_FORGIVE_REFRESHES 5  /* 83 ms; Galaxy forgives from 80 ms */
#define MELEE_PACE_MAX_BATCH 2                /* most ticks one picture may carry (owner, 13 Dec: cap at 2 so a slow frame never spirals) */
#define MELEE_PACE_DISPLAY_DEAD_REFRESHES 2   /* the hardware count has not moved for this many refresh times: the panel is off / stopped */

/* `dead` is read by another thread (the back end's present hook, melee_pace_display_stalled): stores are atomic and ordered after the clock fields. */
#define MELEE_DCLOCK_SET_DEAD(c, v) __atomic_store_n(&(c)->dead, (v), __ATOMIC_RELEASE)

/* ---- display clock ---------------------------------------------------------------------------------------------------------------- */
typedef struct MeleeDisplayClock {
    int started;
    uint32_t out;            /* the count handed to the game */
    uint32_t last_hw;        /* newest hardware count seen */
    uint64_t last_hw_us;     /* process time when it was first seen to have moved */
    uint64_t phase_us;       /* process time of the latest increment of `out` (the refresh phase, for sleeping toward the next one) */
    uint32_t stall_emitted;  /* counts made up by wall time since the hardware last moved */
    uint32_t ahead;          /* made-up counts since the hardware last moved (cleared when it moves) */
    int dead;                /* 1 while the hardware count is not moving (written by the game thread through MELEE_DCLOCK_SET_DEAD only; the present hook on the back end thread reads it) */
    uint32_t dead_episodes, made_up_total;
    /* Refresh phase from the vblank, not from when the count was noticed (P9): the hardware count moved somewhere between the last read that
     * still saw the old value (quiet_us) and the read that saw the new one.  A read pair at most MELEE_PACE_TIGHT_US apart pins the vblank
     * (anchor); later increments are placed on anchor + n refreshes, clamped into their own (quiet_us, now] window.  Without this a count
     * noticed 1.5 ms late made the next wait 1.5 ms late too, and the game thread started every turn up to 1.5 ms after the refresh. */
    uint64_t quiet_us;       /* time of the newest read that saw last_hw unchanged (0 = none since it changed) */
    uint64_t anchor_us;      /* estimated time of the refresh that made the hardware count anchor_hw */
    uint32_t anchor_hw;
    int anchored;
} MeleeDisplayClock;

#define MELEE_PACE_SPIN_US 600u                /* pace.c's wait polls (does not sleep) for the last 0.6 ms before the refresh */
#define MELEE_PACE_TIGHT_US 400u               /* a change seen within this of an unchanged read pins the vblank */
#define MELEE_PACE_ANCHOR_MAX_REFRESHES 600u   /* an anchor older than 10 s is not extrapolated (the panel's period is ~16683.3 us, not 16683) */

/* Time of the refresh that made hardware count `hw`, seen first at now_us; quiet_us = the last read that saw the count before it (0 = unknown). */
static inline uint64_t melee_dclock_vblank_us(MeleeDisplayClock* c, uint32_t hw, uint32_t d, uint64_t now_us)
{
    const uint64_t lo = (c->quiet_us != 0 && c->quiet_us <= now_us) ? c->quiet_us : 0;
    uint64_t at = now_us;
    if (d == 1u && lo != 0 && now_us - lo <= MELEE_PACE_TIGHT_US) {
        at = now_us - (now_us - lo) / 2u;          /* pinned: re-anchor */
        c->anchor_us = at;
        c->anchor_hw = hw;
        c->anchored = 1;
        return at;
    }
    if (c->anchored && (uint32_t) (hw - c->anchor_hw) <= MELEE_PACE_ANCHOR_MAX_REFRESHES) {
        at = c->anchor_us + (uint64_t) (hw - c->anchor_hw) * MELEE_PACE_REFRESH_US;
        if (at > now_us) at = now_us;              /* the refresh cannot be later than the read that saw it */
        if (lo != 0 && at < lo) at = lo;           /* nor earlier than the read that did not */
    }
    return at;
}

static inline void melee_dclock_init(MeleeDisplayClock* c) { *c = (MeleeDisplayClock){ 0 }; }

static inline uint32_t melee_dclock_update(MeleeDisplayClock* c, uint32_t hw, uint64_t now_us)
{
    if (!c->started) {
        c->started = 1;
        c->out = c->last_hw = hw;
        c->last_hw_us = c->phase_us = now_us;
        c->quiet_us = 0;
        return c->out;
    }
    if (hw != c->last_hw) {
        uint32_t d = hw - c->last_hw, matched;
        if ((int32_t) d < 0) {            /* the count went backwards: take the new value as it is */
            c->last_hw = hw;
            c->last_hw_us = now_us;
            c->stall_emitted = 0;
            c->quiet_us = 0;
            c->anchored = 0;
            return c->out;
        }
        /* The hardware moves again after counts were made up by wall time: its first count is the one made up for the refresh it was about to
         * show, so one is absorbed and the rest follows 1:1.  (Absorbing ALL made-up counts would freeze the clock for as long as the panel was
         * off.)  The clock is at most one count ahead of the hardware at this point. */
        matched = (c->ahead > 0 && d > 0) ? 1u : 0u;
        if (d > matched) {
            c->out += d - matched;
            /* after a dead (wall-time) stretch the hardware phase is unknown: noticed time, as before, and a fresh anchor later */
            if (c->ahead == 0 && !c->dead) c->phase_us = melee_dclock_vblank_us(c, hw, d, now_us);
            else { c->phase_us = now_us; c->anchored = 0; }
        }
        c->ahead = 0;
        c->last_hw = hw;
        c->last_hw_us = now_us;
        c->quiet_us = 0;
        c->stall_emitted = 0;
        MELEE_DCLOCK_SET_DEAD(c, 0);
    } else {
        const uint64_t el = now_us > c->last_hw_us ? now_us - c->last_hw_us : 0;
        c->quiet_us = now_us;
        if (el >= (uint64_t) MELEE_PACE_DISPLAY_DEAD_REFRESHES * MELEE_PACE_REFRESH_US) {
            const uint32_t total = (uint32_t) (el / MELEE_PACE_REFRESH_US);
            if (!c->dead) { MELEE_DCLOCK_SET_DEAD(c, 1); ++c->dead_episodes; }
            if (total > c->stall_emitted) {
                const uint32_t n = total - c->stall_emitted;
                c->out += n;
                c->ahead += n;
                c->made_up_total += n;
                c->stall_emitted = total;
                c->phase_us = c->last_hw_us + (uint64_t) total * MELEE_PACE_REFRESH_US;
            }
        }
    }
    return c->out;
}

/* ---- pacer ------------------------------------------------------------------------------------------------------------------------ */
typedef struct MeleePace {
    uint32_t last_vc;       /* display count of the last delivery (the game clock) */
    int started;
    int catch_up;           /* options.frame_skip: run the missed ticks */
    int div;                /* refreshes per picture: 1 (60 a second) or 2 (30 a second, two ticks per picture); 0 counts as 1 */
    uint32_t deliveries, samples, on_time, late, stalls, caught_up /* extra ticks run for a missed one */, dropped /* pictures not drawn (= caught_up) */,
             max_late_refreshes;
} MeleePace;

static inline void melee_pace_init(MeleePace* p, int catch_up)
{
    *p = (MeleePace){ 0 };
    p->catch_up = catch_up;
}

/* How many pad samples (game ticks) the display count `vc_now` owes.  0 = not due yet (div 1: the display has not moved since the last delivery;
 * div 2: fewer than two counts have passed). */
static inline int melee_pace_core_due(MeleePace* p, uint32_t vc_now)
{
    int32_t behind;
    int n;
    const int div = p->div >= 2 ? 2 : 1;
    if (!p->started) {            /* anchor to the display; the first sample comes with the next refresh */
        p->started = 1;
        p->last_vc = vc_now;
        return 0;
    }
    behind = (int32_t) (vc_now - p->last_vc);
    if (behind < div) return 0;
    ++p->deliveries;
    if (behind == div) {          /* on time */
        p->last_vc = vc_now;
        ++p->on_time;
        p->samples += (uint32_t) div;
        return div;
    }
    if (behind > MELEE_PACE_STALL_FORGIVE_REFRESHES) {   /* a stall: forgive */
        ++p->stalls;
        p->last_vc = vc_now;
        p->samples += (uint32_t) div;
        return div;
    }
    ++p->late;
    if ((uint32_t) (behind - div) > p->max_late_refreshes) p->max_late_refreshes = (uint32_t) (behind - div);
    if (!p->catch_up) {           /* slowdown by choice: late, and nothing is made up */
        p->last_vc = vc_now;
        p->samples += (uint32_t) div;
        return div;
    }
    {
        const int cap = MELEE_PACE_MAX_BATCH + div - 1;   /* 2 at 60, 3 at 30: at most one picture's worth plus one extra tick (the old 2 * MAX_BATCH = 4 was a visible lurch) */
        n = behind < cap ? behind : cap;
    }
    p->last_vc = vc_now;          /* what the batch cannot carry is forgiven, never owed: no spiral after a slow frame */
    p->samples += (uint32_t) n;
    p->caught_up += (uint32_t) (n - div);
    p->dropped += (uint32_t) (n - div);
    return n;
}

/* Frame Rate 30 only: 1 when display count `vc_now` is the in-between refresh of a picture (one count past the last delivery, two make the next one):
 * pace.c latches the pad there.  Never 1 at 60 (div 1) or before the first delivery anchor. */
static inline int melee_pace_core_odd_refresh(const MeleePace* p, uint32_t vc_now)
{
    return p->div >= 2 && p->started && (int32_t) (vc_now - p->last_vc) == 1;
}

/* Same question from the vblank-waiting latch thread (pace.c, not the game thread): `hw_now` = the hardware count just after a vblank,
 * `hw_to_clock` = (display clock count - hardware count) as the game thread last saw them, `dead` = the display clock is counting by wall time.
 * 1 when this vblank is the in-between refresh of a picture.  Never at 60, before the first anchor, or while the panel count is not moving. */
static inline int melee_pace_latch_due(const MeleePace* p, uint32_t hw_now, int32_t hw_to_clock, int dead)
{
    return !dead && p->div >= 2 && p->started && (int32_t) (hw_now + (uint32_t) hw_to_clock - p->last_vc) == 1;
}

#endif

/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Frame pacing of the MP5 Vita port: Melee HD's display-count frame clock (vita_pace_core.h) on the game's own loop.
 *
 * The game advances one tick per VIWaitForRetrace call (HuSysVWait; 30 fps scenes call it twice).  mp5_vita_pace_wait() is called first thing in the wrapped
 * VIWaitForRetrace (vita_glue.c) and returns when the next tick is due:
 *   - the clock is sceDisplayGetVcount (one tick per panel refresh; it keeps counting by wall time while the panel is off, so a `screen off` test does not stall);
 *   - on time (the frame took less than one refresh): sleep in slices of at most 1.5 ms toward the refresh, spin the last 0.6 ms, return one tick;
 *   - late by 1..4 refreshes: ticks owed = min(behind, 2) (catch-up cap 2): this call returns at once and the next one too, the rest is forgiven (never owed,
 *     no spiral); MP5_PACE_CATCHUP=0 makes a late frame one tick (the game slows down like a GameCube that missed frames);
 *   - a stall of more than 5 refreshes (a load step, a shader compile, a suspend) is forgiven: one tick, nothing owed.
 * The alarm-gate lesson of Melee (a frame clock waited on inside a gated alarm walk missed 15 of 16 deliveries) is honoured by construction: the real
 * VIWaitForRetrace work (pad step, DVD / ARQ completions, retrace callbacks, GX interrupts) runs directly after the wait returns, never behind a counter.
 * With undrawn steps (port/skip_draw.h, MP5_SKIP_DRAW, on by default) the catch-up cap is replaced by a TICK CLOCK: every tick has the refresh it
 * was due on, one after the last one's.  A tick is handed out as soon as its refresh has come, so steps that were late (their own CPU time or time
 * blocked on the renderer, both count) are made up by running without a wait, their pictures left out; more than PACE_FORGIVE refreshes are
 * forgiven (a single step that long is a load: nothing is owed).
 * MP5_PACE_EVEN (default 1): 60, 30, 20 pictures a second and no mixture (skipctl.h, evenshow.h); each picture takes the refresh its step was due on
 * along (port_pace_picture_due) and the display callback shows it a constant number of refreshes later.  "[cadence]" is what the panel showed.
 * MP5_PACE=0 turns the wait off (benchmarks).  A line per second goes to log.txt ("[stat] ...", see TESTING.md). */
#include "vita_pace.h"
#include "vita_log.h"
#include "vita_options.h"
#include "vita_pace_core.h"
#include "../../include/port/skip_draw.h"
#include "../../include/port/play_options.h"

#include <psp2/display.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>

#include <stdio.h>
#include <string.h>

/* weak: other renderers do not have them */
extern void mp5_gxm_show_stats(uint32_t gaps[8], uint32_t* delay10, uint32_t* start10, uint32_t* lat, uint32_t* drains) __attribute__((weak));
extern uint32_t mp5_gxm_shown_seq(void) __attribute__((weak));
extern uint32_t gxglue_pictures_sent(void) __attribute__((weak));
extern uint64_t gxglue_game_wait_ns(void) __attribute__((weak));
extern int mp5_gxm_take_drain(void) __attribute__((weak));
extern void mp5_gxm_stage_us(uint32_t* back_end, uint32_t* gpu, uint32_t* gpu_pics) __attribute__((weak));
extern void gxglue_stage_us(uint64_t* front_end, uint64_t* finisher) __attribute__((weak));

static MeleeDisplayClock s_display;
static MeleePace s_pace;
static int s_mode = -1, s_ready;
static unsigned s_extra;                 /* ticks still owed from a catch-up: the next calls return at once */
static unsigned s_frames;                /* ticks delivered */
static uint64_t s_ret_us;                /* process time the last tick was delivered */
static uint32_t s_ret_vc;                /* display clock at that time */
static int s_dead_logged;
static volatile unsigned s_reanchor_req;   /* power thread: a system resume happened (mp5_vita_pace_reanchor) */
static unsigned s_reanchor_seen;
#define PACE_FORGIVE 6u                  /* refreshes (100 ms) */
static uint32_t s_due_vc;                /* tick clock: the refresh the running step was due on */
static int s_due_set;
static unsigned s_last_work_us;

/* per-second statistics */
static struct {
    uint64_t t0;
    uint32_t vc0;                        /* display count at the start of the window */
    unsigned ticks, gap[6];              /* gap[k]: ticks that came k display refreshes after the previous one (0 = catch-up, 5 = 5 or more) */
    uint64_t work_sum, work_max;         /* us between a tick's delivery and the next call (the game's own CPU + submit time) */
    uint64_t wait_sum;                   /* us spent waiting */
    uint64_t audio_max;                  /* us of the slowest port_audio_frame (the mixer runs on the game thread, lock free) */
    unsigned late0, caught0, stalls0;    /* pace counters at the start of the window */
    unsigned long long windows;
} s_st;
static unsigned s_audio_frames, s_audio_us_sum;

static inline uint32_t read_hw_vcount(uint32_t fallback)
{
    const int v = sceDisplayGetVcount();
    return v >= 0 ? (uint32_t) v : fallback;
}

static uint32_t clock_now(uint64_t now)
{
    const int before = __atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE);
    const uint32_t vc = melee_dclock_update(&s_display, read_hw_vcount(s_display.last_hw), now);
    const int after = __atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE);
    if (!before && after) melee_vita_log_info("[pace] display count stopped (screen off / suspended?): counting by wall time (episode %u)", s_display.dead_episodes);
    else if (before && !after) melee_vita_log_info("[pace] display count moves again (%u counts made up in total)", s_display.made_up_total);
    (void) s_dead_logged;
    return vc;
}

static void pace_init(void)
{
    s_mode = melee_cfg_int("MP5_PACE", 1);
    melee_dclock_init(&s_display);
    melee_pace_init(&s_pace, melee_cfg_int("MP5_PACE_CATCHUP", 1) != 0);
    (void) melee_dclock_update(&s_display, read_hw_vcount(0u), sceKernelGetProcessTimeWide());
    s_ready = 1;
}

/* Called by the GXM display callback (gxm_core.cpp DisplayCb, a weak reference) on the display thread.  The display clock is a state machine only the game
 * thread steps (it keeps counting by wall time while the panel is off), so its `dead` flag is only read here (atomically).  The flag is not enough alone: the
 * game thread can be blocked waiting for the very picture this callback is about to show, and then nobody steps the clock.  So the callback also watches the
 * hardware count itself (a read-only call, safe on any thread): the same count at two callbacks more than two refresh times apart means no scan-out
 * (vitacompanion `screen off`: a vblank wait on a stopped panel hangs, Melee 3c0090e3).  1 = skip SetFrameBuf and the vblank wait, sleep instead. */
int mp5_vita_display_stalled(void)
{
    static uint32_t seen_vc;           /* display thread only */
    static uint64_t seen_us;
    static int seen_valid;
    const int hw = sceDisplayGetVcount();
    const uint64_t now = sceKernelGetProcessTimeWide();
    uint32_t vc;
    if (__atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE) || hw < 0) { seen_valid = 0; return 1; }
    vc = (uint32_t) hw;
    if (!seen_valid || vc != seen_vc) {
        seen_valid = 1;
        seen_vc = vc;
        seen_us = now;
        return 0;
    }
    return now - seen_us >= (uint64_t) MELEE_PACE_DISPLAY_DEAD_REFRESHES * MELEE_PACE_REFRESH_US;
}

/* For the UI screens that present by themselves (Settings, boot check, first run, test-build screenshots): wait for the next refresh WITHOUT
 * sceDisplayWaitVblankStart, which never returns while the panel is not scanning out (vitacompanion `screen off`, the OLED-safe harness).
 * Polls the hardware count in 1 ms sleeps; if it has not moved for MELEE_PACE_DISPLAY_DEAD_REFRESHES refresh times the panel is stopped and
 * it returns after one refresh time of wall clock, so the screen keeps running (input, timers) with the panel off.  One caller thread at a time. */
void mp5_vita_ui_wait_vblank(void)
{
    const uint64_t t0 = sceKernelGetProcessTimeWide();
    const int hw0 = sceDisplayGetVcount();
    const uint32_t vc0 = hw0 >= 0 ? (uint32_t) hw0 : 0u;
    if (hw0 < 0) { sceKernelDelayThread(MELEE_PACE_REFRESH_US); return; }
    for (;;) {
        const uint64_t now = sceKernelGetProcessTimeWide();
        if (read_hw_vcount(vc0) != vc0) return;                                                      /* a refresh happened */
        if (now - t0 >= (uint64_t) MELEE_PACE_DISPLAY_DEAD_REFRESHES * MELEE_PACE_REFRESH_US) return;   /* panel stopped: wall-clock pace */
        sceKernelDelayThread(1000);
    }
}

/* the display clock (sceDisplayGetVcount plus wall-time continuation) for other parts of the platform layer */
unsigned mp5_vita_refresh_count(void)
{
    if (!s_ready) pace_init();
    return clock_now(sceKernelGetProcessTimeWide());
}

/* what the panel showed in the last second: rate, and the share of pictures that came the commonest number of refreshes after the one before */
static void cadence_line(double secs)
{
    uint32_t g[8], delay10 = 0, start10 = 0, lat = 0, drains = 0, n = 0, best = 0;
    PortCadence c;
    int i;
    if (!mp5_gxm_show_stats || secs <= 0.0) return;
    mp5_gxm_show_stats(g, &delay10, &start10, &lat, &drains);
    PortDrawCadence(&c);
    for (i = 0; i < 8; ++i) { n += g[i]; if (g[i] > best) best = g[i]; }
    melee_vita_log_boot("[cadence] shown %.1f/s aim %d even %u%%  gaps 1/2/3/4/5/6/7+ = %u/%u/%u/%u/%u/%u/%u  step to panel %u.%u refreshes (held at %u), pad to panel %u.%u%s  changes %u slips %u queued %u fails %d | drawn %.1f undrawn %.1f wait %.1f renderer %.1f gpu %.1f ms%s",
                        (double) n / secs, 60 / (c.level + 1), n ? best * 100u / n : 0u, g[1], g[2], g[3], g[4], g[5], g[6], g[7], delay10 / 10u, delay10 % 10u, lat, start10 / 10u, start10 % 10u,
                        drains ? " drained" : "", c.changes, c.slips, c.queued, c.fails, c.drawn_us / 1000.0, c.undrawn_us / 1000.0, c.wait_us / 1000.0, c.cpu_us / 1000.0, c.gpu_us / 1000.0,
                        c.even ? "" : "  [MP5_PACE_EVEN=0]");
}

static void stat_window(uint64_t now)
{
    SceKernelFreeMemorySizeInfo fm;
    const unsigned t = s_st.ticks;
    const double secs = (double) (now - s_st.t0) / 1e6;
    unsigned free_mb = 0;
    memset(&fm, 0, sizeof fm);
    fm.size = sizeof fm;
    if (sceKernelGetFreeMemorySize(&fm) >= 0) free_mb = (unsigned) (fm.size_user >> 20);
    ++s_st.windows;
    unsigned drawn = 0, undrawn = 0;
    const unsigned refreshes = (unsigned) (s_display.out - s_st.vc0);
    PortDrawStatsTake(&drawn, &undrawn);
    melee_vita_log_boot("[stat] speed %u%%  drawn %u undrawn %u (%.1f pictures/s)", refreshes ? (t * 100u + refreshes / 2u) / refreshes : 100u,
                        PortDrawEnabled() ? drawn : t, undrawn, secs > 0.0 ? (double) (PortDrawEnabled() ? drawn : t) / secs : 0.0);
    s_st.vc0 = s_display.out;
    cadence_line(secs);
    melee_vita_log_boot("[stat] t=%llus ticks=%u (%.1f/s) gaps 0/1/2/3/4/5+ = %u/%u/%u/%u/%u/%u  work ms mean %.2f max %.2f  wait ms mean %.2f  late %u catchup %u stall %u  audio frame us mean %u max %u  free %u MiB%s",
                        (unsigned long long) s_st.windows, t, t ? (double) t / secs : 0.0, s_st.gap[0], s_st.gap[1], s_st.gap[2], s_st.gap[3], s_st.gap[4], s_st.gap[5],
                        t ? (double) s_st.work_sum / t / 1000.0 : 0.0, (double) s_st.work_max / 1000.0, t ? (double) s_st.wait_sum / t / 1000.0 : 0.0,
                        s_pace.late - s_st.late0, s_pace.caught_up - s_st.caught0, s_pace.stalls - s_st.stalls0,
                        s_audio_frames ? s_audio_us_sum / s_audio_frames : 0u, (unsigned) s_st.audio_max, free_mb,
                        __atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE) ? "  [display count stopped]" : "");
    memset(s_st.gap, 0, sizeof s_st.gap);
    s_st.ticks = 0; s_st.work_sum = s_st.work_max = s_st.wait_sum = s_st.audio_max = 0;
    s_st.late0 = s_pace.late; s_st.caught0 = s_pace.caught_up; s_st.stalls0 = s_pace.stalls;
    s_st.t0 = now;
    s_audio_frames = 0; s_audio_us_sum = 0;
}

void mp5_vita_stat_audio_us(unsigned us)
{
    ++s_audio_frames;
    s_audio_us_sum += us;
    if (us > s_st.audio_max) s_st.audio_max = us;
}

/* After a system resume (vita_power.c, any thread): the next mp5_vita_pace_wait forgets everything it owed or measured before the sleep and starts again from the
 * display count as it is then: no owed catch-up tick, no stale refresh phase, no sleep-length "late" frame in the statistics.  The game does not
 * fast-forward after a long sleep: the first tick after the wake is exactly one tick. */
void mp5_vita_pace_reanchor(void) { __atomic_fetch_add(&s_reanchor_req, 1u, __ATOMIC_ACQ_REL); }

static void pace_reanchor_now(uint64_t t_in)
{
    const int catch_up = s_pace.catch_up;
    const unsigned long long windows = s_st.windows;
    const unsigned late = s_pace.late, caught = s_pace.caught_up, stalls = s_pace.stalls;
    melee_dclock_init(&s_display);
    melee_pace_init(&s_pace, catch_up);
    s_pace.late = late; s_pace.caught_up = caught; s_pace.stalls = stalls;   /* totals for the stat window survive */
    (void) melee_dclock_update(&s_display, read_hw_vcount(0u), t_in);
    s_extra = 0;
    s_due_set = 0;
    memset(&s_st, 0, sizeof s_st);
    s_st.t0 = t_in; s_st.windows = windows; s_st.vc0 = s_display.out;
    s_st.late0 = s_pace.late; s_st.caught0 = s_pace.caught_up; s_st.stalls0 = s_pace.stalls;
    s_audio_frames = 0; s_audio_us_sum = 0;
    s_ret_us = t_in; s_ret_vc = s_display.out;
    melee_vita_log_boot("[pace] re-anchored after resume: display count %u, no owed ticks", (unsigned) s_display.out);
}

void mp5_vita_pace_wait(void)
{
    const uint64_t t_in = sceKernelGetProcessTimeWide();
    uint64_t now;
    unsigned gap;
    uint32_t vc;
    if (!s_ready) { pace_init(); s_st.t0 = t_in; s_ret_us = t_in; s_ret_vc = s_display.out; s_st.vc0 = s_display.out; }
    else {
        const unsigned rq = __atomic_load_n(&s_reanchor_req, __ATOMIC_ACQUIRE);
        if (rq != s_reanchor_seen) { s_reanchor_seen = rq; pace_reanchor_now(t_in); }
    }
    ++s_frames;
    {   /* the game's own time since the last tick was handed out */
        const uint64_t work = t_in - s_ret_us;
        s_last_work_us = work > 1000000u ? 1000000u : (unsigned) work;
        s_st.work_sum += work;
        if (work > s_st.work_max) s_st.work_max = work;
    }
    if (!s_mode) { now = t_in; vc = clock_now(now); gap = (unsigned) (vc - s_ret_vc); goto done; }
    if (PortFastRunning() || PortFastExtra()) {   /* Settings > Computer Turns: a second step in this refresh, when the first one left time */
        now = t_in;
        vc = clock_now(now);
        if (PortFastTick((int32_t) (vc - (PortDrawEnabled() && s_due_set ? s_due_vc : s_pace.last_vc)) > 0)) { gap = 0; goto done; }
    }
    if (PortDrawEnabled()) {               /* the tick clock (see the top) */
        uint32_t due;
        int32_t late;
        now = sceKernelGetProcessTimeWide();
        vc = clock_now(now);
        if (!s_due_set) { s_due_set = 1; s_due_vc = vc; }
        due = s_due_vc + 1u;
        late = (int32_t) (vc - due);
        if (late > 0) ++s_pace.late;
        if (late > (int32_t) PACE_FORGIVE) {
            /* one step that long is a load or a compile: owe nothing.  Built up over several steps (the console cannot keep up): owe at most that */
            if (t_in - s_ret_us > (uint64_t) PACE_FORGIVE * MELEE_PACE_REFRESH_US) { due = vc; ++s_pace.stalls; }
            else due = vc - PACE_FORGIVE;
        }
        while ((int32_t) (vc - due) < 0) {
            const uint64_t next_us = s_display.phase_us + MELEE_PACE_REFRESH_US;
            if (now + MELEE_PACE_SPIN_US < next_us) {
                uint64_t slice = next_us - now - MELEE_PACE_SPIN_US;
                if (slice > 1500u) slice = 1500u;
                sceKernelDelayThread((SceUInt) slice);
            }
            now = sceKernelGetProcessTimeWide();
            vc = clock_now(now);
            if (now - t_in > 2u * MELEE_PACE_REFRESH_US + 1000u) break;   /* safety net, as below */
        }
        s_due_vc = due;
        s_pace.last_vc = vc;
        gap = (unsigned) (vc - s_ret_vc);
        goto done;
    }
    if (s_extra) {                         /* a catch-up tick owed from a late frame: no wait */
        --s_extra;
        now = t_in;
        vc = clock_now(now);
        gap = 0;
        goto done;
    }
    for (;;) {
        int n;
        now = sceKernelGetProcessTimeWide();
        vc = clock_now(now);
        n = melee_pace_core_due(&s_pace, vc);
        if (n > 0) {
            s_extra = (unsigned) (n - 1);
            gap = n > 1 ? 0u : (unsigned) (vc - s_ret_vc);
            break;
        }
        {
            const uint64_t due = s_display.phase_us + MELEE_PACE_REFRESH_US;
            if (now + MELEE_PACE_SPIN_US < due) {
                uint64_t slice = due - now - MELEE_PACE_SPIN_US;
                if (slice > 1500u) slice = 1500u;
                sceKernelDelayThread((SceUInt) slice);
            }
            /* else: spin the last 0.6 ms (MELEE_PACE_SPIN_US) on the count */
        }
        if (now - t_in > 2u * MELEE_PACE_REFRESH_US + 1000u) {   /* bound: the count is the clock and keeps going by wall time, this is only a safety net */
            ++s_pace.stalls;
            s_pace.last_vc = vc;
            gap = (unsigned) (vc - s_ret_vc);
            break;
        }
    }
done:
    now = sceKernelGetProcessTimeWide();
    s_st.wait_sum += now - t_in;
    if (gap > 5u) gap = 5u;
    ++s_st.gap[gap];
    ++s_st.ticks;
    s_ret_us = now;
    s_ret_vc = vc;
    if (now - s_st.t0 >= 1000000u) stat_window(now);
}

/* port/skip_draw.h (game thread) */
int PortPaceBehind(void)
{
    int32_t b;
    if (!s_ready || !s_due_set || !s_mode) return 0;
    b = (int32_t) (clock_now(sceKernelGetProcessTimeWide()) - s_due_vc);
    return b > 0 ? (int) b : 0;
}
unsigned PortPaceLastWorkUs(void) { return s_last_work_us; }
int PortPaceDrain(void)
{
    static int on = -1;
    if (on < 0) on = melee_cfg_int("MP5_PACE_DRAIN", 1) != 0;
    return mp5_gxm_take_drain && mp5_gxm_take_drain() && on;
}
unsigned PortPaceWaitUs(void) { return gxglue_game_wait_ns ? (unsigned) (gxglue_game_wait_ns() / 1000u) : 0u; }
/* pictures sent and not yet on the panel.  More than the queues can hold = numbers that do not belong together: not known */
int PortPaceAhead(void)
{
    static int on = -1;
    uint32_t shown, n;
    if (on < 0) on = melee_cfg_int("MP5_PACE_AHEAD", 1) != 0;
    if (!on || !mp5_gxm_shown_seq || !gxglue_pictures_sent || __atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE)) return 0;
    shown = mp5_gxm_shown_seq();
    n = gxglue_pictures_sent() - shown;
    return shown && n <= 8u ? (int) n : 0;
}
int PortPaceStages(unsigned us[4])
{
    static uint32_t prev_gpu, prev_pics, sum;
    uint64_t fe = 0, fin = 0;
    uint32_t be = 0, gpu = 0, pics = 0;
    if (!mp5_gxm_stage_us || !gxglue_stage_us) return 0;
    gxglue_stage_us(&fe, &fin);
    mp5_gxm_stage_us(&be, &gpu, &pics);
    /* one picture's GPU time per call, however many finished since the last one */
    if (pics != prev_pics) sum += (gpu - prev_gpu) / (pics - prev_pics);
    prev_gpu = gpu; prev_pics = pics;
    us[0] = (unsigned) fe; us[1] = (unsigned) fin; us[2] = be; us[3] = sum;
    return 1;
}
/* gx_glue.cpp (game thread, inside GXCopyDisp): the hardware refresh the running step was due on; 0 = show the picture when it is ready */
int port_pace_picture_due(uint32_t* due, uint32_t* start)
{
    if (!s_ready || !s_mode || !s_due_set || !PortDrawEven() || s_display.ahead || __atomic_load_n(&s_display.dead, __ATOMIC_ACQUIRE)) return 0;
    *due = s_display.last_hw - (s_display.out - s_due_vc);
    *start = s_display.last_hw - (s_display.out - s_ret_vc);
    return 1;
}
int PortCfgInt(const char* name, int def) { return melee_cfg_int(name, def); }

void mp5_vita_pace_stats(unsigned* frames, unsigned* late)
{
    *frames = s_frames;
    *late = s_pace.late;
}

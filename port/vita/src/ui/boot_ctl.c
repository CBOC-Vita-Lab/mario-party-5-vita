/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Controller of the boot / loading / error screens: see bootui_ctl.h. */
#include "boot_ctl.h"

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ST_OFF = 0, ST_BOOT, ST_FADEOUT, ST_WATCH, ST_STALL, ST_STALL_OUT, ST_ERROR, ST_MODAL };

static const BootUiOps* g_ops;
static BootUiConfig g_cfg;
static uint32_t* g_px;
static BootUiProgress g_prog;
static atomic_int g_state;                 /* ST_* ; written by the tick thread (and bootui_ctl_error / init) */
static atomic_int g_owned;                 /* the display is ours: game pictures are dropped */
static atomic_int g_req_stage;
static atomic_uint g_req_frac_bits;        /* float, bit pattern */
static atomic_int g_req_frac_set;
static atomic_uint g_shaders;
static atomic_int g_ready_req;
static atomic_int g_in_match;
static atomic_uint_fast64_t g_last_pic_us;
static atomic_int g_pic_after_stall;
static atomic_uint g_frames;
static atomic_int g_err_pending;           /* set by bootui_ctl_error, consumed on tick thread so fadeout never overwrites an error */
static atomic_int g_shutdown;
static atomic_flag g_lock = ATOMIC_FLAG_INIT;

/* setup panel (bootui_ctl_modal) */
static BootUiPanelFrame g_modal_fn;
static void* g_modal_ctx;
static atomic_int g_modal_pending, g_modal_done;
static BootUiPanel g_panel;
static double g_modal_power_s;

/* error request */
static int g_err, g_err_continue;
static int g_err_busy;                     /* a question is on the screen (or about to be): the next one waits, so that no answer is taken for another question */
static unsigned g_err_no;                  /* its number */
static int g_err_result[8];                /* answers by number: the last eight */
static int g_report_state;   /* P6: 0 not asked, 1 saved, -1 the card refused it */
/* vita/src/vita_report.c (weak: the host tests and builds without it simply do not offer the report) */
extern int mp5_report_queue(const char* kind, const char* note) __attribute__((weak));
static const char* report_kind(int err) { return err == BUI_ERR_FREEZE ? "freeze" : err == BUI_ERR_STUCK ? "stuck" : (err == BUI_ERR_FATAL || err == BUI_ERR_OUT_OF_MEMORY) ? "fatal" : NULL; }
static double g_err_timeout_s;
static char g_err_detail[160];

/* tick-thread state */
static double g_boot_s, g_state_s, g_last_tick_s, g_last_power_s, g_files_s = -1.0, g_stall_s;
static unsigned g_shaders_at_stall;
static int g_state_before = ST_OFF;
static double g_act_s;                     /* P5: when something last moved (step, shader, fraction, activity ping, stall start) */
static int g_slow_logged, g_err_internal;  /* the slow note is logged once per quiet stretch; the stuck screen came from the tick thread (nobody waits for its result) */
static unsigned g_seen_shaders;
static int g_seen_stage = -1;
static int g_bar_valid;                    /* 1 when g_px already holds an unfaded mode-0 frame (so bootui_compose_bar can update only the bar band) */
static atomic_int g_activity;

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#endif

static void lock(void)
{
    while (atomic_flag_test_and_set_explicit(&g_lock, memory_order_acquire)) {
#ifdef __vita__
        sceKernelDelayThread(100u);
#endif
    }
}
static void unlock(void) { atomic_flag_clear_explicit(&g_lock, memory_order_release); }

static void logf_(const char* fmt, double a, double b)
{
    char line[200];
    if (!g_ops || !g_ops->log) return;
    snprintf(line, sizeof line, fmt, a, b);
    g_ops->log(line);
}

void bootui_ctl_defaults(BootUiConfig* c)
{
    c->hint_after_s = 90.0;
    c->stall_after_s = 1.0;
    c->min_show_s = 0.6;
    c->cache_wait_s = 10.0;
    c->shaders_expected = 120;
    c->compile_awake = 1;
    c->stalls = 1;
    c->slow_note_s = 45.0;
    c->stuck_after_s = 240.0;
    c->stuck_answer_s = 600.0;
}

static uint64_t now_us(void) { return (uint64_t) (g_ops->now_s() * 1e6); }

void bootui_ctl_init(const BootUiOps* ops, const BootUiConfig* cfg)
{
    g_ops = ops;
    g_cfg = *cfg;
    if (!g_px) g_px = (uint32_t*) malloc((size_t) BOOTUI_W * BOOTUI_H * 4u);
    g_boot_s = ops->now_s();
    bootui_progress_init(&g_prog, g_boot_s);
    g_last_tick_s = g_state_s = g_boot_s;
    g_last_power_s = -10.0;
    g_files_s = -1.0;
    g_state_before = ST_OFF;
    atomic_store(&g_req_stage, 0);
    atomic_store(&g_req_frac_set, 0);
    atomic_store(&g_shaders, 0);
    atomic_store(&g_ready_req, 0);
    atomic_store(&g_in_match, 0);
    atomic_store(&g_pic_after_stall, 0);
    atomic_store(&g_err_pending, 0);
    atomic_store(&g_shutdown, 0);
    atomic_store(&g_activity, 0);
    atomic_store(&g_modal_pending, 0); atomic_store(&g_modal_done, 0); g_modal_fn = NULL;
    g_act_s = g_boot_s; g_slow_logged = 0; g_err_internal = 0; g_err_busy = 0; g_seen_shaders = 0; g_seen_stage = -1; g_bar_valid = 0;
    atomic_store(&g_last_pic_us, now_us());
    atomic_store(&g_owned, 1);
    atomic_store(&g_state, g_px ? ST_BOOT : ST_OFF);
    if (!g_px) atomic_store(&g_owned, 0);
}

void bootui_ctl_stage(int stage)
{
    int cur = atomic_load(&g_req_stage);
    while (stage > cur && !atomic_compare_exchange_weak(&g_req_stage, &cur, stage)) { }
}

void bootui_ctl_fraction(float f)
{
    unsigned bits;
    memcpy(&bits, &f, sizeof bits);
    atomic_store(&g_req_frac_bits, bits);
    atomic_store(&g_req_frac_set, 1);
}

void bootui_ctl_shader_compiled(unsigned total) { atomic_store(&g_shaders, total); }
void bootui_ctl_game_ready(void) { atomic_store(&g_ready_req, 1); }
void bootui_ctl_activity(void) { atomic_store(&g_activity, 1); }
void bootui_ctl_scene(int in_match) { atomic_store(&g_in_match, in_match); }
int bootui_ctl_owned(void) { return atomic_load(&g_owned); }
int bootui_ctl_active(void) { return atomic_load(&g_state) != ST_OFF; }
unsigned bootui_ctl_frames_shown(void) { return atomic_load(&g_frames); }

int bootui_ctl_present_filter(void)
{
    const int st = atomic_load(&g_state);
    if (st == ST_OFF) return 0;
    atomic_store(&g_last_pic_us, now_us());
    if (st == ST_STALL) atomic_store(&g_pic_after_stall, 1);   /* the game is drawing again: the loading screen fades out */
    return atomic_load(&g_owned);
}

int bootui_ctl_error(int err, const char* detail, int can_continue, double timeout_s)
{
    int r, asked = 0;
    unsigned no = 0;
    if (!g_ops || !g_px) return -1;
    if (!detail) detail = "";
    for (;;) {
        lock();
        if (!asked && !g_err_busy) {
            g_err_busy = asked = 1; no = ++g_err_no; g_err_result[no % 8u] = -1; g_err_internal = 0;
            g_err = err; g_err_continue = can_continue; g_err_timeout_s = timeout_s; g_report_state = 0;
            snprintf(g_err_detail, sizeof g_err_detail, "%s", detail);
            atomic_store(&g_owned, 1);
            atomic_store(&g_err_pending, 1);   /* tick thread transitions safely into ST_ERROR; fadeout cannot overwrite it */
        } else if (!asked && !g_err_internal && g_err == err && !strncmp(g_err_detail, detail, sizeof g_err_detail - 1u)) {
            asked = 1; no = g_err_no;          /* the very same question from two threads (two reads on a dead card): one screen, one answer for both */
        }
        r = asked ? g_err_result[no % 8u] : -1;
        unlock();
        if (r >= 0) break;
        if (!asked && err == BUI_ERR_FREEZE) return -1;   /* the freeze button while a question is up: the player is asked something already, and can answer it */
        if (atomic_load(&g_shutdown) || atomic_load(&g_state) == ST_OFF) return -1;
        g_ops->sleep_ms(20);
    }
    return r;
}

int bootui_ctl_modal(BootUiPanelFrame frame, void* ctx)
{
    if (!g_ops || !g_px || !frame || atomic_load(&g_shutdown) || atomic_load(&g_state) == ST_OFF) return -1;
    lock();
    g_modal_fn = frame; g_modal_ctx = ctx;
    atomic_store(&g_modal_done, 0);
    unlock();
    atomic_store(&g_owned, 1);
    atomic_store(&g_modal_pending, 1);
    while (!atomic_load(&g_modal_done)) {
        if (atomic_load(&g_shutdown)) return -1;
        g_ops->sleep_ms(20);
    }
    return 0;
}

static int shown_picture(const BootUiModel* m)
{
    if (m->mode == 0 && m->fade == 0 && g_bar_valid) {
        bootui_compose_bar(g_px, m, NULL, NULL);
    } else {
        bootui_compose(g_px, m);
        g_bar_valid = (m->mode == 0 && m->fade == 0);
    }
    g_ops->show(g_px);
    atomic_fetch_add(&g_frames, 1u);
    return 1;
}

#define BOOTUI_KEEP_AWAKE_MAX_S 300.0   /* 5 minutes: stop ticking if the same loading/stall screen hangs so OLED/battery can sleep */

static void keep_awake(double now, double elapsed_s)
{
    if (elapsed_s > BOOTUI_KEEP_AWAKE_MAX_S) return;
    if (g_cfg.compile_awake && g_ops->power_tick && now - g_last_power_s >= 1.0) { g_last_power_s = now; g_ops->power_tick(); }
}

static void model_for_boot(BootUiModel* m, double now, int stage_for_label)
{
    static char sub[80];
    const unsigned shaders = atomic_load(&g_shaders);
    memset(m, 0, sizeof *m);
    m->t = now - g_boot_s;
    m->progress = bootui_progress_value(&g_prog, now);
    m->label = bootui_stage_label(stage_for_label);
    if (stage_for_label == BUI_STAGE_SHADERS) {
        snprintf(sub, sizeof sub, "%u shaders compiled", shaders);
        m->sub = sub;
    }
    m->hint = (now - g_boot_s) >= g_cfg.hint_after_s;
}

static void fmt_clock(char* out, size_t n, double s)
{
    const unsigned t = s > 0.0 ? (unsigned) s : 0u;
    snprintf(out, n, "%u:%02u", t / 60u, t % 60u);
}

/* The quiet-stretch screens: after slow_note_s without any sign of life the loading screen says so, with a clock and where to look. */
static void slow_text(BootUiModel* m, double now)
{
    static char sub[64];
    char c[16];
    const double idle = now - g_act_s;
    if (g_cfg.slow_note_s <= 0.0 || idle < g_cfg.slow_note_s) return;
    fmt_clock(c, sizeof c, idle);
    snprintf(sub, sizeof sub, "Waiting... %s without progress", c);
    m->sub = sub;
    m->hint = 1;
    m->hint_text = "Nothing has moved for a while. If it stays like this, the notes in ux0:data/mp5/log.txt say where it stands.";
    if (!g_slow_logged) {
        char line[160];
        g_slow_logged = 1;
        snprintf(line, sizeof line, "[bootui] no progress for %.0f s (stage %d)", idle, g_prog.stage);
        if (g_ops->log) g_ops->log(line);
    }
}

static void raise_stuck(double now, double idle, const char* where)
{
    char d[160];
    snprintf(d, sizeof d, "no progress for %.0f s at: %s", idle, where);
    logf_("[bootui] STUCK: no progress for %.0f s: showing the \"not getting anywhere\" screen (+%.0f s)", idle, now - g_boot_s);
    g_act_s = now;          /* if the player keeps waiting, the clock starts again */
    g_slow_logged = 0;
    lock();
    if (g_err_busy) { unlock(); return; }
    g_err_busy = 1; g_err_result[++g_err_no % 8u] = -1;
    g_err = BUI_ERR_STUCK; g_err_continue = 1; g_report_state = 0;
    g_err_timeout_s = g_cfg.stuck_answer_s > 0.0 ? g_cfg.stuck_answer_s : 600.0;
    g_err_internal = 1;
    snprintf(g_err_detail, sizeof g_err_detail, "%s", d);
    atomic_store(&g_err_pending, 1);
    unlock();
}

void bootui_ctl_tick(void)
{
    BootUiModel m;
    const double now = g_ops->now_s();
    int st;
    const double gap = now - g_last_tick_s;
    g_last_tick_s = now;
    if (atomic_load(&g_shutdown)) return;
    if (gap > 2.0) g_act_s += gap;                         /* this thread was asleep (suspend / resume): not a quiet stretch */
    if (atomic_exchange(&g_activity, 0)) { g_act_s = now; g_slow_logged = 0; }
    if (atomic_exchange(&g_modal_pending, 0)) {
        const int prev = atomic_load(&g_state);
        if (prev != ST_MODAL && prev != ST_ERROR) g_state_before = prev;
        atomic_store(&g_owned, 1);
        atomic_store(&g_state, ST_MODAL);
        g_state_s = -1.0;
    }
    if (atomic_exchange(&g_err_pending, 0)) {
        const int prev = atomic_load(&g_state);
        if (prev != ST_ERROR) g_state_before = prev;
        atomic_store(&g_owned, 1);
        atomic_store(&g_state, ST_ERROR);
        g_state_s = -1.0;
    }
    st = atomic_load(&g_state);
    if (st == ST_OFF) return;

    if (st == ST_BOOT || st == ST_FADEOUT) {
        int stage = atomic_load(&g_req_stage);
        unsigned shaders = atomic_load(&g_shaders);
        if (stage > g_prog.stage) bootui_progress_stage(&g_prog, now, stage);
        if (g_prog.stage != g_seen_stage) { g_seen_stage = g_prog.stage; g_act_s = now; g_slow_logged = 0; }
        if (shaders != g_seen_shaders) { g_seen_shaders = shaders; g_act_s = now; g_slow_logged = 0; }
        if (shaders && g_prog.stage < BUI_STAGE_SHADERS && !g_prog.finished) bootui_progress_stage(&g_prog, now, BUI_STAGE_SHADERS);
        if (g_prog.stage == BUI_STAGE_SHADERS && shaders)
            bootui_progress_fraction(&g_prog, now, (float) shaders / (float) (shaders + (unsigned) g_cfg.shaders_expected / 2u + 1u) * 1.2f);   /* an estimate: never reaches 1 */
        if (atomic_exchange(&g_req_frac_set, 0)) {
            unsigned bits = atomic_load(&g_req_frac_bits);
            float f;
            memcpy(&f, &bits, sizeof f);
            bootui_progress_fraction(&g_prog, now, f);
            g_act_s = now; g_slow_logged = 0;
        }
        if (st == ST_BOOT && g_cfg.stuck_after_s > 0.0 && now - g_act_s >= g_cfg.stuck_after_s && !atomic_load(&g_err_pending))
            raise_stuck(now, now - g_act_s, bootui_stage_label(g_prog.stage));
        if (st == ST_BOOT && atomic_load(&g_ready_req)) {
            float cf = g_ops->cache_fraction ? g_ops->cache_fraction() : -1.f;
            if (g_prog.stage < BUI_STAGE_FILES) { bootui_progress_stage(&g_prog, now, BUI_STAGE_FILES); g_files_s = now; }
            if (cf >= 0.f) bootui_progress_fraction(&g_prog, now, cf);
            if (cf < 0.f || now - g_files_s >= g_cfg.cache_wait_s) {
                bootui_progress_finish(&g_prog, now);
                atomic_store(&g_state, ST_FADEOUT);
                g_state_s = now;
                logf_("[bootui] boot screen: the game is ready, fading out at +%.0f ms (cache waited %.1f s)", (now - g_boot_s) * 1000.0, g_files_s >= 0 ? now - g_files_s : 0.0);
            }
        }
        keep_awake(now, now - g_boot_s);
        model_for_boot(&m, now, g_prog.stage);
        if (st == ST_BOOT) slow_text(&m, now);
        if (atomic_load(&g_state) == ST_FADEOUT) {
            const double since = now - g_state_s;
            const double hold = 0.15, fade = 0.30;
            if (since > hold) m.fade = (int) (255.0 * (since - hold) / fade);
            if (m.fade >= 255) {
                int expected = ST_FADEOUT, done = 0;
                m.fade = 255;
                shown_picture(&m);                           /* the last picture: black; the game's pictures follow */
                lock();
                if (!atomic_load(&g_err_pending) &&
                    atomic_compare_exchange_strong(&g_state, &expected, g_cfg.stalls ? ST_WATCH : ST_OFF)) {
                    atomic_store(&g_owned, 0);
                    done = 1;
                }
                unlock();
                if (done) {
                    atomic_store(&g_last_pic_us, now_us());
                    logf_("[bootui] boot screen done at +%.0f ms", (now - g_boot_s) * 1000.0, 0.0);
                }
                return;
            }
        }
        if (m.fade == 0 && g_prog.finished) m.label = "Ready";
        shown_picture(&m);
        return;
    }

    if (st == ST_WATCH) {
        const double age = (double) (now_us() - atomic_load(&g_last_pic_us)) / 1e6;
        if (gap > 0.5) { atomic_store(&g_last_pic_us, now_us()); return; }   /* this thread was asleep (suspend / resume): not a stall */
        if (age >= g_cfg.stall_after_s && !atomic_load(&g_in_match)) {
            atomic_store(&g_pic_after_stall, 0);
            g_shaders_at_stall = atomic_load(&g_shaders);
            g_state_s = g_stall_s = now;
            g_act_s = now; g_slow_logged = 0;
            atomic_store(&g_owned, 1);
            atomic_store(&g_state, ST_STALL);
            logf_("[bootui] stall screen: no picture for %.1f s (no match running)", age, 0.0);
        }
        return;
    }

    if (st == ST_STALL || st == ST_STALL_OUT) {
        const double since = now - g_state_s;
        memset(&m, 0, sizeof m);
        m.t = since;
        m.progress = -1.f;
        if (atomic_load(&g_shaders) != g_shaders_at_stall) {
            static char sub[80];
            snprintf(sub, sizeof sub, "%u shaders compiled so far", atomic_load(&g_shaders));
            m.label = "Preparing graphics (first start only)";
            m.sub = sub;
        } else {
            m.label = "Loading";
        }
        if (atomic_load(&g_shaders) != g_seen_shaders) { g_seen_shaders = atomic_load(&g_shaders); g_act_s = now; g_slow_logged = 0; }
        if (st == ST_STALL) {
            slow_text(&m, now);
            if (g_cfg.stuck_after_s > 0.0 && now - g_act_s >= g_cfg.stuck_after_s && !atomic_load(&g_err_pending))
                raise_stuck(now, now - g_act_s, "loading screen (the game shows no picture)");
        }
        keep_awake(now, now - g_stall_s);
        if (st == ST_STALL) {
            if (since < 0.12) m.fade = (int) (255.0 * (1.0 - since / 0.12));            /* fade in from the dark: no hard cut */
            if (atomic_load(&g_pic_after_stall) && since >= g_cfg.min_show_s) {
                int expected = ST_STALL;
                if (atomic_compare_exchange_strong(&g_state, &expected, ST_STALL_OUT)) g_state_s = now;
            }
        } else {
            m.fade = (int) (255.0 * since / 0.15);
            if (m.fade >= 255) {
                int expected = ST_STALL_OUT, done = 0;
                m.fade = 255;
                shown_picture(&m);
                lock();
                if (!atomic_load(&g_err_pending) &&
                    atomic_compare_exchange_strong(&g_state, &expected, ST_WATCH)) {
                    atomic_store(&g_owned, 0);
                    done = 1;
                }
                unlock();
                if (done) {
                    atomic_store(&g_last_pic_us, now_us());
                    logf_("[bootui] stall screen done after %.1f s", now - g_stall_s, 0.0);
                }
                return;
            }
        }
        shown_picture(&m);
        return;
    }

    if (st == ST_MODAL) {
        int b = g_ops->buttons ? g_ops->buttons() : 0, awake = 0, fin;
        BootUiPanelFrame fn;
        void* ctx;
        if (g_state_s < 0.0) { g_state_s = now; g_modal_power_s = -10.0; }
        lock(); fn = g_modal_fn; ctx = g_modal_ctx; unlock();
        memset(&m, 0, sizeof m);
        fin = fn ? fn(ctx, now, b, &g_panel, &awake) : 1;
        if (awake && g_ops->hold_awake && now - g_modal_power_s >= 1.0) { g_modal_power_s = now; g_ops->hold_awake(); }
        g_act_s = now; g_slow_logged = 0;                      /* a panel is not a quiet stretch */
        m.mode = 2; m.panel = &g_panel; m.t = now - g_state_s;
        shown_picture(&m);
        if (fin) {
            lock(); g_modal_fn = NULL; unlock();
            atomic_store(&g_state, g_state_before == ST_OFF ? ST_BOOT : g_state_before);
            if (g_state_before != ST_BOOT && g_state_before != ST_FADEOUT) { atomic_store(&g_owned, 0); atomic_store(&g_last_pic_us, now_us()); }
            atomic_store(&g_modal_done, 1);
        }
        return;
    }

    if (st == ST_ERROR) {
        int b;
        if (g_state_s < 0.0) { g_state_s = now; if (g_ops->set_fatal) g_ops->set_fatal(1); }
        memset(&m, 0, sizeof m);
        m.mode = 1;
        lock();
        m.err = g_err; m.can_continue = g_err_continue; m.detail = g_err_detail;
        unlock();
        if (mp5_report_queue && report_kind(m.err)) m.report = g_report_state == 0 ? 1 : g_report_state > 0 ? 2 : 3;
        m.t = now - g_state_s;
        if (now - g_state_s < 0.25) m.fade = (int) (255.0 * (1.0 - (now - g_state_s) / 0.25));
        shown_picture(&m);
        b = g_ops->buttons ? g_ops->buttons() : 0;
        if ((b & 4) && m.report == 1 && now - g_state_s > 0.5) {   /* P6: Triangle = save a problem report on the memory card (no network here; the game may be stuck) */
            g_report_state = mp5_report_queue(report_kind(g_err), "") ? 1 : -1;
            if (g_ops->log) g_ops->log(g_report_state > 0 ? "[report] saved from the error screen" : "[report] could not be saved from the error screen");
        }
        b &= 3;   /* Triangle is not an answer */
        if (g_err_timeout_s > 0.0 && now - g_state_s > g_err_timeout_s) b = (g_err == BUI_ERR_NEED_OC || g_err == BUI_ERR_DISC_READ || g_err == BUI_ERR_SAVE_DAMAGED) ? 2 : (g_err_continue ? 1 : 2);   /* nobody there: the default answer */
        if (now - g_state_s > 0.5 && b) {
            const int cont = (g_err == BUI_ERR_NEED_OC) ? (b & 2) != 0 : (g_err_continue ? (b & 1) != 0 : 0);   /* the OC screen swaps the buttons: X exits, O continues */
            const int internal = g_err_internal;
            if (g_ops->set_fatal) g_ops->set_fatal(0);
            if (internal) {            /* the stuck screen: nobody is waiting for the answer */
                g_act_s = now; g_slow_logged = 0;
                if (!cont && g_ops->abort_boot) g_ops->abort_boot("start-up made no progress; the player chose Exit");
            }
            /* a continue returns to the loading screen: the boot goes on where it was.  So does "Go on without saving"; every other second button ends the program */
            if (cont || g_err == BUI_ERR_SAVE_READ) {
                atomic_store(&g_state, g_state_before == ST_OFF ? ST_WATCH : g_state_before);
                if (g_state_before != ST_BOOT && g_state_before != ST_FADEOUT) { atomic_store(&g_owned, 0); atomic_store(&g_last_pic_us, now_us()); }
            }
            lock();                    /* last: the next question may come from here on */
            g_err_result[g_err_no % 8u] = cont ? 1 : 0;
            g_err_busy = g_err_internal = 0;
            unlock();
        }
    }
}

void bootui_ctl_shutdown(void)
{
    atomic_store(&g_shutdown, 1);
    atomic_store(&g_err_pending, 0);
    atomic_store(&g_state, ST_OFF);
    atomic_store(&g_owned, 0);
}

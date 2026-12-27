#define _GNU_SOURCE
#include <pthread.h>
#include <time.h>
#include <unistd.h>
/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Host test of the hang watch (P5), kernel calls stubbed: progress detector fires exactly once per quiet stretch, freeze combo (3.0 s fires, 2.9 s does not,
 * a release resets), the watchdog step with the real vita_watchdog.c logic (FATAL line once, freeze marker, log copy, Close / Keep playing),
 * and the boot controller's 45 s / 240 s screens with an injected clock.  build+run: tests/watchdog_test.sh */
#include "vita_watchdog.h"
#include "vita_watchdog_core.h"
#include "ui/boot.h"
#include "ui/boot_ctl.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void mp5_watchdog_step(double now_s, int held);
void mp5_watchdog_test_reset(double note_s, double fatal_s, double dump_s);
unsigned mp5_watchdog_test_fatal_lines(void);

static int fails;
#define CHECK(c, ...) do { if (!(c)) { ++fails; printf("FAIL line %d: %s  ", __LINE__, #c); printf(__VA_ARGS__); printf("\n"); } } while (0)

/* ---- stubs for vita_watchdog.c ---- */
static int n_err, n_fatal_in_err, n_info, n_ui, ui_answer = 1, can_prompt = 1, n_stop, last_ui_err;
static char last_err[200];
void melee_vita_log_err(const char* f, ...) { va_list a; va_start(a, f); vsnprintf(last_err, sizeof last_err, f, a); va_end(a); ++n_err; if (strstr(last_err, "FATAL")) ++n_fatal_in_err; }
void melee_vita_log_boot(const char* f, ...) { (void) f; }
void melee_vita_log_info(const char* f, ...) { (void) f; ++n_info; }
void melee_vita_log_flush(void) {}
void melee_vita_log_stop(void) { ++n_stop; }
int melee_cfg_int(const char* k, int d) { (void) k; return d; }
int mp5_ui_can_prompt(void) { return can_prompt; }
int mp5_ui_error(int err, const char* d, int c) { (void) d; (void) c; ++n_ui; last_ui_err = err; return ui_answer; }

/* ---- 1: pure progress detector ---- */
static void test_progress(void)
{
    Mp5WdProgress w; double still; unsigned ev, fires = 0, notes = 0, fatals = 0; double t;
    memset(&w, 0, sizeof w);
    for (t = 0; t <= 300; t += 2) {   /* the counter never moves */
        ev = mp5_wd_progress_step(&w, 7, t, 45, 240, 0, &still);
        if (ev & MP5_WD_EV_NOTE) { ++notes; CHECK(still >= 45 && still < 47, "note at %.0f", still); }
        if (ev & MP5_WD_EV_FATAL) { ++fatals; CHECK(still >= 240 && still < 242, "fatal at %.0f", still); }
        if (ev & MP5_WD_EV_DUMP) ++fires;
    }
    CHECK(notes == 1 && fatals == 1 && fires == 0, "once each: notes %u fatals %u dump %u", notes, fatals, fires);
    /* movement re-arms */
    ev = mp5_wd_progress_step(&w, 8, 302, 45, 240, 0, &still); CHECK(ev == 0 && still == 0.0, "moved: quiet again");
    notes = 0; for (t = 304; t <= 400; t += 2) if (mp5_wd_progress_step(&w, 8, t, 45, 240, 0, &still) & MP5_WD_EV_NOTE) ++notes;
    CHECK(notes == 1, "re-armed note fires once more (%u)", notes);
    /* dump threshold */
    memset(&w, 0, sizeof w); fires = 0;
    for (t = 0; t <= 100; t += 2) if (mp5_wd_progress_step(&w, 1, t, 0, 0, 30, &still) & MP5_WD_EV_DUMP) { ++fires; CHECK(still >= 30 && still < 32, "dump at %.0f", still); }
    CHECK(fires == 1, "dump once (%u)", fires);
    /* a long gap (the console slept) is not a quiet stretch */
    memset(&w, 0, sizeof w);
    mp5_wd_progress_step(&w, 1, 0, 45, 240, 0, &still); mp5_wd_progress_step(&w, 1, 40, 45, 240, 0, &still);
    ev = mp5_wd_progress_step(&w, 1, 500, 45, 240, 0, &still);
    CHECK(ev == 0 && still == 0.0, "sleep gap forgiven (ev %u still %.0f)", ev, still);
}

/* ---- 2: freeze combo ---- */
static void test_combo(void)
{
    Mp5WdCombo c; double t; int n;
    memset(&c, 0, sizeof c);
    n = 0; for (t = 10.0; t < 12.95; t += 0.1) n += mp5_wd_combo_step(&c, 1, t, 3.0);   /* held 10.0 .. 12.9 */
    CHECK(n == 0, "2.9 s held must not fire");
    n = mp5_wd_combo_step(&c, 1, 13.0, 3.0); CHECK(n == 1, "3.0 s fires");
    n = mp5_wd_combo_step(&c, 1, 13.1, 3.0) + mp5_wd_combo_step(&c, 1, 20.0, 3.0); CHECK(n == 0, "fires once while held");
    mp5_wd_combo_step(&c, 0, 20.1, 3.0);
    n = mp5_wd_combo_step(&c, 1, 30.0, 3.0) + mp5_wd_combo_step(&c, 1, 32.9, 3.0); CHECK(n == 0, "re-armed after release, not yet 3 s");
    n = mp5_wd_combo_step(&c, 1, 33.0, 3.0); CHECK(n == 1, "fires again after a new 3 s");
    /* a release in the middle resets the count */
    memset(&c, 0, sizeof c);
    mp5_wd_combo_step(&c, 1, 40.0, 3.0); mp5_wd_combo_step(&c, 1, 42.0, 3.0); mp5_wd_combo_step(&c, 0, 42.1, 3.0);
    n = mp5_wd_combo_step(&c, 1, 42.2, 3.0) + mp5_wd_combo_step(&c, 1, 44.5, 3.0); CHECK(n == 0, "release resets");
    n = mp5_wd_combo_step(&c, 1, 45.3, 3.0); CHECK(n == 1, "3 s after the new press");
}

/* ---- 3: the watchdog step (vita_watchdog.c) ---- */
static void test_step(void)
{
    double t; int i;
    mp5_watchdog_test_reset(45, 240, 0);
    n_err = n_fatal_in_err = n_ui = 0; ui_answer = 1; can_prompt = 1; n_info = 0;
    /* a hang: no frames for 300 s, ticks of 0.1 s: ONE FATAL line, at 240 s; one note at 45 s */
    for (t = 0.0; t < 300.0; t += 0.1) mp5_watchdog_step(t, 0);
    CHECK(mp5_watchdog_test_fatal_lines() == 1 && n_fatal_in_err == 1, "one FATAL line (%u / %d)", mp5_watchdog_test_fatal_lines(), n_fatal_in_err);
    CHECK(strstr(last_err, "FATAL [WATCHDOG] no frame or progress for 24") != NULL, "text: %s", last_err);
    CHECK(n_info == 1, "one 45 s note (%d)", n_info);
    /* frames flowing: nothing */
    mp5_watchdog_test_reset(45, 240, 0); n_err = n_fatal_in_err = n_info = 0;
    for (t = 0.0, i = 0; t < 400.0; t += 0.1, ++i) { if (i % 10 == 0) mp5_watchdog_frame(); mp5_watchdog_step(t, 0); }
    CHECK(n_err == 0 && n_info == 0, "a running game raises nothing");
    /* freeze button: 3 s held -> marker + ui; Keep playing returns; not armed in the first 5 s */
    mp5_watchdog_test_reset(45, 240, 0); n_err = n_fatal_in_err = n_ui = 0; ui_answer = 1;
    for (t = 0.0; t <= 3.5; t += 0.1) mp5_watchdog_step(t, 1);
    CHECK(n_ui == 0, "held at boot (L+R is Safe Start): no freeze prompt");
    for (t = 3.6; t < 6.0; t += 0.1) mp5_watchdog_step(t, 0);
    for (t = 20.0; t < 22.95; t += 0.1) mp5_watchdog_step(t, 1);
    CHECK(n_ui == 0, "2.9 s: no prompt");
    mp5_watchdog_step(23.1, 1);
    CHECK(n_ui == 1 && last_ui_err == BUI_ERR_FREEZE && n_fatal_in_err == 1 && strstr(last_err, "[FREEZE]"), "3 s: marker + prompt (ui %d, fatal %d)", n_ui, n_fatal_in_err);
    CHECK(n_stop == 0, "Keep playing does not close");
    for (t = 23.2; t < 30.0; t += 0.1) mp5_watchdog_step(t, 1);
    CHECK(n_ui == 1, "no second prompt while still held");
    /* Close chosen: the log is stopped (the test stub does not exit) */
    mp5_watchdog_step(31.0, 0); ui_answer = 0; n_stop = 0;
    for (t = 40.0; t <= 43.1; t += 0.1) mp5_watchdog_step(t, 1);
    CHECK(n_ui == 2 && n_stop == 1, "Close: ui %d stop %d", n_ui, n_stop);
    /* no screen up: marker only, no prompt */
    can_prompt = 0; n_ui = 0; mp5_watchdog_step(50.0, 0);
    for (t = 60.0; t <= 63.1; t += 0.1) mp5_watchdog_step(t, 1);
    CHECK(n_ui == 0, "no screen: no prompt");
}

/* ---- 4: boot controller: 45 s no progress, 240 s stuck, X keeps waiting, O exits ---- */
static double g_now; static int g_buttons, g_aborts, g_shown; static char g_log[8][200]; static int g_nlog;
static double ops_now(void) { return g_now; }
static void ops_show(const uint32_t* px) { (void) px; ++g_shown; }
static int ops_buttons(void) { int b = g_buttons; g_buttons = 0; return b; }
static void ops_sleep(unsigned ms) { g_now += ms / 1000.0; }
static void ops_log(const char* l) { if (g_nlog < 8) snprintf(g_log[g_nlog++], 200, "%s", l); }
static void ops_abort(const char* w) { (void) w; ++g_aborts; }
static void ops_noop(void) {}
static void ops_fatal(int on) { (void) on; }
static float ops_cf(void) { return -1.f; }

static int logged(const char* s) { int i; for (i = 0; i < g_nlog; ++i) if (strstr(g_log[i], s)) return 1; return 0; }
static void run_to(double t_end) { while (g_now < t_end) { g_now += 0.05; bootui_ctl_tick(); } }

static void test_boot_ctl(void)
{
    BootUiOps ops = { ops_now, ops_show, ops_buttons, ops_sleep, ops_noop, ops_fatal, ops_cf, ops_log, ops_abort };
    BootUiConfig cfg;
    BootUiModel m;
    g_now = 100.0; g_nlog = 0; g_aborts = 0;
    bootui_ctl_defaults(&cfg);
    CHECK(cfg.slow_note_s == 45.0 && cfg.stuck_after_s == 240.0, "defaults 45 / 240");
    cfg.stuck_answer_s = 0.0;
    bootui_ctl_init(&ops, &cfg);
    bootui_ctl_stage(BUI_STAGE_GRAPHICS);
    run_to(100.0 + 44.0); CHECK(!logged("no progress for"), "nothing at 44 s");
    run_to(100.0 + 46.0); CHECK(logged("no progress for 4"), "no-progress note at 45 s");
    /* the screen text at that point */
    memset(&m, 0, sizeof m);
    /* an activity ping starts the clocks again */
    bootui_ctl_activity(); g_nlog = 0; run_to(100.0 + 46.0 + 44.0); CHECK(!logged("no progress for") && !logged("STUCK"), "activity restarts the 45 s clock");
    run_to(100.0 + 46.0 + 47.0); CHECK(logged("no progress for"), "note again 45 s after the ping");
    run_to(100.0 + 46.0 + 238.0); CHECK(!logged("STUCK"), "not stuck at 238 s");
    run_to(100.0 + 46.0 + 242.0); CHECK(logged("STUCK"), "stuck at 240 s");
    /* X keeps waiting: the clock starts again, no exit */
    g_nlog = 0; g_buttons = 1; run_to(g_now + 1.0);
    CHECK(g_aborts == 0, "X does not exit");
    run_to(g_now + 100.0); CHECK(!logged("STUCK"), "X reset the timer: no new screen 100 s later");
    run_to(g_now + 160.0); CHECK(logged("STUCK"), "the stuck screen comes back after another 240 s");
    /* O exits */
    g_buttons = 2; run_to(g_now + 1.0);
    CHECK(g_aborts == 1, "O exits through abort_boot (%d)", g_aborts);
    bootui_ctl_shutdown();
    /* texts */
    CHECK(strstr(bootui_err_title(BUI_ERR_STUCK), "not getting anywhere") != NULL, "stuck title");
    CHECK(strstr(bootui_err_body(BUI_ERR_FREEZE), "L + R + SELECT") != NULL, "freeze body");
    CHECK(strstr(bootui_err_title(BUI_ERR_FREEZE), "Close") != NULL, "freeze title");
    /* MP5_BOOT_STUCK_S below 20 / slow 0 = never: a controller with both off stays quiet */
    g_now = 1000.0; g_nlog = 0; g_aborts = 0;
    bootui_ctl_defaults(&cfg); cfg.stuck_after_s = 0.0; cfg.slow_note_s = 0.0;
    bootui_ctl_init(&ops, &cfg);
    run_to(1000.0 + 400.0); CHECK(!logged("STUCK") && !logged("no progress"), "off means off");
    bootui_ctl_shutdown();
}

/* ---- questions from several threads: each gets its own answer ---- */
static pthread_mutex_t s_btn_mu = PTHREAD_MUTEX_INITIALIZER;
static volatile int s_btn, s_run_ticks;
static double real_now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (double) t.tv_sec + t.tv_nsec / 1e9; }
static void real_sleep(unsigned ms) { usleep(ms * 1000u); }
static int real_buttons(void) { int b; pthread_mutex_lock(&s_btn_mu); b = s_btn; s_btn = 0; pthread_mutex_unlock(&s_btn_mu); return b; }
static void press(int b) { pthread_mutex_lock(&s_btn_mu); s_btn = b; pthread_mutex_unlock(&s_btn_mu); }
static void* ticker(void* a) { (void) a; while (s_run_ticks) { bootui_ctl_tick(); usleep(5000); } return NULL; }
typedef struct { int err; const char* d; volatile int ans; pthread_t t; } Ask;
static void* asker(void* a) { Ask* q = (Ask*) a; q->ans = bootui_ctl_error(q->err, q->d, 1, 0.0); return NULL; }
static void ask(Ask* q, int err, const char* d) { q->err = err; q->d = d; q->ans = 99; pthread_create(&q->t, NULL, asker, q); usleep(100000); }
static void test_questions(void)
{
    BootUiOps ops = { real_now, ops_show, real_buttons, real_sleep, ops_noop, ops_fatal, ops_cf, ops_log, ops_abort };
    BootUiConfig cfg;
    pthread_t tk;
    Ask a, b, c;
    bootui_ctl_defaults(&cfg);
    bootui_ctl_init(&ops, &cfg);
    s_run_ticks = 1; pthread_create(&tk, NULL, ticker, NULL);
    bootui_ctl_game_ready(); usleep(1000000);
    CHECK(!bootui_ctl_owned(), "the game has the display");
    /* L+R+SELECT while "the newest save is damaged" is up: no second question, and nobody answers the first one for the player */
    ask(&a, BUI_ERR_SAVE_DAMAGED, "x");
    ask(&b, BUI_ERR_FREEZE, "y");
    pthread_join(b.t, NULL);
    CHECK(b.ans == -1 && a.ans == 99, "freeze button during a question: %d, the question %d", b.ans, a.ans);
    usleep(600000); press(1); pthread_join(a.t, NULL);
    CHECK(a.ans == 1, "its own answer: %d", a.ans);
    /* two different questions: one after the other; the same one twice: one answer */
    ask(&a, BUI_ERR_DISC_READ, "disc");
    ask(&b, BUI_ERR_SAVE_READ, "save");
    ask(&c, BUI_ERR_DISC_READ, "disc");
    usleep(600000); press(1); pthread_join(a.t, NULL); pthread_join(c.t, NULL);
    CHECK(a.ans == 1 && c.ans == 1 && b.ans == 99, "first %d, the same %d, the other one still open %d", a.ans, c.ans, b.ans);
    usleep(800000); press(2); pthread_join(b.t, NULL);
    CHECK(b.ans == 0, "second question: %d", b.ans);
    usleep(100000);
    CHECK(!bootui_ctl_owned() && bootui_ctl_active(), "\"Go on without saving\" gives the display back to the game");
    /* and the freeze button works again */
    ask(&b, BUI_ERR_FREEZE, "y"); usleep(600000); press(1); pthread_join(b.t, NULL);
    CHECK(b.ans == 1, "freeze button afterwards: %d", b.ans);
    s_run_ticks = 0; pthread_join(tk, NULL);
    bootui_ctl_shutdown();
}

int main(void)
{
    test_progress(); test_combo(); test_step(); test_boot_ctl(); test_questions();
    if (fails) { printf("watchdog_test: %d FAILED\n", fails); return 1; }
    printf("watchdog_test: PASS\n");
    return 0;
}

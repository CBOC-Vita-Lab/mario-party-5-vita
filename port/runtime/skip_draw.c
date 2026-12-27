/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Undrawn steps: see port/include/port/skip_draw.h; the choice itself is port/include/port/skipctl.h. */
#include "port/skip_draw.h"
#include "port/play_options.h"
#include "port/pass_reuse.h"
#include "port/skipctl.h"
#include "port/test_env.h"

#include <stdio.h>
#include <stdlib.h>

void gxglue_set_skip_draws(int on);     /* port/gx/sdk-gx/port/gx_glue.cpp: in stream order */
void gxglue_mark_frame_end(void);
void GXFlush(void);

int gPortDrawSkip, gPortSkipSkin, gPortDrawForced;
int gPortPhotos;

static SkipCtl s_ctl;
static PaceEven s_pace;
static int s_init, s_on, s_force, s_skin, s_even;
static int s_require, s_ovl = -2, s_prev_drawn = 1;
static unsigned s_drawn, s_undrawn, s_step;
static unsigned s_pass_step;   /* port/pass_reuse.h */
static int s_pass_new;
static int s_print;            /* MP5_SKIP_STATS=1 (tests): a running count on stderr */

__attribute__((weak)) int PortPaceBehind(void) { return 0; }
__attribute__((weak)) unsigned PortPaceLastWorkUs(void) { return 0; }
__attribute__((weak)) int PortPaceDrain(void) { return 0; }
__attribute__((weak)) unsigned PortPaceWaitUs(void) { return 0; }
__attribute__((weak)) int PortPaceAhead(void) { return 0; }
__attribute__((weak)) int PortPaceStages(unsigned us[4]) { us[0] = us[1] = us[2] = us[3] = 0; return 0; }
__attribute__((weak)) int PortCfgInt(const char* name, int def)
{
    const char* e = getenv(name);
    return e && *e ? atoi(e) : def;
}

/* MP5_SKIP_STEP_LOG=<file> (tests): "<step> <undrawn>" per main-loop step, to line up pictures of two runs */
static void step_log(int skip)
{
    static FILE* f;
    static int init;
    static unsigned n;
    if (!init) { const char* e = MP5_TEST_ENV("MP5_SKIP_STEP_LOG"); init = 1; f = e && *e ? fopen(e, "w") : NULL; }
    if (f) fprintf(f, "%u %d\n", ++n, skip);
}

static void skip_init(void)
{
    s_init = 1;
    s_force = PortCfgInt("MP5_SKIP_FORCE", 0);
    s_on = PortCfgInt("MP5_SKIP_DRAW", 1) != 0 || s_force > 1;
    s_skin = PortCfgInt("MP5_SKIP_SKIN", 1) != 0;
    s_even = PortCfgInt("MP5_PACE_EVEN", 1) != 0;
    s_print = PortCfgInt("MP5_SKIP_STATS", 0);
}

int PortDrawEnabled(void)
{
    if (!s_init) skip_init();
    return s_on;
}

int PortDrawEven(void) { return PortDrawEnabled() && s_even; }

void PortDrawCadence(PortCadence* out)
{
    const SkipCtl* c = s_even ? &s_pace.c : &s_ctl;
    out->even = s_even;
    out->level = c->level;
    out->changes = s_pace.changes;
    out->slips = s_pace.slips;
    out->queued = s_pace.queued;
    out->fails = s_pace.fails;
    out->wait_us = s_pace.wait_us;
    out->drawn_us = c->drawn_us;
    out->undrawn_us = c->undrawn_us;
    out->cpu_us = s_pace.cpu_us;
    out->gpu_us = s_pace.gpu_us;
}

static int s_stages_have;
static unsigned s_prev_wait;   /* PortPaceWaitUs at the last decision */

/* at every drawn step: what the renderer worked since the last one, which is about one picture's cost (its threads run a little behind) */
static void take_stages(void)
{
    static unsigned prev[4], fin_sum, fin_pics, fin_us;
    unsigned now[4], d[4], cpu;
    int i;
    if (!PortPaceStages(now)) return;
    for (i = 0; i < 4; ++i) { d[i] = now[i] - prev[i]; prev[i] = now[i]; }
    if (!s_stages_have) { s_stages_have = 1; return; }
    ++fin_pics;                       /* (the finisher's time is brought up to date only now and then) */
    if (d[1] < 0x80000000u) fin_sum += d[1];
    if (d[1] && fin_pics >= 8u) { fin_us = fin_sum / fin_pics; fin_sum = fin_pics = 0; }
    cpu = d[0] > fin_us ? d[0] : fin_us;
    if (d[2] > cpu && d[2] < 0x80000000u) cpu = d[2];
    paceeven_stage(&s_pace, cpu, d[3]);
}

void PortDrawRequire(int steps)
{
    if (steps > s_require) s_require = steps;
}

static void begin_undrawn(void)
{
    ++s_undrawn;
    gPortDrawSkip = 1;
    gPortSkipSkin = s_skin;
    gxglue_set_skip_draws(1);
}

/* A computer's turn at double speed (port/play_options.h): the second step of a refresh is left out, the first one is drawn like any step at 60 pictures a
 * second.  The cadence control measures nothing meanwhile (a refresh holds two steps) and comes back with the rate it had. */
static int fast_decide(int forced)
{
    static int run;
    int skip = !forced && (PortFastExtra() || (run < 3 && (PortPaceBehind() >= 2 || PortPaceAhead() >= 4)));
    run = skip ? run + 1 : 0;
    s_pace.quiet = PACEEVEN_QUIET;
    s_pace.wait_sum = 0;
    s_prev_wait = PortPaceWaitUs();
    s_stages_have = 0;
    return skip;
}

void PortDrawStepDecide(int overlay, int forced)
{
    int skip = 0;
    if (gPortDrawSkip) {          /* the step end was never reached: without this nothing is drawn again */
        fprintf(stderr, "[skip] ERROR: undrawn step was not ended\n");
        PortDrawStepEnd();
    }
    ++s_pass_step;
    gPortDrawForced = forced;
    if (!PortDrawEnabled()) {
        if (overlay != s_ovl) { s_ovl = overlay; s_pass_new = 30; }
        if (s_pass_new > 0) { --s_pass_new; gPortDrawForced = 1; }
        skip = PortFastExtra() && !gPortDrawForced;   /* every other step is drawn */
        step_log(skip);
        if (skip) begin_undrawn();
        return;
    }
    if (overlay != s_ovl) {       /* a new scene: its first pictures make the textures it keeps */
        s_ovl = overlay;
        PortDrawRequire(30);
        paceeven_scene(&s_pace, overlay);
    }
    if (s_require > 0) { --s_require; forced = 1; }
    gPortDrawForced = forced;
    ++s_step;
    if (s_force > 1) {
        skip = !forced && s_step % (unsigned) s_force != 0;
    } else if (PortFastExtra() || PortFastRunning()) {
        skip = fast_decide(forced != 0);
    } else if (s_even) {
        const unsigned wait = PortPaceWaitUs();   /* (from decision to decision; the waits are all in the draw code after it) */
        paceeven_cost(&s_pace, s_prev_drawn, PortPaceLastWorkUs(), wait - s_prev_wait);
        s_prev_wait = wait;
        skip = paceeven_decide(&s_pace, PortPaceBehind(), forced != 0, PortPaceDrain(), PortPaceAhead());
        if (!skip) take_stages();
    } else {
        skipctl_cost(&s_ctl, s_prev_drawn, PortPaceLastWorkUs());
        skip = skipctl_decide(&s_ctl, PortPaceBehind(), forced != 0);
    }
    if (s_print && s_step % 600u == 0u) fprintf(stderr, "[skip] steps %u undrawn %u\n", s_step, s_undrawn);
    s_prev_drawn = !skip;
    step_log(skip);
    if (skip) begin_undrawn();
    else ++s_drawn;
}

void PortDrawStepEnd(void)
{
    if (!gPortDrawSkip) return;
    gPortDrawSkip = gPortSkipSkin = 0;
    gxglue_set_skip_draws(0);
    GXFlush();
    gxglue_mark_frame_end();
}

void PortDrawStatsTake(unsigned* drawn, unsigned* undrawn)
{
    *drawn = s_drawn;
    *undrawn = s_undrawn;
    s_drawn = s_undrawn = 0;
}

/* ---- passes made for every second picture (port/pass_reuse.h) ---- */
#define PASS_MAX_AGE 4u          /* steps: older than this is made again however slow the pictures are */
static int s_pass_init, s_pass_on[PORT_PASS_KINDS], s_pass_trim, s_pass_log;
static float s_pass_px;
static unsigned s_pass_made[PORT_PASS_KINDS], s_pass_reused[PORT_PASS_KINDS];

static void pass_init(void)
{
    s_pass_init = 1;
    s_pass_on[PORT_PASS_SHADOW] = PortCfgInt("MP5_SHADOW_HALF", 1) != 0;
    s_pass_on[PORT_PASS_COPY] = PortCfgInt("MP5_COPY_HALF", 1) != 0;
    s_pass_trim = PortCfgInt("MP5_SHADOW_TRIM", 7);
    s_pass_px = PortCfgInt("MP5_SHADOW_PX", 50) * 0.1f;
    s_pass_log = PortCfgInt("MP5_REUSE_LOG", 0);
}
int PortShadowTrim(void) { if (!s_pass_init) pass_init(); return s_pass_trim; }
float PortShadowPx(void) { if (!s_pass_init) pass_init(); return s_pass_px; }

int PortPassAge(int kind, const PortPassKeep* k)
{
    unsigned age;
    if (!s_pass_init) pass_init();
    age = s_pass_step - k->made;
    if (!s_pass_on[kind] || !k->ok || k->reused || (gPortDrawForced && !(gPortDrawForced == PORT_FORCED_PHOTOS && kind == PORT_PASS_COPY)) || age == 0u || age > PASS_MAX_AGE) return 0;
    return (int) age;
}

void PortPassNote(int kind, PortPassKeep* k, int reused)
{
    k->reused = reused;
    if (!reused) { k->ok = 1; k->made = s_pass_step; ++s_pass_made[kind]; }
    else ++s_pass_reused[kind];
    if (s_pass_log && (s_pass_made[kind] + s_pass_reused[kind]) % 300u == 0u)
        fprintf(stderr, "[reuse] %s: made %u used again %u (step %u)\n", kind == PORT_PASS_SHADOW ? "shadow map" : "screen copy",
                s_pass_made[kind], s_pass_reused[kind], s_pass_step);
}

int PortCopyReuse(PortPassKeep* k, float mtx[3][4], float kept[3][4])
{
    int i, j, use;
    if (gPortDrawSkip) return 0;     /* undrawn: the front end drops the copy, the texture stays the last drawn picture's */
    use = PortPassAge(PORT_PASS_COPY, k) != 0;
    for (i = 0; use && i < 3; ++i) {
        const float s = kept[i][0] * kept[i][0] + kept[i][1] * kept[i][1] + kept[i][2] * kept[i][2];
        float e = 0.0f, m = mtx[2][3] < 0.0f ? -mtx[2][3] : mtx[2][3];
        for (j = 0; j < 3; ++j) { const float d = mtx[i][j] - kept[i][j]; e += d * d; }
        if (e > 0.01f * s) use = 0;                  /* turned by more than about 6 degrees: a cut */
        e = mtx[i][3] - kept[i][3];
        if ((e < 0.0f ? -e : e) > 0.1f * m + 1.0f) use = 0;
    }
    for (i = 0; i < 3; ++i)
        for (j = 0; j < 4; ++j) {
            if (use) mtx[i][j] = kept[i][j]; else kept[i][j] = mtx[i][j];
        }
    PortPassNote(PORT_PASS_COPY, k, use);
    return use;
}

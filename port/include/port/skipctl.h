/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Undrawn steps: which logic steps are drawn (pure logic, no kernel calls; port/tests/skipctl_test.c drives it).
 *
 * The game runs one logic step per 60 Hz refresh.  A late game runs every step but leaves the picture of some out, so game speed
 * stays right and only the picture rate drops.  The pattern is kept even: `level` L = undrawn steps after each drawn one (L 0 = 60
 * pictures a second, 1 = a steady 30, 2 = 20, 3 = 15, 4 = 12).  L follows the measured cost of drawn and undrawn steps, up only while the game
 * is really behind, down only after a long run that would also have fitted the lower level.  On top of the pattern a step is left out
 * whenever the game has fallen behind (a spike), never more than SKIPCTL_MAX_RUN in a row. */
#ifndef PORT_SKIPCTL_H
#define PORT_SKIPCTL_H

#define SKIPCTL_REFRESH_US 16683u
#define SKIPCTL_MAX_RUN 4        /* undrawn steps in a row (12 pictures a second: the two or three heaviest minigames keep their speed that way) */
#define SKIPCTL_UP_LATE 32       /* lateness score at which a higher level is taken: late more often than 1 step in 13 */
#define SKIPCTL_DOWN_STEPS 90    /* steps a lower level must fit with margin */

typedef struct SkipCtl {
    int level, pos, run;         /* pattern level; steps into the pattern (0 = the drawn one); undrawn steps in a row */
    int down;
    unsigned drawn_us, undrawn_us; /* running mean cost of the two kinds of step (0 = not measured) */
    unsigned late_hits;          /* late steps seen lately: decays, raises the level even when the cost model disagrees */
} SkipCtl;

/* the cost of the step that just ended */
static inline void skipctl_cost(SkipCtl* c, int was_drawn, unsigned us)
{
    unsigned* m = was_drawn ? &c->drawn_us : &c->undrawn_us;
    if (us > 100000u) return;    /* a load or a shader compile: not the scene's cost */
    if (*m && us > *m + *m / 4u + 2000u) us = *m + *m / 4u + 2000u; /* a single spike barely moves the mean */
    *m = *m ? (*m * 7u + us) / 8u : us;
}

/* smallest level whose pattern fits in its refreshes at `pct` percent of them */
static inline int skipctl_fit(const SkipCtl* c, unsigned pct)
{
    const unsigned d = c->drawn_us, u = c->undrawn_us ? c->undrawn_us : d / 2u;
    int l;
    for (l = 0; l < SKIPCTL_MAX_RUN; ++l)
        if (d + (unsigned) l * u <= (unsigned) (l + 1) * SKIPCTL_REFRESH_US * pct / 100u) return l;
    return SKIPCTL_MAX_RUN;
}

/* `behind` = refreshes that have passed beyond the one this step was due on (0 = on time); `forced` = this step must be drawn.
 * Returns 1 when the step is to be left undrawn. */
static inline int skipctl_decide(SkipCtl* c, int behind, int forced)
{
    int skip, want;
    if (behind >= (c->level ? 3 : 1)) c->late_hits += 12;   /* (with a pattern on, a little debt is its normal ripple) */
    else if (c->late_hits) --c->late_hits;
    if (c->late_hits > 64) c->late_hits = 64;

    want = skipctl_fit(c, 102);   /* (a percent or two over is made up by a rare extra undrawn step) */
    if (c->level == 0 && c->late_hits >= SKIPCTL_UP_LATE && c->drawn_us > SKIPCTL_REFRESH_US) want = want ? want : 1; /* just over 60: a steady 30 */
    if (want > c->level && c->late_hits >= SKIPCTL_UP_LATE) { ++c->level; c->late_hits = 0; c->down = 0; c->pos = 0; }
    if (want < c->level && (c->late_hits < 16 || skipctl_fit(c, 95) < c->level)) {
        if (++c->down >= SKIPCTL_DOWN_STEPS) { --c->level; c->down = 0; c->pos = 0; }
    } else c->down = 0;

    if (forced || c->run >= (c->level > 3 ? SKIPCTL_MAX_RUN : 3)) skip = 0;   /* (a spike alone never leaves out more than 3) */
    else if (c->pos != 0 && c->pos <= c->level) skip = 1;
    else skip = behind >= (c->level ? 2 : 1);

    if (skip) {
        ++c->run;
        if (c->pos) c->pos = c->pos >= c->level ? 0 : c->pos + 1;
    } else {
        c->run = 0;
        c->pos = c->level ? 1 : 0;
    }
    return skip;
}

/* ---- even cadence (MP5_PACE_EVEN, default 1; 0 = skipctl_decide above) ------------------------------------------------------------------
 * The picture rate is one of 60, 30, 20 (15 and 12 only where the game's speed needs them) and is HELD: every picture stands for the same
 * number of steps.  What differs from skipctl_decide:
 *   - lateness is judged where a picture is due, not on the undrawn steps after it (their lateness is the pattern's normal ripple);
 *   - what a pattern costs the game thread is a drawn step + n undrawn ones + ONE wait for the front end to finish the picture (the wait falls on
 *     whichever step comes next; counted as part of a step's cost it was lost in the mean, and 20 a second looked possible where it was not);
 *   - the rate goes down on three slips close together (pictures that had to move by a step) that the costs explain;
 *   - it goes up after half a second that was clearly light, else after seconds that fit with margin (four for 60).  A try that failed takes
 *     three times as long before the next one, and the scene (overlay) keeps that and its rate, also for the next visit;
 *   - no more pictures under way than the rate needs: a backlog would only make the buttons act later.
 * Game speed stays first: a step that is due is never held back, and a slip leaves a picture out rather than time. */
#define PACEEVEN_SLIP 14          /* score of a slip; a picture on time takes 1 off: more often than 1 in 15 adds up */
#define PACEEVEN_UP 35            /* three slips close together, and the costs say so too */
#define PACEEVEN_UP_BLIND 85      /* the same evidence for long although the costs just fit */
#define PACEEVEN_LIGHT 30         /* steps, clearly light */
#define PACEEVEN_FIT 150          /* steps that fit, to 30 and below */
#define PACEEVEN_FIT60 240        /* ... to 60 */
#define PACEEVEN_WAIT_MAX 3600    /* steps, after failed tries */
#define PACEEVEN_FAILED 900       /* a rate that did not last this many steps had failed */
#define PACEEVEN_QUIET 40
#define PACEEVEN_SCENES 24
#define PACEEVEN_HITCH_US 45000u  /* one wait this long is a hitch (a shader or texture being made), not what a picture costs: up to three close together say nothing about the rate */
#define PACEEVEN_HITCH_STEPS 60

typedef struct PaceMemo { int id; signed char level, fails; } PaceMemo;   /* id 0: free; fails: tries above `level` that failed */
typedef struct PaceEven {
    SkipCtl c;                    /* level, pos, run and the two step costs WITHOUT waiting; its other fields are not used */
    unsigned wait_us;             /* game thread, per picture: waiting for the front end */
    unsigned wait_sum;
    unsigned cpu_us, gpu_us;      /* per picture: the slowest renderer thread, the GPU (0 = not measured) */
    int score, fit, light;        /* slips; steps that fitted / clearly fitted a higher rate */
    int fails, since, tried;      /* failed tries in this scene; steps since the last change; that change went up */
    int quiet;                    /* steps left in which slips do not count: what a load, a scene start or the old rate left behind is worked off */
    int hitch;                    /* steps until the last hitches are forgotten */
    int scene, turn;
    unsigned changes, slips, queued; /* totals (log); queued: pictures left out because enough were under way */
    PaceMemo memo[PACEEVEN_SCENES];
} PaceEven;

static inline void paceeven_mean(unsigned* m, unsigned us)
{
    if (us > 100000u) return;
    if (*m && us > *m + *m / 4u + 2000u) us = *m + *m / 4u + 2000u;
    *m = *m ? (*m * 7u + us) / 8u : us;
}
/* the renderer's cost of one picture */
static inline void paceeven_stage(PaceEven* p, unsigned cpu_us, unsigned gpu_us)
{
    if (cpu_us) paceeven_mean(&p->cpu_us, cpu_us);
    if (gpu_us) paceeven_mean(&p->gpu_us, gpu_us);
}
/* the step that just ended: its length and how much of that it waited for the renderer */
static inline void paceeven_cost(PaceEven* p, int was_drawn, unsigned us, unsigned wait)
{
    if (us > 100000u) { p->wait_sum = 0; p->quiet = PACEEVEN_QUIET; return; }
    if (wait > us) wait = us;
    if (wait > PACEEVEN_HITCH_US && p->hitch <= 2 * PACEEVEN_HITCH_STEPS) {
        p->hitch += PACEEVEN_HITCH_STEPS;
        p->wait_sum = 0;
        p->quiet = PACEEVEN_QUIET;
        return;
    }
    if (was_drawn) {              /* a new picture: the waits of the one before are complete */
        paceeven_mean(&p->wait_us, p->wait_sum);
        p->wait_sum = 0;
    }
    p->wait_sum += wait;
    if (us > wait) skipctl_cost(&p->c, was_drawn, us - wait);
}
static inline PaceMemo* paceeven_memo(PaceEven* p, int id)
{
    int i;
    PaceMemo* m;
    for (i = 0; i < PACEEVEN_SCENES; ++i) if (p->memo[i].id == id) return &p->memo[i];
    m = &p->memo[p->turn++ % PACEEVEN_SCENES];
    m->id = id; m->level = 0; m->fails = 0;
    return m;
}
/* a new scene: what it held the last time, else 60 */
static inline void paceeven_scene(PaceEven* p, int scene)
{
    const PaceMemo* m;
    const int id = scene + 0x10000;    /* (never 0) */
    if (p->scene) {
        PaceMemo* const old = paceeven_memo(p, p->scene);
        old->level = (signed char) p->c.level;
        old->fails = (signed char) p->fails;
    }
    p->scene = id;
    m = paceeven_memo(p, id);
    p->c = (SkipCtl) { m->level, 0, 0, 0, 0, 0, 0 };
    p->fails = m->fails;
    p->quiet = PACEEVEN_QUIET;
    p->wait_us = p->wait_sum = p->cpu_us = p->gpu_us = 0;
    p->score = p->fit = p->light = p->since = p->tried = 0;
}
/* the game thread's time for one picture's steps */
static inline unsigned paceeven_need(const PaceEven* p, int level)
{
    const unsigned d = p->c.drawn_us, u = p->c.undrawn_us ? p->c.undrawn_us : d * 2u / 3u;
    return d + (unsigned) level * u + p->wait_us;
}
/* does `level` hold, with each cost at most that percentage of the pattern's time? */
static inline int paceeven_fits(const PaceEven* p, int level, unsigned game, unsigned cpu, unsigned gpu)
{
    const unsigned t = (unsigned) (level + 1) * SKIPCTL_REFRESH_US / 100u;
    return paceeven_need(p, level) <= t * game && p->cpu_us <= t * cpu && p->gpu_us <= t * gpu;
}
static inline void paceeven_set(PaceEven* p, int level)
{
    p->tried = level < p->c.level;
    p->c.level = level;
    p->c.pos = 0;
    p->score = p->fit = p->light = p->since = 0;
    p->quiet = PACEEVEN_QUIET;
    ++p->changes;
}
/* pictures that may be under way (from the game's display copy to the panel) when another one is drawn */
static inline int paceeven_ahead(int level) { return level == 0 ? 4 : level == 1 ? 3 : 2; }

/* arguments and result as skipctl_decide; `drain`: pictures wait a whole refresh for the panel (evenshow.h), leave one out at 60;
 * `ahead`: pictures under way (0 = not known) */
static inline int paceeven_decide(PaceEven* p, int behind, int forced, int drain, int ahead)
{
    SkipCtl* const c = &p->c;
    const int due = c->pos == 0;                       /* this step's picture belongs to the pattern */
    int slip = due && !forced && behind >= (c->level ? 2 : 1), queued = 0;
    int skip, l;
    ++p->since;
    if (p->hitch) --p->hitch;

    if (p->quiet && !forced) --p->quiet;
    if (due && !forced) {
        if (!slip && ahead >= paceeven_ahead(c->level)) queued = 1;
        if (!slip && !queued) { if (p->score) --p->score; }
        else if (c->run <= c->level) {                 /* (further on: the same spike) */
            if (slip) ++p->slips;
            if (!p->quiet && (p->score += PACEEVEN_SLIP) > 100) p->score = 100;
        }
    }
    if (p->score >= PACEEVEN_UP && c->level < SKIPCTL_MAX_RUN) {
        for (l = 0; l < SKIPCTL_MAX_RUN && !paceeven_fits(p, l, 100, 102, 102); ++l) {}
        if (l > c->level + 1) l = c->level + 1 > 2 ? c->level + 1 : 2;    /* (no jump below 20: what is measured in a bad moment reads high) */
        if (l <= c->level) l = p->score >= PACEEVEN_UP_BLIND && !paceeven_fits(p, c->level, 85, 90, 90) ? c->level + 1 : c->level;
        if (l > c->level) {
            if (p->tried && p->since < PACEEVEN_FAILED && p->fails < 6) ++p->fails;
            paceeven_set(p, l);
            slip = behind >= 2;
        }
    } else if (c->level) {
        int k, need_fit, need_light = PACEEVEN_LIGHT;
        /* (the renderer threads' cost per picture reads high while undrawn steps share it, so it may stand over; a front end that is too slow shows in the wait) */
        for (l = 0; l < c->level && !paceeven_fits(p, l, l ? 92 : 90, 125, 95); ++l) {}
        need_fit = l ? PACEEVEN_FIT : PACEEVEN_FIT60;
        for (k = 0; k < p->fails; ++k) { need_fit *= 3; need_light *= 3; }
        if (need_fit > PACEEVEN_WAIT_MAX) need_fit = PACEEVEN_WAIT_MAX;
        if (need_light > PACEEVEN_WAIT_MAX) need_light = PACEEVEN_WAIT_MAX;
        if (l < c->level && p->score < PACEEVEN_UP) ++p->fit;
        else p->fit = p->fit > 4 ? p->fit - 4 : 0;
        if (l < c->level && paceeven_fits(p, l, 75, 100, 85)) ++p->light; else p->light = p->light > 4 ? p->light - 4 : 0;
        if (due && l < c->level && (p->fit >= need_fit || p->light >= need_light)) paceeven_set(p, l);
    }

    if (forced || c->run >= (c->level >= 3 ? SKIPCTL_MAX_RUN : 3)) skip = 0;
    else if (c->pos != 0 && c->pos <= c->level) skip = 1;
    else {
        skip = slip || queued || (drain && !c->level && !c->run);
        if (!slip && queued) ++p->queued;
    }
    if (skip) {
        ++c->run;
        if (c->pos) c->pos = c->pos >= c->level ? 0 : c->pos + 1;
    } else {
        c->run = 0;
        c->pos = c->level ? 1 : 0;
    }
    return skip;
}

#endif

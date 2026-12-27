/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Hang watch, the pure part (P5): no kernel calls, so the host test runs the very logic the console runs.
 *  - progress detector: the game thread counts frames / disc reads / shader steps; the watchdog thread asks "did the sum move?" every tick and gets
 *    a one-time event after note_s (a log note), fatal_s (the "no frame for N s" FATAL line) and dump_s (a deliberate crash for a core dump)
 *  - freeze button: L + R + SELECT held for hold_s (3.0) fires once; letting go re-arms it */
#ifndef MP5_VITA_WATCHDOG_CORE_H
#define MP5_VITA_WATCHDOG_CORE_H

#define MP5_WD_EV_NOTE  1u
#define MP5_WD_EV_FATAL 2u
#define MP5_WD_EV_DUMP  4u

typedef struct Mp5WdProgress {
    int init;
    unsigned last;          /* progress counter at the last tick */
    double still_since;     /* when the counter last moved */
    double last_t;          /* time of the last tick */
    unsigned fired;         /* events already given for this quiet stretch */
} Mp5WdProgress;

/* A tick longer than this means the thread (the whole console) was asleep: the quiet stretch starts again. */
#define MP5_WD_SLEEP_GAP_S 5.0

/* thresholds <= 0 are off.  Returns the MP5_WD_EV_* bits that became due now (each at most once per quiet stretch); *still_s = how long it has been quiet. */
static inline unsigned mp5_wd_progress_step(Mp5WdProgress* w, unsigned progress, double now_s, double note_s, double fatal_s, double dump_s, double* still_s)
{
    double still;
    unsigned due = 0;
    if (!w->init || progress != w->last || now_s - w->last_t > MP5_WD_SLEEP_GAP_S) {
        w->init = 1; w->last = progress; w->still_since = now_s; w->fired = 0;
    }
    w->last_t = now_s;
    still = now_s - w->still_since;
    if (still_s) *still_s = still;
    if (note_s > 0.0 && still >= note_s) due |= MP5_WD_EV_NOTE;
    if (fatal_s > 0.0 && still >= fatal_s) due |= MP5_WD_EV_FATAL;
    if (dump_s > 0.0 && still >= dump_s) due |= MP5_WD_EV_DUMP;
    due &= ~w->fired;
    w->fired |= due;
    return due;
}

typedef struct Mp5WdCombo {
    double since;           /* when the combination went down; < 0 = not held */
    int fired;
    int init;
} Mp5WdCombo;

/* held: all of L, R, SELECT down now.  Returns 1 once when it has been held for hold_s without a break. */
static inline int mp5_wd_combo_step(Mp5WdCombo* c, int held, double now_s, double hold_s)
{
    if (!c->init) { c->init = 1; c->since = -1.0; c->fired = 0; }
    if (!held) { c->since = -1.0; c->fired = 0; return 0; }
    if (c->since < 0.0) c->since = now_s;
    if (!c->fired && now_s - c->since >= hold_s) { c->fired = 1; return 1; }
    return 0;
}

#endif

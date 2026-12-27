/* SPDX-License-Identifier: GPL-3.0-or-later */
/* When a finished picture goes on the panel (pure logic, no kernel calls; port/tests/skipctl_test.c drives it).
 *
 * At 30 pictures a second and below, every second (third, ...) step is drawn, but the renderer finishes one picture a little earlier and
 * the next a little later; shown at once they stand 1, 3, 2 ... refreshes although the steps were even.  So each picture carries the
 * refresh its step was due on, and is shown a constant number of refreshes (`lat`) after it.  `lat` is what the renderer really
 * needs: raised after two misses close together (up to EVENSHOW_CAP), lowered when 30 of the last 32 pictures would have been in time with less.  A picture that is
 * late is shown at once.  At 60 nothing is held (the display queue is in step by itself), so no delay is added there.
 *
 * At 60 a queue that was once a refresh behind stays behind: one picture comes and one goes per refresh, and the buttons act 17 ms later than
 * they need to.  evenshow_queued sees it (every picture of the last second had been waiting for the panel) and asks for one picture to be
 * left out.  Asked in vain or needed again soon, it waits twice as long before the next time.
 * All times are hardware refresh counts (sceDisplayGetVcount). */
#ifndef PORT_EVENSHOW_H
#define PORT_EVENSHOW_H

#include <stdint.h>

/* The most a picture is held back to: 4 refreshes after its step at 30, 5 below (the buttons must not feel late).  A renderer that needs longer than that
 * is not smoothed: its pictures are shown at once. */
#define EVENSHOW_CAP(period) ((period) <= 2 ? 4 : 5)
#define EVENSHOW_WINDOW 32
#define EVENSHOW_DRAIN 45

typedef struct EvenShow {
    int have, streak;             /* pictures in a row that were two or more steps apart */
    uint32_t due;                 /* the last picture's */
    int32_t period;
    int lat, miss, n;
    int soft, typical;            /* soft (MP5_PACE_HOLD_SOFT=1): the cap gives way to the need of the middle picture of the last window */
    int waited, drain_need;       /* pictures in a row that waited for the panel; how many it takes */
    unsigned since_drain;
    unsigned char needs[16];      /* how often each need came in this window */
} EvenShow;

static inline void evenshow_window(EvenShow* s)
{
    int i;
    s->n = 0;
    for (i = 0; i < 16; ++i) s->needs[i] = 0;
}

/* A finished picture whose step was due on refresh `due`, at refresh `now`: the refresh to show it on (the earliest is now + 1). */
static inline uint32_t evenshow_at(EvenShow* s, uint32_t due, uint32_t now)
{
    const int32_t period = s->have ? (int32_t) (due - s->due) : 0;
    const int32_t need = (int32_t) (now + 1u - due);
    const int32_t rate = s->period >= 2 && s->period < period ? s->period : period;     /* (one picture left out is not a slower rate) */
    const int cap = s->soft && s->typical > EVENSHOW_CAP(rate) ? s->typical : EVENSHOW_CAP(rate);
    s->have = 1;
    s->due = due;
    s->period = period;
    if (period < 2 || period > 8 || need < 1 || need > 12) {      /* 60, a load, a clock that jumped */
        s->streak = s->lat = s->miss = s->typical = 0;
        evenshow_window(s);
        return now + 1u;
    }
    if (++s->streak < 2) return now + 1u;                          /* one picture left out of a run at 60: no hold */
    if (!s->lat) { s->lat = need; evenshow_window(s); }
    if (s->lat > cap) s->lat = cap;
    ++s->needs[need];
    if (need > s->lat) {
        s->miss += 8;
        if (s->miss >= 12 && s->lat < cap) { s->lat = need < cap ? need : cap; s->miss = 0; evenshow_window(s); }
    } else if (s->miss) --s->miss;
    if (++s->n >= EVENSHOW_WINDOW) {
        int l = 15, over = 0;
        while (l > 1 && over + s->needs[l] <= 2) over += s->needs[l--];
        if (l < s->lat) s->lat = l;
        for (l = 15, over = 0; l > 1 && over + s->needs[l] <= EVENSHOW_WINDOW / 2; --l) over += s->needs[l];
        s->typical = l;
        evenshow_window(s);
    }
    return need > s->lat ? now + 1u : due + (uint32_t) s->lat;
}

/* Every picture: had it been waiting when the panel got free?  1 = leave one picture out (60 only). */
static inline int evenshow_queued(EvenShow* s, int waited)
{
    if (!s->drain_need) s->drain_need = EVENSHOW_DRAIN;
    if (s->since_drain < 100000u) ++s->since_drain;
    if (s->streak || !waited) { s->waited = 0; return 0; }
    if (++s->waited < s->drain_need) return 0;
    s->waited = 0;
    s->drain_need = s->since_drain < 1200u ? s->drain_need * 2 : EVENSHOW_DRAIN;
    if (s->drain_need > 3600) s->drain_need = 3600;
    s->since_drain = 0;
    return 1;
}

#endif

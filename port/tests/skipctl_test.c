/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Part 1: the undrawn-step pacing (port/include/port/skipctl.h) with simulated step costs and the Vita tick clock's rules (vita_pace.c):
 *   cc -O2 -I port/include port/tests/skipctl_test.c -o /tmp/skipctl_test && /tmp/skipctl_test */
#include <stdio.h>
#include <string.h>
#include "port/evenshow.h"
#include "port/skipctl.h"
#include "pace_traces.h"

#define R SKIPCTL_REFRESH_US

/* returns failures.  drawn_us/undrawn_us: step costs; jitter: +-us; spike every n steps of spike_us */
static int run(const char* name, unsigned drawn_us, unsigned undrawn_us, unsigned jitter, int spike_n, unsigned spike_us, int min_speed, double min_fps)
{
    SkipCtl c = { 0 };
    unsigned long long now = 0, due = 0, last = 0;
    unsigned last_work = 0, i, drawn = 0, runlen = 0, maxrun = 0, rnd = 1, bad;
    const unsigned steps = 3600;
    int prev_drawn = 1;
    for (i = 0; i < steps; i++) {
        unsigned long long next = due + R;
        int skip, behind;
        unsigned cost, pre;
        if (now > next + 6ull * R) next = (now - last > 6ull * R) ? now : now - 6ull * R;
        if (now < next) now = next;
        due = next; last = now;
        rnd = rnd * 1103515245u + 12345u;
        pre = 2000;                                              /* logic before the choice */
        behind = (int) ((now + pre - due) / R);
        skipctl_cost(&c, prev_drawn, last_work);
        skip = skipctl_decide(&c, behind, 0);
        cost = skip ? undrawn_us : drawn_us;
        if (jitter) cost += (rnd >> 16) % (2 * jitter) - jitter;
        if (spike_n && i % (unsigned) spike_n == (unsigned) spike_n - 1) cost += spike_us;
        now += cost;
        last_work = cost;
        prev_drawn = !skip;
        if (skip) { if (++runlen > maxrun) maxrun = runlen; }
        else { runlen = 0; ++drawn; }
    }
    {
        const double secs = now / 1e6, speed = 100.0 * steps * R / (double) now, fps = drawn / secs;
        bad = speed < min_speed - 0.5 || fps < min_fps - 0.3 || maxrun > SKIPCTL_MAX_RUN;
        printf("%-22s speed %5.1f%%  pictures %4.1f/s  max undrawn run %u  level %d  %s\n", name, speed, fps, maxrun, c.level, bad ? "FAIL" : "ok");
    }
    return (int) bad;
}

/* ---- Part 2: old (skipctl_decide, pictures shown when ready) against even (paceeven_decide + evenshow_at), step by step through the whole way to the
 * panel: game thread (tick clock of vita_pace.c) -> front end -> back end -> GPU -> display queue -> refresh.  Every step waits, before its draw
 * code, for the front end to finish the last picture (Hu3DSettle), unless SETTLE is 0 for undrawn ones.
 * Costs: fixed ones, or a console log's, one row a second (pace_traces.h).  Simulated, not measured. */
#ifndef PACE_ADAPTED              /* (an older controller can be put in through -include, to hold the simulation against its console log) */
#define PE_COST(p, drawn, work, wait) paceeven_cost(p, drawn, work, wait)
#define PE_DECIDE(p, behind, forced, drain, ahead) paceeven_decide(p, behind, forced, drain, ahead)
#define PE_SCENE(p, n) paceeven_scene(p, n)
#define PE_SOFT(s, v) ((s)->soft = (v))
#endif
typedef struct Cost { unsigned drawn, undrawn, cpu, gpu, be; unsigned spike; int scene; } Cost;
typedef struct Result { double speed, rate, even, lat, press; int changes; } Result;
static unsigned s_rnd, s_seed = 7;
static int s_verbose, s_soft, s_settle = 1;
static unsigned jit(unsigned us, unsigned pct)
{
    s_rnd = s_rnd * 1103515245u + 12345u;
    return us - us * pct / 100u + (unsigned) ((unsigned long long) us * 2u * pct * ((s_rnd >> 16) & 1023u) / 102400u);
}
#define MAXU(a, b) ((a) > (b) ? (a) : (b))

static Result sim(int even, const Cost* cost, int secs, unsigned pct, int verbose)
{
    static PaceEven e;
    SkipCtl o = { 0 };
    EvenShow show;
    unsigned long long now = 0, due = 0, last = 0, fe = 0, be = 0, qbe = 0, gpu = 0, gq = 0, lat_sum = 0, press_sum = 0, flip = 0, flips[8] = { 0 };
    unsigned last_work = 0, last_wait = 0, steps = 0, shown = 0, judged = 0, same = 0, sec_hist[8] = { 0 }, sec_n = 0;
    Result r = { 0 };
    int prev_drawn = 1, i, k, last_level = 0, drain = 0, need30 = 0, scene = 1;
    memset(&show, 0, sizeof show);
    memset(&e, 0, sizeof e);
    PE_SOFT(&show, s_soft);
    s_rnd = s_seed;
    for (i = 0; i < secs; ++i) {
        const Cost* const c = &cost[i];
        const int spike_at = c->spike ? 31 : -1;
        double lat0 = (double) lat_sum;
        const unsigned shown0 = shown;
        if (c->scene || !i) { PE_SCENE(&e, scene++); need30 = i ? 30 : 0; }
        for (k = 0; k < 60; ++k, ++steps) {
            const unsigned long long next = due + R;
            int skip, behind, forced = need30 > 0;
            unsigned w, wait = 0;
            const unsigned pre = c->undrawn / 2u;
            unsigned long long at0;
            if (need30) --need30;
            if (now > next + 6ull * R) due = (now - last > 6ull * R) ? now / R * R : (now / R - 6ull) * R; else due = next;
            if (now < due) now = due;
            last = now;
            at0 = now + pre;
            behind = (int) (at0 / R - due / R);
            if (even) {
                int ahead = 0, q;
                for (q = 0; q < 8; ++q) if (flips[q] > at0) ++ahead;
                PE_COST(&e, prev_drawn, last_work, last_wait);
                skip = PE_DECIDE(&e, behind, forced, drain, ahead);
                drain = 0;
                if (!skip) paceeven_stage(&e, jit(c->cpu, pct), jit(c->gpu, pct));
                if (e.c.level != last_level) { if (verbose) printf("      %3d.%02d s: %d a second\n", i, k, 60 / (e.c.level + 1)); last_level = e.c.level; }
            } else {
                skipctl_cost(&o, prev_drawn, last_work);
                skip = skipctl_decide(&o, behind, forced);
                if (o.level != last_level) { ++r.changes; last_level = o.level; }
            }
            if (fe > at0 && (s_settle || !skip)) wait = (unsigned) (fe - at0);
            w = jit(skip ? c->undrawn : c->drawn, pct);
            if (k == spike_at) w = MAXU(w, c->spike);
            w += wait;
            if (!skip) {
                unsigned long long t = at0 + wait, bs, gs, rdy, vc, at, was = fe;
                const unsigned g0 = jit(c->gpu, pct);
                if (was > t) t = was;
                if (qbe > t) t = qbe;                      /* the back end is a picture behind: no free command buffer */
                fe = MAXU(t + jit(c->cpu, pct), now + w);    /* the front end cannot finish before the game has */
                bs = MAXU(be, fe);
                if (bs < gq) bs = gq;                      /* at most two pictures are with the GPU */
                gq = gpu;
                qbe = be;
                gs = MAXU(gpu, bs + 2000u);                  /* the GPU starts on the first scenes while the back end sends the rest */
                be = bs + jit(c->be, pct);
                if (gs < flips[(shown + 6u) & 7u]) gs = flips[(shown + 6u) & 7u];   /* three buffers: the one it draws into left the panel with the flip before last */
                gpu = MAXU(gs + g0, be + g0 / 2u);
                rdy = MAXU(gpu, flip);                       /* the display thread is still showing the last one */
                vc = rdy / R;
                if (even && evenshow_queued(&show, gpu < flip)) drain = 1;
                at = even ? evenshow_at(&show, (uint32_t) (due / R), (uint32_t) vc) : vc + 1u;
                if (shown) {
                    unsigned g = (unsigned) (at - flip / R);
                    ++sec_hist[g > 7 ? 7 : g]; ++sec_n;
                }
                flip = at * R;
                flips[shown & 7u] = flip;
                lat_sum += flip - due;
                press_sum += flip - now;
                ++shown;
            }
            now += w;
            last_work = w;
            last_wait = wait;
            prev_drawn = !skip;
        }
        if (sec_n >= 5) {                                 /* cadence quality of the second: share of pictures with the commonest gap */
            unsigned best = 0; int g;
            for (g = 0; g < 8; ++g) if (sec_hist[g] > best) best = sec_hist[g];
            judged += sec_n; same += best;
            if (verbose > 1) printf("      %3d s: %2u shown, even %3u%%, step to panel %.1f\n", i, sec_n, best * 100u / sec_n, shown > shown0 ? ((double) lat_sum - lat0) / R / (shown - shown0) : 0.0);
        }
        memset(sec_hist, 0, sizeof sec_hist); sec_n = 0;
    }
    if (even) r.changes = (int) e.changes;
    r.speed = 100.0 * steps * R / (double) MAXU(due, steps * (unsigned long long) R);   /* steps against refreshes given up for good (what is still owed is made up) */
    r.rate = shown / (now / 1e6);
    r.even = judged ? 100.0 * same / judged : 0;
    r.lat = lat_sum / 1000.0 / shown;
    r.press = press_sum / 1000.0 / shown;
    return r;
}

/* min_even: % of pictures with their second's commonest gap; max_lat: step to panel, ms (0: anything) */
static int compare(const char* name, const char* console, const Cost* c, int secs, unsigned pct, double min_rate, double min_even, double max_lat)
{
    const Result a = sim(0, c, secs, pct, 0), b = sim(1, c, secs, pct, s_verbose);
    const int bad = b.speed < a.speed - 0.5 || b.even < min_even || b.rate < min_rate || (max_lat > 0 && b.lat > max_lat);
    printf("%-24s old: speed %5.1f%% %4.1f/s even %5.1f%% delay %5.1f ms | even: speed %5.1f%% %4.1f/s even %5.1f%% delay %5.1f, from the pad %5.1f ms, %2d changes%s  %s\n", name,
           a.speed, a.rate, a.even, a.lat, b.speed, b.rate, b.even, b.lat, b.press, b.changes, console, bad ? "FAIL" : "ok");
    return bad;
}
static int fixed(const char* name, unsigned d, unsigned u, unsigned cpu, unsigned gpu, unsigned pct, unsigned spike, double min_rate, double min_even, double max_lat)
{
    Cost c[60];
    int i;
    for (i = 0; i < 60; ++i) c[i] = (Cost) { d, u, cpu, gpu, cpu / 2u, i % 4 == 2 ? spike : 0u, 0 };
    return compare(name, "", c, 60, pct, min_rate, min_even, max_lat);
}
static int trace(int t, int from, int to, double min_even)
{
    static Cost c[256];
    char name[40], console[90];
    int i, n = 0, shown = 0, even = 0, delay = 0;
    for (i = from; i < to && i < kTraces[t].n && n < 256; ++i) {
        const PaceRow* p = &kTraces[t].row[i];
        c[n++] = (Cost) { p->drawn, p->undrawn, MAXU(p->fe, p->fin), p->gpu, p->be, p->spike, p->scene };
        shown += p->was_shown; even += p->was_even; delay += p->was_delay;
    }
    snprintf(name, sizeof name, "log %s %d-%d s", kTraces[t].name, from, from + n);
    snprintf(console, sizeof console, "  [console: %.1f/s even %d%% delay %.0f ms]", (double) shown / n, even / n, delay * 1.6683 / n);
    return compare(name, console, c, n, 8, 0, min_even, 0);
}

/* a light scene in which shaders are made: two long waits for the renderer and middling ones round them (m518 at its end, console log).  The rate must stay 60. */
static int burst(void)
{
    static const unsigned waits[] = { 54000, 16000, 14000, 0, 72000, 15000, 12000, 9000 };
    static PaceEven p;
    unsigned long long now = 0, due = 0;
    unsigned i, work = 0, waited = 0, low = 0;
    int drawn = 1;
    paceeven_scene(&p, 1);
    for (i = 0; i < 900; ++i) {
        const unsigned long long next = due + R;
        const unsigned w = i >= 400 && i < 408 ? waits[i - 400] : 0;
        int skip;
        if (now > next + 6ull * R) due = now - 6ull * R; else due = next;
        if (now < due) now = due;
        paceeven_cost(&p, drawn, work, waited);
        paceeven_stage(&p, 9000, 8000);
        skip = paceeven_decide(&p, (int) ((now + 2000 - due) / R), 0, 0, 0);
        waited = skip ? 0 : w;
        work = (skip ? 4500 : 10800) + waited;
        now += work;
        drawn = !skip;
        if (p.c.level) ++low;
    }
    printf("shaders made in a light scene: %u steps below 60  %s\n", low, low ? "FAIL" : "ok");
    return low != 0;
}

int main(int argc, char** argv)
{
    int f = 0, t;
    for (t = 1; t < argc; ++t) {
        if (argv[t][0] == 'v') ++s_verbose;
        if (argv[t][0] == 's') s_soft = 1;
        if (argv[t][0] == 'n') s_settle = 0;
        if (argv[t][0] >= '0' && argv[t][0] <= '9') { s_seed = 0; for (int k = 0; argv[t][k]; ++k) s_seed = s_seed * 10u + (unsigned) (argv[t][k] - '0'); }
    }
    f += burst();
    f += run("fits 60", 12000, 6000, 2000, 0, 0, 100, 59.0);
    f += run("just over 60", 17500, 8000, 500, 0, 0, 100, 29.5);
    f += run("board (27/12 ms)", 27000, 12000, 2000, 0, 0, 99, 17.5);
    f += run("board (31/10 ms)", 31000, 10000, 3000, 0, 0, 98, 17.5);
    f += run("mg78 (55/18 ms)", 55000, 18000, 3000, 0, 0, 65, 7.5);
    f += run("mg11 (48/9 ms)", 48000, 9000, 2000, 0, 0, 98, 11.5);
    f += run("hopeless (90/40 ms)", 90000, 40000, 3000, 0, 0, 33, 4.0);
    f += run("60 with 40 ms spikes", 12000, 6000, 1000, 120, 40000, 100, 57.0);
    f += run("2 s loads", 12000, 6000, 1000, 600, 2000000, 40, 20.0);
    printf("\n");
    f += fixed("light", 9000, 5000, 9000, 9000, 10, 0, 59.5, 99, 55);
    f += fixed("light, 40 ms spikes", 9000, 5000, 9000, 9000, 10, 40000, 59, 97, 60);
    f += fixed("just fits 60", 12500, 5500, 13000, 14000, 6, 0, 58, 97, 70);
    f += fixed("GPU 18 ms", 12000, 6000, 10000, 18000, 6, 0, 29, 97, 70);
    f += fixed("30 with room", 15000, 6000, 20000, 14000, 10, 0, 29.5, 98, 75);
    f += fixed("30, unsteady renderer", 15000, 6000, 20000, 14000, 25, 0, 29.5, 95, 75);
    f += fixed("30 with room, spikes", 15000, 6000, 20000, 14000, 10, 60000, 29, 94, 80);
    f += fixed("20", 20000, 6000, 33000, 22000, 8, 0, 19.5, 93, 100);
    f += fixed("15 (mg78's costs)", 21000, 5500, 43000, 24000, 6, 0, 14.5, 85, 130);
    {   /* heavy, light, heavy ... in one scene */
        Cost c[60];
        int i;
        for (i = 0; i < 60; ++i) c[i] = i / 10 % 2 ? (Cost) { 8000, 4000, 8000, 9000, 4000, 0, 0 } : (Cost) { 16000, 6000, 22000, 18000, 9000, 0, 0 };
        f += compare("heavy / light, 10 s each", "", c, 60, 8, 34, 94, 0);
        for (i = 0; i < 60; ++i) c[i].scene = i % 10 == 0;
        f += compare("the same, as scenes", "", c, 60, 8, 40, 94, 0);
    }
    for (t = 0; t < (int) (sizeof kTraces / sizeof kTraces[0]); ++t) {
        f += trace(t, 0, 999, 0);
        f += trace(t, kTraces[t].n - 24, 999, 0);          /* the game itself, without the way there */
    }
    printf("%s\n", f ? "FAIL" : "all ok");
    return f != 0;
}

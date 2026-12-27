/* SPDX-License-Identifier: GPL-3.0-or-later
 * MP5_PROF implementation (see include/port/prof.h). TARGET_PC test/host builds only; an empty file in MELEE_VITA_RELEASE.
 * Output (once per second of wall time, from PortProfFrameEnd):
 *   [prof] ovl=N f=F fps=X frame=Y.YYYms | pre logic gamemes 3d motion draw post hook shadow spr wipe fonts audio gxsub (ms per frame, exclusive) other sum=
 *          | procs: top-N "fn=0xADDR[+sym] ms/frame calls/frame max-ms" | pace=ms
 *   [prof] layers ovl=N L0=ms(models) ... per draw layer, inclusive, summed over cameras
 *   [prof] anchor ... once at the start: the address of PortProfInit, so an offline tool can turn "fn=0x..." into a symbol with the ELF (PIE / Vita load offset)
 */
#if defined(TARGET_PC) && !defined(MELEE_VITA_RELEASE)
#ifndef __vita__
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#endif
#include "port/prof.h"
#include "port/perfwait.h"
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#define PROF_TICKS_PER_US 1ull
static inline uint64_t prof_now(void) { return sceKernelGetProcessTimeWide(); }
/* The console drops stdout (only stderr is redirected to log.txt, vita_main.c), so the lines go to the log itself. */
void melee_vita_log_info(const char *format, ...);
#define prof_out(s) melee_vita_log_info("%s", (s))
void port_perf_threads(char *out, unsigned cap, unsigned steps) __attribute__((weak));   /* vita_sampler.cpp */
#else
#include <time.h>
#define prof_out(s) do { puts(s); fflush(stdout); } while (0)
#define PROF_TICKS_PER_US 1000ull
static inline uint64_t prof_now(void) { struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts); return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec; }
#endif

#define MAXFN 192
#define MAXPROC 256
#define MAXDEPTH 16
#define NLAYER 8
#define TOPN_DEFAULT 6

int g_mp5_prof_on;
volatile unsigned g_mp5_prof_phase;

typedef struct { void *fn; uint64_t ticks, max; uint32_t calls; } FnAcc;
typedef struct { void *proc; void *fn; } ProcFn;

static uint64_t s_acc[PROF_N];        /* this second, exclusive ticks per phase */
static uint64_t s_pacetk;
static int s_stack[MAXDEPTH]; static uint64_t s_start[MAXDEPTH]; static int s_sp, s_overflow;
static FnAcc s_fn[MAXFN]; static int s_nfn;
static ProcFn s_pf[MAXPROC];
static uint64_t s_lay[NLAYER], s_layStart[NLAYER]; static uint32_t s_layCalls[NLAYER], s_layModels[NLAYER];
static int s_layCur = -1;
static uint64_t s_frameTicks, s_frameStart, s_lastPrint, s_secFrames, s_totFrames, s_frameMax;
static int s_topn = TOPN_DEFAULT;
static int s_inframe;
static int s_ovl = -1;
static int s_print;                    /* [prof] lines on (MP5_PROF); off when only the sampler wanted the phase word */
static int s_perf;                     /* [perf] lines on (MP5_PERF): the short per-step summary with blocked time by cause */


static const char *s_names[PROF_N] = { "frame", "pre", "logic", "gamemes", "3d", "motion", "draw", "post", "hook", "shadow", "spr", "wipe", "fonts", "audio", "gxsub", "pace" };

void PortProfInit(void)
{
    const char *e = MP5_TEST_ENV("MP5_PROF");
    const char *sm = MP5_TEST_ENV("MP5_SAMPLER");   /* the Vita sampler reads the phase word: switch the phases on, keep the lines off unless MP5_PROF */
    const char *pf = MP5_TEST_ENV("MP5_PERF");
    const char *n;
    s_print = e && *e && *e != '0';
    s_perf = pf && *pf && *pf != '0';
    if (!s_print && !s_perf && !(sm && *sm == '1')) return;
    n = MP5_TEST_ENV("MP5_PROF_TOP");
    if (n && atoi(n) > 0) s_topn = atoi(n) > 32 ? 32 : atoi(n);
    g_mp5_prof_on = 1;
    g_port_perf_on = s_perf;
    if (s_print) {
        char line[128];
        snprintf(line, sizeof line, "[prof] on: anchor PortProfInit=%p ticks_per_us=%llu top=%d", (void *)&PortProfInit, (unsigned long long)PROF_TICKS_PER_US, s_topn);
        prof_out(line);
    }
    s_lastPrint = prof_now();
}

void PortProfBegin(int phase)
{
    uint64_t t;
    if (phase < 0 || phase >= PROF_N) return;
    if (s_sp >= MAXDEPTH) { ++s_overflow; return; }
    t = prof_now();
    if (s_sp > 0) s_acc[s_stack[s_sp - 1]] += t - s_start[s_sp - 1];
    s_stack[s_sp] = phase; s_start[s_sp] = t; ++s_sp;
    g_mp5_prof_phase = (unsigned)phase + 1;
}

void PortProfEnd(int phase)
{
    uint64_t t;
    if (phase < 0 || phase >= PROF_N) return;
    if (s_overflow > 0) { --s_overflow; return; }
    if (s_sp <= 0) return;
    t = prof_now();
    --s_sp;
    s_acc[s_stack[s_sp]] += t - s_start[s_sp];
    if (s_sp > 0) { s_start[s_sp - 1] = t; g_mp5_prof_phase = (unsigned)s_stack[s_sp - 1] + 1; }
    else g_mp5_prof_phase = 0;
}

void PortProfLayerBegin(int layer)
{
    if (layer < 0 || layer >= NLAYER) return;
    s_layStart[layer] = prof_now();
    s_layCur = layer;
}
void PortProfLayerEnd(int layer)
{
    if (layer < 0 || layer >= NLAYER) return;
    s_lay[layer] += prof_now() - s_layStart[layer];
    ++s_layCalls[layer];
    s_layCur = -1;
}
void PortProfModelDrawn(void) { if (s_layCur >= 0) ++s_layModels[s_layCur]; }

void PortProfProcCreate(void *process, void (*func)(void))
{
    unsigned h = (unsigned)(((uintptr_t)process >> 4) * 2654435761u) % MAXPROC;
    int i;
    if (!g_mp5_prof_on) return;
    for (i = 0; i < MAXPROC; ++i, h = (h + 1) % MAXPROC)
        if (!s_pf[h].proc || s_pf[h].proc == process) { s_pf[h].proc = process; s_pf[h].fn = (void *)func; return; }
}

static void *proc_fn(void *process)
{
    unsigned h = (unsigned)(((uintptr_t)process >> 4) * 2654435761u) % MAXPROC;
    int i;
    for (i = 0; i < MAXPROC; ++i, h = (h + 1) % MAXPROC) {
        if (s_pf[h].proc == process) return s_pf[h].fn;
        if (!s_pf[h].proc) break;
    }
    return NULL;
}

unsigned long long PortProfProcBegin(void *process) { (void)process; return prof_now(); }

void PortProfProcEnd(void *process, unsigned long long t0)
{
    uint64_t d = prof_now() - t0;
    void *fn = proc_fn(process);
    int i;
    for (i = 0; i < s_nfn; ++i) if (s_fn[i].fn == fn) break;
    if (i == s_nfn) {
        if (s_nfn >= MAXFN) i = MAXFN - 1;     /* table full: the rest folds into the last entry */
        else { s_fn[i].fn = fn; s_fn[i].ticks = 0; s_fn[i].calls = 0; s_fn[i].max = 0; ++s_nfn; }
    }
    s_fn[i].ticks += d; ++s_fn[i].calls;
    if (d > s_fn[i].max) s_fn[i].max = d;
}

void PortProfFrameBegin(int ovl)
{
    s_ovl = ovl;
    if (!g_mp5_prof_on) return;
    s_sp = 0;
    s_overflow = 0;
    s_frameStart = prof_now();
    PortProfBegin(PROF_FRAME);
    s_inframe = 1;
}

static const char *sym_of(void *fn, char *buf, size_t cap)
{
    buf[0] = 0;
#ifdef PROF_HAVE_DLADDR
    { Dl_info di; if (fn && dladdr(fn, &di) && di.dli_sname) snprintf(buf, cap, "+%s", di.dli_sname); }
#else
    (void)fn; (void)cap;
#endif
    return buf;
}

static double ms(uint64_t ticks, uint32_t frames) { return frames ? (double)ticks / (double)PROF_TICKS_PER_US / 1000.0 / (double)frames : 0.0; }

static void print_second(uint64_t now)
{
    uint32_t F = (uint32_t)s_secFrames;
    uint64_t sum = 0;
    int i, k;
    double wall = (double)(now - s_lastPrint) / (double)PROF_TICKS_PER_US / 1e6;
    char line[1400]; int n;
    char sb[96];
    uint64_t pace = s_acc[PROF_PACE];
    if (!F) return;
    for (i = 1; i < PROF_N; ++i) if (i != PROF_PACE) sum += s_acc[i];   /* PROF_FRAME's own residual is "other" */
    n = snprintf(line, sizeof line, "[prof] ovl=%d f=%u fps=%.1f frame=%.3fms max=%.2fms |", s_ovl, F, wall > 0 ? F / wall : 0.0, ms(s_frameTicks, F), ms(s_frameMax, 1));
    if (n < 0) n = 0; else if (n >= (int)sizeof line) n = (int)sizeof line - 1;
    for (i = 1; i < PROF_N; ++i) {
        if (i == PROF_PACE || n + 1 >= (int)sizeof line) continue;
        int w = snprintf(line + n, sizeof line - (size_t)n, " %s=%.3f", s_names[i], ms(s_acc[i], F));
        if (w > 0) n += w < (int)sizeof line - n ? w : (int)sizeof line - n - 1;
    }
    if (n + 1 < (int)sizeof line) {
        int w = snprintf(line + n, sizeof line - (size_t)n, " other=%.3f sum=%.3f (%.1f%%) wall=%.1f%% | procs:", ms(s_acc[PROF_FRAME], F), ms(sum + s_acc[PROF_FRAME], F),
                         s_frameTicks ? 100.0 * (double)(sum + s_acc[PROF_FRAME]) / (double)s_frameTicks : 0.0,
                         wall > 0 ? 100.0 * ((double)(s_frameTicks + pace) / (double)PROF_TICKS_PER_US / 1e6) / wall : 0.0);
        if (w > 0) n += w < (int)sizeof line - n ? w : (int)sizeof line - n - 1;
    }
    /* top-N processes by time */
    for (k = 0; k < s_topn; ++k) {
        int best = -1;
        for (i = 0; i < s_nfn; ++i) if (s_fn[i].ticks && (best < 0 || s_fn[i].ticks > s_fn[best].ticks)) best = i;
        if (best < 0 || n > (int)sizeof line - 200) break;
        int w = snprintf(line + n, sizeof line - (size_t)n, " %p%s=%.3f/%.1fx/max%.2f", s_fn[best].fn, sym_of(s_fn[best].fn, sb, sizeof sb), ms(s_fn[best].ticks, F),
                         (double)s_fn[best].calls / F, ms(s_fn[best].max, 1));
        if (w > 0) n += w < (int)sizeof line - n ? w : (int)sizeof line - n - 1;
        s_fn[best].ticks = 0;   /* taken */
    }
    if (n + 1 < (int)sizeof line) snprintf(line + n, sizeof line - (size_t)n, " | pace=%.3f", ms(pace, F));
#ifdef __vita__
    {   /* the Vita log cuts a line at 512 bytes: print in pieces */
        size_t at = 0, len = strlen(line);
        while (at < len) {
            size_t take = len - at > 480 ? 480 : len - at;
            if (at + take < len) { size_t k = take; while (k > 200 && line[at + k] != ' ') --k; take = k; }
            melee_vita_log_info("%s%.*s", at ? "[prof]+" : "", (int)take, line + at);
            at += take;
        }
    }
#else
    prof_out(line);
#endif
    n = snprintf(line, sizeof line, "[prof] layers ovl=%d (ms/frame, models/frame):", s_ovl);
    if (n < 0) n = 0; else if (n >= (int)sizeof line) n = (int)sizeof line - 1;
    for (i = 0; i < NLAYER; ++i) {
        if (s_layCalls[i] && n + 1 < (int)sizeof line) {
            int w = snprintf(line + n, sizeof line - (size_t)n, " L%d=%.3f/%.1f", i, ms(s_lay[i], F), (double)s_layModels[i] / F);
            if (w > 0) n += w < (int)sizeof line - n ? w : (int)sizeof line - n - 1;
        }
    }
    prof_out(line);
}

/* "[perf]": once per second, ms per logic step.  Line 1: the game thread's phases (wall time, waits included) and its blocked time by cause and by phase.
 * Line 2: CPU per thread and what the vgx threads waited for (Vita). */
static void print_perf(uint64_t now)
{
    static uint32_t prev[PW_GAME_N], prevPh[32];
    uint32_t F = (uint32_t)s_secFrames, w[PW_GAME_N], ph[32];
    double k, logic, motion, draw, gxsub, audio, other, wall, blk = 0, bl, bm, bd, bg;
    char line[480];
    int i;
    if (!F) return;
    k = 1.0 / (1000.0 * F);
    for (i = 0; i < PW_GAME_N; ++i) { uint32_t v = __atomic_load_n(&g_port_perf_us[i], __ATOMIC_RELAXED); w[i] = v - prev[i]; prev[i] = v; blk += w[i] * k; }
    for (i = 0; i < 32; ++i) { uint32_t v = __atomic_load_n(&g_port_perf_phase_us[i], __ATOMIC_RELAXED); ph[i] = v - prevPh[i]; prevPh[i] = v; }
    logic = ms(s_acc[PROF_LOGIC] + s_acc[PROF_GAMEMES], F);
    motion = ms(s_acc[PROF_MOTION], F);
    draw = ms(s_acc[PROF_EXEC3D] + s_acc[PROF_DRAW] + s_acc[PROF_POST] + s_acc[PROF_HOOK] + s_acc[PROF_SHADOW] + s_acc[PROF_SPR] + s_acc[PROF_WIPE] + s_acc[PROF_FONTS], F);
    gxsub = ms(s_acc[PROF_GXSUB], F);
    audio = ms(s_acc[PROF_AUDIO], F);
    other = ms(s_acc[PROF_FRAME] + s_acc[PROF_PRE], F);
    wall = (double)(now - s_lastPrint) / (double)PROF_TICKS_PER_US / 1000.0 / F;
    bl = (ph[PROF_LOGIC + 1] + ph[PROF_GAMEMES + 1]) * k;
    bm = ph[PROF_MOTION + 1] * k;
    bg = ph[PROF_GXSUB + 1] * k;
    bd = (ph[PROF_EXEC3D + 1] + ph[PROF_DRAW + 1] + ph[PROF_POST + 1] + ph[PROF_HOOK + 1] + ph[PROF_SHADOW + 1] + ph[PROF_SPR + 1] + ph[PROF_WIPE + 1] + ph[PROF_FONTS + 1]) * k;
    snprintf(line, sizeof line,
             "[perf] ovl=%d steps=%u wall=%.1f | logic=%.2f motion=%.2f draw=%.2f gxsub=%.2f audio=%.2f other=%.2f pace=%.2f | blocked=%.2f seg=%.2f drawdone=%.2f feidle=%.2f cpucopy=%.2f audiojoin=%.2f"
             " | blocked-in logic=%.2f motion=%.2f draw=%.2f gxsub=%.2f",
             s_ovl, F, wall, logic, motion, draw, gxsub, audio, other, ms(s_acc[PROF_PACE], F), blk, w[PW_SEG] * k, w[PW_DRAWDONE] * k, w[PW_FEIDLE] * k, w[PW_CPUCOPY] * k,
             w[PW_AUDIO] * k, bl, bm, bd, bg);
    prof_out(line);
#ifdef __vita__
    if (port_perf_threads) {
        char th[400];
        port_perf_threads(th, sizeof th, F);
        snprintf(line, sizeof line, "[perf] threads:%s", th);
        prof_out(line);
    }
#endif
}

int PortProfOvl(void) { return s_ovl; }

void PortProfFrameEnd(void)
{
    uint64_t now;
    if (!s_inframe) return;
    s_overflow = 0;
    while (s_sp > 0) PortProfEnd(0);        /* closes PROF_FRAME (and anything left open) */
    now = prof_now();
    s_inframe = 0;
    { uint64_t d = now - s_frameStart; s_frameTicks += d; if (d > s_frameMax) s_frameMax = d; }
    ++s_secFrames; ++s_totFrames;
    if (now - s_lastPrint >= 1000000ull * PROF_TICKS_PER_US) {
        if (s_perf) print_perf(now);      /* (before print_second, which consumes the process table only) */
        if (s_print) print_second(now);
        memset(s_acc, 0, sizeof s_acc);
        for (int i = 0; i < s_nfn; ++i) { s_fn[i].ticks = 0; s_fn[i].calls = 0; s_fn[i].max = 0; }
        memset(s_lay, 0, sizeof s_lay); memset(s_layCalls, 0, sizeof s_layCalls); memset(s_layModels, 0, sizeof s_layModels);
        s_frameTicks = s_frameMax = 0; s_secFrames = 0; s_lastPrint = now;
    }
}
#endif

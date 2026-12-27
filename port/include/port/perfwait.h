/* SPDX-License-Identifier: GPL-3.0-or-later
 * MP5_PERF: how long each pipeline thread is blocked, by cause. Header only: the counters are weak definitions, so that gx_glue.cpp and port_audio.c can add to
 * them without a new link dependency (their host tests link without port/runtime). Read by port/vita/src/vita_sampler.cpp (the "[perf]" lines).
 * Off (g_port_perf_on = 0) a wait site costs one load and one branch. Only the wait path is timed: a site that does not have to wait reads no clock.
 * Counters are microseconds, monotonic, 32 bit (the reader takes unsigned differences). */
#ifndef MP5_PORT_PERFWAIT_H
#define MP5_PORT_PERFWAIT_H

#if (defined(__vita__) || defined(TARGET_PC)) && !defined(MELEE_VITA_RELEASE)
#include <stdint.h>
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#else
#include <time.h>
#endif

enum {
    /* game thread */
    PW_SEG = 0,   /* FIFO segment or chunk ring still held by the front end (back-pressure) */
    PW_DRAWDONE,  /* GXWaitDrawDone: the front end has not parsed up to the token */
    PW_FEIDLE,    /* waits for the front end to run dry (free of a big GX-read block, pacing) */
    PW_CPUCOPY,   /* EFB copy that the CPU reads */
    PW_AUDIO,     /* port_audio_frame_join */
    PW_GAME_N,
    /* vgx threads */
    PW_FE_IN = PW_GAME_N, /* front end: no FIFO input */
    PW_FE_BUF,            /* front end: every command buffer is with the back end */
    PW_BE_IN,             /* back end: no picture to draw */
    PW_N
};

#ifdef __cplusplus
extern "C" {
#endif
__attribute__((weak)) int g_port_perf_on;
__attribute__((weak)) uint32_t g_port_perf_us[PW_N];
__attribute__((weak)) uint32_t g_port_perf_phase_us[32];   /* game-thread waits again, split by the frame phase they happened in (port/prof_phase.h + 1) */
extern volatile unsigned g_mp5_prof_phase __attribute__((weak));
#ifdef __cplusplus
}
#endif

static inline uint64_t port_perf_clock(void)
{
#ifdef __vita__
    return sceKernelGetProcessTimeWide();
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)ts.tv_nsec / 1000u;
#endif
}
/* 0 = off */
static inline uint64_t port_perf_begin(void) { return __builtin_expect(g_port_perf_on != 0, 0) ? port_perf_clock() : 0; }
static inline void port_perf_end(int cause, uint64_t t0)
{
    uint32_t d;
    if (__builtin_expect(t0 == 0, 1)) return;
    d = (uint32_t)(port_perf_clock() - t0);
    __atomic_fetch_add(&g_port_perf_us[cause], d, __ATOMIC_RELAXED);
    if (cause < PW_GAME_N) {
        const unsigned ph = &g_mp5_prof_phase ? g_mp5_prof_phase : 0u;
        __atomic_fetch_add(&g_port_perf_phase_us[ph & 31u], d, __ATOMIC_RELAXED);
    }
}
#else
#define port_perf_begin() 0
#define port_perf_end(cause, t0) ((void)(t0))
#endif
#endif

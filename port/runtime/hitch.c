/* Step time and its parts, for the "[hitch]" lines (see hitch.h).  The parts are inclusive: a model made during a sound load counts in both.
 * "cpu" is the game thread's own processor time: wall far above cpu means the thread was blocked (card, renderer, lock), not computing. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin.h>
#include "host.h"
#include "hitch.h"
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
extern int melee_cfg_int(const char *key, int fallback) __attribute__((weak));
#else
#include <time.h>
#include <pthread.h>
#endif

extern const char *host_ovl_current(void) __attribute__((weak));

static const char *const s_name[MP5_HC_N] = { "dvd", "decode", "model", "sprite", "sound", "card", "log" };
static struct { uint64_t us; unsigned n, bytes; } s_part[MP5_HC_N];
static uint64_t s_t0, s_cpu0;
static int s_ms = -1;
static unsigned s_hitches;
#ifdef __vita__
static SceUID s_game = -1;
static int on_game(void) { return sceKernelGetThreadId() == s_game; }
uint64_t mp5_hitch_t0(void) { return sceKernelGetProcessTimeWide(); }
static uint64_t cpu_us(void) {
    SceKernelThreadInfo ti;
    ti.size = sizeof ti;
    return sceKernelGetThreadInfo(s_game, &ti) < 0 ? 0 : (uint64_t)ti.runClocks;
}
#else
static pthread_t s_game;
static int s_have_game;
static int on_game(void) { return s_have_game && pthread_equal(pthread_self(), s_game); }
static uint64_t clk(clockid_t c) { struct timespec t; clock_gettime(c, &t); return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u; }
uint64_t mp5_hitch_t0(void) { return clk(CLOCK_MONOTONIC); }
static uint64_t cpu_us(void) { return clk(CLOCK_THREAD_CPUTIME_ID); }
#endif

void mp5_hitch_add(int cat, uint64_t t0, unsigned bytes) {
    if (s_ms <= 0 || cat < 0 || cat >= MP5_HC_N || !on_game()) return;
    s_part[cat].us += mp5_hitch_t0() - t0;
    s_part[cat].n++;
    s_part[cat].bytes += bytes;
}

void mp5_hitch_step_begin(void) {
    if (s_ms < 0) {
#ifdef __vita__
        s_ms = melee_cfg_int ? melee_cfg_int("MP5_HITCH_MS", 50) : 50;
        s_game = sceKernelGetThreadId();
#else
        const char *e = getenv("MP5_HITCH_MS");
        s_ms = e && *e ? atoi(e) : 0;
        s_game = pthread_self();
        s_have_game = 1;
#endif
        if (s_ms < 0) s_ms = 0;
    }
    if (!s_ms) return;
    memset(s_part, 0, sizeof s_part);
    s_t0 = mp5_hitch_t0();
    s_cpu0 = cpu_us();
}

void mp5_hitch_step_end(void) {
    if (s_ms <= 0 || !s_t0) return;
    const uint64_t wall = mp5_hitch_t0() - s_t0;
    s_t0 = 0;
    if (wall < (uint64_t)s_ms * 1000u || s_hitches >= 600u) return;   /* capped: a slow scene must not fill the log */
    const uint64_t cpu = cpu_us() - s_cpu0;
    char parts[320];
    size_t p = 0;
    parts[0] = 0;
    for (int i = 0; i < MP5_HC_N && p < sizeof parts; i++)
        if (s_part[i].n)
            p += (size_t)snprintf(parts + p, sizeof parts - p, " | %s %llu ms/%u/%u KiB", s_name[i],
                                  (unsigned long long)(s_part[i].us / 1000u), s_part[i].n, s_part[i].bytes >> 10);
    s_t0 = 0;
    host_log("[hitch] #%u f%lld %s wall %llu ms cpu %llu ms%s", ++s_hitches, host_frame(), host_ovl_current ? host_ovl_current() : "?",
             (unsigned long long)(wall / 1000u), (unsigned long long)(cpu / 1000u), parts);
}

/* ---- the game functions that are timed: linker wraps (port/CMakeLists.txt, port/cmake/vita.cmake), so the game sources stay unchanged ---- */
extern void __real_HuDecodeData(void *src, void *dst, u32 size, s32 decode_type);
void __wrap_HuDecodeData(void *src, void *dst, u32 size, s32 decode_type) {
    const uint64_t t = mp5_hitch_t0();
    __real_HuDecodeData(src, dst, size, decode_type);
    mp5_hitch_add(MP5_HC_DECODE, t, size);
}
extern s16 __real_Hu3DModelCreate(void *data);
s16 __wrap_Hu3DModelCreate(void *data) {
    const uint64_t t = mp5_hitch_t0();
    const s16 r = __real_Hu3DModelCreate(data);
    mp5_hitch_add(MP5_HC_MODEL, t, 0);
    return r;
}
extern void *__real_HuSprAnimRead(void *data);
void *__wrap_HuSprAnimRead(void *data) {
    const uint64_t t = mp5_hitch_t0();
    void *r = __real_HuSprAnimRead(data);
    mp5_hitch_add(MP5_HC_SPRITE, t, 0);
    return r;
}
extern s32 __real_msmSysLoadGroup(s32 grp, void *buf, BOOL flag);
s32 __wrap_msmSysLoadGroup(s32 grp, void *buf, BOOL flag) {
    const uint64_t t = mp5_hitch_t0();
    const s32 r = __real_msmSysLoadGroup(grp, buf, flag);
    mp5_hitch_add(MP5_HC_SOUND, t, 0);
    return r;
}

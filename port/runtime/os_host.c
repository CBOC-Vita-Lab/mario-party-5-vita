/* MP5 host runtime: OS services (memory/arena, clock, cache, interrupts, threads, reports) without a console.
 * Model: Melee HD host_os.cpp (MEM1 in the low 4 GB, virtual 60 Hz clock) + Party Board src/port. */
#define _GNU_SOURCE
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <dolphin.h>
#include "host.h"

#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif

u32 __OSBusClock = 162000000;
u32 __OSCoreClock = 486000000;

static void *s_mem1, *s_mem1_end, *s_arena_lo, *s_arena_hi;
static u32 s_mem1_size;

u32 host_mem1_size(void) {
    if (!s_mem1_size) {
        const char *e = MP5_TEST_ENV("MP5_MEM1_MB");
        u32 mb = e ? (u32)atoi(e) : 48;   /* console: 24 MB; headroom while the port grows. GX can address 64 MiB in total (gx_game.c): MEM1 + statics/ARAM windows must fit */
        if (mb < 24) mb = 24;
        s_mem1_size = mb << 20;
    }
    return s_mem1_size;
}

void *host_mem1_base(void) { return s_mem1; }

extern void host_gx_init(void);
void OSInit(void) {
    static int done;
    if (done) return;
    done = 1;
    u32 size = host_mem1_size();
    void *r = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (r == MAP_FAILED) { fprintf(stderr, "host: cannot allocate MEM1 (%u MB)\n", size >> 20);
#ifdef __vita__
        host_fatal_exit("out of memory: the game's main memory");
#endif
        abort();
    }
    s_mem1 = r;
    s_mem1_end = (u8 *)r + size;
    s_arena_lo = (u8 *)r + 0x4000;
    s_arena_hi = s_mem1_end;
    host_log("MEM1 %u MB at %p", size >> 20, r);
    host_gx_init();
}

u32 OSGetPhysicalMemSize(void) { return host_mem1_size(); }
u32 OSGetConsoleType(void) { return 0x10000002; } /* retail HW + 2 */
void *OSGetArenaHi(void) { return s_arena_hi; }
void *OSGetArenaLo(void) { return s_arena_lo; }
void OSSetArenaHi(void *p) { s_arena_hi = p; }
void OSSetArenaLo(void *p) { s_arena_lo = p; }
void *OSAllocFromArenaLo(u32 size, u32 align) {
    uintptr_t p = ((uintptr_t)s_arena_lo + align - 1) & ~(uintptr_t)(align - 1);
    s_arena_lo = (void *)((p + size + align - 1) & ~(uintptr_t)(align - 1));
    return (void *)p;
}
void *OSAllocFromArenaHi(u32 size, u32 align) {
    uintptr_t h = ((uintptr_t)s_arena_hi & ~(uintptr_t)(align - 1)) - size;
    h &= ~(uintptr_t)(align - 1);
    s_arena_hi = (void *)h;
    return (void *)h;
}

/* ---- cache: no-ops (GX notified of writes) ---- */
void DCInvalidateRange(void *a, u32 n) { host_gx_notify_write(a, n); }
void DCFlushRange(void *a, u32 n) { host_gx_notify_write(a, n); }
void DCStoreRange(void *a, u32 n) { host_gx_notify_write(a, n); }
void DCFlushRangeNoSync(void *a, u32 n) { host_gx_notify_write(a, n); }
void DCStoreRangeNoSync(void *a, u32 n) { host_gx_notify_write(a, n); }
void DCZeroRange(void *a, u32 n) { if (n) { memset(a, 0, n); host_gx_notify_write(a, n); } }
void DCTouchRange(void *a, u32 n) {}
void ICInvalidateRange(void *a, u32 n) {}

/* ---- clock: virtual (default; one 60 Hz period per VIWaitForRetrace) or real ---- */
static OSTime s_vticks;
static int s_real_clock = -1;
static OSTime s_epoch_base;
static void clock_init(void) {
    if (s_real_clock >= 0) return;
    const char *e = getenv("MP5_CLOCK");
    s_real_clock = e && !strcmp(e, "real");
    time_t base = s_real_clock ? time(NULL) : (time_t)1767225600;
    s_epoch_base = (OSTime)(base - 946684800) * (OSTime)OS_TIMER_CLOCK;
}
int host_clock_is_virtual(void) { clock_init(); return !s_real_clock; }
void host_clock_advance(OSTime t) { s_vticks += t; }
/* ---- session clock (multiplayer determinism, mp-design.md 2.1 D3/D5) ----
 * While a session is active OSGetTime/OSGetTick are a pure function of the retrace count: epoch + (retraces since begin) x (OS_TIMER_CLOCK/60), whatever
 * MP5_CLOCK says, so every console reads the same value on the same lockstep frame (boot-logo waits, CRandom::setSeed(OSGetTick()), frand's wall-clock
 * reseed). Time is constant within a frame, like the virtual clock. When the session ends the clock continues from the last session time (no jump back),
 * on the clock that was in use before (virtual or real). Not active unless host_session_clock_begin is called: offline play is unchanged. */
static int s_sess;
static OSTime s_sess_epoch;
static u32 s_sess_r0;
static OSTime s_adjust;   /* added to the raw clock outside sessions: keeps time continuous across a session */
static OSTime raw_time(void) {
    clock_init();
    if (!s_real_clock) return s_epoch_base + s_vticks;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return s_epoch_base + (OSTime)ts.tv_sec * OS_TIMER_CLOCK + (OSTime)ts.tv_nsec * (OS_TIMER_CLOCK / 125000) / 8000;
}
static OSTime s_sess_carry;   /* session time before the last restart: the clock after the session goes on from the real length of it */
static OSTime sess_time(void) { return s_sess_epoch + (OSTime)(u32)(VIGetRetraceCount() - s_sess_r0) * (OSTime)(OS_TIMER_CLOCK / 60); }
void host_session_clock_begin(OSTime epoch) { s_sess_epoch = epoch; s_sess_r0 = VIGetRetraceCount(); s_sess_carry = 0; s_sess = 1; }
/* A console that was away and came back has counted fewer retraces: the clock starts again on the same step everywhere (the C++ minigames seed their random numbers
 * with it).  `plus` = the same small number on every console, so that it is not the same time again. */
void host_session_clock_restart(OSTime epoch, u32 plus) {
    if (!s_sess) return;
    s_sess_carry += sess_time() - s_sess_epoch;
    s_sess_epoch = epoch + (OSTime)plus; s_sess_r0 = VIGetRetraceCount();
}
void host_session_clock_end(void) { if (!s_sess) return; OSTime t = sess_time() + s_sess_carry; s_sess = 0; s_adjust = t - raw_time(); }
int host_session_clock_active(void) { return s_sess; }
OSTime OSGetTime(void) { return s_sess ? sess_time() : raw_time() + s_adjust; }
static void (*s_tick_hook)(OSTick);
void host_set_tick_hook(void (*hook)(OSTick)) { s_tick_hook = hook; }   /* test log of the OSGetTick reads inside a session (port/net/mp5net_det.c) */
OSTick OSGetTick(void) { OSTick t = (OSTick)(OSGetTime() & 0xFFFFFFFF); if (s_tick_hook) s_tick_hook(t); return t; }
OSTime OSGetSystemTime(void) { return OSGetTime(); }
void OSTicksToCalendarTime(OSTime ticks, OSCalendarTime *td) {
    long long secs = (long long)(ticks / OS_TIMER_CLOCK);
    long long rem = (long long)(ticks % OS_TIMER_CLOCK);
    time_t t = (time_t)(secs + 946684800);
    struct tm tm;
    gmtime_r(&t, &tm);
    td->sec = tm.tm_sec; td->min = tm.tm_min; td->hour = tm.tm_hour; td->mday = tm.tm_mday;
    td->mon = tm.tm_mon; td->year = tm.tm_year + 1900; td->wday = tm.tm_wday; td->yday = tm.tm_yday;
    long long us = rem * 1000000 / OS_TIMER_CLOCK;
    td->msec = (int)(us / 1000); td->usec = (int)(us % 1000);
}

/* ---- reports / panic ---- */
void OSReport(const char *f, ...) {
    va_list a; va_start(a, f);
    if (host_verbose()) { vfprintf(stderr, f, a); }
    va_end(a);
}
void OSPanic(const char *file, int line, const char *msg, ...) {
    va_list a; va_start(a, msg);
    fprintf(stderr, "OSPanic %s:%d: ", file, line);
    vfprintf(stderr, msg, a);
    fprintf(stderr, "\n");
    va_end(a);
    fflush(stderr);
    abort();
}

/* ---- interrupts / threads: the host is single threaded; the game uses one idle thread and one message queue ---- */
BOOL OSDisableInterrupts(void) { return FALSE; }
BOOL OSEnableInterrupts(void) { return FALSE; }
BOOL OSRestoreInterrupts(BOOL l) { return l; }
extern void host_gx_init(void);
OSThread *OSSetIdleFunction(OSIdleFunction f, void *p, void *stack, u32 sz) { return NULL; }
extern void host_gx_init(void);
/* OSCreateThread/Resume/Suspend/Cancel/Yield, semaphores: runtime/os_thread_host.c */
void OSInitThreadQueue(OSThreadQueue *q) { memset(q, 0, sizeof *q); }
/* OSSleepThread/OSWakeupThread: runtime/os_thread_host.c */
extern void host_gx_init(void);
void OSInitMessageQueue(OSMessageQueue *mq, OSMessage *arr, s32 n) { memset(mq, 0, sizeof *mq); mq->msgArray = arr; mq->msgCount = n; }

/* ---- reset / modes ---- */
BOOL OSGetResetButtonState(void) { return FALSE; }
u32 OSGetResetCode(void) { return 0; }
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu) { host_log("OSResetSystem(%d, %u, %d)", reset, resetCode, forceMenu); host_request_quit(); }
static u32 s_progressive, s_sound;
u32 OSGetProgressiveMode(void) { return s_progressive; }
void OSSetProgressiveMode(u32 on) { s_progressive = on; }
u32 OSGetSoundMode(void) { return s_sound; }
void OSSetSoundMode(u32 m) { s_sound = m; }

/* ---- modules are statically linked (port/cmake/modules.cmake): OSLink/OSUnlink are never reached ---- */
BOOL OSLink(OSModuleInfo *m, void *bss) { host_log("OSLink called (unexpected)"); return FALSE; }
BOOL OSUnlink(OSModuleInfo *m) { return TRUE; }

/* pointers the SDK-gx glue / decomp map to console addresses */

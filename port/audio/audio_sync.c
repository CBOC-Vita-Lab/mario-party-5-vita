/* MP5 native port: what lets the mixer run beside the game thread (see port_audio.h "free running").
 *
 *   - the audio lock: MusyX/msm state has one owner at a time, the role OSDisableInterrupts played on the console.  MusyX takes it through
 *     sndPCSetSynchronization, the mixer around each 5 ms cycle, and the game thread through the msm wrappers below (linker --wrap, audio.cmake).
 *   - stream reads: msm refills its DVD streams from its periodic proc.  In free-running mode those reads are served by their own thread, so
 *     music keeps playing while the game thread is stalled (a load, a shader compile).  In lockstep mode they use the game's DVD queue as before. */
#define MSM_LIB_INTERNAL
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <dolphin.h>
#include "msm.h"
#include "port_audio.h"

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#include "vita_cores.h"
#else
#include <pthread.h>
#include <unistd.h>
#endif

/* ---- the lock ----------------------------------------------------------------------------------------------------- */
#ifdef __vita__
static _Alignas(8) SceKernelLwMutexWork s_mtx;
static int self_id(void) { return (int)sceKernelGetThreadId(); }
#else
static pthread_mutex_t s_mtx;
static int self_id(void) { static __thread char t_id; return (int)(uintptr_t)&t_id; }
#endif
static int s_mtx_ready;
static volatile int s_owner, s_depth; /* written by the holder only */

void port_audio_lock_init(void)
{
    if (s_mtx_ready) return;
#ifdef __vita__
    if (sceKernelCreateLwMutex(&s_mtx, "mp5_audio", SCE_KERNEL_MUTEX_ATTR_RECURSIVE, 0, NULL) < 0) return;
#else
    {
        pthread_mutexattr_t a;
        pthread_mutexattr_init(&a);
        pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
        pthread_mutex_init(&s_mtx, &a);
        pthread_mutexattr_destroy(&a);
    }
#endif
    s_mtx_ready = 1;
}

void port_audio_lock(void)
{
    if (!s_mtx_ready) return;
#ifdef __vita__
    sceKernelLockLwMutex(&s_mtx, 1, NULL);
#else
    pthread_mutex_lock(&s_mtx);
#endif
    s_owner = self_id();
    s_depth++;
}

void port_audio_unlock(void)
{
    if (!s_mtx_ready || !port_audio_lock_held()) return;
    if (--s_depth == 0) s_owner = 0;
#ifdef __vita__
    sceKernelUnlockLwMutex(&s_mtx, 1);
#else
    pthread_mutex_unlock(&s_mtx);
#endif
}

int port_audio_lock_held(void) { return s_depth > 0 && s_owner == self_id(); }

/* ---- stream reads -------------------------------------------------------------------------------------------------- */
typedef struct {
    DVDFileInfo *fi, copy; /* copy: the file as it was when the read was posted (msm may close and reuse the slot) */
    void *addr;
    s32 len, off;
    DVDCallback cb;
} stream_read;
#define SR_MAX 64
static stream_read s_sr[SR_MAX];
static unsigned s_sr_head, s_sr_tail; /* under the audio lock */
static int s_sr_busy;                 /* a read is being served */
static volatile int s_sr_run;
#ifdef __vita__
static SceUID s_sr_thread = -1, s_sr_sema = -1;
#else
static pthread_t s_sr_thread;
static int s_sr_thread_ok;
static volatile int s_sr_thread_id;
#endif

static void sr_sleep_ms(int ms)
{
#ifdef __vita__
    sceKernelDelayThread((unsigned)ms * 1000u);
#else
    usleep((unsigned)ms * 1000u);
#endif
}

/* serves one queued read on the calling thread; 0 = queue empty (or another thread is at it) */
static int sr_serve_one(void)
{
    stream_read r;
    s32 res;
    port_audio_lock();
    if (s_sr_busy || s_sr_head == s_sr_tail) {
        port_audio_unlock();
        return 0;
    }
    r = s_sr[s_sr_head % SR_MAX];
    s_sr_head++;
    s_sr_busy = 1;
    port_audio_unlock();
    res = DVDReadPrio(&r.copy, r.addr, r.len, r.off, 1);
    port_audio_lock();
    if (r.fi->cb.state == DVD_STATE_CANCELED) {
        res = -3; /* DVD_RESULT_CANCELED */
    } else {
        r.fi->cb.state = DVD_STATE_END;
    }
    if (r.cb) r.cb(res, r.fi);
    s_sr_busy = 0;
    port_audio_unlock();
    return 1;
}

#ifdef __vita__
static int sr_thread(SceSize args, void *argp)
{
    (void)args; (void)argp;
    { int m = melee_cores_place_self(MELEE_ROLE_DVD);
      if (!m) sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_DVD)); }
    while (s_sr_run) {
        SceUInt us = 50u * 1000u;
        (void)sceKernelWaitSema(s_sr_sema, 1, &us);
        while (s_sr_run && sr_serve_one()) {}
    }
    return 0;
}
#else
static void *sr_thread(void *arg)
{
    (void)arg;
    s_sr_thread_id = self_id();
    while (s_sr_run) {
        if (!sr_serve_one()) sr_sleep_ms(3);
    }
    return NULL;
}
#endif

void port_audio_stream_start(void)
{
    if (s_sr_run) return;
    s_sr_run = 1;
#ifdef __vita__
    s_sr_sema = sceKernelCreateSema("mp5_astream", 0, 0, SR_MAX * 2, NULL);
    s_sr_thread = sceKernelCreateThread("mp5_audio_stream", sr_thread, melee_cores_priority(MELEE_ROLE_DVD), 0x10000, 0,
                                        melee_cores_mask(MELEE_ROLE_DVD), NULL);
    if (s_sr_sema < 0 || s_sr_thread < 0 || sceKernelStartThread(s_sr_thread, 0, NULL) < 0) s_sr_run = 0;
#else
    s_sr_thread_ok = pthread_create(&s_sr_thread, NULL, sr_thread, NULL) == 0;
    if (!s_sr_thread_ok) s_sr_run = 0;
#endif
}

void port_audio_stream_stop(void)
{
    if (!s_sr_run) return;
    s_sr_run = 0;
#ifdef __vita__
    sceKernelSignalSema(s_sr_sema, 1);
    sceKernelWaitThreadEnd(s_sr_thread, NULL, NULL);
    sceKernelDeleteThread(s_sr_thread);
    sceKernelDeleteSema(s_sr_sema);
    s_sr_thread = -1; s_sr_sema = -1;
#else
    if (s_sr_thread_ok) pthread_join(s_sr_thread, NULL);
    s_sr_thread_ok = 0;
#endif
}

int port_audio_on_stream_thread(void)
{
#ifdef __vita__
    return s_sr_thread >= 0 && sceKernelGetThreadId() == s_sr_thread;
#else
    return s_sr_thread_ok && self_id() == s_sr_thread_id;
#endif
}

/* lockstep is about to begin (game thread): finish every read of the free-running queue here */
void port_audio_stream_flush(void)
{
    for (;;) {
        int left;
        if (sr_serve_one()) continue;
        port_audio_lock();
        left = s_sr_busy || s_sr_head != s_sr_tail;
        port_audio_unlock();
        if (!left) return;
        sr_sleep_ms(1);
    }
}

BOOL port_audio_stream_read(DVDFileInfo *fi, void *addr, s32 len, s32 off, DVDCallback cb)
{
    stream_read *r;
    if (!port_audio_free_running() || !s_sr_run) return DVDReadAsyncPrio(fi, addr, len, off, cb, 1);
    port_audio_lock();
    if (s_sr_tail - s_sr_head >= SR_MAX) {
        port_audio_unlock();
        return DVDReadAsyncPrio(fi, addr, len, off, cb, 1);
    }
    r = &s_sr[s_sr_tail % SR_MAX];
    r->fi = fi; r->copy = *fi; r->addr = addr; r->len = len; r->off = off; r->cb = cb;
    fi->cb.state = DVD_STATE_BUSY;
    s_sr_tail++;
    port_audio_unlock();
#ifdef __vita__
    sceKernelSignalSema(s_sr_sema, 1);
#endif
    return TRUE;
}

/* ---- msm API: one owner at a time ---------------------------------------------------------------------------------- */
/* In lockstep mode a mix may be in flight on the audio thread: finish it first, so the call lands between the same two cycles on every
 * console.  Never wait while holding the lock (the mixer needs it). */
#define ENTER()                                                                   \
    do {                                                                          \
        port_audio_lock_init(); /* the first call is msmSysInit, before any audio thread */ \
        if (port_audio_is_inflight() && !port_audio_lock_held()) port_audio_frame_join(); \
        port_audio_lock();                                                        \
    } while (0)
#define WRAP(ret, name, params, args)     \
    extern ret __real_##name params;      \
    ret __wrap_##name params              \
    {                                     \
        ret r;                            \
        ENTER();                          \
        r = __real_##name args;           \
        port_audio_unlock();              \
        return r;                         \
    }
#define WRAPV(name, params, args)         \
    extern void __real_##name params;     \
    void __wrap_##name params             \
    {                                     \
        ENTER();                          \
        __real_##name args;               \
        port_audio_unlock();              \
    }

WRAP(s32, msmSeSetParam, (int no, MSM_SEPARAM *p), (no, p))
WRAP(int, msmSePlay, (int id, MSM_SEPARAM *p), (id, p))
WRAP(s32, msmSeStop, (int no, s32 speed), (no, speed))
WRAPV(msmSePauseAll, (BOOL pause, s32 speed), (pause, speed))
WRAP(s32, msmSePause, (int no, BOOL pause, s32 speed), (no, pause, speed))
WRAPV(msmSeStopAll, (BOOL grp, s32 speed), (grp, speed))
WRAP(s32, msmSeSetListener, (Vec *pos, Vec *heading, float dist, float speed, MSM_SELISTENER *l), (pos, heading, dist, speed, l))
WRAP(s32, msmSeUpdataListener, (Vec *pos, Vec *heading), (pos, heading))
WRAPV(msmSeDelListener, (void), ())
WRAP(s32, msmSeGetStatus, (int no), (no))
WRAP(s32, msmSeGetNumPlay, (BOOL grp), (grp))
WRAP(s32, msmSeGetEntryID, (s16 id, int *no), (id, no))
WRAPV(msmSeSetMasterVolume, (s32 vol), (vol))
WRAP(int, msmMusPlay, (int id, MSM_MUSPARAM *p), (id, p))
WRAP(s32, msmMusStop, (int no, s32 speed), (no, speed))
WRAP(s32, msmMusPauseAll, (BOOL pause, s32 speed), (pause, speed))
WRAP(s32, msmMusPause, (int no, BOOL pause, s32 speed), (no, pause, speed))
WRAP(s32, msmMusGetMidiCtrl, (int no, s32 ch, s32 ctrl), (no, ch, ctrl))
WRAPV(msmMusStopAll, (BOOL grp, s32 speed), (grp, speed))
WRAP(s32, msmMusGetStatus, (int no), (no))
WRAP(s32, msmMusGetNumPlay, (BOOL grp), (grp))
WRAPV(msmMusSetMasterVolume, (int vol), (vol))
WRAPV(msmMusFdoutEnd, (void), ())
WRAP(int, msmStreamPlay, (int id, MSM_STREAMPARAM *p), (id, p))
WRAP(s32, msmStreamStop, (int no, s32 speed), (no, speed))
WRAP(s32, msmStreamPauseAll, (BOOL pause, s32 speed), (pause, speed))
WRAP(s32, msmStreamPause, (int no, BOOL pause, s32 speed), (no, pause, speed))
WRAPV(msmStreamStopAll, (s32 speed), (speed))
WRAP(s32, msmStreamGetStatus, (int no), (no))
WRAP(s32, msmStreamSetParam, (int no, MSM_STREAMPARAM *p), (no, p))
WRAPV(msmStreamSetMasterVolume, (s32 vol), (vol))
WRAP(s32, msmSysSetAux, (s32 a, s32 b), (a, b))
WRAP(s32, msmSysSetOutputMode, (SND_OUTPUTMODE mode), (mode))
WRAP(s32, msmSysDelGroupAll, (void), ())
WRAP(s32, msmSysDelGroupBase, (s32 n), (n))
WRAP(s32, msmSysInit, (MSM_INIT *init, MSM_ARAM *aram), (init, aram))
WRAPV(msmSysPeriodicPhaseReset, (void), ())

/* MP5 native port: Dolphin SDK THP entry points (THPInit, THPVideoDecode, THPAudioDecode). See thp_port.h. */
#include "port/test_env.h"
#include "thp_port.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef THP_USE_VITA_JPEG
int thp_vita_init(void);
int thp_vita_decode(const uint8_t *data, size_t size, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *info);
static int s_hw_state; /* 0 untried, 1 usable, -1 failed (software from then on) */
#endif

/* Called once per movie (THPSimpleClose): frees the Vita hardware decoder's physically contiguous block and forgets the per-movie
 * hardware verdict, so one bad first picture does not turn the hardware path off for the rest of the session. */
#ifdef THP_USE_VITA_JPEG
void thp_vita_close(void);
#endif
void thp_video_movie_end(void)
{
#ifdef THP_USE_VITA_JPEG
    thp_vita_close();
    s_hw_state = 0;
#endif
}

int thp_video_decode(const uint8_t *data, size_t cap, uint8_t *tileY, uint8_t *tileU, uint8_t *tileV, thp_jpeg_info *info)
{
    {
        static int read; /* MP5_THP_FASTDEC=0: the float software decoder */
        if (!read) { const char *e = MP5_TEST_ENV("MP5_THP_FASTDEC"); thp_jpeg_fast = !(e && e[0] == '0'); read = 1; }
    }
#ifdef THP_USE_VITA_JPEG
    if (s_hw_state == 0) s_hw_state = thp_vita_init() == 0 ? 1 : -1;
    if (s_hw_state > 0) {
        if (thp_vita_decode(data, cap, tileY, tileU, tileV, info) == 0) return 0;
        /* one bad frame on the hardware path: use the software decoder for it (and for the rest, if it keeps failing) */
        if (++s_hw_state > 20) s_hw_state = -1;
    }
#endif
    return thp_jpeg_decode_i8(data, cap, tileY, tileU, tileV, info);
}

#ifndef THP_NO_DOLPHIN_API
#include <dolphin.h>

/* The frame size is not an argument of the SDK call; THPSimple.c (TARGET_PC) states it before each decode. */
static uint32_t s_frame_limit = 0;
void THPPortSetFrameSize(uint32_t size) { s_frame_limit = size; }

BOOL THPInit(void) { return TRUE; }

/* ---- decode one frame ahead on a worker thread -------------------------------------------------------------------------------
 * THPSimple.c (TARGET_PC) calls THPPortPrefetch() right after it consumed a frame, naming the NEXT ring entry's video data and the
 * texture set the next decode will write (the one not on screen). The worker decodes it while the game runs the rest of the tick.
 * THPVideoDecode() for that same frame then only joins the worker: same arguments, same bytes in the same buffers, same return value,
 * at the same point of the game's tick. So presentation order, frame numbers, the audio-driven pacing and the decode result the game
 * sees are exactly those of the synchronous path; only the time the game thread spends in THPVideoDecode changes. If the prefetch
 * does not match the call (loop restart, seek, anything unexpected) it is joined and thrown away and the frame is decoded on the
 * calling thread as before. Nothing the worker touches is shared with game state: it reads one preloaded ring entry (the game does
 * not reuse it before the decode consumes it) and writes the spare texture buffers; Dolphin API calls (DCFlushRange) stay on the
 * game thread. Every decoder global (jpeg state, hardware block) is only used by whichever side owns the job, never both. */
#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
extern int melee_cores_place_self(int role) __attribute__((weak));
extern int melee_cores_mask(int role) __attribute__((weak));
extern int melee_cores_priority(int role) __attribute__((weak));
#define THP_ROLE_MOVIE_DECODE 8 /* MeleeRole MELEE_ROLE_MOVIE_DECODE (vita_cores.h) */
static int thp_role_mask(void) { return melee_cores_mask ? melee_cores_mask(THP_ROLE_MOVIE_DECODE) : 0x60000; }
static int thp_role_prio(void) { return melee_cores_priority ? melee_cores_priority(THP_ROLE_MOVIE_DECODE) : (0x10000100 + 8); }
#else
#include <pthread.h>
#include <time.h>
#endif

enum { J_IDLE, J_PENDING, J_RUNNING, J_DONE };
static struct {
#ifdef __vita__
    SceKernelLwMutexWork mu __attribute__((aligned(8)));
    SceKernelLwCondWork cv __attribute__((aligned(8)));
    SceUID th;
    int sync_inited;
#else
    pthread_mutex_t mu;
    pthread_cond_t cv;
#endif
    int started, dead, state, rc, enabled; /* enabled: -1 unread */
    const uint8_t *data;
    uint32_t size;
    uint8_t *y, *u, *v;
    thp_jpeg_info info;
    double decodeMs;
    /* statistics (MP5_THP_STATS=1): per movie */
    unsigned frames, hits, misses;
    double sumDecode, maxDecode, sumWait, maxWait, sumSync, maxSync;
} A = {
#ifdef __vita__
    .th = -1, .state = J_IDLE, .enabled = -1
#else
    PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER, 0, 0, J_IDLE, 0, -1
#endif
};

#ifdef __vita__
static double now_ms(void) { return (double)sceKernelGetProcessTimeWide() / 1000.0; }
static void thp_mu_lock(void) { sceKernelLockLwMutex(&A.mu, 1, NULL); }
static void thp_mu_unlock(void) { sceKernelUnlockLwMutex(&A.mu, 1); }
static void thp_cv_wait(void) { sceKernelWaitLwCond(&A.cv, NULL); }
static void thp_cv_broadcast(void) { sceKernelSignalLwCondAll(&A.cv); }
#else
static double now_ms(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1e3 + t.tv_nsec / 1e6; }
static void thp_mu_lock(void) { pthread_mutex_lock(&A.mu); }
static void thp_mu_unlock(void) { pthread_mutex_unlock(&A.mu); }
static void thp_cv_wait(void) { pthread_cond_wait(&A.cv, &A.mu); }
static void thp_cv_broadcast(void) { pthread_cond_broadcast(&A.cv); }
#endif

#ifdef __vita__
static int thp_worker(SceSize args, void *argp)
#else
static void *thp_worker(void *arg)
#endif
{
#ifdef __vita__
    (void)args; (void)argp;
    /* the fourth core when the role may have it (and it is proven), otherwise the helper cores at the role's low priority */
    if (!melee_cores_place_self || melee_cores_place_self(THP_ROLE_MOVIE_DECODE) == 0)
        sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), thp_role_mask());
    sceKernelChangeThreadPriority(sceKernelGetThreadId(), thp_role_prio());
#else
    (void)arg;
#endif
    thp_mu_lock();
    for (;;) {
        while (A.state != J_PENDING && !A.dead) thp_cv_wait();
        if (A.dead) break;
        A.state = J_RUNNING;
        {
            const uint8_t *d = A.data; uint32_t sz = A.size; uint8_t *y = A.y, *u = A.u, *v = A.v;
            thp_jpeg_info info; double t0; int rc;
            thp_mu_unlock();
            memset(&info, 0, sizeof(info));
            t0 = now_ms();
            rc = thp_video_decode(d, sz, y, u, v, &info);
            t0 = now_ms() - t0;
            thp_mu_lock();
            A.rc = rc; A.info = info; A.decodeMs = t0; A.state = J_DONE;
            thp_cv_broadcast();
        }
    }
    thp_mu_unlock();
#ifdef __vita__
    return sceKernelExitDeleteThread(0);
#else
    return NULL;
#endif
}

static int ahead_enabled(void)
{
    if (A.enabled < 0) { const char *e = MP5_TEST_ENV("MP5_THP_AHEAD"); A.enabled = !(e && e[0] == '0'); }
    return A.enabled;
}

/* wait until no job is in flight; the job (if any) is left in J_DONE for the caller to take */
static void job_wait_locked(void) { while (A.state == J_PENDING || A.state == J_RUNNING) thp_cv_wait(); }

void THPPortVideoFlush(void)
{
    if (!A.started) return;
    thp_mu_lock();
    job_wait_locked();
    A.state = J_IDLE;
    thp_mu_unlock();
}

void THPPortPrefetch(const void *file, u32 size, void *tileY, void *tileU, void *tileV)
{
    if (!ahead_enabled() || !file || !size) return;
    if (!A.started) {
#ifdef __vita__
        SceUID th;
        if (!A.sync_inited) {
            if (sceKernelCreateLwMutex(&A.mu, "thp_mu", 0, 0, NULL) < 0) { A.enabled = 0; return; }
            if (sceKernelCreateLwCond(&A.cv, "thp_cv", 0, &A.mu, NULL) < 0) { sceKernelDeleteLwMutex(&A.mu); A.enabled = 0; return; }
            A.sync_inited = 1;
        }
        th = sceKernelCreateThread("mp5_thp_dec", thp_worker, thp_role_prio(), 0x20000, 0, thp_role_mask(), NULL);
        if (th < 0 || sceKernelStartThread(th, 0, NULL) < 0) {
            if (th >= 0) sceKernelDeleteThread(th);
            A.enabled = 0;
            return;
        }
        A.th = th;
#else
        pthread_t th;
        if (pthread_create(&th, NULL, thp_worker, NULL) != 0) { A.enabled = 0; return; }
        pthread_detach(th);
#endif
        A.started = 1;
    }
    thp_mu_lock();
    if (A.state != J_IDLE && A.data == (const uint8_t *)file && A.size == size && A.y == tileY && A.u == tileU && A.v == tileV) { thp_mu_unlock(); return; } /* named already (60 Hz movies: two steps early) */
    job_wait_locked(); /* an unclaimed older job: let it finish, drop it */
    A.data = (const uint8_t *)file; A.size = size; A.y = (uint8_t *)tileY; A.u = (uint8_t *)tileU; A.v = (uint8_t *)tileV;
    A.state = J_PENDING;
    thp_cv_broadcast();
    thp_mu_unlock();
}

/* end of a movie (THPSimpleClose / Quit): join the worker, free the decoder block, print the statistics */
void THPPortMovieEnd(void)
{
    THPPortVideoFlush();
    if (A.frames && MP5_TEST_ENV("MP5_THP_STATS"))
        fprintf(stderr, "[thp] %u frames, ahead hits %u misses %u; worker decode avg %.2f max %.2f ms; game-thread join wait avg %.3f max %.3f ms; sync decode avg %.2f max %.2f ms\n",
                A.frames, A.hits, A.misses, A.hits ? A.sumDecode / A.hits : 0.0, A.maxDecode, A.hits ? A.sumWait / A.hits : 0.0, A.maxWait,
                A.misses ? A.sumSync / A.misses : 0.0, A.maxSync);
    A.frames = A.hits = A.misses = 0;
    A.sumDecode = A.maxDecode = A.sumWait = A.maxWait = A.sumSync = A.maxSync = 0;
    thp_video_movie_end();
}

s32 THPVideoDecode(void *file, void *tileY, void *tileU, void *tileV, void *work)
{
    uint32_t lim = s_frame_limit ? s_frame_limit : 0x10000;
    thp_jpeg_info info;
    int rc, hit = 0;
    double t0 = 0;
    int stats = A.started || MP5_TEST_ENV("MP5_THP_STATS") != NULL;
    (void)work;
    s_frame_limit = 0;
    if (A.started) {
        thp_mu_lock();
        if (A.state != J_IDLE) {
            t0 = now_ms();
            job_wait_locked();
            t0 = now_ms() - t0;
            if (A.data == (const uint8_t *)file && A.size == lim && A.y == tileY && A.u == tileU && A.v == tileV) {
                hit = 1; rc = A.rc; info = A.info;
                A.hits++; A.sumDecode += A.decodeMs; if (A.decodeMs > A.maxDecode) A.maxDecode = A.decodeMs;
                A.sumWait += t0; if (t0 > A.maxWait) A.maxWait = t0;
            }
            A.state = J_IDLE;
        }
        thp_mu_unlock();
    }
    if (!hit) {
        double t1 = stats ? now_ms() : 0;
        rc = thp_video_decode((const uint8_t *)file, lim, (uint8_t *)tileY, (uint8_t *)tileU, (uint8_t *)tileV, &info);
        if (stats) { t1 = now_ms() - t1; A.misses++; A.sumSync += t1; if (t1 > A.maxSync) A.maxSync = t1; }
    }
    A.frames++;
    if (rc == 0 && MP5_TEST_ENV("MP5_THP_HASH")) { /* test hook: one FNV-1a line per decoded frame (planes as the game sees them) */
        uint32_t hsh = 2166136261u; size_t i, ny = (size_t)info.width * info.height;
        for (i = 0; i < ny; i++) hsh = (hsh ^ ((uint8_t *)tileY)[i]) * 16777619u;
        for (i = 0; i < ny / 4; i++) hsh = (hsh ^ ((uint8_t *)tileU)[i]) * 16777619u;
        for (i = 0; i < ny / 4; i++) hsh = (hsh ^ ((uint8_t *)tileV)[i]) * 16777619u;
        fprintf(stderr, "[thph] %u %08x\n", A.frames, hsh);
    }
    if (rc != 0) return -1;
    /* the planes are textures the GX back end reads: tell it (the console's decoder wrote them with the cache flushed) */
    DCFlushRange(tileY, (u32)(info.width * info.height));
    DCFlushRange(tileU, (u32)(info.width * info.height / 4));
    DCFlushRange(tileV, (u32)(info.width * info.height / 4));
    return 0;
}

u32 THPAudioDecode(s16 *audioBuffer, u8 *audioFrame, s32 flag)
{
    (void)flag;
    return thp_audio_decode(audioBuffer, audioFrame);
}
#endif

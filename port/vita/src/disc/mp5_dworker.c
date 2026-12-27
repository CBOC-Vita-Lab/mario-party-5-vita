/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "mp5_dworker.h"

#include <stdlib.h>
#include <string.h>

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#include "../vita_cores.h"
typedef SceUID Sem;
typedef SceUID Mtx;
typedef SceUID Thr;
static Sem dws_new(unsigned n) { return sceKernelCreateSema("mp5dw", 0, (int) n, 0x7FFF, NULL); }
static int dws_ok(Sem s) { return s >= 0; }
static void dws_post(Sem s) { sceKernelSignalSema(s, 1); }
static void dws_wait(Sem s) { sceKernelWaitSema(s, 1, NULL); }
static int dws_wait_ms(Sem s, unsigned ms) { SceUInt timeout = ms * 1000u; return sceKernelWaitSema(s, 1, &timeout) >= 0; }
static int dws_try(Sem s) { return sceKernelPollSema(s, 1) >= 0; }
static void dws_free(Sem s) { if (s >= 0) sceKernelDeleteSema(s); }
static Mtx dwm_new(void) { return sceKernelCreateMutex("mp5dw", 0, 0, NULL); }
static int dwm_ok(Mtx m) { return m >= 0; }
static void dwm_lock(Mtx m) { sceKernelLockMutex(m, 1, NULL); }
static void dwm_unlock(Mtx m) { sceKernelUnlockMutex(m, 1); }
static void dwm_free(Mtx m) { if (m >= 0) sceKernelDeleteMutex(m); }
static unsigned long self_id(void) { return (unsigned long) sceKernelGetThreadId(); }
#else
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
typedef sem_t* Sem;
typedef pthread_mutex_t* Mtx;
typedef pthread_t Thr;
static Sem dws_new(unsigned n) { Sem s = (Sem) malloc(sizeof(sem_t)); if (s && sem_init(s, 0, n) != 0) { free(s); return NULL; } return s; }
static int dws_ok(Sem s) { return s != NULL; }
static void dws_post(Sem s) { sem_post((sem_t*) s); }
static void dws_wait(Sem s) { while (sem_wait((sem_t*) s) != 0) {} }
static int dws_wait_ms(Sem s, unsigned ms)
{
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    t.tv_nsec += (long) ms * 1000000L; t.tv_sec += t.tv_nsec / 1000000000L; t.tv_nsec %= 1000000000L;
    return sem_timedwait(s, &t) == 0;
}
static int dws_try(Sem s) { return sem_trywait(s) == 0; }
static void dws_free(Sem s) { if (s) { sem_destroy(s); free(s); } }
static Mtx dwm_new(void) { Mtx m = (Mtx) malloc(sizeof(pthread_mutex_t)); if (m && pthread_mutex_init(m, NULL) != 0) { free(m); return NULL; } return m; }
static int dwm_ok(Mtx m) { return m != NULL; }
static void dwm_lock(Mtx m) { pthread_mutex_lock(m); }
static void dwm_unlock(Mtx m) { pthread_mutex_unlock(m); }
static void dwm_free(Mtx m) { if (m) { pthread_mutex_destroy(m); free(m); } }
static unsigned long self_id(void) { return (unsigned long) pthread_self(); }
#endif

#define QN 512u

struct Mp5DWorker {
    Mp5DWConfig cfg;
    Sem work, done, ui_ans;
    Mtx lock;
    Mp5DWReq* q[QN];
    unsigned head, tail;            /* queue indices, under lock */
    int stop;
    uint64_t last_end;              /* after the last served request */
    int have_last;
    /* UI hand-off */
    const char* ui_detail;
    volatile int ui_pending;
    volatile int ui_answer;
    unsigned long worker_id;
    int running;
    Thr thr;
};

static void worker_main(Mp5DWorker* w)
{
    w->worker_id = self_id();
    for (;;) {
        Mp5DWReq* r = NULL;
        if (!dws_wait_ms(w->work, 15)) {            /* idle: read ahead of the last request */
            dwm_lock(w->lock); const int stop = w->stop && w->head == w->tail; dwm_unlock(w->lock);
            if (stop) break;
            if (w->cfg.prefetch && w->have_last) { w->cfg.prefetch(w->cfg.ctx, w->last_end); w->have_last = 0; }
            continue;
        }
        dwm_lock(w->lock);
        if (w->head != w->tail) { r = w->q[w->head % QN]; ++w->head; }
        else if (w->stop) { dwm_unlock(w->lock); break; }
        dwm_unlock(w->lock);
        if (!r) continue;
        __atomic_store_n(&r->state, 2, __ATOMIC_RELEASE);
        r->result = w->cfg.read(w->cfg.ctx, r->out, r->n, r->off);
        w->last_end = r->off + r->n; w->have_last = r->result == 0;
        __atomic_store_n(&r->state, 3, __ATOMIC_RELEASE);
        dws_post(w->done);
    }
}

#ifdef __vita__
static int vita_entry(SceSize args, void* argp)
{
    Mp5DWorker* w = *(Mp5DWorker**) argp;
    (void) args;
    if (melee_cores_place_self(MELEE_ROLE_DVD) == 0) {
        sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), melee_cores_mask(MELEE_ROLE_DVD));
    }
    worker_main(w);
    return 0;
}
#else
static void* host_entry(void* a) { worker_main((Mp5DWorker*) a); return NULL; }
#endif

Mp5DWorker* mp5_dw_start(const Mp5DWConfig* cfg)
{
    Mp5DWorker* w = (Mp5DWorker*) calloc(1, sizeof *w);
    if (!w) return NULL;
    w->cfg = *cfg;
    w->work = dws_new(0); w->done = dws_new(0); w->ui_ans = dws_new(0); w->lock = dwm_new();
    if (!dws_ok(w->work) || !dws_ok(w->done) || !dws_ok(w->ui_ans) || !dwm_ok(w->lock)) goto fail;
#ifdef __vita__
    w->thr = sceKernelCreateThread("mp5_disc", vita_entry, melee_cores_priority(MELEE_ROLE_DVD), 256 * 1024, 0, melee_cores_mask(MELEE_ROLE_DVD), NULL);
    if (w->thr < 0) goto fail;
    w->worker_id = (unsigned long) w->thr;
    {
        Mp5DWorker* arg = w;
        if (sceKernelStartThread(w->thr, sizeof arg, &arg) < 0) {
            sceKernelDeleteThread(w->thr);
            goto fail;
        }
    }
#else
    if (pthread_create(&w->thr, NULL, host_entry, w) != 0) goto fail;
#endif
    w->running = 1;
    return w;
fail:
    dws_free(w->work); dws_free(w->done); dws_free(w->ui_ans); dwm_free(w->lock);
    free(w);
    return NULL;
}

void mp5_dw_stop(Mp5DWorker* w)
{
    int pending;
    if (!w) return;
    dwm_lock(w->lock);
    w->stop = 1;
    pending = __atomic_exchange_n(&w->ui_pending, 0, __ATOMIC_ACQ_REL);
    if (pending) w->ui_answer = 0;
    dwm_unlock(w->lock);
    if (pending) dws_post(w->ui_ans);
    dws_post(w->work);
    if (w->running) {
#ifdef __vita__
        sceKernelWaitThreadEnd(w->thr, NULL, NULL);
        sceKernelDeleteThread(w->thr);
#else
        pthread_join(w->thr, NULL);
#endif
    }
    dws_free(w->work); dws_free(w->done); dws_free(w->ui_ans); dwm_free(w->lock);
    free(w);
}

void mp5_dw_post(Mp5DWorker* w, Mp5DWReq* r)
{
    for (;;) {
        dwm_lock(w->lock);
        if (w->tail - w->head < QN) { __atomic_store_n(&r->state, 1, __ATOMIC_RELEASE); r->result = 0; w->q[w->tail % QN] = r; ++w->tail; dwm_unlock(w->lock); break; }
        dwm_unlock(w->lock);
        mp5_dw_pump(w);
        dws_wait_ms(w->done, 5);
    }
    dws_post(w->work);
}

int mp5_dw_done(const Mp5DWReq* r) { return __atomic_load_n(&r->state, __ATOMIC_ACQUIRE) == 3; }

int mp5_dw_ask(Mp5DWorker* w, const char* detail)
{
    if (!w->cfg.ask_ui) return 0;
    dwm_lock(w->lock);
    if (w->stop) { dwm_unlock(w->lock); return 0; }
    while (dws_try(w->ui_ans)) {}            /* no answer to an older question may be taken for this one */
    w->ui_detail = detail; w->ui_answer = 0;
    __atomic_store_n(&w->ui_pending, 1, __ATOMIC_RELEASE);
    dwm_unlock(w->lock);
    dws_post(w->done);                       /* wake the game thread if it sleeps in wait */
    dws_wait(w->ui_ans);
    __sync_synchronize();
    return w->ui_answer;
}

/* ui_pending: 1 = asked, 2 = a thread is showing the screen, 0 = nothing.  The game thread and the sound's stream thread can both wait for a read when the card
 * stops answering: only one of them asks.  (Both did: the second answer stayed in the semaphore, the next question took it for "Exit" and the game closed.) */
void mp5_dw_pump(Mp5DWorker* w)
{
    int asked = 1;
    if (__atomic_load_n(&w->ui_pending, __ATOMIC_ACQUIRE) == 1 && __atomic_compare_exchange_n(&w->ui_pending, &asked, 2, 0, __ATOMIC_ACQ_REL, __ATOMIC_ACQUIRE)) {
        const char* d = w->ui_detail;
        const int a = w->cfg.ask_ui ? w->cfg.ask_ui(w->cfg.ctx, d ? d : "") : 0;
        w->ui_answer = a;
        __atomic_store_n(&w->ui_pending, 0, __ATOMIC_RELEASE);
        dws_post(w->ui_ans);
    }
}

int mp5_dw_wait(Mp5DWorker* w, Mp5DWReq* r)
{
    while (__atomic_load_n(&r->state, __ATOMIC_ACQUIRE) != 3) {
        mp5_dw_pump(w);
        if (__atomic_load_n(&r->state, __ATOMIC_ACQUIRE) == 3) break;
        dws_wait_ms(w->done, 20);
        if (w->cfg.progress) w->cfg.progress();
    }
    return r->result;
}

int mp5_dw_on_worker(const Mp5DWorker* w) { return w && w->worker_id == self_id(); }

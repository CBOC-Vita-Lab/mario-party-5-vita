/* OS threads and semaphores for the port: cooperative, one real stack per OSThread (libco).
 * The C++ minigames (mg_cpp/subthread.cpp: CSubThread) use OSCreateThread/OSResumeThread/OSSuspendThread +
 * OSSemaphore as a coroutine pair: wakeupThread() resumes the sub thread and waits on a semaphore, the sub thread
 * signals it and suspends itself in sleepThread().  The GameCube scheduler is priority based and preemptive only
 * on wake-up of a higher priority thread; this implements exactly that on top of libco (no host threads, so the
 * game stays deterministic).  A caller that is not an OSThread (the main loop, a HuPrc process) is registered on
 * first use as a "foreign" thread at priority 16, keyed by its libco cothread.
 */
#include <dolphin.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "libco/libco.h"
#include "host.h"

#define MAXT 160
enum { T_FREE, T_RUN, T_WAITSEM, T_SUSP, T_DEAD, T_WAITQ };
typedef struct {
    OSThread *t;
    cothread_t co;
    int st;
    OSSemaphore *sem;
    OSThreadQueue *wq;
    void *(*fn)(void *);
    void *arg;
    unsigned seq;
    int owned_co;   /* we created the cothread */
    int foreign;
    int parked;     /* foreign contexts can only be switched back to while they are parked in reschedule() */
} PT;
static PT tab[MAXT];
static OSThread foreign_ot[MAXT];
static PT fallback_pt;
static OSThread fallback_ot;
static unsigned seqno;

static PT *find_co(cothread_t c) { for (int i = 0; i < MAXT; i++) if (tab[i].st != T_FREE && tab[i].co == c) return &tab[i]; return NULL; }
static PT *find_t(OSThread *t) { for (int i = 0; i < MAXT; i++) if (tab[i].st != T_FREE && tab[i].t == t) return &tab[i]; return NULL; }

static PT *cur(void)
{
    cothread_t c = co_active();
    PT *p = find_co(c);
    if (p) return p;
    for (int i = 0; i < MAXT; i++) {
        if (tab[i].st == T_FREE || tab[i].st == T_DEAD) {
            if (tab[i].st == T_DEAD && tab[i].owned_co) continue;
            memset(&tab[i], 0, sizeof tab[i]);
            memset(&foreign_ot[i], 0, sizeof foreign_ot[i]);
            foreign_ot[i].priority = foreign_ot[i].base = 16;
            foreign_ot[i].state = OS_THREAD_STATE_RUNNING;
            tab[i].t = &foreign_ot[i]; tab[i].co = c; tab[i].st = T_RUN; tab[i].foreign = 1; tab[i].seq = ++seqno;
            return &tab[i];
        }
    }
    host_log("OS threads: table full");
    memset(&fallback_pt, 0, sizeof fallback_pt);
    memset(&fallback_ot, 0, sizeof fallback_ot);
    fallback_ot.priority = fallback_ot.base = 16;
    fallback_ot.state = OS_THREAD_STATE_RUNNING;
    fallback_pt.t = &fallback_ot; fallback_pt.co = c; fallback_pt.st = T_RUN; fallback_pt.foreign = 1; fallback_pt.seq = ++seqno;
    return &fallback_pt;
}

/* Release any foreign slot associated with a HuPrc cothread before co_delete() frees it. */
void host_os_thread_forget(cothread_t co)
{
    if (!co) return;
    for (int i = 0; i < MAXT; i++) {
        if (tab[i].st != T_FREE && tab[i].foreign && tab[i].co == co) {
            memset(&tab[i], 0, sizeof tab[i]);
            memset(&foreign_ot[i], 0, sizeof foreign_ot[i]);
        }
    }
}

/* pick the runnable thread with the best priority (lowest number), oldest first */
static PT *pick(PT *self)
{
    PT *best = NULL;
    for (int i = 0; i < MAXT; i++) {
        PT *p = &tab[i];
        if (p == self || p->st != T_RUN || (p->foreign && !p->parked)) continue;
        if (!best || p->t->priority < best->t->priority || (p->t->priority == best->t->priority && p->seq < best->seq)) best = p;
    }
    return best;
}

/* the current thread has already changed its own state (waiting/suspended/dead) or stays runnable (yield) */
static int reschedule(PT *self)
{
    if (self == &fallback_pt) return 0;
    PT *n = pick(self);
    if (!n) {
        if (self->st == T_RUN) return 0;
        host_log("OS threads: deadlock (no runnable thread), thread %p state %d", (void *)self->t, self->st);
        if (self->st == T_DEAD) return 0;
        self->st = T_RUN;   /* let the caller carry on rather than hang the host */
        return 0;
    }
    if (self->st == T_RUN) self->seq = ++seqno;   /* round robin among equals */
    self->t->state = (self->st == T_RUN) ? OS_THREAD_STATE_READY : (self->st == T_DEAD ? OS_THREAD_STATE_MORIBUND : OS_THREAD_STATE_WAITING);
    n->t->state = OS_THREAD_STATE_RUNNING;
    self->parked = 1;
    co_switch(n->co);
    self->parked = 0;
    self->t->state = OS_THREAD_STATE_RUNNING;
    return 1;
}

static void maybe_preempt(PT *woken)
{
    PT *me = cur();
    if (woken != me && woken->st == T_RUN && woken->t->priority < me->t->priority) reschedule(me);
}

static void dead_exit(void)
{
    /* Cannot return from a libco entry point; wake a parked foreign thread or abort. */
    for (int i = 0; i < MAXT; i++) {
        if (tab[i].st != T_FREE && tab[i].foreign && tab[i].parked) {
            tab[i].st = T_RUN;
            tab[i].t->state = OS_THREAD_STATE_RUNNING;
            co_switch(tab[i].co);
        }
    }
    host_request_quit();
    abort();
}

static void trampoline(void)
{
    PT *p = find_co(co_active());
    p->t->state = OS_THREAD_STATE_RUNNING;
    p->t->val = p->fn(p->arg);
    p->st = T_DEAD;
    p->t->state = OS_THREAD_STATE_MORIBUND;
    while (reschedule(p)) {}
    dead_exit();
}

BOOL OSCreateThread(OSThread *t, void *(*f)(void *), void *p, void *stack, u32 sz, s32 prio, u16 attr)
{
    if (!t || !f) return FALSE;
    PT *e = NULL;
    for (int i = 0; i < MAXT; i++) {
        /* creating over an OSThread that still has an entry (dead, or left suspended by an unloaded overlay whose memory was reused) replaces it, as on the
         * console: find_t() would otherwise resume the old coroutine, and its stack would leak */
        if (tab[i].st != T_FREE && tab[i].owned_co && tab[i].co != co_active() && (tab[i].st == T_DEAD || tab[i].t == t)) { co_delete(tab[i].co); memset(&tab[i], 0, sizeof tab[i]); }
        if (!e && tab[i].st == T_FREE) e = &tab[i];
    }
    if (!e) { host_log("OSCreateThread: table full"); return FALSE; }
    unsigned csz = sz < 0x20000 ? 0x20000u : (sz > 0x400000u ? sz : sz * 2u);   /* host stack frames are bigger than PPC ones */
    cothread_t co = co_create(csz, trampoline);
    if (!co) { host_log("OSCreateThread: co_create failed (%u bytes)", csz); return FALSE; }
    memset(t, 0, sizeof *t);
    t->priority = t->base = prio;
    t->attr = attr;
    t->suspend = 1;
    t->state = OS_THREAD_STATE_READY;
    t->stackBase = (u8 *)stack;
    t->stackEnd = stack ? (u32 *)((u8 *)stack - sz) : NULL;
    memset(e, 0, sizeof *e);
    e->t = t; e->fn = f; e->arg = p; e->st = T_SUSP; e->owned_co = 1; e->seq = ++seqno;
    e->co = co;
    return TRUE;
}

s32 OSResumeThread(OSThread *t)
{
    if (!t) return 0;
    PT *p = find_t(t);
    if (!p) return 0;
    s32 old = t->suspend;
    if (t->suspend > 0) t->suspend--;
    if (t->suspend == 0 && p->st == T_SUSP) { p->st = T_RUN; p->seq = ++seqno; maybe_preempt(p); }
    return old;
}

s32 OSSuspendThread(OSThread *t)
{
    PT *me = cur();
    PT *p = t ? find_t(t) : me;
    if (!p) return 0;
    s32 old = p->t->suspend;
    p->t->suspend++;
    if (p->st == T_RUN) {
        p->st = T_SUSP;
        if (p == me) reschedule(me);
    }
    return old;
}

OSThread *OSGetCurrentThread(void) { return cur()->t; }

void OSYieldThread(void) { PT *me = cur(); reschedule(me); }

void OSExitThread(void *val)
{
    PT *me = cur();
    me->t->val = val;
    me->st = T_DEAD;
    me->t->state = OS_THREAD_STATE_MORIBUND;
    while (reschedule(me)) {}
    dead_exit();
}

void OSCancelThread(OSThread *t)
{
    PT *p = find_t(t);
    if (!p) return;
    PT *me = cur();
    if (p->foreign) return;
    p->st = T_DEAD;
    t->state = OS_THREAD_STATE_MORIBUND;
    if (p == me) { while (reschedule(me)) {} dead_exit(); }
    if (p->owned_co) { co_delete(p->co); p->co = NULL; p->owned_co = 0; }
    memset(p, 0, sizeof *p);   /* slot is free again (t->state stays MORIBUND for OSIsThreadTerminated) */
}

BOOL OSIsThreadTerminated(OSThread *t) { return !t || t->state == OS_THREAD_STATE_MORIBUND; }
BOOL OSIsThreadSuspended(OSThread *t) { return t && t->suspend > 0; }
OSPriority OSGetThreadPriority(OSThread *t) { return t ? t->priority : 16; }
BOOL OSSetThreadPriority(OSThread *t, OSPriority pr) { if (!t) return FALSE; t->priority = t->base = pr; return TRUE; }
void OSDetachThread(OSThread *t) { if (t) t->attr |= OS_THREAD_ATTR_DETACH; }
BOOL OSJoinThread(OSThread *t, void **val) { if (!t) return FALSE; if (val) *val = t->val; return TRUE; }
s32 OSDisableScheduler(void) { return 0; }
s32 OSEnableScheduler(void) { return 0; }
long OSCheckActiveThreads(void)
{
    long n = 0;
    for (int i = 0; i < MAXT; i++) if (tab[i].st != T_FREE && tab[i].st != T_DEAD) n++;
    return n;
}

/* ---- semaphores ---- */
void OSInitSemaphore(OSSemaphore *s, s32 count) { if (!s) return; memset(s, 0, sizeof *s); s->count = count; }
s32 OSGetSemaphoreCount(OSSemaphore *s) { return s ? s->count : 0; }

s32 OSWaitSemaphore(OSSemaphore *s)
{
    if (!s) return 0;
    s32 old = s->count;
    if (s->count > 0) { s->count--; return old; }
    PT *me = cur();
    me->st = T_WAITSEM; me->sem = s;
    reschedule(me);
    return old;
}

s32 OSTryWaitSemaphore(OSSemaphore *s)
{
    if (!s) return 0;
    s32 old = s->count;
    if (s->count > 0) s->count--;
    return old;
}

s32 OSSignalSemaphore(OSSemaphore *s)
{
    if (!s) return 0;
    s32 old = s->count;
    PT *w = NULL;
    for (int i = 0; i < MAXT; i++) {
        PT *p = &tab[i];
        if (p->st != T_WAITSEM || p->sem != s) continue;
        if (!w || p->t->priority < w->t->priority || (p->t->priority == w->t->priority && p->seq < w->seq)) w = p;
    }
    if (w) {
        w->st = (w->t->suspend > 0) ? T_SUSP : T_RUN;
        w->sem = NULL;
        w->seq = ++seqno;
        if (w->st == T_RUN) maybe_preempt(w);
    } else {
        s->count++;
    }
    return old;
}

/* ---- thread queues (OSSleepThread / OSWakeupThread: the retrace callback wakes the reset/DVD-error thread of sreset.c) ---- */
void OSSleepThread(OSThreadQueue *q)
{
    if (!q) return;
    PT *me = cur();
    me->st = T_WAITQ; me->wq = q;
    reschedule(me);
}

void OSWakeupThread(OSThreadQueue *q)
{
    if (!q) return;
    PT *best = NULL;
    for (int i = 0; i < MAXT; i++) {
        PT *p = &tab[i];
        if (p->st != T_WAITQ || p->wq != q) continue;
        p->st = (p->t->suspend > 0) ? T_SUSP : T_RUN;
        p->wq = NULL;
        p->seq = ++seqno;
        if (p->st == T_RUN && (!best || p->t->priority < best->t->priority)) best = p;
    }
    if (best) maybe_preempt(best);
}

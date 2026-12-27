/* SPDX-License-Identifier: GPL-3.0-or-later */
/* See port/include/port/lod_thread.h.  The lowest priority a user thread can have: everything else goes first. */
#include "port/lod_thread.h"

static void (*s_drain)(void);

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>

static SceUID s_sema;

static int lod_main(SceSize args, void* argp)
{
    (void)args;
    (void)argp;
    for (;;) {
        sceKernelWaitSema(s_sema, 1, 0);
        s_drain();
    }
    return 0;
}

int LodThreadStart(void (*drain)(void))
{
    SceUID tid;
    s_drain = drain;
    s_sema = sceKernelCreateSema("mp5_lod", 0, 0, 0x7FFFFFFF, 0);
    if (s_sema < 0) return 0;
    /* cores 0 to 2: idle while the game waits for the disc or for the renderer */
    tid = sceKernelCreateThread("mp5_lod", lod_main, 0xBF, 64 * 1024, 0, 0x70000, 0);
    return tid >= 0 && sceKernelStartThread(tid, 0, 0) >= 0;
}

void LodThreadKick(void) { sceKernelSignalSema(s_sema, 1); }
#else
#include <pthread.h>
#include <semaphore.h>

static sem_t s_sema;

static void* lod_main(void* arg)
{
    (void)arg;
    for (;;) {
        sem_wait(&s_sema);
        s_drain();
    }
    return 0;
}

int LodThreadStart(void (*drain)(void))
{
    pthread_t tid;
    s_drain = drain;
    return sem_init(&s_sema, 0, 0) == 0 && pthread_create(&tid, 0, lod_main, 0) == 0;
}

void LodThreadKick(void) { sem_post(&s_sema); }
#endif

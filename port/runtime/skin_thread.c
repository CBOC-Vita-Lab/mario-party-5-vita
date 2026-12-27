/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Thread side of the skinning helper: see port/include/port/skin_thread.h. */
#include <stdlib.h>
#include <stdio.h>
#include "port/skin_thread.h"
#include "port/skip_draw.h" /* PortCfgInt */

static void (*s_drain)(void);
static int s_state; /* 0 not asked, 1 running, -1 none */

#ifdef __vita__
#include <psp2/kernel/threadmgr.h>
#include <psp2/kernel/processmgr.h>
#include "../vita/src/vita_cores.h"
#include "../vita/src/vita_log.h"
#define SKIN_LOG(...) melee_vita_log_info(__VA_ARGS__)

static SceUID s_sema;

static int skin_main(SceSize args, void* argp)
{
    (void)args;
    (void)argp;
    melee_cores_place_self(MELEE_ROLE_SKIN); /* also sets the FPU mode the game thread runs with */
    if (PortCfgInt("MP5_SKIN_FLOAT", 1)) {
        /* Core 3 is also the renderer's finishing thread, which is busy most of a heavy picture (its decodes); the back end's core has idle
         * time in the same picture.  So this one runs on whichever of the two is free.  Refused by the kernel: it stays on core 3. */
        const int r = sceKernelChangeThreadCpuAffinityMask(sceKernelGetThreadId(), 0x80000 | 0x20000);
        SKIN_LOG("[skin] cores 1+3: %s (0x%08X)", r < 0 ? "refused, core 3 only" : "ok", (unsigned)r);
    }
    for (;;) {
        sceKernelWaitSema(s_sema, 1, NULL);
        s_drain();
    }
    return 0;
}

static int start(void)
{
    SceUID tid;
    if (!PortCfgInt("MP5_SKIN_WORKER", 1) || !melee_cores_role_wants_core3(MELEE_ROLE_SKIN) || !melee_cores_probe_fourth())
        return 0;
    s_sema = sceKernelCreateSema("mp5_skin", 0, 0, 0x7FFFFFFF, NULL);
    if (s_sema < 0)
        return 0;
    tid = sceKernelCreateThread("mp5_skin", skin_main, melee_cores_priority(MELEE_ROLE_SKIN), 64 * 1024, 0,
        melee_cores_mask(MELEE_ROLE_SKIN), NULL);
    if (tid < 0 || sceKernelStartThread(tid, 0, NULL) < 0)
        return 0;
    return 1;
}

void SkinThreadKick(void) { sceKernelSignalSema(s_sema, 1); }
void SkinThreadNap(void) { sceKernelDelayThread(30); }
unsigned SkinThreadUs(void) { return sceKernelGetProcessTimeLow(); }
#else
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <unistd.h>
#define SKIN_LOG(...) (fprintf(stderr, __VA_ARGS__), fputc('\n', stderr))

static sem_t s_sema;

static void* skin_main(void* arg)
{
    (void)arg;
    for (;;) {
        sem_wait(&s_sema);
        s_drain();
    }
    return NULL;
}

static int start(void)
{
    pthread_t tid;
    if (!PortCfgInt("MP5_SKIN_WORKER", 0) || sem_init(&s_sema, 0, 0) != 0)
        return 0;
    return pthread_create(&tid, NULL, skin_main, NULL) == 0;
}

void SkinThreadKick(void) { sem_post(&s_sema); }
void SkinThreadNap(void) { usleep(30); }
unsigned SkinThreadUs(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (unsigned)t.tv_sec * 1000000u + (unsigned)(t.tv_nsec / 1000);
}
#endif

void SkinThreadLog(unsigned frames, unsigned jobs, unsigned byGame, unsigned waits, unsigned waitUs, unsigned passUs)
{
    SKIN_LOG("[skin] %u frames: jobs=%u by-game=%u waits=%u waitus=%u passus=%u", frames, jobs, byGame, waits, waitUs, passUs);
}

void SkinThreadLogVerify(unsigned jobs, unsigned kb, unsigned badBytes)
{
    SKIN_LOG("[skin] verify: %u passes, %u KiB compared, %u bytes differ", jobs, kb, badBytes);
}

void SettleThreadLog(const char *line)
{
    SKIN_LOG("%s", line);
}

int SkinThreadStart(void (*drain)(void))
{
    if (!s_state) {
        s_drain = drain;
        s_state = start() ? 1 : -1;
        SKIN_LOG("[skin] helper thread %s", s_state > 0 ? "on" : "off (skinning in place)");
    }
    return s_state > 0;
}

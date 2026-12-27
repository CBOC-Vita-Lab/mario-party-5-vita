/* SPDX-License-Identifier: GPL-3.0-or-later
 * MP5_PROF: per-system timing (the role of Melee HD's SIMPROF / HSD_PROF), for the first Vita run and for the host.
 * TARGET_PC test/host builds only: with MELEE_VITA_RELEASE every macro is empty and port/runtime/prof.c compiles to nothing.
 * Switch (runtime): MP5_PROF=1 in the environment (host) or in config.txt (Vita; vita_config.c puts MP5_* keys into the environment).
 * Off at runtime = one load and one branch per macro.  Output: one "[prof]" line per second (see port/reports/tk_prof.md).
 * Phase times are EXCLUSIVE (a nested phase takes its time out of its parent), so they add up to the frame time. Process times are
 * INCLUSIVE (everything that ran while that process owned the scheduler). Layer times are inclusive.
 * Timer: clock_gettime(CLOCK_MONOTONIC) on the host, sceKernelGetProcessTimeWide on the Vita. */
#ifndef MP5_PORT_PROF_H
#define MP5_PORT_PROF_H
#if defined(TARGET_PC) && !defined(MELEE_VITA_RELEASE)
#define MP5_PROF 1
#ifdef __cplusplus
extern "C" {
#endif
#include "port/prof_phase.h"


extern int g_mp5_prof_on;
void PortProfInit(void);
void PortProfBegin(int phase);
void PortProfEnd(int phase);
void PortProfFrameBegin(int ovl);            /* start of one main-loop iteration (after PortFrameBegin); ovl = current overlay id */
void PortProfFrameEnd(void);                 /* end of it (before PortFrameEnd); prints the once-per-second line */
void PortProfProcCreate(void *process, void (*func)(void));   /* HuPrcCreate: remember the entry function of a process */
unsigned long long PortProfProcBegin(void *process);          /* HuPrcCall: before the switch into a process; returns the start tick */
void PortProfProcEnd(void *process, unsigned long long t0);   /* after it yielded or ended */
void PortProfLayerBegin(int layer);
void PortProfLayerEnd(int layer);
void PortProfModelDrawn(void);

/* Complete statements with braces: written WITHOUT a trailing semicolon at the call site, so that they can be defined empty for the GameCube build (include/game/prof_hook.h) and leave no token behind. */
#define PROF_BEGIN(id) { if (g_mp5_prof_on) PortProfBegin(id); }
#define PROF_END(id) { if (g_mp5_prof_on) PortProfEnd(id); }
#define PROF_LAYER_BEGIN(l) { if (g_mp5_prof_on) PortProfLayerBegin(l); }
#define PROF_LAYER_END(l) { if (g_mp5_prof_on) PortProfLayerEnd(l); }
#define PROF_MODEL_DRAWN() { if (g_mp5_prof_on) PortProfModelDrawn(); }
#define PROF_PROC_CREATE(p, f) { if (g_mp5_prof_on) PortProfProcCreate((p), (f)); }
#define PROF_PROC_RUN(p, stmt) { unsigned long long profT0_ = g_mp5_prof_on ? PortProfProcBegin(p) : 0; stmt; if (g_mp5_prof_on) PortProfProcEnd((p), profT0_); }
#ifdef __cplusplus
}
#endif
#else
#define PROF_BEGIN(id)
#define PROF_END(id)
#define PROF_LAYER_BEGIN(l)
#define PROF_LAYER_END(l)
#define PROF_MODEL_DRAWN()
#define PROF_PROC_CREATE(p, f)
#define PROF_PROC_RUN(p, stmt) { stmt; }
#define PortProfInit() ((void)0)
#define PortProfFrameBegin(ovl) ((void)0)
#define PortProfFrameEnd() ((void)0)
#endif
#endif

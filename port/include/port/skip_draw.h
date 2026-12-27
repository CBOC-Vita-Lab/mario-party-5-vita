/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Undrawn steps (port/runtime/skip_draw.c): a late game runs the whole logic step and leaves the picture out.
 *
 * On an undrawn step everything that changes state still runs (motion, texture animation, sprite animation, particle and layer hooks,
 * material hooks, wipe counters).  Left out: the plain models' draw walk, their skinning, plain sprites, the debug font, the display
 * copy.  What hooks still send to GX is dropped by the front end (no draws, no EFB copies).  Drawing choices are local: netplay
 * stays lockstep.
 * Switches: MP5_PACE_EVEN=0 the picture rate follows the cost step by step, as before (skipctl.h); MP5_SKIP_DRAW=0 off; MP5_SKIP_SKIN=0 skin models on undrawn steps too; MP5_SKIP_FORCE=n (tests) draw one step in n. */
#ifndef PORT_SKIP_DRAW_H
#define PORT_SKIP_DRAW_H

extern int gPortDrawSkip;       /* 1 while the running step is not drawn */
extern int gPortSkipSkin;       /* 1 while it also leaves the skinning out */
extern int gPortPhotos;         /* set by m505 while it takes its photos of the screen: until they are all taken every step is drawn */
#define PORT_FORCED_PHOTOS 2    /* PortDrawStepDecide's forced: such a step.  The copies behind the water come after the photos and may be reused */
#define PortDrawSkipping() (gPortDrawSkip)

int PortDrawEnabled(void);      /* MP5_SKIP_DRAW (or MP5_SKIP_FORCE) is on */
/* after the logic, before anything is drawn.  overlay = the current overlay; forced = the game needs this step's picture */
void PortDrawStepDecide(int overlay, int forced);
void PortDrawStepEnd(void);     /* end of the step: the front end draws again */
void PortDrawRequire(int steps);/* the next `steps` steps are drawn (a capture of the screen is coming) */
void PortDrawStatsTake(unsigned* drawn, unsigned* undrawn); /* counts since the last call */

typedef struct PortCadence {
    int even;                         /* MP5_PACE_EVEN */
    int level;                        /* undrawn steps per drawn one the pattern aims at */
    unsigned changes, slips, queued;  /* totals; queued: pictures left out because enough were under way */
    int fails;                        /* tries at a higher rate that failed in this scene */
    unsigned wait_us;                 /* the game thread waits this long per picture for the front end */
    unsigned drawn_us, undrawn_us, cpu_us, gpu_us;   /* measured: the two kinds of step; slowest renderer thread and GPU per picture */
} PortCadence;
void PortDrawCadence(PortCadence* out);
int PortDrawEven(void);

/* platform hooks (weak defaults in skip_draw.c: the host has no clock to be late against) */
int PortPaceBehind(void);             /* refreshes passed beyond the one the running step was due on */
int PortPaceDrain(void);              /* 1 once: pictures wait for the panel longer than they need, one can be left out */
unsigned PortPaceWaitUs(void);        /* game thread: waited for the renderer since the start (us, may wrap) */
int PortPaceAhead(void);              /* pictures between the display copy and the panel (0 = not known) */
int PortPaceStages(unsigned us[4]);   /* sums since the start: front end, finisher, back end, GPU (us, may wrap); 0 = not measured here */
unsigned PortPaceLastWorkUs(void);    /* cost of the step before this one */
int PortCfgInt(const char* name, int def);

#endif

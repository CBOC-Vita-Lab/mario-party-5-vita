#ifndef _GAME_ENVELOPE_EXEC_H
#define _GAME_ENVELOPE_EXEC_H

#include "game/hsfformat.h"
#ifdef TARGET_PC
#include "dolphin/gx.h" /* GXColor */
#endif

void InitEnvelope(HSFDATA *arg0);
void EnvelopeProc(HSFDATA *arg0);
void InitVtxParm(HSFDATA *arg0);

extern HuVecF *Vertextop;

#ifdef TARGET_PC
/* Skinning on a helper thread (EnvelopeExec.c, "job queue"). */
extern int Hu3DSkinAsync;              /* set by Hu3DExec's main loop around EnvelopeProc: that call may queue its vertex pass */
void Hu3DSkinJoin(void);               /* every queued pass is finished */
void Hu3DSkinJoinModel(HSFDATA *hsf);  /* ... if this model's (matrix block's) pass is among them */
int Hu3DSkinPending(HSFDATA *hsf);     /* queued and not yet joined */
void Hu3DSkinFrameEnd(void);           /* end of Hu3DExec: join, statistics */

/* MP5_LAZY_SETTLE (hsfman.c): Hu3DExec waits for the last picture only before the first thing that can rewrite what the renderer's
 * front end still reads.  Hu3DSettle is that wait; it does nothing once done and outside Hu3DExec. */
enum {
    HU3D_SETTLE_SHAPE, HU3D_SETTLE_CLUSTER, HU3D_SETTLE_SKIN, HU3D_SETTLE_LAYERHOOK, HU3D_SETTLE_MODELHOOK,
    HU3D_SETTLE_MATHOOK, HU3D_SETTLE_TIMINGHOOK, HU3D_SETTLE_SPRFUNC, HU3D_SETTLE_DRAWDONE, HU3D_SETTLE_PARTHOOK, HU3D_SETTLE_END, HU3D_SETTLE_MAX
};
void Hu3DSettle(int reason);
extern const void *Hu3DSettleHookPtr; /* the hook about to be waited for (MP5_PERF line) */
/* A layer or model hook that writes nothing the front end reads (no vertex, texture or display list memory) and reads no skinned
 * vertices: neither the wait nor the skinning join is made for it. */
void Hu3DQuietHookAdd(const void *hook);
int Hu3DQuietHook(const void *hook);
/* a model hook that draws, and draws nothing while idle(modelP) is true: it is not called then.  Such a hook changes no state of the game,
 * so it is not called on undrawn steps either (MP5_HOOK_IDLE=0: always called). */
struct Hu3DModel_s;
typedef int (*HU3DHOOKIDLE)(const struct Hu3DModel_s *modelP);
void Hu3DHookIdleSet(const void *hook, HU3DHOOKIDLE idle);
int Hu3DHookIdle(const struct Hu3DModel_s *modelP);
/* for idle(): is the ball outside the view being drawn?  World places. */
int Hu3DWorldBallOut(const HuVecF *pos, float radius);
int Hu3DCamLazy(void);                   /* MP5_CAM_LAZY (hsfman.c): the views of one picture are not waited for one by one */
void Hu3DCamSync(void);                  /* before writing what an earlier view of this picture was drawn with */
int Hu3DHookPlain(const void *hook);     /* such a hook: it leaves projection, viewport, scissor and the camera alone */
/* the same for the boards' own particle drawers: vertex and st buffers (num quads) and two colour arrays.  Alloc returns NULL (no
 * room, or off); Pick then makes the wait, and otherwise points at this step's buffers (col NULL: use the particle data). */
void *Hu3DPartPairAlloc(s32 num, struct Hu3DModel_s *modelP, const void *draw);
void Hu3DPartPairPick(void *pair, s32 num, HuVecF **vtx, HuVec2f **st, GXColor **col);
void Hu3DPartWrote(const void *p, u32 size); /* in place of DCFlushRange for vertices, sts and colours (hsfanim.c, MP5_PART_IDLE) */
int Hu3DPartDoubleOn(void);              /* MP5_PART_DOUBLE (hsfanim.c): particle drawers use parity-picked buffers */
extern int Hu3DLazyOn;                 /* the skinning passes must then wait for the front end themselves */
#endif

#endif

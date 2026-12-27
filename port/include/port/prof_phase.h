/* SPDX-License-Identifier: GPL-3.0-or-later
 * Phase ids of MP5_PROF (port/prof.h) and the two words the Vita sampler reads. No TARGET_PC dependency: vita_sampler.cpp includes this file alone. */
#ifndef MP5_PORT_PROF_PHASE_H
#define MP5_PORT_PROF_PHASE_H
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
    PROF_FRAME = 0,   /* root: the residual is "other" (frame loop glue, pad, wipe, ...) */
    PROF_PRE,         /* HuSysBeforeRender, Hu3DPreProc, HuPadRead, pfClsScr */
    PROF_LOGIC,       /* HuPrcCall: every game process */
    PROF_GAMEMES,     /* GameMesExec */
    PROF_EXEC3D,      /* Hu3DExec itself: cameras, layer loops, culling, matrix setup, Hu3DMotionNext */
    PROF_MOTION,      /* motion + shape + cluster + envelope (skin) per model, inside Hu3DExec */
    PROF_DRAW,        /* Hu3DDraw of every model (display lists / GX state), inside Hu3DExec */
    PROF_POST,        /* Hu3DDrawPost (translucent sort + draw) */
    PROF_HOOK,        /* layer hooks (Hu3DLayerHook callbacks: particles, board overlays, ...) */
    PROF_SHADOW,      /* shadow + reflection render passes (Hu3DShadowExec, Hu3DReflectModelExec) */
    PROF_SPR,         /* HuSprExec (back + front) */
    PROF_WIPE,        /* HuDvdErrorWatch + WipeExecAlways */
    PROF_FONTS,       /* pfDrawFonts */
    PROF_AUDIO,       /* msmMusFdoutEnd (the mixer itself runs on its own thread) */
    PROF_GXSUB,       /* HuSysDoneRender: GXDrawDone / hand-over to the vgx threads (stall on the Vita) */
    PROF_PACE,        /* PortFrameBegin + PortFrameEnd: pacing and host glue (outside the frame) */
    PROF_N
} ProfPhase;
extern volatile unsigned g_mp5_prof_phase;   /* the phase now running + 1 (0 = none); set only while MP5_PROF / MP5_SAMPLER switched the phases on */
int PortProfOvl(void);                       /* overlay id of the current picture, -1 before the first one */
#ifdef __cplusplus
}
#endif
#endif

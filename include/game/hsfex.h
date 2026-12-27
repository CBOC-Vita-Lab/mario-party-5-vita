#ifndef _GAME_HSFEX_H
#define _GAME_HSFEX_H

#include "dolphin.h"
#include "humath.h"
#include "game/hu3d.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct CamMotionWork_s {
    float time;
    float dist;
    float fov;
    HuVecF pos;
    HuVecF up;
    HuVecF target;
} CAMMOTIONWORK;

void CamMotionEx2(HU3DMODELID modelId, s16 cameraBit, float maxTime, s16 mode);
void CamMotionEx(HU3DMODELID modelId, s16 cameraBit, HuVecF *pos, HuVecF *up, HuVecF *target, float maxTime, s16 mode);
int CamMotionExPathGet(HU3DMODELID modelId, s16 stepSpeed, float maxTime, s16 mode, CAMMOTIONWORK **workBuf, int *stepMax);
void CamMotionExPath(s16 cameraBit, CAMMOTIONWORK *workBuf, int num);
float InterpolateBMLine(float *p1, float *p2, float time);
#if !(defined(__MWERKS__) && defined(HU_ORIG_Hu3D_NOPROTO))
void Hu3D2Dto3D(HuVecF *src, s16 cameraBit, HuVecF *dst);
#endif
#if defined(__MWERKS__) && defined(HU_ORIG_Hu3D_NOPROTO)
/* original has no prototype: implicit int, no argument conversion */
#elif defined(__MWERKS__) && defined(HU_ORIG_Hu3D3Dto2D_u16)
void Hu3D3Dto2D(HuVecF *src, u16 cameraBit, HuVecF *dst);
#else
void Hu3D3Dto2D(HuVecF *src, s16 cameraBit, HuVecF *dst);
#endif
void Hu3DMtxTransGet(Mtx src, HuVecF *dst);
void Hu3DMtxRotGet(Mtx src, HuVecF *dst);
void Hu3DMtxScaleGet(Mtx src, HuVecF *dst);

#ifdef __cplusplus
}
#endif

#endif

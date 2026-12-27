#ifndef _M562DLL_EFFECT_H
#define _M562DLL_EFFECT_H

#include "dolphin.h"
#include "game/hu3d.h"

typedef struct M562ColObj_s {
    /* 0x00 */ s16 id;
    /* 0x04 */ s32 flag;
    /* 0x08 */ s32 user;
    /* 0x0C */ Vec pos;
    /* 0x18 */ float radius;
} M562ColObj; // size 0x1C

typedef void (*M562ColCallback)(M562ColObj *a, M562ColObj *b);

typedef struct M562ColArray_s {
    /* 0x00 */ u16 count;
    /* 0x04 */ M562ColObj *data;
} M562ColArray;

typedef struct M562ColList_s {
    /* 0x00 */ M562ColArray arr;
    /* 0x08 */ M562ColCallback callback;
    /* 0x0C */ s16 max;
} M562ColList; // size 0x10

typedef struct M562SweepEvent_s {
    /* 0x00 */ u16 type;
    /* 0x04 */ float value;
    /* 0x08 */ M562ColObj *obj;
} M562SweepEvent; // size 0xC

typedef struct M562SweepList_s {
    /* 0x00 */ u16 count;
    /* 0x04 */ M562SweepEvent *data;
} M562SweepList;

typedef struct M562EffectParam_s {
    /* 0x00 */ u32 flags;
    /* 0x04 */ GXColor colorStart;
    /* 0x08 */ GXColor colorEnd;
    /* 0x0C */ Vec vel;
    /* 0x18 */ Vec speedDecay;
    /* 0x24 */ float accelY;
    /* 0x28 */ float unk28;
    /* 0x2C */ float scaleDecay;
    /* 0x30 */ float alphaStep;
    /* 0x34 */ float colorStep;
} M562EffectParam; // size 0x38

void fn_1_2CD6C(M562ColList *list, s16 max);
void fn_1_2CDE8(M562ColList *list);
void fn_1_2CE3C(M562ColList *list, M562ColCallback callback);
void fn_1_2CE44(M562ColList *list);
void fn_1_2CE8C(M562ColList *list, s16 id, s32 flag, Vec *pos, float radius, s32 user);
void fn_1_2DB24(void);
void fn_1_2DB74(void);
void fn_1_2DC08(s16 arg0, Vec *pos, s16 type);
s16 fn_1_2E600(s16 arg0, float x, float y, float z, float life, M562EffectParam *param);
void fn_1_2E8A4(void);
void fn_1_2EB08(void);

#endif

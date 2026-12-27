#ifndef _M561DLL_H
#define _M561DLL_H

#include "string.h"
#include "game/hsfex.h"
#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/frand.h"
#include "game/flag.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "game/charman.h"
#include "game/printfunc.h"
#include "game/process.h"

#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Per-player work (OMOBJ.data of the objects in group 0), size 0xAC
typedef struct M561Player_s {
    /* 0x00 */ s16 motNo;
    /* 0x04 */ char unk4[0x10];
    /* 0x14 */ s32 no;
    /* 0x18 */ s32 charNo;
    /* 0x1C */ s32 padNo;
    /* 0x20 */ u32 input;
    /* 0x24 */ s32 state;
    /* 0x28 */ s32 timer;
    /* 0x2C */ HuVecF pos;
    /* 0x38 */ float scale;
    /* 0x3C */ HuVecF *target;
    /* 0x40 */ HuVecF prevPos;
    /* 0x4C */ HuVecF rot;
    /* 0x58 */ float baseY;
    /* 0x5C */ float jumpAngle;
    /* 0x60 */ float jumpDist;
    /* 0x64 */ HuVecF dir;
    /* 0x70 */ HuVecF step;
    /* 0x7C */ s32 lane;
    /* 0x80 */ s32 inputDone;
    /* 0x84 */ s32 out;
    /* 0x88 */ s32 dif;
    /* 0x8C */ char unk8C[4];
    /* 0x90 */ s32 aiRange;
    /* 0x94 */ s32 aiTimer;
    /* 0x98 */ s32 pathIdx;
    /* 0x9C */ float pathTime;
    /* 0xA0 */ s32 waitTimer;
    /* 0xA4 */ s32 waitMax;
    /* 0xA8 */ float rotVel;
} M561Player;

// Controller / boss work (OMOBJ.data of the object in group 1), size 0x60
typedef struct M561Boss_s {
    /* 0x00 */ s16 mdl;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF vel;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ float rotSpeed;
    /* 0x2C */ s32 motNo;
    /* 0x30 */ s32 state;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 pathIdx;
    /* 0x3C */ float pathTime;
    /* 0x40 */ float prevMotTime;
    /* 0x44 */ s32 parMdl[2];
    /* 0x4C */ s32 curLane;
    /* 0x50 */ s32 prevLane;
    /* 0x54 */ s32 turnCnt;
    /* 0x58 */ s32 hitL;
    /* 0x5C */ s32 hitR;
} M561Boss;

// effect.c
void fn_1_8AE8(void);
void fn_1_8B38(void);
void fn_1_8BCC(s16 arg0, HuVecF *arg1);
void fn_1_9464(void);

#endif

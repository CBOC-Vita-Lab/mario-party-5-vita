#ifndef _M535DLL_H
#define _M535DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/charman.h"
#include "game/memory.h"
#include "game/process.h"
#include "game/init.h"
#include "game/sprite.h"
#include "game/audio.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/data.h"

// Per-player work (OMOBJ::data of the lbl_1_bss_826C objects)
typedef struct M535Work_s {
    /* 0x00 */ s32 idx;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ s32 motion; // motion/pose index
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 padNo; // -1: cpu
    /* 0x14 */ s32 dif;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 timer;
    /* 0x28 */ f32 posX;
    /* 0x2C */ f32 posZ;
    /* 0x30 */ f32 posY;
    /* 0x34 */ f32 timerF;
    /* 0x38 */ s32 target;
    /* 0x3C */ s32 rank;
    /* 0x40 */ s32 jumpTime;
    /* 0x44 */ f32 jumpY;
    /* 0x48 */ f32 jumpVy;
    /* 0x4C */ s32 jumpDur;
    /* 0x50 */ s32 shockTimer;
    /* 0x54 */ s32 aiTime;
    /* 0x58 */ s32 aiState;
    /* 0x5C */ s32 aiTarget;
    /* 0x60 */ s32 bumpTimer;
    /* 0x64 */ s32 aiMode;
    /* 0x68 */ s32 aiWait;
    /* 0x6C */ f32 dustX[30];
    /* 0xE4 */ f32 dustY[30];
    /* 0x15C */ f32 dustZ[30];
    /* 0x1D4 */ f32 dustScale[30];
    /* 0x24C */ s32 dustAlpha[30];
    /* 0x2C4 */ s32 dustTime[30];
    /* 0x33C */ s32 dustWait;
} M535Work;

#endif

#ifndef _M559DLL_H
#define _M559DLL_H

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

// Per-player work (size 0x8C)
typedef struct M559Player_s {
    /* 0x00 */ s16 motNo;
    /* 0x02 */ char unk2[0x10];
    /* 0x12 */ HU3DMODELID shadowMdl;
    /* 0x14 */ s32 no;
    /* 0x18 */ s32 charNo;
    /* 0x1C */ s32 padNo;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 timer;
    /* 0x28 */ HuVecF pos;
    /* 0x34 */ HuVecF prevPos;
    /* 0x40 */ HuVecF rot;
    /* 0x4C */ float speed;
    /* 0x50 */ HuVecF vel;
    /* 0x5C */ float saveRotY;
    /* 0x60 */ float stkX;
    /* 0x64 */ float stkY;
    /* 0x68 */ s32 out;
    /* 0x6C */ s32 dif;
    /* 0x70 */ s32 aiState;
    /* 0x74 */ HuVecF target;
    /* 0x80 */ s32 aiTimer;
    /* 0x84 */ s32 aiWait;
    /* 0x88 */ s32 aiWaitMax;
} M559Player;

#endif

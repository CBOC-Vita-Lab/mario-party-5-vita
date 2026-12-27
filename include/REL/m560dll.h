#ifndef _M560DLL_H
#define _M560DLL_H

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

// Per-player work (size 0x98)
typedef struct M560Player_s {
    /* 0x00 */ s16 motNo;
    /* 0x04 */ char unk4[0x10];
    /* 0x14 */ s32 no;
    /* 0x18 */ s32 charNo;
    /* 0x1C */ s32 padNo;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 state;
    /* 0x28 */ s32 timer;
    /* 0x2C */ HuVecF pos;
    /* 0x38 */ HuVecF prevPos;
    /* 0x44 */ HuVecF rot;
    /* 0x50 */ char unk50[0x10];
    /* 0x60 */ s32 itemIdx;
    /* 0x64 */ s32 hitCnt;
    /* 0x68 */ s32 done;
    /* 0x6C */ s32 hit;
    /* 0x70 */ HU3DMODELID mdlBase;
    /* 0x72 */ HU3DMODELID mdlLamp;
    /* 0x74 */ HU3DMODELID mdlHook;
    /* 0x76 */ HU3DMODELID mdlItem[7];
    /* 0x84 */ HU3DMODELID mdlFx[2];
    /* 0x88 */ s32 dif;
    /* 0x8C */ s32 aiRange;
    /* 0x90 */ s32 aiTimer;
    /* 0x94 */ s32 aiWait;
} M560Player;

// Boss work (size 0x3C)
typedef struct M560Boss_s {
    /* 0x00 */ s32 timer;
    /* 0x04 */ s16 mdl;
    /* 0x08 */ HuVecF pos;
    /* 0x14 */ HuVecF rot;
    /* 0x20 */ float unk20;
    /* 0x24 */ float unk24;
    /* 0x28 */ float speed;
    /* 0x2C */ float motTime;
    /* 0x30 */ s32 motNo;
    /* 0x34 */ s32 state;
    /* 0x38 */ s32 parMdl;
} M560Boss;

// effect.c
void fn_1_668C(void);
void fn_1_66DC(void);
void fn_1_6770(s16 arg0, HuVecF *arg1);
void fn_1_7008(void);

#endif

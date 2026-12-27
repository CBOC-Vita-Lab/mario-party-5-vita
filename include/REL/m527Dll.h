#ifndef _M527DLL_H
#define _M527DLL_H

#include "dolphin.h"

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/hu3d.h"
#include "game/esprite.h"
#include "game/audio.h"
#include "game/flag.h"
#include "game/charman.h"
#include "game/memory.h"
#include "game/process.h"


// Per-character work (OMOBJ::data), size 0x6C
typedef struct M527Work_s {
    /* 0x00 */ s32 idx;
    /* 0x04 */ s32 playerNo;
    /* 0x08 */ s32 charKind;
    /* 0x0C */ s32 charNo;
    /* 0x10 */ s32 padNo;
    /* 0x14 */ s32 dif;
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 mode;
    /* 0x34 */ s32 timer;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ s32 aiState;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ f32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ s32 unk64;
    /* 0x68 */ s16 lightId;
    /* 0x6A */ s16 pad6A;
} M527Work;

#endif

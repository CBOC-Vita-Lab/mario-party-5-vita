#ifndef _M562DLL_TYPES_H
#define _M562DLL_TYPES_H

// Sub-object layouts that M562Work (include/REL/m562dll.h) does not type yet. Written by the worker of
// the main/player/koopa/fire units; every field sits at its exact offset.

#include "dolphin.h"
#include "REL/m562dll.h"

// Input block embedded in M562Player at +0x6C (player.c)
typedef struct M562PlayerInput_s {
    /* 0x00 */ char unk0[8];
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s8 stickX;
    /* 0x11 */ s8 stickY;
} M562PlayerInput;

// Bowser boss object at M562Work+0x3C4 (koopaboss.c); overlaps the koopa area of M562Work
typedef struct M562Boss_s {
    /* 0x00 */ char unk0[0x20];
    /* 0x20 */ s16 modelId;
    /* 0x22 */ char unk22[0x30];
    /* 0x52 */ s16 unk52;
    /* 0x54 */ s32 unk54;       // stored as a word (stw) by the original
    /* 0x58 */ Vec pos;
    /* 0x64 */ Vec rot;
    /* 0x70 */ char unk70[0x10];
} M562Boss;

#define M562_BOSS(w) ((M562Boss *)((char *)(w) + 0x3C4))
#define M562_PLAYER_INPUT(w) ((M562PlayerInput *)((char *)&(w)->player + 0x6C))

#endif

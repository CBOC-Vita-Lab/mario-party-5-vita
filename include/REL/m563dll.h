#ifndef _M563DLL_H
#define _M563DLL_H

#include "dolphin.h"

// Per-player work (OMOBJ.data of the objects in group 0), size 0xB0
typedef struct M563Player_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 charNo;
    /* 0x08 */ s32 score;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u32 oldGroundAttr;
    /* 0x30 */ u32 groundAttr;
    /* 0x34 */ float oldVelY;
    /* 0x38 */ float velY;
    /* 0x3C */ s32 waveTimer;
    /* 0x40 */ char unk40[4];
    /* 0x44 */ s16 mot[5];
    /* 0x4E */ s16 motNo;
    /* 0x50 */ s16 stepFx;
    /* 0x52 */ char unk52[0xA];
    /* 0x5C */ s16 scoreWin;
    /* 0x5E */ char unk5E[2];
    /* 0x60 */ struct MgScore_s *scoreSpr;
    /* 0x64 */ s16 espId;
    /* 0x66 */ char unk66[2];
    /* 0x68 */ s32 aiState;
    /* 0x6C */ s32 dif;
    /* 0x70 */ Vec target;
    /* 0x7C */ float searchRange;
    /* 0x80 */ s32 targetIdx;
    /* 0x84 */ s32 searchWaitMax;
    /* 0x88 */ s32 searchWait;
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ char unk90[8];
    /* 0x98 */ s32 stkX;
    /* 0x9C */ s32 stkY;
    /* 0xA0 */ s32 btnDown;
    /* 0xA4 */ s32 btn;
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
} M563Player;

// Falling item work, size 0x68
typedef struct M563Item_s {
    /* 0x00 */ s32 slot;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 state;
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec dest;
    /* 0x24 */ Vec rot;
    /* 0x30 */ Vec vel;
    /* 0x3C */ s32 value;
    /* 0x40 */ s32 active;
    /* 0x44 */ s32 isBonus;
    /* 0x48 */ float phase;
    /* 0x4C */ char unk4C[4];
    /* 0x50 */ s32 side;
    /* 0x54 */ s32 idxA;
    /* 0x58 */ s32 idxB;
    /* 0x5C */ Vec spawn;
} M563Item;

// Duck-pair work (group 5 object), size 0x50
typedef struct M563Duck_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec mdlPos;
    /* 0x24 */ Vec mdlRot;
    /* 0x30 */ s16 modelC;
    /* 0x32 */ s16 modelD;
    /* 0x34 */ s16 modelL;
    /* 0x36 */ s16 modelR;
    /* 0x38 */ s32 motNo[2];
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 lastState;
    /* 0x48 */ s32 timer;
    /* 0x4C */ char unk4C[4];
} M563Duck;

// Score popup work, size 0x10
typedef struct M563Fx_s {
    Vec pos;
    s32 type;
} M563Fx;

typedef struct M563Node_s {
    /* 0x0 */ u16 key;
    /* 0x2 */ s16 val;
    /* 0x4 */ struct M563Node_s *prev;
    /* 0x8 */ struct M563Node_s *next;
} M563Node;

typedef struct M563ModelCache_s {
    u32 dataNum;
    s16 mdlId;
} M563ModelCache;

#endif

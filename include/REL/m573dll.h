#ifndef _M573DLL_H
#define _M573DLL_H

#include "game/hu3d.h"
#include "game/object.h"

// Per-player work (omobj->data of the 4 player objects), size 0x90
typedef struct M573Player_s {
    /* 0x00 */ s16 motion;
    /* 0x04 */ char unk4[0xC];
    /* 0x10 */ s32 no;
    /* 0x14 */ s32 charNo;
    /* 0x18 */ s32 padNo;
    /* 0x1C */ s32 score;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 timer;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec prevPos;
    /* 0x40 */ Vec oldPos;
    /* 0x4C */ Vec rot;
    /* 0x58 */ float speed;
    /* 0x5C */ Vec vel;
    /* 0x68 */ float stickX;
    /* 0x6C */ float stickY;
    /* 0x70 */ s32 dif;
    /* 0x74 */ s32 aiState;
    /* 0x78 */ Vec target;
    /* 0x84 */ s32 aiTimer;
    /* 0x88 */ s32 aiWait;
    /* 0x8C */ s32 aiTimer2;
} M573Player;

// Board item (coin / bag) work, size 0x38
typedef struct M573Item_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec scale;
    /* 0x24 */ s32 type;
    /* 0x28 */ s32 idx;
    /* 0x2C */ s32 taken;
    /* 0x30 */ s32 timer;
    /* 0x34 */ s32 playerNo;
} M573Item;

// Delayed coin spawner work, size 0x18
typedef struct M573Pop_s {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 playerNo;
    /* 0x0C */ Vec pos;
} M573Pop;

// Flying coin work, size 0x48
typedef struct M573Coin_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec target;
    /* 0x2C */ Vec vel;
    /* 0x38 */ Vec screen;
    /* 0x44 */ s32 playerNo;
} M573Coin;

// Boss (stage host) work, size 0xB0
typedef struct M573Boss_s {
    /* 0x00 */ s16 model;
    /* 0x04 */ Vec pos;
    /* 0x10 */ char unk10[0xC];
    /* 0x1C */ Vec rot;
    /* 0x28 */ float unk28;
    /* 0x2C */ s32 motion;
    /* 0x30 */ u32 state;
    /* 0x34 */ s32 nextState;
    /* 0x38 */ s32 timer;
    /* 0x3C */ float sinAngle;
    /* 0x40 */ float baseY;
    /* 0x44 */ s32 moveFrames;
    /* 0x48 */ s32 hopFrames;
    /* 0x4C */ s32 hopWait;
    /* 0x50 */ float hopDist;
    /* 0x54 */ s16 model2;
    /* 0x56 */ s16 hookR;
    /* 0x58 */ s16 hookL;
    /* 0x5C */ char unk5C[4];
    /* 0x60 */ s32 unk60;
    /* 0x64 */ float zBase;
    /* 0x68 */ float zSwing;
    /* 0x6C */ float swingAngle;
    /* 0x70 */ float model2RotX;
    /* 0x74 */ float model2RotY;
    /* 0x78 */ char unk78[4];
    /* 0x7C */ s32 counter;
    /* 0x80 */ Vec moveTarget;
    /* 0x8C */ Vec moveStart;
    /* 0x98 */ Vec moveStep;
    /* 0xA4 */ s32 effectNo;
    /* 0xA8 */ s16 effect[2];
    /* 0xAC */ s16 effectItem;
    /* 0xAE */ char unkAE[2];
} M573Boss;

typedef struct M573Chars_s {
    s32 c[4];
} M573Chars;

typedef struct M573ModelCache_s {
    u32 dataNum;
    s16 model;
    s16 pad;
} M573ModelCache;

typedef struct M573ListNode_s {
    /* 0x0 */ u16 key;
    /* 0x2 */ s16 val;
    /* 0x4 */ struct M573ListNode_s *prev;
    /* 0x8 */ struct M573ListNode_s *next;
} M573ListNode;

#endif

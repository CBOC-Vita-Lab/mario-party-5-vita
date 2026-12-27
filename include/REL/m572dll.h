#ifndef _M572DLL_H
#define _M572DLL_H

#include "game/hu3d.h"
#include "game/object.h"


// Per-player work (omobj->data of the 4 player objects), size 0x80
typedef struct M572Player_s {
    /* 0x00 */ s16 motion;
    /* 0x02 */ char unk2[0x10];
    /* 0x12 */ s16 model;
    /* 0x14 */ s32 no;
    /* 0x18 */ s32 charNo;
    /* 0x1C */ s32 padNo;
    /* 0x20 */ s32 score;
    /* 0x24 */ s32 state;
    /* 0x28 */ s32 timer;
    /* 0x2C */ float unk2C;
    /* 0x30 */ float unk30;
    /* 0x34 */ Vec pos;
    /* 0x40 */ Vec prevPos;
    /* 0x4C */ float hitY;
    /* 0x50 */ Vec rot;
    /* 0x5C */ s32 lane;
    /* 0x60 */ s32 targetLane;
    /* 0x64 */ u32 moveState;
    /* 0x68 */ s32 moveTimer;
    /* 0x6C */ s32 moveFrames;
    /* 0x70 */ float moveStep;
    /* 0x74 */ u16 btnDown;
    /* 0x76 */ u16 btn;
    /* 0x78 */ s32 dif;
    /* 0x7C */ s32 sndId;
} M572Player;

// Moving light/prop object work, size 0x34
typedef struct M572Light_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec vel;
    /* 0x1C */ Vec rot;
    /* 0x28 */ Vec rotVel;
} M572Light;

// Lane (column) object work, size 0x2C
typedef struct M572Lane_s {
    /* 0x00 */ s16 model;
    /* 0x02 */ s16 model2;
    /* 0x04 */ Vec pos;
    /* 0x10 */ Vec rot;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 timer;
    /* 0x24 */ float angle;
    /* 0x28 */ s32 no;
} M572Lane;

// Falling item (banana / bomb) work, size 0x40
typedef struct M572Item_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec sca;
    /* 0x24 */ s32 kind;
    /* 0x28 */ s32 idx;
    /* 0x2C */ s32 state;
    /* 0x30 */ s32 timer;
    /* 0x34 */ s32 playerNo;
    /* 0x38 */ s32 column;
    /* 0x3C */ s16 motion;
    /* 0x3E */ char unk3E[2];
} M572Item;

// Flying coin work, size 0x48
typedef struct M572Coin_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec target;
    /* 0x2C */ Vec vel;
    /* 0x38 */ Vec screen;
    /* 0x44 */ s32 playerNo;
} M572Coin;

// Score pop-up object work, size 0x18
typedef struct M572Pop_s {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playerNo;
    /* 0x0C */ Vec pos;
} M572Pop;

// Boss (stage host) work, size 0xB0
typedef struct M572Boss_s {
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
} M572Boss;

typedef struct M572Chars_s {
    s32 c[4];
} M572Chars;

// Model cache entry (fn_1_3F3C)
typedef struct M572ModelCache_s {
    u32 dataNum;
    s16 model;
    s16 pad;
} M572ModelCache;

// Doubly linked list node (fn_1_3DB8), size 0xC
typedef struct M572ListNode_s {
    /* 0x0 */ u16 key;
    /* 0x2 */ s16 val;
    /* 0x4 */ struct M572ListNode_s *prev;
    /* 0x8 */ struct M572ListNode_s *next;
} M572ListNode;

#endif

#ifndef _M571DLL_H
#define _M571DLL_H

#include "game/hu3d.h"
#include "game/object.h"

// Per-player work (omobj->data of the 4 player objects), size 0x8C
typedef struct M571Player_s {
    /* 0x00 */ s32 no;
    /* 0x04 */ s32 charNo;
    /* 0x08 */ s32 padNo;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u32 colAttr;
    /* 0x14 */ s16 colMesh;
    /* 0x16 */ u16 mode;
    /* 0x18 */ Vec pos;
    /* 0x24 */ float unk24;
    /* 0x28 */ float rotY;
    /* 0x2C */ float unk2C;
    /* 0x30 */ s16 score;
    /* 0x32 */ char unk32[2];
    /* 0x34 */ s32 swingTimer;
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 canSwing;
    /* 0x40 */ char unk40[8];
    /* 0x48 */ float velY;
    /* 0x4C */ char unk4C[0x10];
    /* 0x5C */ s32 dif;
    /* 0x60 */ s32 aiState;
    /* 0x64 */ Vec target;
    /* 0x70 */ s32 stickX;
    /* 0x74 */ s32 stickY;
    /* 0x78 */ s32 btnDown;
    /* 0x7C */ s32 btn;
    /* 0x80 */ s32 aiTimer;
    /* 0x84 */ s32 aiWait;
    /* 0x88 */ s32 unk88;
} M571Player;

// Tile (cell) object work, size 0x10
typedef struct M571Tile_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 idx;
} M571Tile;

// Falling item object work, size 0x14
typedef struct M571Drop_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ s32 state;
    /* 0x10 */ s32 timer;
} M571Drop;

// Effect (pop-up) object work, size 0x3C
typedef struct M571Effect_s {
    /* 0x00 */ Vec pos;
    /* 0x0C */ Vec rot;
    /* 0x18 */ Vec sca;
    /* 0x24 */ s32 kind;
    /* 0x28 */ s32 idx;
    /* 0x2C */ s32 state;
    /* 0x30 */ s32 timer;
    /* 0x34 */ float angle;
    /* 0x38 */ s32 playerNo;
} M571Effect;

// Flying coin work, size 0x48
typedef struct M571Coin_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec rot;
    /* 0x20 */ Vec target;
    /* 0x2C */ Vec vel;
    /* 0x38 */ Vec screen;
    /* 0x44 */ s32 playerNo;
} M571Coin;

// Score pop-up object work, size 0x18
typedef struct M571Pop_s {
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 playerNo;
    /* 0x0C */ Vec pos;
} M571Pop;

// Result (winner pose) object work, size 0x34
typedef struct M571Result_s {
    /* 0x00 */ s16 motion;
    /* 0x02 */ s16 mtn[3];
    /* 0x08 */ s16 model;
    /* 0x0A */ char unkA[2];
    /* 0x0C */ Vec pos;
    /* 0x18 */ Vec rot;
    /* 0x24 */ s32 no;
    /* 0x28 */ s32 charNo;
    /* 0x2C */ char unk2C[4];
    /* 0x30 */ s32 score;
} M571Result;

// Boss (stage host) work, size 0xB0
typedef struct M571Boss_s {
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
} M571Boss;

typedef struct M571Chars_s {
    s32 c[4];
} M571Chars;

// Model cache entry (fn_1_3F3C)
typedef struct M571ModelCache_s {
    u32 dataNum;
    s16 model;
    s16 pad;
} M571ModelCache;

// Doubly linked list node (fn_1_3DB8), size 0xC
typedef struct M571ListNode_s {
    /* 0x0 */ u16 key;
    /* 0x2 */ s16 val;
    /* 0x4 */ struct M571ListNode_s *prev;
    /* 0x8 */ struct M571ListNode_s *next;
} M571ListNode;

#endif

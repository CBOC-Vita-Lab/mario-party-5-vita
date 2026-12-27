#ifndef _M533DLL_H
#define _M533DLL_H

#include "game/object.h"
#include "game/hu3d.h"

// Per-player work (OMOBJ.data of the player objects, 0x9C bytes)
typedef struct M533Player_s {
    /* 0x00 */ u32 flags; // 1: running on the rope, 2: waiting, 4/8: swapping sides
    /* 0x04 */ s32 motNo;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 playerNo;
    /* 0x10 */ s32 partnerNo;
    /* 0x14 */ s32 charNo;
    /* 0x18 */ s32 padNo;
    /* 0x1C */ s32 teamNo;
    /* 0x20 */ s32 camNo;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 shiftTimer;
    /* 0x2C */ f32 posX;
    /* 0x30 */ f32 posY;
    /* 0x34 */ f32 posZ;
    /* 0x38 */ f32 rotX;
    /* 0x3C */ f32 rotY;
    /* 0x40 */ f32 rotZ;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ u16 btn;
    /* 0x54 */ s32 btnTimer;
    /* 0x58 */ s32 lastFrame;
    /* 0x5C */ s32 frameDiff;
    /* 0x60 */ f32 motSpeed;
    /* 0x64 */ s32 swapTimer;
    /* 0x68 */ s32 unk68;
    /* 0x6C */ f32 swapAngle;
    /* 0x70 */ f32 swapStep;
    /* 0x74 */ s32 pullCount;
    /* 0x78 */ s32 dif;
    /* 0x7C */ s32 comDif;
    /* 0x80 */ s32 comWait;
    /* 0x84 */ s32 comWaitMax;
    /* 0x88 */ s32 comWaitCnt;
    /* 0x8C */ f32 stamina;
    /* 0x90 */ f32 comStaminaMax;
    /* 0x94 */ f32 comStaminaMin;
    /* 0x98 */ f32 comStaminaLimit;
} M533Player;

// Per-team (rope side) work, 0x48 bytes
typedef struct M533Team_s {
    /* 0x00 */ s32 finished;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 teamNo;
    /* 0x0C */ f32 posX;
    /* 0x10 */ f32 posY;
    /* 0x14 */ f32 posZ;
    /* 0x18 */ f32 rotX;
    /* 0x1C */ f32 rotY;
    /* 0x20 */ f32 rotZ;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 progress;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 bobAngle;
    /* 0x3C */ s32 flag3C;
    /* 0x40 */ s32 flag40;
    /* 0x44 */ s32 pulling;
} M533Team;

typedef struct M533Node_s {
    /* 0x0 */ u16 id;
    /* 0x2 */ s16 val;
    /* 0x4 */ struct M533Node_s *prev;
    /* 0x8 */ struct M533Node_s *next;
} M533Node;

typedef struct M533ModelCache_s {
    /* 0x0 */ u32 dataNum;
    /* 0x4 */ s16 mdlId;
} M533ModelCache;

typedef struct M533Pos_s {
    f32 x, y, z;
} M533Pos;

typedef struct M533Scenery_s {
    f32 x, y, z;
    s32 type;
    f32 speed;
} M533Scenery;

// 0x10 bytes
typedef struct M533Shadow_s {
    s32 playerNo;
    f32 posX;
    f32 posY;
    f32 posZ;
} M533Shadow;

// 0x18 bytes: cloud / bird
typedef struct M533Bird_s {
    f32 y;
    f32 angle;
    f32 speed;
    s16 timer;
    s16 timerMax;
    s32 active;
    s32 idx;
} M533Bird;

// 0x14 bytes
typedef struct M533Scn_s {
    s32 active;
    s32 idx;
    f32 speed;
    s32 type;
    f32 dist;
} M533Scn;

extern u32 lbl_1_bss_30;

#endif

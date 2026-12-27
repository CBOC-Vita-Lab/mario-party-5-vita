#ifndef _M515DLL_H
#define _M515DLL_H

#include "game/object.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/hu3d.h"

// Piece placement table entry (lbl_1_data_B0C..lbl_1_data_1064): terminated by id < 0
typedef struct M515PieceDef_s {
    /* 0x0 */ s16 id; // index into lbl_1_data_320 (+1), < 0 ends the table
    /* 0x2 */ s16 pos; // cell index (0..24)
    /* 0x4 */ float rot;
} M515PieceDef; // size 0x8

// Camera pose (lbl_1_data_28 is an array of these)
typedef struct M515CamPose_s {
    /* 0x00 */ float rotX;
    /* 0x04 */ float rotY;
    /* 0x08 */ float dist;
    /* 0x0C */ Vec center;
} M515CamPose; // size 0x18

// Camera work (one per player, Work + 0x234)
typedef struct M515Camera_s {
    /* 0x00 */ M515CamPose pose;
    /* 0x18 */ Vec save;
    /* 0x24 */ s16 mode;
    /* 0x26 */ s16 timer;
    /* 0x28 */ s16 playerNo;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s32 unk2C;
} M515Camera; // size 0x30

// Moving block / rotating item attached to a cell (Player + 0x488, 8 of them)
typedef struct M515Block_s {
    /* 0x00 */ s16 mdl;
    /* 0x02 */ s16 mot;
    /* 0x04 */ s16 mdlShadow;
    /* 0x06 */ s16 pad06;
    /* 0x08 */ Vec from;
    /* 0x14 */ Vec to;
    /* 0x20 */ s16 mode;
    /* 0x22 */ s16 timer;
    /* 0x24 */ s16 dir;
    /* 0x26 */ s16 pad26;
    /* 0x28 */ float phase;
} M515Block; // size 0x2C

// Board cell (Player + 0x10, 5x5)
typedef struct M515Cell_s {
    /* 0x00 */ struct M515Cell_s *right;
    /* 0x04 */ struct M515Cell_s *left;
    /* 0x08 */ struct M515Cell_s *down;
    /* 0x0C */ struct M515Cell_s *up;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ M515Block *block;
    /* 0x18 */ Vec pos;
    /* 0x24 */ u16 type; // 0 empty, 1 wall, 2 block, 4 goal
    /* 0x26 */ u16 pad26;
} M515Cell; // size 0x28

typedef s32 (*M515CamFunc)(M515Camera *cam);

typedef struct M515Ai_s {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 timer;
    /* 0x04 */ s16 dif;
    /* 0x06 */ s16 step;
    /* 0x08 */ s16 wait;
    /* 0x0A */ s16 padA;
    /* 0x0C */ u16 *pattern;
} M515Ai; // size 0x10

typedef struct M515Hud_s {
    /* 0x00 */ s16 mode;
    /* 0x02 */ s16 timer;
    /* 0x04 */ M515Camera *cam;
    /* 0x08 */ M515CamFunc camFunc;
    /* 0x0C */ s32 playerNo;
} M515Hud; // size 0x10

typedef struct M515Player_s M515Player;
typedef s32 (*M515PlayerFunc)(M515Hud *hud, M515Player *player);

struct M515Player_s {
    /* 0x000 */ s16 playerNo;
    /* 0x002 */ s16 charNo;
    /* 0x004 */ s16 padNo;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ s16 unk8;
    /* 0x00A */ s16 comType;
    /* 0x00C */ s16 dif;
    /* 0x00E */ s16 side;
    /* 0x010 */ M515Cell cell[5][5];
    /* 0x3F8 */ M515Cell *cur;
    /* 0x3FC */ M515Cell startCell;
    /* 0x424 */ M515Cell goalCell;
    /* 0x44C */ Vec pos;
    /* 0x458 */ Vec rot;
    /* 0x464 */ Vec posFrom;
    /* 0x470 */ Vec posTo;
    /* 0x47C */ s16 dirFrom;
    /* 0x47E */ s16 dirTo;
    /* 0x480 */ s16 moveTimer;
    /* 0x482 */ s16 state;
    /* 0x484 */ s16 moveT;
    /* 0x486 */ s16 rotT;
    /* 0x488 */ M515Block block[8];
    /* 0x5E8 */ s16 blockNum;
    /* 0x5EA */ s16 pieceMdl[3][25];
    /* 0x680 */ u16 input;
    /* 0x682 */ s16 inputBuf;
    /* 0x684 */ M515Hud *hud;
    /* 0x688 */ M515PlayerFunc func;
    /* 0x68C */ OMOBJ *obj;
    /* 0x690 */ M515Ai ai;
}; // size 0x6A0

typedef struct M515Effect_s M515Effect;
typedef s32 (*M515EffectFunc)(M515Effect *eff);

struct M515Effect_s {
    /* 0x00 */ s16 mdl;
    /* 0x02 */ s16 mot;
    /* 0x04 */ s16 state;
    /* 0x06 */ s16 pad6;
    /* 0x08 */ M515EffectFunc func;
    /* 0x0C */ M515Effect *prev;
    /* 0x10 */ M515Effect *next;
}; // size 0x14

typedef struct M515Screen_s {
    /* 0x00 */ s16 spr0;
    /* 0x02 */ s16 spr1;
    /* 0x04 */ float splitX;
    /* 0x08 */ float splitY;
    /* 0x0C */ float unkC;
} M515Screen; // size 0x10

typedef struct M515Counter_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 duration;
    /* 0x08 */ s32 timer;
    /* 0x0C */ s16 mdl;
    /* 0x0E */ s16 pad0E;
    /* 0x10 */ float angle;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ float spin;
    /* 0x1C */ Vec pos;
} M515Counter; // size 0x28

typedef struct M515Work_s {
    /* 0x000 */ s16 unk0;
    /* 0x002 */ s16 rnd[3];
    /* 0x008 */ s16 mdl8;
    /* 0x00A */ s16 mdlA;
    /* 0x00C */ s16 mdlC;
    /* 0x00E */ s16 mdlE[4];
    /* 0x016 */ s16 mdl16[4];
    /* 0x01E */ s16 mdl1E[4];
    /* 0x026 */ s16 mdl26[4];
    /* 0x02E */ s16 mdl2E[4];
    /* 0x036 */ s16 mdl36[4];
    /* 0x03E */ s16 mdl3E[4];
    /* 0x046 */ s16 mdl46[4];
    /* 0x04E */ s16 mdl4E[4];
    /* 0x056 */ s16 mdl56[4];
    /* 0x05E */ s16 mdl5E[4][2];
    /* 0x06E */ s16 mdl6E[4];
    /* 0x076 */ s16 mdl76[4][4];
    /* 0x096 */ s16 mdl96[4][2];
    /* 0x0A6 */ s16 mdlA6[4];
    /* 0x0AE */ s16 mdlAE[4];
    /* 0x0B6 */ s16 mdlB6[4][3];
    /* 0x0CE */ s16 mdlCE[4];
    /* 0x0D6 */ s16 mdlD6;
    /* 0x0D8 */ s16 mdlD8;
    /* 0x0DA */ s16 mdlDA;
    /* 0x0DC */ s16 mdlDC;
    /* 0x0DE */ s16 mdlDE;
    /* 0x0E0 */ s16 mot[8];
    /* 0x0F0 */ s16 jmot[14];
    /* 0x10C */ s16 pieceMdl[17];
    /* 0x12E */ s16 pad12E;
    /* 0x130 */ M515Counter counter[4];
    /* 0x1D0 */ s16 step;
    /* 0x1D2 */ s16 timer;
    /* 0x1D4 */ s16 running;
    /* 0x1D6 */ s16 winner;
    /* 0x1D8 */ s16 unk1D8;
    /* 0x1DA */ s16 phase;
    /* 0x1DC */ s16 unk1DC[4][3];
    /* 0x1F4 */ s32 unk1F4;
    /* 0x1F8 */ s16 shuf1[6];
    /* 0x204 */ s16 shuf2[6];
    /* 0x210 */ s16 shuf3[6];
    /* 0x21C */ s16 shufN1;
    /* 0x21E */ s16 shufN2;
    /* 0x220 */ s16 shufN3;
    /* 0x222 */ s16 pad222;
    /* 0x224 */ M515Player *player[4];
    /* 0x234 */ M515Camera cam[4];
    /* 0x2F4 */ M515Hud hud[4];
    /* 0x334 */ M515Screen screen;
    /* 0x344 */ M515Effect *effActive;
    /* 0x348 */ M515Effect *effFree;
    /* 0x34C */ M515Effect eff[0x78];
    /* 0xCAC */ s16 unkCAC;
    /* 0xCAE */ s16 padCAE;
} M515Work; // size 0xCB0

#endif

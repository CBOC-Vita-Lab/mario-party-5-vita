#ifndef _M543DLL_H
#define _M543DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"

// One entry of the model table lbl_1_bss_C24 (stride 0x1C).
typedef struct M543Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M543Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M543Pad_s {
    s16 plIdx;     // 0x00 index into GwPlayerConf
    s16 charNo;    // 0x02
    s16 dif;       // 0x04 CPU difficulty + 1 (0 = human)
    s16 padNo;     // 0x06
    s32 btn;       // 0x08
    s32 btnDown;   // 0x0C
    s8 stkX;       // 0x10
    u8 pad11;      // 0x11
    u16 btnRep;    // 0x12
    s8 stkY;       // 0x14
    s8 subStkX;    // 0x15
    s8 subStkY;    // 0x16
    u8 trigL;      // 0x17
    u8 trigR;      // 0x18
    u8 dStk;       // 0x19
    u8 dStkRep;    // 0x1A
    u8 pad1B;      // 0x1B
} M543Pad;

// Animation record of a player model (stride 0x54, first at work+0x74).
typedef struct M543Anim_s {
    s16 motNo;      // 0x00
    s16 motPrev;    // 0x02
    f32 speed;      // 0x04
    f32 speedPrev;  // 0x08
    f32 time;       // 0x0C
    f32 timePrev;   // 0x10
    f32 maxTime;    // 0x14
    u32 attr;       // 0x18
    u32 attrPrev;   // 0x1C
    u32 attrReset;  // 0x20
    s32 endFlag;    // 0x24
    s16 reqFlag;    // 0x28
    s16 reqMot;     // 0x2A
    f32 reqTime;    // 0x2C
    u32 reqAttr;    // 0x30
    u32 reqAttrReset; // 0x34
    s16 shiftState; // 0x38
    s16 shiftMot;   // 0x3A
    u32 shiftAttr;  // 0x3C
    f32 shiftSpeed; // 0x40
    f32 shiftLen;   // 0x44
    f32 shiftTime;  // 0x48
    f32 shiftMax;   // 0x4C
    u8 pad50[4];    // 0x50
} M543Anim;

// Main work struct lbl_1_bss_12EC (size 0x2E8).
typedef struct M543Work_s {
    u8 pad00[4];           // 0x00
    M543Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M543Model *models;     // 0x58 (lbl_1_bss_C24)
    s32 *motData[2];       // 0x5C per-player motion id table
    u8 pad64[4];           // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    u8 pad70[4];           // 0x70
    M543Anim anim[2];      // 0x74
    u8 pad11C[0x54];       // 0x11C
    s32 *data;             // 0x170
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 unk178;            // 0x178
    u8 pad17C[0x16C];      // 0x17C..0x2E7
} M543Work;

// lbl_1_bss_0 (size 0x10): collision map model ids and the two player objects.
typedef struct M543Col_s {
    HU3DMODELID colMdl[3]; // 0x00 passed to MgActorColMapInit
    s16 pad06;             // 0x06
    MGPLAYER *pl[2];       // 0x08
} M543Col;

// lbl_1_bss_B94 (size 0x74): sound state. Only the tail is known so far.
// BEGIN M543Snd
typedef struct M543Snd_s {
    s16 phase; // 0x00
    s16 unk2; // 0x02
    s16 unk4; // 0x04
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 unkC; // 0x0C
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    u8 pad12[0x2]; // 0x12
    f32 unk14; // 0x14
    u8 pad18[0x4]; // 0x18
    f32 unk1C; // 0x1C
    u8 pad20[0x2]; // 0x20
    s16 unk22; // 0x22
    f32 unk24; // 0x24
    u8 pad28[0x14]; // 0x28
    s16 winner; // 0x3C 0 = none, else plr|(other^1)*2
    u8 pad3E[0xa]; // 0x3E
    MGTIMER * timer; // 0x48
    u8 pad4C[0x4]; // 0x4C
    s32 bgmId; // 0x50
    s32 jingleId; // 0x54
    u8 pad58[0x4]; // 0x58
    s32 fxId[4]; // 0x5C
    s16 fxPlaying[4]; // 0x6C
} M543Snd;
// END M543Snd

// lbl_1_bss_8DC[2] (stride 0x15C): per-player data. Only the known fields are named.
// BEGIN M543Plr
typedef struct M543Plr_s {
    s16 phase; // 0x00
    s16 unk2; // 0x02
    u8 pad04[0x8]; // 0x04
    f32 fade; // 0x0C material fade factor (255 = normal)
    u8 * colors; // 0x10 saved material colours (3 bytes each)
    s16 unk14; // 0x14
    s16 unk16; // 0x16
    s16 unk18; // 0x18
    s16 unk1A; // 0x1A
    Vec limA; // 0x1C
    Vec limB; // 0x28
    s16 unk34; // 0x34
    u8 pad36[0x2]; // 0x36
    Vec pos; // 0x38
    Vec oldPos; // 0x44
    s16 unk50; // 0x50
    s16 unk52; // 0x52
    s16 unk54; // 0x54
    u8 pad56[0x4]; // 0x56
    s16 unk5A; // 0x5A
    s16 unk5C; // 0x5C
    s16 unk5E; // 0x5E
    s16 unk60; // 0x60
    s16 unk62; // 0x62
    s16 unk64; // 0x64
    s16 unk66; // 0x66
    s16 unk68; // 0x68
    s16 unk6A; // 0x6A
    s16 nbList[4]; // 0x6C
    s16 unk74[4]; // 0x74
    s16 unk7C; // 0x7C
    s16 unk7E; // 0x7E
    s16 unk80; // 0x80
    u8 pad82[0x2]; // 0x82
    Vec tgt; // 0x84
    Vec tgt2; // 0x90
    f32 unk9C; // 0x9C
    f32 unkA0; // 0xA0
    f32 unkA4; // 0xA4
    f32 unkA8; // 0xA8
    s16 hitCell[0x29]; // 0xAC
    u8 padFE[0x8]; // 0xFE
    s16 nodeState[0x1E]; // 0x106
    s16 unk142; // 0x142
    s16 unk144; // 0x144
    s16 unk146; // 0x146 current node
    s16 unk148; // 0x148
    s16 unk14A; // 0x14A
    s32 unk14C; // 0x14C
    s32 unk150; // 0x150
    s32 unk154; // 0x154
    s32 unk158; // 0x158
} M543Plr;
// END M543Plr

// Camera record (stride 0x50) of lbl_1_bss_18[4].
typedef struct M543Cam_s {
    s32 id;       // 0x00
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec up;       // 0x28
    f32 zoom;     // 0x34
    f32 aspect;   // 0x38
    f32 vpX;      // 0x3C
    f32 vpY;      // 0x40
    f32 vpW;      // 0x44
    f32 vpH;      // 0x48
    f32 fov;      // 0x4C
} M543Cam;

// Initial values of a camera record (lbl_1_data_1D8, stride 0x34).
typedef struct M543CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M543CamInit;

// Light record lbl_1_bss_14 (size 0x3C).
typedef struct M543Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M543Light;

// Shadow camera record lbl_1_bss_10 (size 0x50).
typedef struct M543Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M543Shadow;

// Tile/cell record (stride 0x20) of lbl_1_bss_33C[0x2D].
typedef struct M543Cell_s {
    s16 active;    // 0x00
    s16 unk2;      // 0x02
    s16 unk4;      // 0x04
    s16 unk6;      // 0x06
    s16 unk8;      // 0x08
    s16 unkA;      // 0x0A
    s16 unkC;      // 0x0C
    s16 unkE;      // 0x0E
    s16 unk10;     // 0x10
    u8 pad12[2];
    f32 time;      // 0x14 motion time
    s16 mot[3];    // 0x18 joint motion ids
    s16 unk1E;     // 0x1E
} M543Cell;

// Board node (stride 0x14) of lbl_1_bss_1C[0x28].
typedef struct M543Node_s {
    Vec pos;       // 0x00
    s16 nb[4];     // 0x0C neighbour node ids (-1 = none)
} M543Node;

extern M543Col lbl_1_bss_0;
extern M543Node lbl_1_bss_1C[0x28];
extern M543Cell lbl_1_bss_33C[0x2D];
extern M543Shadow *lbl_1_bss_10;
extern M543Light *lbl_1_bss_14;
extern M543Cam *lbl_1_bss_18;
extern M543Plr lbl_1_bss_8DC[2];
extern M543Snd lbl_1_bss_B94;
extern M543CamInit lbl_1_data_1D8[4];

// game.c
s32 fn_1_5A6C(M543Work *work);
s32 fn_1_5B78(void);
s32 fn_1_5BB0(void);
s32 fn_1_5C20(void);
s32 fn_1_623C(void);
s32 fn_1_6314(void);
s32 fn_1_634C(void);
s32 fn_1_64AC(void);
s32 fn_1_64DC(void);

void fn_1_FA94(void *work, M543Model *models, s32 *data);
void fn_1_FCE0(s16 arg0);
void fn_1_FCF4(s16 plNo, s32 *tbl);
void fn_1_FD14(s16 plNo, s16 *tbl);
void fn_1_FD34(void);
void fn_1_FD38(void);
void fn_1_10150(void);
void fn_1_10304(OMOBJ *obj);
void fn_1_106BC(void);
void fn_1_106C0(void);
void fn_1_106C4(void);
void fn_1_106C8(void);
void fn_1_106CC(void);
void fn_1_106D0(void);
void fn_1_106D4(void);
void fn_1_3CEC(M543Work *work);
void fn_1_6534(void);
void fn_1_A164(void);

#endif

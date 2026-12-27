#ifndef _M546DLL_H
#define _M546DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// One entry of the model table lbl_1_bss_14CFC (stride 0x1C).
typedef struct M546Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M546Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M546Pad_s {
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
} M546Pad;

// Animation record of a player model (stride 0x44, first at work+0x50).
typedef struct M546Anim_s {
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
    s16 shiftState; // 0x28
    s16 shiftMot;   // 0x2A
    u32 shiftAttr;  // 0x2C
    f32 shiftSpeed; // 0x30
    f32 shiftLen;   // 0x34
    f32 shiftTime;  // 0x38
    f32 shiftMax;   // 0x3C
    u8 pad40[4];    // 0x40
} M546Anim;

// Scenery animation block, 0x30 bytes each, five of them from work + 0x130.
typedef struct M546Scen_s {
    s32 unk0;       // 0x00
    s32 timer;      // 0x04
    s32 unk8;       // 0x08
    s32 state;      // 0x0C
    u8 pad10[0x10];
    f32 f0;         // 0x20
    f32 f1;         // 0x24
    f32 f2;         // 0x28
    u8 pad2C[0x4];
} M546Scen;

// Main work struct lbl_1_bss_15028 (size 0x250).
typedef struct M546Work_s {
    u8 pad00[4];           // 0x00
    M546Pad pl[2];         // 0x04
    M546Model *models;     // 0x3C (lbl_1_bss_14CFC)
    s32 *motData[2];       // 0x40 per-player motion id table
    s16 *motId[2];         // 0x48 per-player created motion ids
    M546Anim anim[2];      // 0x50
    s32 *data;             // 0xD8
    s16 stageMode;         // 0xDC
    u8 padDE[2];           // 0xDE
    s32 phase;             // 0xE0
    s32 phase2;            // 0xE4
    u8 padE8[8];           // 0xE8
    s32 cnt;               // 0xF0
    u8 padF4[0x3C];        // 0xF4..0x12F
    M546Scen scen[5];      // 0x130
    u8 pad220[0x30];       // 0x220..0x24F
} M546Work;

// Camera record (stride 0x50) of lbl_1_bss_48[4].
typedef struct M546Cam_s {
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
} M546Cam;

// Initial values of a camera record (lbl_1_data_250, stride 0x34).
typedef struct M546CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M546CamInit;

// Light record lbl_1_bss_44 (size 0x3C).
typedef struct M546Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M546Light;

// Shadow camera record lbl_1_bss_0 (size 0x50).
typedef struct M546Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M546Shadow;

// Particle emitter parameters (size 0x38), same layout as m507's effect.c.
typedef struct M546PtclParam_s {
    u32 flags;          // 0x00
    GXColor colorStart; // 0x04
    GXColor colorEnd;   // 0x08
    Vec vel;            // 0x0C
    Vec speedDecay;     // 0x18
    f32 accelY;         // 0x24
    f32 unk28;          // 0x28
    f32 scaleDecay;     // 0x2C
    f32 alphaStep;      // 0x30
    f32 colorStep;      // 0x34
} M546PtclParam;

// One falling paper scrap (size 0x54), arrays lbl_1_bss_4C[5] and lbl_1_bss_1F0[0x3E8].
typedef struct M546Scrap_s {
    s16 active;     // 0x00
    s16 state;      // 0x02
    s16 alpha;      // 0x04
    s16 type;       // 0x06
    Vec pos;        // 0x08
    Vec vel;        // 0x14
    f32 unk20;      // 0x20 (rot x)
    f32 unk24;      // 0x24 (rot y)
    f32 unk28;      // 0x28 (rot z)
    Vec rotVel;     // 0x2C
    f32 tpLvl;      // 0x38
    Vec color;      // 0x3C
    Vec scale;      // 0x48
} M546Scrap;

// Paper scrap emitter control block (size 0xA8): lbl_1_bss_14A10 and lbl_1_bss_14AB8.
typedef struct M546ScrapCtl_s {
    s16 active;         // 0x00
    u8 pad02[2];
    Vec pos;            // 0x04
    f32 floorY;         // 0x10
    s16 delay;          // 0x14
    s16 spawnNum;       // 0x16
    s16 spawnCur;       // 0x18
    s16 total;          // 0x1A
    u8 pad1C[2];
    s16 mdl[4];         // 0x1E
    char name[4][0x20]; // 0x26
    s16 hookId;         // 0xA6
} M546ScrapCtl;

// Debug light record lbl_1_bss_4 (size 0x40).
typedef struct M546DbgLight_s {
    s16 id;       // 0x00
    s16 on;       // 0x02
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    f32 unk38;    // 0x38
    GXColor col;  // 0x3C
} M546DbgLight;

// Game state lbl_1_bss_14C40 (size 0x98).
typedef struct M546Game_s {
    s16 f00;          // 0x00
    s16 f02;          // 0x02
    u8 pad04[0x1C];   // 0x04
    s16 f20;          // 0x20
    s16 order[3];     // 0x22
    s16 f28;          // 0x28
    u8 pad2A[2];      // 0x2A
    f32 f2C;          // 0x2C
    s16 f30;          // 0x30
    u8 pad32[2];      // 0x32
    f32 fl34[3];      // 0x34
    s16 f40;          // 0x40
    s16 f42;          // 0x42
    s16 f44;          // 0x44
    s16 f46;          // 0x46
    f32 f48;          // 0x48
    f32 fl4C[3];      // 0x4C
    s32 timer;        // 0x58
    s16 f5C;          // 0x5C
    u8 pad5E[2];
    s32 bgm;          // 0x60
    s32 jingle;       // 0x64
    s16 f68;          // 0x68
    u8 pad6A[2];
    s32 fxId[7];      // 0x6C
    s16 fxOn[7];      // 0x88
    u8 pad96[2];
} M546Game;

// Object state (size 0x70), array lbl_1_bss_14B60[2].
typedef struct M546Obj_s {
    s16 state;        // 0x00
    s16 sub;          // 0x02
    u8 pad04[4];
    s32 hook;         // 0x08
    s16 timer;        // 0x0C
    u8 pad0E[2];
    f32 f10;          // 0x10
    s16 col;          // 0x14
    u8 pad16[2];
    Vec scale;        // 0x18
    Vec startPos;     // 0x24
    Vec endPos;       // 0x30
    Vec startRot;     // 0x3C
    Vec endRot;       // 0x48
    s16 f54;          // 0x54
    s16 animState;    // 0x56
    f32 animTimer;    // 0x58
    f32 ang1;         // 0x5C
    f32 ang2;         // 0x60
    f32 baseX;        // 0x64
    s16 f68;          // 0x68
    s16 f6A;          // 0x6A
    s16 aiState;      // 0x6C
    u8 pad6E[2];
} M546Obj;

extern M546Shadow *lbl_1_bss_0;
extern M546DbgLight lbl_1_bss_4[1];
extern M546Light *lbl_1_bss_44;
extern M546Cam *lbl_1_bss_48;
extern M546Scrap lbl_1_bss_4C[5];
extern M546Scrap lbl_1_bss_1F0[0x3E8];
extern M546ScrapCtl lbl_1_bss_14A10;
extern M546ScrapCtl lbl_1_bss_14AB8;
extern M546Obj lbl_1_bss_14B60[2];
extern M546Game lbl_1_bss_14C40;
extern s16 lbl_1_bss_14CD8[2][9];
extern M546Model lbl_1_bss_14CFC[0x1D];
extern M546Work lbl_1_bss_15028;

// m546.c
s32 fn_1_17BC(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_18DC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1950(MGTIMER *arg0);
s32 fn_1_197C(MGTIMER *arg0);
void fn_1_19A4(MGTIMER *arg0);
void fn_1_19DC(void);
void fn_1_1B80(Vec *arg0);
void fn_1_1F4C(Vec *arg0);
void fn_1_2E18(M546Work *work, s16 arg1, Vec *arg2);
void fn_1_301C(void);
void fn_1_38A0(void);
void fn_1_3E2C(M546Work *work, s16 arg1, Vec *arg2, s16 arg3);
void fn_1_4010(void);
void fn_1_487C(void);
void fn_1_884(s16 arg0);
void fn_1_102C(void);
void fn_1_1434(void);
void fn_1_554C(void);
void fn_1_557C(void);
void fn_1_55AC(s16 arg0, s16 arg1);
void fn_1_5614(s16 arg0);
void fn_1_5674(s16 arg0);
void fn_1_56EC(s16 arg0, s16 arg1, s16 arg2);
void fn_1_5774(s16 arg0, s16 arg1);
void fn_1_5804(s16 arg0);
void fn_1_58B0(void);

// stage.c
void fn_1_B15C(void *work, M546Model *models, s32 *data);
void fn_1_B3A8(s16 mode);
void fn_1_B654(s32 *tbl0, s32 *tbl1);
void fn_1_B678(s16 *tbl0, s16 *tbl1);
void fn_1_B69C(void);
void fn_1_B9B4(OMOBJ *obj);
void fn_1_BDCC(void);
void fn_1_BEF8(OMOBJ *obj);
void fn_1_C250(OMOBJ *obj);
void fn_1_C2A4(void);

#endif

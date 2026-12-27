#ifndef _M545DLL_H
#define _M545DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"

// One entry of the model table lbl_1_bss_254 (stride 0x1C).
typedef struct M545Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M545Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M545Pad_s {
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
} M545Pad;

// Animation record of a player model (stride 0x44, first at work+0x50).
typedef struct M545Anim_s {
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
} M545Anim;

// Scenery animation block, 0x30 bytes each, five of them from work + 0x130.
typedef struct M545Scen_s {
    s32 flag;       // 0x00
    s32 timer;      // 0x04
    s32 unk8;       // 0x08
    s32 state;      // 0x0C
    u8 pad10[0x10];
    f32 f0;         // 0x20
    f32 f1;         // 0x24
    f32 f2;         // 0x28
    u8 pad2C[0x4];
} M545Scen;

// Main work struct lbl_1_bss_67C (size 0x250). Scenery state (0x130..0x21F) is
// accessed through M545Scen blocks.
typedef struct M545Work_s {
    u8 pad00[4];           // 0x00
    M545Pad pl[2];         // 0x04
    M545Model *models;     // 0x3C (lbl_1_bss_254)
    s32 *motData[2];       // 0x40 per-player motion id table
    s16 *motId[2];         // 0x48 per-player created motion ids
    M545Anim anim[2];      // 0x50
    s32 *data;             // 0xD8
    s16 stageMode;         // 0xDC
    u8 padDE[2];           // 0xDE
    u32 mode;              // 0xE0
    s32 subE4;             // 0xE4
    s32 subE8;             // 0xE8
    s32 subEC;             // 0xEC
    s32 timer;             // 0xF0
    s32 phase;             // 0xF4
    u8 padF8[0x38];        // 0xF8
    M545Scen scen[5];      // 0x130
    u8 pad220[0x30];       // 0x220
} M545Work;

// Camera record (stride 0x50) of lbl_1_bss_8[4].
typedef struct M545Cam_s {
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
} M545Cam;

// Initial values of a camera record (lbl_1_data_178, stride 0x34).
typedef struct M545CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M545CamInit;

// Light record lbl_1_bss_4 (size 0x3C).
typedef struct M545Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M545Light;

// Shadow camera record lbl_1_bss_0 (size 0x50).
typedef struct M545Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];// 0x3C
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M545Shadow;

// Particle emitter template lbl_1_data_268 (size 0x38), copied into the particle work array.
typedef struct M545ParT_s {
    f32 unk0;       // 0x00
    u8 colStart[4]; // 0x04
    u8 colEnd[4];   // 0x08
    Vec vel;        // 0x0C
    Vec decay;      // 0x18
    f32 accelY;     // 0x24
    f32 unk28;      // 0x28
    f32 scaleAdd;   // 0x2C
    f32 alphaAdd;   // 0x30
    f32 colRate;    // 0x34
} M545ParT;

// Sound/game state lbl_1_bss_19C (size 0xA4).
typedef struct M545Aud_s {
    s16 pad00;       // 0x00
    s16 unk2;        // 0x02
    s16 unk4;        // 0x04
    s16 unk6;        // 0x06
    f32 unk8;        // 0x08
    f32 tpLvl[12];   // 0x0C
    f32 camY;        // 0x3C
    f32 camZoom;     // 0x40
    u8 pad44[8];     // 0x44
    s16 winner;      // 0x4C
    s16 cnt4E;       // 0x4E
    s16 cnt50;       // 0x50
    s16 flag52;      // 0x52
    s32 bgm;         // 0x54
    s32 jingle;      // 0x58
    s32 fx[12];      // 0x5C
    s16 fxOn[12];    // 0x8C
} M545Aud;

// Per-player game record, lbl_1_bss_C[2] (size 0xC8).
typedef struct M545Plr_s {
    f32 f00;         // 0x00
    s16 step;        // 0x04
    s16 s06;         // 0x06
    Vec scl;         // 0x08
    Vec pos;         // 0x14
    Mtx mtx;         // 0x20
    s16 mode;        // 0x50
    u8 pad52[2];     // 0x52
    char *hook[2];   // 0x54
    s16 s5C;         // 0x5C
    s16 alive;       // 0x5E
    s32 cnt[6];      // 0x60
    s32 total[6];    // 0x78
    u8 pad90[8];     // 0x90
    s32 t98;         // 0x98
    s32 t9C;         // 0x9C
    s16 tA0;         // 0xA0
    u8 padA2[2];     // 0xA2
    u8 padA4[8];     // 0xA4
    f32 ang[6];      // 0xAC
    u8 padC4[4];     // 0xC4
} M545Plr;

extern M545Shadow *lbl_1_bss_0;
extern M545Light *lbl_1_bss_4;
extern M545Cam *lbl_1_bss_8;
extern M545Plr lbl_1_bss_C[2];
extern M545Aud lbl_1_bss_19C;

// stage.c
void fn_1_77EC(void *work, M545Model *models, s32 *data);
void fn_1_7A38(s16 mode);
void fn_1_7CE4(s32 *tbl0, s32 *tbl1);
void fn_1_7D08(s16 *tbl0, s16 *tbl1);
void fn_1_7D2C(void);
void fn_1_803C(OMOBJ *obj);
void fn_1_8454(void);
void fn_1_8580(OMOBJ *obj);
void fn_1_88F0(OMOBJ *obj);

#endif

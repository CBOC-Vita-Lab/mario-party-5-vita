#ifndef _M551DLL_H
#define _M551DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"

// One entry of the model table lbl_1_bss_C24 (stride 0x1C).
typedef struct M551Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M551Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M551Pad_s {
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
} M551Pad;

// Animation record of a player model (stride 0x54, first at work+0x74).
typedef struct M551Anim_s {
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
} M551Anim;

// Main work struct lbl_1_bss_12EC (size 0x2E8).
typedef struct M551Work_s {
    u8 pad00[4];           // 0x00
    M551Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M551Model *models;     // 0x58 (lbl_1_bss_C24)
    s32 *motData[2];       // 0x5C per-player motion id table
    u8 pad64[4];           // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    u8 pad70[4];           // 0x70
    M551Anim anim[2];      // 0x74
    u8 pad11C[0x54];       // 0x11C
    s32 *data;             // 0x170
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 f178;              // 0x178
    u8 pad17C[0x16C];      // 0x17C..0x2E7
} M551Work;

// lbl_1_bss_0 (size 0x30): collision map model ids (13 used) and the two player objects.
typedef struct M551Col_s {
    HU3DMODELID colMdl[20]; // 0x00
    MGPLAYER *pl[2];        // 0x28
} M551Col;

// lbl_1_bss_16CB4 (size 0xA8): game state, random slot order, timer and sound state.
typedef struct M551Game_s {
    s16 phase;             // 0x00 sub-state of the current seq mode
    s16 f02;               // 0x02
    s16 f04;               // 0x04
    s16 timer;             // 0x06
    f32 f08;               // 0x08
    u8 pad0C[4];           // 0x0C
    s16 f10;               // 0x10
    s16 f12;               // 0x12
    s16 f14;               // 0x14
    u8 pad16[2];           // 0x16
    s16 winner;            // 0x18
    s16 sub[2];            // 0x1A per-player step
    u8 pad1E[2];           // 0x1E
    f32 tgtAng[2];         // 0x20
    s16 f28[2];            // 0x28
    s16 f2C;               // 0x2C
    s16 f2E;               // 0x2E
    s16 f30;               // 0x30
    s16 cnt32;            // 0x32
    s16 order[12];         // 0x34 random permutation of the 12 slots
    s16 f4C;               // 0x4C
    u8 pad4E[2];           // 0x4E
    MGTIMER *timerP;       // 0x50
    s16 f54;               // 0x54
    s16 curIdx;            // 0x56 index into lbl_1_bss_179A0
    s16 f58;               // 0x58
    u8 pad5A[2];           // 0x5A
    f32 f5C;               // 0x5C
    f32 f60;               // 0x60
    f32 f64;               // 0x64
    u8 pad68[4];           // 0x68
    s32 bgmId;             // 0x6C
    s32 jingleId;          // 0x70
    u8 pad74[4];           // 0x74
    s32 fxId[8];           // 0x78
    s16 fxPlaying[8];      // 0x98
} M551Game;

// lbl_1_bss_16A84[2] (stride 0x118): per-player data. Only the known fields are named.
typedef struct M551Plr_s {
    s16 state;             // 0x00
    u8 pad02[10];          // 0x02
    f32 height;            // 0x0C
    char *hook;            // 0x10
    s16 f14;               // 0x14
    u8 pad16[2];           // 0x16
    f32 f18;               // 0x18
    f32 gravity;           // 0x1C
    s16 f20;               // 0x20
    s16 f22;               // 0x22
    s16 f24;               // 0x24
    s16 f26;               // 0x26
    s16 f28;               // 0x28
    u8 pad2A[2];           // 0x2A
    f32 f2C;               // 0x2C
    f32 f30;               // 0x30
    s16 f34;               // 0x34
    s16 f36;               // 0x36
    s16 f38;               // 0x38
    u8 pad3A[2];           // 0x3A
    s16 f3C;               // 0x3C
    s16 f3E;               // 0x3E
    f32 fade;              // 0x40 material fade factor (255 = normal)
    u8 *colors;            // 0x44 saved material colours (3 bytes each)
    Vec pos;               // 0x48
    Vec posPrev;           // 0x54
    f32 f60;               // 0x60
    u8 pad64[4];           // 0x64
    f32 f68;               // 0x68
    f32 f6C;               // 0x6C
    f32 f70;               // 0x70
    s16 active;           // 0x74
    s16 f76;               // 0x76
    u8 pad78[6];           // 0x78
    s16 f7E;               // 0x7E
    u8 pad80[2];           // 0x80
    s16 f82[12];           // 0x82
    s16 f9A;               // 0x9A
    s16 f9C;               // 0x9C
    s16 f9E;               // 0x9E
    s16 fA0;               // 0xA0
    u8 padA2[2];           // 0xA2
    s16 fA4;               // 0xA4
    s16 fA6;               // 0xA6
    s16 fA8;               // 0xA8
    s16 fAA;               // 0xAA
    Vec tgt;               // 0xAC
    f32 fB8;               // 0xB8
    f32 fBC;               // 0xBC
    s16 fC0;               // 0xC0
    u8 padC2[2];           // 0xC2
    Vec tgt2;              // 0xC4
    s16 fD0;               // 0xD0
    u8 padD2[2];           // 0xD2
    s32 fD4;               // 0xD4
    s32 fD8;               // 0xD8
    s16 fDC;               // 0xDC
    s16 fDE;               // 0xDE
    s16 fE0;               // 0xE0
    s16 fE2;               // 0xE2
    u8 padE4[2];           // 0xE4
    s16 fE6;               // 0xE6
    s16 fE8;               // 0xE8
    u8 padEA[2];           // 0xEA
    s16 fEC;               // 0xEC
    s16 fEE;               // 0xEE
    s16 fF0;               // 0xF0
    s16 fF2;               // 0xF2
    Vec tgt3;              // 0xF4
    s16 f100;              // 0x100
    s16 f102;              // 0x102
    s16 f104;              // 0x104
    s16 f106;              // 0x106
    s32 btn;               // 0x108
    s32 btnDown;           // 0x10C
    s32 stkX;              // 0x110
    s32 stkY;              // 0x114
} M551Plr;

// lbl_1_bss_16844[12] (stride 0x30)
typedef struct M551Cell_s {
    s16 s0;                // 0x00
    s16 s2;                // 0x02
    s16 s4;                // 0x04
    s16 s6;                // 0x06
    s16 type;              // 0x08
    s16 f0A;               // 0x0A
    u8 pad0C[4];           // 0x0C
    f32 f10;               // 0x10
    f32 f14;               // 0x14
    u8 pad18[0x18];        // 0x18
} M551Cell;

// Camera record (stride 0x50) of lbl_1_bss_38[4].
typedef struct M551Cam_s {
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
} M551Cam;

// Initial values of a camera record (lbl_1_data_1D8, stride 0x34).
typedef struct M551CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M551CamInit;

// Light record lbl_1_bss_34 (size 0x3C).
typedef struct M551Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M551Light;

// Shadow camera record lbl_1_bss_30 (size 0x50).
typedef struct M551Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M551Shadow;

// One falling paper piece of lbl_1_bss_3C (stride 0x5C, 1000 entries).
typedef struct M551Debris_s {
    s16 active;    // 0x00
    s16 state;     // 0x02
    s16 timer;     // 0x04
    s16 type;      // 0x06 model index (0..3)
    s16 falling;   // 0x08
    u8 pad0A[2];   // 0x0A
    Vec pos;       // 0x0C
    Vec vel;       // 0x18
    Vec rot;       // 0x24
    Vec rotVel;    // 0x30
    f32 groundOfs; // 0x3C
    f32 alpha;     // 0x40
    f32 colA[3];   // 0x44
    f32 colB[3];   // 0x50
} M551Debris;

// lbl_1_bss_1679C (size 0xA8): paper-piece spawner.
typedef struct M551DebrisCtl_s {
    s16 active;        // 0x00
    u8 pad02[2];       // 0x02
    Vec center;        // 0x04
    f32 groundStep;    // 0x10
    s16 delay;         // 0x14
    s16 spawnNum;      // 0x16
    s16 spawnCnt;      // 0x18
    s16 liveCnt;       // 0x1A
    u8 pad1C[2];       // 0x1C
    s16 mdlId[4];      // 0x1E
    char name[4][0x20]; // 0x26
    s16 hookId;        // 0xA6
} M551DebrisCtl;


extern M551Col lbl_1_bss_0;
extern M551Shadow *lbl_1_bss_30;
extern M551Light *lbl_1_bss_34;
extern M551Cam *lbl_1_bss_38;
extern M551Plr lbl_1_bss_16A84[2];
extern M551Game lbl_1_bss_16CB4;
extern M551Cell lbl_1_bss_16844[12];
extern M551DebrisCtl lbl_1_bss_1679C;
extern M551Debris lbl_1_bss_3C[1000];
extern M551CamInit lbl_1_data_368[4];
typedef struct M551Slot_s {
    s16 mdl[4];       // 0x00 model slots (indices into M551Work.models)
} M551Slot;

extern M551Slot lbl_1_bss_179A0[12];
extern M551Work *lbl_1_bss_17A00;
extern void *lbl_1_bss_17998;
extern s16 lbl_1_bss_1799C[2];

// game.c (signatures provisional until game.c is decompiled)
s32 fn_1_805C(M551Work *work);
s16 fn_1_81F4(void);
s32 fn_1_822C(void);
s32 fn_1_828C(void);
void fn_1_5FF4(M551Work *work);
void fn_1_1761C(void);
void fn_1_17620(void);
void fn_1_17624(void);
void fn_1_17628(void);
void fn_1_1762C(void);
void fn_1_17630(void);
void fn_1_17634(void);
void fn_1_9094(void);
s32 fn_1_D6A0(s16 arg0);
s16 fn_1_E738(void);
s32 fn_1_89B0(void);
s16 fn_1_8CBC(void);
s32 fn_1_8D20(void);
s32 fn_1_8FF4(void);
s32 fn_1_9024(void);

// stage.c
void fn_1_16C54(s16 plNo, s32 *tbl);
void fn_1_16C74(s16 plNo, s16 *tbl);
void fn_1_17264(OMOBJ *obj);
void fn_1_169F4(M551Work *work, M551Model *models, s32 *data);
void fn_1_16C40(s16 arg0);
void fn_1_16C94(void);
void fn_1_16C98(void);
void fn_1_170B0(void);

#endif

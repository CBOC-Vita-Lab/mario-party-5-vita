#ifndef _M549DLL_H
#define _M549DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"

// One entry of the model table lbl_1_bss_628 (stride 0x1C).
typedef struct M549Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M549Model;

// Camera record (stride 0x50) of the heap array lbl_1_bss_14[4].
typedef struct M549Cam_s {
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
} M549Cam;

// Initial values of a camera record (lbl_1_data_288, stride 0x34).
typedef struct M549CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M549CamInit;

// Light record lbl_1_bss_10 (size 0x3C).
typedef struct M549Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M549Light;

// Shadow camera record lbl_1_bss_C (size 0x50).
typedef struct M549Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M549Shadow;

// Data-number table lbl_1_data_230 (size 0x58): 22 model/data ids, grouped by use.
typedef struct M549StageData_s {
    s32 id[0xC];     // 0x00 (id[9..11] = three 3-model groups)
    s32 grp30[2];    // 0x30
    s32 grp38[2];    // 0x38
    s32 grp40[2];    // 0x40
    s32 id48;        // 0x48
    s32 grp4C[2];    // 0x4C
    s32 id54;        // 0x54
} M549StageData;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M549Pad_s {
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
} M549Pad;

// Animation record of a player model (stride 0x54, first at work+0x74).
typedef struct M549Anim_s {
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
} M549Anim;

// Scenery animation record (stride 0x4C, 21 of them at work+0x1C8).
typedef struct M549Scen_s {
    s32 state;     // 0x00 0 = not set up yet (some records use it as a mode: -1 = hidden)
    s32 cnt[3];    // 0x04 counters
    s32 cnt10;     // 0x10
    s32 pad14;     // 0x14
    s32 cnt18;     // 0x18
    s32 cnt1C;     // 0x1C
    u8 pad20[0xC]; // 0x20
    f32 f2C;       // 0x2C
    f32 f30;       // 0x30
    f32 f34;       // 0x34
    f32 pad38;     // 0x38
    f32 f3C;       // 0x3C
    f32 f40;       // 0x40
    f32 f44;       // 0x44
    s32 pad48;     // 0x48
} M549Scen;

// Main work struct lbl_1_bss_DD0 (size 0x804).
typedef struct M549Work_s {
    u8 pad00[4];           // 0x00
    M549Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M549Model *models;     // 0x58 (lbl_1_bss_628)
    s32 *motData[2];       // 0x5C per-player motion id table
    u8 pad64[4];           // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    u8 pad70[4];           // 0x70
    M549Anim anim[2];      // 0x74
    u8 pad11C[0x54];       // 0x11C
    M549StageData *data;  // 0x170
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 endFlag;           // 0x178
    u8 pad17C[0x4C];       // 0x17C
    M549Scen scen[21];     // 0x1C8
} M549Work;

// Particle emitter parameters (size 0x38), same layout as m507's effect.c.
typedef struct M549PtclParam_s {
    u32 flags;         // 0x00
    GXColor colorStart; // 0x04
    GXColor colorEnd;  // 0x08
    Vec vel;           // 0x0C
    Vec speedDecay;    // 0x18
    f32 accelY;        // 0x24
    f32 unk28;         // 0x28
    f32 scaleDecay;    // 0x2C
    f32 alphaStep;     // 0x30
    f32 colorStep;     // 0x34
} M549PtclParam;

// Game state lbl_1_bss_580 (size 0x80): phase counters, timer, sound ids.
typedef struct M549Game_s {
    s16 phase;             // 0x00 sub-phase of the current sequence mode
    s16 phase2;            // 0x02
    s16 phase4;            // 0x04
    s16 phase6;            // 0x06
    f32 fld08;             // 0x08
    u8 pad0C[0x14];        // 0x0C
    s16 flag20;            // 0x20
    s16 flag22;            // 0x22
    s16 winner;            // 0x24 0 = none, else 1 + player index
    s16 pad26;             // 0x26
    MGTIMER *timer;        // 0x28
    u8 pad2C[4];           // 0x2C
    s32 bgmId;             // 0x30
    s32 jingleId;          // 0x34
    u8 pad38[4];           // 0x38
    s32 fxId[11];          // 0x3C
    s16 fxPlaying[12];     // 0x68 (-1 = free, 1 = playing)
} M549Game;

// Collision map / player objects lbl_1_bss_0 (size 0xC).
typedef struct M549Col_s {
    HU3DMODELID colMdl;    // 0x00 passed to MgActorColMapInit
    s16 pad02;             // 0x02
    MGPLAYER *pl[2];       // 0x04
} M549Col;

// Per-fighter record lbl_1_bss_3B0[2] (stride 0xE8). Only known fields are named.
typedef struct M549Plr_s {
    s16 act;               // 0x00 action index (table lbl_1_data_49C)
    s16 mode;              // 0x02
    u8 pad04[2];           // 0x04
    s16 fld06;             // 0x06 hit-reaction sub-state
    u8 pad08[2];
    s16 fld0A;             // 0x0A
    s16 state;             // 0x0C
    s16 sub;               // 0x0E sub-state
    s16 hit;               // 0x10 hit/fall sub-state
    s16 fld12;             // 0x12
    s16 fld14;             // 0x14
    u8 pad16[2];           // 0x16
    f32 stkScX;            // 0x18 scaled stick input
    f32 stkScY;            // 0x1C
    f32 fld20;             // 0x20 hit-reaction scale
    char *hookName;        // 0x24 item hook object name
    s16 fld28;             // 0x28
    u8 pad2A[2];           // 0x2A
    Vec pos;               // 0x2C
    Vec posOld;            // 0x38
    Vec vel;               // 0x44
    Vec velSave;           // 0x50 saved copy of vel
    s16 cnt;               // 0x5C
    u8 pad5E[2];
    s16 level;             // 0x60 charge level (cnt / 30)
    s16 hp;                // 0x62
    f32 ang;               // 0x64 launch angle (deg)
    s16 pow;               // 0x68 launch power (0-4)
    s16 fld6A;             // 0x6A vibration enable
    s16 fld6C;             // 0x6C
    s16 active;            // 0x6E
    s16 dif;               // 0x70 CPU level (work dif - 1)
    u8 pad72[6];
    s16 fld78;             // 0x78
    s16 fld7A;             // 0x7A
    s16 sub7C;             // 0x7C CPU move sub-state
    s16 fld7E;             // 0x7E
    s16 fld80;             // 0x80
    s16 fld82;             // 0x82
    s16 fld84;             // 0x84 CPU move done flag
    u8 pad86[2];
    Vec tgt;               // 0x88 CPU move target
    Vec tgt2;              // 0x94 saved target
    f32 fldA0;             // 0xA0 chase radius
    f32 fldA4;             // 0xA4 chase speed
    s16 fldA8;             // 0xA8 CPU action sub-state
    s16 fldAA;             // 0xAA CPU action counter
    s16 fldAC;             // 0xAC
    s16 fldAE;             // 0xAE
    s16 fldB0;             // 0xB0
    s16 fldB2;             // 0xB2 CPU plan state
    f32 fldB4;             // 0xB4 distance to opponent
    f32 fldB8;             // 0xB8 distance to center
    f32 fldBC;             // 0xBC escape angle
    f32 fldC0;             // 0xC0
    f32 fldC4;             // 0xC4 base chase speed
    s16 fldC8;             // 0xC8
    s16 fldCA;             // 0xCA
    s16 fldCC;             // 0xCC
    s16 fldCE;             // 0xCE
    s16 fldD0;             // 0xD0
    s16 fldD2;             // 0xD2
    s16 fldD4;             // 0xD4
    u8 padD6[2];
    s32 btn;               // 0xD8
    s32 btnDown;           // 0xDC
    s32 stkX;              // 0xE0
    s32 stkY;              // 0xE4
    u8 padE8[0];
} M549Plr;

// Shot (thrown projectile) record, 10 of them in lbl_1_bss_158 (stride 0x3C).
typedef struct M549Shot_s {
    s16 state;     // 0x00 0 = free
    s16 fld02;     // 0x02
    s16 fld04;     // 0x04
    s16 fld06;     // 0x06
    s16 plNo;      // 0x08 owner
    s16 fld0A;     // 0x0A
    f32 ang;       // 0x0C
    s16 pow;       // 0x10 charge level
    s16 chg;       // 0x12 charge count
    f32 fld14;     // 0x14
    f32 fld18;     // 0x18
    f32 fld1C;     // 0x1C
    f32 fld20;     // 0x20
    Vec pos;       // 0x24
    f32 velX;      // 0x30
    f32 fld34;     // 0x34
    f32 velZ;      // 0x38
} M549Shot;

// Impact effect record, 10 of them in lbl_1_bss_18 (stride 0x20).
typedef struct M549Fx_s {
    s16 state;     // 0x00 0 = free
    s16 fld02;     // 0x02
    s16 fld04;     // 0x04
    s16 fld06;     // 0x06
    s16 fld08;     // 0x08
    s16 pow;       // 0x0A strength level (0-4)
    f32 fld0C;     // 0x0C
    f32 fld10;     // 0x10
    Vec pos;       // 0x14
} M549Fx;

extern M549Col lbl_1_bss_0;
extern M549Shadow *lbl_1_bss_C;
extern M549Light *lbl_1_bss_10;
extern M549Cam *lbl_1_bss_14;
extern M549CamInit lbl_1_data_288[4];
extern M549Fx lbl_1_bss_18[10];
extern M549Shot lbl_1_bss_158[10];
extern M549Plr lbl_1_bss_3B0[2];
extern M549Game lbl_1_bss_580;
extern M549Work lbl_1_bss_DD0;

// cloud.c / stage.c
void fn_1_115A8(M549Work *work);
void fn_1_11BC0(M549Work *work, M549Model *models, M549StageData *data);
void fn_1_12E18(s32 modelNo, f32 alpha);
void fn_1_128AC(void);

// m549.c
void fn_1_97C(s16 arg0);
void fn_1_1124(void);
void fn_1_1524(void);
s32 fn_1_18B0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1AEC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B60(MGTIMER *arg0);
s32 fn_1_1B8C(MGTIMER *arg0);
void fn_1_1BB4(MGTIMER *arg0);
void fn_1_23FC(void);
void fn_1_2550(Vec *pos);
void fn_1_28CC(Vec *pos, s16 mode);
s16 fn_1_2F70(M549PtclParam *param, f32 x, f32 y, f32 z, f32 scale);
void fn_1_357C(void);
void fn_1_35AC(void);
void fn_1_35DC(s16 arg0, s16 arg1);
void fn_1_3644(s16 arg0);
void fn_1_36A4(s16 arg0);
void fn_1_3934(s16 arg0, s16 arg1);
void fn_1_3A8C(s16 arg0);
void fn_1_3B54(void);
// The original callers (game.c) see these through int-promoting (K&R style) declarations.
#ifdef M549_KR_CALLS
void fn_1_3754();
void fn_1_3814();
void fn_1_38A4();
void fn_1_39C4();
#else
void fn_1_3754(s16 arg0, s16 arg1, s16 arg2);
void fn_1_3814(s16 arg0, s16 arg1);
void fn_1_38A4(s16 arg0, s16 arg1);
void fn_1_39C4(s16 arg0, s16 arg1);
#endif

#endif

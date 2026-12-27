#ifndef _M553DLL_H
#define _M553DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/actman.h"
#include "game/mg/timer.h"

// One entry of the model table lbl_1_bss_7FC (stride 0x1C).
typedef struct M553Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M553Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M553Pad_s {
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
} M553Pad;

// Animation record of a player model (stride 0x54, first at work+0x74).
typedef struct M553Anim_s {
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
} M553Anim;

// Scenery animation record (stride 0x4C, 21 of them at work+0x1C8).
typedef struct M553Scen_s {
    s32 state;     // 0x00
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
} M553Scen;

// Main work struct lbl_1_bss_16DC (size 0x804).
typedef struct M553Work_s {
    u8 pad00[4];           // 0x00
    M553Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M553Model *models;     // 0x58 (lbl_1_bss_7FC)
    s32 *motData[2];       // 0x5C per-player motion id table
    u8 pad64[4];           // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    u8 pad70[4];           // 0x70
    M553Anim anim[2];      // 0x74
    u8 pad11C[0x54];       // 0x11C
    s32 *data;             // 0x170 data-number table: [9..11] model groups, see stage.c
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 endFlag;           // 0x178
    u8 pad17C[0x4C];       // 0x17C
    M553Scen scen[21];     // 0x1C8
} M553Work;

// lbl_1_bss_0 (size 0xC): player objects.
typedef struct M553Col_s {
    s16 unk0;              // 0x00 collision map model id
    MGPLAYER *pl[2];       // 0x04
} M553Col;

// lbl_1_bss_70C (size 0xDC): game state + sound state. Only the known fields are named.
typedef struct M553Snd_s {
    s16 mode;              // 0x00 sub-state of the current seq mode
    s16 mode2;             // 0x02
    s16 mode4;             // 0x04
    s16 mode6;             // 0x06
    f32 f8[4];             // 0x08
    s16 cnt18;             // 0x18
    s16 unk1A;             // 0x1A
    s16 flag[2];           // 0x1C
    s16 winMask;           // 0x20 0 = draw, else bit0/bit1 = winning side
    u8 pad22[2];           // 0x22
    s16 unk24;             // 0x24
    s16 unk26;             // 0x26
    u8 pad28[0xE];         // 0x28
    s16 camMode;           // 0x36
    s16 unk38;             // 0x38
    s16 unk3A;             // 0x3A
    f32 unk3C;             // 0x3C
    f32 unk40;             // 0x40
    MGTIMER *timer;        // 0x44
    u8 pad48[4];           // 0x48
    s32 bgmId;             // 0x4C
    s32 jingleId;          // 0x50
    s16 unk54;             // 0x54
    u8 pad56[2];           // 0x56
    s32 fxId[0x16];        // 0x58
    s16 fxPlaying[0x16];   // 0xB0
} M553Snd;

// lbl_1_bss_48C[2] (stride 0x140): per-player data. Only the known fields are named.
typedef struct M553Plr_s {
    s16 unk0;              // 0x00
    s16 unk2;              // 0x02
    u8 pad04[8];           // 0x04
    f32 fade;              // 0x0C material fade factor (255 = normal)
    u8 *colors;            // 0x10 saved material colours (3 bytes each)
    s16 done;              // 0x14
    s16 unk16;             // 0x16
    s16 unk18;             // 0x18
    u8 pad1A[2];           // 0x1A
    Vec pos;               // 0x1C
    Vec pos2;              // 0x28
    f32 unk34;             // 0x34
    u8 pad38[4];           // 0x38
    f32 unk3C;             // 0x3C
    f32 unk40;             // 0x40
    s16 unk44;             // 0x44
    s16 score;             // 0x46
    s16 unk48;             // 0x48
    s16 items[0x14];       // 0x4A
    s16 active;            // 0x72
    s16 slot;              // 0x74
    s16 unk76;             // 0x76
    u8 pad78[4];           // 0x78
    s16 unk7C;             // 0x7C
    u8 pad7E[2];           // 0x7E
    Vec unk80;             // 0x80
    u8 pad8C[0xC];         // 0x8C
    f32 unk98;             // 0x98 chase radius
    f32 unk9C;             // 0x9C chase speed
    f32 unkA0;             // 0xA0
    s16 unkA4;             // 0xA4
    s16 unkA6;             // 0xA6
    s16 unkA8;             // 0xA8
    s16 grid[0x40];        // 0xAA
    s16 unk12A;            // 0x12A
    s16 unk12C;            // 0x12C
    s16 unk12E;            // 0x12E
    s32 padArg[4];         // 0x130
} M553Plr;

// Camera record (stride 0x50) of the camera array lbl_1_bss_14.
typedef struct M553Cam_s {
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
} M553Cam;

// Initial values of a camera record (lbl_1_data_190, stride 0x34).
typedef struct M553CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M553CamInit;

// Light record lbl_1_bss_10 (size 0x3C).
typedef struct M553Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M553Light;

// Shadow camera record lbl_1_bss_C (size 0x50).
typedef struct M553Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M553Shadow;

// Item record (stride 0x20) of lbl_1_bss_18, 35 entries.
typedef struct M553Item_s {
    s16 active;    // 0x00
    s16 unk2;      // 0x02
    s16 phase;     // 0x04
    s16 phase2;    // 0x06
    s16 unk8;      // 0x08
    s16 timer;     // 0x0A
    s16 type;      // 0x0C
    s16 mdlA;      // 0x0E model slot
    s16 mdlB;      // 0x10 model slot (-1 = none)
    s16 mdlC;      // 0x12 model slot
    s16 picked;    // 0x14
    s16 cell;      // 0x16
    s16 plr;       // 0x18
    u8 pad1A[2];   // 0x1A
    f32 alpha;     // 0x1C
} M553Item;

// lbl_1_bss_478 (size 0x14): item field state.
typedef struct M553State_s {
    s16 phase;     // 0x00
    s16 idx;       // 0x02
    s16 timer;     // 0x04
    s16 timer2;    // 0x06
    s16 nA;        // 0x08
    s16 nB;        // 0x0A
    s16 nTotal;    // 0x0C
    s16 allGone;   // 0x0E
    s16 hit;       // 0x10
    u8 pad12[2];   // 0x12
} M553State;

extern M553Col lbl_1_bss_0;
extern M553Shadow *lbl_1_bss_C;
extern M553Light *lbl_1_bss_10;
extern M553Cam *lbl_1_bss_14;
extern M553Plr lbl_1_bss_48C[2];
extern M553Snd lbl_1_bss_70C;
extern M553CamInit lbl_1_data_190[4];
extern M553Item lbl_1_bss_18[35];
extern M553State lbl_1_bss_478;

// m553.c
void fn_1_94C(s16 arg0);
void fn_1_10F4(void);
void fn_1_14F4(void);
s32 fn_1_1880(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_19A0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1ABC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B30(MGTIMER *arg0);
s32 fn_1_1B5C(MGTIMER *arg0);
void fn_1_1B84(MGTIMER *arg0);
s32 fn_1_1BBC(M553Work *work, s16 arg1, s16 arg2);
void fn_1_23CC(void);
void fn_1_28D4(Vec *arg0);
void fn_1_2B4C(Vec *arg0);
void fn_1_3350(s16 arg0);
s32 fn_1_3448(s16 arg0, f32 farg0);
void fn_1_35B8(s16 arg0);
void fn_1_36B4(void);
void fn_1_36E4(void);
void fn_1_3714(s16 arg0, s16 arg1);
void fn_1_377C(s16 arg0);
void fn_1_37DC(s16 arg0);
void fn_1_3854(s16 arg0, s16 arg1, s16 arg2);
void fn_1_38DC(s16 arg0, s16 arg1);
void fn_1_396C(s16 arg0);
void fn_1_3A18(s16 arg0);
void fn_1_3AC4(void);

// game.c
void fn_1_3AE4(M553Work *work);
s32 fn_1_6064(M553Work *work);
s16 fn_1_6170(void);
s32 fn_1_61A8(void);
s32 fn_1_6218(void);
s32 fn_1_6850(void);
s16 fn_1_6928(void);
s32 fn_1_6964(void);
s32 fn_1_6BDC(void);
s32 fn_1_6C0C(void);

// stage.c
void fn_1_D9A4(M553Work *work, M553Model *models, s32 *table);
void fn_1_DBF0(s16 arg0);
void fn_1_E234(s16 arg0, s32 *arg1);
void fn_1_E254(s16 arg0, s16 *arg1);
void fn_1_E844(OMOBJ *obj);
void fn_1_EC64(OMOBJ *obj);

#endif

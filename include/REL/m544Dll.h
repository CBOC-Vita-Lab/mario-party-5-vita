#ifndef _M544DLL_H
#define _M544DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"

// One entry of the model table lbl_1_bss_15C (stride 0x1C).
typedef struct M544Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M544Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M544Pad_s {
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
} M544Pad;

// Animation record of a model (stride 0x54, first at work+0x74).
typedef struct M544Anim_s {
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
} M544Anim;

// Scenery animation block, 0x30 bytes each, five of them from work + 0x1C8.
typedef struct M544Scen_s {
    s32 unk0;       // 0x00
    s32 timer;      // 0x04
    s32 unk8;       // 0x08
    s32 state;      // 0x0C
    u8 pad10[0x10];
    f32 f0;         // 0x20
    f32 f1;         // 0x24
    f32 f2;         // 0x28
    u8 pad2C[0x4];
} M544Scen;

// Per-player game state (bss_80, 2 entries of 0x28).
typedef struct M544Pl2_s {
    s16 unk0;       // 0x00
    s16 unk2;       // 0x02
    s16 step;       // 0x04
    s16 unk6;       // 0x06
    s16 timer;      // 0x08
    s16 unkA;       // 0x0A
    s16 mode;       // 0x0C
    s16 cnt;        // 0x0E
    Vec scale;      // 0x10
    char *hook;     // 0x1C
    s16 unk20;      // 0x20
    s16 unk22;      // 0x22
    s16 unk24;      // 0x24
    s16 unk26;      // 0x26
} M544Pl2;

// Cannon/target game state (bss_C, size 0x74).
typedef struct M544Game_s {
    s16 mode;       // 0x00
    s16 sub;        // 0x02
    s16 sel;        // 0x04
    u8 pad06[2];
    f32 alpha;      // 0x08
    s16 timerC;     // 0x0C
    s16 timerE;     // 0x0E
    s16 unk10;      // 0x10
    s16 idx;        // 0x12
    u8 pad14[2];
    s16 flag;       // 0x16
    char name[0x2C]; // 0x18
    Mtx mtx;        // 0x44
} M544Game;

// Main work struct lbl_1_bss_530 (size 0x2E8). Scenery state (0x1C8..0x297) is
// accessed with byte offsets in stage.c.
typedef struct M544Work_s {
    u8 pad00[4];           // 0x00
    M544Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M544Model *models;     // 0x58 (lbl_1_bss_15C)
    s32 *motData[2];       // 0x5C per-player motion id table
    s32 *jointData;        // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    s16 *jointMot;         // 0x70
    M544Anim anim[3];      // 0x74
    s32 *data;             // 0x170
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 flag178;           // 0x178
    u8 pad17C[0x4C];       // 0x17C
    M544Scen scen[5];      // 0x1C8
    u8 pad2B8[0x30];       // 0x2B8
} M544Work;

// Module control block lbl_1_bss_D0 (size 0x60); only the fields used so far are named.
typedef struct M544Ctl_s {
    s16 mode;            // 0x00
    s16 sub;             // 0x02
    u8 pad04[2];
    s16 unk6;            // 0x06
    u8 pad08[0x18];
    s16 unk20;           // 0x20 winner info: 0 = none, bit 0/1 = winning player(s)
    u8 pad22[2];
    MGTIMER *timer;      // 0x24
    s16 unk28;           // 0x28
    u8 pad2A[2];
    s16 ptclFlag;        // 0x2C set while the 3AD4 particle is active
    s16 flag2E;          // 0x2E
    s32 bgmId;           // 0x30
    s32 jingleId;        // 0x34
    s16 unk38;           // 0x38
    u8 pad3A[2];
    s32 fxId[6];         // 0x3C
    s16 fxPlaying[6];    // 0x54
} M544Ctl;

extern M544Ctl lbl_1_bss_D0;
extern M544Game lbl_1_bss_C;
extern M544Pl2 lbl_1_bss_80[2];

void fn_1_4098(s16 arg0, s16 arg1, s16 arg2);
void fn_1_4120(s16 arg0, s16 arg1);
void fn_1_41B0(s16 arg0);
void fn_1_425C(s16 arg0);


// Camera record (stride 0x50) of lbl_1_bss_8[4].
typedef struct M544Cam_s {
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
} M544Cam;

// Initial values of a camera record (lbl_1_data_210, stride 0x34).
typedef struct M544CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M544CamInit;

// Light record lbl_1_bss_4 (size 0x3C).
typedef struct M544Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M544Light;

// Shadow camera record lbl_1_bss_0 (size 0x50).
typedef struct M544Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M544Shadow;

// Particle emitter parameters (size 0x38), same layout as m507's effect.c.
typedef struct M544PtclParam_s {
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
} M544PtclParam;

extern M544Shadow *lbl_1_bss_0;
extern M544Light *lbl_1_bss_4;
extern M544Cam *lbl_1_bss_8;
extern M544Work lbl_1_bss_530;
extern M544Model lbl_1_bss_15C[35];
extern s16 lbl_1_bss_130[3][7];
extern M544CamInit lbl_1_data_210[4];
extern M544PtclParam lbl_1_data_370;

s32 fn_1_4328(M544Work *work);
s32 fn_1_4E08(void);
s32 fn_1_4E3C(void);
s32 fn_1_4EB4(void);
s32 fn_1_5098(void);
s32 fn_1_511C(void);
s32 fn_1_5158(void);
s32 fn_1_5514(void);
s32 fn_1_5544(void);
void fn_1_86BC(void);
void fn_1_89AC(OMOBJ *obj);
void fn_1_A144(s16 arg0);
void fn_1_A3F0(s16 plNo, s32 *tbl);
void fn_1_A410(s16 plNo, s16 *tbl);
void fn_1_A430(void);
void fn_1_A9A4(OMOBJ *obj);
void fn_1_ADBC(void);
void fn_1_AF60(OMOBJ *obj);
void fn_1_B318(OMOBJ *obj);

void fn_1_9EF8(void *work, M544Model *models, s32 *data);

// Defined in m544.c.
void fn_1_9C0(s16 arg0);
void fn_1_1168(void);
void fn_1_1570(void);
MGTIMER *fn_1_1A1C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1A90(MGTIMER *arg0);
s32 fn_1_1ABC(MGTIMER *arg0);
void fn_1_1AE4(MGTIMER *arg0);
s32 fn_1_1B1C(M544Work *work, s16 arg1, s16 arg2);
void fn_1_1E68(s16 arg0);
void fn_1_2330(void);
void fn_1_24AC(Vec *arg0);
void fn_1_2834(Vec *arg0, s16 arg1);
void fn_1_34D0(void);
void fn_1_35DC(s16 arg0);
void fn_1_39E8(Vec *arg0, Vec *arg1, f32 farg0);
void fn_1_3EF8(void);
void fn_1_3F28(void);
void fn_1_3F58(s16 arg0, s16 arg1);
void fn_1_3FC0(s16 arg0);
void fn_1_4020(s16 arg0);
void fn_1_4308(void);

// Defined in game.c (bss of that unit).
extern void *lbl_1_bss_820;
extern s16 lbl_1_bss_824;
extern s16 lbl_1_bss_826;

extern M544Work *lbl_1_bss_914;

#endif

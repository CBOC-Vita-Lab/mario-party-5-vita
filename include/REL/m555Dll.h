#ifndef _M555DLL_H
#define _M555DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// One entry of the model table lbl_1_bss_1A84 (stride 0x1C).
typedef struct M555Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M555Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M555Pad_s {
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
} M555Pad;

// Animation record of a player model (stride 0x54, first at work+0x74).
typedef struct M555Anim_s {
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
} M555Anim;

// Main work struct lbl_1_bss_2D38 (size 0x2E8).
typedef struct M555Work_s {
    u8 pad00[4];           // 0x00
    M555Pad pl[2];         // 0x04
    u8 pad3C[0x1C];        // 0x3C
    M555Model *models;     // 0x58 (lbl_1_bss_1A84)
    s32 *motData[2];       // 0x5C per-player motion data id table
    u8 pad64[4];           // 0x64
    s16 *motId[2];         // 0x68 per-player created motion ids
    u8 pad70[4];           // 0x70
    M555Anim anim[2];      // 0x74
    u8 pad11C[0x54];       // 0x11C
    s32 *data;             // 0x170
    s16 stageMode;         // 0x174
    u8 pad176[2];          // 0x176
    s32 unk178;            // 0x178
    u8 pad17C[0x16C];      // 0x17C..0x2E7
} M555Work;

// Camera record (stride 0x50) of lbl_1_bss_8.
typedef struct M555Cam_s {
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
} M555Cam;

// Initial values of a camera record (lbl_1_data_150, stride 0x34).
typedef struct M555CamInit_s {
    Vec target;   // 0x00
    Vec rot;      // 0x0C
    f32 zoom;     // 0x18
    f32 aspect;   // 0x1C
    f32 vpX;      // 0x20
    f32 vpY;      // 0x24
    f32 vpW;      // 0x28
    f32 vpH;      // 0x2C
    f32 fov;      // 0x30
} M555CamInit;

// Light record lbl_1_bss_4 (size 0x3C).
typedef struct M555Light_s {
    s16 id;       // 0x00
    u8 pad02[2];
    Vec pos;      // 0x04
    Vec rot;      // 0x10
    Vec target;   // 0x1C
    Vec dir;      // 0x28
    f32 dist;     // 0x34
    GXColor col;  // 0x38
} M555Light;

// Shadow camera record lbl_1_bss_0 (size 0x50).
typedef struct M555Shadow_s {
    Vec pos;      // 0x00
    Vec rot;      // 0x0C
    Vec target;   // 0x18
    u8 pad24[0xC];// 0x24
    Vec up;       // 0x30
    u8 pad3C[0xC];
    f32 dist;     // 0x48
    f32 tpLvl;    // 0x4C
} M555Shadow;

// Per-fish record inside the game state (stride 0x30).
typedef struct M555GsEnt_s {
    s16 pad0;    // 0x00
    s16 step;    // 0x02
    s16 pad4;    // 0x04
    s16 timer;   // 0x06
    f32 baseY;   // 0x08
    f32 ang;     // 0x0C
    f32 pad10;   // 0x10
    f32 pad14;   // 0x14
    f32 vx;      // 0x18
    f32 vy;      // 0x1C
    f32 f20;     // 0x20
    f32 f24;     // 0x24
    f32 f28;     // 0x28
    f32 f2C;     // 0x2C
} M555GsEnt;

// Game state lbl_1_bss_1894 (size 0x1E8), owned by game.c; the tail holds the sound ids.
typedef struct M555Snd_s {
    s16 step;         // 0x00
    s16 st2;          // 0x02
    s16 st4;          // 0x04
    s16 st6;          // 0x06
    s32 frame;        // 0x08
    s16 mode;         // 0x0C (index of the sequence callback that ran last)
    u8 pad0E[0x26 - 0x0E];
    s16 unk26;        // 0x26
    s16 winner;       // 0x28 (0 none, 1/2 = player index + 1... see fn_1_6AF0)
    s16 unk2A;        // 0x2A
    s16 unk2C;        // 0x2C
    s16 unk2E;        // 0x2E
    s16 unk30;        // 0x30
    s16 unk32;        // 0x32
    s16 unk34;        // 0x34
    s16 unk36;        // 0x36
    s16 unk38;        // 0x38
    u8 pad3A[2];
    f32 unk3C;        // 0x3C
    s16 unk40;        // 0x40
    u8 pad42[0x84 - 0x42];
    M555GsEnt ent[4]; // 0x84 (one per swimming model 0x60..0x63)
    s16 unk144;       // 0x144
    s16 unk146;       // 0x146
    s16 unk148;       // 0x148
    s16 unk14A;       // 0x14A
    u8 pad14C[0x154 - 0x14C];
    Vec basePos;      // 0x154 winner model position (camera/bob base)
    s16 unk160;       // 0x160
    u8 pad162[2];
    f32 unk164;       // 0x164
    Vec camPos0;      // 0x168 camera pos saved at the start
    u8 pad174[0x178 - 0x174];
    s16 unk178;       // 0x178
    u8 pad17A[2];
    f32 unk17C;       // 0x17C

    s16 fogOn;        // 0x180
    s16 fogReq;       // 0x182
    f32 fogStart;     // 0x184
    f32 fogEnd;       // 0x188
    u8 fogR;          // 0x18C
    u8 fogG;          // 0x18D
    u8 fogB;          // 0x18E
    u8 pad18F[0x194 - 0x18F];
    s32 bgmId;        // 0x194
    s32 jingleId;     // 0x198
    u8 pad19C[4];
    s32 fxId[12];     // 0x1A0
    s16 fxPlaying[12];// 0x1D0
} M555Snd;

// Per-player game record, lbl_1_bss_120C[2] (stride 0x344). Field names are provisional.
typedef struct M555Plr_s {
    u8 pad00[2];     // 0x00
    s16 unk2;        // 0x02
    u8 pad04[4];     // 0x04
    s16 unk8;        // 0x08
    s16 unkA;        // 0x0A
    s16 unkC;        // 0x0C
    s16 unkE;        // 0x0E
    s16 unk10;       // 0x10
    s16 unk12;       // 0x12
    s16 hp;          // 0x14 hit points (starts at 5)
    s16 unk16;       // 0x16
    s16 unk18;       // 0x18
    s16 unk1A;       // 0x1A (1 for both players at start)
    u8 pad1C[4];     // 0x1C
    f32 tiltX;       // 0x20
    f32 tiltY;       // 0x24
    u8 pad28[8];     // 0x28
    f32 vx;          // 0x30
    f32 vy;          // 0x34
    u8 pad38[4];     // 0x38
    f32 ax;          // 0x3C
    f32 ay;          // 0x40
    Vec lastPos;     // 0x44 pointer-model position of the previous frame
    s16 unk50;       // 0x50
    s16 unk52;       // 0x52
    s16 unk54;       // 0x54 (CPU level index)
    s16 unk56;       // 0x56 (CPU state)
    u8 pad58[4];     // 0x58
    s16 unk5C;       // 0x5C
    s16 unk5E;       // 0x5E
    Vec cand[0x24];      // 0x60 CPU aim candidates (one per probe)
    f32 candDist[0x24];  // 0x210
    s16 candKind[0x24];  // 0x2A0 (-1 none, 0 particle, 1 wall)
    s16 unk2E8;      // 0x2E8
    s16 unk2EA;      // 0x2EA
    u8 pad2EC[4];    // 0x2EC
    Vec aim;         // 0x2F0
    s16 unk2FC;      // 0x2FC
    s16 unk2FE;      // 0x2FE
    u8 pad300[2];    // 0x300
    s16 unk302;      // 0x302
    s16 unk304;      // 0x304
    u8 pad306[2];    // 0x306
    Vec tgt;         // 0x308 CPU target position
    Vec selfPos;     // 0x314 own position when the target was picked
    f32 unk320;      // 0x320
    f32 unk324;      // 0x324
    f32 unk328;      // 0x328
    s16 unk32C;      // 0x32C
    s16 unk32E;      // 0x32E
    s16 unk330;      // 0x330
    u8 pad332[2];    // 0x332
    s32 aiBtn;       // 0x334
    s32 aiBtnDown;   // 0x338
    s32 aiStkX;      // 0x33C
    s32 aiStkY;      // 0x340
} M555Plr;

extern M555Shadow *lbl_1_bss_0;
extern M555Light *lbl_1_bss_4;
extern M555Cam *lbl_1_bss_8;
extern M555Snd lbl_1_bss_1894;
extern M555CamInit lbl_1_data_150[4];

// Typed views of the remaining bss blobs (defined in m555.c).
#include "REL/m555Dll/bss.h"

// Called by every caller with 2 args (index, volume/time); the callee only uses arg0.
void fn_1_2E60(s16 arg0, s16 arg1);

#endif

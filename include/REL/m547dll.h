#ifndef _M547DLL_H
#define _M547DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

// Per-player control record, 0x1C bytes each, at the start of the work area.
// ORIGINAL BUG: fn_1_6890 clears/fills bytes up to +0x1E, running into the next record's first word (unused).
typedef struct M547Chara {
    OMOBJMAN *objMan;   /* 0x00 object manager (record 0 only; record 1 holds padding) */
    s16 player;     /* 0x04 GwPlayerConf index */
    s16 charNo;     /* 0x06 */
    s16 dif;        /* 0x08 0 = human, else CPU level + 1 */
    s16 padNo;      /* 0x0A */
    s32 btn;        /* 0x0C */
    s32 btnDown;    /* 0x10 */
    s8 stkX;        /* 0x14 */
    s8 stkY;        /* 0x15 */
    u16 btnRep;     /* 0x16 */
    s8 subX;        /* 0x18 */
    s8 subY;        /* 0x19 */
    u8 trigL;       /* 0x1A */
    u8 trigR;       /* 0x1B */
} M547Chara;        /* DStk (+0x1C) and DStkRep (+0x1D) are written via byte offsets */

// Model slot records: 0x1C bytes each.
typedef struct M547Slot {
    s16 model;      /* 0x00 */
    s16 pad2;
    f32 pos[3];     /* 0x04 */
    f32 rot[3];     /* 0x10 */
} M547Slot;

// The 0x348-byte model block (lbl_1_bss_E8): 30 slots of 0x1C bytes.
typedef struct M547Models {
    M547Slot slot[13];      /* 0x000 stage props */
    M547Slot chara[2];      /* 0x16C player characters */
    M547Slot spot[2];       /* 0x1A4 models created in fn_1_2CE4 from here on */
    M547Slot sky;           /* 0x1DC */
    M547Slot ball[2];       /* 0x1F8 */
    M547Slot item[2];       /* 0x230 */
    M547Slot para;          /* 0x268 */
    M547Slot frame[2];      /* 0x284 */
    M547Slot cloud[2];      /* 0x2BC */
    M547Slot light[2];      /* 0x2F4 */
    M547Slot spare;         /* 0x32C */
} M547Models;

// Per-player motion/attribute record, 0x24 bytes each, at work + 0x50.
typedef struct M547Rec {
    s16 motion;         /* 0x00 */
    s16 motionPrev;     /* 0x02 */
    f32 speed;          /* 0x04 */
    f32 speedPrev;      /* 0x08 */
    f32 time;           /* 0x0C */
    f32 timePrev;       /* 0x10 */
    f32 maxTime;        /* 0x14 */
    u32 attr;           /* 0x18 */
    u32 attrPrev;       /* 0x1C */
    u32 attrReset;      /* 0x20 */
} M547Rec;

// Scenery animation block, 0x30 bytes each, six of them from work + 0xF0.
typedef struct M547Scen {
    s32 unk0;       /* 0x00 */
    s32 timer;      /* 0x04 */
    s32 unk8;       /* 0x08 */
    s32 state;      /* 0x0C */
    u8 pad10[0x10];
    f32 f0;         /* 0x20 */
    f32 f1;         /* 0x24 */
    f32 f2;         /* 0x28 */
    u8 pad2C[0x4];
} M547Scen;

typedef struct M547Anim {
    u32 ids[7];     /* CharMotionCreate data ids for one character */
} M547Anim;

// Module work area lbl_1_bss_488 (size 0x210).
typedef struct M547Work {
    M547Chara chara[2];     /* 0x00 */
    u8 unk38[0x4];
    M547Models *slots;      /* 0x3C */
    u32 *anims[2];          /* 0x40 motion data ids per player */
    s16 *motions[2];        /* 0x48 motion handles per player */
    M547Rec rec[2];         /* 0x50 */
    s32 *dataIds;           /* 0x98 */
    s16 unk9C;              /* 0x9C */
    u8 pad9E[2];
    s32 state;              /* 0xA0 */
    s32 substate;           /* 0xA4 */
    s32 count;              /* 0xA8 */
    s32 mask;               /* 0xAC */
    s32 cnt[3];             /* 0xB0: [0] is a phase counter, [1] and [2] the players' press counters */
    s32 tick;               /* 0xBC */
    HuVecF pos[4];          /* 0xC0 */
    M547Scen scen[6];       /* 0xF0 */
} M547Work;

typedef void (*M547DrawFunc)(void);

typedef struct M547Pair {
    s32 a;
    s32 b;
} M547Pair;

extern M547Work *lbl_1_bss_6E8;

extern HuVecF lbl_1_data_280;
extern HuVecF lbl_1_data_28C;
extern HuVecF lbl_1_data_298;
extern s32 lbl_1_data_2A4[2];
extern s32 lbl_1_bss_6D4[5];
extern M547Models lbl_1_bss_E8;
extern M547Work lbl_1_bss_488;
extern HuVecF lbl_1_bss_458;
extern OMOBJ *lbl_1_bss_484;
extern s32 lbl_1_bss_24[4];
extern u32 lbl_1_bss_34;
extern HuVecF lbl_1_bss_38[3];
extern OMCAMERAVIEW lbl_1_bss_78[4];
extern s16 lbl_1_bss_480[2];
extern s32 lbl_1_bss_430[4];
extern HuVecF lbl_1_bss_440[2];
extern HuVecF lbl_1_bss_464;
extern s16 lbl_1_bss_470[8];
extern s16 lbl_1_bss_2;

void fn_1_2648(s32 arg0);

// stage.c
void fn_1_86B8(M547Work *work, M547Models *models, s32 *data);
void fn_1_8904(s16 arg0);
void fn_1_8B9C(u32 *arg0, u32 *arg1);
void fn_1_8BC0(s16 *arg0, s16 *arg1);
void fn_1_8BE4(void);
void fn_1_8D2C(OMOBJ *obj);
void fn_1_91E8(void);
void fn_1_933C(OMOBJ *obj);
void fn_1_954C(OMOBJ *obj);

#endif

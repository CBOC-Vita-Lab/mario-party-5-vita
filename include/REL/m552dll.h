#ifndef M552DLL_H
#define M552DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/charman.h"
#include "game/wipe.h"

// Model slot (0x1C bytes). lbl_1_bss_84 holds 0x25 of these; the work block points at it.
typedef struct M552Model {
    s16 mdl;            /* 0x00 Hu3D model id (-1 = unused) */
    u8 pad02[2];
    Vec pos;            /* 0x04 */
    Vec rot;            /* 0x10 */
} M552Model;            /* size 0x1C */

// Effect model record (0x28 bytes): lbl_1_bss_490 / 530 / 710 / 1200 / 1340.
typedef struct M552Eff {
    s32 state;          /* 0x00 */
    s32 cnt;            /* 0x04 */
    s32 unk8;           /* 0x08 */
    s16 mdl;            /* 0x0C */
    u8 pad0E[2];
    Vec pos;            /* 0x10 */
    Vec rot;            /* 0x1C */
} M552Eff;              /* size 0x28 */

// Per-player record (0x1C bytes), 2 entries at work+0x04.
typedef struct M552Rec {
    s16 player;         /* 0x00 player index */
    s16 chr;            /* 0x02 char no */
    s16 dif;            /* 0x04 CPU difficulty + 1 (0 = human) */
    s16 padNo;          /* 0x06 */
    s32 btn;            /* 0x08 */
    s32 btnDown;        /* 0x0C */
    s8 stkX;            /* 0x10 */
    s8 stkY;            /* 0x11 */
    u16 btnRep;         /* 0x12 */
    s8 subStkX;         /* 0x14 */
    s8 subStkY;         /* 0x15 */
    u8 trigL;           /* 0x16 */
    u8 trigR;           /* 0x17 */
    u8 dStk;            /* 0x18 */
    u8 dStkRep;         /* 0x19 */
    u8 pad1A[2];
} M552Rec;              /* size 0x1C */

// Motion/state block (0x54 bytes), 2 entries at work+0x50.
typedef struct M552Plr {
    s16 mot;            /* 0x00 */
    s16 motCur;         /* 0x02 */
    f32 speed;          /* 0x04 */
    f32 speedCur;       /* 0x08 */
    f32 time;           /* 0x0C */
    f32 timeCur;        /* 0x10 */
    f32 maxTime;        /* 0x14 */
    u32 attrSet;        /* 0x18 */
    u32 attrCur;        /* 0x1C */
    u32 attrReset;      /* 0x20 */
    s32 endFlag;        /* 0x24 */
    s16 reqFlag;        /* 0x28 */
    s16 reqMot;         /* 0x2A */
    f32 reqTime;        /* 0x2C */
    u32 reqAttr;        /* 0x30 */
    u32 reqAttrReset;   /* 0x34 */
    s16 shiftState;     /* 0x38 */
    s16 shiftMot;       /* 0x3A */
    u32 shiftAttr;      /* 0x3C */
    f32 shiftSpeed;     /* 0x40 */
    f32 shiftLen;       /* 0x44 */
    f32 shiftTime;      /* 0x48 */
    f32 shiftMax;       /* 0x4C */
    u8 pad50[4];        /* 0x50 */
} M552Plr;              /* size 0x54 */

// Main work block lbl_1_bss_4794 (0x170 bytes).
typedef struct M552Work {
    OMOBJMAN *objMan;   /* 0x000 */
    M552Rec rec[2];     /* 0x004 */
    M552Model *models;  /* 0x03C points at lbl_1_bss_84 */
    s32 *motData[2];    /* 0x040 */
    s16 *motId[2];      /* 0x048 */
    M552Plr plr[2];     /* 0x050 */
    s32 *data;          /* 0xF8 model data id table (lbl_1_data_0) */
    s16 stageArg;       /* 0xFC set by fn_1_B588 */
    u8 padFE[2];
    s32 flow[4];        /* 0x100 [0] mode, [1] sub-mode, [2+i] fighter i state ([2] doubles as the winner index in the result mode) */
    s32 cnt[4];         /* 0x110 [i] slide timer of fighter i ([0] doubles as the frame counter in the intro modes), [2+i] rotate timer */
    u8 pad120[0x140 - 0x120];
    struct {
        f32 dx;         /* 0x140 */
        f32 dy;         /* 0x144 */
        f32 rotStep;    /* 0x148 */
    } mv[2];            /* 0x140 */
    u8 pad158[0x170 - 0x158];
} M552Work;             /* size 0x170 */

// Score popup record (0x34 bytes), 4 per fighter at ply+0x174.
typedef struct M552Pop {
    s32 active;         /* 0x00 */
    s32 val;            /* 0x04 */
    f32 x;              /* 0x08 */
    f32 y;              /* 0x0C */
    s32 unk10;          /* 0x10 */
    s32 unk14;          /* 0x14 */
    s32 t;              /* 0x18 */
    s32 phase;          /* 0x1C */
    s32 spr[5];         /* 0x20 */
} M552Pop;              /* size 0x34 */

// Cell effect-model slot (s32): pool pieces hold a model/effect id, a fighter's held copy an index into lbl_1_bss_1340.
typedef struct M552Slot {
    s32 idx;
} M552Slot;

// Block piece (0x98 bytes). The pool is lbl_1_bss_3700+0xC (0x14 entries); a fighter's held piece is a copy
// of one at ply+0xC.
typedef struct M552Cube {
    s32 on;             /* 0x00 */
    s32 type;           /* 0x04 shape index into lbl_1_data_410 (w,h pairs) */
    f32 x;              /* 0x08 */
    f32 y;              /* 0x0C */
    f32 z;              /* 0x10 */
    f32 ang;            /* 0x14 rotation 0/90/180/270 */
    s8 grid[25];        /* 0x18 5x5 cell colours */
    u8 pad31[3];
    M552Slot mdl[25];   /* 0x34 cell effect model slots */
} M552Cube;             /* size 0x98 */

// Per-fighter block (0x254 bytes), 2 entries at lbl_1_bss_3700+0xBEC.
typedef struct M552Ply {
    Vec pos;            /* 0x000 */
    s32 held;           /* 0x00C held piece present (body 0xC..0xA3 is a copy of a pool piece) */
    s32 type;           /* 0x010 */
    f32 cx;             /* 0x014 */
    f32 cy;             /* 0x018 */
    f32 cz;             /* 0x01C */
    f32 ang;            /* 0x020 */
    s8 grid[25];        /* 0x024 */
    u8 pad3D[3];
    M552Slot mdl[25];   /* 0x040 */
    s32 cellX;          /* 0x0A4 */
    s32 cellY;          /* 0x0A8 */
    s8 board[35];       /* 0x0AC 5x7 placed cells */
    u8 padCF;
    s32 bmdl[35];       /* 0x0D0 */
    s8 cnt[4];          /* 0x15C */
    s32 timer;          /* 0x160 */
    s32 idx;            /* 0x164 */
    s32 step;           /* 0x168 */
    s32 score;          /* 0x16C */
    s32 target;         /* 0x170 */
    M552Pop pop[4];     /* 0x174 */
    s32 unk244;         /* 0x244 */
    s32 unk248;         /* 0x248 */
    s32 unk24C;         /* 0x24C */
    s32 unk250;         /* 0x250 */
} M552Ply;              /* size 0x254 */

// lbl_1_bss_3700 (0x1094 bytes): piece pool, then the two fighters.
typedef struct M552Game {
    s32 unk0;           /* 0x000 */
    s32 cubeIdx;        /* 0x004 ring index of the next pool piece */
    s32 unk8;           /* 0x008 */
    M552Cube cube[0x14];    /* 0x00C */
    M552Ply p[2];       /* 0xBEC */
} M552Game;             /* size 0x1094 */

extern M552Game lbl_1_bss_3700;
extern s32 lbl_1_bss_0;
extern OMOBJ *lbl_1_bss_4;
extern s16 lbl_1_bss_8;
extern u8 lbl_1_bss_A;
extern s16 lbl_1_bss_C[2][2];
extern OMCAMERAVIEW lbl_1_bss_14[4];
extern M552Model lbl_1_bss_84[0x25];
extern M552Eff lbl_1_bss_490[4];
extern M552Eff lbl_1_bss_530[0xC];
extern M552Eff lbl_1_bss_710[0x46];
extern M552Eff lbl_1_bss_1200[8];
extern M552Eff lbl_1_bss_1340[0xD0];
extern s16 lbl_1_bss_33C0;
extern s16 lbl_1_bss_33C2[2][200];
extern s16 lbl_1_bss_36E2[2][7];
extern M552Work lbl_1_bss_4794;

extern s32 lbl_1_data_0[0x30];
extern u32 lbl_1_data_C0[0x28];

#endif

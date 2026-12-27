#ifndef M554DLL_H
#define M554DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/charman.h"
#include "game/wipe.h"

// Model slot used by the scene (0x1C bytes). The work area lbl_1_bss_10C holds 0x5C of these.
typedef struct M554Obj {
    s16 mdl;            /* 0x00 Hu3D model id (-1 = unused) */
    u8 pad02[2];
    Vec pos;            /* 0x04 */
    Vec rot;            /* 0x10 */
} M554Obj;              /* size 0x1C */

// lbl_1_data_54 entry (0x14 bytes, 13 entries)
typedef struct M554Entry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} M554Entry;            /* size 0x14 */

// Per-player record (0x1C bytes), 2 entries at lbl_1_bss_B1C+0x04. Filled from GwPlayerConf and
// the pad arrays (HuPad*) once a frame by fn_1_6E80.
typedef struct M554Rec {
    s16 player;         /* 0x00 player index */
    s16 chr;            /* 0x02 char no (index into lbl_1_data_54) */
    s16 dif;            /* 0x04 CPU difficulty + 1 (0 = human) */
    s16 padNo;          /* 0x06 */
    s32 btn;            /* 0x08 HuPadBtn (stored widened) */
    s32 btnDown;        /* 0x0C HuPadBtnDown (stored widened) */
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
} M554Rec;              /* size 0x1C */

// Per-side motion/state block (0x54 bytes), 2 entries at lbl_1_bss_B1C+0x50.
// Driven by the object function fn_1_7490 (motion/attr change requests -> Hu3D calls).
typedef struct M554Plr {
    s16 mot;            /* 0x00 requested motion index */
    s16 motCur;         /* 0x02 current motion index */
    f32 speed;          /* 0x04 requested motion speed */
    f32 speedCur;       /* 0x08 */
    f32 time;           /* 0x0C requested/current motion time */
    f32 timeCur;        /* 0x10 */
    f32 maxTime;        /* 0x14 */
    u32 attrSet;        /* 0x18 attr to set */
    u32 attrCur;        /* 0x1C */
    u32 attrReset;      /* 0x20 attr to reset */
    s32 endFlag;        /* 0x24 motion ended */
    s16 chainF;         /* 0x28 chain to the next motion when this one ends */
    s16 chainMot;       /* 0x2A */
    f32 chainTime;      /* 0x2C */
    u32 chainAttrSet;   /* 0x30 */
    u32 chainAttrReset; /* 0x34 */
    s16 shiftMode;      /* 0x38 */
    s16 shiftMot;       /* 0x3A */
    u32 shiftFlags;     /* 0x3C */
    f32 shiftStart;     /* 0x40 */
    f32 shiftLen;       /* 0x44 */
    f32 shiftTime;      /* 0x48 */
    f32 shiftMax;       /* 0x4C */
    u8 pad50[4];
} M554Plr;              /* size 0x54 */

// Generic effect record (0x3C bytes); stage.c views it as drift / sparkle / scroller effects.
typedef struct M554Fx {
    s32 state;          /* 0x00 */
    s32 cnt;            /* 0x04 */
    u8 pad08[0x3C - 8];
} M554Fx;               /* size 0x3C */

// Shared work block lbl_1_bss_B1C (0x814 bytes). Offsets verified against the asm.
typedef struct M554Work {
    OMOBJMAN *objMan;   /* 0x000 */
    M554Rec rec[2];     /* 0x004 */
    M554Obj *objs;      /* 0x03C points at lbl_1_bss_10C */
    M554Entry *unk40[2]; /* 0x040 motion id tables (per player) */
    s16 *unk48[2];      /* 0x048 motion table pointers (per player) */
    M554Plr plr[2];     /* 0x050 */
    s32 *dataNums;      /* 0x0F8 data number table */
    s16 unkFC;          /* 0x0FC */
    u8 padFE[2];
    s32 unk100;         /* 0x100 state index */
    s32 unk104;         /* 0x104 */
    s32 unk108;         /* 0x108 */
    s32 unk10C;         /* 0x10C current side */
    s32 unk110[4];      /* 0x110 timers */
    s32 unk120;         /* 0x120 state/stage counter */
    s32 unk124[2][2];   /* 0x124 */
    f32 unk134[2][4];   /* 0x134 */
    s32 unk154[2][60];   /* 0x154 ring buffer per side */
    u8 pad334[0x364 - 0x334];
    M554Fx fx[10];      /* 0x364 effect records, see stage.c for the per-kind views */
    u8 pad5BC[0x814 - 0x5BC];
} M554Work;             /* size 0x814 */

// Control blocks (lbl_1_bss_14 and lbl_1_bss_6C)
typedef struct M554Ctl14 {
    s32 state;          /* 0x00 */
    s32 timer;          /* 0x04 */
    f32 maxTime;        /* 0x08 (float: compared with Hu3DMotionTimeGet) */
} M554Ctl14;            /* size 0x0C, 7 entries */

typedef struct M554Ctl6C {
    s16 kind;           /* 0x00 */
    u8 pad02[2];
    s32 side;           /* 0x04 */
    s32 count;          /* 0x08 */
} M554Ctl6C;            /* size 0x0C, 2 entries */

// Shared globals (defined in src/REL/m554dll/m554.c)
extern s32 lbl_1_data_0;
extern s32 lbl_1_data_4[0x14];
extern M554Entry lbl_1_data_54[0xD];
extern s32 lbl_1_data_1C0;

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_4;
extern M554Work lbl_1_bss_B1C;
extern M554Obj lbl_1_bss_10C[0x5C];
extern OMCAMERAVIEW lbl_1_bss_98[4];
extern M554Ctl14 lbl_1_bss_14[7];
extern M554Ctl6C lbl_1_bss_6C[2];

#endif

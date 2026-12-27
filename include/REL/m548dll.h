#ifndef _M548DLL_H
#define _M548DLL_H

#include "dolphin.h"
#include "game/object.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"

typedef struct M548Rand {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} M548Rand;

typedef struct M548Layout {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} M548Layout;

typedef struct M548Anim {
    u32 ids[5];     /* CharMotionCreate data ids; [1] is the motion used by CharMotionUpdateSet */
} M548Anim;

// Module control block lbl_1_bss_3D0 (size 0x20)
typedef struct M548Ctl {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 pad_e[0x2];
    f32 unk10[2];
    f32 unk18[2];
} M548Ctl;

typedef struct M548Count {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} M548Count;

typedef struct M548Pos {
    f32 x;
    f32 y;
    f32 z;
} M548Pos;

typedef struct M548Vec3F {
    f32 x;
    f32 y;
    f32 z;
} M548Vec3F;

typedef struct M548Mot {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    M548Vec3F pos;
} M548Mot;

extern M548Mot lbl_1_bss_3B8;

typedef struct M548Ivec3 {
    s32 x;
    s32 y;
    s32 z;
} M548Ivec3;

typedef struct M548Pair {
    f32 x;
    f32 y;
} M548Pair;

typedef struct M548Counter {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} M548Counter;

typedef void (*M548DrawFunc)(void);

// Per-player control record, 0x1C bytes each, at the start of the work area.
// ORIGINAL BUG: fn_1_6890 clears/fills bytes up to +0x1E, running into the next record's first word (unused).
typedef struct M548Chara {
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
} M548Chara;        /* DStk (+0x1C) and DStkRep (+0x1D) are written via byte offsets */

// Model slot records: 0x1C bytes each.
typedef struct M548Slot {
    s16 model;      /* 0x00 */
    s16 pad2;
    f32 pos[3];     /* 0x04 */
    f32 rot[3];     /* 0x10 */
} M548Slot;

// The 0x230-byte model block (lbl_1_bss_154): 20 slots of 0x1C bytes.
typedef struct M548Models {
    M548Slot stage[12];     /* 0x000 stage props */
    M548Slot chara[2];      /* 0x150 player characters */
    M548Slot shadow;        /* 0x188 */
    M548Slot extra[5];      /* 0x1A4 */
} M548Models;

// Per-player motion/attribute record, 0x24 bytes each, at work + 0x50.
typedef struct M548Rec {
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
} M548Rec;

// Scenery animation block, 0x30 bytes each, five of them from work + 0xF0.
typedef struct M548Scen {
    s32 unk0;       /* 0x00 */
    s32 timer;      /* 0x04 */
    s32 unk8;       /* 0x08 */
    s32 state;      /* 0x0C */
    u8 pad10[0x10];
    f32 f0;         /* 0x20 */
    f32 f1;         /* 0x24 */
    f32 f2;         /* 0x28 */
    u8 pad2C[0x4];
} M548Scen;

// Module work area lbl_1_bss_3F0 (size 0x1E0).
typedef struct M548Work {
    M548Chara chara[2];     /* 0x00 */
    u8 unk38[0x4];
    M548Models *slots;      /* 0x3C */
    u32 *anims[2];          /* 0x40 motion data ids per player */
    s16 *motions[2];        /* 0x48 motion handles per player */
    M548Rec rec[2];         /* 0x50 */
    s32 *dataIds;           /* 0x98 */
    s16 unk9C;              /* 0x9C */
    u8 pad9E[2];
    s32 state;              /* 0xA0 */
    s32 substate;           /* 0xA4 */
    s32 count;              /* 0xA8 */
    u8 padAC[0x4];
    s32 frame;              /* 0xB0 */
    s32 unkB4;              /* 0xB4 */
    s32 unkB8;              /* 0xB8 */
    u8 padBC[0x4];
    f32 unkC0;              /* 0xC0 */
    u8 padC4[0x8];
    f32 unkCC;              /* 0xCC */
    f32 unkD0;              /* 0xD0 */
    f32 unkD4;              /* 0xD4 */
    f32 unkD8;              /* 0xD8 */
    u8 padDC[0x14];
    M548Scen scen[5];       /* 0xF0 */
} M548Work;

extern M548Work lbl_1_bss_3F0;
extern M548Pos lbl_1_bss_38;
extern M548Pos lbl_1_bss_44;
extern s16 lbl_1_bss_50;
extern MGTIMER *lbl_1_bss_54;
extern OMCAMERAVIEW lbl_1_bss_58[8];
extern s16 lbl_1_bss_138[2][7];
extern M548Models lbl_1_bss_154;
extern M548Layout lbl_1_bss_384[2];
extern s16 lbl_1_bss_3B4;
extern M548Ctl lbl_1_bss_3D0;
extern M548Rand lbl_1_bss_0[2];
extern s16 lbl_1_bss_5D0;
extern M548Count lbl_1_bss_5D2;
extern s32 lbl_1_bss_20[2];
extern f32 lbl_1_bss_28;
extern s32 lbl_1_data_398;
extern M548Layout lbl_1_data_0[0xD];
extern s32 lbl_1_data_138[12];
extern s32 lbl_1_data_168[7];
extern M548Anim lbl_1_data_184[0xD];
extern M548Pair lbl_1_data_288[13];
extern MGSEQ_PARAM lbl_1_data_2F0;
extern M548DrawFunc lbl_1_data_318[8];
extern char lbl_1_data_338[0x19];
extern char lbl_1_data_351[8];
extern char lbl_1_data_359[7];
extern char lbl_1_data_360[7];
extern char lbl_1_data_367[7];
extern char lbl_1_data_36E[0xB];
extern char lbl_1_data_379[0xB];
extern char lbl_1_data_384[0xB];
extern char lbl_1_data_38F[9];


// Shared-from-other-units prototypes (game and stage parts of this module)
void fn_1_202C(void);
void fn_1_23A4(void);
void fn_1_257C(void);
void fn_1_282C(void);
void fn_1_2AD4(void);
void fn_1_309C(void);
void fn_1_3DCC(void);
void fn_1_4F44(void);
void fn_1_5014(s32 arg0);
void fn_1_54C0(void);
void fn_1_59FC(void);
void fn_1_5D84(void);
void fn_1_5DF4(void);
void fn_1_6350(s16 arg0);
void fn_1_65E8(u32 *arg0, u32 *arg1);
void fn_1_660C(s16 *, s16 *);
void fn_1_6630(void);
void fn_1_6890(OMOBJ *obj);
void fn_1_6D4C(void);
void fn_1_6EA0(OMOBJ *obj);
void fn_1_70B0(OMOBJ *obj);
struct M548Work;
void fn_1_6104(M548Work *arg0, M548Models *arg1, s32 *arg2);
void fn_1_1D84(OMOBJ *obj);
void fn_1_1CB4(void);
s32 fn_1_4658(s16 arg0);
void fn_1_4AA0(OMOBJ *obj);
void fn_1_4FC4(HuVecF arg0);
void fn_1_5098(OMOBJ *obj);
void fn_1_194C(void);
s32 fn_1_196C(void);

// Engine random generator (src/game/main.c); signed, so % 2 compiles as in the original.
int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

#endif

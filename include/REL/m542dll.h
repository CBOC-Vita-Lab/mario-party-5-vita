#ifndef _M542DLL_H
#define _M542DLL_H

#include "dolphin.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/mg/seqman.h"

// One entry of the model table lbl_1_bss_1588 (stride 0x1C).
typedef void (*M542Func)(void);

typedef struct M542Model_s {
    s16 modelId;   // 0x00
    u16 pad02;     // 0x02
    Vec pos;       // 0x04
    Vec rot;       // 0x10
} M542Model;

// Per-player record of the work struct (stride 0x1C, first at work+0x04).
typedef struct M542Pad_s {
    s16 plIdx;     // 0x00 index into GwPlayerConf
    s16 charNo;    // 0x02
    s16 dif;       // 0x04 CPU difficulty + 1 (0 = human)
    s16 padNo;     // 0x06
    s32 btn;       // 0x08
    s32 btnDown;   // 0x0C
    s8 stkX;       // 0x10
    s8 stkY;       // 0x11
    u16 btnRep;    // 0x12
    s8 subStkX;    // 0x14
    s8 subStkY;    // 0x15
    u8 trigL;      // 0x16
    u8 trigR;      // 0x17
    u8 dStk;       // 0x18
    u8 dStkRep;    // 0x19
    u8 pad1A[2];   // 0x1A
} M542Pad;

// Animation record of a player model (stride 0x24, first at work+0x50).
typedef struct M542Anim_s {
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
} M542Anim;

// Per-player jump state (stride 0x10, first at work+0xC0).
typedef struct M542St_s {
    s32 unk0;      // 0x00
    s32 state;     // 0x04
    s32 cnt;       // 0x08
    s32 unkC;      // 0x0C
} M542St;

// Main work struct lbl_1_bss_1954 (size 0x154).
typedef struct M542Work_s {
    OMOBJMAN *objMan;      // 0x00
    M542Pad pl[2];         // 0x04
    M542Model *models;     // 0x3C
    s32 *motData[2];       // 0x40 per-player motion data id table
    s16 *motId[2];         // 0x48 per-player created motion ids
    M542Anim anim[2];      // 0x50
    s32 *data;             // 0x98
    s16 stageMode;         // 0x9C
    u8 pad9E[2];           // 0x9E
    s32 flow[4];           // 0xA0 [0] mode index, [1] mode timer, [2..3] per-player finished flag
    s32 unkB0;             // 0xB0
    s32 cnt[2];            // 0xB4 per-player frame counter
    u8 padBC[4];           // 0xBC
    M542St st[2];          // 0xC0 per-player jump state
    u8 padE0[4];           // 0xE0
    s32 unkE4[2];          // 0xE4
    s32 unkEC[2];          // 0xEC
    f32 unkF4[2];          // 0xF4
    s32 unkFC[2][2];       // 0xFC
    u8 pad10C[0x1C];       // 0x10C..0x127
    f32 vel[2][3];         // 0x128 per-player vertical speed (stride 0xC)
    u8 pad140[0x14];       // 0x140..0x153
} M542Work;

// Entry of the object table lbl_1_bss_E8 (4 groups of 30, stride 0x2C).
typedef struct M542Obj_s {
    s32 active;    // 0x00
    s32 unk4;      // 0x04
    u8 pad08[0x4]; // 0x08..0x0B
    f32 unkC;      // 0x0C
    s16 modelId;   // 0x10
    u16 pad12;     // 0x12
    Vec pos;       // 0x14
    Vec rot;       // 0x20
} M542Obj;

// Entry of lbl_1_bss_14 (stride 0x1C, 2 entries).
typedef struct M542Rec14_s {
    s16 kind;      // 0x00
    s16 pad2;      // 0x02
    s32 state;     // 0x04
    s32 cnt8;      // 0x08
    s32 unkC;      // 0x0C
    s32 unk10;     // 0x10
    s32 unk14;     // 0x14
    s32 unk18;     // 0x18
} M542Rec14;

// Entry of lbl_1_bss_1AA8 (4 entries, stride 0x20).
typedef struct M542Vis_s {
    s32 unk0;      // 0x00 active
    s32 unk4;      // 0x04 state
    s32 unk8;      // 0x08 count
    s32 unkC;      // 0x0C timer
    f32 unk10;     // 0x10 angle
    f32 unk14;     // 0x14 x
    f32 unk18;     // 0x18 y
    f32 unk1C;     // 0x1C z
} M542Vis;

// m542.c
extern s16 lbl_1_bss_0;
extern u8 lbl_1_bss_14[0x40];
extern u8 lbl_1_bss_54[0x24];
extern OMCAMERAVIEW lbl_1_bss_78[4];
extern HU3DTEXSCRID lbl_1_bss_1940[2][5];
extern s32 lbl_1_bss_4;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_C;
extern u8 lbl_1_bss_10;
extern M542Model lbl_1_bss_1588[0x22];
extern M542Work lbl_1_bss_1954;
extern s32 lbl_1_data_0[0x20];
extern M542Obj lbl_1_bss_E8[4][30];
extern s32 lbl_1_data_80[0xD][9];
extern char lbl_1_data_310[0xC];
extern char lbl_1_data_31C[0x14];
extern M542Func lbl_1_data_27C[4];
extern M542Func lbl_1_data_28C[3];
extern M542Func lbl_1_data_29C[3];
extern s32 lbl_1_data_298;

// Cross-unit functions (declared so the sources type-check)
// game.c
void fn_1_2858();
void fn_1_2978();
void fn_1_2A14();
void fn_1_2AD0();
void fn_1_2BDC();
void fn_1_2DAC();
void fn_1_2F90();
void fn_1_5420();
void fn_1_5D30();
void fn_1_6A30();
void fn_1_5120(void);
void fn_1_737C(void);
void fn_1_4994(void);
void fn_1_84D0(void *work, M542Model *models, s32 *data);

// stage.c
void fn_1_871C(s16 arg0);
void fn_1_89DC(void *dst, void *src);
void fn_1_8A00(void *arg0, void *arg1);
void fn_1_8A24(void);
void fn_1_8C94(OMOBJ *obj);
void fn_1_9150(void);
void fn_1_92A4(OMOBJ *obj);
void fn_1_94B4(OMOBJ *obj);

#endif

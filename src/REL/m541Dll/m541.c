#include "REL/m541Dll.h"
#include "REL/m541Dll/m541.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "dolphin/gx.h"
#include "math.h"
#include <string.h>

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// TODO(shared header): stage.c / game.c functions used here
extern s32 fn_1_19AB0(M541Work *work, M541Mdl *models, s32 *dataNum);
extern void fn_1_19D10(s16 plNo, s32 *motTbl);
extern void fn_1_19D30(s16 plNo, s16 *motIds);
extern void fn_1_1A320(OMOBJ *obj);
extern s32 fn_1_5C98(M541Work *work);
extern s32 fn_1_5DA4(void);
extern s32 fn_1_5DD8(void);
extern s32 fn_1_5E48(void);
extern s32 fn_1_6728(void);
extern s32 fn_1_6BF0(void);
extern s32 fn_1_6C38(void);
extern void fn_1_6E20(void);
extern s32 fn_1_6E50(void);

void ObjectSetup(void);
void fn_1_2C0(s16 mode, s16 frameNo);
void fn_1_2F4(s16 mode, s16 frameNo);
void fn_1_320(s16 mode, s16 frameNo);
void fn_1_34C(s16 mode, s16 frameNo);
void fn_1_378(s16 mode, s16 frameNo);
void fn_1_3A4(s16 mode, s16 frameNo);
void fn_1_3D0(s16 mode, s16 frameNo);
void fn_1_3FC(s16 mode, s16 frameNo);
void fn_1_41C(s16 mode, s16 frameNo);
void fn_1_448(OMOBJ *obj);
void fn_1_44C(s16 arg0);
void fn_1_91C(s16 arg0);
void fn_1_E94(void);
void fn_1_10C4(void);
void fn_1_139C(void);
void fn_1_14C4(void);
s32 fn_1_1850(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1970(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_19E4(MGTIMER *arg0);
BOOL fn_1_1A10(MGTIMER *arg0);
void fn_1_1A38(MGTIMER *arg0);
s32 fn_1_1A70(M541Work *work, s16 arg1, s16 arg2);
void fn_1_1DC4(void);
void fn_1_1DC8(s16 arg0);
void fn_1_2280(s16 arg0);
s32 fn_1_2378(s16 arg0, f32 farg0);
void fn_1_24E8(s16 arg0);
void fn_1_25E4(void);
void fn_1_2614(void);
void fn_1_2644(s16 arg0, s16 arg1);
void fn_1_26AC(s16 arg0);
void fn_1_270C(s16 arg0);
void fn_1_27C8(s16 arg0, s16 arg1, s16 arg2);
void fn_1_2894(s16 arg0, s16 arg1);
void fn_1_2924(s16 arg0);
void fn_1_29EC(s16 arg0);
void fn_1_2AB4(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_2C0,
    fn_1_2F4,
    fn_1_320,
    fn_1_34C,
    fn_1_378,
    fn_1_3A4,
    fn_1_3D0,
    fn_1_3FC,
    fn_1_41C,
};

// Per-character motion data id tables (8 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][8] = {
    { 0x8C0000, 0x8C0002, 0x8C000A, 0x8C0017, 0x8C001A, 0x8C0024, 0x8C0006, 0x8C0007 },
    { 0x330000, 0x330002, 0x33000A, 0x330017, 0x33001A, 0x330024, 0x330006, 0x330007 },
    { 0xB70000, 0xB70002, 0xB7000A, 0xB70017, 0xB7001A, 0xB70024, 0xB70006, 0xB70007 },
    { 0xED0000, 0xED0002, 0xED000A, 0xED0017, 0xED001A, 0xED0024, 0xED0006, 0xED0007 },
    { 0xE60000, 0xE60002, 0xE6000A, 0xE60017, 0xE6001A, 0xE60024, 0xE60006, 0xE60007 },
    { 0x170000, 0x170002, 0x17000A, 0x170017, 0x17001A, 0x170024, 0x170006, 0x170007 },
    { 0xE00000, 0xE00002, 0xE0000A, 0xE00017, 0xE0001A, 0xE00024, 0xE00006, 0xE00007 },
    { 0x2D0000, 0x2D0002, 0x2D000A, 0x2D0017, 0x2D001A, 0x2D0024, 0x2D0006, 0x2D0007 },
    { 0xC90000, 0xC90002, 0xC9000A, 0xC90017, 0xC9001A, 0xC90024, 0xC90006, 0xC90007 },
    { 0xB00000, 0xB00002, 0xB0000A, 0xB00017, 0xB0001A, 0xB00024, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0000A, 0xB00017, 0xB0001A, 0xB00024, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0000A, 0xB00017, 0xB0001A, 0xB00024, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0000A, 0xB00017, 0xB0001A, 0xB00024, 0xB00006, 0xB00007 },
};

s32 lbl_1_data_1C8[12] = {
    0x630000, 0x630001, 0x630002, 0x630003, 0x630004, 0x630005,
    0x630006, 0x630007, 0x630008, 0x630009, 0x63000A, 0x63000B,
};

M541CamInit lbl_1_data_1F8[4] = {
    { { 0.0f, 208.0f, 75.0f }, { -48.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 75.0f }, { -48.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 20.0f }, { -35.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_2C8[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_2E8[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_316[] = "OBJW %d";
char lbl_1_data_31E[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_343[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

s16 lbl_1_data_360[4] = { 0x809, 0x80A, 0x80B, 0x808 };

M541Actors lbl_1_bss_0;
void *lbl_1_bss_14;
void *lbl_1_bss_18;
M541Cam *lbl_1_bss_1C;
#ifdef TARGET_PC
#define M541_OBJ_NUM 23 /* game.c loops over 23 entries (lbl_1_bss_36A4[23]); the console overruns this 15-entry array into the next statics, the host layout puts lbl_1_bss_3730 (WORK) there: m541 SIGSEGV after ~3000 frames */
#else
#define M541_OBJ_NUM 15
#endif
M541Obj lbl_1_bss_20[M541_OBJ_NUM];
M541Game lbl_1_bss_2F0;
M541Field lbl_1_bss_45C;
M541Hud lbl_1_bss_2614[2];
M541Misc lbl_1_bss_2734;
s16 lbl_1_bss_27C0[2][8];
M541Mdl lbl_1_bss_27E0[108];
M541Work lbl_1_bss_33B0;
HUPROCESS *lbl_1_bss_3698;

#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_1C + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_1C + (i) * 0x50 + (off)))
#define SND (*(M541Snd *) &lbl_1_bss_2734)
#define FADE(i) (((M541Fade *) lbl_1_bss_2614)[i])
#define LIGHT ((M541Light *) lbl_1_bss_18)
#define SHADOW ((M541Shadow *) lbl_1_bss_14)

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    s16 i;

    lbl_1_bss_3698 = MgActorObjectSetup();
    fn_1_19AB0(&lbl_1_bss_33B0, lbl_1_bss_27E0, lbl_1_data_1C8);
    lbl_1_bss_1C = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_1C, 0, 0x148);
    lbl_1_bss_18 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_18, 0, 0x3C);
    lbl_1_bss_14 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_14, 0, 0x50);
    fn_1_44C(0);
    fn_1_E94();
    fn_1_139C();
    fn_1_19D10(0, lbl_1_data_28[lbl_1_bss_33B0.ply[0].charNo]);
    fn_1_19D10(1, lbl_1_data_28[lbl_1_bss_33B0.ply[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_19D30(i, lbl_1_bss_27C0[i]);
    }
    omAddObjEx(lbl_1_bss_3698, 0x7FDA, 0, 0, -1, fn_1_1A320);
    omAddObjEx(lbl_1_bss_3698, 0x7FDA, 0, 0, -1, fn_1_448);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x1D6);
    MgSeqModeDelaySet(7, 0xB4);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2C0(s16 mode, s16 frameNo)
{
    if (fn_1_5C98(&lbl_1_bss_33B0) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_2F4(s16 mode, s16 frameNo)
{
    if (fn_1_5DA4() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_320(s16 mode, s16 frameNo)
{
    if (fn_1_5DD8() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    if (fn_1_5E48() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_378(s16 mode, s16 frameNo)
{
    if (fn_1_6728() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3A4(s16 mode, s16 frameNo)
{
    if (fn_1_6BF0() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3D0(s16 mode, s16 frameNo)
{
    if (fn_1_6C38() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    fn_1_6E20();
}

void fn_1_41C(s16 mode, s16 frameNo)
{
    if (fn_1_6E50() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_448(OMOBJ *obj)
{
}

void fn_1_44C(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_1F8[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_1F8[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_1F8[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_1F8[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_1F8[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_1F8[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_1F8[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_1F8[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_1F8[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_1F8[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_1F8[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_1F8[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_1F8[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_2C8[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_2C8[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_2C8[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_91C(arg0);
    Center.x = lbl_1_data_1F8[0].target.x;
    Center.y = lbl_1_data_1F8[0].target.y;
    Center.z = lbl_1_data_1F8[0].target.z;
    CRot.x = lbl_1_data_1F8[0].rot.x;
    CRot.y = lbl_1_data_1F8[0].rot.y;
    CRot.z = lbl_1_data_1F8[0].rot.z;
    CZoom = lbl_1_data_1F8[arg0].zoom;
}

void fn_1_91C(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_2C8[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_E94(void)
{
    Hu3DLighInit();
    LIGHT->pos.x = 0.0f;
    LIGHT->pos.y = 0.0f;
    LIGHT->pos.z = 0.0f;
    LIGHT->target.x = 0.0f;
    LIGHT->target.y = 0.0f;
    LIGHT->target.z = 0.0f;
    LIGHT->rot.x = -23.0f;
    LIGHT->rot.y = 0.0f;
    LIGHT->rot.z = 0.0f;
    LIGHT->dist = 1000.0f;
    LIGHT->col.r = 0xFF;
    LIGHT->col.g = 0xFF;
    LIGHT->col.b = 0xFF;
    LIGHT->col.a = 0xFF;
    PSVECSubtract(&LIGHT->target, &LIGHT->pos, &LIGHT->dir);
    LIGHT->id = Hu3DGLightCreateV(&LIGHT->pos, &LIGHT->dir, &LIGHT->col);
    fn_1_10C4();
    Hu3DGLightStaticSet(LIGHT->id, 1);
    Hu3DGLightInfinitytSet(LIGHT->id);
}

void fn_1_10C4(void)
{
    LIGHT->pos.x = LIGHT->target.x + LIGHT->dist * (cos(3.141592653589793 * LIGHT->rot.x / 180.0) * sin(3.141592653589793 * LIGHT->rot.y / 180.0));
    LIGHT->pos.y = LIGHT->target.y + LIGHT->dist * -sin(3.141592653589793 * LIGHT->rot.x / 180.0);
    LIGHT->pos.z = LIGHT->target.z + LIGHT->dist * (cos(3.141592653589793 * LIGHT->rot.x / 180.0) * cos(3.141592653589793 * LIGHT->rot.y / 180.0));
    PSVECSubtract(&LIGHT->target, &LIGHT->pos, &LIGHT->dir);
    PSVECNormalize(&LIGHT->dir, &LIGHT->dir);
    Hu3DGLightPosSetV(LIGHT->id, &LIGHT->pos, &LIGHT->dir);
    Hu3DGLightColorSet(LIGHT->id, LIGHT->col.r, LIGHT->col.g, LIGHT->col.b, LIGHT->col.a);
}

void fn_1_139C(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 30000.0f);
    SHADOW->rot.x = -90.0f;
    SHADOW->rot.y = 0.0f;
    SHADOW->rot.z = 0.0f;
    SHADOW->target.x = 0.0f;
    SHADOW->target.y = 0.0f;
    SHADOW->target.z = 0.0f;
    SHADOW->tpLvl = 0.5f;
    SHADOW->dist = 2600.0f;
    fn_1_14C4();
}

void fn_1_14C4(void)
{
    SHADOW->pos.x = SHADOW->target.x + SHADOW->dist * (cos(3.141592653589793 * SHADOW->rot.x / 180.0) * sin(3.141592653589793 * SHADOW->rot.y / 180.0));
    SHADOW->pos.y = SHADOW->target.y + SHADOW->dist * -sin(3.141592653589793 * SHADOW->rot.x / 180.0);
    SHADOW->pos.z = SHADOW->target.z + SHADOW->dist * (cos(3.141592653589793 * SHADOW->rot.x / 180.0) * cos(3.141592653589793 * SHADOW->rot.y / 180.0));
    SHADOW->up.x = sin(3.141592653589793 * SHADOW->rot.x / 180.0) * sin(3.141592653589793 * SHADOW->rot.y / 180.0);
    SHADOW->up.y = cos(3.141592653589793 * SHADOW->rot.x / 180.0);
    SHADOW->up.z = sin(3.141592653589793 * SHADOW->rot.x / 180.0) * cos(3.141592653589793 * SHADOW->rot.y / 180.0);
    Hu3DShadowTPLvlSet(SHADOW->tpLvl);
    Hu3DShadowPosSet(&SHADOW->pos, &SHADOW->up, &SHADOW->target);
}

s32 fn_1_1850(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
{
    f32 temp;
    f32 var_f30;
    f32 var_f29;
    s32 var_r31;

    var_r31 = 0;
    temp = (farg2 - farg1) / farg0;
    *arg0 += temp;
    if (temp) {
        var_r31 = (s32) ((farg2 - *arg0) / temp);
    }
    var_r31++;
    if ((farg1 - farg2) > 0.0f) {
        var_f30 = farg1 - farg2;
    } else {
        var_f30 = farg1 - (-1.0f * farg2);
    }
    temp = var_f30;
    if ((farg1 - *arg0) > 0.0f) {
        var_f29 = farg1 - *arg0;
    } else {
        var_f29 = farg1 - (-1.0f * *arg0);
    }
    farg1 = var_f29;
    if (temp <= farg1) {
        *arg0 = farg2;
        var_r31 = 0;
    }
    return var_r31;
}

MGTIMER *fn_1_1970(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_19E4(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

BOOL fn_1_1A10(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1A38(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1A70(M541Work *work, s16 arg1, s16 arg2)
{
    M541Mdl *model;
    s32 ret;

    ret = 0;
    model = &work->mdl[arg2];
    if ((s8) HuPadStkX[arg1] > 0xA) {
        model->pos.x += 1.0f;
    }
    if ((s8) HuPadStkX[arg1] < -0xA) {
        model->pos.x -= 1.0f;
    }
    if ((s8) HuPadStkY[arg1] > 0xA) {
        model->pos.y += 1.0f;
    }
    if ((s8) HuPadStkY[arg1] < -0xA) {
        model->pos.y -= 1.0f;
    }
    if (HuPadTrigL[arg1] > 0xA) {
        model->pos.z += 1.0f;
    }
    if (HuPadTrigR[arg1] > 0xA) {
        model->pos.z -= 1.0f;
    }
    if ((s8) HuPadSubStkX[arg1] > 0xA) {
        model->rot.x += 1.0f;
    }
    if ((s8) HuPadSubStkX[arg1] < -0xA) {
        model->rot.x -= 1.0f;
    }
    if ((s8) HuPadSubStkY[arg1] > 0xA) {
        model->rot.y += 1.0f;
    }
    if ((s8) HuPadSubStkY[arg1] < -0xA) {
        model->rot.y -= 1.0f;
    }
    if ((HuPadBtnRep[arg1] & 0x100) != 0) {
        model->rot.z += 1.0f;
    }
    if ((HuPadBtnRep[arg1] & 0x200) != 0) {
        model->rot.z -= 1.0f;
    }
    print8(0x19, 0x88, 1.5f, lbl_1_data_2E8, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_316, arg2);
    return ret;
}

void fn_1_1DC4(void)
{
}

void fn_1_1DC8(s16 arg0)
{
    s8 rawX;
    s8 rawY;
    s8 rawSubX;
    s8 rawSubY;
    s32 btn;
    s32 btnDown;
    s32 magX;
    s32 stkX;
    s32 magY;
    s32 stkY;
    s32 magSubX;
    s32 subX;
    s32 magSubY;
    s32 subY;

    btn = HuPadBtn[arg0];
    btnDown = HuPadBtnDown[arg0];
    rawX = (s8) HuPadStkX[arg0];
    if (rawX >= 0) {
        magX = rawX;
    } else {
        magX = -rawX;
    }
    if (magX < 0xA) {
        stkX = 0;
    } else {
        stkX = rawX;
    }
    rawX = stkX;
    rawY = (s8) HuPadStkY[arg0];
    if (rawY >= 0) {
        magY = rawY;
    } else {
        magY = -rawY;
    }
    if (magY < 0xA) {
        stkY = 0;
    } else {
        stkY = rawY;
    }
    rawY = stkY;
    rawSubX = (s8) HuPadSubStkX[arg0];
    if (rawSubX >= 0) {
        magSubX = rawSubX;
    } else {
        magSubX = -rawSubX;
    }
    if (magSubX < 8) {
        subX = 0;
    } else {
        subX = rawSubX;
    }
    rawSubX = subX;
    rawSubY = (s8) HuPadSubStkY[arg0];
    if (rawSubY >= 0) {
        magSubY = rawSubY;
    } else {
        magSubY = -rawSubY;
    }
    if (magSubY < 8) {
        subY = 0;
    } else {
        subY = rawSubY;
    }
    rawSubY = subY;
    if ((btn & 0x400) != 0) {
        CZoom += 20.0f;
    }
    if ((btn & 0x800) != 0) {
        CZoom -= 20.0f;
    }
    if (rawX > 0) {
        Center.x += 10.0f;
    }
    if (rawX < 0) {
        Center.x -= 10.0f;
    }
    if (rawY > 0) {
        Center.y += 10.0f;
    }
    if (rawY < 0) {
        Center.y -= 10.0f;
    }
    if (rawSubX > 0) {
        CRot.y += 1.0f;
    }
    if (rawSubX < 0) {
        CRot.y -= 1.0f;
    }
    if (rawSubY > 0) {
        CRot.x += 1.0f;
    }
    if (rawSubY < 0) {
        CRot.x -= 1.0f;
    }
    if ((btn & 0x2000) != 0) {
        CRot.z += 1.0f;
    }
    if ((btn & 0x4000) != 0) {
        CRot.z -= 1.0f;
    }
    if ((btn & 8) != 0) {
        Center.z += 10.0f;
    }
    if ((btn & 4) != 0) {
        Center.z -= 10.0f;
    }
    print8(0x19, 0x1E, 1.5f, lbl_1_data_31E, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_343, CRot.x, CRot.y, CRot.z);
}

void fn_1_2280(s16 arg0)
{
    s16 unused;
    HSFMATERIAL *matP;
    s8 *saveP;
    HU3DMODEL *modelP;
    s16 i;

    unused = 0;
    modelP = &Hu3DData[lbl_1_bss_0.player[arg0]->actor->mdlId];
    saveP = (s8 *) (FADE(arg0).colors = HuMemDirectMallocNum(HEAP_HEAP, modelP->hsf->materialNum * 3, HU_MEMNUM_OVL));
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        *saveP++ = matP->color[0];
        *saveP++ = matP->color[1];
        *saveP++ = matP->color[2];
    }
}

s32 fn_1_2378(s16 arg0, f32 farg0)
{
    s32 ret;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    s16 i;

    ret = 0;
    modelP = &Hu3DData[lbl_1_bss_0.player[arg0]->actor->mdlId];
    if ((FADE(arg0).fade *= farg0) < 40.0f) {
        ret = 1;
    }
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] *= farg0;
        matP->color[1] *= farg0;
        matP->color[2] *= farg0;
    }
    return ret;
}

void fn_1_24E8(s16 arg0)
{
    s16 unused;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    u8 *saveP;
    s16 i;

    unused = 0;
    FADE(arg0).fade = 255.0f;
    modelP = &Hu3DData[lbl_1_bss_0.player[arg0]->actor->mdlId];
    saveP = FADE(arg0).colors;
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] = (u8) *saveP;
        saveP++;
        matP->color[1] = (u8) *saveP;
        saveP++;
        matP->color[2] = (u8) *saveP;
        saveP++;
    }
}

void fn_1_25E4(void)
{
    SND.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_2614(void)
{
    SND.bgmId = HuAudBGMPlay(0x56);
}

void fn_1_2644(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = SND.bgmId;
    } else {
        id = SND.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_26AC(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = SND.bgmId;
    } else {
        id = SND.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_270C(s16 arg0)
{
    if ((arg0 != 0 && arg0 != 1 && arg0 != 2) || SND.fxPlaying[arg0] == -1) {
        SND.fxPlaying[arg0] = 1;
        SND.fxId[arg0] = HuAudFXPlay(lbl_1_data_360[arg0]);
    }
}

void fn_1_27C8(s16 arg0, s16 arg1, s16 arg2)
{
    if ((arg0 != 0 && arg0 != 1 && arg0 != 2) || SND.fxPlaying[arg0] == -1) {
        SND.fxPlaying[arg0] = 1;
        SND.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_360[arg0], arg1, arg2);
    }
}

void fn_1_2894(s16 arg0, s16 arg1)
{
    if (SND.fxPlaying[arg0] == 1 && HuAudFXStatusGet(SND.fxId[arg0]) == 2) {
        HuAudFXPanning(SND.fxId[arg0], arg1);
    }
}

void fn_1_2924(s16 arg0)
{
    if (SND.fxPlaying[arg0] == 1 && (HuAudFXStatusGet(SND.fxId[arg0]) == 2 || HuAudFXStatusGet(SND.fxId[arg0]) == 3)) {
        SND.fxPlaying[arg0] = -1;
        HuAudFXStop(SND.fxId[arg0]);
    }
}

void fn_1_29EC(s16 arg0)
{
    if (SND.fxPlaying[arg0] == 1 && (HuAudFXStatusGet(SND.fxId[arg0]) == 2 || HuAudFXStatusGet(SND.fxId[arg0]) == 3)) {
        SND.fxPlaying[arg0] = -1;
        HuAudFXStop(SND.fxId[arg0]);
    }
}

void fn_1_2AB4(void)
{
    HuAudAllStop();
}

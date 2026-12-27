#include "REL/m555Dll.h"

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

void ObjectSetup(void);
void fn_1_308(s16 mode, s16 frameNo);
void fn_1_33C(s16 mode, s16 frameNo);
void fn_1_368(s16 mode, s16 frameNo);
void fn_1_394(s16 mode, s16 frameNo);
void fn_1_3C0(s16 mode, s16 frameNo);
void fn_1_3EC(s16 mode, s16 frameNo);
void fn_1_418(s16 mode, s16 frameNo);
void fn_1_444(s16 mode, s16 frameNo);
void fn_1_464(s16 mode, s16 frameNo);
void fn_1_490(OMOBJ *obj);
void fn_1_494(s16 arg0);
void fn_1_964(s16 arg0);
void fn_1_EDC(void);
void fn_1_110C(void);
void fn_1_13E4(void);
void fn_1_150C(void);
s32 fn_1_1898(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_19B8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1AD4(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B48(MGTIMER *arg0);
s32 fn_1_1B74(MGTIMER *arg0);
void fn_1_1B9C(MGTIMER *arg0);
s32 fn_1_1BD4(M555Work *work, s16 arg1, s16 arg2);
void fn_1_1FC0(void);
void fn_1_1FC4(s16 arg0);
void fn_1_247C(void);
void fn_1_25D8(Vec *arg0);
s32 fn_1_2800(Vec arg0, Vec arg1, f32 farg0, f32 farg1);
void fn_1_28F0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_29E8(void);
void fn_1_2A18(void);
void fn_1_2A48(s16 arg0, s16 arg1);
void fn_1_2AB0(s16 arg0);
void fn_1_2B10(s16 arg0);
void fn_1_2BD8(s16 arg0, s16 arg1, s16 arg2);
void fn_1_2CB0(s16 arg0, s16 arg1);
void fn_1_2D40(s16 arg0, s16 arg1);
void fn_1_2DD0(s16 arg0, s16 arg1);
void fn_1_2F28(s16 arg0);
void fn_1_2FF0(void);

// game.c
s32 fn_1_69C4(M555Work *work);
s32 fn_1_6A0C(void);
s32 fn_1_6A60(void);
s32 fn_1_6AF0(void);
s32 fn_1_6DF0(void);
s32 fn_1_6ECC(void);
s32 fn_1_6F3C(void);
s32 fn_1_71B4(void);
s32 fn_1_7364(void);
// stage.c
void fn_1_1A9A4(M555Work *work, M555Model *models, s32 *data);
void fn_1_1AC04(s16 plNo, s32 *tbl);
void fn_1_1AC24(s16 plNo, s16 *tbl);
void fn_1_1AC44(void);
void fn_1_1AF38(OMOBJ *obj);
void fn_1_1B2F8(void);
void fn_1_1B4B0(OMOBJ *obj);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_308,
    fn_1_33C,
    fn_1_368,
    fn_1_394,
    fn_1_3C0,
    fn_1_3EC,
    fn_1_418,
    fn_1_444,
    fn_1_464,
};

// Per-character data ids for the two motion/model sets, indexed by character number.
s32 lbl_1_data_28[0xD][2] = {
    { 0x8C001C, 0x8700BE },
    { 0x33001C, 0x2E00BE },
    { 0xB7001C, 0xB200BE },
    { 0xED001C, 0xE800BE },
    { 0xE6001C, 0xE100BE },
    { 0x17001C, 0x1200BE },
    { 0xE0001C, 0xDB00BE },
    { 0x2D001C, 0x2800BE },
    { 0xC9001C, 0xC400BE },
    { 0xB0001C, 0x9C00BE },
    { 0xB0001C, 0x9C00BE },
    { 0xB0001C, 0x9C00BE },
    { 0xB0001C, 0x9C00BE },
};

s32 lbl_1_data_90[0x30] = {
    0x710000, 0x710001, 0x710002, 0x710003, 0x710004, 0x710005, 0x710006, 0x710007,
    0x710008, 0x710009, 0x71000A, 0x71000B, 0x71000C, 0x71000D, 0x71000E, 0x71000F,
    0x710010, 0x710011, 0x710012, 0x710013, 0x710014, 0x710015, 0x710016, 0x710017,
    0x710018, 0x710019, 0x71001A, 0x71001B, 0x71001C, 0x71001D, 0x71001E, 0x71001F,
    0x710020, 0x710021, 0x710022, 0x710023, 0x710024, 0x710025, 0x710026, 0x710027,
    0x710028, 0x710029, 0x71002A, 0x71002B, 0x71002C, 0x71002D, 0x71002E, 0x71002F,
};

M555CamInit lbl_1_data_150[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1250.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1250.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 20.0f }, { -35.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_220[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_240[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_26E[] = "OBJW %d";
char lbl_1_data_276[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_29B[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

s16 lbl_1_data_2B8[12] = { 0x893, 0x894, 0x895, 0x896, 0x897, 0x898, 0x899, 0x89A, 0x89B, 0x89C, 0x89D, 0x89E };

M555Shadow *lbl_1_bss_0;
M555Light *lbl_1_bss_4;
M555Cam *lbl_1_bss_8;
M555Bg lbl_1_bss_C;
M555Fx lbl_1_bss_214[100];
s16 lbl_1_bss_B74[10];
M555Part lbl_1_bss_B88[50];
M555Spawn lbl_1_bss_11C8;
M555S11E4 lbl_1_bss_11E4;
M555Plr lbl_1_bss_120C[2];
M555Snd lbl_1_bss_1894;
s32 lbl_1_bss_1A7C[2];
M555Model lbl_1_bss_1A84[0xAB];
M555Work lbl_1_bss_2D38;
static OMOBJMAN *lbl_1_bss_3020;
static s16 lbl_1_bss_3028;

#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_8 + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_8 + (i) * 0x50 + (off)))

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

    lbl_1_bss_3020 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_3020);
    fn_1_1A9A4(&lbl_1_bss_2D38, lbl_1_bss_1A84, lbl_1_data_90);
    lbl_1_bss_8 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_8, 0, 0x148);
    lbl_1_bss_4 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_4, 0, 0x3C);
    lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, 0x50);
    fn_1_494(0);
    fn_1_EDC();
    fn_1_13E4();
    fn_1_1AC04(0, lbl_1_data_28[lbl_1_bss_2D38.pl[0].charNo]);
    fn_1_1AC04(1, lbl_1_data_28[lbl_1_bss_2D38.pl[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_1AC24(i, (s16 *) &lbl_1_bss_1A7C[i]);
    }
    fn_1_1AC44();
    fn_1_1B2F8();
    omAddObjEx(lbl_1_bss_3020, 0x7FDA, 0, 0, -1, fn_1_1AF38);
    omAddObjEx(lbl_1_bss_3020, 0x7FDA, 0, 0, -1, fn_1_1B4B0);
    omAddObjEx(lbl_1_bss_3020, 0x7FDA, 0, 0, -1, fn_1_490);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x1770);
    MgSeqModeDelaySet(7, 0x1770);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_308(s16 mode, s16 frameNo)
{
    if (fn_1_69C4(&lbl_1_bss_2D38) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_33C(s16 mode, s16 frameNo)
{
    if (fn_1_6A0C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_368(s16 mode, s16 frameNo)
{
    if (fn_1_6A60() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_394(s16 mode, s16 frameNo)
{
    if (fn_1_6AF0() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3C0(s16 mode, s16 frameNo)
{
    if (fn_1_6DF0() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3EC(s16 mode, s16 frameNo)
{
    if (fn_1_6ECC() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_418(s16 mode, s16 frameNo)
{
    if (fn_1_6F3C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_444(s16 mode, s16 frameNo)
{
    fn_1_71B4();
}

void fn_1_464(s16 mode, s16 frameNo)
{
    if (fn_1_7364() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_490(OMOBJ *obj)
{
}

void fn_1_494(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_150[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_150[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_150[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_150[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_150[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_150[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_150[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_150[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_150[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_150[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_150[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_150[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_150[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_220[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_220[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_220[arg0], CAMF(arg0, 0x4C), 20.0f, 40000.0f, CAMF(arg0, 0x38));
    fn_1_964(arg0);
    Center.x = lbl_1_data_150[0].target.x;
    Center.y = lbl_1_data_150[0].target.y;
    Center.z = lbl_1_data_150[0].target.z;
    CRot.x = lbl_1_data_150[0].rot.x;
    CRot.y = lbl_1_data_150[0].rot.y;
    CRot.z = lbl_1_data_150[0].rot.z;
    CZoom = lbl_1_data_150[arg0].zoom;
}

void fn_1_964(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_220[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_EDC(void)
{
    Hu3DLighInit();
    lbl_1_bss_4->pos.x = 0.0f;
    lbl_1_bss_4->pos.y = 0.0f;
    lbl_1_bss_4->pos.z = 0.0f;
    lbl_1_bss_4->target.x = 0.0f;
    lbl_1_bss_4->target.y = 0.0f;
    lbl_1_bss_4->target.z = 0.0f;
    lbl_1_bss_4->rot.x = -23.0f;
    lbl_1_bss_4->rot.y = 0.0f;
    lbl_1_bss_4->rot.z = 0.0f;
    lbl_1_bss_4->dist = 1000.0f;
    lbl_1_bss_4->col.r = 0xFF;
    lbl_1_bss_4->col.g = 0xFF;
    lbl_1_bss_4->col.b = 0xFF;
    lbl_1_bss_4->col.a = 0xFF;
    PSVECSubtract(&lbl_1_bss_4->target, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    lbl_1_bss_4->id = Hu3DGLightCreateV(&lbl_1_bss_4->pos, &lbl_1_bss_4->dir, &lbl_1_bss_4->col);
    fn_1_110C();
    Hu3DGLightStaticSet(lbl_1_bss_4->id, 0);
    Hu3DGLightInfinitytSet(lbl_1_bss_4->id);
}

void fn_1_110C(void)
{
    lbl_1_bss_4->pos.x = lbl_1_bss_4->target.x + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    lbl_1_bss_4->pos.y = lbl_1_bss_4->target.y + lbl_1_bss_4->dist * -sin(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0);
    lbl_1_bss_4->pos.z = lbl_1_bss_4->target.z + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_4->target, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    PSVECNormalize(&lbl_1_bss_4->dir, &lbl_1_bss_4->dir);
    Hu3DGLightPosSetV(lbl_1_bss_4->id, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    Hu3DGLightColorSet(lbl_1_bss_4->id, lbl_1_bss_4->col.r, lbl_1_bss_4->col.g, lbl_1_bss_4->col.b, lbl_1_bss_4->col.a);
}

void fn_1_13E4(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 40000.0f);
    lbl_1_bss_0->rot.x = -90.0f;
    lbl_1_bss_0->rot.y = 0.0f;
    lbl_1_bss_0->rot.z = 0.0f;
    lbl_1_bss_0->target.x = 0.0f;
    lbl_1_bss_0->target.y = 0.0f;
    lbl_1_bss_0->target.z = 0.0f;
    lbl_1_bss_0->tpLvl = 0.5f;
    lbl_1_bss_0->dist = 3500.0f;
    fn_1_150C();
}

void fn_1_150C(void)
{
    lbl_1_bss_0->pos.x = lbl_1_bss_0->target.x + lbl_1_bss_0->dist * (cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0));
    lbl_1_bss_0->pos.y = lbl_1_bss_0->target.y + lbl_1_bss_0->dist * -sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    lbl_1_bss_0->pos.z = lbl_1_bss_0->target.z + lbl_1_bss_0->dist * (cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0));
    lbl_1_bss_0->up.x = sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->up.y = cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    lbl_1_bss_0->up.z = sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_0->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_0->pos, &lbl_1_bss_0->up, &lbl_1_bss_0->target);
}

s32 fn_1_1898(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

s32 fn_1_19B8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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
        var_r31 = 0;
    }
    return var_r31;
}

MGTIMER *fn_1_1AD4(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1B48(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1B74(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1B9C(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1BD4(M555Work *work, s16 arg1, s16 arg2)
{
    M555Model *model;
    s32 ret;

    ret = 0;
    model = &work->models[arg2];
    model->pos.x += (s8) HuPadStkX[arg1];
    model->pos.y += (s8) HuPadStkY[arg1];
    model->pos.z += HuPadTrigL[arg1];
    model->pos.z -= HuPadTrigR[arg1];
    model->rot.x += (s8) HuPadSubStkX[arg1] / 10;
    model->rot.y += (s8) HuPadSubStkY[arg1] / 10;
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
    fontcolor = 0;
    print8(0x19, 0x88, 1.5f, lbl_1_data_240, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_26E, arg2);
    return ret;
}

void fn_1_1FC0(void)
{
}

void fn_1_1FC4(s16 arg0)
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
    print8(0x19, 0x1E, 1.5f, lbl_1_data_276, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_29B, CRot.x, CRot.y, CRot.z);
}

void fn_1_247C(void)
{
    s16 *var_r30;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;
    ANIMDATA *anim;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x710035, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_3028 = Hu3DParticleCreate(anim, 0x3C);
    Hu3DParticleBlendModeSet(lbl_1_bss_3028, 0);
    Hu3DParticleColSet(lbl_1_bss_3028, 0xFF, 0xFF, 0xFF);
    Hu3DParticleScaleSet(lbl_1_bss_3028, 0.0f);
    Hu3DParticleHookSet(lbl_1_bss_3028, fn_1_28F0);
    Hu3DModelLayerSet(lbl_1_bss_3028, 4);
    Hu3DModelAttrSet(lbl_1_bss_3028, 1);
    Hu3DModelAttrReset(lbl_1_bss_3028, 1);
    particleP = Hu3DData[lbl_1_bss_3028].hookData;
    i = 0;
    particleDataP = particleP->data;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->time = 0;
    }
}

void fn_1_25D8(Vec *arg0)
{
    Vec pos;
    Vec vel;
    f32 scale;
    f32 speed;
    s16 rnd;

    pos = *arg0;
    rnd = frandmod(0x14);
    pos.x = arg0->x + (rnd - 0xA);
    rnd = frandmod(0x14);
    pos.y = arg0->y + (rnd - 0xA);
    rnd = frandmod(0x14);
    pos.z = arg0->z + (rnd - 0xA);
    vel.x = 0.0f;
    vel.y = 0.0f;
    rnd = frandmod(2);
    vel.z = rnd + 0xF;
    rnd = frandmod(9);
    scale = rnd + 0x22;
    speed = 2.0f;
    fn_1_2800(pos, vel, scale, speed);
}

s32 fn_1_2800(Vec arg0, Vec arg1, f32 farg0, f32 farg1)
{
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;
    s32 ret;
    s16 i;

    particleP = Hu3DData[lbl_1_bss_3028].hookData;
    i = 0;
    ret = 0;
    particleDataP = particleP->data;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->time == 0) {
            particleDataP->pos = arg0;
            particleDataP->vel = arg1;
            particleDataP->color.r = 0xFF;
            particleDataP->color.g = 0xFF;
            particleDataP->color.b = 0xFF;
            particleDataP->color.a = 0xFF;
            particleDataP->scaleBase = farg1;
            particleDataP->scale = farg0;
            particleDataP->time = 1;
            particleDataP->parManId = 0x1B;
            break;
        }
    }
    return ret;
}

void fn_1_28F0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *particleDataP;
    s16 i;

    particleDataP = particleP->data;
    i = 0;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->time != 0) {
            VECAdd(&particleDataP->vel, &particleDataP->pos, &particleDataP->pos);
            particleDataP->color.r = particleDataP->parManId * 7;
            particleDataP->color.g = particleDataP->parManId * 7;
            particleDataP->color.b = particleDataP->parManId * 7;
            particleDataP->color.a = particleDataP->parManId * 7;
            particleDataP->scale += particleDataP->scaleBase;
            if (particleDataP->parManId-- <= 0) {
                particleDataP->time = 0;
            }
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

void fn_1_29E8(void)
{
    lbl_1_bss_1894.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_2A18(void)
{
    lbl_1_bss_1894.bgmId = HuAudBGMPlay(0x35);
}

void fn_1_2A48(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_1894.bgmId;
    } else {
        id = lbl_1_bss_1894.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_2AB0(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_1894.bgmId;
    } else {
        id = lbl_1_bss_1894.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_2B10(s16 arg0)
{
    if ((arg0 != 2 && arg0 != 3 && arg0 != 6 && arg0 != 7) || lbl_1_bss_1894.fxPlaying[arg0] == -1) {
        lbl_1_bss_1894.fxPlaying[arg0] = 1;
        lbl_1_bss_1894.fxId[arg0] = HuAudFXPlay(lbl_1_data_2B8[arg0]);
    }
}

void fn_1_2BD8(s16 arg0, s16 arg1, s16 arg2)
{
    if ((arg0 != 2 && arg0 != 3 && arg0 != 6 && arg0 != 7) || lbl_1_bss_1894.fxPlaying[arg0] == -1) {
        lbl_1_bss_1894.fxPlaying[arg0] = 1;
        lbl_1_bss_1894.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_2B8[arg0], arg1, arg2);
    }
}

void fn_1_2CB0(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_1894.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_1894.fxId[arg0], arg1);
    }
}

void fn_1_2D40(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_1894.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_1894.fxId[arg0], arg1);
    }
}

void fn_1_2DD0(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_1894.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 2) {
        HuAudFXVolSet(lbl_1_bss_1894.fxId[arg0], arg1);
    }
}

void fn_1_2E60(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_1894.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 3)) {
        lbl_1_bss_1894.fxPlaying[arg0] = -1;
        HuAudFXStop(lbl_1_bss_1894.fxId[arg0]);
    }
}

void fn_1_2F28(s16 arg0)
{
    if (lbl_1_bss_1894.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_1894.fxId[arg0]) == 3)) {
        lbl_1_bss_1894.fxPlaying[arg0] = -1;
        HuAudFXStop(lbl_1_bss_1894.fxId[arg0]);
    }
}

void fn_1_2FF0(void)
{
    HuAudAllStop();
}

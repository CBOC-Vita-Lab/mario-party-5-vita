#define _MATH_H
#include "REL/m544Dll.h"
#include <string.h>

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

#define M_PI 3.141592653589793

double sin(double);
double cos(double);

int _prolog(void);
void _epilog(void);
void ObjectSetup(void);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_37C(s16 mode, s16 frameNo);
void fn_1_3B0(s16 mode, s16 frameNo);
void fn_1_3DC(s16 mode, s16 frameNo);
void fn_1_3FC(s16 mode, s16 frameNo);
void fn_1_428(s16 mode, s16 frameNo);
void fn_1_448(s16 mode, s16 frameNo);
void fn_1_474(s16 mode, s16 frameNo);
void fn_1_4A0(s16 mode, s16 frameNo);
void fn_1_4C0(s16 mode, s16 frameNo);
void fn_1_4EC(OMOBJ *obj);
void fn_1_4F0(s16 arg0);
void fn_1_9C0(s16 arg0);
void fn_1_F38(void);
void fn_1_1168(void);
void fn_1_1440(void);
void fn_1_1570(void);
s16 fn_1_18E8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
void fn_1_2330(void);
void fn_1_24AC(Vec *arg0);
void fn_1_2834(Vec *arg0, s16 arg1);
s16 fn_1_2EE4(M544PtclParam *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void fn_1_30B8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_34D0(void);
void fn_1_35DC(s16 arg0);
void fn_1_39E8(Vec *arg0, Vec *arg1, f32 farg0);
void fn_1_3AD4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_3EF8(void);
void fn_1_3F28(void);
void fn_1_3F58(s16 arg0, s16 arg1);
void fn_1_3FC0(s16 arg0);
void fn_1_4020(s16 arg0);
void fn_1_4098(s16 arg0, s16 arg1, s16 arg2);
void fn_1_4120(s16 arg0, s16 arg1);
void fn_1_41B0(s16 arg0);
void fn_1_425C(s16 arg0);
void fn_1_4308(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_37C,
    fn_1_3B0,
    fn_1_3DC,
    fn_1_3FC,
    fn_1_428,
    fn_1_448,
    fn_1_474,
    fn_1_4A0,
    fn_1_4C0,
};

// Motion data ids per character (7 each)
s32 lbl_1_data_28[13][7] = {
    { 0x8C0000, 0x8C001A, 0x870026, 0x870027, 0x870028, 0x8C0006, 0x8C0007 },
    { 0x330000, 0x33001A, 0x2E0026, 0x2E0027, 0x2E0028, 0x330006, 0x330007 },
    { 0xB70000, 0xB7001A, 0xB20026, 0xB20027, 0xB20028, 0xB70006, 0xB70007 },
    { 0xED0000, 0xED001A, 0xE80026, 0xE80027, 0xE80028, 0xED0006, 0xED0007 },
    { 0xE60000, 0xE6001A, 0xE10026, 0xE10027, 0xE10028, 0xE60006, 0xE60007 },
    { 0x170000, 0x17001A, 0x120026, 0x120027, 0x120028, 0x170006, 0x170007 },
    { 0xE00000, 0xE0001A, 0xDB0026, 0xDB0027, 0xDB0028, 0xE00006, 0xE00007 },
    { 0x2D0000, 0x2D001A, 0x280026, 0x280027, 0x280028, 0x2D0006, 0x2D0007 },
    { 0xC90000, 0xC9001A, 0xC40026, 0xC40027, 0xC40028, 0xC90006, 0xC90007 },
    { 0xB00000, 0xB0001A, 0x9C0026, 0x9C0027, 0x9C0028, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB0001A, 0x9C0026, 0x9C0027, 0x9C0028, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB0001A, 0x9C0026, 0x9C0027, 0x9C0028, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB0001A, 0x9C0026, 0x9C0027, 0x9C0028, 0xB00006, 0xB00007 },
};

s32 lbl_1_data_194[4] = { 0x66001A, 0x66001B, 0x66001C, 0x66001D };

s32 lbl_1_data_1A4[27] = {
    0x660000, 0x660001, 0x660002, 0x660003, 0x660004, 0x660005, 0x660006, 0x660007, 0x660008,
    0x660009, 0x66000A, 0x66000B, 0x66000C, 0x66000D, 0x66000E, 0x66000F, 0x660010, 0x660011,
    0x660012, 0x660013, 0x660014, 0x660015, 0x660016, 0x660017, 0x660018, 0x660019, 0,
};

M544CamInit lbl_1_data_210[4] = {
    { { -12.0f, 208.0f, -120.0f }, { -11.0f, 0.0f, 500.0f }, 141.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { -220.0f, 218.0f, 0.0f }, { -11.0f, -29.0f, 0.0f }, 275.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 238.0f, 0.0f }, { -6.0f, 0.0f, 0.0f }, 695.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_2E0[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_300[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_32E[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_353[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

// Particle emitter template (written to by fn_1_24AC/fn_1_2834 before each emit).
M544PtclParam lbl_1_data_370 = {
    0,
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0x00, 0xFF },
    { 0.0f, 2.0f, 1.0f },
    { 0.85f, 0.85f, 0.85f },
    0.2f,
    0.0f,
    1.0f,
    -3.0f,
    0.02f,
};

s16 lbl_1_data_3A8[8] = { 0x81D, 0x81E, 0x81F, 0x820, 0x821, 0x2C4, 0, 0 };

M544Shadow *lbl_1_bss_0;
M544Light *lbl_1_bss_4;
M544Cam *lbl_1_bss_8;
M544Game lbl_1_bss_C;
M544Pl2 lbl_1_bss_80[2];
M544Ctl lbl_1_bss_D0;
s16 lbl_1_bss_130[3][7];
M544Model lbl_1_bss_15C[35];
M544Work lbl_1_bss_530;
static OMOBJMAN *lbl_1_bss_818;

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

    lbl_1_bss_818 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_818);
    fn_1_9EF8(&lbl_1_bss_530, lbl_1_bss_15C, lbl_1_data_1A4);
    lbl_1_bss_8 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_8, 0, 0x148);
    lbl_1_bss_4 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_4, 0, 0x3C);
    lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, 0x50);
    fn_1_4F0(0);
    fn_1_F38();
    fn_1_1440();
    fn_1_A144(1);
    for (i = 0; i < 2; i++) {
        fn_1_A3F0(i, lbl_1_data_28[lbl_1_bss_530.pl[i].charNo]);
        fn_1_A410(i, lbl_1_bss_130[i]);
    }
    fn_1_A3F0(2, lbl_1_data_194);
    fn_1_A410(2, lbl_1_bss_130[2]);
    fn_1_A430();
    fn_1_ADBC();
    omAddObjEx(lbl_1_bss_818, 0x7FDA, 0, 0, -1, fn_1_A9A4);
    omAddObjEx(lbl_1_bss_818, 0x7FDA, 0, 0, -1, fn_1_AF60);
    omAddObjEx(lbl_1_bss_818, 0x7FDA, 0, 0, -1, fn_1_4EC);
    fn_1_86BC();
    omAddObjEx(lbl_1_bss_818, 0x7FDA, 0, 0, -1, fn_1_89AC);
    omAddObjEx(lbl_1_bss_818, 0x7FDA, 0, 0, -1, fn_1_B318);
    Hu3DBGColorSet(0xBA, 0xF5, 0xFF);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x12C);
    MgSeqModeDelaySet(2, 0x140);
    MgSeqModeDelaySet(7, 0xB4);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_37C(s16 mode, s16 frameNo)
{
    if (fn_1_4328(&lbl_1_bss_530) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3B0(s16 mode, s16 frameNo)
{
    if (fn_1_4E08() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3DC(s16 mode, s16 frameNo)
{
    fn_1_4E3C();
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    if (fn_1_4EB4() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_428(s16 mode, s16 frameNo)
{
    fn_1_5098();
}

void fn_1_448(s16 mode, s16 frameNo)
{
    if (fn_1_511C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_474(s16 mode, s16 frameNo)
{
    if (fn_1_5158() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_4A0(s16 mode, s16 frameNo)
{
    fn_1_5514();
}

void fn_1_4C0(s16 mode, s16 frameNo)
{
    if (fn_1_5544() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_4EC(OMOBJ *obj)
{
}

void fn_1_4F0(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_210[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_210[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_210[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_210[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_210[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_210[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_210[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_210[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_210[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_210[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_210[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_210[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_210[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_2E0[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_2E0[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_2E0[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_9C0(arg0);
    Center.x = lbl_1_data_210[0].target.x;
    Center.y = lbl_1_data_210[0].target.y;
    Center.z = lbl_1_data_210[0].target.z;
    CRot.x = lbl_1_data_210[0].rot.x;
    CRot.y = lbl_1_data_210[0].rot.y;
    CRot.z = lbl_1_data_210[0].rot.z;
    CZoom = lbl_1_data_210[arg0].zoom;
}

void fn_1_9C0(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_2E0[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_F38(void)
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
    fn_1_1168();
    Hu3DGLightStaticSet(lbl_1_bss_4->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_4->id);
}

void fn_1_1168(void)
{
    lbl_1_bss_4->pos.x = lbl_1_bss_4->target.x + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    lbl_1_bss_4->pos.y = lbl_1_bss_4->target.y + lbl_1_bss_4->dist * -sin(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0);
    lbl_1_bss_4->pos.z = lbl_1_bss_4->target.z + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_4->target, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    PSVECNormalize(&lbl_1_bss_4->dir, &lbl_1_bss_4->dir);
    Hu3DGLightPosSetV(lbl_1_bss_4->id, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    Hu3DGLightColorSet(lbl_1_bss_4->id, lbl_1_bss_4->col.r, lbl_1_bss_4->col.g, lbl_1_bss_4->col.b, lbl_1_bss_4->col.a);
}

void fn_1_1440(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 30000.0f);
    lbl_1_bss_0->rot.x = -90.0f;
    lbl_1_bss_0->rot.y = 0.0f;
    lbl_1_bss_0->rot.z = 0.0f;
    lbl_1_bss_0->target.x = 0.0f;
    lbl_1_bss_0->target.y = 0.0f;
    lbl_1_bss_0->target.z = -250.0f;
    lbl_1_bss_0->tpLvl = 0.25f;
    lbl_1_bss_0->dist = 1500.0f;
    Hu3DShadowSizeSet(0xC8);
    fn_1_1570();
}

void fn_1_1570(void)
{
    lbl_1_bss_0->pos.x = lbl_1_bss_0->target.x + lbl_1_bss_0->dist * (cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0));
    lbl_1_bss_0->pos.y = lbl_1_bss_0->target.y + lbl_1_bss_0->dist * -sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    lbl_1_bss_0->pos.z = lbl_1_bss_0->dist * (cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0));
    lbl_1_bss_0->up.x = sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->up.y = cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    lbl_1_bss_0->up.z = sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_0->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_0->pos, &lbl_1_bss_0->up, &lbl_1_bss_0->target);
}


s16 fn_1_18E8(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
{
    f32 temp;
    s16 var_r31;

    var_r31 = 0;
    temp = (farg2 - farg1) / farg0;
    *arg0 += temp;
    if (temp) {
        var_r31 = (s16) ((farg2 - *arg0) / temp);
    } else {
        var_r31 = 0;
    }
    if (var_r31 == 0) {
        var_r31 = 1;
    }
    temp = ((farg1 - farg2) > 0.0f) ? (farg1 - farg2) : (farg1 - (-1.0f * farg2));
    farg1 = ((farg1 - *arg0) > 0.0f) ? (farg1 - *arg0) : (farg1 - (-1.0f * *arg0));
    if (temp <= farg1) {
        *arg0 = farg2;
        var_r31 = 0;
    }
    return var_r31;
}

MGTIMER *fn_1_1A1C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1A90(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1ABC(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1AE4(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1B1C(M544Work *work, s16 arg1, s16 arg2)
{
    M544Model *model;
    s32 ret;

    ret = 0;
    model = &work->models[arg2];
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
    fontcolor = 0;
    print8(0x19, 0x88, 1.5f, lbl_1_data_300, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    return ret;
}

void fn_1_1E68(s16 arg0)
{
    s8 stkX;
    s8 stkY;
    s8 subX;
    s8 subY;
    s32 btn;
    s32 btnDown;
    s32 magX;
    s32 magY;
    s32 magSubX;
    s32 magSubY;

    btn = HuPadBtn[arg0];
    btnDown = HuPadBtnDown[arg0];
    stkX = (s8) HuPadStkX[arg0];
    if (stkX >= 0) {
        magX = stkX;
    } else {
        magX = -stkX;
    }
    stkX = (magX < 0xA) ? 0 : stkX;
    stkY = (s8) HuPadStkY[arg0];
    if (stkY >= 0) {
        magY = stkY;
    } else {
        magY = -stkY;
    }
    stkY = (magY < 0xA) ? 0 : stkY;
    subX = (s8) HuPadSubStkX[arg0];
    if (subX >= 0) {
        magSubX = subX;
    } else {
        magSubX = -subX;
    }
    subX = (magSubX < 8) ? 0 : subX;
    subY = (s8) HuPadSubStkY[arg0];
    if (subY >= 0) {
        magSubY = subY;
    } else {
        magSubY = -subY;
    }
    subY = (magSubY < 8) ? 0 : subY;
    if ((btn & 0x400) != 0) {
        CZoom += 20.0f;
    }
    if ((btn & 0x800) != 0) {
        CZoom -= 20.0f;
    }
    if (stkX > 0) {
        Center.x += 10.0f;
    }
    if (stkX < 0) {
        Center.x -= 10.0f;
    }
    if (stkY > 0) {
        Center.y += 10.0f;
    }
    if (stkY < 0) {
        Center.y -= 10.0f;
    }
    if (subX > 0) {
        CRot.y += 1.0f;
    }
    if (subX < 0) {
        CRot.y -= 1.0f;
    }
    if (subY > 0) {
        CRot.x += 1.0f;
    }
    if (subY < 0) {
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
    fontcolor = 0;
    print8(0x19, 0x1E, 1.5f, lbl_1_data_32E, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_353, CRot.x, CRot.y, CRot.z);
}
void fn_1_2330(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x66001F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_820 = HuMemDirectMallocNum(HEAP_HEAP, 0xAF0, HU_MEMNUM_OVL);
    lbl_1_bss_826 = Hu3DParticleCreate(anim, 0x32);
    Hu3DParticleHookSet(lbl_1_bss_826, fn_1_30B8);
    Hu3DModelLayerSet(lbl_1_bss_826, 3);
    Hu3DModelCameraSet(lbl_1_bss_826, 1);
    Hu3DModelAttrSet(lbl_1_bss_826, 1);
    Hu3DModelAttrReset(lbl_1_bss_826, 1);
    Hu3DParticleBlendModeSet(lbl_1_bss_826, 1);
    particleP = Hu3DData[lbl_1_bss_826].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_820;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
}

void fn_1_24AC(Vec *arg0)
{
    Vec pos;
    f32 speed;
    s16 i;
    s16 alpha;

    for (i = 0; i < 12; i++) {
        speed = 6.0 + frandmod(6);
        lbl_1_data_370.vel.x = speed * sin(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_370.vel.y = 0.0f;
        lbl_1_data_370.vel.z = speed * cos(M_PI * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_370.alphaStep = alpha;
        pos.x = arg0->x + 20.0 * sin(M_PI * (30.0f * i) / 180.0);
        pos.y = 10.0f + arg0->y;
        pos.z = arg0->z + 20.0 * cos(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_370.accelY = 0.01 * frandmod(20);
        speed = 20.0 + frandmod(20);
        fn_1_2EE4(&lbl_1_data_370, pos.x, pos.y, pos.z, speed);
    }
}

void fn_1_2834(Vec *arg0, s16 arg1)
{
    Vec pos;
    f32 speed;
    s16 i;
    s16 alpha;

    if (arg1 == 0) {
        arg0->y += 50.0f;
        for (i = 0; i < 0x30; i++) {
            speed = 5.0f + frandmod(5);
            lbl_1_data_370.vel.x = frandmod(10) - 5.0f;
            lbl_1_data_370.vel.y = speed * sin(M_PI * (7.5f * i) / 180.0);
            lbl_1_data_370.vel.z = frandmod(2);
            alpha = -frandmod(6) - 5;
            lbl_1_data_370.alphaStep = alpha;
            pos.x = (arg0->x + frandmod(30)) - 15.0f;
            pos.y = arg0->y + 40.0 * sin(M_PI * (7.5f * i) / 180.0);
            pos.z = 20.0f + arg0->z;
            lbl_1_data_370.accelY = 0.01f * frandmod(20);
            speed = 20.0 + frandmod(20);
            fn_1_2EE4(&lbl_1_data_370, pos.x, pos.y, pos.z, speed);
        }
        return;
    }
    arg0->x -= 20.0f;
    arg0->z += 50.0f;
    for (i = 0; i < 0x24; i++) {
        speed = 5.0f + frandmod(5);
        lbl_1_data_370.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_370.vel.y = frandmod(6) - 3.0f;
        lbl_1_data_370.vel.z = speed * sin(M_PI * (10.0f * i) / 180.0);
        alpha = -frandmod(6) - 5;
        lbl_1_data_370.alphaStep = alpha;
        pos.x = arg0->x + frandmod(3);
        pos.y = (arg0->y + frandmod(30)) - 15.0f;
        pos.z = arg0->z + 40.0 * sin(M_PI * (10.0f * i) / 180.0);
        lbl_1_data_370.accelY = 0.01f * frandmod(20);
        speed = 20.0 + frandmod(20);
        fn_1_2EE4(&lbl_1_data_370, pos.x, pos.y, pos.z, speed);
    }
}

s16 fn_1_2EE4(M544PtclParam *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3)
{
    HU3DMODEL *modelP;
    M544PtclParam *paramP;
    s16 result;
    HU3DPARTICLE *particleP;
    s16 index;
    HU3DPARTICLEDATA *particleDataP;

    result = -1;
    modelP = &Hu3DData[lbl_1_bss_826];
    particleP = modelP->hookData;
    paramP = particleP->work;
    particleDataP = &particleP->data[particleP->emitCnt];
    index = particleP->emitCnt;
    for (; index < particleP->maxCnt; index++, particleDataP++) {
        if (!particleDataP->scale) {
            break;
        }
    }
    if (index >= particleP->maxCnt) {
        particleDataP = particleP->data;
        for (index = 0; index < particleP->maxCnt; index++, particleDataP++) {
            if (!particleDataP->scale) {
                break;
            }
        }
    }
    if (index != particleP->maxCnt) {
        paramP[index] = *arg0;
        particleDataP->pos.x = farg0;
        particleDataP->pos.y = farg1;
        particleDataP->pos.z = farg2;
        particleDataP->vel = arg0->vel;
        particleDataP->color.r = arg0->colorStart.r;
        particleDataP->color.g = arg0->colorStart.g;
        particleDataP->color.b = arg0->colorStart.b;
        particleDataP->color.a = arg0->colorStart.a;
        particleDataP->scaleBase = farg3;
        particleDataP->scale = farg3;
        particleDataP->parManId = -1;
        particleP->emitCnt = index;
        result = index;
    }
    return result;
}

void fn_1_30B8(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    M544PtclParam *paramP;
    HU3DPARTICLEDATA *particleDataP;
    s16 i;
    s16 color;

    paramP = particleP->work;
    particleDataP = particleP->data;
    i = 0;
    particleDataP->time = 0;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->scale > 0.0f) {
            particleDataP->vel.x *= paramP[i].speedDecay.x;
            particleDataP->vel.y *= paramP[i].speedDecay.y;
            particleDataP->vel.z *= paramP[i].speedDecay.z;
            VECAdd(&particleDataP->vel, &particleDataP->pos, &particleDataP->pos);
            particleDataP->vel.y += paramP[i].accelY;

            color = particleDataP->color.r + (paramP[i].colorStep * (paramP[i].colorEnd.r - paramP[i].colorStart.r));
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            particleDataP->color.r = color;

            color = particleDataP->color.g + (paramP[i].colorStep * (paramP[i].colorEnd.g - paramP[i].colorStart.g));
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            particleDataP->color.g = color;

            color = particleDataP->color.b + (paramP[i].colorStep * (paramP[i].colorEnd.b - paramP[i].colorStart.b));
            if (color < 0) {
                color = 0;
            } else if (color > 255) {
                color = 255;
            }
            particleDataP->color.b = color;

            color = particleDataP->color.a + paramP[i].alphaStep;
            if (color < 1) {
                particleDataP->scale = 0.0f;
            }
            particleDataP->color.a = color;

            if (particleDataP->scale) {
                particleDataP->scale = particleDataP->scaleBase;
                particleDataP->scaleBase += paramP[i].scaleDecay;
                if (particleDataP->scaleBase <= 0.01f) {
                    particleDataP->scale = 0.0f;
                }
            }
            particleDataP->time++;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}


void fn_1_34D0(void)
{
    HU3DPARTICLE *particleP;
    ANIMDATA *anim;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x66001E, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_824 = Hu3DParticleCreate(anim, 1);
    Hu3DParticleHookSet(lbl_1_bss_824, fn_1_3AD4);
    Hu3DParticleBlendModeSet(lbl_1_bss_824, 0);
    Hu3DModelLayerSet(lbl_1_bss_824, 7);
    Hu3DModelAttrSet(lbl_1_bss_824, 1);
    Hu3DModelAttrReset(lbl_1_bss_824, 1);
    lbl_1_bss_D0.ptclFlag = 0;
    particleP = Hu3DData[lbl_1_bss_824].hookData;
    particleP->data->scale = 0.0f;
}

void fn_1_35DC(s16 arg0)
{
    f32 yofs[13] = { 150.0f, 170.0f, 188.0f, 169.0f, 164.0f, 180.0f, 204.0f, 103.0f, 150.0f, 150.0f, 150.0f, 150.0f, 150.0f };
    f32 tblA[13][6] = {
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { -10.0f, -50.0f, 0.0f, -10.0f, 50.0f, 0.0f },
        { -10.0f, -50.0f, 0.0f, -10.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { -10.0f, -50.0f, 0.0f, -10.0f, 50.0f, 0.0f },
        { 40.0f, -50.0f, 0.0f, 40.0f, 50.0f, 0.0f },
        { -5.0f, -50.0f, -10.0f, -5.0f, 60.0f, -10.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
        { 0.0f, -50.0f, 0.0f, 0.0f, 50.0f, 0.0f },
    };
    f32 tblB[13][6] = {
        { 20.0f, -50.0f, 0.0f, 20.0f, 50.0f, 0.0f },
        { 20.0f, -50.0f, 0.0f, 20.0f, 50.0f, 0.0f },
        { 20.0f, -50.0f, -5.0f, 20.0f, 50.0f, -5.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 20.0f, -50.0f, -5.0f, 20.0f, 50.0f, -5.0f },
        { -25.0f, -50.0f, 0.0f, -25.0f, 50.0f, 0.0f },
        { 30.0f, -50.0f, 0.0f, 30.0f, 60.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
        { 10.0f, -50.0f, 0.0f, 10.0f, 50.0f, 0.0f },
    };
    Vec p1;
    Vec p2;
    Vec pos;
    Vec posB;
    Vec posA;
    Vec *pPosA;
    Vec *pPosB;
    f32 size;
    s16 charNo;

    charNo = lbl_1_bss_914->pl[arg0].charNo;
    if (charNo >= 0xD) {
        charNo = 6;
    }
    if (arg0 >= 2) {
        arg0 = (lbl_1_bss_D0.unk20 & 2) >> 1;
    }
    pos = lbl_1_bss_914->models[arg0 + 0x20].pos;
    p1 = pos;
    p2 = pos;
    if (arg0 == 0) {
        p1.x += tblA[charNo][0];
        p1.y += tblA[charNo][1] + yofs[charNo];
        p1.z += tblA[charNo][2];
        p2.x += tblA[charNo][3];
        p2.y += tblA[charNo][4] + yofs[charNo];
        p2.z += tblA[charNo][5];
        size = 35.0f;
    } else {
        p1.x += tblB[charNo][0];
        p1.y += tblB[charNo][1] + yofs[charNo];
        p1.z += tblB[charNo][2];
        p2.x += tblB[charNo][3];
        p2.y += tblB[charNo][4] + yofs[charNo];
        p2.z += tblB[charNo][5];
        size = 50.0f;
    }
    posA = p2;
    pPosA = &posA;
    posB = p1;
    pPosB = &posB;
    fn_1_39E8(pPosB, pPosA, size);
}

void fn_1_39E8(Vec *arg0, Vec *arg1, f32 farg0)
{
    HU3DMODEL *modelP;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *data;

    modelP = &Hu3DData[lbl_1_bss_824];
    particleP = modelP->hookData;
    data = particleP->data;
    data->time = 0;
    data->parManId = 0;
    data->pos = *arg0;
    data->vel = *arg0;
    data->accel = *arg1;
    data->color.r = 0xFF;
    data->color.g = 0xFF;
    data->color.b = 0xFF;
    data->color.a = 0xFF;
    data->scale = farg0;
    if (data->scale) {
        lbl_1_bss_D0.ptclFlag = 1;
    }
}

void fn_1_3AD4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    s16 sum;

    data = particleP->data;
    sum = 0;
    if (data->scale > 0.0f) {
        switch (data->time) {
            case 0:
                sum += fn_1_18E8(&data->pos.y, 10.0f, data->vel.y, data->accel.y);
                if (sum == 0) {
                    data->vel = data->pos;
                    data->accel = data->pos;
                    data->accel.y -= 20.0f;
                    data->speedDecay = 3.0f;
                    data->time++;
                }
                break;
            case 1:
                sum += fn_1_18E8(&data->pos.y, 3.0f, data->vel.y, data->accel.y);
                if (sum == 0) {
                    data->time++;
                }
                break;
            case 2:
                if (data->parManId++ > 0x28) {
                    data->time++;
                }
                break;
            case 3:
                if ((data->color.a -= 0x32) < 0x32) {
                    data->color.a = 0;
                    data->scale = 0.0f;
                }
                break;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

void fn_1_3EF8(void)
{
    lbl_1_bss_D0.jingleId = HuAudJinglePlay(0x83);
}


void fn_1_3F28(void)
{
    lbl_1_bss_D0.bgmId = HuAudBGMPlay(0x3B);
}


void fn_1_3F58(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_D0.bgmId;
    } else {
        id = lbl_1_bss_D0.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}


void fn_1_3FC0(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_D0.bgmId;
    } else {
        id = lbl_1_bss_D0.jingleId;
    }
    HuAudSStreamStop(id);
}


void fn_1_4020(s16 arg0)
{
    lbl_1_bss_D0.fxPlaying[arg0] = 1;
    lbl_1_bss_D0.fxId[arg0] = HuAudFXPlay(lbl_1_data_3A8[arg0]);
}


void fn_1_4098(s16 arg0, s16 arg1, s16 arg2)
{
    lbl_1_bss_D0.fxPlaying[arg0] = 1;
    lbl_1_bss_D0.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_3A8[arg0], arg1, arg2);
}


void fn_1_4120(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_D0.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_D0.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_D0.fxId[arg0], arg1);
    }
}


void fn_1_41B0(s16 arg0)
{
    if (lbl_1_bss_D0.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_D0.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_D0.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_D0.fxId[arg0]);
    }
}


void fn_1_425C(s16 arg0)
{
    if (lbl_1_bss_D0.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_D0.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_D0.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_D0.fxId[arg0]);
    }
}


void fn_1_4308(void)
{
    HuAudAllStop();
}


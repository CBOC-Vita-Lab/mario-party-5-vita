#include "REL/m546Dll.h"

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
#include "string.h"

// The original calls sprintf through a non-variadic declaration (no crclr emitted); all args are ints/pointers.
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_324(s16 mode, s16 frameNo);
void fn_1_350(s16 mode, s16 frameNo);
void fn_1_370(s16 mode, s16 frameNo);
void fn_1_39C(s16 mode, s16 frameNo);
void fn_1_3C0(s16 mode, s16 frameNo);
void fn_1_3EC(s16 mode, s16 frameNo);
void fn_1_418(s16 mode, s16 frameNo);
void fn_1_438(s16 mode, s16 frameNo);
void fn_1_464(OMOBJ *obj);
void fn_1_468(s16 arg0);
void fn_1_884(s16 arg0);
void fn_1_DFC(void);
void fn_1_102C(void);
void fn_1_1304(void);
void fn_1_1434(void);
void fn_1_3BE0(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_4BA8(HU3DMODEL *modelP, Mtx *mtx);
s16 fn_1_2448(f32 farg0, f32 farg1, f32 farg2, f32 farg3, M546PtclParam *arg0);
void fn_1_261C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_403C(void);
void fn_1_5190(void);

// game.c
s32 fn_1_58D0(M546Work *work);
s32 fn_1_6A90(void);
void fn_1_6AC4(void);
s32 fn_1_6B2C(void);
void fn_1_6CD4(void);
s32 fn_1_6D14(void);
s32 fn_1_6D4C(void);
void fn_1_6E94(void);
s32 fn_1_6EC4(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_2F0,
    fn_1_324,
    fn_1_350,
    fn_1_370,
    fn_1_39C,
    fn_1_3C0,
    fn_1_3EC,
    fn_1_418,
    fn_1_438,
};

// Per-character motion data id tables (9 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][9] = {
    { 0x8C0000, 0x8C0001, 0x8C0002, 0x8C000D, 0x8C000E, 0x870064, 0x870065, 0x8C0006, 0x8C0007 },
    { 0x330000, 0x330001, 0x330002, 0x33000D, 0x33000E, 0x2E0064, 0x2E0065, 0x330006, 0x330007 },
    { 0xB70000, 0xB70001, 0xB70002, 0xB7000D, 0xB7000E, 0xB20064, 0xB20065, 0xB70006, 0xB70007 },
    { 0xED0000, 0xED0001, 0xED0002, 0xED000D, 0xED000E, 0xE80064, 0xE80065, 0xED0006, 0xED0007 },
    { 0xE60000, 0xE60001, 0xE60002, 0xE6000D, 0xE6000E, 0xE10064, 0xE10065, 0xE60006, 0xE60007 },
    { 0x170000, 0x170001, 0x170002, 0x17000D, 0x17000E, 0x120064, 0x120065, 0x170006, 0x170007 },
    { 0xE00000, 0xE00001, 0xE00002, 0xE0000D, 0xE0000E, 0xDB0064, 0xDB0065, 0xE00006, 0xE00007 },
    { 0x2D0000, 0x2D0001, 0x2D0002, 0x2D000D, 0x2D000E, 0x280064, 0x280065, 0x2D0006, 0x2D0007 },
    { 0xC90000, 0xC90001, 0xC90002, 0xC9000D, 0xC9000E, 0xC40064, 0xC40065, 0xC90006, 0xC90007 },
    { 0xB00000, 0xB00001, 0xB00002, 0xB0000D, 0xB0000E, 0x9C0064, 0x9C0065, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00001, 0xB00002, 0xB0000D, 0xB0000E, 0x9C0064, 0x9C0065, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00001, 0xB00002, 0xB0000D, 0xB0000E, 0x9C0064, 0x9C0065, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00001, 0xB00002, 0xB0000D, 0xB0000E, 0x9C0064, 0x9C0065, 0xB00006, 0xB00007 },
};

s32 lbl_1_data_1FC[0x15] = {
    0x680000, 0x680001, 0x680002, 0x680003, 0x680004, 0x680005, 0x680006,
    0x680007, 0x680008, 0x680009, 0x68000A, 0x68000B, 0x68000C, 0x68000D,
    0x68000E, 0x68000F, 0x680010, 0x680011, 0x680012, 0x680013, 0x680014,
};

M546CamInit lbl_1_data_250[4] = {
    { { 34.0f, 250.0f, 0.0f }, { -6.0f, 0.0f, 500.0f }, 1000.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_320[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

// Particle emitter template (written to before each emit).
M546PtclParam lbl_1_data_340 = {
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

char lbl_1_data_378[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";

Vec lbl_1_data_3A8[4] = {
    { 255.0f, 191.25f, 204.0f },
    { 255.0f, 255.0f, 153.0f },
    { 178.5f, 255.0f, 255.0f },
    { 153.0f, 255.0f, 191.25f },
};

Vec lbl_1_data_3D8[4] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
};

char lbl_1_data_408[] = "%s";
char lbl_1_data_40B[] = "m546-kami01";
char lbl_1_data_417[] = "m546-kami02";
char lbl_1_data_423[] = "m546-kami03";
char lbl_1_data_42F[] = "m546-kami04";
char lbl_1_data_43B[] = "%f";
s16 lbl_1_data_43E[9] = { 0x82E, 0x82F, 0x830, 0x831, 0x832, 0x833, 0x834, 0, 0 };

M546Shadow *lbl_1_bss_0;
M546DbgLight lbl_1_bss_4[1];
M546Light *lbl_1_bss_44;
M546Cam *lbl_1_bss_48;
M546Scrap lbl_1_bss_4C[5];
M546Scrap lbl_1_bss_1F0[0x3E8];
M546ScrapCtl lbl_1_bss_14A10;
M546ScrapCtl lbl_1_bss_14AB8;
M546Obj lbl_1_bss_14B60[2];
M546Game lbl_1_bss_14C40;
s16 lbl_1_bss_14CD8[2][9];
M546Model lbl_1_bss_14CFC[0x1D];
M546Work lbl_1_bss_15028;
static OMOBJMAN *lbl_1_bss_15278;
static void *lbl_1_bss_15280;
static s16 lbl_1_bss_15284;

#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_48 + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_48 + (i) * 0x50 + (off)))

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
    lbl_1_bss_15278 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_15278);
    fn_1_B15C(&lbl_1_bss_15028, lbl_1_bss_14CFC, lbl_1_data_1FC);
    lbl_1_bss_48 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_48, 0, 0x148);
    lbl_1_bss_44 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_44, 0, 0x3C);
    lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, 0x50);
    fn_1_468(0);
    fn_1_DFC();
    fn_1_1304();
    fn_1_B3A8(1);
    fn_1_B654(lbl_1_data_28[lbl_1_bss_15028.pl[0].charNo], lbl_1_data_28[lbl_1_bss_15028.pl[1].charNo]);
    fn_1_B678(lbl_1_bss_14CD8[0], lbl_1_bss_14CD8[1]);
    fn_1_B69C();
    fn_1_BDCC();
    omAddObjEx(lbl_1_bss_15278, 0x7FDA, 0, 0, -1, fn_1_B9B4);
    omAddObjEx(lbl_1_bss_15278, 0x7FDA, 0, 0, -1, fn_1_BEF8);
    omAddObjEx(lbl_1_bss_15278, 0x7FDA, 0, 0, -1, fn_1_464);
    omAddObjEx(lbl_1_bss_15278, 0x7FDA, 0, 0, -1, fn_1_C250);
    Hu3DBGColorSet(0xBA, 0xF5, 0xFF);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 0x190);
    MgSeqModeDelaySet(7, 0xB4);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_58D0(&lbl_1_bss_15028) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_324(s16 mode, s16 frameNo)
{
    if (fn_1_6A90() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_350(s16 mode, s16 frameNo)
{
    fn_1_6AC4();
}

void fn_1_370(s16 mode, s16 frameNo)
{
    if (fn_1_6B2C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_39C(s16 mode, s16 frameNo)
{
    fn_1_6CD4();
    MgSeqModeNext();
}

void fn_1_3C0(s16 mode, s16 frameNo)
{
    if (fn_1_6D14() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3EC(s16 mode, s16 frameNo)
{
    if (fn_1_6D4C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_418(s16 mode, s16 frameNo)
{
    fn_1_6E94();
}

void fn_1_438(s16 mode, s16 frameNo)
{
    if (fn_1_6EC4() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_464(OMOBJ *obj)
{
}

void fn_1_468(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_250[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_250[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_250[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_250[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_250[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_250[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_250[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_250[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_250[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_250[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_250[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_250[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_250[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_320[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_320[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_320[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_884(arg0);
}

void fn_1_884(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_320[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_DFC(void)
{
    Hu3DLighInit();
    lbl_1_bss_44->pos.x = 0.0f;
    lbl_1_bss_44->pos.y = 0.0f;
    lbl_1_bss_44->pos.z = 0.0f;
    lbl_1_bss_44->target.x = 0.0f;
    lbl_1_bss_44->target.y = 0.0f;
    lbl_1_bss_44->target.z = 0.0f;
    lbl_1_bss_44->rot.x = -23.0f;
    lbl_1_bss_44->rot.y = 0.0f;
    lbl_1_bss_44->rot.z = 0.0f;
    lbl_1_bss_44->dist = 1000.0f;
    lbl_1_bss_44->col.r = 0xFF;
    lbl_1_bss_44->col.g = 0xFF;
    lbl_1_bss_44->col.b = 0xFF;
    lbl_1_bss_44->col.a = 0xFF;
    PSVECSubtract(&lbl_1_bss_44->target, &lbl_1_bss_44->pos, &lbl_1_bss_44->dir);
    lbl_1_bss_44->id = Hu3DGLightCreateV(&lbl_1_bss_44->pos, &lbl_1_bss_44->dir, &lbl_1_bss_44->col);
    fn_1_102C();
    Hu3DGLightStaticSet(lbl_1_bss_44->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_44->id);
}

void fn_1_102C(void)
{
    lbl_1_bss_44->pos.x = lbl_1_bss_44->target.x + lbl_1_bss_44->dist * (cos(3.141592653589793 * lbl_1_bss_44->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_44->rot.y / 180.0));
    lbl_1_bss_44->pos.y = lbl_1_bss_44->target.y + lbl_1_bss_44->dist * -sin(3.141592653589793 * lbl_1_bss_44->rot.x / 180.0);
    lbl_1_bss_44->pos.z = lbl_1_bss_44->target.z + lbl_1_bss_44->dist * (cos(3.141592653589793 * lbl_1_bss_44->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_44->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_44->target, &lbl_1_bss_44->pos, &lbl_1_bss_44->dir);
    PSVECNormalize(&lbl_1_bss_44->dir, &lbl_1_bss_44->dir);
    Hu3DGLightPosSetV(lbl_1_bss_44->id, &lbl_1_bss_44->pos, &lbl_1_bss_44->dir);
    Hu3DGLightColorSet(lbl_1_bss_44->id, lbl_1_bss_44->col.r, lbl_1_bss_44->col.g, lbl_1_bss_44->col.b, lbl_1_bss_44->col.a);
}

void fn_1_1304(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 30000.0f);
    lbl_1_bss_0->rot.x = -100.0f;
    lbl_1_bss_0->rot.y = 0.0f;
    lbl_1_bss_0->rot.z = 0.0f;
    lbl_1_bss_0->target.x = 0.0f;
    lbl_1_bss_0->target.y = 0.0f;
    lbl_1_bss_0->target.z = -250.0f;
    lbl_1_bss_0->dist = 2500.0f;
    lbl_1_bss_0->tpLvl = 0.3f;
    Hu3DShadowSizeSet(0xC8);
    fn_1_1434();
}

void fn_1_1434(void)
{
    f64 temp;

    temp = sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->pos.x = lbl_1_bss_0->target.x + lbl_1_bss_0->dist * (temp * cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0));
    lbl_1_bss_0->pos.y = lbl_1_bss_0->target.y + lbl_1_bss_0->dist * -sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    temp = cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->pos.z = 300.0 + lbl_1_bss_0->dist * (temp * cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0));
    temp = sin(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->up.x = temp * sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    lbl_1_bss_0->up.y = cos(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    temp = cos(3.141592653589793 * lbl_1_bss_0->rot.y / 180.0);
    lbl_1_bss_0->up.z = temp * sin(3.141592653589793 * lbl_1_bss_0->rot.x / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_0->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_0->pos, &lbl_1_bss_0->up, &lbl_1_bss_0->target);
}

s32 fn_1_17BC(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

MGTIMER *fn_1_18DC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1950(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_197C(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_19A4(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

void fn_1_19DC(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *dataP;

    for (i = 0; i < 0x10; i++) {
        lbl_1_bss_15284 = -1;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x680015, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_15280 = HuMemDirectMallocNum(HEAP_HEAP, 0x3020, HU_MEMNUM_OVL);
    lbl_1_bss_15284 = Hu3DParticleCreate(anim, 0xDC);
    Hu3DParticleHookSet(lbl_1_bss_15284, fn_1_261C);
    Hu3DParticleBlendModeSet(lbl_1_bss_15284, 1);
    Hu3DModelLayerSet(lbl_1_bss_15284, 4);
    Hu3DModelCameraSet(lbl_1_bss_15284, 1);
    Hu3DModelAttrSet(lbl_1_bss_15284, 1);
    Hu3DModelAttrReset(lbl_1_bss_15284, 1);
    particleP = Hu3DData[lbl_1_bss_15284].hookData;
    particleP->count = 0;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_15280;
    i = 0;
    dataP = particleP->data;
    for (; i < particleP->maxCnt; i++, dataP++) {
        dataP->scale = 0.0f;
    }
}

void fn_1_1B80(Vec *arg0)
{
    f32 spC[3];
    s16 life;
    f32 vel;
    f32 scale;
    s16 i;
    s16 alpha;

    life = 0x10;
    vel = 0.8f;
    scale = 1.0f;
    for (i = 0; i < 0xC; i++) {
        spC[0] = arg0->x + scale * (20.0 * sin(3.141592653589793 * (30.0f * i) / 180.0));
        spC[1] = arg0->y + 10.0f * scale;
        spC[2] = arg0->z + scale * (20.0 * cos(3.141592653589793 * (30.0f * i) / 180.0));
        vel = scale * (6.0 + frandmod(6));
        lbl_1_data_340.vel.x = vel * sin(3.141592653589793 * (30.0f * i) / 180.0);
        lbl_1_data_340.vel.y = 0.0f;
        lbl_1_data_340.vel.z = vel * cos(3.141592653589793 * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_340.alphaStep = alpha;
        lbl_1_data_340.accelY = 0.01 * frandmod(0x14);
        vel = scale * (20.0 + frandmod(0x14));
        fn_1_2448(spC[0], spC[1], spC[2], vel, &lbl_1_data_340);
    }
}

void fn_1_1F4C(Vec *arg0)
{
    s16 life;
    f32 base;
    Vec sp1C;
    Vec sp10;
    f32 scale;
    f32 vel;
    s16 i;
    s16 j;
    s16 alpha;

    base = 1.0f;
    for (j = 0; j < 0x12; j++) {
        sp1C.x = arg0->x + 170.0 * sin(3.141592653589793 * (20.0f * j) / 180.0);
        sp1C.y = arg0->y;
        sp1C.z = arg0->z + 170.0 * cos(3.141592653589793 * (20.0f * j) / 180.0);
        life = 0x10;
        vel = 0.8f;
        scale = 1.0f;
        for (i = 0; i < 0xC; i++) {
            sp10.x = sp1C.x + scale * (20.0 * sin(3.141592653589793 * (30.0f * i) / 180.0));
            sp10.y = sp1C.y + 10.0f * scale;
            sp10.z = sp1C.z + scale * (20.0 * cos(3.141592653589793 * (30.0f * i) / 180.0));
            vel = scale * (6.0 + frandmod(6));
            lbl_1_data_340.vel.x = vel * sin(3.141592653589793 * (30.0f * i) / 180.0);
            lbl_1_data_340.vel.y = 0.0f;
            lbl_1_data_340.vel.z = vel * cos(3.141592653589793 * (30.0f * i) / 180.0);
            alpha = -frandmod(6) - 7;
            lbl_1_data_340.alphaStep = alpha;
            lbl_1_data_340.accelY = 0.01 * frandmod(0x14);
            vel = scale * (20.0 + frandmod(0x14));
            fn_1_2448(sp10.x, sp10.y, sp10.z, vel, &lbl_1_data_340);
        }
    }
}

s16 fn_1_2448(f32 farg0, f32 farg1, f32 farg2, f32 farg3, M546PtclParam *arg0)
{
    s16 result;
    s16 i;
    HU3DMODEL *modelP;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *dataP;
    M546PtclParam *paramP;

    result = -1;
    modelP = &Hu3DData[lbl_1_bss_15284];
    particleP = modelP->hookData;
    paramP = particleP->work;
    dataP = &particleP->data[particleP->emitCnt];
    for (i = particleP->emitCnt; i < particleP->maxCnt; i++, dataP++) {
        if (!dataP->scale) {
            break;
        }
    }
    if (i >= particleP->maxCnt) {
        dataP = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, dataP++) {
            if (!dataP->scale) {
                break;
            }
        }
    }
    if (i != particleP->maxCnt) {
        paramP[i] = *arg0;
        dataP->pos.x = farg0;
        dataP->pos.y = farg1;
        dataP->pos.z = farg2;
        dataP->vel = arg0->vel;
        dataP->color = arg0->colorStart;
        dataP->scaleBase = farg3;
        dataP->scale = farg3;
        dataP->parManId = -1;
        particleP->emitCnt = i;
        result = i;
    }
    return result;
}

void fn_1_261C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *dataP;
    M546PtclParam *paramP;
    s16 i;
    s16 color;

    paramP = particleP->work;
    dataP = particleP->data;
    i = 0;
    dataP->time = 0;
    for (; i < particleP->maxCnt; i++, dataP++) {
        if (dataP->scale != 0.0f) {
            dataP->vel.x *= paramP[i].speedDecay.x;
            dataP->vel.y *= paramP[i].speedDecay.y;
            dataP->vel.z *= paramP[i].speedDecay.z;
            PSVECAdd(&dataP->vel, &dataP->pos, &dataP->pos);
            dataP->vel.y += paramP[i].accelY;
            color = dataP->color.r + (paramP[i].colorStep * (paramP[i].colorEnd.r - paramP[i].colorStart.r));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            dataP->color.r = color;
            color = dataP->color.g + (paramP[i].colorStep * (paramP[i].colorEnd.g - paramP[i].colorStart.g));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            dataP->color.g = color;
            color = dataP->color.b + (paramP[i].colorStep * (paramP[i].colorEnd.b - paramP[i].colorStart.b));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            dataP->color.b = color;
            color = dataP->color.a + paramP[i].alphaStep;
            if (color < 1) {
                dataP->scale = 0.0f;
            }
            dataP->color.a = color;
            if (dataP->scale) {
                dataP->scale = dataP->scaleBase;
                dataP->scaleBase += paramP[i].scaleDecay;
                if (dataP->scaleBase <= 0.01f) {
                    dataP->scale = 0.0f;
                }
            }
            dataP->time++;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

s32 fn_1_2A34(M546Work *work, s16 arg1, s16 arg2)
{
    M546Model *model;
    s32 ret;

    ret = 0;
    model = &work->models[arg2];
    model->pos.x = model->pos.x + (f32) (HuPadStkX[arg1] / 60);
    model->pos.y = model->pos.y + (f32) (HuPadStkY[arg1] / 60);
    model->pos.z = model->pos.z + (f32) (HuPadTrigL[arg1] / 60);
    model->pos.z = model->pos.z - (f32) (HuPadTrigR[arg1] / 60);
    model->rot.x = model->rot.x + (f32) (HuPadSubStkX[arg1] / 50);
    model->rot.y = model->rot.y + (f32) (HuPadSubStkY[arg1] / 50);
    if ((HuPadBtnRep[arg1] & 0x100) != 0) {
        model->rot.z += 1.0f;
    }
    if ((HuPadBtnRep[arg1] & 0x200) != 0) {
        model->rot.z -= 1.0f;
    }
    fontcolor = 0;
    print8(0x19, 0x88, 1.5f, lbl_1_data_378, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    return ret;
}

f32 fn_1_2DA0(void)
{
    s32 temp;
    f32 val;

    temp = frandmod(0xC9) - 0x64;
    val = temp;
    val = val / 100.0f;
    return val;
}

void fn_1_2E18(M546Work *work, s16 arg1, Vec *arg2)
{
    memset(&lbl_1_bss_14AB8, 0, 0xA8);
    lbl_1_bss_14AB8.floorY = 105.0f;
    lbl_1_bss_14AB8.active = 1;
    lbl_1_bss_14AB8.mdl[0] = work->models[arg1].modelId;
    lbl_1_bss_14AB8.mdl[1] = work->models[arg1 + 1].modelId;
    lbl_1_bss_14AB8.mdl[2] = work->models[arg1 + 2].modelId;
    lbl_1_bss_14AB8.mdl[3] = work->models[arg1 + 3].modelId;
    sprintf(lbl_1_bss_14AB8.name[0], lbl_1_data_408, lbl_1_data_40B);
    sprintf(lbl_1_bss_14AB8.name[1], lbl_1_data_408, lbl_1_data_417);
    sprintf(lbl_1_bss_14AB8.name[2], lbl_1_data_408, lbl_1_data_423);
    sprintf(lbl_1_bss_14AB8.name[3], lbl_1_data_408, lbl_1_data_42F);
    lbl_1_bss_14AB8.pos = *arg2;
    lbl_1_bss_14AB8.delay = 0xA;
    lbl_1_bss_14AB8.spawnNum = 1;
    lbl_1_bss_14AB8.hookId = Hu3DHookFuncCreate(fn_1_3BE0);
    Hu3DModelCameraSet(lbl_1_bss_14AB8.hookId, lbl_1_data_320[0]);
    Hu3DModelLayerSet(lbl_1_bss_14AB8.hookId, 4);
}

void fn_1_301C(void)
{
    Hu3DModelKill(lbl_1_bss_14AB8.hookId);
}

void fn_1_3048(void)
{
    f32 temp_f24;
    s16 type;
    s16 i;

    for (i = 0; i < 0x3E8; i++) {
        if (lbl_1_bss_1F0[i].active == 0) {
            lbl_1_bss_1F0[i].active = 1;
            lbl_1_bss_1F0[i].alpha = frandmod(0x1E) + 0x88;
            temp_f24 = 360.0f * fn_1_2DA0();
            lbl_1_bss_1F0[i].pos.x = lbl_1_bss_14AB8.pos.x + 50.0 * sin(3.141592653589793 * temp_f24 / 180.0);
            lbl_1_bss_1F0[i].pos.y = lbl_1_bss_14AB8.pos.y;
            lbl_1_bss_1F0[i].pos.z = lbl_1_bss_14AB8.pos.z + 50.0 * cos(3.141592653589793 * temp_f24 / 180.0);
            lbl_1_bss_1F0[i].unk20 = 0.0f;
            lbl_1_bss_1F0[i].unk24 = 0.0f;
            lbl_1_bss_1F0[i].unk28 = 0.0f;
            lbl_1_bss_1F0[i].vel.x = 0.8f * fn_1_2DA0();
            lbl_1_bss_1F0[i].vel.y = -1.0f * (6.5f * fn_1_2DA0());
            if (lbl_1_bss_1F0[i].vel.y > 0.0f) {
                lbl_1_bss_1F0[i].vel.y *= -1.0f;
            }
            if (lbl_1_bss_1F0[i].vel.y > -2.6000001f) {
                lbl_1_bss_1F0[i].vel.y = -2.6000001f;
            }
            lbl_1_bss_1F0[i].vel.z = 0.5f * fn_1_2DA0();
            lbl_1_bss_1F0[i].rotVel.x = 14.0f * fn_1_2DA0();
            lbl_1_bss_1F0[i].rotVel.y = 14.0f * fn_1_2DA0();
            lbl_1_bss_1F0[i].rotVel.z = 14.0f * fn_1_2DA0();
            type = frandmod(4);
            lbl_1_bss_1F0[i].type = type;
            lbl_1_bss_1F0[i].color.x = lbl_1_data_3A8[type].x;
            lbl_1_bss_1F0[i].color.y = lbl_1_data_3A8[type].y;
            lbl_1_bss_1F0[i].color.z = lbl_1_data_3A8[type].z;
            type = frandmod(4);
            lbl_1_bss_1F0[i].scale.x = lbl_1_data_3D8[type].x;
            lbl_1_bss_1F0[i].scale.y = lbl_1_data_3D8[type].y;
            lbl_1_bss_1F0[i].scale.z = lbl_1_data_3D8[type].z;
            lbl_1_bss_1F0[i].tpLvl = 1.0f;
            lbl_1_bss_14AB8.total++;
            if (lbl_1_bss_14AB8.spawnCur++ >= lbl_1_bss_14AB8.spawnNum) {
                break;
            }
        }
    }
}

void fn_1_38A0(void)
{
    s16 i;

    if (lbl_1_bss_14AB8.active != 0) {
        for (i = 0; i < 0x3E8; i++) {
            if (lbl_1_bss_1F0[i].active != 0) {
                switch (lbl_1_bss_1F0[i].state) {
                    case 0:
                        lbl_1_bss_1F0[i].pos.x += lbl_1_bss_1F0[i].vel.x;
                        lbl_1_bss_1F0[i].pos.y += lbl_1_bss_1F0[i].vel.y;
                        lbl_1_bss_1F0[i].pos.z += lbl_1_bss_1F0[i].vel.z;
                        lbl_1_bss_1F0[i].unk20 += lbl_1_bss_1F0[i].rotVel.x;
                        lbl_1_bss_1F0[i].unk24 += lbl_1_bss_1F0[i].rotVel.y;
                        lbl_1_bss_1F0[i].unk28 += lbl_1_bss_1F0[i].rotVel.z;
                        if (lbl_1_bss_1F0[i].pos.y <= 105.0f) {
                            lbl_1_bss_1F0[i].pos.y = lbl_1_bss_14AB8.floorY;
                            lbl_1_bss_1F0[i].unk20 = 0.0f;
                            lbl_1_bss_1F0[i].unk28 = 0.0f;
                            lbl_1_bss_14AB8.floorY += 0.001f;
                            lbl_1_bss_1F0[i].state += 1;
                        }
                        break;
                    case 1:
                        break;
                }
            }
        }
        if (lbl_1_bss_14AB8.delay-- <= 0 && lbl_1_bss_14AB8.total < 0x3E8) {
            lbl_1_bss_14AB8.delay = frandmod(2) + 1;
            lbl_1_bss_14AB8.spawnNum = 1;
            lbl_1_bss_14AB8.spawnCur = 0;
            fn_1_3048();
        }
    }
}

void fn_1_3BE0(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx sp3C;
    Mtx spC;
    s16 i;

    if (lbl_1_bss_14AB8.active != 0) {
        Hu3DModelObjDrawInit();
        for (i = 0; i < 0x3E8; i++) {
            if (lbl_1_bss_1F0[i].active != 0) {
                PSMTXRotRad(spC, 'z', 0.017453292f * lbl_1_bss_1F0[i].unk28);
                PSMTXRotRad(sp3C, 'x', 0.017453292f * lbl_1_bss_1F0[i].unk20);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXRotRad(spC, 'y', 0.017453292f * lbl_1_bss_1F0[i].unk24);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXTrans(spC, lbl_1_bss_1F0[i].pos.x, lbl_1_bss_1F0[i].pos.y, lbl_1_bss_1F0[i].pos.z);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXConcat(*mtx, sp3C, sp3C);
                Hu3DModelTPLvlSet(lbl_1_bss_14AB8.mdl[lbl_1_bss_1F0[i].type], lbl_1_bss_1F0[i].tpLvl);
                Hu3DModelObjDraw(lbl_1_bss_14AB8.mdl[lbl_1_bss_1F0[i].type], lbl_1_bss_14AB8.name[lbl_1_bss_1F0[i].type], sp3C);
            }
        }
    }
}

void fn_1_3E2C(M546Work *work, s16 arg1, Vec *arg2, s16 arg3)
{
    memset(&lbl_1_bss_14A10, 0, 0xA8);
    lbl_1_bss_14A10.active = 1;
    lbl_1_bss_14A10.mdl[0] = work->models[arg1].modelId;
    lbl_1_bss_14A10.mdl[1] = work->models[arg1 + 1].modelId;
    lbl_1_bss_14A10.mdl[2] = work->models[arg1 + 2].modelId;
    lbl_1_bss_14A10.mdl[3] = work->models[arg1 + 3].modelId;
    sprintf(lbl_1_bss_14A10.name[0], lbl_1_data_408, lbl_1_data_40B);
    sprintf(lbl_1_bss_14A10.name[1], lbl_1_data_408, lbl_1_data_417);
    sprintf(lbl_1_bss_14A10.name[2], lbl_1_data_408, lbl_1_data_423);
    sprintf(lbl_1_bss_14A10.name[3], lbl_1_data_408, lbl_1_data_42F);
    lbl_1_bss_14A10.pos = *arg2;
    lbl_1_bss_14A10.spawnNum = arg3;
    lbl_1_bss_14A10.hookId = Hu3DHookFuncCreate(fn_1_4BA8);
    Hu3DModelCameraSet(lbl_1_bss_14A10.hookId, lbl_1_data_320[0]);
    Hu3DModelLayerSet(lbl_1_bss_14A10.hookId, 4);
    fn_1_403C();
}

void fn_1_4010(void)
{
    Hu3DModelKill(lbl_1_bss_14A10.hookId);
}

void fn_1_403C(void)
{
    f32 temp_f24;
    s16 type;
    s16 i;

    for (i = 0; i < lbl_1_bss_14A10.spawnNum; i++) {
        if (lbl_1_bss_4C[i].active == 0) {
            lbl_1_bss_4C[i].active = 1;
            lbl_1_bss_4C[i].alpha = frandmod(0x1E) + 0x88;
            temp_f24 = 360.0f * fn_1_2DA0();
            lbl_1_bss_4C[i].pos.x = lbl_1_bss_14A10.pos.x + 50.0 * sin(3.141592653589793 * temp_f24 / 180.0);
            lbl_1_bss_4C[i].pos.y = lbl_1_bss_14A10.pos.y;
            lbl_1_bss_4C[i].pos.z = lbl_1_bss_14A10.pos.z + 50.0 * cos(3.141592653589793 * temp_f24 / 180.0);
            lbl_1_bss_4C[i].unk20 = 0.0f;
            lbl_1_bss_4C[i].unk24 = 0.0f;
            lbl_1_bss_4C[i].unk28 = 0.0f;
            lbl_1_bss_4C[i].vel.x = 0.8f * fn_1_2DA0();
            lbl_1_bss_4C[i].vel.y = -1.0f * (6.5f * fn_1_2DA0());
            if (lbl_1_bss_4C[i].vel.y > 0.0f) {
                lbl_1_bss_4C[i].vel.y *= -1.0f;
            }
            if (lbl_1_bss_4C[i].vel.y > -2.6000001f) {
                lbl_1_bss_4C[i].vel.y = -2.6000001f;
            }
            lbl_1_bss_4C[i].vel.z = fn_1_2DA0();
            lbl_1_bss_4C[i].rotVel.x = 14.0f * fn_1_2DA0();
            lbl_1_bss_4C[i].rotVel.y = 14.0f * fn_1_2DA0();
            lbl_1_bss_4C[i].rotVel.z = 14.0f * fn_1_2DA0();
            type = frandmod(4);
            lbl_1_bss_4C[i].type = type;
            lbl_1_bss_4C[i].color.x = lbl_1_data_3A8[type].x;
            lbl_1_bss_4C[i].color.y = lbl_1_data_3A8[type].y;
            lbl_1_bss_4C[i].color.z = lbl_1_data_3A8[type].z;
            type = frandmod(4);
            lbl_1_bss_4C[i].scale.x = lbl_1_data_3D8[type].x;
            lbl_1_bss_4C[i].scale.y = lbl_1_data_3D8[type].y;
            lbl_1_bss_4C[i].scale.z = lbl_1_data_3D8[type].z;
            lbl_1_bss_4C[i].tpLvl = 1.0f;
            if (++lbl_1_bss_14A10.spawnCur >= lbl_1_bss_14A10.spawnNum) {
                break;
            }
        }
    }
}

void fn_1_487C(void)
{
    s16 i;

    if (lbl_1_bss_14A10.active != 0) {
        for (i = 0; i < lbl_1_bss_14A10.spawnNum; i++) {
            if (lbl_1_bss_4C[i].active != 0) {
                lbl_1_bss_4C[i].pos.x += lbl_1_bss_4C[i].vel.x;
                lbl_1_bss_4C[i].pos.y += lbl_1_bss_4C[i].vel.y;
                lbl_1_bss_4C[i].pos.z += lbl_1_bss_4C[i].vel.z;
                lbl_1_bss_4C[i].unk20 += lbl_1_bss_4C[i].rotVel.x;
                lbl_1_bss_4C[i].unk24 += lbl_1_bss_4C[i].rotVel.y;
                lbl_1_bss_4C[i].unk28 += lbl_1_bss_4C[i].rotVel.z;
                if (lbl_1_bss_4C[i].pos.y <= 105.0f) {
                    lbl_1_bss_4C[i].tpLvl = 1.0f;
                    lbl_1_bss_4C[i].pos.x -= lbl_1_bss_4C[i].vel.x;
                    lbl_1_bss_4C[i].pos.y = 105.0f;
                    lbl_1_bss_4C[i].pos.z -= lbl_1_bss_4C[i].vel.z;
                    lbl_1_bss_4C[i].unk20 = 0.0f;
                    lbl_1_bss_4C[i].unk24 = 45.0f;
                    lbl_1_bss_4C[i].unk28 = 0.0f;
                    lbl_1_bss_4C[i].alpha = 0x64;
                }
            }
        }
    }
}

void fn_1_4BA8(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx sp3C;
    Mtx spC;
    s16 i;

    if (lbl_1_bss_14A10.active != 0) {
        Hu3DModelObjDrawInit();
        for (i = 0; i < lbl_1_bss_14A10.spawnNum; i++) {
            if (lbl_1_bss_4C[i].active != 0) {
                PSMTXRotRad(spC, 'z', 0.017453292f * lbl_1_bss_4C[i].unk28);
                PSMTXRotRad(sp3C, 'x', 0.017453292f * lbl_1_bss_4C[i].unk20);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXRotRad(spC, 'y', 0.017453292f * lbl_1_bss_4C[i].unk24);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXTrans(spC, lbl_1_bss_4C[i].pos.x, lbl_1_bss_4C[i].pos.y, lbl_1_bss_4C[i].pos.z);
                PSMTXConcat(spC, sp3C, sp3C);
                PSMTXConcat(*mtx, sp3C, sp3C);
                Hu3DModelTPLvlSet(lbl_1_bss_14A10.mdl[lbl_1_bss_4C[i].type], lbl_1_bss_4C[i].tpLvl);
                Hu3DModelObjDraw(lbl_1_bss_14A10.mdl[lbl_1_bss_4C[i].type], lbl_1_bss_14A10.name[lbl_1_bss_4C[i].type], sp3C);
            }
        }
    }
}

void fn_1_4E00(void)
{
    s16 i;

    Hu3DLighInit();
    for (i = 0; i < 1; i++) {
        lbl_1_bss_4[i].on = 1;
        lbl_1_bss_4[i].pos.x = 0.0f;
        lbl_1_bss_4[i].pos.y = 0.0f;
        lbl_1_bss_4[i].pos.z = -2000.0f;
        lbl_1_bss_4[i].target.x = 0.0f;
        lbl_1_bss_4[i].target.y = 0.0f;
        lbl_1_bss_4[i].target.z = 0.0f;
        lbl_1_bss_4[i].rot.x = -90.0f;
        lbl_1_bss_4[i].rot.y = 0.0f;
        lbl_1_bss_4[i].rot.z = 0.0f;
        lbl_1_bss_4[i].dist = 700.0f;
        lbl_1_bss_4[i].col.r = 0xFF;
        lbl_1_bss_4[i].col.g = 0xFF;
        lbl_1_bss_4[i].col.b = 0xFF;
        lbl_1_bss_4[i].col.a = 0xFF;
        lbl_1_bss_4[i].unk38 = 120.0f * i;
        PSVECSubtract(&lbl_1_bss_4[i].target, &lbl_1_bss_4[i].pos, &lbl_1_bss_4[i].dir);
        lbl_1_bss_4[i].id = Hu3DGLightCreateV(&lbl_1_bss_4[i].pos, &lbl_1_bss_4[i].dir, &lbl_1_bss_4[i].col);
        fn_1_5190();
        Hu3DGLightStaticSet(lbl_1_bss_4[i].id, 1);
        Hu3DGLightPointSet(lbl_1_bss_4[i].id, 0.0f, 0.5f, GX_DA_OFF);
    }
}

void fn_1_5190(void)
{
    s16 i;

    for (i = 0; i < 1; i++) {
        if (lbl_1_bss_4[i].on != 0) {
            lbl_1_bss_4[i].pos.x += (f32) (HuPadSubStkX[0] / 5);
            lbl_1_bss_4[i].pos.y += (f32) (HuPadStkX[0] / 5);
            lbl_1_bss_4[i].pos.z += (f32) (HuPadSubStkY[0] / 5);
            fontcolor = 0xF;
            print8(0x32, 0x64, 1.5f, lbl_1_data_43B, lbl_1_bss_4[i].pos.x);
            fontcolor = 0;
            print8(0x12C, 0x64, 1.5f, lbl_1_data_43B, lbl_1_bss_4[i].pos.z);
            PSVECSubtract(&lbl_1_bss_4[i].target, &lbl_1_bss_4[i].pos, &lbl_1_bss_4[i].dir);
            PSVECNormalize(&lbl_1_bss_4[i].dir, &lbl_1_bss_4[i].dir);
            Hu3DGLightPosSet(lbl_1_bss_4[i].id, lbl_1_bss_4[i].pos.x, lbl_1_bss_4[i].pos.y, lbl_1_bss_4[i].pos.z, 0.0f, 1.0f, 0.0f);
            Hu3DGLightColorSet(lbl_1_bss_4[i].id, lbl_1_bss_4[i].col.r, lbl_1_bss_4[i].col.g, lbl_1_bss_4[i].col.b, lbl_1_bss_4[i].col.a);
        }
    }
}

void fn_1_554C(void)
{
    lbl_1_bss_14C40.jingle = HuAudJinglePlay(0x83);
}

void fn_1_557C(void)
{
    lbl_1_bss_14C40.bgm = HuAudBGMPlay(0x3B);
}

void fn_1_55AC(s16 arg0, s16 arg1)
{
    s16 stream;

    if (arg0 != 0) {
        stream = lbl_1_bss_14C40.bgm;
    } else {
        stream = lbl_1_bss_14C40.jingle;
    }
    HuAudSStreamFadeOut(stream, arg1);
}

void fn_1_5614(s16 arg0)
{
    s16 stream;

    if (arg0 != 0) {
        stream = lbl_1_bss_14C40.bgm;
    } else {
        stream = lbl_1_bss_14C40.jingle;
    }
    HuAudSStreamStop(stream);
}

void fn_1_5674(s16 arg0)
{
    lbl_1_bss_14C40.fxOn[arg0] = 1;
    lbl_1_bss_14C40.fxId[arg0] = HuAudFXPlay(lbl_1_data_43E[arg0]);
}

void fn_1_56EC(s16 arg0, s16 arg1, s16 arg2)
{
    lbl_1_bss_14C40.fxOn[arg0] = 1;
    lbl_1_bss_14C40.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_43E[arg0], arg1, arg2);
}

void fn_1_5774(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_14C40.fxOn[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_14C40.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_14C40.fxId[arg0], arg1);
    }
}

void fn_1_5804(s16 arg0)
{
    if (lbl_1_bss_14C40.fxOn[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_14C40.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_14C40.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_14C40.fxId[arg0]);
    }
}

void fn_1_58B0(void)
{
    HuAudAllStop();
}

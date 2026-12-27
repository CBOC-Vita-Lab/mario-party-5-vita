#include "REL/m553Dll.h"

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

// Particle emitter parameters (size 0x38), same layout as m507's effect.c.
typedef struct M553PtclParam_s {
    u32 flags;         // 0x00
    GXColor colorStart; // 0x04
    GXColor colorEnd;  // 0x08
    Vec vel;           // 0x0C
    Vec speedDecay;    // 0x18
    f32 accelY;        // 0x24
    f32 unk28;         // 0x28
    f32 scaleDecay;    // 0x2C
    f32 alphaStep;     // 0x30
    f32 colorStep;     // 0x34
} M553PtclParam;

void ObjectSetup(void);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_324(s16 mode, s16 frameNo);
void fn_1_350(s16 mode, s16 frameNo);
void fn_1_37C(s16 mode, s16 frameNo);
void fn_1_3A8(s16 mode, s16 frameNo);
void fn_1_3D4(s16 mode, s16 frameNo);
void fn_1_400(s16 mode, s16 frameNo);
void fn_1_42C(s16 mode, s16 frameNo);
void fn_1_44C(s16 mode, s16 frameNo);
void fn_1_478(OMOBJ *obj);
void fn_1_47C(s16 arg0);
void fn_1_94C(s16 arg0);
void fn_1_EC4(void);
void fn_1_10F4(void);
void fn_1_13CC(void);
void fn_1_14F4(void);
s32 fn_1_1880(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_19A0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1ABC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B30(MGTIMER *arg0);
s32 fn_1_1B5C(MGTIMER *arg0);
void fn_1_1B84(MGTIMER *arg0);
s32 fn_1_1BBC(M553Work *work, s16 arg1, s16 arg2);
void fn_1_1F10(void);
void fn_1_1F14(s16 arg0);
void fn_1_23CC(void);
void fn_1_251C(Vec *arg0);
void fn_1_2898(Vec *arg0, s16 arg1);
s16 fn_1_2D1C(s16 arg0, s16 arg1, M553PtclParam *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);
void fn_1_2E8C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
// game.c / stage.c prototypes: see include/REL/m553Dll.h
void fn_1_3350(s16 arg0);
s32 fn_1_3448(s16 arg0, f32 farg0);
void fn_1_35B8(s16 arg0);
void fn_1_36B4(void);
void fn_1_36E4(void);
void fn_1_3714(s16 arg0, s16 arg1);
void fn_1_377C(s16 arg0);
void fn_1_37DC(s16 arg0);
void fn_1_3854(s16 arg0, s16 arg1, s16 arg2);
void fn_1_38DC(s16 arg0, s16 arg1);
void fn_1_396C(s16 arg0);
void fn_1_3A18(s16 arg0);
void fn_1_3AC4(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_2F0,
    fn_1_324,
    fn_1_350,
    fn_1_37C,
    fn_1_3A8,
    fn_1_3D4,
    fn_1_400,
    fn_1_42C,
    fn_1_44C,
};

// Per-character motion data id tables (5 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][5] = {
    { 0x8C0000, 0x8C0002, 0x8C001A, 0x8C002F, 0x8C0007 },
    { 0x330000, 0x330002, 0x33001A, 0x33002F, 0x330007 },
    { 0xB70000, 0xB70002, 0xB7001A, 0xB7002F, 0xB70007 },
    { 0xED0000, 0xED0002, 0xED001A, 0xED002F, 0xED0007 },
    { 0xE60000, 0xE60002, 0xE6001A, 0xE6002F, 0xE60007 },
    { 0x170000, 0x170002, 0x17001A, 0x17002F, 0x170007 },
    { 0xE00000, 0xE00002, 0xE0001A, 0xE0002F, 0xE00007 },
    { 0x2D0000, 0x2D0002, 0x2D001A, 0x2D002F, 0x2D0007 },
    { 0xC90000, 0xC90002, 0xC9001A, 0xC9002F, 0xC90007 },
    { 0xB00000, 0xB00002, 0xB0001A, 0xB0002F, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0001A, 0xB0002F, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0001A, 0xB0002F, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB0001A, 0xB0002F, 0xB00007 },
};

s32 lbl_1_data_12C[0x19] = {
    0x6F0000, 0x6F0001, 0x6F0002, 0x6F0003, 0x6F0004, 0x6F0005, 0x6F0006, 0x6F0007,
    0x6F0008, 0x6F0009, 0x6F000A, 0x6F000B, 0x6F000D, 0x6F000E, 0x6F000F, 0x6F0010,
    0x6F0011, 0x6F0012, 0x6F0013, 0x6F0014, 0x6F0015, 0x6F0016, 0x6F0017, 0x6F0018,
    0x6F001B,
};

M553CamInit lbl_1_data_190[4] = {
    { { 0.0f, 194.0f, 0.0f }, { -26.0f, 0.0f, 0.0f }, 50.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 194.0f, 0.0f }, { -26.0f, 0.0f, 0.0f }, 1732.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 206.0f, 0.0f }, { -32.0f, 0.0f, 0.0f }, 1732.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_260[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_280[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_2AE[] = "OBJW %d";
char lbl_1_data_2B6[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_2DB[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

// Particle emitter template (written to by fn_1_251C/fn_1_2898 before each emit).
M553PtclParam lbl_1_data_2F8 = {
    0,
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0x00, 0x00, 0x00, 0xFF },
    { 0.0f, 2.0f, 1.0f },
    { 0.85f, 0.85f, 0.85f },
    0.2f,
    0.0f,
    1.0f,
    -5.0f,
    0.02f,
};

s16 lbl_1_data_330[0x18] = {
    0x88C, 0x878, 0x879, 0x87A, 0x87B, 0x87C, 0x87D, 0x87E, 0x87F, 0x880, 0x881, 0x882,
    0x883, 0x884, 0x885, 0x886, 0x887, 0x888, 0x889, 0x88A, 0x88B, 0x319, 0, 0,
};

M553Col lbl_1_bss_0;
M553Shadow *lbl_1_bss_C;
M553Light *lbl_1_bss_10;
M553Cam *lbl_1_bss_14;
M553Item lbl_1_bss_18[35];
M553State lbl_1_bss_478;
M553Plr lbl_1_bss_48C[2];
M553Snd lbl_1_bss_70C;
s16 lbl_1_bss_7E8[2][5];
M553Model lbl_1_bss_7FC[0x88];
M553Work lbl_1_bss_16DC;
static OMOBJMAN *lbl_1_bss_1EE0;
static void *lbl_1_bss_1EE8;
static s16 lbl_1_bss_1EEC;

#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_14 + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_14 + (i) * 0x50 + (off)))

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

    lbl_1_bss_1EE0 = MgActorObjectSetup();
    fn_1_D9A4(&lbl_1_bss_16DC, lbl_1_bss_7FC, lbl_1_data_12C);
    lbl_1_bss_14 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_14, 0, 0x148);
    lbl_1_bss_10 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_10, 0, 0x3C);
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_C, 0, 0x50);
    fn_1_47C(0);
    fn_1_EC4();
    fn_1_13CC();
    fn_1_DBF0(1);
    fn_1_E234(0, lbl_1_data_28[lbl_1_bss_16DC.pl[0].charNo]);
    fn_1_E234(1, lbl_1_data_28[lbl_1_bss_16DC.pl[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_E254(i, lbl_1_bss_7E8[i]);
    }
    omAddObjEx(lbl_1_bss_1EE0, 0x7FDA, 0, 0, -1, fn_1_E844);
    omAddObjEx(lbl_1_bss_1EE0, 0x7FDA, 0, 0, -1, fn_1_478);
    omAddObjEx(lbl_1_bss_1EE0, 0x7FDA, 0, 0, -1, fn_1_EC64);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x1770);
    MgSeqModeDelaySet(7, 0x1770);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_6064(&lbl_1_bss_16DC) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_324(s16 mode, s16 frameNo)
{
    if (fn_1_6170() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_350(s16 mode, s16 frameNo)
{
    if (fn_1_61A8() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_37C(s16 mode, s16 frameNo)
{
    if (fn_1_6218() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3A8(s16 mode, s16 frameNo)
{
    if (fn_1_6850() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3D4(s16 mode, s16 frameNo)
{
    if (fn_1_6928() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_400(s16 mode, s16 frameNo)
{
    if (fn_1_6964() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_42C(s16 mode, s16 frameNo)
{
    fn_1_6BDC();
}

void fn_1_44C(s16 mode, s16 frameNo)
{
    if (fn_1_6C0C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_478(OMOBJ *obj)
{
}

void fn_1_47C(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_190[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_190[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_190[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_190[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_190[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_190[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_190[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_190[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_190[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_190[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_190[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_190[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_190[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_260[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_260[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_260[arg0], CAMF(arg0, 0x4C), 20.0f, 40000.0f, CAMF(arg0, 0x38));
    fn_1_94C(arg0);
    Center.x = lbl_1_data_190[0].target.x;
    Center.y = lbl_1_data_190[0].target.y;
    Center.z = lbl_1_data_190[0].target.z;
    CRot.x = lbl_1_data_190[0].rot.x;
    CRot.y = lbl_1_data_190[0].rot.y;
    CRot.z = lbl_1_data_190[0].rot.z;
    CZoom = lbl_1_data_190[arg0].zoom;
}

void fn_1_94C(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_260[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_EC4(void)
{
    Hu3DLighInit();
    lbl_1_bss_10->pos.x = 0.0f;
    lbl_1_bss_10->pos.y = 0.0f;
    lbl_1_bss_10->pos.z = 0.0f;
    lbl_1_bss_10->target.x = 0.0f;
    lbl_1_bss_10->target.y = 0.0f;
    lbl_1_bss_10->target.z = 0.0f;
    lbl_1_bss_10->rot.x = -45.0f;
    lbl_1_bss_10->rot.y = 0.0f;
    lbl_1_bss_10->rot.z = 0.0f;
    lbl_1_bss_10->dist = 1000.0f;
    lbl_1_bss_10->col.r = 0xFF;
    lbl_1_bss_10->col.g = 0xFF;
    lbl_1_bss_10->col.b = 0xFF;
    lbl_1_bss_10->col.a = 0xFF;
    PSVECSubtract(&lbl_1_bss_10->target, &lbl_1_bss_10->pos, &lbl_1_bss_10->dir);
    lbl_1_bss_10->id = Hu3DGLightCreateV(&lbl_1_bss_10->pos, &lbl_1_bss_10->dir, &lbl_1_bss_10->col);
    fn_1_10F4();
    Hu3DGLightStaticSet(lbl_1_bss_10->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_10->id);
}

void fn_1_10F4(void)
{
    lbl_1_bss_10->pos.x = lbl_1_bss_10->target.x + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    lbl_1_bss_10->pos.y = lbl_1_bss_10->target.y + lbl_1_bss_10->dist * -sin(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0);
    lbl_1_bss_10->pos.z = lbl_1_bss_10->target.z + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_10->target, &lbl_1_bss_10->pos, &lbl_1_bss_10->dir);
    PSVECNormalize(&lbl_1_bss_10->dir, &lbl_1_bss_10->dir);
    Hu3DGLightPosSetV(lbl_1_bss_10->id, &lbl_1_bss_10->pos, &lbl_1_bss_10->dir);
    Hu3DGLightColorSet(lbl_1_bss_10->id, lbl_1_bss_10->col.r, lbl_1_bss_10->col.g, lbl_1_bss_10->col.b, lbl_1_bss_10->col.a);
}

void fn_1_13CC(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 40000.0f);
    lbl_1_bss_C->rot.x = -70.0f;
    lbl_1_bss_C->rot.y = 0.0f;
    lbl_1_bss_C->rot.z = 0.0f;
    lbl_1_bss_C->target.x = 0.0f;
    lbl_1_bss_C->target.y = 0.0f;
    lbl_1_bss_C->target.z = 0.0f;
    lbl_1_bss_C->tpLvl = 0.5f;
    lbl_1_bss_C->dist = 2800.0f;
    fn_1_14F4();
}

void fn_1_14F4(void)
{
    lbl_1_bss_C->pos.x = lbl_1_bss_C->target.x + lbl_1_bss_C->dist * (cos(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_C->rot.y / 180.0));
    lbl_1_bss_C->pos.y = lbl_1_bss_C->target.y + lbl_1_bss_C->dist * -sin(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0);
    lbl_1_bss_C->pos.z = lbl_1_bss_C->target.z + lbl_1_bss_C->dist * (cos(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_C->rot.y / 180.0));
    lbl_1_bss_C->up.x = sin(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_C->rot.y / 180.0);
    lbl_1_bss_C->up.y = cos(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0);
    lbl_1_bss_C->up.z = sin(3.141592653589793 * lbl_1_bss_C->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_C->rot.y / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_C->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_C->pos, &lbl_1_bss_C->up, &lbl_1_bss_C->target);
}

s32 fn_1_1880(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

s32 fn_1_19A0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

MGTIMER *fn_1_1ABC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1B30(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1B5C(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1B84(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1BBC(M553Work *work, s16 arg1, s16 arg2)
{
    M553Model *model;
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
    print8(0x19, 0x88, 1.5f, lbl_1_data_280, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_2AE, arg2);
    return ret;
}

void fn_1_1F10(void)
{
}

void fn_1_1F14(s16 arg0)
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
    print8(0x19, 0x1E, 1.5f, lbl_1_data_2B6, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_2DB, CRot.x, CRot.y, CRot.z);
}

void fn_1_23CC(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6F000C, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_1EE8 = HuMemDirectMallocNum(HEAP_HEAP, 0xDAC0, HU_MEMNUM_OVL);
    lbl_1_bss_1EEC = Hu3DParticleCreate(anim, 0x3E8);
    Hu3DParticleHookSet(lbl_1_bss_1EEC, fn_1_2E8C);
    Hu3DParticleBlendModeSet(lbl_1_bss_1EEC, 1);
    Hu3DModelLayerSet(lbl_1_bss_1EEC, 6);
    Hu3DModelCameraSet(lbl_1_bss_1EEC, 1);
    Hu3DModelAttrSet(lbl_1_bss_1EEC, 1);
    Hu3DModelAttrReset(lbl_1_bss_1EEC, 1);
    particleP = Hu3DData[lbl_1_bss_1EEC].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_1EE8;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
}

void fn_1_254C(Vec *pos)
{
    Vec p;
    f32 speed;
    s16 alpha;
    s16 i;

    for (i = 0; i < 12; i++) {
        speed = 6.0f + frandmod(6);
        lbl_1_data_2F8.vel.x = speed * sin(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_2F8.vel.y = 0.0f;
        lbl_1_data_2F8.vel.z = speed * cos(M_PI * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_2F8.alphaStep = alpha;
        p.x = pos->x + 20.0 * sin(M_PI * (30.0f * i) / 180.0);
        p.y = 10.0f + pos->y;
        p.z = pos->z + 20.0 * cos(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_2F8.accelY = 0.01f * frandmod(20);
        speed = 20.0f + frandmod(20);
        fn_1_2D1C(0, 0x3C, &lbl_1_data_2F8, p.x, p.y, p.z, speed, speed);
    }
}

void fn_1_28D4(Vec *arg0)
{
    Vec pos;
    f32 speed;
    s16 alpha;
    s16 i;

    for (i = 0; i < 30; i++) {
        pos.x = arg0->x + (frandmod(120) - 60.0f);
        pos.y = arg0->y + (frandmod(100) - 100.0f);
        pos.z = 60.0f + arg0->z;
        lbl_1_data_2F8.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_2F8.vel.y = frandmod(8);
        lbl_1_data_2F8.vel.z = 0.0f;
        alpha = -frandmod(6) - 5;
        lbl_1_data_2F8.alphaStep = alpha;
        lbl_1_data_2F8.accelY = 0.01f * frandmod(20);
        speed = 20.0f + frandmod(40);
        fn_1_2D1C(0, 0x3C, &lbl_1_data_2F8, pos.x, pos.y, pos.z, speed, speed);
    }
}

void fn_1_2B4C(Vec *arg0)
{
    Vec pos;
    s16 i;

    for (i = 0; i < 10; i++) {
        pos.x = arg0->x + (frandmod(110) - 55.0f);
        pos.y = arg0->y - 10.0f;
        pos.z = 55.0f + arg0->z;
        lbl_1_data_2F8.vel.x = 0.1f;
        lbl_1_data_2F8.vel.y = 0.1f * (6.0f + frandmod(8));
        lbl_1_data_2F8.vel.z = 0.0f;
        lbl_1_data_2F8.accelY = 0.0f;
        fn_1_2D1C(1, 0x28, &lbl_1_data_2F8, pos.x, pos.y, pos.z, 7.0f + frandmod(10), 1.0f);
    }
}

s16 fn_1_2D1C(s16 arg0, s16 arg1, M553PtclParam *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4)
{
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;
    M553PtclParam *paramP;
    s16 index;
    s16 result;

    result = -1;
    particleP = Hu3DData[lbl_1_bss_1EEC].hookData;
    index = 0;
    particleDataP = particleP->data;
    for (; index < particleP->maxCnt; index++, particleDataP++) {
        if (!particleDataP->scale) {
            paramP = particleP->work;
            paramP[index] = *arg2;
            particleDataP->pos.x = farg0;
            particleDataP->pos.y = farg1;
            particleDataP->pos.z = farg2;
            particleDataP->vel = arg2->vel;
            particleDataP->color.r = arg2->colorStart.r;
            particleDataP->color.g = arg2->colorStart.g;
            particleDataP->color.b = arg2->colorStart.b;
            particleDataP->color.a = arg2->colorStart.a;
            particleDataP->scaleBase = farg4;
            particleDataP->scale = farg3;
            particleDataP->time = arg0;
            particleDataP->parManId = arg1;
            particleP->emitCnt = index;
            result = index;
            break;
        }
    }
    return result;
}

void fn_1_2E8C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    M553PtclParam *paramP;
    HU3DPARTICLEDATA *particleDataP;
    s16 i;
    s16 color;
    s16 decay = 6;
    s16 unused = 0;

    paramP = particleP->work;
    particleDataP = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->scale > 0.0f) {
            if (particleDataP->time == 0) {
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
                if (color < 0) {
                    particleDataP->scale = 0.0f;
                }
                particleDataP->color.a = color;

                if (particleDataP->scale != 0.0f) {
                    particleDataP->scale = particleDataP->scaleBase;
                    particleDataP->scaleBase += paramP[i].scaleDecay;
                    if (particleDataP->scaleBase <= 0.01f) {
                        particleDataP->scale = 0.0f;
                    }
                }
                particleDataP->parManId--;
                if (particleDataP->parManId <= 0) {
                    particleDataP->scale = 0.0f;
                }
            } else {
                VECAdd(&particleDataP->vel, &particleDataP->pos, &particleDataP->pos);
                color = particleDataP->color.a - decay;
                if (color < 0) {
                    color = 0;
                } else if (color > 255) {
                    color = 255;
                }
                particleDataP->color.a = color;
                particleDataP->scale += particleDataP->scaleBase;
                particleDataP->parManId--;
                if (particleDataP->parManId <= 0) {
                    particleDataP->scale = 0.0f;
                }
            }
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

void fn_1_3350(s16 arg0)
{
    s8 *saveP;
    s16 unused;
    HSFMATERIAL *matP;
    HU3DMODEL *modelP;
    s16 i;

    unused = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = (s8 *) (lbl_1_bss_48C[arg0].colors = HuMemDirectMallocNum(HEAP_HEAP, modelP->hsf->materialNum * 3, HU_MEMNUM_OVL));
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        *saveP++ = matP->color[0];
        *saveP++ = matP->color[1];
        *saveP++ = matP->color[2];
    }
}

s32 fn_1_3448(s16 arg0, f32 farg0)
{
    s32 ret;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    s16 i;

    ret = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    if ((lbl_1_bss_48C[arg0].fade *= farg0) < 0.9f) {
        ret = 1;
    }
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] *= farg0;
        matP->color[1] *= farg0;
        matP->color[2] *= farg0;
    }
    return ret;
}

void fn_1_35B8(s16 arg0)
{
    s16 unused;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    u8 *saveP;
    s16 i;

    unused = 0;
    lbl_1_bss_48C[arg0].fade = 255.0f;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = lbl_1_bss_48C[arg0].colors;
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] = (u8) *saveP;
        saveP++;
        matP->color[1] = (u8) *saveP;
        saveP++;
        matP->color[2] = (u8) *saveP;
        saveP++;
    }
}

void fn_1_36B4(void)
{
    lbl_1_bss_70C.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_36E4(void)
{
    lbl_1_bss_70C.bgmId = HuAudBGMPlay(0x36);
}

void fn_1_3714(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_70C.bgmId;
    } else {
        id = lbl_1_bss_70C.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_377C(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_70C.bgmId;
    } else {
        id = lbl_1_bss_70C.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_37DC(s16 arg0)
{
    lbl_1_bss_70C.fxPlaying[arg0] = 1;
    lbl_1_bss_70C.fxId[arg0] = HuAudFXPlay(lbl_1_data_330[arg0]);
}

void fn_1_3854(s16 arg0, s16 arg1, s16 arg2)
{
    lbl_1_bss_70C.fxPlaying[arg0] = 1;
    lbl_1_bss_70C.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_330[arg0], arg1, arg2);
}

void fn_1_38DC(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_70C.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_70C.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_70C.fxId[arg0], arg1);
    }
}

void fn_1_396C(s16 arg0)
{
    if (lbl_1_bss_70C.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_70C.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_70C.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_70C.fxId[arg0]);
    }
}

void fn_1_3A18(s16 arg0)
{
    if (lbl_1_bss_70C.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_70C.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_70C.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_70C.fxId[arg0]);
    }
}

void fn_1_3AC4(void)
{
    HuAudAllStop();
}

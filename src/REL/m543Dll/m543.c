#include "REL/m543Dll.h"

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
typedef struct M543PtclParam_s {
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
} M543PtclParam;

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
s32 fn_1_1970(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1A8C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B00(MGTIMER *arg0);
s32 fn_1_1B2C(MGTIMER *arg0);
void fn_1_1B54(MGTIMER *arg0);
s32 fn_1_1B8C(M543Work *work, s16 arg1, s16 arg2);
void fn_1_1EE0(void);
void fn_1_1EE4(s16 arg0);
void fn_1_239C(void);
void fn_1_251C(Vec *arg0);
void fn_1_2898(Vec *arg0, s16 arg1);
s16 fn_1_2F3C(M543PtclParam *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void fn_1_3110(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_3558(s16 arg0);
s32 fn_1_3650(s16 arg0, f32 farg0);
void fn_1_37C0(s16 arg0);
void fn_1_38BC(void);
void fn_1_38EC(void);
void fn_1_391C(s16 arg0, s16 arg1);
void fn_1_3984(s16 arg0);
void fn_1_39E4(s16 arg0);
void fn_1_3A5C(s16 arg0, s16 arg1, s16 arg2);
void fn_1_3AE4(s16 arg0, s16 arg1);
void fn_1_3B74(s16 arg0);
void fn_1_3C20(s16 arg0);
void fn_1_3CCC(void);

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

// Per-character motion data id tables (7 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][7] = {
    { 0x8C0000, 0x8C0002, 0x8C000F, 0x8C0017, 0x8C0018, 0x8C0006, 0x8C0031 },
    { 0x330000, 0x330002, 0x33000F, 0x330017, 0x330018, 0x330006, 0x330031 },
    { 0xB70000, 0xB70002, 0xB7000F, 0xB70017, 0xB70018, 0xB70006, 0xB70031 },
    { 0xED0000, 0xED0002, 0xED000F, 0xED0017, 0xED0018, 0xED0006, 0xED0031 },
    { 0xE60000, 0xE60002, 0xE6000F, 0xE60017, 0xE60018, 0xE60006, 0xE60031 },
    { 0x170000, 0x170002, 0x17000F, 0x170017, 0x170018, 0x170006, 0x170031 },
    { 0xE00000, 0xE00002, 0xE0000F, 0xE00017, 0xE00018, 0xE00006, 0xE00031 },
    { 0x2D0000, 0x2D0002, 0x2D000F, 0x2D0017, 0x2D0018, 0x2D0006, 0x2D0031 },
    { 0xC90000, 0xC90002, 0xC9000F, 0xC90017, 0xC90018, 0xC90006, 0xC90031 },
    { 0xB00000, 0xB00002, 0xB0000F, 0xB00017, 0xB00018, 0xB00006, 0xB00031 },
    { 0xB00000, 0xB00002, 0xB0000F, 0xB00017, 0xB00018, 0xB00006, 0xB00031 },
    { 0xB00000, 0xB00002, 0xB0000F, 0xB00017, 0xB00018, 0xB00006, 0xB00031 },
    { 0xB00000, 0xB00002, 0xB0000F, 0xB00017, 0xB00018, 0xB00006, 0xB00031 },
};

s32 lbl_1_data_194[0x11] = {
    0x650000, 0x650001, 0x650002, 0x650003, 0x650004, 0x650005, 0x650006, 0x650007,
    0x650008, 0x650009, 0x65000A, 0x65000B, 0x65000C, 0x65000D, 0x65000E, 0x65000F,
    0,
};

M543CamInit lbl_1_data_1D8[4] = {
    { { 500.0f, 208.0f, -5.0f }, { -45.0f, 0.0f, 0.0f }, 800.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, -5.0f }, { -89.0f, 0.0f, 0.0f }, 1605.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 20.0f }, { -35.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_2A8[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_2C8[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_2F6[] = "OBJW %d";
char lbl_1_data_2FE[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_323[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

// Particle emitter template (written to by fn_1_251C/fn_1_2898 before each emit).
M543PtclParam lbl_1_data_340 = {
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

s16 lbl_1_data_378[4] = { 0x819, 0x81A, 0x81B, 0x81C };

M543Col lbl_1_bss_0;
M543Shadow *lbl_1_bss_10;
M543Light *lbl_1_bss_14;
M543Cam *lbl_1_bss_18;
M543Node lbl_1_bss_1C[0x28];
M543Cell lbl_1_bss_33C[0x2D];
M543Plr lbl_1_bss_8DC[2];
M543Snd lbl_1_bss_B94;
s16 lbl_1_bss_C08[2][7];
M543Model lbl_1_bss_C24[0x3E];
M543Work lbl_1_bss_12EC;
static OMOBJMAN *lbl_1_bss_15D4;
static void *lbl_1_bss_15D8;
static s16 lbl_1_bss_15DC;

#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_18 + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_18 + (i) * 0x50 + (off)))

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

    lbl_1_bss_15D4 = MgActorObjectSetup();
    fn_1_FA94(&lbl_1_bss_12EC, lbl_1_bss_C24, lbl_1_data_194);
    lbl_1_bss_18 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_18, 0, 0x148);
    lbl_1_bss_14 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_14, 0, 0x3C);
    lbl_1_bss_10 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_10, 0, 0x50);
    fn_1_44C(0);
    fn_1_E94();
    fn_1_139C();
    fn_1_FCF4(0, lbl_1_data_28[lbl_1_bss_12EC.pl[0].charNo]);
    fn_1_FCF4(1, lbl_1_data_28[lbl_1_bss_12EC.pl[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_FD14(i, lbl_1_bss_C08[i]);
    }
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_10304);
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_448);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x230);
    MgSeqModeDelaySet(7, 0x258);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2C0(s16 mode, s16 frameNo)
{
    if (fn_1_5A6C(&lbl_1_bss_12EC) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_2F4(s16 mode, s16 frameNo)
{
    if (fn_1_5B78() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_320(s16 mode, s16 frameNo)
{
    if (fn_1_5BB0() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    if (fn_1_5C20() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_378(s16 mode, s16 frameNo)
{
    if (fn_1_623C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3A4(s16 mode, s16 frameNo)
{
    if (fn_1_6314() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3D0(s16 mode, s16 frameNo)
{
    if (fn_1_634C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    fn_1_64AC();
}

void fn_1_41C(s16 mode, s16 frameNo)
{
    if (fn_1_64DC() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_448(OMOBJ *obj)
{
}

void fn_1_44C(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_1D8[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_1D8[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_1D8[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_1D8[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_1D8[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_1D8[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_1D8[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_1D8[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_1D8[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_1D8[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_1D8[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_1D8[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_1D8[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_2A8[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_2A8[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_2A8[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_91C(arg0);
    Center.x = lbl_1_data_1D8[0].target.x;
    Center.y = lbl_1_data_1D8[0].target.y;
    Center.z = lbl_1_data_1D8[0].target.z;
    CRot.x = lbl_1_data_1D8[0].rot.x;
    CRot.y = lbl_1_data_1D8[0].rot.y;
    CRot.z = lbl_1_data_1D8[0].rot.z;
    CZoom = lbl_1_data_1D8[arg0].zoom;
}

void fn_1_91C(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_2A8[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_E94(void)
{
    Hu3DLighInit();
    lbl_1_bss_14->pos.x = 0.0f;
    lbl_1_bss_14->pos.y = 0.0f;
    lbl_1_bss_14->pos.z = 0.0f;
    lbl_1_bss_14->target.x = 0.0f;
    lbl_1_bss_14->target.y = 0.0f;
    lbl_1_bss_14->target.z = 0.0f;
    lbl_1_bss_14->rot.x = -23.0f;
    lbl_1_bss_14->rot.y = 0.0f;
    lbl_1_bss_14->rot.z = 0.0f;
    lbl_1_bss_14->dist = 1000.0f;
    lbl_1_bss_14->col.r = 0xFF;
    lbl_1_bss_14->col.g = 0xFF;
    lbl_1_bss_14->col.b = 0xFF;
    lbl_1_bss_14->col.a = 0xFF;
    PSVECSubtract(&lbl_1_bss_14->target, &lbl_1_bss_14->pos, &lbl_1_bss_14->dir);
    lbl_1_bss_14->id = Hu3DGLightCreateV(&lbl_1_bss_14->pos, &lbl_1_bss_14->dir, &lbl_1_bss_14->col);
    fn_1_10C4();
    Hu3DGLightStaticSet(lbl_1_bss_14->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_14->id);
}

void fn_1_10C4(void)
{
    lbl_1_bss_14->pos.x = lbl_1_bss_14->target.x + lbl_1_bss_14->dist * (cos(3.141592653589793 * lbl_1_bss_14->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_14->rot.y / 180.0));
    lbl_1_bss_14->pos.y = lbl_1_bss_14->target.y + lbl_1_bss_14->dist * -sin(3.141592653589793 * lbl_1_bss_14->rot.x / 180.0);
    lbl_1_bss_14->pos.z = lbl_1_bss_14->target.z + lbl_1_bss_14->dist * (cos(3.141592653589793 * lbl_1_bss_14->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_14->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_14->target, &lbl_1_bss_14->pos, &lbl_1_bss_14->dir);
    PSVECNormalize(&lbl_1_bss_14->dir, &lbl_1_bss_14->dir);
    Hu3DGLightPosSetV(lbl_1_bss_14->id, &lbl_1_bss_14->pos, &lbl_1_bss_14->dir);
    Hu3DGLightColorSet(lbl_1_bss_14->id, lbl_1_bss_14->col.r, lbl_1_bss_14->col.g, lbl_1_bss_14->col.b, lbl_1_bss_14->col.a);
}

void fn_1_139C(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 30000.0f);
    lbl_1_bss_10->rot.x = -90.0f;
    lbl_1_bss_10->rot.y = 0.0f;
    lbl_1_bss_10->rot.z = 0.0f;
    lbl_1_bss_10->target.x = 0.0f;
    lbl_1_bss_10->target.y = 0.0f;
    lbl_1_bss_10->target.z = 0.0f;
    lbl_1_bss_10->tpLvl = 0.5f;
    lbl_1_bss_10->dist = 3500.0f;
    fn_1_14C4();
}

void fn_1_14C4(void)
{
    lbl_1_bss_10->pos.x = lbl_1_bss_10->target.x + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    lbl_1_bss_10->pos.y = lbl_1_bss_10->target.y + lbl_1_bss_10->dist * -sin(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0);
    lbl_1_bss_10->pos.z = lbl_1_bss_10->target.z + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    lbl_1_bss_10->up.x = sin(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0);
    lbl_1_bss_10->up.y = cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0);
    lbl_1_bss_10->up.z = sin(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_10->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_10->pos, &lbl_1_bss_10->up, &lbl_1_bss_10->target);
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

s32 fn_1_1970(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

MGTIMER *fn_1_1A8C(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1B00(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1B2C(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1B54(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1B8C(M543Work *work, s16 arg1, s16 arg2)
{
    M543Model *model;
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
    print8(0x19, 0x88, 1.5f, lbl_1_data_2C8, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_2F6, arg2);
    return ret;
}

void fn_1_1EE0(void)
{
}

void fn_1_1EE4(s16 arg0)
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
    print8(0x19, 0x1E, 1.5f, lbl_1_data_2FE, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_323, CRot.x, CRot.y, CRot.z);
}

void fn_1_239C(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x650013, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_15D8 = HuMemDirectMallocNum(HEAP_HEAP, 0xDAC0, HU_MEMNUM_OVL);
    lbl_1_bss_15DC = Hu3DParticleCreate(anim, 0x3E8);
    Hu3DParticleHookSet(lbl_1_bss_15DC, fn_1_3110);
    Hu3DParticleBlendModeSet(lbl_1_bss_15DC, 1);
    Hu3DModelLayerSet(lbl_1_bss_15DC, 0);
    Hu3DModelCameraSet(lbl_1_bss_15DC, 1);
    Hu3DModelAttrSet(lbl_1_bss_15DC, 1);
    Hu3DModelAttrReset(lbl_1_bss_15DC, 1);
    particleP = Hu3DData[lbl_1_bss_15DC].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_15D8;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
}

void fn_1_251C(Vec *pos)
{
    Vec p;
    f32 speed;
    s16 alpha;
    s16 i;

    for (i = 0; i < 12; i++) {
        speed = 6.0f + frandmod(6);
        lbl_1_data_340.vel.x = speed * sin(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_340.vel.y = 0.0f;
        lbl_1_data_340.vel.z = speed * cos(M_PI * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_340.alphaStep = alpha;
        p.x = pos->x + 20.0 * sin(M_PI * (30.0f * i) / 180.0);
        p.y = 10.0f + pos->y;
        p.z = pos->z + 20.0 * cos(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_340.accelY = 0.01f * frandmod(20);
        speed = 20.0f + frandmod(20);
        fn_1_2F3C(&lbl_1_data_340, p.x, p.y, p.z, speed);
    }
}

void fn_1_2898(Vec *arg0, s16 arg1)
{
    Vec pos;
    f32 speed;
    s16 alpha;
    s16 i;

    if (arg1 == 0) {
        for (i = 0; i < 0x30; i++) {
            speed = 5.0f + frandmod(5);
            lbl_1_data_340.vel.x = speed * sin(M_PI * (7.5f * i) / 180.0);
            lbl_1_data_340.vel.y = frandmod(2);
            lbl_1_data_340.vel.z = frandmod(10) - 5.0f;
            alpha = (s16) (-frandmod(6) - 6.0f);
            lbl_1_data_340.alphaStep = alpha;
            pos.x = arg0->x + 60.0 * sin(M_PI * (7.5f * i) / 180.0);
            pos.y = 5.0f + arg0->y;
            pos.z = (arg0->z + frandmod(40)) - 20.0f;
            lbl_1_data_340.accelY = 0.01f * frandmod(20);
            speed = 10.0f + frandmod(15);
            fn_1_2F3C(&lbl_1_data_340, pos.x, pos.y, pos.z, speed);
        }
        return;
    }
    for (i = 0; i < 0x30; i++) {
        speed = 5.0f + frandmod(5);
        lbl_1_data_340.vel.x = frandmod(10) - 5.0f;
        lbl_1_data_340.vel.y = frandmod(2);
        lbl_1_data_340.vel.z = speed * sin(M_PI * (7.5f * i) / 180.0);
        alpha = (s16) (-frandmod(6) - 6.0f);
        lbl_1_data_340.alphaStep = alpha;
        pos.x = (arg0->x + frandmod(40)) - 20.0f;
        pos.y = 5.0f + arg0->y;
        pos.z = arg0->z + 60.0 * sin(M_PI * (7.5f * i) / 180.0);
        lbl_1_data_340.accelY = 0.01f * frandmod(20);
        speed = 10.0f + frandmod(15);
        fn_1_2F3C(&lbl_1_data_340, pos.x, pos.y, pos.z, speed);
    }
}

s16 fn_1_2F3C(M543PtclParam *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3)
{
    HU3DMODEL *modelP;
    M543PtclParam *paramP;
    s16 result;
    HU3DPARTICLE *particleP;
    s16 index;
    HU3DPARTICLEDATA *particleDataP;

    result = -1;
    modelP = &Hu3DData[lbl_1_bss_15DC];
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
        particleDataP->parManId = 0x3C;
        particleP->emitCnt = index;
        result = index;
    }
    return result;
}

void fn_1_3110(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    M543PtclParam *paramP;
    HU3DPARTICLEDATA *particleDataP;
    s16 cnt;
    s16 i;
    s16 color;

    paramP = particleP->work;
    cnt = 0;
    particleDataP = particleP->data;
    i = 0;
    particleDataP->time = 0;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->scale > 0.0f) {
            cnt++;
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
            if (color < 10) {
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
            particleDataP->time++;
            particleDataP->parManId--;
            if (particleDataP->parManId == 0) {
                particleDataP->scale = 0.0f;
            }
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
}

void fn_1_3558(s16 arg0)
{
    s8 *saveP;
    s16 unused;
    HSFMATERIAL *matP;
    HU3DMODEL *modelP;
    s16 i;

    unused = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = (s8 *) (lbl_1_bss_8DC[arg0].colors = HuMemDirectMallocNum(HEAP_HEAP, modelP->hsf->materialNum * 3, HU_MEMNUM_OVL));
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        *saveP++ = matP->color[0];
        *saveP++ = matP->color[1];
        *saveP++ = matP->color[2];
    }
}

s32 fn_1_3650(s16 arg0, f32 farg0)
{
    s32 ret;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    s16 i;

    ret = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    if ((lbl_1_bss_8DC[arg0].fade *= farg0) < 0.9f) {
        ret = 1;
    }
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] *= farg0;
        matP->color[1] *= farg0;
        matP->color[2] *= farg0;
    }
    return ret;
}

void fn_1_37C0(s16 arg0)
{
    s16 unused;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    u8 *saveP;
    s16 i;

    unused = 0;
    lbl_1_bss_8DC[arg0].fade = 255.0f;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = lbl_1_bss_8DC[arg0].colors;
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] = (u8) *saveP;
        saveP++;
        matP->color[1] = (u8) *saveP;
        saveP++;
        matP->color[2] = (u8) *saveP;
        saveP++;
    }
}

void fn_1_38BC(void)
{
    lbl_1_bss_B94.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_38EC(void)
{
    lbl_1_bss_B94.bgmId = HuAudBGMPlay(0x56);
}

void fn_1_391C(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_B94.bgmId;
    } else {
        id = lbl_1_bss_B94.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_3984(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_B94.bgmId;
    } else {
        id = lbl_1_bss_B94.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_39E4(s16 arg0)
{
    lbl_1_bss_B94.fxPlaying[arg0] = 1;
    lbl_1_bss_B94.fxId[arg0] = HuAudFXPlay(lbl_1_data_378[arg0]);
}

void fn_1_3A5C(s16 arg0, s16 arg1, s16 arg2)
{
    lbl_1_bss_B94.fxPlaying[arg0] = 1;
    lbl_1_bss_B94.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_378[arg0], arg1, arg2);
}

void fn_1_3AE4(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_B94.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_B94.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_B94.fxId[arg0], arg1);
    }
}

void fn_1_3B74(s16 arg0)
{
    if (lbl_1_bss_B94.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_B94.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_B94.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_B94.fxId[arg0]);
    }
}

void fn_1_3C20(s16 arg0)
{
    if (lbl_1_bss_B94.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_B94.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_B94.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_B94.fxId[arg0]);
    }
}

void fn_1_3CCC(void)
{
    HuAudAllStop();
}

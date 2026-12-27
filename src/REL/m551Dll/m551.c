#include "REL/m551Dll.h"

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
// The original calls sprintf without a prototype (no crclr); all args are pointers.
#ifndef TARGET_PC
extern int sprintf();
#else
#include <stdio.h>
#endif
#include <string.h>

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Particle emitter parameters (size 0x38), same layout as m507's effect.c.
typedef struct M551PtclParam_s {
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
} M551PtclParam;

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
s32 fn_1_1970(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
MGTIMER *fn_1_1A44(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1AB8(MGTIMER *arg0);
s32 fn_1_1AE4(MGTIMER *arg0);
void fn_1_1B0C(MGTIMER *arg0);
s32 fn_1_1B44(M551Work *work, s16 arg1, s16 arg2);
void fn_1_1E98(void);
void fn_1_1E9C(s16 arg0);
void fn_1_2354(void);
void fn_1_2610(Vec *arg0);
void fn_1_29DC(Vec *arg0);
void fn_1_3270(Vec *arg0);
s16 fn_1_3B58(M551PtclParam *arg0, s16 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3);
void fn_1_3D38(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
f32 fn_1_4150(void);
void fn_1_41C8(M551Work *work, s16 arg1, Vec *arg2);
void fn_1_43CC(void);
void fn_1_43F8(void);
void fn_1_4CB0(void);
void fn_1_5614(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_5860(s16 arg0);
s32 fn_1_5958(s16 arg0, f32 farg0);
void fn_1_5AC8(s16 arg0);
void fn_1_5BC4(void);
void fn_1_5BF4(void);
void fn_1_5C24(s16 arg0, s16 arg1);
void fn_1_5C8C(s16 arg0);
void fn_1_5CEC(s16 arg0);
void fn_1_5D64(s16 arg0, s16 arg1, s16 arg2);
void fn_1_5DEC(s16 arg0, s16 arg1);
void fn_1_5E7C(s16 arg0);
void fn_1_5F28(s16 arg0);
void fn_1_5FD4(void);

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

// Per-character motion data id tables (14 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][14] = {
    { 0x8C0000, 0x8C0002, 0x8C0003, 0x8C0004, 0x8C0009, 0x8C000A, 0x8C001B, 0x8C0024, 0x8C002B, 0x8C002F, 0x8C0031, 0x8C0039, 0x8C0006, 0x8C0007 },
    { 0x330000, 0x330002, 0x330003, 0x330004, 0x330009, 0x33000A, 0x33001B, 0x330024, 0x33002B, 0x33002F, 0x330031, 0x330039, 0x330006, 0x330007 },
    { 0xB70000, 0xB70002, 0xB70003, 0xB70004, 0xB70009, 0xB7000A, 0xB7001B, 0xB70024, 0xB7002B, 0xB7002F, 0xB70031, 0xB70039, 0xB70006, 0xB70007 },
    { 0xED0000, 0xED0002, 0xED0003, 0xED0004, 0xED0009, 0xED000A, 0xED001B, 0xED0024, 0xED002B, 0xED002F, 0xED0031, 0xED0039, 0xED0006, 0xED0007 },
    { 0xE60000, 0xE60002, 0xE60003, 0xE60004, 0xE60009, 0xE6000A, 0xE6001B, 0xE60024, 0xE6002B, 0xE6002F, 0xE60031, 0xE60039, 0xE60006, 0xE60007 },
    { 0x170000, 0x170002, 0x170003, 0x170004, 0x170009, 0x17000A, 0x17001B, 0x170024, 0x17002B, 0x17002F, 0x170031, 0x170039, 0x170006, 0x170007 },
    { 0xE00000, 0xE00002, 0xE00003, 0xE00004, 0xE00009, 0xE0000A, 0xE0001B, 0xE00024, 0xE0002B, 0xE0002F, 0xE00031, 0xE00039, 0xE00006, 0xE00007 },
    { 0x2D0000, 0x2D0002, 0x2D0003, 0x2D0004, 0x2D0009, 0x2D000A, 0x2D001B, 0x2D0024, 0x2D002B, 0x2D002F, 0x2D0031, 0x2D0039, 0x2D0006, 0x2D0007 },
    { 0xC90000, 0xC90002, 0xC90003, 0xC90004, 0xC90009, 0xC9000A, 0xC9001B, 0xC90024, 0xC9002B, 0xC9002F, 0xC90031, 0xC90039, 0xC90006, 0xC90007 },
    { 0xB00000, 0xB00002, 0xB00003, 0xB00004, 0xB00009, 0xB0000A, 0xB0001B, 0xB00024, 0xB0002B, 0xB0002F, 0xB00031, 0xB00039, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB00003, 0xB00004, 0xB00009, 0xB0000A, 0xB0001B, 0xB00024, 0xB0002B, 0xB0002F, 0xB00031, 0xB00039, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB00003, 0xB00004, 0xB00009, 0xB0000A, 0xB0001B, 0xB00024, 0xB0002B, 0xB0002F, 0xB00031, 0xB00039, 0xB00006, 0xB00007 },
    { 0xB00000, 0xB00002, 0xB00003, 0xB00004, 0xB00009, 0xB0000A, 0xB0001B, 0xB00024, 0xB0002B, 0xB0002F, 0xB00031, 0xB00039, 0xB00006, 0xB00007 },
};

s32 lbl_1_data_300[0x1A] = {
    0x6D0000, 0x6D0001, 0x6D0002, 0x6D0003, 0x6D0004, 0x6D0005, 0x6D0006, 0x6D0007,
    0x6D0008, 0x6D0009, 0x6D000A, 0x6D000B, 0x6D000C, 0x6D000D, 0x6D000E, 0x6D000F,
    0x6D0010, 0x6D0011, 0x6D0012, 0x6D0013, 0x6D0014, 0x6D0015, 0x6D0016, 0x6D0017,
    0x6D0018, 0,
};

M551CamInit lbl_1_data_368[4] = {
    { { 0.0f, 215.0f, -325.0f }, { -35.0f, 0.0f, 0.0f }, 119.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 20.0f }, { -35.0f, 0.0f, 0.0f }, 1415.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 208.0f, 20.0f }, { -40.0f, 0.0f, 0.0f }, 1500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_438[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_458[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_486[] = "OBJW %d";
char lbl_1_data_48E[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_4B3[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

// Particle emitter template (written to by the emit functions before each emit).
M551PtclParam lbl_1_data_4D0 = {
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

f32 lbl_1_data_508[4][3] = {
    255.0f, 191.25f, 204.0f, 255.0f, 255.0f, 153.0f, 178.5f, 255.0f, 255.0f, 153.0f, 255.0f, 191.25f,
};

f32 lbl_1_data_538[4][3] = {
    1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
};

char lbl_1_data_568[] = "%s";
char lbl_1_data_56B[] = "m546-kami01";
char lbl_1_data_577[] = "m546-kami02";
char lbl_1_data_583[] = "m546-kami03";
char lbl_1_data_58F[13] = "m546-kami04";

s16 lbl_1_data_59C[10] = { 0x861, 0x862, 0x863, 0x864, 0x865, 0x866, 0x867, 0x868, 0, 0 };

M551Col lbl_1_bss_0;
M551Shadow *lbl_1_bss_30;
M551Light *lbl_1_bss_34;
M551Cam *lbl_1_bss_38;
M551Debris lbl_1_bss_3C[1000];
M551DebrisCtl lbl_1_bss_1679C;
M551Cell lbl_1_bss_16844[12];
M551Plr lbl_1_bss_16A84[2];
M551Game lbl_1_bss_16CB4;
s16 lbl_1_bss_16D5C[2][14];
M551Model lbl_1_bss_16D94[0x53];
M551Work lbl_1_bss_176A8;
OMOBJMAN *lbl_1_bss_17990;


#define CAMI(i, off) (*(s32 *) ((u8 *) lbl_1_bss_38 + (i) * 0x50 + (off)))
#define CAMF(i, off) (*(f32 *) ((u8 *) lbl_1_bss_38 + (i) * 0x50 + (off)))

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

    lbl_1_bss_17990 = MgActorObjectSetup();
    fn_1_169F4(&lbl_1_bss_176A8, lbl_1_bss_16D94, lbl_1_data_300);
    lbl_1_bss_38 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_38, 0, 0x148);
    lbl_1_bss_34 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_34, 0, 0x3C);
    lbl_1_bss_30 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_30, 0, 0x50);
    fn_1_44C(0);
    fn_1_E94();
    fn_1_139C();
    fn_1_16C54(0, lbl_1_data_28[lbl_1_bss_176A8.pl[0].charNo]);
    fn_1_16C54(1, lbl_1_data_28[lbl_1_bss_176A8.pl[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_16C74(i, lbl_1_bss_16D5C[i]);
    }
    omAddObjEx(lbl_1_bss_17990, 0x7FDA, 0, 0, -1, fn_1_17264);
    omAddObjEx(lbl_1_bss_17990, 0x7FDA, 0, 0, -1, fn_1_448);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x1C2);
    MgSeqModeDelaySet(7, 0x1770);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2C0(s16 mode, s16 frameNo)
{
    if (fn_1_805C(&lbl_1_bss_176A8) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_2F4(s16 mode, s16 frameNo)
{
    if (fn_1_81F4() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_320(s16 mode, s16 frameNo)
{
    if (fn_1_822C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_34C(s16 mode, s16 frameNo)
{
    if (fn_1_828C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_378(s16 mode, s16 frameNo)
{
    if (fn_1_89B0() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3A4(s16 mode, s16 frameNo)
{
    if (fn_1_8CBC() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3D0(s16 mode, s16 frameNo)
{
    if (fn_1_8D20() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3FC(s16 mode, s16 frameNo)
{
    fn_1_8FF4();
}

void fn_1_41C(s16 mode, s16 frameNo)
{
    if (fn_1_9024() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_448(OMOBJ *obj)
{
}

void fn_1_44C(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_368[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_368[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_368[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_368[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_368[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_368[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_368[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_368[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_368[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_368[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_368[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_368[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_368[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_438[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_438[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_438[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_91C(arg0);
    Center.x = lbl_1_data_368[0].target.x;
    Center.y = lbl_1_data_368[0].target.y;
    Center.z = lbl_1_data_368[0].target.z;
    CRot.x = lbl_1_data_368[0].rot.x;
    CRot.y = lbl_1_data_368[0].rot.y;
    CRot.z = lbl_1_data_368[0].rot.z;
    CZoom = lbl_1_data_368[arg0].zoom;
}

void fn_1_91C(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_438[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_E94(void)
{
    Hu3DLighInit();
    lbl_1_bss_34->pos.x = 0.0f;
    lbl_1_bss_34->pos.y = 0.0f;
    lbl_1_bss_34->pos.z = 0.0f;
    lbl_1_bss_34->target.x = 0.0f;
    lbl_1_bss_34->target.y = 0.0f;
    lbl_1_bss_34->target.z = 0.0f;
    lbl_1_bss_34->rot.x = -23.0f;
    lbl_1_bss_34->rot.y = 0.0f;
    lbl_1_bss_34->rot.z = 0.0f;
    lbl_1_bss_34->dist = 1000.0f;
    lbl_1_bss_34->col.r = 0xFF;
    lbl_1_bss_34->col.g = 0xFF;
    lbl_1_bss_34->col.b = 0xFF;
    lbl_1_bss_34->col.a = 0xFF;
    PSVECSubtract(&lbl_1_bss_34->target, &lbl_1_bss_34->pos, &lbl_1_bss_34->dir);
    lbl_1_bss_34->id = Hu3DGLightCreateV(&lbl_1_bss_34->pos, &lbl_1_bss_34->dir, &lbl_1_bss_34->col);
    fn_1_10C4();
    Hu3DGLightStaticSet(lbl_1_bss_34->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_34->id);
}

void fn_1_10C4(void)
{
    lbl_1_bss_34->pos.x = lbl_1_bss_34->target.x + lbl_1_bss_34->dist * (cos(3.141592653589793 * lbl_1_bss_34->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_34->rot.y / 180.0));
    lbl_1_bss_34->pos.y = lbl_1_bss_34->target.y + lbl_1_bss_34->dist * -sin(3.141592653589793 * lbl_1_bss_34->rot.x / 180.0);
    lbl_1_bss_34->pos.z = lbl_1_bss_34->target.z + lbl_1_bss_34->dist * (cos(3.141592653589793 * lbl_1_bss_34->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_34->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_34->target, &lbl_1_bss_34->pos, &lbl_1_bss_34->dir);
    PSVECNormalize(&lbl_1_bss_34->dir, &lbl_1_bss_34->dir);
    Hu3DGLightPosSetV(lbl_1_bss_34->id, &lbl_1_bss_34->pos, &lbl_1_bss_34->dir);
    Hu3DGLightColorSet(lbl_1_bss_34->id, lbl_1_bss_34->col.r, lbl_1_bss_34->col.g, lbl_1_bss_34->col.b, lbl_1_bss_34->col.a);
}

void fn_1_139C(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 30000.0f);
    lbl_1_bss_30->rot.x = -90.0f;
    lbl_1_bss_30->rot.y = 0.0f;
    lbl_1_bss_30->rot.z = 0.0f;
    lbl_1_bss_30->target.x = 0.0f;
    lbl_1_bss_30->target.y = 0.0f;
    lbl_1_bss_30->target.z = 0.0f;
    lbl_1_bss_30->tpLvl = 0.5f;
    lbl_1_bss_30->dist = 3600.0f;
    fn_1_14C4();
}

void fn_1_14C4(void)
{
    lbl_1_bss_30->pos.x = lbl_1_bss_30->target.x + lbl_1_bss_30->dist * (cos(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_30->rot.y / 180.0));
    lbl_1_bss_30->pos.y = lbl_1_bss_30->target.y + lbl_1_bss_30->dist * -sin(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0);
    lbl_1_bss_30->pos.z = lbl_1_bss_30->target.z + lbl_1_bss_30->dist * (cos(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_30->rot.y / 180.0));
    lbl_1_bss_30->up.x = sin(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_30->rot.y / 180.0);
    lbl_1_bss_30->up.y = cos(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0);
    lbl_1_bss_30->up.z = sin(3.141592653589793 * lbl_1_bss_30->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_30->rot.y / 180.0);
    Hu3DShadowTPLvlSet(lbl_1_bss_30->tpLvl);
    Hu3DShadowPosSet(&lbl_1_bss_30->pos, &lbl_1_bss_30->up, &lbl_1_bss_30->target);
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

s32 fn_1_1970(s32 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 var_r31;
    s16 temp;
    s32 var_r29;
    s32 var_r28;

    var_r31 = 0;
    temp = (arg3 - arg2) / arg1;
    *arg0 += temp;
    if (temp != 0) {
        var_r31 = (s16) ((arg3 - *arg0) / temp);
    }
    var_r31++;
    if ((arg2 - arg3) > 0) {
        var_r29 = arg2 - arg3;
    } else {
        var_r29 = arg2 - (arg3 * -1);
    }
    temp = var_r29;
    if ((arg2 - *arg0) > 0) {
        var_r28 = arg2 - *arg0;
    } else {
        var_r28 = arg2 - (*arg0 * -1);
    }
    arg2 = var_r28;
    if (temp <= arg2) {
        *arg0 = arg3;
        var_r31 = 0;
    }
    return var_r31;
}

MGTIMER *fn_1_1A44(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1AB8(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1AE4(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1B0C(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1B44(M551Work *work, s16 arg1, s16 arg2)
{
    M551Model *model;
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
    print8(0x19, 0x88, 1.5f, lbl_1_data_458, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_486, arg2);
    return ret;
}

void fn_1_1E98(void)
{
}

void fn_1_1E9C(s16 arg0)
{
    s8 rawX;
    s8 rawY;
    s8 rawSubX;
    s8 rawSubY;
    u16 btn;
    s32 btnDown;
    s32 magX;
    s8 stkX;
    s32 magY;
    s8 stkY;
    s32 magSubX;
    s8 subX;
    s32 magSubY;
    s8 subY;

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
    print8(0x19, 0x1E, 1.5f, lbl_1_data_48E, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_4B3, CRot.x, CRot.y, CRot.z);
}

void fn_1_2354(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6D0019, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_17998 = HuMemDirectMallocNum(HEAP_HEAP, 0x20D0, HU_MEMNUM_OVL);
    lbl_1_bss_1799C[0] = Hu3DParticleCreate(anim, 0x96);
    Hu3DParticleHookSet(lbl_1_bss_1799C[0], fn_1_3D38);
    Hu3DParticleBlendModeSet(lbl_1_bss_1799C[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_1799C[0], 4);
    Hu3DModelCameraSet(lbl_1_bss_1799C[0], 1);
    Hu3DModelAttrSet(lbl_1_bss_1799C[0], 1);
    Hu3DModelAttrReset(lbl_1_bss_1799C[0], 1);
    particleP = Hu3DData[lbl_1_bss_1799C[0]].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_17998;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6D001A, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_17998 = HuMemDirectMallocNum(HEAP_HEAP, 0x20D0, HU_MEMNUM_OVL);
    lbl_1_bss_1799C[1] = Hu3DParticleCreate(anim, 0x96);
    Hu3DParticleHookSet(lbl_1_bss_1799C[1], fn_1_3D38);
    Hu3DParticleBlendModeSet(lbl_1_bss_1799C[1], 1);
    Hu3DModelLayerSet(lbl_1_bss_1799C[1], 4);
    Hu3DModelCameraSet(lbl_1_bss_1799C[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_1799C[1], 1);
    Hu3DModelAttrReset(lbl_1_bss_1799C[1], 1);
    particleP = Hu3DData[lbl_1_bss_1799C[1]].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_17998;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
}

void fn_1_2610(Vec *arg0)
{
    s16 unused = 0x10;
    f32 speed;
    f32 scale;
    Vec pos;
    s16 i;
    s16 alpha;

    speed = 0.8f;
    scale = 1.0f;

    for (i = 0; i < 12; i++) {
        pos.x = arg0->x + scale * (20.0 * sin(M_PI * (30.0f * i) / 180.0));
        pos.y = arg0->y + 10.0f * scale;
        pos.z = arg0->z + scale * (20.0 * cos(M_PI * (30.0f * i) / 180.0));
        speed = scale * (6.0f + frandmod(6));
        lbl_1_data_4D0.vel.x = speed * sin(M_PI * (30.0f * i) / 180.0);
        lbl_1_data_4D0.vel.y = 0.0f;
        lbl_1_data_4D0.vel.z = speed * cos(M_PI * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01 * frandmod(20);
        speed = scale * (20.0 + frandmod(20));
        fn_1_3B58(&lbl_1_data_4D0, 1, pos.x, pos.y, pos.z, speed);
    }
}

void fn_1_29DC(Vec *arg0)
{
    Vec pos;
    s16 n = 0x24;
    f32 step;
    f32 radius;
    f32 speed;
    s16 alpha;
    s16 i;

    step = 360.0f / n;
    for (i = 0; i < n; i++) {
        radius = 120.0f + frandmod(20);
        pos.x = arg0->x + sin(M_PI * (step * i) / 180.0) * radius;
        pos.y = 10.0f + arg0->y;
        radius = 120.0f + frandmod(20);
        pos.z = arg0->z + cos(M_PI * (step * i) / 180.0) * radius;
        speed = 3.0f + frandmod(5);
        lbl_1_data_4D0.vel.x = speed * sin(M_PI * (step * i) / 180.0);
        lbl_1_data_4D0.vel.y = frandmod(5);
        lbl_1_data_4D0.vel.z = speed * cos(M_PI * (step * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01 * frandmod(20);
        speed = 30.0f + frandmod(30);
        fn_1_3B58(&lbl_1_data_4D0, 1, pos.x, pos.y, pos.z, speed);
    }
    for (i = 0; i < n; i++) {
        radius = 80.0f + frandmod(50);
        pos.x = arg0->x + sin(M_PI * ((f32) (n / 2) + step * i) / 180.0) * radius;
        pos.y = 10.0f + arg0->y;
        radius = 80.0f + frandmod(50);
        pos.z = arg0->z + cos(M_PI * ((f32) (n / 2) + step * i) / 180.0) * radius;
        speed = 3.0f + frandmod(5);
        lbl_1_data_4D0.vel.x = speed * sin(M_PI * ((f32) (n / 2) + step * i) / 180.0);
        lbl_1_data_4D0.vel.y = frandmod(5);
        lbl_1_data_4D0.vel.z = speed * cos(M_PI * ((f32) (n / 2) + step * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01 * frandmod(20);
        speed = 30.0f + frandmod(30);
        fn_1_3B58(&lbl_1_data_4D0, 1, pos.x, pos.y, pos.z, speed);
    }
}

void fn_1_3270(Vec *arg0)
{
    Vec pos;
    s16 n0 = 0x23;
    s16 n1 = 0x14;
    s16 n2 = 0xA;
    s16 n3 = 0xA;
    s16 i;
    s16 alpha;
    f32 size;

    for (i = 0; i < n0; i++) {
        pos.x = arg0->x + (frandmod(0xDC) - 110.0f);
        pos.y = arg0->y + frandmod(0xC8);
        pos.z = 130.0f + arg0->z;
        lbl_1_data_4D0.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_4D0.vel.y = 5.0f + frandmod(10);
        lbl_1_data_4D0.vel.z = 0.0f;
        alpha = -frandmod(6) - 5;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01f * frandmod(20);
        size = 40.0f + frandmod(0x28);
        fn_1_3B58(&lbl_1_data_4D0, 0, pos.x, pos.y, pos.z, size);
    }
    for (i = 0; i < n1; i++) {
        pos.x = arg0->x + (frandmod(0xDC) - 110.0f);
        pos.y = 200.0f + arg0->y;
        pos.z = arg0->z + frandmod(0x64);
        lbl_1_data_4D0.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_4D0.vel.y = 5.0f + frandmod(10);
        lbl_1_data_4D0.vel.z = 0.0f;
        alpha = -frandmod(6) - 5;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01f * frandmod(20);
        size = 40.0f + frandmod(0x28);
        fn_1_3B58(&lbl_1_data_4D0, 0, pos.x, pos.y, pos.z, size);
    }
    for (i = 0; i < n2; i++) {
        pos.x = 100.0f + arg0->x;
        pos.y = arg0->y + frandmod(0xC8);
        pos.z = arg0->z + frandmod(0x64);
        lbl_1_data_4D0.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_4D0.vel.y = 5.0f + frandmod(10);
        lbl_1_data_4D0.vel.z = 0.0f;
        alpha = -frandmod(6) - 5;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01f * frandmod(20);
        size = 40.0f + frandmod(0x28);
        fn_1_3B58(&lbl_1_data_4D0, 0, pos.x, pos.y, pos.z, size);
    }
    for (i = 0; i < n3; i++) {
        pos.x = arg0->x - 100.0f;
        pos.y = arg0->y + frandmod(0xC8);
        pos.z = arg0->z + frandmod(0x64);
        lbl_1_data_4D0.vel.x = frandmod(4) - 2.0f;
        lbl_1_data_4D0.vel.y = 5.0f + frandmod(10);
        lbl_1_data_4D0.vel.z = 0.0f;
        alpha = -frandmod(6) - 5;
        lbl_1_data_4D0.alphaStep = alpha;
        lbl_1_data_4D0.accelY = 0.01f * frandmod(20);
        size = 40.0f + frandmod(0x28);
        fn_1_3B58(&lbl_1_data_4D0, 0, pos.x, pos.y, pos.z, size);
    }
}

s16 fn_1_3B58(M551PtclParam *arg0, s16 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3)
{
    HU3DMODEL *modelP;
    M551PtclParam *paramP;
    s16 result;
    HU3DPARTICLE *particleP;
    s16 index;
    HU3DPARTICLEDATA *particleDataP;

    result = -1;
    modelP = &Hu3DData[lbl_1_bss_1799C[arg1]];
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

void fn_1_3D38(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    M551PtclParam *paramP;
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

            if (particleDataP->scale != 0.0f) {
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

f32 fn_1_4150(void)
{
    s32 rnd;
    f32 val;

    rnd = frandmod(0xC9) - 0x64;
    val = (f32) rnd / 100.0f;
    return val;
}

void fn_1_41C8(M551Work *work, s16 arg1, Vec *arg2)
{
    memset(&lbl_1_bss_1679C, 0, sizeof(M551DebrisCtl));
    lbl_1_bss_1679C.active = 1;
    lbl_1_bss_1679C.groundStep = 1.0f;
    lbl_1_bss_1679C.mdlId[0] = work->models[arg1].modelId;
    lbl_1_bss_1679C.mdlId[1] = work->models[arg1 + 1].modelId;
    lbl_1_bss_1679C.mdlId[2] = work->models[arg1 + 2].modelId;
    lbl_1_bss_1679C.mdlId[3] = work->models[arg1 + 3].modelId;
    sprintf(lbl_1_bss_1679C.name[0], lbl_1_data_568, lbl_1_data_56B);
    sprintf(lbl_1_bss_1679C.name[1], lbl_1_data_568, lbl_1_data_577);
    sprintf(lbl_1_bss_1679C.name[2], lbl_1_data_568, lbl_1_data_583);
    sprintf(lbl_1_bss_1679C.name[3], lbl_1_data_568, lbl_1_data_58F);
    lbl_1_bss_1679C.center = *arg2;
    lbl_1_bss_1679C.delay = 10;
    lbl_1_bss_1679C.spawnNum = 1;
    lbl_1_bss_1679C.hookId = Hu3DHookFuncCreate(fn_1_5614);
    Hu3DModelCameraSet(lbl_1_bss_1679C.hookId, lbl_1_data_438[0]);
    Hu3DModelLayerSet(lbl_1_bss_1679C.hookId, 0);
}

void fn_1_43CC(void)
{
    Hu3DModelKill(lbl_1_bss_1679C.hookId);
}

void fn_1_43F8(void)
{
    f32 ang;
    s16 i;
    s16 colA;
    s16 colB;

    for (i = 0; i < 1000; i++) {
        if (lbl_1_bss_3C[i].active == 0) {
            lbl_1_bss_3C[i].active = 1;
            lbl_1_bss_3C[i].timer = frandmod(0x1E) + 0x88;
            lbl_1_bss_1679C.groundStep += 0.001f;
            lbl_1_bss_3C[i].groundOfs = lbl_1_bss_1679C.groundStep;
            lbl_1_bss_3C[i].falling = 1;
            ang = 360.0f * fn_1_4150();
            lbl_1_bss_3C[i].pos.x = lbl_1_bss_1679C.center.x + 25.0 * sin(M_PI * ang / 180.0);
            lbl_1_bss_3C[i].pos.y = lbl_1_bss_1679C.center.y;
            lbl_1_bss_3C[i].pos.z = lbl_1_bss_1679C.center.z + 25.0 * cos(M_PI * ang / 180.0);
            lbl_1_bss_3C[i].rot.x = 0.0f;
            lbl_1_bss_3C[i].rot.y = 0.0f;
            lbl_1_bss_3C[i].rot.z = 0.0f;
            lbl_1_bss_3C[i].vel.x = 0.4f * fn_1_4150();
            lbl_1_bss_3C[i].vel.y = -1.0f * (6.5f * fn_1_4150());
            if (lbl_1_bss_3C[i].vel.y > 0.0f) {
                lbl_1_bss_3C[i].vel.y *= -1.0f;
            }
            if (lbl_1_bss_3C[i].vel.y > -2.6000001f) {
                lbl_1_bss_3C[i].vel.y = -2.6000001f;
            }
            lbl_1_bss_3C[i].vel.z = 0.4f * fn_1_4150();
            lbl_1_bss_3C[i].rotVel.x = 14.0f * fn_1_4150();
            lbl_1_bss_3C[i].rotVel.y = 14.0f * fn_1_4150();
            lbl_1_bss_3C[i].rotVel.z = 14.0f * fn_1_4150();
            colA = frandmod(4);
            lbl_1_bss_3C[i].type = colA;
            lbl_1_bss_3C[i].colA[0] = lbl_1_data_508[colA][0];
            lbl_1_bss_3C[i].colA[1] = lbl_1_data_508[colA][1];
            lbl_1_bss_3C[i].colA[2] = lbl_1_data_508[colA][2];
            colB = frandmod(4);
            lbl_1_bss_3C[i].colB[0] = lbl_1_data_538[colB][0];
            lbl_1_bss_3C[i].colB[1] = lbl_1_data_538[colB][1];
            lbl_1_bss_3C[i].colB[2] = lbl_1_data_538[colB][2];
            lbl_1_bss_3C[i].alpha = 1.0f;
            lbl_1_bss_1679C.liveCnt++;
            if (lbl_1_bss_1679C.spawnCnt++ >= lbl_1_bss_1679C.spawnNum) {
                break;
            }
        }
    }
}

void fn_1_4CB0(void)
{
    f32 px;
    f32 pz;
    f32 dx;
    f32 dz;
    f32 dist;
    s16 i;
    s16 t;

    if (lbl_1_bss_1679C.active != 0) {
        for (i = 0; i < 1000; i++) {
            if (lbl_1_bss_3C[i].active != 0) {
                if (lbl_1_bss_3C[i].falling != 0) {
                    lbl_1_bss_3C[i].pos.x += lbl_1_bss_3C[i].vel.x;
                    lbl_1_bss_3C[i].pos.y += lbl_1_bss_3C[i].vel.y;
                    lbl_1_bss_3C[i].pos.z += lbl_1_bss_3C[i].vel.z;
                    lbl_1_bss_3C[i].rot.x += lbl_1_bss_3C[i].rotVel.x;
                    lbl_1_bss_3C[i].rot.y += lbl_1_bss_3C[i].rotVel.y;
                    lbl_1_bss_3C[i].rot.z += lbl_1_bss_3C[i].rotVel.z;
                }
                px = lbl_1_bss_3C[i].pos.x;
                pz = lbl_1_bss_3C[i].pos.z;
                switch (lbl_1_bss_3C[i].state) {
                    case 4:
                        break;
                    case 0:
                        if (lbl_1_bss_3C[i].pos.y <= 101.0f) {
                            if (-px + pz > -784.0f && px < 554.0f && px + pz < 784.0f && pz < 554.0f
                                && -px + pz < 784.0f && px > -554.0f && px + pz > -784.0f && pz > -554.0f) {
                                dx = lbl_1_bss_17A00->models[lbl_1_bss_179A0[lbl_1_bss_16CB4.curIdx].mdl[1]].pos.x - px;
                                dz = lbl_1_bss_17A00->models[lbl_1_bss_179A0[lbl_1_bss_16CB4.curIdx].mdl[1]].pos.z - pz;
                                dist = sqrt(dx * dx + dz * dz);
                                if (dist <= 70.0f) {
                                    lbl_1_bss_3C[i].state = 3;
                                } else {
                                    lbl_1_bss_3C[i].state = 1;
                                }
                            } else {
                                lbl_1_bss_3C[i].state = 2;
                            }
                        }
                        break;
                    case 1:
                        lbl_1_bss_3C[i].pos.y = 101.0f + lbl_1_bss_3C[i].groundOfs;
                        lbl_1_bss_3C[i].rot.x = 0.0f;
                        lbl_1_bss_3C[i].rot.z = 0.0f;
                        lbl_1_bss_3C[i].falling = 0;
                        lbl_1_bss_3C[i].state = 4;
                        break;
                    case 2:
                        if (lbl_1_bss_3C[i].pos.y <= 1.0f) {
                            lbl_1_bss_3C[i].pos.y = 1.0f + lbl_1_bss_3C[i].groundOfs;
                            lbl_1_bss_3C[i].rot.x = 0.0f;
                            lbl_1_bss_3C[i].rot.z = 0.0f;
                            lbl_1_bss_3C[i].falling = 0;
                            lbl_1_bss_3C[i].state = 4;
                        }
                        break;
                    case 3:
                        lbl_1_bss_3C[i].pos.y = 36.0f + lbl_1_bss_17A00->models[lbl_1_bss_179A0[lbl_1_bss_16CB4.curIdx].mdl[1]].pos.y;
                        lbl_1_bss_3C[i].pos.y += lbl_1_bss_3C[i].groundOfs;
                        lbl_1_bss_3C[i].rot.x = 0.0f;
                        lbl_1_bss_3C[i].rot.z = 0.0f;
                        lbl_1_bss_3C[i].falling = 0;
                        break;
                }
            }
        }
        t = lbl_1_bss_1679C.delay;
        lbl_1_bss_1679C.delay = t - 1;
        if (t <= 0 && lbl_1_bss_1679C.liveCnt < 1000) {
            lbl_1_bss_1679C.delay = frandmod(2) + 1;
            lbl_1_bss_1679C.spawnNum = 1;
            lbl_1_bss_1679C.spawnCnt = 0;
            fn_1_43F8();
        }
    }
}

void fn_1_5614(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx *mtxP;
    Mtx rotMtx;
    Mtx drawMtx;
    s16 i;

    mtxP = mtx;
    if (lbl_1_bss_1679C.active != 0) {
        Hu3DModelObjDrawInit();
        for (i = 0; i < 1000; i++) {
            if (lbl_1_bss_3C[i].active != 0) {
                PSMTXRotRad(rotMtx, 'z', 0.017453292f * lbl_1_bss_3C[i].rot.z);
                PSMTXRotRad(drawMtx, 'x', 0.017453292f * lbl_1_bss_3C[i].rot.x);
                PSMTXConcat(rotMtx, drawMtx, drawMtx);
                PSMTXRotRad(rotMtx, 'y', 0.017453292f * lbl_1_bss_3C[i].rot.y);
                PSMTXConcat(rotMtx, drawMtx, drawMtx);
                PSMTXTrans(rotMtx, lbl_1_bss_3C[i].pos.x, lbl_1_bss_3C[i].pos.y, lbl_1_bss_3C[i].pos.z);
                PSMTXConcat(rotMtx, drawMtx, drawMtx);
                PSMTXConcat(*mtxP, drawMtx, drawMtx);
                Hu3DModelTPLvlSet(lbl_1_bss_1679C.mdlId[lbl_1_bss_3C[i].type], lbl_1_bss_3C[i].alpha);
                Hu3DModelObjDraw(lbl_1_bss_1679C.mdlId[lbl_1_bss_3C[i].type], lbl_1_bss_1679C.name[lbl_1_bss_3C[i].type], drawMtx);
            }
        }
    }
}

void fn_1_5860(s16 arg0)
{
    s16 unused;
    HSFMATERIAL *matP;
    s8 *saveP;
    HU3DMODEL *modelP;
    s16 i;

    unused = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = (s8 *) (lbl_1_bss_16A84[arg0].colors = HuMemDirectMallocNum(HEAP_HEAP, modelP->hsf->materialNum * 3, HU_MEMNUM_OVL));
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        *saveP++ = matP->color[0];
        *saveP++ = matP->color[1];
        *saveP++ = matP->color[2];
    }
}

s32 fn_1_5958(s16 arg0, f32 farg0)
{
    s32 ret;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    s16 i;

    ret = 0;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    if ((lbl_1_bss_16A84[arg0].fade *= farg0) < 40.0f) {
        ret = 1;
    }
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] = matP->color[0] * farg0;
        matP->color[1] = matP->color[1] * farg0;
        matP->color[2] = matP->color[2] * farg0;
    }
    return ret;
}

void fn_1_5AC8(s16 arg0)
{
    s16 unused;
    HU3DMODEL *modelP;
    HSFMATERIAL *matP;
    u8 *saveP;
    s16 i;

    unused = 0;
    lbl_1_bss_16A84[arg0].fade = 255.0f;
    modelP = &Hu3DData[lbl_1_bss_0.pl[arg0]->actor->mdlId];
    saveP = lbl_1_bss_16A84[arg0].colors;
    for (i = 0, matP = modelP->hsf->material; i < modelP->hsf->materialNum; i++, matP++) {
        matP->color[0] = (u8) *saveP;
        saveP++;
        matP->color[1] = (u8) *saveP;
        saveP++;
        matP->color[2] = (u8) *saveP;
        saveP++;
    }
}

void fn_1_5BC4(void)
{
    lbl_1_bss_16CB4.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_5BF4(void)
{
    lbl_1_bss_16CB4.bgmId = HuAudBGMPlay(0x3E);
}

void fn_1_5C24(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_16CB4.bgmId;
    } else {
        id = lbl_1_bss_16CB4.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_5C8C(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_16CB4.bgmId;
    } else {
        id = lbl_1_bss_16CB4.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_5CEC(s16 arg0)
{
    lbl_1_bss_16CB4.fxPlaying[arg0] = 1;
    lbl_1_bss_16CB4.fxId[arg0] = HuAudFXPlay(lbl_1_data_59C[arg0]);
}

void fn_1_5D64(s16 arg0, s16 arg1, s16 arg2)
{
    lbl_1_bss_16CB4.fxPlaying[arg0] = 1;
    lbl_1_bss_16CB4.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_59C[arg0], arg1, arg2);
}

void fn_1_5DEC(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_16CB4.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_16CB4.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_16CB4.fxId[arg0], arg1);
    }
}

void fn_1_5E7C(s16 arg0)
{
    if (lbl_1_bss_16CB4.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_16CB4.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_16CB4.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_16CB4.fxId[arg0]);
    }
}

void fn_1_5F28(s16 arg0)
{
    if (lbl_1_bss_16CB4.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_16CB4.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_16CB4.fxId[arg0]) == 3)) {
        HuAudFXStop(lbl_1_bss_16CB4.fxId[arg0]);
    }
}

void fn_1_5FD4(void)
{
    HuAudAllStop();
}

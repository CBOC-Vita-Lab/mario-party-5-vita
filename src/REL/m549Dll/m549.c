#include "REL/m549Dll.h"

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
void fn_1_320(s16 mode, s16 frameNo);
void fn_1_354(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_3AC(s16 mode, s16 frameNo);
void fn_1_3D8(s16 mode, s16 frameNo);
void fn_1_404(s16 mode, s16 frameNo);
void fn_1_430(s16 mode, s16 frameNo);
void fn_1_45C(s16 mode, s16 frameNo);
void fn_1_47C(s16 mode, s16 frameNo);
void fn_1_4A8(OMOBJ *obj);
void fn_1_4AC(s16 arg0);
void fn_1_97C(s16 arg0);
void fn_1_EF4(void);
void fn_1_1124(void);
void fn_1_13FC(void);
void fn_1_1524(void);
s32 fn_1_18B0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
s32 fn_1_19D0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2);
MGTIMER *fn_1_1AEC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1);
void fn_1_1B60(MGTIMER *arg0);
s32 fn_1_1B8C(MGTIMER *arg0);
void fn_1_1BB4(MGTIMER *arg0);
s32 fn_1_1BEC(M549Work *work, s16 arg1, s16 arg2);
void fn_1_1F40(void);
void fn_1_1F44(s16 arg0);
void fn_1_23FC(void);
void fn_1_2550(Vec *pos);
void fn_1_28CC(Vec *pos, s16 mode);
s16 fn_1_2F70(M549PtclParam *param, f32 x, f32 y, f32 z, f32 scale);
void fn_1_3144(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_357C(void);
void fn_1_35AC(void);
void fn_1_35DC(s16 arg0, s16 arg1);
void fn_1_3644(s16 arg0);
void fn_1_36A4(s16 arg0);
void fn_1_3934(s16 arg0, s16 arg1);
void fn_1_3754(s16 arg0, s16 arg1, s16 arg2);
void fn_1_3814(s16 arg0, s16 arg1);
void fn_1_38A4(s16 arg0, s16 arg1);
void fn_1_39C4(s16 arg0, s16 arg1);
void fn_1_3A8C(s16 arg0);
void fn_1_3B54(void);

// game.c / stage.c / cloud.c (declared properly in m549Dll.h later)
void fn_1_11BC0(M549Work *work, M549Model *models, M549StageData *data);
void fn_1_11E0C(s16 arg0);
void fn_1_12450(s16 plNo, s32 *tbl);
void fn_1_12470(s16 plNo, s16 *tbl);
void fn_1_12494(OMOBJ *obj);
void fn_1_12A60(OMOBJ *obj);
void fn_1_12E80(OMOBJ *obj);
s32 fn_1_4EE0(M549Work *work);
s32 fn_1_4FFC(void);
s32 fn_1_50A4(void);
s32 fn_1_5184(void);
s32 fn_1_569C(void);
s32 fn_1_5788(void);
s32 fn_1_57D8(void);
void fn_1_5A00(void);
s32 fn_1_5A40(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_320,
    fn_1_354,
    fn_1_380,
    fn_1_3AC,
    fn_1_3D8,
    fn_1_404,
    fn_1_430,
    fn_1_45C,
    fn_1_47C,
};

// Per-character motion data id tables (10 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][10] = {
    { 0x8C0000, 0x8C0002, 0x8C002B, 0x8C0006, 0x8C002E, 0x8700A7, 0x8700AA, 0x8C007C, 0x8C0081, 0x8700B8 },
    { 0x330000, 0x330002, 0x33002B, 0x330006, 0x33002E, 0x2E00A7, 0x2E00AA, 0x33007C, 0x330081, 0x2E00B8 },
    { 0xB70000, 0xB70002, 0xB7002B, 0xB70006, 0xB7002E, 0xB200A7, 0xB200AA, 0xB7007C, 0xB70081, 0xB200B8 },
    { 0xED0000, 0xED0002, 0xED002B, 0xED0006, 0xED002E, 0xE800A7, 0xE800AA, 0xED007C, 0xED0081, 0xE800B8 },
    { 0xE60000, 0xE60002, 0xE6002B, 0xE60006, 0xE6002E, 0xE100A7, 0xE100AA, 0xE6007C, 0xE60081, 0xE100B8 },
    { 0x170000, 0x170002, 0x17002B, 0x170006, 0x17002E, 0x1200A7, 0x1200AA, 0x17007C, 0x170081, 0x1200B8 },
    { 0xE00000, 0xE00002, 0xE0002B, 0xE00006, 0xE0002E, 0xDB00A7, 0xDB00AA, 0xE0007C, 0xE00081, 0xDB00B8 },
    { 0x2D0000, 0x2D0002, 0x2D002B, 0x2D0006, 0x2D002E, 0x2800A7, 0x2800AA, 0x2D007C, 0x2D0081, 0x2800B8 },
    { 0xC90000, 0xC90002, 0xC9002B, 0xC90006, 0xC9002E, 0xC400A7, 0xC400AA, 0xC9007C, 0xC90081, 0xC400B8 },
    { 0xB00000, 0xB00002, 0xB0002B, 0xB00006, 0xB0002E, 0x9C00A7, 0x9C00AA, 0xB0007C, 0xB00081, 0x9C00B8 },
    { 0xB00000, 0xB00002, 0xB0002B, 0xB00006, 0xB0002E, 0x9C00A7, 0x9C00AA, 0xB0007C, 0xB00081, 0x9C00B8 },
    { 0xB00000, 0xB00002, 0xB0002B, 0xB00006, 0xB0002E, 0x9C00A7, 0x9C00AA, 0xB0007C, 0xB00081, 0x9C00B8 },
    { 0xB00000, 0xB00002, 0xB0002B, 0xB00006, 0xB0002E, 0x9C00A7, 0x9C00AA, 0xB0007C, 0xB00081, 0x9C00B8 },
};

M549StageData lbl_1_data_230 = {
    { 0x6B0000, 0x6B0001, 0x6B0002, 0x6B0003, 0x6B0004, 0x6B0005, 0x6B0006, 0x6B0007, 0x6B0009, 0x6B000A, 0x6B000B, 0x6B000C },
    { 0x6B000D, 0x6B000E },
    { 0x6B000F, 0x6B0010 },
    { 0x6B0011, 0x6B0012 },
    0x6B0013,
    { 0x6B0014, 0x6B0015 },
    0x6B0018,
};


M549CamInit lbl_1_data_288[4] = {
    { { 0.0f, 131.0f, 0.0f }, { -26.0f, 0.0f, 0.0f }, 300.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 131.0f, 0.0f }, { -26.0f, 0.0f, 0.0f }, 300.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 131.0f, 0.0f }, { -26.0f, 0.0f, 0.0f }, 1602.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_358[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

char lbl_1_data_378[] = "OBJ X:%.1f Y:%.1f Z:%.1f RX%.1f RY%.1f RZ%.1f";
char lbl_1_data_3A6[] = "OBJW %d";
char lbl_1_data_3AE[] = "CAMPOS X:%.1f Y:%.1f Z:%.1f ZOOM%.1f";
char lbl_1_data_3D3[] = "CAMROT X:%.1f Y:%.1f Z:%.1f";

M549PtclParam lbl_1_data_3F0 = {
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

s16 lbl_1_data_428[12] = { 0x845, 0x845, 0x846, 0x847, 0x848, 0x849, 0x84A, 0x84B, 0x84C, 0x84D, 0x84E, 0 };


M549Col lbl_1_bss_0;
M549Shadow *lbl_1_bss_C;
M549Light *lbl_1_bss_10;
M549Cam *lbl_1_bss_14;
M549Fx lbl_1_bss_18[10];
M549Shot lbl_1_bss_158[10];
M549Plr lbl_1_bss_3B0[2];
M549Game lbl_1_bss_580;
s16 lbl_1_bss_600[2][10];
M549Model lbl_1_bss_628[0x46]; // 0x7A8 bytes: entries 0x44 and 0x45 are the players
M549Work lbl_1_bss_DD0;
static OMOBJMAN *lbl_1_bss_15D4;
static void *lbl_1_bss_15D8;
static s16 lbl_1_bss_15DC;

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

    lbl_1_bss_15D4 = MgActorObjectSetup();
    fn_1_11BC0(&lbl_1_bss_DD0, lbl_1_bss_628, &lbl_1_data_230);
    lbl_1_bss_14 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_14, 0, 0x148);
    lbl_1_bss_10 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_10, 0, 0x3C);
    lbl_1_bss_C = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_C, 0, 0x50);
    fn_1_4AC(0);
    fn_1_4AC(1);
    fn_1_EF4();
    fn_1_13FC();
    fn_1_11E0C(1);
    fn_1_12450(0, lbl_1_data_28[lbl_1_bss_DD0.pl[0].charNo]);
    fn_1_12450(1, lbl_1_data_28[lbl_1_bss_DD0.pl[1].charNo]);
    for (i = 0; i < 2; i++) {
        fn_1_12470(i, lbl_1_bss_600[i]);
    }
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_12494);
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_12A60);
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_4A8);
    omAddObjEx(lbl_1_bss_15D4, 0x7FDA, 0, 0, -1, fn_1_12E80);
    Hu3DBGColorSet(0, 0, 0);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(3, 1);
    MgSeqModeDelaySet(2, 1);
    MgSeqModeDelaySet(2, 0x1770);
    MgSeqModeDelaySet(7, 0x1770);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_320(s16 mode, s16 frameNo)
{
    if (fn_1_4EE0(&lbl_1_bss_DD0) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_354(s16 mode, s16 frameNo)
{
    if (fn_1_4FFC() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_380(s16 mode, s16 frameNo)
{
    if (fn_1_50A4() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3AC(s16 mode, s16 frameNo)
{
    if (fn_1_5184() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3D8(s16 mode, s16 frameNo)
{
    if (fn_1_569C() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_404(s16 mode, s16 frameNo)
{
    if (fn_1_5788() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_430(s16 mode, s16 frameNo)
{
    if (fn_1_57D8() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_45C(s16 mode, s16 frameNo)
{
    fn_1_5A00();
}

void fn_1_47C(s16 mode, s16 frameNo)
{
    if (fn_1_5A40() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_4A8(OMOBJ *obj)
{
}

void fn_1_4AC(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_288[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_288[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_288[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_288[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_288[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_288[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_288[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_288[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_288[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_288[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_288[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_288[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_288[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_358[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_358[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_358[arg0], CAMF(arg0, 0x4C), 20.0f, 40000.0f, CAMF(arg0, 0x38));
    fn_1_97C(arg0);
    Center.x = lbl_1_data_288[0].target.x;
    Center.y = lbl_1_data_288[0].target.y;
    Center.z = lbl_1_data_288[0].target.z;
    CRot.x = lbl_1_data_288[0].rot.x;
    CRot.y = lbl_1_data_288[0].rot.y;
    CRot.z = lbl_1_data_288[0].rot.z;
    CZoom = lbl_1_data_288[arg0].zoom;
}

void fn_1_97C(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_358[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_EF4(void)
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
    fn_1_1124();
    Hu3DGLightStaticSet(lbl_1_bss_10->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_10->id);
}

void fn_1_1124(void)
{
    lbl_1_bss_10->pos.x = lbl_1_bss_10->target.x + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    lbl_1_bss_10->pos.y = lbl_1_bss_10->target.y + lbl_1_bss_10->dist * -sin(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0);
    lbl_1_bss_10->pos.z = lbl_1_bss_10->target.z + lbl_1_bss_10->dist * (cos(3.141592653589793 * lbl_1_bss_10->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_10->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_10->target, &lbl_1_bss_10->pos, &lbl_1_bss_10->dir);
    PSVECNormalize(&lbl_1_bss_10->dir, &lbl_1_bss_10->dir);
    Hu3DGLightPosSetV(lbl_1_bss_10->id, &lbl_1_bss_10->pos, &lbl_1_bss_10->dir);
    Hu3DGLightColorSet(lbl_1_bss_10->id, lbl_1_bss_10->col.r, lbl_1_bss_10->col.g, lbl_1_bss_10->col.b, lbl_1_bss_10->col.a);
}

void fn_1_13FC(void)
{
    Hu3DShadowCreate(30.0f, 20.0f, 40000.0f);
    lbl_1_bss_C->rot.x = -60.0f;
    lbl_1_bss_C->rot.y = 0.0f;
    lbl_1_bss_C->rot.z = 0.0f;
    lbl_1_bss_C->target.x = 0.0f;
    lbl_1_bss_C->target.y = 0.0f;
    lbl_1_bss_C->target.z = 0.0f;
    lbl_1_bss_C->tpLvl = 0.5f;
    lbl_1_bss_C->dist = 2300.0f;
    fn_1_1524();
}

void fn_1_1524(void)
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

s32 fn_1_18B0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

s32 fn_1_19D0(f32 *arg0, f32 farg0, f32 farg1, f32 farg2)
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

MGTIMER *fn_1_1AEC(s32 arg0, s32 arg1, s32 arg2, f32 farg0, f32 farg1)
{
    MGTIMER *timer;

    timer = MgTimerCreate(arg0);
    MgTimerParamSet(timer, arg1 * 0x3C, arg2 * 0x3C, 0);
    MgTimerPosSet(timer, farg0, farg1);
    return timer;
}

void fn_1_1B60(MGTIMER *arg0)
{
    MgTimerModeOnSet(arg0, 1);
}

s32 fn_1_1B8C(MGTIMER *arg0)
{
    return MgTimerDoneCheck(arg0);
}

void fn_1_1BB4(MGTIMER *arg0)
{
    MgTimerDispOff(arg0);
    MgTimerKill(arg0);
}

s32 fn_1_1BEC(M549Work *work, s16 arg1, s16 arg2)
{
    M549Model *model;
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
    print8(0x19, 0x88, 1.5f, lbl_1_data_378, model->pos.x, model->pos.y, model->pos.z, model->rot.x, model->rot.y, model->rot.z);
    print8(0x19, 0x9A, 1.5f, lbl_1_data_3A6, arg2);
    return ret;
}

void fn_1_1F40(void)
{
}

void fn_1_1F44(s16 arg0)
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
    print8(0x19, 0x1E, 1.5f, lbl_1_data_3AE, Center.x, Center.y, Center.z, CZoom);
    print8(0x19, 0x30, 1.5f, lbl_1_data_3D3, CRot.x, CRot.y, CRot.z);
}

void fn_1_23FC(void)
{
    ANIMDATA *anim;
    s16 i;
    HU3DPARTICLE *particleP;
    HU3DPARTICLEDATA *particleDataP;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x6B0008, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_15D8 = HuMemDirectMallocNum(HEAP_HEAP, 0x15E0, HU_MEMNUM_OVL);
    lbl_1_bss_15DC = Hu3DParticleCreate(anim, 0x64);
    Hu3DModelLayerSet(lbl_1_bss_15DC, 5);
    Hu3DParticleHookSet(lbl_1_bss_15DC, fn_1_3144);
    Hu3DModelCameraSet(lbl_1_bss_15DC, 1);
    Hu3DParticleBlendModeSet(lbl_1_bss_15DC, 1);
    particleP = Hu3DData[lbl_1_bss_15DC].hookData;
    particleP->emitCnt = 0;
    particleP->work = lbl_1_bss_15D8;
    particleP->count = 0;
    for (i = 0, particleDataP = particleP->data; i < particleP->maxCnt; i++, particleDataP++) {
        particleDataP->scale = 0.0f;
    }
}

void fn_1_2550(Vec *pos)
{
    Vec p;
    f32 speed;
    s16 alpha;
    s16 i;

    for (i = 0; i < 12; i++) {
        speed = 6.0f + frandmod(6);
        lbl_1_data_3F0.vel.x = speed * sin(3.141592653589793 * (30.0f * i) / 180.0);
        lbl_1_data_3F0.vel.y = 0.0f;
        lbl_1_data_3F0.vel.z = speed * cos(3.141592653589793 * (30.0f * i) / 180.0);
        alpha = -frandmod(6) - 7;
        lbl_1_data_3F0.alphaStep = alpha;
        p.x = pos->x + 20.0 * sin(3.141592653589793 * (30.0f * i) / 180.0);
        p.y = 10.0f + pos->y;
        p.z = pos->z + 20.0 * cos(3.141592653589793 * (30.0f * i) / 180.0);
        lbl_1_data_3F0.accelY = 0.01f * frandmod(20);
        speed = 20.0f + frandmod(20);
        fn_1_2F70(&lbl_1_data_3F0, p.x, p.y, p.z, speed);
    }
}

void fn_1_28CC(Vec *pos, s16 mode)
{
    Vec p;
    f32 speed;
    s16 alpha;
    s16 i;

    if (mode == 0) {
        for (i = 0; i < 0x30; i++) {
            speed = 5.0f + frandmod(5);
            lbl_1_data_3F0.vel.x = speed * sin(3.141592653589793 * (7.5f * i) / 180.0);
            lbl_1_data_3F0.vel.y = frandmod(2);
            lbl_1_data_3F0.vel.z = frandmod(10) - 5.0f;
            alpha = (f32) -frandmod(6) - 6.0f;
            lbl_1_data_3F0.alphaStep = alpha;
            p.x = pos->x + 60.0 * sin(3.141592653589793 * (7.5f * i) / 180.0);
            p.y = 5.0f + pos->y;
            p.z = (pos->z + frandmod(0x28)) - 20.0f;
            lbl_1_data_3F0.accelY = 0.01f * frandmod(20);
            speed = 10.0f + frandmod(15);
            fn_1_2F70(&lbl_1_data_3F0, p.x, p.y, p.z, speed);
        }
        return;
    }
    for (i = 0; i < 0x30; i++) {
        speed = 5.0f + frandmod(5);
        lbl_1_data_3F0.vel.x = frandmod(10) - 5.0f;
        lbl_1_data_3F0.vel.y = frandmod(2);
        lbl_1_data_3F0.vel.z = speed * sin(3.141592653589793 * (7.5f * i) / 180.0);
        alpha = (f32) -frandmod(6) - 6.0f;
            lbl_1_data_3F0.alphaStep = alpha;
        p.x = (pos->x + frandmod(0x28)) - 20.0f;
        p.y = 5.0f + pos->y;
        p.z = pos->z + 60.0 * sin(3.141592653589793 * (7.5f * i) / 180.0);
        lbl_1_data_3F0.accelY = 0.01f * frandmod(20);
        speed = 10.0f + frandmod(15);
            fn_1_2F70(&lbl_1_data_3F0, p.x, p.y, p.z, speed);
    }
}

s16 fn_1_2F70(M549PtclParam *param, f32 x, f32 y, f32 z, f32 scale)
{
    HU3DMODEL *modelP;
    M549PtclParam *paramP;
    s16 result;
    HU3DPARTICLE *particleP;
    s16 i;
    HU3DPARTICLEDATA *particleDataP;

    result = -1;
    modelP = &Hu3DData[lbl_1_bss_15DC];
    particleP = modelP->hookData;
    paramP = particleP->work;
    particleDataP = &particleP->data[particleP->emitCnt];
    for (i = particleP->emitCnt; i < particleP->maxCnt; i++, particleDataP++) {
        if (!particleDataP->scale) {
            break;
        }
    }
    if (i >= particleP->maxCnt) {
        particleDataP = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, particleDataP++) {
            if (!particleDataP->scale) {
                break;
            }
        }
    }
    if (i != particleP->maxCnt) {
        paramP[i] = *param;
        particleDataP->pos.x = x;
        particleDataP->pos.y = y;
        particleDataP->pos.z = z;
        particleDataP->vel = param->vel;
        particleDataP->color = param->colorStart;
        particleDataP->scaleBase = scale;
        particleDataP->scale = scale;
        particleDataP->parManId = 0x3C;
        particleP->emitCnt = i;
        result = i;
    }
    return result;
}

void fn_1_3144(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *particleDataP;
    M549PtclParam *paramP;
    s16 i;
    s16 color;
    s16 unused;

    paramP = particleP->work;
    unused = 0;
    particleDataP = particleP->data;
    i = 0;
    particleDataP->time = 0;
    for (; i < particleP->maxCnt; i++, particleDataP++) {
        if (particleDataP->scale > 0.0f) {
            particleDataP->vel.x *= paramP[i].speedDecay.x;
            particleDataP->vel.y *= paramP[i].speedDecay.y;
            particleDataP->vel.z *= paramP[i].speedDecay.z;
            PSVECAdd(&particleDataP->vel, &particleDataP->pos, &particleDataP->pos);
            particleDataP->vel.y += paramP[i].accelY;

            color = particleDataP->color.r + (paramP[i].colorStep * (paramP[i].colorEnd.r - paramP[i].colorStart.r));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            particleDataP->color.r = color;

            color = particleDataP->color.g + (paramP[i].colorStep * (paramP[i].colorEnd.g - paramP[i].colorStart.g));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            particleDataP->color.g = color;

            color = particleDataP->color.b + (paramP[i].colorStep * (paramP[i].colorEnd.b - paramP[i].colorStart.b));
            if (color < 0) {
                color = 0;
            } else if (color > 0xFF) {
                color = 0xFF;
            }
            particleDataP->color.b = color;

            color = particleDataP->color.a + paramP[i].alphaStep;
            if (color < 0xA) {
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
            particleDataP->parManId--;
            if (particleDataP->parManId == 0) {
                particleDataP->scale = 0.0f;
            }
        }
    }
}

void fn_1_357C(void)
{
    lbl_1_bss_580.jingleId = HuAudJinglePlay(0x83);
}

void fn_1_35AC(void)
{
    lbl_1_bss_580.bgmId = HuAudBGMPlay(0x37);
}

void fn_1_35DC(s16 arg0, s16 arg1)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_580.bgmId;
    } else {
        id = lbl_1_bss_580.jingleId;
    }
    HuAudSStreamFadeOut(id, arg1);
}

void fn_1_3644(s16 arg0)
{
    s16 id;

    if (arg0 != 0) {
        id = lbl_1_bss_580.bgmId;
    } else {
        id = lbl_1_bss_580.jingleId;
    }
    HuAudSStreamStop(id);
}

void fn_1_36A4(s16 arg0)
{
    if ((arg0 != 0 && arg0 != 1) || lbl_1_bss_580.fxPlaying[arg0] == -1) {
        lbl_1_bss_580.fxPlaying[arg0] = 1;
        lbl_1_bss_580.fxId[arg0] = HuAudFXPlay(lbl_1_data_428[arg0]);
    }
}

void fn_1_3754(s16 arg0, s16 arg1, s16 arg2)
{
    if ((arg0 != 0 && arg0 != 1) || lbl_1_bss_580.fxPlaying[arg0] == -1) {
        lbl_1_bss_580.fxPlaying[arg0] = 1;
        lbl_1_bss_580.fxId[arg0] = HuAudFXPlayVolPan(lbl_1_data_428[arg0], arg1, arg2);
    }
}

void fn_1_3814(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_580.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 2) {
        HuAudFXPanning(lbl_1_bss_580.fxId[arg0], arg1);
    }
}

void fn_1_38A4(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_580.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 2) {
        HuAudFXPitchSet(lbl_1_bss_580.fxId[arg0], arg1);
    }
}

void fn_1_3934(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_580.fxPlaying[arg0] == 1 && HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 2) {
        HuAudFXVolSet(lbl_1_bss_580.fxId[arg0], arg1);
    }
}

void fn_1_39C4(s16 arg0, s16 arg1)
{
    if (lbl_1_bss_580.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 3)) {
        lbl_1_bss_580.fxPlaying[arg0] = -1;
        HuAudFXStop(lbl_1_bss_580.fxId[arg0]);
    }
}

void fn_1_3A8C(s16 arg0)
{
    if (lbl_1_bss_580.fxPlaying[arg0] == 1
        && (HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 2 || HuAudFXStatusGet(lbl_1_bss_580.fxId[arg0]) == 3)) {
        lbl_1_bss_580.fxPlaying[arg0] = -1;
        HuAudFXStop(lbl_1_bss_580.fxId[arg0]);
    }
}

void fn_1_3B54(void)
{
    HuAudAllStop();
}

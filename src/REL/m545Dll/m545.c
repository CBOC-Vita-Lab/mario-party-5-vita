#include "REL/m545Dll.h"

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
#include "dolphin/gx.h"
#include "math.h"
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_2F0(s16 mode, s16 frameNo);
void fn_1_324(s16 mode, s16 frameNo);
void fn_1_358(s16 mode, s16 frameNo);
void fn_1_380(s16 mode, s16 frameNo);
void fn_1_3B4(s16 mode, s16 frameNo);
void fn_1_3E8(s16 mode, s16 frameNo);
void fn_1_41C(s16 mode, s16 frameNo);
void fn_1_450(s16 mode, s16 frameNo);
void fn_1_478(s16 mode, s16 frameNo);
void fn_1_4A4(OMOBJ *obj);
void fn_1_4A8(s16 arg0);
void fn_1_8C4(s16 arg0);
void fn_1_E3C(void);
void fn_1_106C(void);
void fn_1_1344(void);
void fn_1_1474(void);
void fn_1_17EC(void);
void fn_1_1980(Vec *pos);
s16 fn_1_1D4C(f32 x, f32 y, f32 z, f32 life, M545ParT *tmpl);
void fn_1_1F20(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_2338(void);
void fn_1_2368(void);
void fn_1_2398(s16 stream, s16 speed);
void fn_1_2400(s16 stream);
void fn_1_2460(s16 no);
void fn_1_24D8(s16 no, s16 vol, s16 pan);
void fn_1_2560(s16 no, s16 pan);
void fn_1_25F0(s16 no);
void fn_1_269C(void);

// game.c
s32 fn_1_26BC(M545Work *work);
s32 fn_1_2E88(M545Work *work);
s32 fn_1_2FE8(M545Work *work);
s32 fn_1_3030(M545Work *work);
s32 fn_1_3480(M545Work *work);
s32 fn_1_34EC(M545Work *work);
s32 fn_1_3538(M545Work *work);
s32 fn_1_3600(M545Work *work);
s32 fn_1_3638(void);

MGSEQ_PARAM lbl_1_data_0 = {
    0,
    0,
    fn_1_2F0,
    fn_1_324,
    fn_1_358,
    fn_1_380,
    fn_1_3B4,
    fn_1_3E8,
    fn_1_41C,
    fn_1_450,
    fn_1_478,
};

// Per-character motion data id tables (5 ids each), indexed by character number.
s32 lbl_1_data_28[0xD][5] = {
    { 0x8C0000, 0x87005B, 0x87005D, 0x87005E, 0x8C0006 },
    { 0x330000, 0x2E005B, 0x2E005D, 0x2E005E, 0x330006 },
    { 0xB70000, 0xB2005B, 0xB2005D, 0xB2005E, 0xB70006 },
    { 0xED0000, 0xE8005B, 0xE8005D, 0xE8005E, 0xED0006 },
    { 0xE60000, 0xE1005B, 0xE1005D, 0xE1005E, 0xE60006 },
    { 0x170000, 0x12005B, 0x12005D, 0x12005E, 0x170006 },
    { 0xE00000, 0xDB005B, 0xDB005D, 0xDB005E, 0xE00006 },
    { 0x2D0000, 0x28005B, 0x28005D, 0x28005E, 0x2D0006 },
    { 0xC90000, 0xC4005B, 0xC4005D, 0xC4005E, 0xC90006 },
    { 0xB00000, 0x9C005B, 0x9C005D, 0x9C005E, 0xB00006 },
    { 0xB00000, 0x9C005B, 0x9C005D, 0x9C005E, 0xB00006 },
    { 0xB00000, 0x9C005B, 0x9C005D, 0x9C005E, 0xB00006 },
    { 0xB00000, 0x9C005B, 0x9C005D, 0x9C005E, 0xB00006 },
};

s32 lbl_1_data_12C[0x13] = {
    0x67000C, 0x67000D, 0x67000E, 0x67000F, 0x670010, 0x670011, 0x670012,
    0x670000, 0x670001, 0x670002, 0x670003, 0x670004, 0x670005, 0x670006,
    0x670007, 0x670008, 0x670009, 0x67000A, 0x67000B,
};

M545CamInit lbl_1_data_178[4] = {
    { { 0.0f, 250.0f, 0.0f }, { -20.0f, 0.0f, 500.0f }, 1400.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 500.0f }, 500.0f, 1.33f, 0.0f, 0.0f, 640.0f, 480.0f, 45.0f },
};

// Camera bits used by the four cameras.
s16 lbl_1_data_248[0x10] = {
    1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000,
};

M545ParT lbl_1_data_268 = {
    0.0f,
    { 0xFF, 0xFF, 0xFF, 0xFF },
    { 0, 0, 0, 0xFF },
    { 0.0f, 2.0f, 1.0f },
    { 0.85f, 0.85f, 0.85f },
    0.2f,
    0.0f,
    1.0f,
    -3.0f,
    0.02f,
};

s16 lbl_1_data_2A0[12] = {
    0x822, 0x823, 0x824, 0x825, 0x826, 0x827, 0x828, 0x829, 0x82A, 0x82B, 0x82C, 0x82D,
};

M545Shadow *lbl_1_bss_0;
M545Light *lbl_1_bss_4;
M545Cam *lbl_1_bss_8;
M545Plr lbl_1_bss_C[2];
M545Aud lbl_1_bss_19C;
s16 lbl_1_bss_240[2][5];
M545Model lbl_1_bss_254[38];
M545Work lbl_1_bss_67C;
static OMOBJMAN *lbl_1_bss_8CC;
void *lbl_1_bss_8D0;
s16 lbl_1_bss_8D4;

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
    lbl_1_bss_8CC = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_8CC);
    fn_1_77EC(&lbl_1_bss_67C, lbl_1_bss_254, lbl_1_data_12C);
    lbl_1_bss_8 = HuMemDirectMallocNum(HEAP_HEAP, 0x148, HU_MEMNUM_OVL);
    memset(lbl_1_bss_8, 0, 0x148);
    lbl_1_bss_4 = HuMemDirectMallocNum(HEAP_HEAP, 0x3C, HU_MEMNUM_OVL);
    memset(lbl_1_bss_4, 0, 0x3C);
    lbl_1_bss_0 = HuMemDirectMallocNum(HEAP_HEAP, 0x50, HU_MEMNUM_OVL);
    memset(lbl_1_bss_0, 0, 0x50);
    fn_1_4A8(0);
    fn_1_E3C();
    fn_1_1344();
    fn_1_7A38(1);
    fn_1_7CE4(lbl_1_data_28[lbl_1_bss_67C.pl[0].charNo], lbl_1_data_28[lbl_1_bss_67C.pl[1].charNo]);
    fn_1_7D08(lbl_1_bss_240[0], lbl_1_bss_240[1]);
    fn_1_7D2C();
    fn_1_8454();
    omAddObjEx(lbl_1_bss_8CC, 0x7FDA, 0, 0, -1, fn_1_803C);
    omAddObjEx(lbl_1_bss_8CC, 0x7FDA, 0, 0, -1, fn_1_8580);
    omAddObjEx(lbl_1_bss_8CC, 0x7FDA, 0, 0, -1, fn_1_4A4);
    omAddObjEx(lbl_1_bss_8CC, 0x7FDA, 0, 0, -1, fn_1_88F0);
    Hu3DBGColorSet(0xBA, 0xF5, 0xFF);
    MgSeqCreate(&lbl_1_data_0);
    MgSeqModeDelaySet(2, 0x7D0);
    MgSeqModeDelaySet(7, 0xB4);
    MgSeqModeDelaySet(9, 0x3C);
}

void fn_1_2F0(s16 mode, s16 frameNo)
{
    if (fn_1_26BC(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_324(s16 mode, s16 frameNo)
{
    if (fn_1_2E88(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_358(s16 mode, s16 frameNo)
{
    fn_1_2FE8(&lbl_1_bss_67C);
}

void fn_1_380(s16 mode, s16 frameNo)
{
    if (fn_1_3030(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3B4(s16 mode, s16 frameNo)
{
    if (fn_1_3480(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_3E8(s16 mode, s16 frameNo)
{
    if (fn_1_34EC(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_41C(s16 mode, s16 frameNo)
{
    if (fn_1_3538(&lbl_1_bss_67C) != 0) {
        MgSeqModeNext();
    }
}

void fn_1_450(s16 mode, s16 frameNo)
{
    fn_1_3600(&lbl_1_bss_67C);
}

void fn_1_478(s16 mode, s16 frameNo)
{
    if (fn_1_3638() != 0) {
        MgSeqModeNext();
    }
}

void fn_1_4A4(OMOBJ *obj)
{
}

void fn_1_4A8(s16 arg0)
{
    CAMI(arg0, 0x00) = arg0;
    CAMF(arg0, 0x1C) = lbl_1_data_178[arg0].target.x;
    CAMF(arg0, 0x20) = lbl_1_data_178[arg0].target.y;
    CAMF(arg0, 0x24) = lbl_1_data_178[arg0].target.z;
    CAMF(arg0, 0x10) = lbl_1_data_178[arg0].rot.x;
    CAMF(arg0, 0x14) = lbl_1_data_178[arg0].rot.y;
    CAMF(arg0, 0x18) = lbl_1_data_178[arg0].rot.z;
    CAMF(arg0, 0x34) = lbl_1_data_178[arg0].zoom;
    CAMF(arg0, 0x38) = lbl_1_data_178[arg0].aspect;
    CAMF(arg0, 0x3C) = lbl_1_data_178[arg0].vpX;
    CAMF(arg0, 0x40) = lbl_1_data_178[arg0].vpY;
    CAMF(arg0, 0x44) = lbl_1_data_178[arg0].vpW;
    CAMF(arg0, 0x48) = lbl_1_data_178[arg0].vpH;
    CAMF(arg0, 0x4C) = lbl_1_data_178[arg0].fov;
    Hu3DCameraCreate(lbl_1_data_248[arg0]);
    Hu3DCameraViewportSet(lbl_1_data_248[arg0], CAMF(arg0, 0x3C), CAMF(arg0, 0x40), CAMF(arg0, 0x44), CAMF(arg0, 0x48), 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(lbl_1_data_248[arg0], CAMF(arg0, 0x4C), 20.0f, 30000.0f, CAMF(arg0, 0x38));
    fn_1_8C4(arg0);
}

void fn_1_8C4(s16 arg0)
{
    CAMF(arg0, 0x04) = CAMF(arg0, 0x1C) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x08) = CAMF(arg0, 0x20) + CAMF(arg0, 0x34) * -sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x0C) = CAMF(arg0, 0x24) + CAMF(arg0, 0x34) * (cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0));
    CAMF(arg0, 0x28) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * sin(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    CAMF(arg0, 0x2C) = cos(3.141592653589793 * CAMF(arg0, 0x10) / 180.0);
    CAMF(arg0, 0x30) = sin(3.141592653589793 * CAMF(arg0, 0x10) / 180.0) * cos(3.141592653589793 * CAMF(arg0, 0x14) / 180.0);
    Hu3DCameraPosSet(lbl_1_data_248[arg0], CAMF(arg0, 0x04), CAMF(arg0, 0x08), CAMF(arg0, 0x0C), CAMF(arg0, 0x28), CAMF(arg0, 0x2C), CAMF(arg0, 0x30), CAMF(arg0, 0x1C), CAMF(arg0, 0x20), CAMF(arg0, 0x24));
}

void fn_1_E3C(void)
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
    fn_1_106C();
    Hu3DGLightStaticSet(lbl_1_bss_4->id, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_4->id);
}

void fn_1_106C(void)
{
    lbl_1_bss_4->pos.x = lbl_1_bss_4->target.x + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * sin(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    lbl_1_bss_4->pos.y = lbl_1_bss_4->target.y + lbl_1_bss_4->dist * -sin(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0);
    lbl_1_bss_4->pos.z = lbl_1_bss_4->target.z + lbl_1_bss_4->dist * (cos(3.141592653589793 * lbl_1_bss_4->rot.x / 180.0) * cos(3.141592653589793 * lbl_1_bss_4->rot.y / 180.0));
    PSVECSubtract(&lbl_1_bss_4->target, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    PSVECNormalize(&lbl_1_bss_4->dir, &lbl_1_bss_4->dir);
    Hu3DGLightPosSetV(lbl_1_bss_4->id, &lbl_1_bss_4->pos, &lbl_1_bss_4->dir);
    Hu3DGLightColorSet(lbl_1_bss_4->id, lbl_1_bss_4->col.r, lbl_1_bss_4->col.g, lbl_1_bss_4->col.b, lbl_1_bss_4->col.a);
}

void fn_1_1344(void)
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
    fn_1_1474();
}

void fn_1_1474(void)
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

void fn_1_17EC(void)
{
    ANIMDATA *anim;
    s16 i;
    s16 j;
    HU3DPARTICLE *par;
    HU3DPARTICLEDATA *data;

    for (i = 0; i < 0x10; i++) {
        lbl_1_bss_8D4 = -1;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x670013, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_8D0 = HuMemDirectMallocNum(HEAP_HEAP, 0x2300, HU_MEMNUM_OVL);
    lbl_1_bss_8D4 = Hu3DParticleCreate(anim, 0xA0);
    Hu3DParticleHookSet(lbl_1_bss_8D4, fn_1_1F20);
    Hu3DParticleBlendModeSet(lbl_1_bss_8D4, 1);
    Hu3DModelLayerSet(lbl_1_bss_8D4, 4);
    Hu3DModelCameraSet(lbl_1_bss_8D4, 1);
    Hu3DModelAttrSet(lbl_1_bss_8D4, 1);
    Hu3DModelAttrReset(lbl_1_bss_8D4, 1);
    par = Hu3DData[lbl_1_bss_8D4].hookData;
    par->emitCnt = 0;
    par->work = lbl_1_bss_8D0;
    par->count = 0;
    for (j = 0, data = par->data; j < par->maxCnt; j++, data++) {
        data->scale = 0.0f;
    }
}

void fn_1_1980(Vec *pos)
{
    s16 size;
    Vec spawn;
    f32 speed;
    f32 scale;
    s16 i;
    s16 life;

    size = 0x10;
    speed = 0.8f;
    scale = 1.0f;
    for (i = 0; i < 0xC; i++) {
        speed = scale * (6.0 + frandmod(6));
        lbl_1_data_268.vel.x = speed * sin(3.141592653589793 * (30.0f * i) / 180.0);
        lbl_1_data_268.vel.y = 0.0f;
        lbl_1_data_268.vel.z = speed * cos(3.141592653589793 * (30.0f * i) / 180.0);
        life = -frandmod(6) - 7;
        lbl_1_data_268.alphaAdd = life;
        speed = scale * (20.0 + frandmod(0x14));
        spawn.x = pos->x + scale * (20.0 * sin(3.141592653589793 * (30.0f * i) / 180.0));
        spawn.y = pos->y + 10.0f * scale;
        spawn.z = pos->z + scale * (20.0 * cos(3.141592653589793 * (30.0f * i) / 180.0));
        lbl_1_data_268.accelY = 0.01 * frandmod(0x14);
        fn_1_1D4C(spawn.x, spawn.y, spawn.z, speed, &lbl_1_data_268);
    }
}

s16 fn_1_1D4C(f32 x, f32 y, f32 z, f32 life, M545ParT *tmpl)
{
    HU3DPARTICLEDATA *data;
    HU3DPARTICLE *par;
    s16 i;
    s16 ret;
    HU3DMODEL *model;
    M545ParT *work;

    ret = -1;
    model = &Hu3DData[lbl_1_bss_8D4];
    par = model->hookData;
    work = par->work;
    data = &par->data[par->emitCnt];
    i = par->emitCnt;
    while (i < par->maxCnt) {
        if (data->scale) {
            i++;
            data++;
        } else {
            break;
        }
    }
    if (i >= par->maxCnt) {
        data = par->data;
        i = 0;
        while (i < par->maxCnt) {
            if (data->scale) {
                i++;
                data++;
            } else {
                break;
            }
        }
    }
    if (i != par->maxCnt) {
        work[i] = *tmpl;
        data->pos.x = x;
        data->pos.y = y;
        data->pos.z = z;
        data->vel = tmpl->vel;
        data->color.r = tmpl->colStart[0];
        data->color.g = tmpl->colStart[1];
        data->color.b = tmpl->colStart[2];
        data->color.a = tmpl->colStart[3];
        data->scaleBase = life;
        data->scale = life;
        data->parManId = -1;
        par->emitCnt = i;
        ret = i;
    }
    return ret;
}

void fn_1_1F20(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *data;
    M545ParT *work;
    s16 i;
    s16 tmp;

    work = particleP->work;
    data = particleP->data;
    i = 0;
    data->time = 0;
    for (; i < particleP->maxCnt; i++, data++) {
        if (0.0f != data->scale) {
            data->vel.x *= work[i].decay.x;
            data->vel.y *= work[i].decay.y;
            data->vel.z *= work[i].decay.z;
            PSVECAdd(&data->vel, &data->pos, &data->pos);
            data->vel.y += work[i].accelY;
            tmp = (f32) data->color.r + work[i].colRate * (f32) (work[i].colEnd[0] - work[i].colStart[0]);
            if (tmp < 0) {
                tmp = 0;
            } else if (tmp > 0xFF) {
                tmp = 0xFF;
            }
            data->color.r = tmp;
            tmp = (f32) data->color.g + work[i].colRate * (f32) (work[i].colEnd[1] - work[i].colStart[1]);
            if (tmp < 0) {
                tmp = 0;
            } else if (tmp > 0xFF) {
                tmp = 0xFF;
            }
            data->color.g = tmp;
            tmp = (f32) data->color.b + work[i].colRate * (f32) (work[i].colEnd[2] - work[i].colStart[2]);
            if (tmp < 0) {
                tmp = 0;
            } else if (tmp > 0xFF) {
                tmp = 0xFF;
            }
            data->color.b = tmp;
            tmp = (f32) data->color.a + work[i].alphaAdd;
            if (tmp < 1) {
                data->scale = 0.0f;
            }
            data->color.a = tmp;
            if (data->scale) {
                data->scale = data->scaleBase;
                data->scaleBase += work[i].scaleAdd;
                if (data->scaleBase <= 0.01f) {
                    data->scale = 0.0f;
                }
            }
            data->time++;
        }
    }
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * 0x44);
}

void fn_1_2338(void)
{
    lbl_1_bss_19C.jingle = HuAudJinglePlay(0x83);
}

void fn_1_2368(void)
{
    lbl_1_bss_19C.bgm = HuAudBGMPlay(0x3B);
}

void fn_1_2398(s16 stream, s16 speed)
{
    s16 id;

    if (stream != 0) {
        id = lbl_1_bss_19C.bgm;
    } else {
        id = lbl_1_bss_19C.jingle;
    }
    HuAudSStreamFadeOut(id, speed);
}

void fn_1_2400(s16 stream)
{
    s16 id;

    if (stream != 0) {
        id = lbl_1_bss_19C.bgm;
    } else {
        id = lbl_1_bss_19C.jingle;
    }
    HuAudSStreamStop(id);
}

void fn_1_2460(s16 no)
{
    lbl_1_bss_19C.fxOn[no] = 1;
    lbl_1_bss_19C.fx[no] = HuAudFXPlay(lbl_1_data_2A0[no]);
}

void fn_1_24D8(s16 no, s16 vol, s16 pan)
{
    lbl_1_bss_19C.fxOn[no] = 1;
    lbl_1_bss_19C.fx[no] = HuAudFXPlayVolPan(lbl_1_data_2A0[no], vol, pan);
}

void fn_1_2560(s16 no, s16 pan)
{
    if (lbl_1_bss_19C.fxOn[no] == 1 && HuAudFXStatusGet(lbl_1_bss_19C.fx[no]) == 2) {
        HuAudFXPanning(lbl_1_bss_19C.fx[no], pan);
    }
}

void fn_1_25F0(s16 no)
{
    if (lbl_1_bss_19C.fxOn[no] == 1 && (HuAudFXStatusGet(lbl_1_bss_19C.fx[no]) == 2 || HuAudFXStatusGet(lbl_1_bss_19C.fx[no]) == 3)) {
        HuAudFXStop(lbl_1_bss_19C.fx[no]);
    }
}

void fn_1_269C(void)
{
    HuAudAllStop();
}

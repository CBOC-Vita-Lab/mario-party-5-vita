#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/charman.h"

#include "REL/m550dll.h"

#include "datanum/char.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Stage (stage.c)
void fn_1_4E8C(M550Work *work, M550Slot *slots, s32 *modelIds);
void fn_1_50D8(s32 arg0);
void fn_1_58F4(M550F8 *arg0, M550F8 *arg1);
void fn_1_5918(void *arg0, void *arg1);
void fn_1_593C(void);
void fn_1_5BD8(OMOBJ *obj);
void fn_1_6094(void);
void fn_1_61E8(OMOBJ *obj);
void fn_1_65AC(OMOBJ *obj);

// Game (game.c)
void fn_1_1C84(void);
void fn_1_1D88(void);
void fn_1_1DCC(void);
void fn_1_1E38(void);
void fn_1_235C(void);
void fn_1_2360(void);
void fn_1_2364(void);
void fn_1_2618(void);
void fn_1_2670(void);
void fn_1_2D98(void);
void fn_1_3088(void);
void fn_1_3174(void);
void fn_1_3324(void);

void ObjectSetup(void);
void fn_1_131C(void);
void fn_1_198(s16 mode, s16 frameNo);
void fn_1_6B4(s16 mode, s16 frameNo);
void fn_1_6F8(s16 mode, s16 frameNo);
void fn_1_750(s16 mode, s16 frameNo);
void fn_1_794(s16 mode, s16 frameNo);
void fn_1_7FC(s16 mode, s16 frameNo);
void fn_1_840(s16 mode, s16 frameNo);
void fn_1_8A0(s16 mode, s16 frameNo);
void fn_1_910(s16 mode, s16 frameNo);
void fn_1_914(OMOBJ *obj);
void fn_1_984(s32 slotNo, f32 alpha);
void fn_1_A00(s32 playerNo, Point3d *pos, Point3d *rot);
void fn_1_B5C(s32 playerNo);
void fn_1_D64(void);
void fn_1_F7C(void);
void fn_1_10BC(s32 playerNo);
void fn_1_11F0(M550Slot *slot);


// Joint motion data ids of the two hook models (used by stage.c).
s32 lbl_1_data_0[2] = { 0x6C003C, 0x6C003D };

// Model ids used by the slot table.
static s32 lbl_1_data_8[0x3C] = {
    0x6C0000,
    0x6C0001,
    0x6C0002,
    0x6C0003,
    0x6C0004,
    0x6C0005,
    0x6C0006,
    0x6C0007,
    0x6C0008,
    0x6C0009,
    0x6C000A,
    0x6C000B,
    0x6C000C,
    0x6C000D,
    0x6C000E,
    0x6C000F,
    0x6C0010,
    0x6C0011,
    0x6C0012,
    0x6C0013,
    0x6C0014,
    0x6C0015,
    0x6C0016,
    0x6C0017,
    0x6C0018,
    0x6C0019,
    0x6C001A,
    0x6C001B,
    0x6C001C,
    0x6C001D,
    0x6C001E,
    0x6C001F,
    0x6C0020,
    0x6C0021,
    0x6C0022,
    0x6C0023,
    0x6C0024,
    0x6C0025,
    0x6C0026,
    0x6C0027,
    0x6C0028,
    0x6C0029,
    0x6C002A,
    0x6C002B,
    0x6C002C,
    0x6C002D,
    0x6C002E,
    0x6C002F,
    0x6C0030,
    0x6C0031,
    0x6C0032,
    0x6C0033,
    0x6C0034,
    0x6C0035,
    0x6C0036,
    0x6C0037,
    0x6C0038,
    0x6C0039,
    0x6C003A,
    0x6C003B,
};

static M550F8 lbl_1_data_F8[0xD] = {
    { 0x008700AC, 0x008700AD, 0x008C0060, 0x008C0080, 0x008C007D },
    { 0x002E00AC, 0x002E00AD, 0x00330060, 0x00330080, 0x0033007D },
    { 0x00B200AC, 0x00B200AD, 0x00B70060, 0x00B70080, 0x00B7007D },
    { 0x00E800AC, 0x00E800AD, 0x00ED0060, 0x00ED0080, 0x00ED007D },
    { 0x00E100AC, 0x00E100AD, 0x00E60060, 0x00E60080, 0x00E6007D },
    { 0x001200AC, 0x001200AD, 0x00170060, 0x00170080, 0x0017007D },
    { 0x00DB00AC, 0x00DB00AD, 0x00E00060, 0x00E00080, 0x00E0007D },
    { 0x002800AC, 0x002800AD, 0x002D0060, 0x002D0080, 0x002D007D },
    { 0x00C400AC, 0x00C400AD, 0x00C90060, 0x00C90080, 0x00C9007D },
    { 0x009C00AC, 0x009C00AD, 0x00B00060, 0x00B00080, 0x00B0007D },
    { 0x009C00AC, 0x009C00AD, 0x00B00060, 0x00B00080, 0x00B0007D },
    { 0x009C00AC, 0x009C00AD, 0x00B00060, 0x00B00080, 0x00B0007D },
    { 0x009C00AC, 0x009C00AD, 0x00B00060, 0x00B00080, 0x00B0007D },
};

MGTIMER *lbl_1_bss_0;
M550Pick lbl_1_bss_4[2];
static u8 lbl_1_bss_24[0x14];
M550Cam lbl_1_bss_38;
M550Slot lbl_1_bss_A8[0xB7];
M550Work lbl_1_bss_14AC;

static void (*lbl_1_data_224[3])(void) = { fn_1_1C84, fn_1_1D88, fn_1_1DCC };
static void (*lbl_1_data_230[3])(void) = { fn_1_1E38, fn_1_235C, fn_1_2360 };
static void (*lbl_1_data_23C[5])(void) = { fn_1_2670, fn_1_2D98, fn_1_3088, fn_1_3174, fn_1_3324 };

static MGSEQ_PARAM lbl_1_data_1FC = {
    0,
    0,
    fn_1_198,
    fn_1_6B4,
    fn_1_6F8,
    fn_1_750,
    fn_1_794,
    fn_1_7FC,
    fn_1_840,
    fn_1_8A0,
    fn_1_910,
};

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

    for (i = 0; i < 0xB7; i++) {
        lbl_1_bss_A8[i].model = -1;
    }
    fn_1_4E8C(&lbl_1_bss_14AC, lbl_1_bss_A8, lbl_1_data_8);
    lbl_1_bss_14AC.objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_14AC.objMan);
    omAddObjEx(lbl_1_bss_14AC.objMan, 0x7FDA, 0, 0, -1, omOutView);
    omAddObjEx(lbl_1_bss_14AC.objMan, 0x7FDA, 0, 0, -1, fn_1_5BD8);
    MgSeqCreate(&lbl_1_data_1FC);
}

void fn_1_198(s16 mode, s16 frameNo)
{
    Point3d pos;
    Point3d up;
    Point3d target;

    fn_1_50D8(2);
    fn_1_58F4(&lbl_1_data_F8[lbl_1_bss_14AC.player[0].idx], &lbl_1_data_F8[lbl_1_bss_14AC.player[1].idx]);
    fn_1_5918(lbl_1_bss_24, lbl_1_bss_24 + 0xA);
    fn_1_593C();
    fn_1_6094();
    omAddObjEx(lbl_1_bss_14AC.objMan, 0x7FDA, 0, 0, -1, fn_1_61E8);
    fn_1_131C();
    Center.x = 0.0f;
    Center.y = 1000.0f;
    Center.z = 100.0f;
    CRot.x = -90.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 4000.0f;
    lbl_1_bss_38.unk1C = 0.0f;
    lbl_1_bss_38.unk20 = 1150.0f;
    lbl_1_bss_38.unk24 = 0.0f;
    lbl_1_bss_38.unk28 = -10.0f;
    lbl_1_bss_38.unk2C = 0.0f;
    lbl_1_bss_38.unk30 = 0.0f;
    lbl_1_bss_38.unk34 = 700.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 100000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0U, 0U, 0x280U, 0x1E0U);
    {
        s16 light;
        light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFFU, 0xFFU, 0xFFU);
        Hu3DGLightInfinitytSet(light);
        Hu3DGLightStaticSet(light, 1);
    }
    omAddObjEx(lbl_1_bss_14AC.objMan, 0x7FDA, 0, 0, -1, fn_1_914);
    Hu3DBGColorSet(0U, 0U, 0U);
    Hu3DShadowCreate(45.0f, 20.0f, 15000.0f);
    pos.x = 0.0f;
    pos.y = 1200.0f;
    pos.z = 600.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    Hu3DShadowTPLvlSet(0.5f);
    Hu3DShadowPosSet(&pos, &up, &target);
    lbl_1_bss_14AC.mot[0].motReq = 0;
    lbl_1_bss_14AC.mot[0].speedReq = 1.0f;
    lbl_1_bss_14AC.mot[0].timeReq = 0.0f;
    lbl_1_bss_14AC.mot[0].attrReq = 0x40000001;
    lbl_1_bss_14AC.mot[1].motReq = 0;
    lbl_1_bss_14AC.mot[1].speedReq = 1.0f;
    lbl_1_bss_14AC.mot[1].timeReq = 0.0f;
    lbl_1_bss_14AC.mot[1].attrReq = 0x40000001;
    Hu3DFogClear();
    MgSeqModeDelaySet((s16) (mode + 1), -1);
    omAddObjEx(lbl_1_bss_14AC.objMan, 0x7FDA, 0, 0, -1, fn_1_65AC);
    MgSeqModeNext();
}

void fn_1_6B4(s16 mode, s16 frameNo)
{
    lbl_1_data_224[lbl_1_bss_14AC.ctr[0]]();
}

void fn_1_6F8(s16 mode, s16 frameNo)
{
    lbl_1_bss_14AC.ctr[0] = 0;
    lbl_1_bss_14AC.ctr[1] = 0;
    MgSeqModeDelaySet((s16) (mode + 1), -1);
    fn_1_D64();
}

void fn_1_750(s16 mode, s16 frameNo)
{
    lbl_1_data_230[lbl_1_bss_14AC.ctr[0]]();
}

void fn_1_794(s16 mode, s16 frameNo)
{
    MgSeqModeDelaySet((s16) (mode + 1), -1);
    if (lbl_1_bss_14AC.ctr[0] != 0) {
        fn_1_2618();
    } else {
        fn_1_2364();
    }
    MgSeqModeDelaySet((s16) (mode + 1), -1);
}

void fn_1_7FC(s16 mode, s16 frameNo)
{
    lbl_1_data_23C[lbl_1_bss_14AC.ctr[0]]();
}

void fn_1_840(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_14AC.ctr[0] != 0) {
        CZoom += 5.0f;
    }
    fn_1_D64();
    MgSeqModeNext();
}

void fn_1_8A0(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_14AC.ctr[0] != 0) {
        CZoom += 5.0f;
    }
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
    fn_1_D64();
}

void fn_1_910(s16 mode, s16 frameNo)
{
}

void fn_1_914(OMOBJ *obj)
{
    M550Slot *slot;
    s32 i;

    slot = lbl_1_bss_A8;
    for (i = 0; i < 0xB7; i++, slot++) {
        if (slot->model >= 0) {
            Hu3DModelPosSetV(slot->model, &slot->pos);
            Hu3DModelRotSetV(slot->model, &slot->rot);
        }
    }
}

void fn_1_984(s32 slotNo, f32 alpha)
{
    HU3DMODEL *model;
    HSFMATERIAL *mat;
    HSFDATA *hsf;
    s32 i;

    model = &Hu3DData[lbl_1_bss_14AC.slots[slotNo].model];
    hsf = model->hsf;
    mat = hsf->material;
    for (i = 0; i < model->hsf->materialNum; i++, mat++) {
        mat->invAlpha = alpha;
    }
}

void fn_1_A00(s32 playerNo, Point3d *pos, Point3d *rot)
{
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    M550Slot *slot;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    for (i = 0; i < 0x1E; i++) {
        slot = &lbl_1_bss_A8[6 + (playerNo * 0x1E) + i];
        if (slot->model != 0) {
            Hu3DModelPosSet(slot->model, x, y, z);
            slot->pos.x = x;
            slot->pos.y = y;
            slot->pos.z = z;
            slot->rot.x = rot->x;
            slot->rot.y = rot->y;
            slot->rot.z = rot->z;
        }
    }
    for (i = 0; i < 0xB; i++) {
        slot = &lbl_1_bss_A8[0x7E + (playerNo * 0xB) + i];
        if (slot->model != 0) {
            Hu3DModelPosSet(slot->model, x, y, z);
            slot->pos.x = x;
            slot->pos.y = y;
            slot->pos.z = z;
            slot->rot.x = rot->x;
            slot->rot.y = rot->y;
            slot->rot.z = rot->z;
        }
    }
}

void fn_1_B5C(s32 playerNo)
{
    Point3d pos;
    Point3d rot;
    Mtx mtx2;
    Mtx mtx;
    f32 z;
    f32 y;
    f32 x;
    s32 i;
    M550Slot *slot;

    PSMTXIdentity(mtx);
    Hu3DModelObjPosGet(lbl_1_bss_14AC.slots[playerNo + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[playerNo].charNo, 1, 4), &pos);
    Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[playerNo + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[playerNo].charNo, 1, 4), mtx2);
    PSMTXConcat(mtx2, mtx, mtx2);
    Hu3DMtxRotGet(mtx2, &rot);
    x = pos.x;
    y = pos.y;
    z = pos.z;
    for (i = 0; i < 0x1E; i++) {
        slot = &lbl_1_bss_A8[6 + (playerNo * 0x1E) + i];
        if (slot->model != 0) {
            Hu3DModelPosSet(slot->model, x, y, z);
            slot->pos.x = x;
            slot->pos.y = y;
            slot->pos.z = z;
            slot->rot.x = rot.x;
            slot->rot.y = rot.y;
            slot->rot.z = rot.z;
        }
    }
    for (i = 0; i < 0xB; i++) {
        slot = &lbl_1_bss_A8[0x7E + (playerNo * 0xB) + i];
        if (slot->model != 0) {
            Hu3DModelPosSet(slot->model, x, y, z);
            slot->pos.x = x;
            slot->pos.y = y;
            slot->pos.z = z;
            slot->rot.x = rot.x;
            slot->rot.y = rot.y;
            slot->rot.z = rot.z;
        }
    }
}

void fn_1_D64(void)
{
    Point3d rot;
    Point3d pos;
    Mtx mtx;
    Mtx mtx2;
    f32 z;
    f32 y;
    f32 x;
    s32 playerNo;
    s32 i;
    M550Slot *slot;

    for (playerNo = 0; playerNo < 2; playerNo++) {
        PSMTXIdentity(mtx);
        Hu3DModelObjPosGet(lbl_1_bss_14AC.slots[playerNo + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[playerNo].charNo, 1, 4), &pos);
        Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[playerNo + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[playerNo].charNo, 1, 4), mtx2);
        PSMTXConcat(mtx2, mtx, mtx2);
        Hu3DMtxRotGet(mtx2, &rot);
        x = pos.x;
        y = pos.y;
        z = pos.z;
        for (i = 0; i < 0x1E; i++) {
            slot = &lbl_1_bss_A8[6 + (playerNo * 0x1E) + i];
            if (slot->model != 0) {
                Hu3DModelPosSet(slot->model, x, y, z);
                slot->pos.x = x;
                slot->pos.y = y;
                slot->pos.z = z;
                slot->rot.x = rot.x;
                slot->rot.y = rot.y;
                slot->rot.z = rot.z;
            }
        }
        for (i = 0; i < 0xB; i++) {
            slot = &lbl_1_bss_A8[0x7E + (playerNo * 0xB) + i];
            if (slot->model != 0) {
                Hu3DModelPosSet(slot->model, x, y, z);
                slot->pos.x = x;
                slot->pos.y = y;
                slot->pos.z = z;
                slot->rot.x = rot.x;
                slot->rot.y = rot.y;
                slot->rot.z = rot.z;
            }
        }
    }
}

void fn_1_F7C(void)
{
    Point3d pos;
    Point3d rot;
    Mtx mtx2;
    Mtx mtx;
    s32 i;

    for (i = 0; i < 2; i++) {
        PSMTXIdentity(mtx);
        Hu3DModelObjPosGet(lbl_1_bss_14AC.slots[i + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[i].charNo, 1, 4), &pos);
        Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[i + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[i].charNo, 1, 4), mtx2);
        PSMTXConcat(mtx2, mtx, mtx2);
        Hu3DMtxRotGet(mtx2, &rot);
        lbl_1_bss_14AC.unk148[i * 2] = pos;
        lbl_1_bss_14AC.unk148[(i * 2) + 1] = rot;
    }
}

void fn_1_10BC(s32 playerNo)
{
    Point3d pos;
    M550Slot *slot;

    Hu3DModelObjPosGet(lbl_1_bss_14AC.slots[playerNo + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[playerNo].charNo, 1, 4), &pos);
    slot = &lbl_1_bss_A8[playerNo + 0x95];
    Hu3DModelAttrReset(slot->model, 1U);
    Hu3DMotionSpeedSet(slot->model, 3.0f);
    pos.z += 80.0f;
    pos.x = pos.x + (f32) (0x1E - (playerNo * 0x3C));
    pos.y += 20.0f;
    slot->pos = pos;
    Hu3DModelPosSetV(slot->model, &slot->pos);
}

void fn_1_11F0(M550Slot *slot)
{
    Hu3DModelAttrSet(slot->model, 1U);
    Hu3DModelPosSet(slot->model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(slot->model, 0.0f, 0.0f, 0.0f);
    slot->pos.x = 0.0f;
    slot->pos.y = 0.0f;
    slot->pos.z = 0.0f;
    slot->rot.x = 0.0f;
    slot->rot.y = 0.0f;
    slot->rot.z = 0.0f;
    Hu3DModelCameraSet(slot->model, 1U);
    Hu3DMotionTimeSet(slot->model, 0.0f);
    Hu3DMotionSpeedSet(slot->model, 0.0f);
    Hu3DModelAttrReset(slot->model, 1U);
}

void fn_1_131C(void)
{
    s32 i;
    s32 j;
    M550Slot *slot;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x1E; j++) {
            slot = &lbl_1_bss_A8[6 + (i * 0x1E) + j];
            slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[j + 2], 0x10000000, HEAP_MODEL));
            fn_1_11F0(slot);
        }
        for (j = 0; j < 0x1E; j++) {
            slot = &lbl_1_bss_A8[0x42 + (i * 0x1E) + j];
            slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[0x20], 0x10000000, HEAP_MODEL));
            fn_1_11F0(slot);
            Hu3DMotionTimeSet(slot->model, 0.0f);
            Hu3DMotionSpeedSet(slot->model, 1.0f);
            Hu3DModelAttrSet(slot->model, 1U);
            Hu3DModelLayerSet(slot->model, 3);
        }
        for (j = 0; j < 0xB; j++) {
            slot = &lbl_1_bss_A8[0x7E + (i * 0xB) + j];
            slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[j + 0x21], 0x10000000, HEAP_MODEL));
            fn_1_11F0(slot);
            Hu3DMotionTimeSet(slot->model, 0.0f);
            Hu3DMotionSpeedSet(slot->model, 0.0f);
            Hu3DModelLayerSet(slot->model, 2);
        }
        slot = &lbl_1_bss_A8[i + 4];
        slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[0x2C], 0x10000000, HEAP_MODEL));
        fn_1_11F0(slot);
        Hu3DMotionTimeSet(slot->model, 0.0f);
        Hu3DModelLayerSet(slot->model, 5);
        Hu3DMotionSpeedSet(slot->model, 0.0f);
        Hu3DModelHookSet(lbl_1_bss_A8[i + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[i].charNo, 1, 0), slot->model);
        slot = &lbl_1_bss_A8[i + 0x95];
        slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[0x2E], 0x10000000, HEAP_MODEL));
        fn_1_11F0(slot);
        Hu3DMotionTimeSet(slot->model, 0.0f);
        Hu3DModelLayerSet(slot->model, 4);
        Hu3DMotionSpeedSet(slot->model, 0.0f);
        Hu3DModelAttrSet(slot->model, 1U);
    }
    slot = &lbl_1_bss_A8[0x94];
    slot->model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_8[0x2D], 0x10000000, HEAP_MODEL));
    fn_1_11F0(slot);
    Hu3DMotionTimeSet(slot->model, 0.0f);
    Hu3DMotionSpeedSet(slot->model, 1.0f);
    Hu3DModelLayerSet(slot->model, 4);
    Hu3DModelAttrSet(slot->model, 1U);
}

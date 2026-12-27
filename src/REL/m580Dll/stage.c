#include "REL/m580Dll.h"

#include "game/mg/seqman.h"

void fn_1_83FC(OMOBJ *obj);
void fn_1_86D4(OMOBJ *obj);
void fn_1_8710(OMOBJ *obj);
void fn_1_87A4(OMOBJ *obj);
BOOL fn_1_89A8(s32 idx, Vec *pos, float *rotY);

static char lbl_1_data_298[5][10] = { "wall", "post_R", "post_L", "post_R_C", "post_L_C" };
static s32 lbl_1_data_2CC[5] = { 12, 8, 8, 4, 4 };
static char lbl_1_data_2E0[6][8] = { "1p", "2p", "3p", "4p", "k_red", "k_blue" };

OMOBJ *lbl_1_bss_B0;

void fn_1_83FC(OMOBJ *obj)
{
    M580StageWork *work = obj->data;
    HU3DMODELID mdlId;
    HSFOBJECT *hsfObj;
    M580Collider *collider;
    s32 i;

    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860000, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[0] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 6);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860001, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[1] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 4);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860002, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[2] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 3);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860003, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[3] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 2);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860004, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[4] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 0);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860005, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[5] = mdlId;
    Hu3DModelLayerSet(mdlId, 4);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860006, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[6] = mdlId;
    Hu3DModelLayerSet(mdlId, 1);
    Hu3DZClearLayerSet(1);
    Hu3DBGColorSet(0xB2, 0xB2, 0xB2);
    fn_1_8710(obj);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860010, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[9] = mdlId;
    Hu3DModelAttrSet(mdlId, 1);
    for (i = 0; i < M580_STAGE_WALL_MAX; i++) {
        hsfObj = Hu3DModelObjPtrGet(mdlId, lbl_1_data_298[i]);
        if (hsfObj != NULL) {
            collider = &work->wall[i];
            collider->flags = 1;
            collider->mask = lbl_1_data_2CC[i];
            collider->shape = 3;
            collider->id = i;
            collider->kind = 10;
            collider->user = obj;
            collider->callback = NULL;
            collider->hitCallback = NULL;
            fn_1_1229C(collider, hsfObj);
            fn_1_122D0(collider);
            fn_1_11E3C(collider);
        }
    }
    obj->objFunc = fn_1_86D4;
}

void fn_1_86D4(OMOBJ *obj)
{
    fn_1_87A4(obj);
    obj->work[0] = obj->work[0] + 1;
}

void fn_1_8710(OMOBJ *obj)
{
    M580StageWork *work = obj->data;
    HU3DMODELID mdlId;

    work->state = 0;
    work->timer = 0;
    work->anim = -1;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860008, HU_MEMNUM_OVL, HEAP_MODEL));
    obj->mdlId[7] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 2);
}

void fn_1_87A4(OMOBJ *obj)
{
    M580StageWork *work = obj->data;
    HU3DMODELID mdlId = obj->mdlId[7];
    s32 anim = 0;

    switch (work->state) {
        case 0:
            if (MgSeqModeGet() == 5) {
                work->state++;
        case 1:
                if (fn_1_D544() == 0) {
                    work->state++;
        case 2:
                    if (fn_1_D544() != 0) {
                        work->state++;
                        work->timer = 0;
        case 3:
                        if (MgSeqModeGet() == 5) {
                            anim = fn_1_D7B8() + 1;
                            if (!(++work->timer < 180.0)) {
                                work->state = 0;
                            }
                        }
                    }
                }
            }
            break;
    }
    if (work->anim != anim) {
        work->anim = anim;
        switch (anim) {
            case 0:
                Hu3DMotionStartEndSet(mdlId, 0.0f, 120.0f);
                Hu3DMotionTimeSet(mdlId, 0.0f);
                return;
            case 1:
                Hu3DMotionStartEndSet(mdlId, 120.0f, 180.0f);
                Hu3DMotionTimeSet(mdlId, 120.0f);
                return;
            case 2:
                Hu3DMotionStartEndSet(mdlId, 180.0f, Hu3DMotionMaxTimeGet(mdlId));
                Hu3DMotionTimeSet(mdlId, 180.0f);
                break;
        }
    }
}

BOOL fn_1_89A8(s32 idx, Vec *pos, float *rotY)
{
    OMOBJ *stage = lbl_1_bss_B0;
    HU3DMODELID mdlId = stage->mdlId[5];
    HSFOBJECT *hsfObj = Hu3DModelObjPtrGet(mdlId, lbl_1_data_2E0[idx]);

    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.curr.pos.x;
        pos->y = hsfObj->mesh.curr.pos.y;
        pos->z = hsfObj->mesh.curr.pos.z;
        *rotY = 90.0 + hsfObj->mesh.curr.rot.y;
    }
    return Hu3DMotionEndCheck(mdlId) == 0;
}

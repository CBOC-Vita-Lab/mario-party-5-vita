#include "game/audio.h"
#include "game/data.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/mg/seqman.h"
#include "string.h"

#include "REL/m514Dll.h"

void fn_1_4348(OMOBJ *obj);
void fn_1_4358(OMOBJ *obj);
void fn_1_435C(void);
void fn_1_45D4(HUPROCESS *process, M514ObjDef *def);
void fn_1_48B0(OMOBJ *obj);
void fn_1_4A4C(OMOBJ *obj);
void fn_1_4C40(OMOBJ *obj);

M514MotDef lbl_1_data_300[2] = {
    { 0x480007, 0.2f, 0x40000001 },
    { 0x480008, 0.2f, 0x40000001 },
};
M514MotDef lbl_1_data_318[2] = {
    { 0x48000A, 0.2f, 0x40000001 },
    { 0x48000B, 0.2f, 0x40000001 },
};
M514MotDef lbl_1_data_330[2] = {
    { 0x48000D, 0.2f, 0x40000001 },
    { 0x48000E, 0.2f, 0x40000001 },
};
M514MotDef lbl_1_data_348[2] = {
    { 0x480010, 0.2f, 0x40000001 },
    { 0x480011, 0.2f, 0x40000001 },
};
M514MotDef lbl_1_data_360[2] = {
    { 0x480014, 0.2f, 0x40000001 },
    { 0x480015, 0.2f, 0x40000001 },
};

Vec lbl_1_data_378 = { -1500.0f, 70.0f, -400.0f };
Vec lbl_1_data_384 = { -500.0f, 70.0f, -400.0f };
Vec lbl_1_data_390 = { 500.0f, 70.0f, -400.0f };
Vec lbl_1_data_39C = { 1500.0f, 70.0f, -400.0f };
Vec lbl_1_data_3A8 = { 2500.0f, 70.0f, -400.0f };

M514ObjDef lbl_1_data_3B4[6] = {
    { 0, 0, 0x480006, lbl_1_data_300, &lbl_1_data_378, 0.0f, fn_1_4A4C },
    { 1, 1, 0x480009, lbl_1_data_318, &lbl_1_data_384, 0.0f, fn_1_4A4C },
    { 2, 2, 0x48000C, lbl_1_data_330, &lbl_1_data_390, 0.0f, fn_1_4A4C },
    { 3, 3, 0x48000F, lbl_1_data_348, &lbl_1_data_39C, 0.0f, fn_1_4A4C },
    { 4, 4, 0x480013, lbl_1_data_360, &lbl_1_data_3A8, 0.0f, fn_1_4A4C },
    { -1, 0, 0, NULL, NULL, 0.0f, NULL },
};
s32 lbl_1_data_45C[5] = { 0x480018, 0x48001B, 0x48001C, 0x48001D, 0x48001E };
char lbl_1_data_470[8] = "obj12";

s16 lbl_1_bss_88[0x20];
s16 lbl_1_bss_C8[0x20];
s32 lbl_1_bss_108[0x20];
s32 lbl_1_bss_188[0x20];
OMOBJ *lbl_1_bss_208;

void fn_1_4270(HUPROCESS *process)
{
    OMOBJ *obj;
    M514ObjDef *def;
    void *data;

    obj = omAddObjEx(process, 0x32, 0, 0, -1, fn_1_4348);
    lbl_1_bss_208 = obj;
    obj->stat |= 0x100;
    data = HuMemDirectMallocNum(HEAP_HEAP, 4, 0x10000000);
    obj->data = data;
    memset(data, 0, 4);
    fn_1_435C();
    def = lbl_1_data_3B4;
    while (def->type != -1) {
        fn_1_45D4(process, def);
        def++;
    }
}

void fn_1_4344(void)
{
}

void fn_1_4348(OMOBJ *obj)
{
    obj->objFunc = fn_1_4358;
}

void fn_1_4358(OMOBJ *obj)
{
}

void fn_1_435C(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        lbl_1_bss_188[i] = -1;
        lbl_1_bss_C8[i] = -1;
    }
    for (i = 0; i < 0x20; i++) {
        lbl_1_bss_108[i] = -1;
        lbl_1_bss_88[i] = -1;
    }
}

s16 fn_1_43F8(s32 dataNum)
{
    s32 i;
    s16 mdl;
    s32 num;

    for (i = 0; i < 0x20; i++) {
        num = lbl_1_bss_188[i];
        if (num == -1) {
            break;
        }
        if (dataNum == num) {
            mdl = lbl_1_bss_C8[i];
            return Hu3DModelLink(mdl);
        }
    }
    if (i < 0x20) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        lbl_1_bss_188[i] = dataNum;
        lbl_1_bss_C8[i] = mdl;
        return mdl;
    }
    return -1;
}

s16 fn_1_44E4(s16 model, s32 dataNum)
{
    s32 i;
    s32 num;
    s16 mot;

    for (i = 0; i < 0x20; i++) {
        num = lbl_1_bss_108[i];
        if (num == -1) {
            break;
        }
        if (dataNum == num) {
            return lbl_1_bss_88[i];
        }
    }
    if (i < 0x20) {
        mot = Hu3DJointMotion(model, HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
        lbl_1_bss_108[i] = dataNum;
        lbl_1_bss_88[i] = mot;
        return mot;
    }
    return -1;
}

void fn_1_45D4(HUPROCESS *process, M514ObjDef *def)
{
    OMOBJ *obj;
    M514Obj *work;
    M514MotDef *mot;
    s32 i;
    s32 num;
    s16 mdl;

    obj = omAddObjEx(process, 0x32, 3, 2, 0, def->func);
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514Obj), 0x10000000);
    obj->data = work;
    memset(work, 0, sizeof(M514Obj));
    obj->stat |= 0x100;
    work->def = def;
    work->motNo = -1;
    work->sfx0 = -1;
    work->sfx1 = -1;
    for (i = 0; i < 3; i++) {
        obj->mdlId[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        obj->mtnId[i] = -1;
    }
    mdl = fn_1_43F8(def->modelNum);
    obj->mdlId[0] = mdl;
    mot = def->mot;
    for (i = 0; i < 2; i++, mot++) {
        num = mot->dataNum;
        if (num == -2) {
            break;
        }
        if (num != -1) {
            obj->mtnId[i] = fn_1_44E4(mdl, num);
        }
    }
    work->pos = *def->pos;
    work->rot.y = def->rotY;
    Hu3DModelLayerSet(mdl, 4);
    fn_1_48B0(obj);
}

void fn_1_48B0(OMOBJ *obj)
{
    M514Obj *work;
    s16 mdl;

    work = obj->data;
    mdl = obj->mdlId[0];
    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelRotSetV(mdl, &work->rot);
}

void fn_1_490C(OMOBJ *obj, s32 idx)
{
    M514Obj *work;
    M514MotDef *mot;
    s16 mdl;
    s16 mtn;

    work = obj->data;
    if (work->motNo != idx && idx < 2) {
        mtn = obj->mtnId[idx];
        if (mtn != -1) {
            mot = &work->def->mot[idx];
            mdl = obj->mdlId[0];
            if (work->motNo < 0) {
                Hu3DMotionSet(mdl, mtn);
                Hu3DModelAttrSet(mdl, mot->attr);
            } else {
                Hu3DMotionShiftSet(mdl, mtn, 0.0f, 60.0f * mot->speed, mot->attr);
            }
            work->motNo = idx;
        }
    }
}

s32 fn_1_49E4(OMOBJ *obj)
{
    s16 mdl;

    mdl = obj->mdlId[0];
    if (Hu3DMotionEndCheck(mdl) && Hu3DMotionShiftIDGet(mdl) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_4A4C(OMOBJ *obj)
{
    M514Obj *work;
    HSFOBJECT *hsfObj;
    s16 mdl;

    work = obj->data;
    mdl = obj->mdlId[0];
    Hu3DModelShadowSet(mdl);
    fn_1_490C(obj, 0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_45C[work->def->type2], 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelPosSet(mdl, work->pos.x, work->pos.y, work->pos.z - 50.0);
    Hu3DModelLayerSet(mdl, 4);
    if (work->def->type == 3) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480012, 0x10000000, HEAP_MODEL));
        obj->mdlId[2] = mdl;
        Hu3DModelPosSet(mdl, work->pos.x, work->pos.y, work->pos.z);
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 4);
    }
    if (work->def->type == 4) {
        mdl = obj->mdlId[0];
        hsfObj = Hu3DModelObjPtrGet(mdl, lbl_1_data_470);
        if (hsfObj != NULL) {
            hsfObj->flags |= 0x400;
        }
    }
    obj->objFunc = fn_1_4C40;
}

void fn_1_4C40(OMOBJ *obj)
{
    s16 mdl;
    M514Obj *work;
    s32 *flag;
    s16 mdl2;
    M514Obj *w;

    flag = lbl_1_bss_208->data;
    work = obj->data;
    switch (work->state) {
        case 0:
            work->state++;
        case 1:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->state++;
        case 2:
            work->state++;
            work->unk44 = fn_1_1814();
            fn_1_490C(obj, 0);
        case 3:
            if (fn_1_95F4(fn_1_1814()) < work->pos.x) {
                break;
            }
            work->state++;
            work->timer = 0;
            fn_1_490C(obj, 1);
            switch (work->def->type) {
                case 0:
                    work->sfx0 = HuAudFXPlay(0x2CF);
                    break;
                case 1:
                    work->sfx0 = HuAudFXPlay(0x2C4);
                    break;
                case 2:
                    work->sfx0 = HuAudFXPlay(0x2D4);
                    break;
                case 3:
                    work->sfx0 = HuAudFXPlay(0x2D7);
                    work->state = 5;
                    *flag = 1;
                    break;
                case 4:
                    break;
            }
            break;
        case 4:
            if (work->unk44 != fn_1_1814()) {
                work->state = 2;
            }
            break;
        case 5:
            if (++work->timer < 90.0) {
                break;
            }
            work->state++;
            work->timer = 0;
            mdl = obj->mdlId[2];
            Hu3DMotionTimeSet(mdl, 0.0f);
            Hu3DModelAttrReset(mdl, 0x40000002);
            Hu3DModelAttrReset(mdl, 1);
            work->sfx1 = HuAudFXPlay(0x6DE);
        case 6:
            if (++work->timer < 6.0) {
                break;
            }
            work->state++;
            mdl = obj->mdlId[0];
            Hu3DModelAttrSet(mdl, 1);
        case 7:
            mdl = obj->mdlId[2];
            if (!Hu3DMotionEndCheck(mdl)) {
                break;
            }
            Hu3DModelAttrSet(mdl, 1);
            work->state++;
            *flag = 0;
        case 8:
            if (Center.x > -1000.0) {
                break;
            }
            work->state = 2;
            mdl = obj->mdlId[0];
            Hu3DModelAttrReset(mdl, 1);
            break;
    }
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    if (work->sfx0 != -1) {
        if (HuAudFXStatusGet(work->sfx0) == 2) {
            fn_1_1AF4(work->sfx0, &work->pos);
        } else {
            work->sfx0 = -1;
        }
    }
    if (work->sfx1 != -1) {
        if (HuAudFXStatusGet(work->sfx1) == 2) {
            fn_1_1AF4(work->sfx1, &work->pos);
        } else {
            work->sfx1 = -1;
        }
    }
    w = obj->data;
    mdl2 = obj->mdlId[0];
    Hu3DModelPosSetV(mdl2, &w->pos);
    Hu3DModelRotSetV(mdl2, &w->rot);
}

s32 fn_1_50E4(void)
{
    s32 *data = lbl_1_bss_208->data;

    return *data;
}

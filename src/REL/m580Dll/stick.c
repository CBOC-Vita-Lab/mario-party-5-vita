#include "REL/m580Dll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/process.h"
#include "humath.h"
#include "math.h"
#include "string.h"

// One motion of a stick object: data number (-1 = none, -2 = end of list), blend time and attributes
typedef struct M580StickMot_s {
    /* 0x00 */ s32 dataNum;
    /* 0x04 */ float shift;
    /* 0x08 */ u32 attr;
} M580StickMot; // size 0xC

// Definition of a group of objects created by fn_1_8E80 (0x24 bytes)
typedef struct M580StickDef_s {
    /* 0x00 */ s32 count; // number of objects, -1 = end of table
    /* 0x04 */ s32 shared; // share the model between the objects
    /* 0x08 */ s32 kind; // 0 = hook decoration, 1 = goalie, 2 = chestnut crowd, 3 = turtle crowd
    /* 0x0C */ s32 idBase;
    /* 0x10 */ s32 modelNum;
    /* 0x14 */ M580StickMot *mot; // 6 entries
    /* 0x18 */ Vec *pos;
    /* 0x1C */ float rotY;
    /* 0x20 */ void (*func)(OMOBJ *obj);
} M580StickDef;

typedef struct M580StickMgr_s {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 puckOff; // result of fn_1_D544
    /* 0x08 */ HU3DMODELID mdlId;
} M580StickMgr; // size 0xC

typedef struct M580StickWork_s {
    /* 0x00 */ M580StickDef *def;
    /* 0x04 */ s32 id;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 cooldown;
    /* 0x18 */ s32 motNo;
    /* 0x1C */ s32 motTime;
    /* 0x20 */ s32 busy;
    /* 0x24 */ s32 cheer;
    /* 0x28 */ Vec pos;
    /* 0x34 */ Vec vel;
    /* 0x40 */ Vec rot;
    /* 0x4C */ float swing;
    /* 0x50 */ float fade;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 pad58[0x68 - 0x58];
    /* 0x68 */ M580ShadowEntry shadow;
    /* 0x88 */ M580Collider collider;
} M580StickWork; // size 0xC8

void fn_1_8B64(OMOBJ *obj);
void fn_1_8B98(OMOBJ *obj);
void fn_1_8C08(void);
s16 fn_1_8CA4(s32 dataNum);
s16 fn_1_8D90(s16 model, s32 dataNum);
void fn_1_8E80(HUPROCESS *process, M580StickDef *def);
void fn_1_9194(OMOBJ *obj);
void fn_1_92EC(OMOBJ *obj, s32 idx);
s32 fn_1_943C(OMOBJ *obj);
void fn_1_94A4(char *name, Vec *pos, float *rotY);
float fn_1_9528(OMOBJ *obj, Vec *target);
float fn_1_95D0(OMOBJ *obj, Vec *target);
void fn_1_9748(OMOBJ *obj);
void fn_1_9970(OMOBJ *obj);
void fn_1_9F44(OMOBJ *obj);
void fn_1_A260(OMOBJ *obj);
void fn_1_BAC0(OMOBJ *obj);
void fn_1_BD70(OMOBJ *obj);

#define M580_RAND01() (1.52587890625e-05 * (float)(s32)(u16)frand())

static M580StickMot lbl_1_data_310[6] = {
    { 0x86001F, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
static M580StickMot lbl_1_data_358[6] = {
    { 0x860016, 0.2f, 0x40000001 },
    { -1, 0.0f, 0 },
    { 0x860017, 0.2f, 0x40000001 },
    { 0x860018, 0.2f, 0 },
    { 0x860019, 0.2f, 0 },
    { 0x86001A, 0.2f, 0 },
};
static M580StickMot lbl_1_data_3A0[6] = {
    { 0x860013, 0.2f, 0x40000001 },
    { 0x860014, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
static M580StickMot lbl_1_data_3E8[6] = {
    { 0x86001C, 0.2f, 0x40000001 },
    { 0x86001D, 0.2f, 0x40000001 },
    { -2, 0.0f, 0 },
};
static Vec lbl_1_data_430 = { 0.0f, 0.0f, 0.0f };
static Vec lbl_1_data_43C[2] = {
    { 0.0f, 1000.0f, -3000.0f },
    { 0.0f, 100.0f, -70.0f },
};
static Vec lbl_1_data_454 = { -920.0f, 0.0f, 0.0f };
static Vec lbl_1_data_460 = { 920.0f, 0.0f, 0.0f };
static M580StickDef lbl_1_data_46C[6] = {
    { 1, 0, 0, 0, 0x86001E, lbl_1_data_310, lbl_1_data_43C, 0.0f, fn_1_9748 },
    { 1, 0, 1, 0, 0x860015, lbl_1_data_358, &lbl_1_data_454, 90.0f, fn_1_9F44 },
    { 1, 0, 1, 1, 0x860015, lbl_1_data_358, &lbl_1_data_460, 270.0f, fn_1_9F44 },
    { 40, 1, 2, 0, 0x860012, lbl_1_data_3A0, &lbl_1_data_430, 0.0f, fn_1_BAC0 },
    { 5, 0, 3, 0, 0x86001B, lbl_1_data_3E8, &lbl_1_data_430, 0.0f, fn_1_BAC0 },
    { -1, 0, 0, 0, 0, NULL, NULL, 0.0f, NULL },
};
static char lbl_1_data_544[50][8] = {
    "kuri1",
    "kuri2",
    "kuri3",
    "kuri4",
    "kuri5",
    "kuri6",
    "kuri7",
    "kuri8",
    "kuri9",
    "kuri10",
    "kuri11",
    "kuri12",
    "kuri13",
    "kuri14",
    "kuri15",
    "kuri16",
    "kuri17",
    "kuri18",
    "kuri19",
    "kuri20",
    "kuri21",
    "kuri22",
    "kuri23",
    "kuri24",
    "kuri25",
    "kuri26",
    "kuri27",
    "kuri28",
    "kuri29",
    "kuri30",
    "kuri31",
    "kuri32",
    "kuri33",
    "kuri34",
    "kuri35",
    "kuri36",
    "kuri37",
    "kuri38",
    "kuri39",
    "kuri40",
    "kuri41",
    "kuri42",
    "kuri43",
    "kuri44",
    "kuri45",
    "kuri46",
    "kuri47",
    "kuri48",
    "kuri49",
    "kuri50",
};
static char lbl_1_data_6D4[6][8] = { "kame1", "kame2", "kame3", "kame4", "kame5", "kame6" };
static char lbl_1_data_704[16] = "itemhook_sao";
static Vec lbl_1_data_738 = { 0.0f, -10.0f, 0.0f };
static s32 lbl_1_data_744[2] = { 0x86000B, 0x86000C };
static char lbl_1_data_74C[12] = "itemhook_L";

static s16 lbl_1_bss_B8[0x20];
static s16 lbl_1_bss_F8[0x20];
static s32 lbl_1_bss_138[0x20];
static s32 lbl_1_bss_1B8[0x20];
static OMOBJ *lbl_1_bss_238;

void fn_1_8A64(HUPROCESS *process)
{
    OMOBJ *obj;
    M580StickMgr *mgr;
    M580StickDef *def;

    obj = omAddObjEx(process, 0x3C, 0, 0, -1, fn_1_8B64);
    lbl_1_bss_238 = obj;
    obj->stat |= 0x100;
    mgr = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580StickMgr), HU_MEMNUM_OVL);
    obj->data = mgr;
    memset(mgr, 0, sizeof(M580StickMgr));
    fn_1_8C08();
    mgr->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860007, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(mgr->mdlId, 5);
    def = lbl_1_data_46C;
    while (def->count != -1) {
        fn_1_8E80(process, def);
        def++;
    }
}

void fn_1_8B60(void)
{
}

void fn_1_8B64(OMOBJ *obj)
{
    M580StickMgr *mgr;

    mgr = obj->data;
    mgr->state = 0;
    mgr->puckOff = 0;
    obj->objFunc = fn_1_8B98;
}

void fn_1_8B98(OMOBJ *obj)
{
    M580StickMgr *mgr;

    mgr = obj->data;
    switch (mgr->state) {
        case 0:
            if (fn_1_D544() != 0) {
                break;
            }
            mgr->state++;
        case 1:
            mgr->puckOff = fn_1_D544();
            break;
    }
}

void fn_1_8C08(void)
{
    s32 i;

    for (i = 0; i < 0x20; i++) {
        lbl_1_bss_1B8[i] = -1;
        lbl_1_bss_F8[i] = -1;
    }
    for (i = 0; i < 0x20; i++) {
        lbl_1_bss_138[i] = -1;
        lbl_1_bss_B8[i] = -1;
    }
}

s16 fn_1_8CA4(s32 dataNum)
{
    s32 i;
    s16 mdl;
    s32 num;

    for (i = 0; i < 0x20; i++) {
        num = lbl_1_bss_1B8[i];
        if (num == -1) {
            break;
        }
        if (dataNum == num) {
            mdl = lbl_1_bss_F8[i];
            return Hu3DModelLink(mdl);
        }
    }
    if (i < 0x20) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_1B8[i] = dataNum;
        lbl_1_bss_F8[i] = mdl;
        return mdl;
    }
    return -1;
}

s16 fn_1_8D90(s16 model, s32 dataNum)
{
    s32 i;
    s32 num;
    s16 mot;

    for (i = 0; i < 0x20; i++) {
        num = lbl_1_bss_138[i];
        if (num == -1) {
            break;
        }
        if (dataNum == num) {
            return lbl_1_bss_B8[i];
        }
    }
    if (i < 0x20) {
        mot = Hu3DJointMotion(model, HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_138[i] = dataNum;
        lbl_1_bss_B8[i] = mot;
        return mot;
    }
    return -1;
}

void fn_1_8E80(HUPROCESS *process, M580StickDef *def)
{
    OMOBJ *obj;
    M580StickWork *work;
    M580StickMot *mot;
    s32 n;
    s32 i;
    s32 num;
    s16 mdl;

    for (n = 0; n < def->count; n++) {
        obj = omAddObjEx(process, 0x3C, 6, 6, 0, def->func);
        work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580StickWork), HU_MEMNUM_OVL);
        obj->data = work;
        memset(work, 0, sizeof(M580StickWork));
        obj->stat |= 0x100;
        work->def = def;
        work->id = def->idBase + n;
        work->motNo = -1;
        for (i = 0; i < 6; i++) {
            obj->mdlId[i] = -1;
        }
        for (i = 0; i < 6; i++) {
            obj->mtnId[i] = -1;
        }
        if (def->shared != 0) {
            mdl = fn_1_8CA4(def->modelNum);
        } else {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(def->modelNum, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        obj->mdlId[0] = mdl;
        mot = def->mot;
        for (i = 0; i < 6; i++, mot++) {
            num = mot->dataNum;
            if (num == -2) {
                break;
            }
            if (num != -1) {
                obj->mtnId[i] = fn_1_8D90(mdl, num);
            }
        }
        work->pos = *def->pos;
        work->rot.y = def->rotY;
        Hu3DModelLayerSet(mdl, 5);
    }
}

void fn_1_9194(OMOBJ *obj)
{
    M580StickWork *work;
    s16 mdl;

    work = obj->data;
    mdl = obj->mdlId[0];
    work->rot.y = fmodf(work->rot.y, 360.0f);
    work->rot.x = work->rot.z = 0.0f;
    Hu3DModelPosSetV(mdl, &work->pos);
    Hu3DModelRotSetV(mdl, &work->rot);
    mdl = obj->mdlId[2];
    if (mdl == -1) {
        mdl = obj->mdlId[1];
    }
    if (mdl != -1) {
        Hu3DModelPosSet(mdl, work->pos.x, -work->pos.y, work->pos.z);
        Hu3DModelRotSetV(mdl, &work->rot);
        work->collider.u.dyn.prevPos = work->pos;
    }
    if (work->busy != 0 && fn_1_943C(obj) != 0) {
        work->busy = 0;
    }
    work->motTime++;
}

void fn_1_92EC(OMOBJ *obj, s32 idx)
{
    M580StickWork *work;
    M580StickMot *mot;
    s16 mdl;
    s16 mtn;

    work = obj->data;
    if (work->motNo != idx && idx < 6) {
        mtn = obj->mtnId[idx];
        work->motTime = 0;
        if (mtn != -1) {
            mot = &work->def->mot[idx];
            mdl = obj->mdlId[0];
            if (work->motNo < 0) {
                Hu3DMotionSet(mdl, mtn);
                Hu3DModelAttrSet(mdl, mot->attr);
                mdl = obj->mdlId[1];
                if (mdl != -1) {
                    Hu3DMotionSet(mdl, mtn);
                    Hu3DModelAttrSet(mdl, mot->attr);
                }
            } else {
                Hu3DMotionShiftSet(mdl, mtn, 0.0f, 60.0f * mot->shift, mot->attr);
                mdl = obj->mdlId[1];
                if (mdl != -1) {
                    Hu3DMotionShiftSet(mdl, mtn, 0.0f, 60.0f * mot->shift, mot->attr);
                }
            }
            work->motNo = idx;
        }
    }
}

s32 fn_1_943C(OMOBJ *obj)
{
    s16 mdl;

    mdl = obj->mdlId[0];
    if (Hu3DMotionEndCheck(mdl) != 0 && Hu3DMotionShiftIDGet(mdl) < 0) {
        return 1;
    }
    return 0;
}

void fn_1_94A4(char *name, Vec *pos, float *rotY)
{
    OMOBJ *mgrObj;
    M580StickMgr *mgr;
    HSFOBJECT *hsfObj;

    mgrObj = lbl_1_bss_238;
    mgr = mgrObj->data;
    hsfObj = Hu3DModelObjPtrGet(mgr->mdlId, name);
    if (hsfObj != NULL) {
        pos->x = hsfObj->mesh.base.pos.x;
        pos->y = hsfObj->mesh.base.pos.y;
        pos->z = hsfObj->mesh.base.pos.z;
        *rotY = hsfObj->mesh.base.rot.y;
    }
}

float fn_1_9528(OMOBJ *obj, Vec *target)
{
    M580StickWork *work;
    float dx;
    float dz;

    work = obj->data;
    dx = target->x - work->pos.x;
    dz = target->z - work->pos.z;
    return 180.0 * (atan2(dx, dz) / 3.141592653589793);
}

float fn_1_95D0(OMOBJ *obj, Vec *target)
{
    M580StickWork *work;
    float dx;
    float dz;

    work = obj->data;
    dx = target->x - work->pos.x;
    dz = target->z - work->pos.z;
    return sqrtf(dx * dx + dz * dz);
}

void fn_1_9748(OMOBJ *obj)
{
    M580StickWork *work;
    s16 mdl;

    work = obj->data;
    mdl = fn_1_8CA4(0x860020);
    obj->mdlId[2] = mdl;
    Hu3DModelLayerSet(mdl, 1);
    fn_1_92EC(obj, 0);
    obj->objFunc = fn_1_9970;
}

void fn_1_9970(OMOBJ *obj)
{
    M580StickWork *work;
    M580StickMgr *mgr;
    s16 mdl;
    s16 mdl2;
    Vec p;
    Vec delta;
    float f;
    s32 mode;

    work = obj->data;
    mdl = obj->mdlId[0];
    mdl2 = obj->mdlId[2];
    switch (work->state) {
        case 0:
            work->state++;
            work->timer = 0;
            work->fade = 0.0f;
            Hu3DModelHookSet(mdl, lbl_1_data_704, fn_1_D56C());
        case 1:
            if (++work->timer < 210.0) {
                break;
            }
            work->state++;
        case 2:
            if ((work->fade += 0.013333334028720856) < 1.0) {
                break;
            }
            work->fade = 1.0f;
            work->state++;
            work->timer = 0;
        case 3:
            if (++work->timer < 60.0) {
                break;
            }
            work->state++;
            Hu3DModelHookObjReset(mdl, lbl_1_data_704);
            fn_1_D654();
            HuAudFXPlay(0x960);
        case 4:
            if (++work->timer < 30.0) {
                break;
            }
            work->state++;
        case 5:
            mode = MgSeqModeGet();
            if (mode != 5 && mode != 6) {
                break;
            }
            work->state++;
        case 6:
            if ((work->fade -= 0.01666666753590107) > 0.0) {
                break;
            }
            work->fade = 0.0f;
            work->state++;
        case 7:
            if (fn_1_D544() == 0) {
                break;
            }
            work->state++;
            work->timer = 0;
        case 8:
            if (fn_1_1D04() >= 2) {
                if (!(++work->timer < 60.0)) {
                    work->state = 2;
                    Hu3DModelHookSet(mdl, lbl_1_data_704, fn_1_D56C());
                }
            }
            break;
    }
    f = work->fade;
    f = sin(3.141592653589793 * (90.0 * f) / 180.0);
    if (0.0 == f) {
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelAttrSet(mdl2, 1);
    } else {
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelAttrReset(mdl2, 1);
    }
    PSVECSubtract(&work->def->pos[1], &work->def->pos[0], &delta);
    PSVECScale(&delta, &delta, f);
    PSVECAdd(&work->def->pos[0], &delta, &work->pos);
    work->swing = fmodf(1.0 + work->swing, 360.0f);
    if (work->swing < 0.0) {
        work->swing += 360.0;
    }
    p.x = work->pos.x + 100.0 * (0.3 * sin(3.141592653589793 * work->swing / 180.0));
    p.y = work->pos.y + 100.0 * (0.2 * sin(3.141592653589793 * work->swing / 180.0));
    p.z = work->pos.z + 100.0 * (0.2 * cos(3.141592653589793 * work->swing / 180.0));
    Hu3DModelPosSetV(mdl, &p);
    Hu3DModelRotSetV(mdl, &work->rot);
    Hu3DModelPosSet(mdl2, p.x, -p.y, p.z);
    Hu3DModelRotSetV(mdl2, &work->rot);
    Hu3DModelObjPosGet(mdl, lbl_1_data_704, &p);
    fn_1_D60C(&p);
}

void fn_1_9F44(OMOBJ *obj)
{
    M580StickWork *work;
    M580ShadowEntry *shadow;
    M580Collider *collider;
    s16 mdl;
    s16 hook;
    s32 id;

    work = obj->data;
    id = work->id;
    mdl = obj->mdlId[0];
    obj->work[0] = id + 4;
    work->swing = work->def->rotY;
    work->unk54 = 0;
    hook = fn_1_8CA4(lbl_1_data_744[id]);
    Hu3DModelHookSet(mdl, lbl_1_data_74C, hook);
    shadow = &work->shadow;
    shadow->enabled = 1;
    shadow->type = 13;
    shadow->unk08 = id;
    shadow->pos = &work->pos;
    shadow->offset = &lbl_1_data_738;
    shadow->rotY = &work->rot.y;
    fn_1_ED34(shadow);
    collider = &work->collider;
    collider->flags = 8;
    collider->mask = 10;
    collider->shape = 2;
    collider->id = id;
    collider->kind = 0;
    collider->user = obj;
    collider->callback = fn_1_9194;
    collider->hitCallback = NULL;
    collider->u.dyn.pos = &work->pos;
    collider->u.dyn.vel = &work->vel;
    collider->u.dyn.prevPos = work->pos;
    collider->u.dyn.radius = 40.0f;
    collider->u.dyn.mass = 0.1f;
    fn_1_11DC4(collider);
    fn_1_92EC(obj, 0);
    obj->objFunc = fn_1_A260;
}

void fn_1_A260(OMOBJ *obj)
{
    M580StickWork *work;
    OMOBJ *hitter;
    OMOBJ *tgt;
    Vec *base;
    Vec ppos;
    Vec pvel;
    Vec goal;
    float r;
    float dx;
    float dz;
    float puckDist;
    float dist;
    float ang;
    float speed;
    float k;
    float vx;
    float vz;
    float rot;
    float f;

    work = obj->data;
    base = work->def->pos;
    r = 100.0f;
    hitter = fn_1_D30C(&ppos, &pvel);
    puckDist = fn_1_95D0(obj, &ppos);
    switch (work->state) {
        case 0:
            if (fn_1_89A8(work->id + 4, &work->pos, &work->rot.y) != 0) {
                break;
            }
            fn_1_92EC(obj, 0);
            work->collider.flags |= 1;
            work->state++;
        case 1:
            if (MgSeqModeGet() != 5) {
                goto tail;
            }
            work->state++;
            work->timer = work->cooldown = 0;
        case 2:
            if (MgSeqModeGet() == 6) {
                work->state++;
                goto tail;
            }
            if (work->cooldown != 0) {
                work->cooldown--;
            }
            if (work->cooldown == 0 && hitter != obj) {
                if (fn_1_D054(&work->pos, work->rot.y, 45.0f, 20.0 + r) != 0) {
                    hitter = fn_1_D390(NULL, 1.0f, NULL, obj);
                    if (hitter == obj) {
                        work->timer = 0;
                        fn_1_92EC(obj, 3);
                        work->busy = 1;
                    }
                }
                if (hitter != obj) {
                    if ((work->id == 0 && ppos.x < work->pos.x - 200.0) || (work->id == 1 && ppos.x > 200.0 + work->pos.x)) {
                        work->swing = work->def->rotY;
                    } else {
                        work->swing = fn_1_9528(obj, &ppos);
                    }
                }
            }
            if (hitter == obj) {
                ang = work->rot.y - 30.0;
                ppos.x = work->pos.x + r * sin(3.141592653589793 * ang / 180.0);
                ppos.y = work->pos.y;
                ppos.z = work->pos.z + r * cos(3.141592653589793 * ang / 180.0);
                pvel.x = pvel.y = pvel.z = 0.0f;
                rot = work->rot.y;
                if (work->motNo != 4) {
                    if (++work->timer > 48.0) {
                        fn_1_92EC(obj, 4);
                        work->busy = 1;
                        tgt = fn_1_7E48(work->id, NULL, &work->pos, work->def->rotY, 80.0f, 3000.0f, (frand() & 1) == 0);
                        if (tgt != NULL) {
                            fn_1_8194(tgt, &goal, NULL);
                            work->swing = fn_1_9528(obj, &goal);
                        } else {
                            work->swing = work->swing + 10.0 * (3.0517578125e-05 * (float)((s32)(frand() & 0xFFFF) - 0x8000));
                        }
                    } else {
                        work->swing = work->def->rotY;
                    }
                } else if (work->motTime == 13) {
                    work->cooldown = 18;
                    f = 16.66666753590107 + 5.000000260770321 * M580_RAND01();
                    pvel.x = f * sin(3.141592653589793 * rot / 180.0);
                    pvel.z = f * cos(3.141592653589793 * rot / 180.0);
                    work->busy = 1;
                    hitter = NULL;
                }
                hitter = fn_1_D390(&ppos, 0.2f, &pvel, hitter);
            } else {
                goal = *base;
                if (puckDist > 800.0) {
                    goal.z = goal.z + 0.3 * ppos.z;
                    speed = 0.4f;
                    k = 0.05f;
                } else {
                    goal.z = ppos.z;
                    if (goal.z < -180.0) {
                        goal.z = -180.0f;
                    }
                    if (goal.z > 180.0) {
                        goal.z = 180.0f;
                    }
                    if (puckDist > 500.0) {
                        speed = 0.4f;
                        k = 0.045f;
                    } else {
                        speed = 0.3f;
                        k = 0.035f;
                    }
                }
                if (work->busy == 0) {
                    dist = fn_1_95D0(obj, &goal);
                    if (dist > 30.0) {
                        dx = goal.x - work->pos.x;
                        dz = goal.z - work->pos.z;
                        ang = 180.0 * (atan2(dx, dz) / 3.141592653589793);
                        vx = 0.01666666753590107 * (100.0 * (10.0 * (speed * sin(3.141592653589793 * ang / 180.0))));
                        vz = 0.01666666753590107 * (100.0 * (10.0 * (speed * cos(3.141592653589793 * ang / 180.0))));
                        fn_1_92EC(obj, 2);
                        work->unk54 = 48;
                    } else {
                        vx = vz = 0.0f;
                        if (--work->unk54 < 0) {
                            fn_1_92EC(obj, 0);
                        }
                    }
                } else {
                    vx = vz = 0.0f;
                    work->unk54 = 0;
                }
                work->vel.x = work->vel.x + k * (vx - work->vel.x);
                work->vel.z = work->vel.z + k * (vz - work->vel.z);
            }
            goto tail;
        case 3:
            if (MgSeqModeGet() != 6) {
                goal = *base;
                speed = 0.8f;
                k = 0.08f;
                dist = fn_1_95D0(obj, &goal);
                if (dist > 50.0) {
                    dx = goal.x - work->pos.x;
                    dz = goal.z - work->pos.z;
                    ang = 180.0 * (atan2(dx, dz) / 3.141592653589793);
                    work->swing = ang;
                    vx = 0.01666666753590107 * (100.0 * (10.0 * (speed * sin(3.141592653589793 * ang / 180.0))));
                    vz = 0.01666666753590107 * (100.0 * (10.0 * (speed * cos(3.141592653589793 * ang / 180.0))));
                    fn_1_92EC(obj, 2);
                    work->unk54 = 48;
                } else {
                    vx = vz = 0.0f;
                    work->swing = work->def->rotY;
                    if (--work->unk54 < 0) {
                        fn_1_92EC(obj, 0);
                    }
                }
                work->vel.x = work->vel.x + k * (vx - work->vel.x);
                work->vel.z = work->vel.z + k * (vz - work->vel.z);
                if (MgSeqModeGet() == 8) {
                    work->state++;
                    work->swing = 0.0f;
                    if (fn_1_1D58(work->id) == 1) {
                        fn_1_92EC(obj, 5);
                    }
                }
            }
        case 4:
        default:
tail:
            work->rot.y = fn_1_2634(work->rot.y, work->swing, 0.05f);
            PSVECScale(&work->vel, &work->vel, 0.98f);
            PSVECAdd(&work->pos, &work->vel, &work->pos);
            break;
    }
}

void fn_1_BAC0(OMOBJ *obj)
{
    M580StickWork *work;
    s16 mdl;

    work = obj->data;
    mdl = obj->mdlId[0];
    switch (work->def->kind) {
        case 2:
            fn_1_94A4(lbl_1_data_544[work->id], &work->pos, &work->rot.y);
            break;
        case 3:
            fn_1_94A4(lbl_1_data_6D4[work->id], &work->pos, &work->rot.y);
            break;
    }
    fn_1_92EC(obj, 1);
    Hu3DMotionTimeSet(mdl, M580_RAND01() * (Hu3DMotionMaxTimeGet(mdl) - 1.0));
    obj->objFunc = fn_1_BD70;
}

void fn_1_BD70(OMOBJ *obj)
{
    M580StickWork *work;
    M580StickMgr *mgr;
    s16 mdl;
    float speed;

    mgr = lbl_1_bss_238->data;
    work = obj->data;
    mdl = obj->mdlId[0];
    switch (work->state) {
        case 0:
            work->state++;
            work->timer = 120.0 + (s32)(180.0 * M580_RAND01());
        case 1:
            if (--work->timer > 0) {
                break;
            }
            work->state++;
            work->timer = 60.0 + (s32)(600.0 * M580_RAND01());
            fn_1_92EC(obj, 0);
        case 2:
            if (--work->timer <= 0) {
                work->state++;
                work->timer = 1;
                break;
            }
            if (MgSeqModeGet() == 6) {
                work->state++;
                work->timer = (work->id & 7) * 5;
                work->cheer = 1;
            }
            if (mgr->puckOff == 0) {
                break;
            }
            work->state++;
            work->timer = (work->id & 7) * 5;
        case 3:
            if (--work->timer > 0) {
                break;
            }
            fn_1_92EC(obj, 1);
            work->state++;
            work->timer = 120;
        case 4:
            if (work->cheer != 0) {
                break;
            }
            if (--work->timer > 0) {
                break;
            }
            work->state++;
            if (mgr->puckOff == 0) {
                work->state = 2;
                work->timer = 60.0 + (s32)(600.0 * M580_RAND01());
                fn_1_92EC(obj, 0);
                break;
            }
        case 5:
            if (mgr->puckOff == 0) {
                work->state++;
                work->timer = 30.0 + (s32)(120.0 * M580_RAND01());
            } else {
                break;
            }
        case 6:
            if (work->cheer != 0) {
                break;
            }
            if (--work->timer > 0) {
                break;
            }
            work->state = 2;
            work->timer = 120.0 + (s32)(600.0 * M580_RAND01());
            fn_1_92EC(obj, 0);
            break;
    }
    if (work->motNo == 0) {
        speed = 1.0f;
    } else {
        switch (work->def->kind) {
            case 2:
                speed = (mgr->puckOff != 0) ? 1.0 : 0.7;
                break;
            case 3:
                speed = (mgr->puckOff != 0) ? 2.0 : 1.0;
                break;
            default:
                speed = 1.0f;
                break;
        }
    }
    Hu3DMotionSpeedSet(mdl, speed);
    fn_1_9194(obj);
}

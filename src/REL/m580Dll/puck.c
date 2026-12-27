#include "REL/m580Dll.h"

#include "game/mg/seqman.h"
#include "game/memory.h"
#include <math.h>
#include <string.h>

void fn_1_C99C(OMOBJ *obj);
void fn_1_CBCC(OMOBJ *obj);
void fn_1_CF94(OMOBJ *obj);
s32 fn_1_D018(M580Collider *self, M580Collider *other);
void fn_1_D68C(void);

static char lbl_1_data_778[2][8] = { "goal_L", "goal_R" };
static Vec lbl_1_data_788 = { 0.0f, 0.0f, 0.0f };
static Vec lbl_1_data_794 = { 0.0f, 0.0f, 0.0f };

OMOBJ *lbl_1_bss_240;

void fn_1_C8F8(HUPROCESS *process)
{
    OMOBJ *obj;
    M580PuckWork *work;

    obj = omAddObjEx(process, 0x28, 0, 0, -1, fn_1_C99C);
    lbl_1_bss_240 = obj;
    obj->stat |= 0x100;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580PuckWork), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M580PuckWork));
    obj->work[0] = 0;
}

void fn_1_C998(void)
{
}

void fn_1_C99C(OMOBJ *obj)
{
    M580PuckWork *work = lbl_1_bss_240->data;
    HU3DMODELID mdlId;
    HU3DMODELID shadowId;
    HSFOBJECT *hsfObj;
    M580Collider *collider;
    s32 i;

    work->inactive = 1;
    work->pos = lbl_1_data_788;
    work->vel = lbl_1_data_794;
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860009, HU_MEMNUM_OVL, HEAP_MODEL));
    work->mdlId = mdlId;
    Hu3DModelLayerSet(mdlId, 5);
    shadowId = Hu3DModelLink(mdlId);
    work->shadowMdlId = shadowId;
    Hu3DModelLayerSet(shadowId, 1);
    Hu3DModelScaleSet(shadowId, 1.0f, -1.0f, 1.0f);
    Hu3DModelAttrSet(shadowId, 0x800000);
    collider = &work->collider;
    collider->flags = 0;
    collider->mask = 10;
    collider->shape = 1;
    collider->id = 0;
    collider->kind = 0;
    collider->user = obj;
    collider->callback = fn_1_CF94;
    collider->hitCallback = fn_1_D018;
    collider->u.dyn.pos = &work->pos;
    collider->u.dyn.vel = &work->vel;
    collider->u.dyn.prevPos = work->pos;
    collider->u.dyn.radius = 40.0f;
    collider->u.dyn.mass = 1.0f;
    fn_1_11DC4(collider);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x860011, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdlId, 1);
    for (i = 0; i < 2; i++) {
        hsfObj = Hu3DModelObjPtrGet(mdlId, lbl_1_data_778[i]);
        if (hsfObj != NULL) {
            collider = &work->goal[i];
            fn_1_1229C(collider, hsfObj);
            fn_1_122D0(collider);
        }
    }
    obj->objFunc = fn_1_CBCC;
}

void fn_1_CBCC(OMOBJ *obj)
{
    M580PuckWork *work = obj->data;
    HU3DMODELID mdlId = work->mdlId;
    s32 i;

    switch (work->state) {
        case 0:
            break;
        case 1:
            if (work->hidden == 0) {
                work->state++;
                work->timer = 0;
        case 2:
                PSVECScale(&work->pos, &work->pos, 0.98f);
                if (!(++work->timer < 30.0) && MgSeqModeGet() == 5) {
                    work->state++;
                    work->inactive = 0;
                    work->collider.flags |= 1;
                    fn_1_D68C();
        case 3:
                    for (i = 0; i < 2; i++) {
                        if (fn_1_126C8(&work->goal[i], &work->pos) != 0) {
                            work->state++;
                            work->timer = 0;
                            work->inactive = 1;
                            work->lastHitter = NULL;
                            work->lastHitTimer = 0;
                            work->scoredSide = i ^ 1;
                            fn_1_10F58(work->scoredSide, 1);
                        }
                    }
                    if (MgSeqModeGet() != 5) {
                        PSVECScale(&work->vel, &work->vel, 0.8f);
                    }
                }
            }
            break;
        case 4:
            work->lastHitter = NULL;
            work->lastHitTimer = 0;
            PSVECScale(&work->vel, &work->vel, 0.8f);
            break;
    }
    if (work->hidden == 0) {
        if (work->lastHitter != NULL) {
            work->lastHitTimer++;
        }
        work->vel.x = work->vel.x * 0.99;
        work->vel.y = work->vel.y - 1.3333334028720856;
        work->vel.z = work->vel.z * 0.99;
        PSVECAdd(&work->pos, &work->vel, &work->pos);
        if (work->pos.y < 0.0) {
            work->pos.y = 0.0f;
            work->vel.y = 0.5 * work->vel.y;
            if (work->vel.y < 3.333333507180214) {
                work->vel.y = 0.0f;
            }
        } else if (work->inactive == 0 && PSVECMag(&work->vel) > 50.00000260770321) {
            fn_1_EC74(&work->pos, &work->vel);
        }
    }
    if (++work->hitCountTimer > 180.0) {
        work->hitCountActive = 0;
    }
    if (MgSeqModeGet() == 5) {
        fn_1_EDF8(work->hitCountActive);
    } else {
        fn_1_EDF8(0);
    }
    if (MgSeqModeGet() == 5 && work->hitPrev == 0 && work->hit != 0) {
        fn_1_212C(0x963, &work->pos);
    }
    work->hitPrev = work->hit;
    work->hit = 0;
    work->frame++;
}

void fn_1_CF94(OMOBJ *obj)
{
    M580PuckWork *work = obj->data;

    if (work->hidden == 0) {
        Hu3DModelPosSetV(work->mdlId, &work->pos);
        fn_1_1908(&work->pos);
    }
    Hu3DModelPosSet(work->shadowMdlId, work->pos.x, -work->pos.y, work->pos.z);
    work->collider.u.dyn.prevPos = work->pos;
}

s32 fn_1_D018(M580Collider *self, M580Collider *other)
{
    OMOBJ *obj = self->user;
    M580PuckWork *work = obj->data;

    if (other->shape == 3) {
        work->hit = 1;
    }
    return 1;
}

s32 fn_1_D054(Vec *pos, float rotY, float range, float dist)
{
    M580PuckWork *work = lbl_1_bss_240->data;
    float dx;
    float dz;
    float ang;
    float len;

    if (work->inactive != 0) {
        return 0;
    }
    dx = work->pos.x - pos->x;
    dz = work->pos.z - pos->z;
    if (range < 180.0) {
        ang = fmod((float)(180.0 * (atan2(dx, dz) / 3.141592653589793)) - rotY, 360.0);
        if (ang < 0.0f) {
            ang += 360.0f;
        }
        if (ang > range && ang < 360.0f - range) {
            return 0;
        }
    }
    len = sqrtf(dx * dx + dz * dz);
    if (len > dist) {
        return 0;
    }
    return 1;
}

OMOBJ *fn_1_D30C(Vec *pos, Vec *vel)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    if (pos != NULL) {
        *pos = work->pos;
    }
    if (vel != NULL) {
        *vel = work->vel;
    }
    if (work->inactive != 0) {
        return NULL;
    }
    return work->lastHitter;
}

OMOBJ *fn_1_D390(Vec *pos, float blend, Vec *vel, OMOBJ *hitter)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    if (work->inactive != 0) {
        work->lastHitter = NULL;
        work->lastHitTimer = 0;
        return NULL;
    }
    if (pos != NULL) {
        work->pos.x = work->pos.x + blend * (pos->x - work->pos.x);
        work->pos.y = work->pos.y + blend * (pos->y - work->pos.y);
        work->pos.z = work->pos.z + blend * (pos->z - work->pos.z);
    }
    if (vel != NULL) {
        work->vel = *vel;
        if (pos != NULL && (0.0 != vel->x || 0.0 != vel->z)) {
            fn_1_212C(0x962, pos);
        }
    }
    if (hitter != NULL) {
        if (work->lastHitter != hitter && (work->lastHitter == NULL || work->lastHitTimer > 5)) {
            work->lastHitter = hitter;
            work->lastHitTimer = 0;
        }
    } else {
        work->lastHitter = NULL;
        work->lastHitTimer = 0;
    }
    return work->lastHitter;
}

s32 fn_1_D544(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    return work->inactive;
}

s16 fn_1_D56C(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    work->state = 1;
    work->hidden = 1;
    work->lastHitter = NULL;
    work->collider.flags &= ~1;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    Hu3DModelPosSet(work->mdlId, 0.0f, 0.0f, 0.0f);
    return work->mdlId;
}

void fn_1_D60C(Vec *pos)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    if (work->hidden != 0) {
        work->pos = *pos;
    }
}

void fn_1_D654(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    if (work->hidden != 0) {
        work->hidden = 0;
    }
}

void fn_1_D68C(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;
    s32 i;

    work->hitCountActive = 1;
    work->hitCountTimer = 0;
    for (i = 0; i < 4; i++) {
        work->hitCount[i] = 0;
    }
}

s32 fn_1_D6EC(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    return work->hitCountActive;
}

s32 fn_1_D714(OMOBJ *hitter)
{
    M580PuckWork *work = lbl_1_bss_240->data;
    s32 player = fn_1_7E2C(hitter);

    if (work->hitCountActive == 0) {
        return 0;
    }
    work->lastHitter = hitter;
    work->lastHitTimer = 0;
    if (++work->hitCount[player] >= 5) {
        work->hitCountActive = 0;
        return 1;
    }
    return 0;
}

s32 fn_1_D7B8(void)
{
    M580PuckWork *work = lbl_1_bss_240->data;

    return work->scoredSide;
}

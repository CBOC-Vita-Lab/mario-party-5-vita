#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "math.h"
#include "humath.h"
#include "string.h"

#include "REL/m503Dll.h"

typedef struct M503MotionInfo_s {
    u16 motIdx; //0x00
    s16 overlay; //0x02
    float shift; //0x04
    u32 attr; //0x08
} M503_MOTION_INFO;

typedef struct M503CpuParam_s {
    float chance; //0x00
    float fov; //0x04
    float range; //0x08
    s32 holdWait; //0x0C
    s32 catchWait; //0x10
    s32 giveUp; //0x14
    float speed; //0x18
} M503_CPU_PARAM;

void fn_1_3518(OMOBJ *obj);
void fn_1_37C0(OMOBJ *obj);
void fn_1_3C3C(OMOBJ *obj);
void fn_1_4380(OMOBJ *obj);
void fn_1_443C(OMOBJ *obj);
void fn_1_4658(OMOBJ *obj);
void fn_1_47C8(OMOBJ *obj);
void fn_1_48C8(OMOBJ *obj);
void fn_1_4E94(OMOBJ *obj, u32 motion);
s32 fn_1_5038(OMOBJ *obj);
s32 fn_1_5104(OMOBJ *obj);
s32 fn_1_5164(OMOBJ *obj, u32 motion);
s32 fn_1_575C(OMOBJ *obj, s32 mode);

static u32 lbl_1_data_A8[8] = {
    0x8C0000, 0x8C0001, 0x8C0002, 0x8C0006, 0x8C0007, 0x8C0028, 0x8C0026, 0x8C0027,
};

static M503_MOTION_INFO lbl_1_data_C8[10] = {
    { 0, -1, 0.2f, 0x40000001 },
    { 1, -1, 0.2f, 0x40000001 },
    { 2, -1, 0.2f, 0x40000001 },
    { 3, -1, 0.2f, 0 },
    { 4, -1, 0.2f, 0 },
    { 0, 5, 0.2f, 0 },
    { 0, 6, 0.2f, 0x40000001 },
    { 1, 6, 0.2f, 0x40000001 },
    { 2, 7, 0.2f, 0x40000001 },
    { 0, 5, 0.2f, 0x40000004 },
};

static HuVecF lbl_1_data_140[4] = {
    { -300.0f, 0.0f, 0.0f },
    { -100.0f, 0.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f },
    { 300.0f, 0.0f, 0.0f },
};

static M503_CPU_PARAM lbl_1_data_170[4] = {
    { 0.3f, 40.0f, 120.0f, 0x3C, 0x3C, 0x1E0, 0.65f },
    { 0.8f, 60.0f, 180.0f, 0x33, 0x33, 0x12C, 0.8f },
    { 0.9f, 70.0f, 200.0f, 0x30, 0x30, 0xF0, 0.85f },
    { 1.0f, 100.0f, 300.0f, 0x2A, 0x2A, 0xB4, 0.9f },
};

static OMOBJ *lbl_1_bss_30[4];

void fn_1_3440(HUPROCESS *process)
{
    s32 i;
    OMOBJ *obj;

    omMakeGroupEx(process, 0, 4);
    for (i = 0; i < 4; i++) {
        obj = lbl_1_bss_30[i] = omAddObjEx(process, 0x1E, 1, 8, 0, fn_1_3518);
        obj->work[0] = i;
        obj->work[1] = GwPlayerConf[i].grp;
        obj->work[2] = i;
    }
}

void fn_1_34F4(void)
{
    CharModelKill(-1);
}

void fn_1_3518(OMOBJ *obj)
{
    M503_PLAYER_WORK *work;
    M503_ACTOR *actor;
    s32 idx;
    s32 i;
    s16 mdl;
    s32 charNo;
    s32 slot;
    s32 unused;
    s16 mtn;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0xAC, HU_MEMNUM_OVL);
    work = obj->data;
    memset(work, 0, 0xAC);
    obj->stat |= 0x100;
    idx = obj->work[0];
    work->idx = idx;
    work->grp = obj->work[1];
    slot = obj->work[2];
    work->slot = slot;
    charNo = GwPlayerConf[idx].charNo;
    work->charNo = charNo;
    fn_1_1D98(idx, work->grp, work->charNo);
    work->dif = GwPlayerConf[idx].dif & 3;
    work->type = GwPlayerConf[idx].type;
    work->aiTimer = 0;
    mdl = CharModelCreate(charNo, 8);
    *obj->mdlId = mdl;
    Hu3DModelLayerSet(mdl, 3);
    for (i = 0; i < 8; i++) {
        mtn = CharMotionCreate(charNo, lbl_1_data_A8[i]);
        obj->mtnId[i] = mtn;
    }
    CharMotionDataClose(charNo);
    work->motion = -1;
    fn_1_4E94(obj, 0);
    unused = CharNpcDustVoiceOffSet(mdl, obj->mtnId[1], 0);
    unused = CharNpcDustVoiceOffSet(mdl, obj->mtnId[2], 1);
    unused = CharNpcDustVoiceOffSet(mdl, obj->mtnId[7], 0);
    CharModelStepFxSet(charNo, 2);
    obj->trans.x = work->pos.x = lbl_1_data_140[slot].x;
    obj->trans.y = work->pos.y = lbl_1_data_140[slot].y;
    obj->trans.z = work->pos.z = lbl_1_data_140[slot].z;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    work->rotY = 0.0f;
    actor = &work->actor;
    actor->flags = 1;
    actor->unk4 = 0;
    actor->unk8 = idx;
    actor->disabled = 0;
    actor->cbArg = obj;
    actor->callback = (void (*)(void *))fn_1_47C8;
    actor->pos = &work->pos;
    actor->radius = 150.0f;
    fn_1_DF30(actor);
    work->state = 0;
    work->stateTime = 0;
    work->voiceF = 1;
    obj->objFunc = fn_1_37C0;
}

void fn_1_37C0(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    s32 pad;
    float stkX;
    float stkY;

    work->btnDown = 0;
    work->btn = 0;
    work->aimAngle = 0.0f;
    work->speed = 0.0f;
    switch (work->state) {
        case 0:
            if (++work->stateTime < 10) {
                break;
            }
            work->actor.radius = 40.0f;
            work->state++;
        case 1:
            work->pos.x = lbl_1_data_140[work->slot].x;
            work->pos.z = lbl_1_data_140[work->slot].z;
            if (fn_1_1AE0() != 2) {
                break;
            }
            work->state++;
        case 2:
            if (fn_1_1AE0() != 2) {
                work->state++;
                work->stateTime = 0;
                work->lockF = 1;
            } else if (work->type != 0) {
                fn_1_48C8(obj);
            } else {
                pad = GwPlayerConf[work->idx].padNo;
                stkX = HuPadStkX[pad];
                stkY = -HuPadStkY[pad];
                work->btn = HuPadBtn[pad];
                work->btnDown = HuPadBtnDown[pad];
                work->aimAngle = HuAtan(stkX, stkY);
                work->speed = 0.017857144f * HuMagPoint2D(stkX, stkY);
                if (work->speed > 1.0f) {
                    work->speed = 1.0f;
                }
            }
            break;
        case 3:
            if (++work->stateTime < 0x14) {
                break;
            }
            work->state++;
            fn_1_4E94(obj, 0);
        case 4:
            if (fn_1_1AE0() == 3 && fn_1_1CB0() != 0) {
                work->state = 0;
                obj->objFunc = fn_1_3C3C;
            }
            break;
    }
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    fn_1_4658(obj);
    fn_1_443C(obj);
    work->pos.y = fn_1_BFE8(work->pos.x, work->pos.z);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_4380(obj);
}

void fn_1_3C3C(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    float targetX;
    float targetZ;
    float dist;
    float diff;
    float rem;
    u32 *arr;
    HuVecF otherPos;
    OMOBJ *other;
    u32 n;
    double adj;

    work->btnDown = 0;
    work->btn = 0;
    work->aimAngle = 0.0f;
    work->speed = 0.0f;
    work->vel.x = work->vel.y = work->vel.z = 0.0f;
    switch (work->state) {
        case 0:
            fn_1_1B70(work->idx);
            work->lockF = 0;
            work->busyF = 0;
            work->state++;
        case 1:
            fn_1_443C(obj);
            if (fn_1_1AF8() != 0) {
                work->state++;
                work->stateTime = 0;
            }
            break;
        case 2:
            if (++work->stateTime > 300.0) {
                work->actor.flags &= ~1;
            }
            if (fn_1_1B10() == 0) {
                targetX = 0.0f;
                targetZ = 0.0f;
                n = fn_1_1CE8();
            } else if (fn_1_1B40(work->idx) >= 0) {
                targetX = 0.0f;
                targetZ = 120.0f;
                n = fn_1_1CE8();
            } else {
                targetX = 0.0f;
                targetZ = -200.0f;
                n = fn_1_1D00();
            }
            arr = fn_1_1D18();
            dist = 85.0 * (n - 1);
            targetX = targetX + (-dist + 170.0 * arr[work->idx]);
            targetX -= work->pos.x;
            targetZ -= work->pos.z;
            dist = HuMagPoint2D(targetX, targetZ);
            if (dist > 10.0) {
                if (dist > 150.0) {
                    work->speed = 1.2f;
                } else if (dist > 50.0) {
                    work->speed = 0.8f;
                } else {
                    work->speed = 0.4f;
                }
                work->aimAngle = HuAtan(targetX, targetZ);
                other = fn_1_53D4(&work->pos, work->aimAngle, 30.0f, 100.0f);
                if (other != NULL && other != obj) {
                    fn_1_5708(other, &otherPos, NULL);
                    targetX = otherPos.x - work->pos.x;
                    targetZ = otherPos.z - work->pos.z;
                    diff = work->aimAngle - HuAtan(targetX, targetZ);
                    rem = fmod(diff, 360.0);
                    diff = rem;
                    if (diff < 0.0) {
                        diff += 360.0;
                    }
                    if (diff < 30.0) {
                        adj = 20.0;
                    } else {
                        adj = -20.0;
                    }
                    work->aimAngle = work->aimAngle + adj;
                }
                fn_1_443C(obj);
                fn_1_1BA0(work->idx, 0);
            } else {
                fn_1_1BA0(work->idx, 1);
                if (fn_1_1BFC(1) != 0) {
                    work->state++;
                    work->stateTime = 0;
                }
            }
            break;
        case 3:
            work->aimAngle = 0.0f;
            work->speed = 0.2f;
            fn_1_443C(obj);
            if (++work->stateTime >= 8) {
                work->state++;
                work->stateTime = 0;
                fn_1_1BA0(work->idx, 2);
            }
            break;
        case 4:
            fn_1_443C(obj);
            if (fn_1_1BFC(2) != 0) {
                if (++work->stateTime >= 0x14) {
                    work->voiceF = 0;
                    CharModelVoiceVolSet(work->charNo, 0x7F);
                    if (fn_1_1B10() != 0 && fn_1_1B40(work->idx) >= 0) {
                        fn_1_4E94(obj, 3);
                    } else {
                        fn_1_4E94(obj, 4);
                        fn_1_1DD8(work->idx);
                    }
                    work->state++;
                }
            }
            break;
        case 5:
            if (fn_1_5038(obj) != 0) {
                fn_1_1C80(work->idx);
            }
            break;
    }
    work->pos.y = fn_1_BFE8(work->pos.x, work->pos.z);
    PSVECAdd(&work->pos, &work->vel, &work->pos);
    fn_1_4380(obj);
}

void fn_1_4380(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;

    work->frame++;
    work->ovTime = work->ovTime - 1.0;
    CharModelVoicePanSet(work->charNo, fn_1_1EB0(&work->pos));
    if (work->voiceF != 0) {
        CharModelVoiceVolSet(work->charNo, fn_1_1F44(&work->pos));
    }
    if (work->busyF != 0 && fn_1_5038(obj) != 0) {
        work->busyF = 0;
    }
}

void fn_1_443C(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    float spd;
    float thr;
    float animSpd;
    s32 idleMot;
    s32 walkMot;
    s32 runMot;

    spd = work->speed;
    idleMot = 0;
    walkMot = 1;
    runMot = 2;
    if (work->holding != 0) {
        spd *= 0.7;
        idleMot = 6;
        walkMot = 7;
        runMot = 8;
    }
    if (spd > 0.05f && work->lockF == 0 && work->busyF == 0) {
        work->rotY = fn_1_2B7C(work->rotY, work->aimAngle, 0.3f);
        work->vel.x = 0.01666666753590107 * (550.0 * (spd * HuSin(work->aimAngle)));
        work->vel.z = 0.01666666753590107 * (550.0 * (spd * HuCos(work->aimAngle)));
        if (fn_1_5104(obj) != 0) {
            thr = 0.5f;
            if (work->motion == runMot) {
                thr = 0.45f;
            }
            if (spd > thr) {
                fn_1_4E94(obj, runMot);
                animSpd = spd;
            } else {
                fn_1_4E94(obj, walkMot);
                animSpd = spd / thr;
            }
            Hu3DMotionSpeedSet(*obj->mdlId, animSpd);
        }
    } else if (work->busyF == 0) {
        fn_1_4E94(obj, idleMot);
    }
}

void fn_1_4658(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    OMOBJ *id;
    s16 hookMdl;
    char *hook;

    if (work->lockF != 0) {
        if (work->holding != 0) {
            fn_1_575C(obj, 0);
            fn_1_4E94(obj, 9);
            work->busyF = 1;
        }
        return;
    }
    if (work->busyF == 0 && (work->btnDown & 0x100) != 0) {
        if (work->holding != 0) {
            fn_1_575C(obj, 1);
            fn_1_4E94(obj, 9);
            work->busyF = 1;
            fn_1_1FD8(0x63F, &work->pos);
            return;
        }
        id = fn_1_9D18(&work->pos, work->rotY, 45.0f, 100.0f);
        if (id != NULL) {
            hookMdl = fn_1_A368(id, obj);
            if (hookMdl >= 0) {
                work->holding = 1;
                work->heldSaru = id;
                hook = CharModelItemHookGet(work->charNo, 8, 0);
                Hu3DModelHookSet(*obj->mdlId, hook, hookMdl);
                fn_1_4E94(obj, 5);
                work->busyF = 1;
                fn_1_1FD8(0x63E, &work->pos);
            }
        }
    }
}

void fn_1_47C8(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    float strength;

    Hu3DModelPosSetV(*obj->mdlId, &work->pos);
    Hu3DModelRotSet(*obj->mdlId, 0.0f, work->rotY, 0.0f);
    switch (work->charNo) {
        case 5:
        case 2:
            strength = 15.0f;
            break;
        case 8:
            strength = 10.0f;
            break;
        default:
            strength = 20.0f;
            break;
    }
    if (work->holding != 0) {
        strength += 10.0;
    }
    fn_1_C424(work->pos.x, work->pos.z, strength);
}

void fn_1_48C8(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    M503_CPU_PARAM *param;
    HuVecF target;
    float dx;
    float dz;
    float dist;
    float ang;
    float spd;
    s32 changedF;

    param = &lbl_1_data_170[work->dif];
    changedF = 0;
    spd = param->speed;
    if (work->prevHold != work->holding) {
        work->prevHold = work->holding;
        changedF = 1;
    }
    if (work->holding == 0) {
        if (changedF != 0) {
            work->aiTimer = param->catchWait;
        }
        if (work->aiTimer <= 0) {
            if (work->targetSaru != NULL && (fn_1_A080(work->targetSaru, NULL, NULL) == 0 || work->aiTime > param->giveUp)) {
                work->targetSaru = NULL;
            }
            if (work->targetSaru == NULL) {
                work->targetSaru = fn_1_9D18(&work->pos, work->rotY, param->fov, param->range);
                work->aiTime = 0;
            }
            if (work->targetSaru != NULL) {
                fn_1_A080(work->targetSaru, &target, NULL);
                work->btnDown |= 0x100;
            } else {
                ang = 1.2 * (float)work->frame;
                ang += 90.0f * (float)work->idx;
                target.x = 100.0 * (3.2 * HuSin(ang));
                target.z = 100.0 * (3.2 * HuCos(ang));
                spd = 0.7f;
            }
        }
    } else {
        work->targetSaru = NULL;
        if (changedF != 0) {
            work->aiTimer = param->holdWait;
            if (1.52587890625e-05 * (float)(s32)(frand() & 0xFFFF) <= param->chance) {
                fn_1_A080(work->heldSaru, NULL, &work->aiTarget);
            } else {
                fn_1_A338((s32)(4.0 * (1.52587890625e-05 * (float)(s32)(frand() & 0xFFFF))), &work->aiTarget);
            }
        }
        if (work->aiTimer <= 0) {
            target = work->aiTarget;
            dx = target.x - work->pos.x;
            dz = target.z - work->pos.z;
            dist = HuMagPoint2D(dx, dz);
            if ((target.z < 0.0f && dist < 190.0) || (target.z >= 0.0f && dist < 240.0)) {
                work->btnDown |= 0x100;
            }
        }
    }
    if (work->aiTimer <= 0) {
        dx = target.x - work->pos.x;
        dz = target.z - work->pos.z;
        work->aimAngle = HuAtan(dx, dz);
        work->speed = spd;
    } else {
        work->aiTimer--;
    }
    work->aiTime++;
}

void fn_1_4E94(OMOBJ *obj, u32 motion)
{
    M503_PLAYER_WORK *work = obj->data;
    u32 attr = 0;
    s16 mdl;
    float shift;
    u32 motAttr;
    s16 overlay;

    mdl = *obj->mdlId;
    if (work->motion != motion && motion < 10) {
        if (work->motion < 0) {
            shift = 0.0f;
        } else {
            shift = 60.0f * lbl_1_data_C8[motion].shift;
        }
        work->motion = motion;
        motAttr = lbl_1_data_C8[motion].attr;
        Hu3DModelAttrReset(mdl, 0x40000A05);
        CharMotionShiftSet(work->charNo, obj->mtnId[lbl_1_data_C8[motion].motIdx], 0.0f, shift, motAttr);
        overlay = lbl_1_data_C8[motion].overlay;
        if (overlay >= 0) {
            Hu3DMotionOverlaySet(mdl, obj->mtnId[overlay]);
            work->ovTime = Hu3DMotionOverlayMaxTimeGet(mdl);
            if ((motAttr & 0x40000001) != 0) {
                attr |= 0x40000200;
            }
            if ((motAttr & 0x40000004) != 0) {
                attr |= 0x40000800;
            }
            Hu3DModelAttrSet(mdl, attr);
            return;
        }
        Hu3DMotionOverlayReset(mdl);
    }
}

s32 fn_1_5038(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;

    if (work->motion == -1) {
        return 1;
    }
    if (lbl_1_data_C8[work->motion].overlay >= 0) {
        if (work->ovTime <= 0.0) {
            return 1;
        }
        return 0;
    }
    if (CharMotionEndCheck(work->charNo) != 0 && CharMotionShiftIDGet(work->charNo) < 0) {
        return 1;
    }
    return 0;
}

s32 fn_1_5104(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    s32 ret = 0;

    if (CharMotionShiftIDGet(work->charNo) < 0) {
        ret = 1;
    }
    return ret;
}

s32 fn_1_5164(OMOBJ *obj, u32 motion)
{
    s32 ret = 0;

    if (fn_1_5038(obj) != 0) {
        fn_1_4E94(obj, motion);
        ret = 1;
    }
    return ret;
}

s32 fn_1_53B8(OMOBJ *obj)
{
    M503_PLAYER_WORK *work = obj->data;
    return work->idx;
}

OMOBJ *fn_1_53D4(HuVecF *pos, float angle, float fov, float range)
{
    OMOBJ *best = NULL;
    OMOBJ *other;
    M503_PLAYER_WORK *work;
    float bestDist = 100000.0f;
    float dx;
    float dy;
    float dz;
    float dist;
    float rem;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_30[i];
        work = other->data;
        dx = work->pos.x - pos->x;
        dy = work->pos.y - pos->y;
        dz = work->pos.z - pos->z;
        if (fov < 180.0) {
            dist = HuAtan(dx, dz);
            rem = fmod(dist - angle, 360.0);
            dist = rem;
            if (dist < 0.0f) {
                dist += 360.0f;
            }
            if (!(dist > fov) || !(dist < (360.0f - fov))) {
                goto inRange;
            }
        } else {
inRange:
            dist = HuMagPoint3D(dx, dy, dz);
            if (!(dist > range) && dist < bestDist) {
                bestDist = dist;
                best = other;
            }
        }
    }
    return best;
}

s32 fn_1_5708(OMOBJ *obj, HuVecF *pos, float *rotY)
{
    M503_PLAYER_WORK *work = obj->data;

    if (pos != NULL) {
        *pos = work->pos;
    }
    if (rotY != NULL) {
        *rotY = work->rotY;
    }
    return work->holding;
}

s32 fn_1_575C(OMOBJ *obj, s32 volatile mode)
{
    M503_PLAYER_WORK *work = obj->data;
    char *hook;
    s16 mdl;
    HuVecF pos;

    mdl = *obj->mdlId;
    if (work->holding == 0) {
        return 0;
    }
    hook = CharModelItemHookGet(work->charNo, 8, 0);
    Hu3DModelHookObjReset(mdl, hook);
    Hu3DModelObjPosGet(mdl, hook, &pos);
    fn_1_A438(work->heldSaru, &pos, mode);
    work->holding = 0;
    return 1;
}

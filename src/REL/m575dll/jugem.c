#define _MATH_H
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"

double cos(double);
void MgActorPosUpdate(MGACTOR *actorP, HuVecF *pos);

#define ABS_COS(x) ((cos(x) >= 0.0) ? cos(x) : -cos(x))

static void fn_1_CD90(M575Jugem *jugem, s32 arg1);

static char lbl_1_data_2E0[16] = "itemhook_sao";

void fn_1_C464(M575Jugem *jugem, M575Player *player)
{
    s16 model;
    M575CameraData *camera;

    camera = &player->camera;
    memset(jugem, 0, 0x48);
    jugem->player = player;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x82000C, 0x10000000, HEAP_MODEL));
    jugem->modelId = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camera->cameraBit);
    Hu3DModelLayerSet(model, 3);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelShadowSet(model);
    jugem->motIdA = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820013, 0x10000000, HEAP_MODEL));
    jugem->motIdC = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820014, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(model, jugem->motIdA);
    Hu3DMotionSpeedSet(model, 1.0f);
    Hu3DModelAttrSet(model, 0x40000001);
}

void fn_1_C5E0(M575Jugem *jugem)
{
    Hu3DMotionKill(jugem->motIdC);
    Hu3DMotionKill(jugem->motIdA);
    Hu3DModelKill(jugem->modelId);
    memset(jugem, 0, 0x48);
}

void fn_1_C630(M575Jugem *jugem)
{
    Vec dir;
    Vec work;
    Vec hookPos;
    Mtx mtx;
    f32 ang;
    f32 mag;
    M575Player *player;
    M575Char *carried;
    M575Char *other;
    M575Ten *ten;

    carried = jugem->carried;
    player = jugem->player;
    ten = &player->ten;
    if (jugem->pos.y < -400.0f) {
        Hu3DModelShadowDispOff(jugem->modelId);
    } else {
        Hu3DModelShadowDispOn(jugem->modelId);
    }
    switch (jugem->state) {
    case 0:
        break;
    case 1:
        if (carried == 0) {
            jugem->state = 0;
        } else {
            jugem->pos.x = jugem->target.x = jugem->carried->pos->x;
            jugem->pos.y = jugem->target.y = 2000.0f;
            jugem->pos.z = jugem->target.z = -600.0f;
            Hu3DModelPosSet(jugem->modelId, jugem->pos.x, jugem->pos.y, jugem->pos.z);
            Hu3DModelAttrReset(jugem->modelId, 1);
            Hu3DModelObjPosGet(jugem->modelId, lbl_1_data_2E0, &work);
            PSVECSubtract(&work, &jugem->pos, &jugem->hookOfs);
            jugem->hookOfs.y -= 120.0f;
            jugem->state++;
        }
        break;
    case 2:
        jugem->target.y -= 80.0f;
        if (jugem->pos.y < -3000.0f) {
            jugem->timer = 0;
            jugem->state++;
        }
        break;
    case 3:
        fn_1_CD90(jugem, 1);
        jugem->timer = 0;
        jugem->state++;
        break;
    case 4:
        if (carried == 0) {
            jugem->state = 0;
        } else {
            jugem->target.y += 70.0f;
            other = &player->chara[0] == carried ? &player->chara[1] : &player->chara[0];
            if (jugem->pos.y > 100.0f) {
                if (other->grabbed != 0 || (!other->rel.x && !other->rel.z)) {
                    ang = 360.0f * ((f32)(frand() % 10000) / 10000.0f);
                    dir = (Vec){ 0.0f, 0.0f, -1.0f };
                    PSMTXRotRad(mtx, 'Y', 0.017453292f * ang);
                    PSMTXMultVec(mtx, &dir, &dir);
                    PSVECScale(&dir, &dir, 150.0f);
                    jugem->swing.x = dir.x;
                    jugem->swing.y = 400.0f;
                    jugem->swing.z = dir.z;
                } else {
                    dir = other->rel;
                    dir.y = 0.0f;
                    PSVECScale(&dir, &dir, -1.0f);
                    mag = PSVECMag(&dir);
                    if (mag < 50.0f) {
                        PSVECScale(&dir, &dir, 50.0f / mag);
                    } else if (mag > 150.0f) {
                        PSVECScale(&dir, &dir, 150.0f / mag);
                    }
                    jugem->swing.x = dir.x;
                    jugem->swing.y = 400.0f;
                    jugem->swing.z = dir.z;
                }
                jugem->timer = 0;
                jugem->state++;
            }
        }
        break;
    case 5:
        work.x = jugem->swing.x * ABS_COS((3.141592653589793 * (f64)ten->angle) / 180.0);
        work.y = jugem->swing.y;
        work.z = jugem->swing.z * ABS_COS((3.141592653589793 * (f64)ten->angle) / 180.0);
        PSVECAdd(&jugem->target, &jugem->hookOfs, &hookPos);
        PSVECSubtract(&work, &hookPos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 20.0f);
        PSVECAdd(&jugem->target, &dir, &jugem->target);
        PSVECAdd(&jugem->pos, &jugem->hookOfs, &hookPos);
        PSVECSubtract(&work, &hookPos, &dir);
        mag = PSVECMag(&dir);
        if (mag < 40.0f) {
            fn_1_CD90(jugem, 0);
            jugem->carried = NULL;
            jugem->timer = 0;
            jugem->state++;
        }
        break;
    case 6:
        jugem->target.y += 40.0f;
        if (jugem->pos.z > -600.0f) {
            jugem->target.z -= 20.0f;
        }
        if (jugem->pos.y > 2000.0f) {
            Hu3DModelAttrSet(jugem->modelId, 1);
            jugem->timer = 0;
            jugem->state = 0;
        }
        break;
    }
    PSVECSubtract(&jugem->target, &jugem->pos, &dir);
    PSVECScale(&dir, &dir, 0.1f);
    PSVECAdd(&jugem->pos, &dir, &jugem->pos);
    Hu3DModelPosSet(jugem->modelId, jugem->pos.x, jugem->pos.y, jugem->pos.z);
}

static void fn_1_CD90(M575Jugem *jugem, s32 arg1)
{
    Vec hookPos;
    M575Char *carried;

    carried = jugem->carried;
    if (carried != 0) {
        if (arg1 != 0) {
            fn_1_5C88(carried, 0);
            Hu3DMotionShiftSet(carried->modelId, carried->motIds[6], 0.0f, 4.0f, 0x40000001);
            Hu3DMotionShiftSet(jugem->modelId, jugem->motIdC, 0.0f, 4.0f, 0);
            jugem->carrying = 1;
            Hu3DModelHookSet(jugem->modelId, lbl_1_data_2E0, carried->modelId);
            Hu3DModelPosSet(carried->modelId, 0.0f, -120.0f, 0.0f);
            Hu3DModelRotSet(carried->modelId, 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(carried->modelId, 1.0f, 1.0f, 1.0f);
            Hu3DModelAttrReset(carried->modelId, 1);
            return;
        }
        Hu3DModelObjPosGet(jugem->modelId, lbl_1_data_2E0, &hookPos);
        PSVECSubtract(&hookPos, &jugem->pos, &jugem->hookOfs);
        jugem->hookOfs.y -= 120.0f;
        PSVECAdd(&jugem->pos, &jugem->hookOfs, carried->pos);
        MgActorPosUpdate(carried->mgPlayer->actor, carried->pos);
        Hu3DModelHookReset(jugem->modelId);
        fn_1_5C88(carried, 1);
        MgPlayerModeLandSet(carried->mgPlayer, 0);
        Hu3DMotionShiftSet(jugem->modelId, jugem->motIdA, 0.0f, 4.0f, 0x40000001);
        carried->mgPlayer->actor->velY = 0.0f;
        carried->mgPlayer->actor->rotY = carried->rot->y;
        MgPlayerModeSet(carried->mgPlayer, 2);
        carried->grabbed = 0;
        jugem->carrying = 0;
        jugem->carried = NULL;
    }
}

void fn_1_CFE4(M575Jugem *jugem, M575Char *chara)
{
    if (jugem->carried == 0) {
        jugem->carried = chara;
    }
    if (jugem->state == 0) {
        jugem->state = 1;
    }
}

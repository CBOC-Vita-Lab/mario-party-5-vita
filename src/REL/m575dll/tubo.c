#define _MATH_H
#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "game/mg/actman.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "string.h"

#include "REL/m575dll.h"

double sin(double);
double cos(double);
double acos(double);
double atan2(double, double);

#define M575_ANGLE(x, z)                                                                                              \
    (180.0 * (atan2((x), (z)) / 3.141592653589793) > 180.0                                                          \
         ? 180.0 * (atan2((x), (z)) / 3.141592653589793) - 360.0                                                    \
         : (180.0 * (atan2((x), (z)) / 3.141592653589793) <= -180.0                                                 \
                ? 360.0 + 180.0 * (atan2((x), (z)) / 3.141592653589793)                                             \
                : 180.0 * (atan2((x), (z)) / 3.141592653589793)))

static s32 fn_1_AAAC(M575Tubo *tubo, M575Char *chara);

// NONMATCHING: reg weights; original keeps tubo in r31/model r30, reproduced with one tubo->modelId2 read (99.4%)
void fn_1_9BC8(M575Tubo *tubo, M575Player *player)
{
    M575CameraData *camera;
    M575Player *p;
    s16 model;

    p = player;
    camera = &player->camera;
    memset(tubo, 0, 0x14C);
    tubo->player = player;
    if (p->index == 0) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820009, 0x10000000, HEAP_MODEL));
        tubo->modelId = model;
    } else {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820008, 0x10000000, HEAP_MODEL));
        tubo->modelId = model;
    }
    Hu3DModelPosSet(model, 0.0f, 320.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camera->cameraBit);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelAttrReset(model, 1);
    tubo->pos = &Hu3DData[model].pos;
    tubo->mtx = Hu3DData[model].mtx;
    Hu3DModelShadowSet(model);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x82000D, 0x10000000, HEAP_MODEL));
    tubo->modelId2 = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camera->cameraBit);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelAttrSet(model, 1);
    tubo->pos2 = &Hu3DData[model].pos;
    tubo->mtx2 = Hu3DData[model].mtx;
    tubo->motId = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820017, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(model, tubo->motId);
    Hu3DMotionSpeedSet(tubo->modelId2, 1.0f);
    Hu3DModelAttrReset(model, 0x40000001);
    fn_1_9320(&tubo->rigid, 1, 500.0f, 1.0f, 0.0f);
    PSMTXIdentity(tubo->spin);
}

void fn_1_9E8C(M575Tubo *tubo)
{
    fn_1_96F8(&tubo->rigid);
    Hu3DMotionKill(tubo->motId);
    Hu3DModelKill(tubo->modelId2);
    Hu3DModelKill(tubo->modelId);
    memset(tubo, 0, 0x14C);
}

void fn_1_9EE4(M575Tubo *tubo)
{
    M575Player *player;
    M575Game *game;
    M575Rigid *rb;
    Mtx tmp;
    Vec side;
    Vec spawn;
    Vec dir;
    Vec axis;
    Vec up;
    Quaternion qA;
    Quaternion qB;
    Quaternion qC;
    f32 angle;
    f32 ratio;
    f32 dot;
    f32 size;
    f32 rad;
    f32 maxTime;
    s32 flag;

    player = tubo->player;
    game = player->game;
    rb = &tubo->rigid;
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    switch (tubo->state) {
        case 0:
            tubo->hop = 0.0f;
            tubo->maxTilt = 0.0f;
            break;
        case 1:
            ratio = (f32)tubo->timer / 30.0f;
            tubo->hop = sin((3.141592653589793 * (f64)(180.0f * ratio)) / 180.0);
            tubo->hop = 130.0f * tubo->hop;
            PSMTXRotRad(tmp, 'Y', 0.34906584f);
            PSMTXConcat(tubo->spin, tmp, tubo->spin);
            if (tubo->timer++ > 0x1E) {
                PSMTXIdentity(tubo->spin);
                tubo->state = 0;
            }
            break;
    }
    tubo->bob = (f32)(game->frameCnt % 120) / 120.0f;
    tubo->bob = 15.0 * sin((3.141592653589793 * (f64)(360.0f * tubo->bob)) / 180.0);
    tubo->bob += 320.0f;
    fn_1_9728(rb);
    rb->unkC0 = (Vec){ 0.0f, 0.0f, 0.0f };
    PSVECScale(&rb->pos, &rb->pos, 0.7f);
    PSVECScale(&rb->angMom, &rb->angMom, 0.7f);
    fn_1_AAAC(tubo, &player->chara[0]);
    fn_1_AAAC(tubo, &player->chara[1]);
    angle = 0.0f;
    dir.x = rb->rot[1][0];
    dir.y = rb->rot[1][1];
    dir.z = rb->rot[1][2];
    PSVECNormalize(&dir, &dir);
    dot = PSVECDotProduct(&dir, &up);
    rad = acos(dot);
    angle = 180.0 * (rad / 3.141592653589793);
    if (angle > 60.0f) {
        side.x = dir.x;
        side.y = 0.0f;
        side.z = dir.z;
        PSVECNormalize(&side, &side);
        PSVECCrossProduct(&up, &side, &axis);
        PSMTXRotAxisRad(tmp, &axis, 1.0471976f);
        PSMTXMultVec(tmp, &up, &side);
        fn_1_2D5C(&qA, &dir, &side);
        C_QUATMtx(&qB, rb->rot);
        PSQUATMultiply(&qA, &qB, &qC);
        PSMTXQuat(rb->rot, &qC);
    }
    if (angle > 3.0f) {
        ratio = ((angle >= 0.0f ? angle : -angle) - 3.0f) / 60.0f;
        ratio = ratio > 1.0f ? 1.0f : (ratio < 0.2f ? 0.2f : ratio);
        PSVECSubtract(&up, &dir, &side);
        PSVECNormalize(&side, &side);
        PSVECScale(&side, &side, 0.0001f * ratio);
        PSVECScale(&dir, &dir, 100.0f);
        fn_1_9B58(rb, &side, &dir);
    }
    tubo->pos->y = tubo->bob + tubo->hop;
    PSMTXConcat(rb->rot, tubo->spin, tmp);
    PSMTXCopy(tmp, tubo->mtx);
    if (tubo->maxTilt < angle) {
        tubo->maxTilt = angle;
    }
    if (tubo->state == 1 && tubo->timer == 0xF && game->state < 5) {
        side.x = rb->rot[1][0];
        side.y = rb->rot[1][1];
        side.z = rb->rot[1][2];
        if (side.x || side.y || side.z) {
            PSVECNormalize(&side, &side);
        } else {
            side.y = 1.0f;
        }
        PSVECScale(&side, &spawn, 100.0f);
        PSVECAdd(&spawn, tubo->pos, &spawn);
        side.x = rb->rot[1][0];
        side.y = rb->rot[1][1];
        side.z = rb->rot[1][2];
        side.y = 0.0f;
        if (side.x || side.z) {
            PSVECNormalize(&side, &side);
        } else {
            side.z = 1.0f;
        }
        angle = M575_ANGLE(side.x, side.z);
        angle = angle + ((60.0f * ((f32)(frand() % 10000) / 10000.0f)) - 30.0f);
        side.x = sin(3.141592653589793 * angle / 180.0);
        side.y = 0.0f;
        side.z = cos(3.141592653589793 * angle / 180.0);
        ratio = (tubo->maxTilt >= 0.0f ? tubo->maxTilt : -tubo->maxTilt) / 45.0f;
        ratio = ratio > 1.0f ? 1.0f : (ratio < 0.5f ? 0.5f : ratio);
        PSVECScale(&side, &side, 400.0f * ratio);
        flag = 0;
        size = 16.0f;
        if (tubo->hitIdx < game->unk2604 && tubo->hitCount >= game->unk2606[tubo->hitIdx]) {
            flag = 1;
            tubo->hitIdx++;
        }
        fn_1_B240(&player->coin, flag, &spawn, &side, size);
        tubo->hitCount++;
        Hu3DMotionTimeSet(tubo->modelId2, 0.0f);
        Hu3DModelAttrReset(tubo->modelId2, 1);
    }
    maxTime = Hu3DMotionMaxTimeGet(tubo->modelId2);
    if (Hu3DMotionTimeGet(tubo->modelId2) < maxTime) {
        side.x = rb->rot[1][0];
        side.y = rb->rot[1][1];
        side.z = rb->rot[1][2];
        if (side.x || side.y || side.z) {
            PSVECNormalize(&side, &side);
        } else {
            side.y = 1.0f;
        }
        PSVECScale(&side, &spawn, 100.0f);
        PSVECAdd(&spawn, tubo->pos, &spawn);
        PSMTXCopy(rb->rot, tubo->mtx2);
        *tubo->pos2 = spawn;
        return;
    }
    Hu3DModelAttrSet(tubo->modelId2, 1);
}

static s32 fn_1_AAAC(M575Tubo *tubo, M575Char *chara)
{
    M575Player *player;
    M575Rigid *rb;
    f32 charTop;
    f32 tuboY;
    f32 ratio;
    f32 dy;
    f32 dist;
    f32 tuboTop;
    f32 charY;
    s32 hit;
    Vec at;
    Vec diff;
    Vec push;

    player = chara->player;
    rb = &tubo->rigid;
    charY = chara->pos->y;
    charTop = chara->pos->y + chara->height;
    tuboY = tubo->pos->y;
    tuboTop = 120.0f + tuboY;
    dy = 0.0f;
    hit = 0;
    if ((charY >= tuboY && charTop < tuboTop) || (charY <= tuboY && charTop > tuboTop) || (charTop >= tuboY && charTop < tuboTop)) {
        diff.x = chara->pos->x - tubo->pos->x;
        diff.y = 0.0f;
        diff.z = chara->pos->z - tubo->pos->z;
        dist = PSVECMag(&diff);
        if (dist < 130.0f && chara->mgPlayer->actor->velY > 0.0f) {
            if ((charTop - tuboY >= 0.0f ? charTop - tuboY : -(charTop - tuboY)) < 130.0f - dist) {
                dy = charTop - tuboY;
                chara->pos->y -= (dy >= 0.0f ? dy : -dy);
                MgActorPosUpdate(chara->mgPlayer->actor, chara->pos);
                if (tubo->state == 0) {
                    at = diff;
                    diff.x = 0.0f;
                    diff.y = 0.001f;
                    diff.z = 0.0f;
                    fn_1_9B58(rb, &diff, &at);
                    tubo->state = 1;
                    tubo->timer = 0;
                    chara->frame = 0;
                    if (chara->mgPlayer->actor->velY > 0.0f) {
                        ratio = chara->height / 210.0f;
                        ratio = 1.0f - (ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio));
                        chara->mgPlayer->actor->velY = -chara->mgPlayer->actor->velY * ratio;
                        MgPlayerModeSet(chara->mgPlayer, 2);
                    }
                    omVibrate(chara->slot, 0xF, 6, 6);
                    if (player->index == 0) {
                        fn_1_530(0x934);
                    } else if (player->index == 1) {
                        fn_1_530(0x935);
                    }
                }
            } else {
                PSVECNormalize(&diff, &push);
                PSVECScale(&push, &push, 130.0f - dist);
                PSVECAdd(chara->pos, &push, chara->pos);
                MgActorPosUpdate(chara->mgPlayer->actor, chara->pos);
            }
            hit = 1;
        }
    }
    return hit;
}

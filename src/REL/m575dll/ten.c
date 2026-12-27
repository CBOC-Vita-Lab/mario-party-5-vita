#define _MATH_H
#include "game/data.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"

double acos(double);

// NONMATCHING: reg weights; original keeps ten in r31/model r30, reproduced with one ten->modelId2 read (98%)
void fn_1_4BCC(M575Ten *ten, M575Player *playerArg)
{
    M575Player *player;
    M575CameraData *camera;
    s16 model;

    player = playerArg;
    camera = &player->camera;
    memset(ten, 0, 0x118);
    ten->player = playerArg;
    if (player->index == 0) {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820007, 0x10000000, HEAP_MODEL));
        ten->modelId = model;
        ten->motionId = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820016, 0x10000000, HEAP_MODEL));
    } else {
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820006, 0x10000000, HEAP_MODEL));
        ten->modelId = model;
        ten->motionId = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820015, 0x10000000, HEAP_MODEL));
    }
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camera->cameraBit);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelAttrReset(model, 1);
    Hu3DModelShadowMapSet(model);
    ten->modelPos = &Hu3DData[model].pos;
    ten->modelMtx = Hu3DData[model].mtx;
    Hu3DMotionSet(model, ten->motionId);
    Hu3DModelAttrSet(model, 0x40000001);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x82000E, 0x10000000, HEAP_MODEL));
    ten->modelId2 = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, camera->cameraBit);
    Hu3DModelLayerSet(model, 0);
    Hu3DModelAttrSet(ten->modelId2, 1);
    ten->model2Pos = &Hu3DData[model].pos;
    ten->model2Mtx = Hu3DData[model].mtx;
    fn_1_9320(&ten->rigid, 0, 750.0f, 4.0f, 1.3f);
}

void fn_1_4E98(M575Ten *ten)
{
    fn_1_96F8(&ten->rigid);
    Hu3DMotionKill(ten->motionId);
    Hu3DModelKill(ten->modelId2);
    Hu3DModelKill(ten->modelId);
    memset(ten, 0, 0x118);
}

// NONMATCHING: acos result moves (98%)
void fn_1_4EF0(M575Ten *ten)
{
    Vec dirB;
    Vec dirA;
    Vec axis;
    Vec up;
    Mtx rotMtx;
    Quaternion qA;
    Quaternion qB;
    Quaternion qC;
    Quaternion qD;
    Quaternion qE;
    Quaternion qF;
    f64 acosVal;
    f32 rad;
    f32 angle;
    f32 clampB;
    f32 clampA;
    M575Player *player;
    M575Game *game;
    M575Rigid *rb;

    player = ten->player;
    game = player->game;
    rb = &ten->rigid;
    fn_1_9728(rb);
    PSMTXCopy(rb->rot, ten->modelMtx);
    PSMTXCopy(rb->rot, ten->model2Mtx);
    ten->modelPos->y = -65.0f;
    ten->model2Pos->y = -65.0f;
    rb->unkC0 = (Vec){ 0.0f, 0.0f, 0.0f };
    PSVECScale(&rb->pos, &rb->pos, 0.9f);
    PSVECScale(&rb->angMom, &rb->angMom, 0.9f);
    up = (Vec){ 0.0f, 1.0f, 0.0f };
    dirA.x = rb->rot[1][0];
    dirA.y = rb->rot[1][1];
    dirA.z = rb->rot[1][2];
    PSVECNormalize(&dirA, &dirA);
    acosVal = acos(PSVECDotProduct(&dirA, &up));
    rad = acosVal;
    angle = 180.0 * (rad / 3.141592653589793);
    if (angle > 30.0f) {
        dirB.x = dirA.x;
        dirB.y = 0.0f;
        dirB.z = dirA.z;
        PSVECNormalize(&dirB, &dirB);
        PSVECCrossProduct(&up, &dirB, &axis);
        PSMTXRotAxisRad(rotMtx, &axis, 0.5235988f);
        PSMTXMultVec(rotMtx, &up, &dirB);
        fn_1_2D5C(&qA, &dirA, &dirB);
        C_QUATMtx(&qB, rb->rot);
        PSQUATMultiply(&qA, &qB, &qC);
        PSMTXQuat(rb->rot, &qC);
        angle = 30.0f;
    }
    if (game->state >= 5) {
        dirB.x = dirA.x;
        dirB.y = 0.0f;
        dirB.z = dirA.z;
        angle = 0.98f * (ten->angle - 0.5f);
        if (angle > 90.0f) {
            clampB = 90.0f;
        } else {
            if (angle < 0.0f) {
                clampA = 0.0f;
            } else {
                clampA = angle;
            }
            clampB = clampA;
        }
        angle = clampB;
        PSVECNormalize(&dirB, &dirB);
        PSVECCrossProduct(&up, &dirB, &axis);
        PSMTXRotAxisRad(rotMtx, &axis, 0.017453292f * angle);
        PSMTXMultVec(rotMtx, &up, &dirB);
        fn_1_2D5C(&qD, &dirA, &dirB);
        C_QUATMtx(&qE, rb->rot);
        PSQUATMultiply(&qD, &qE, &qF);
        PSMTXQuat(rb->rot, &qF);
    }
    ten->prevAngle = ten->angle;
    ten->angle = angle;
    if (ten->prevAngle < 25.0f && ten->angle > 25.0f && ten->soundTimer == 0) {
        if (player->index == 0) {
            fn_1_530(0x930);
        } else if (player->index == 1) {
            fn_1_530(0x931);
        }
        ten->soundTimer = 0x1E;
    }
    if (ten->soundTimer != 0) {
        ten->soundTimer--;
    }
    if (ten->unk1C != 0) {
        ten->unk1C--;
    }
}

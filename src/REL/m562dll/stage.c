#define _MATH_H
#include "REL/m562dll.h"

#include "game/frand.h"
#include "game/hu3d.h"
#include "string.h"

extern double sin(double x);

// Stage floor: 5x4 tiles that can swap models, shake and fall away
void fn_1_5688(M562Stage *stage, M562Work *work);
void fn_1_5BE4(M562Stage *stage);
void fn_1_5CAC(M562Stage *stage);
static void fn_1_60F8(M562Tile *tile, s16 gridX, s16 gridZ, M562Stage *stage);
static void fn_1_62A8(M562Tile *tile);
static void fn_1_62E8(M562Tile *tile);

float lbl_1_data_C8[16] = { 0.0f };
Vec lbl_1_data_108 = { 0.0f, -3300.0f, -26000.0f };

void fn_1_5688(M562Stage *stage, M562Work *work)
{
    M562Work *w = work;
    M562Camera *camera = &w->camera[0];
    s16 mdl;
    s16 k;
    s16 x;
    s16 z;
    M562Tile *tile;

    memset(stage, 0, sizeof(M562Stage));
    stage->work = work;
    stage->shakeSnd = -1;
    mdl = Hu3DModelCreateData(0x750000);
    stage->mdl5A8 = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750001);
    stage->mdl5AA = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750002);
    stage->mdl5AC = mdl;
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750005);
    stage->mdl5AE = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750006);
    stage->mdl5B0 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdl, 1);
    stage->mot5B2 = Hu3DJointMotionData(mdl, 0x75002A);
    Hu3DMotionSet(mdl, stage->mot5B2);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    mdl = Hu3DModelCreateData(0x750007);
    stage->mdl5B4 = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelShadowMapSet(mdl);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreateData(0x750003);
    stage->mdl5B6 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DMotionSpeedSet(mdl, 0.4f);
    stage->mot5B8 = Hu3DJointMotionData(mdl, 0x750028);
    Hu3DMotionSet(mdl, stage->mot5B8);
    Hu3DModelAttrReset(mdl, 0x40000001);
    stage->play5BC = 0;
    mdl = Hu3DModelCreateData(0x750004);
    stage->mdl5C0 = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrSet(mdl, 1);
    stage->mot5C2 = Hu3DJointMotionData(mdl, 0x750029);
    Hu3DMotionSet(mdl, stage->mot5C2);
    Hu3DModelAttrReset(mdl, 0x40000001);
    k = 0;
    for (z = 0; z < 4; z++) {
        for (x = 0; x < 5; x++) {
            tile = &stage->tile[k];
            fn_1_60F8(tile, x, z, stage);
            k++;
        }
    }
}

void fn_1_5BE4(M562Stage *stage)
{
    s32 i;
    M562Tile *tile;

    for (i = 0; i < 20; i++) {
        tile = &stage->tile[i];
        fn_1_62A8(tile);
    }
    Hu3DMotionKill(stage->mot5C2);
    Hu3DModelKill(stage->mdl5C0);
    Hu3DMotionKill(stage->mot5B8);
    Hu3DModelKill(stage->mdl5B6);
    Hu3DModelKill(stage->mdl5B4);
    Hu3DMotionKill(stage->mot5B2);
    Hu3DModelKill(stage->mdl5B0);
    Hu3DModelKill(stage->mdl5AE);
    Hu3DModelKill(stage->mdl5AC);
    Hu3DModelKill(stage->mdl5AA);
    Hu3DModelKill(stage->mdl5A8);
    memset(stage, 0, sizeof(M562Stage));
}

// NONMATCHING: float local register assignment (maxTime/t/lim/mag) differs; logic matches
void fn_1_5CAC(M562Stage *stage)
{
    M562Work *work = stage->work;
    M562Tile *tile;
    float clamped;
    float mag;
    float val;
    float hi;
    float maxTime;
    float lo;
    float t;
    Vec diff;
    float lim;
    float ratio;
    s32 i;

    switch (stage->mode) {
        case 0:
            if (work->stage != 4) {
                if (work->stage == 3) {
                    for (i = 0; i < 20; i++) {
                        tile = &stage->tile[i];
                        fn_1_62E8(tile);
                        if (stage->shake != 0) {
                            t = (float)stage->shake / 120.0f;
                            VECSubtract(&tile->pos, &stage->shakePos, &diff);
                            diff.y = 0.0f;
                            mag = VECMag(&diff);
                            lim = 2000.0f * t;
                            hi = 400.0f + lim;
                            ratio = (mag - lim) / (hi - lim);
                            if (ratio > 1.0f) {
                                clamped = 1.0f;
                            } else {
                                if (ratio < 0.0f) {
                                    lo = 0.0f;
                                } else {
                                    lo = ratio;
                                }
                                clamped = lo;
                            }
                            ratio = clamped;
                            val = (1.0f - t) * (60.0 * sin(3.141592653589793 * (180.0f * ratio) / 180.0));
                            tile->pos.y = val;
                        }
                    }
                    if (stage->shake != 0) {
                        if (stage->shake < 80) {
                            if (stage->shakeSnd < 0) {
                                stage->shakeSnd = fn_1_814(0x8A8);
                            }
                        } else if (stage->shakeSnd >= 0) {
                            fn_1_83C(stage->shakeSnd);
                            stage->shakeSnd = -1;
                        }
                        if (++stage->shake >= 120) {
                            stage->shake = 0;
                        }
                    }
                }
            } else {
                for (i = 0; i < 20; i++) {
                    tile = &stage->tile[i];
                    Hu3DModelAttrSet(tile->mdl, 1);
                }
                Hu3DModelAttrReset(stage->mdl5AE, 1);
                Hu3DModelAttrReset(stage->mdl5B0, 1);
                Hu3DModelAttrReset(stage->mdl5B4, 1);
                Hu3DModelAttrSet(stage->mdl5B6, 1);
                Hu3DModelAttrSet(stage->mdl5C0, 1);
                stage->mode = 1;
            }
            break;
        case 1:
            if (work->stage != 4) {
                for (i = 0; i < 20; i++) {
                    tile = &stage->tile[i];
                    Hu3DModelAttrReset(tile->mdl, 1);
                }
                Hu3DModelAttrSet(stage->mdl5AE, 1);
                Hu3DModelAttrSet(stage->mdl5B0, 1);
                Hu3DModelAttrSet(stage->mdl5B4, 1);
                stage->mode = 0;
            }
            break;
    }
    if (stage->play5BC != 0) {
        maxTime = Hu3DMotionMaxTimeGet(stage->mdl5B6);
        if (Hu3DMotionTimeGet(stage->mdl5B6) >= maxTime) {
            Hu3DModelAttrSet(stage->mdl5B6, 1);
            stage->play5BC = 0;
        }
    }
    if (stage->play5C4 != 0) {
        maxTime = Hu3DMotionMaxTimeGet(stage->mdl5C0);
        if (Hu3DMotionTimeGet(stage->mdl5C0) >= maxTime) {
            Hu3DModelAttrSet(stage->mdl5C0, 1);
            stage->play5C4 = 0;
        }
    }
}

static void fn_1_60F8(M562Tile *tile, s16 gridX, s16 gridZ, M562Stage *stage)
{
    M562Stage *self = stage;
    M562Work *work = self->work;
    M562Camera *camera = &work->camera[0];
    s16 mdl;
    Vec v;

    memset(tile, 0, sizeof(M562Tile));
    tile->stage = stage;
    tile->gridX = gridX;
    tile->gridZ = gridZ;
    mdl = Hu3DModelLink(stage->mdl5A8);
    tile->mdl = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 0);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x1000);
    Hu3DModelShadowMapSet(mdl);
    v.x = -500.0f + 250.0f * gridX;
    v.y = 0.0f;
    v.z = -375.0f + 250.0f * gridZ;
    Hu3DModelPosSet(mdl, v.x, v.y, v.z);
    tile->pos = v;
}

static void fn_1_62A8(M562Tile *tile)
{
    Hu3DModelKill(tile->mdl);
    memset(tile, 0, sizeof(M562Tile));
}

// NONMATCHING: operand order/constant load placement of one float expression differs (98.9%)
static void fn_1_62E8(M562Tile *tile)
{
    M562Stage *stage = tile->stage;
    M562Work *work = stage->work;
    M562Camera *camera = &work->camera[0];
    M562Light *light = &work->light;
    Vec dir;
    float dist;
    float t;
    float clamped;
    float lo;
    s16 mdl;

    switch (tile->state) {
        case 0:
            if (tile->change != 0) {
                Hu3DModelShadowMapObjReset(tile->mdl);
                Hu3DModelKill(tile->mdl);
                mdl = Hu3DModelLink(stage->mdl5AA);
                tile->mdl = mdl;
                Hu3DModelAmbSet(tile->mdl, light->amb.x, light->amb.y, light->amb.z);
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(mdl, camera->camNo);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelAttrReset(mdl, 1);
                Hu3DModelAttrSet(mdl, 0x1000);
                Hu3DModelShadowMapSet(mdl);
                Hu3DModelPosSet(mdl, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DMotionTimeSet(stage->mdl5B6, 0.0f);
                Hu3DModelPosSet(stage->mdl5B6, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DModelAttrReset(stage->mdl5B6, 1);
                stage->play5BC = 1;
                tile->change = 0;
                tile->state++;
            }
            break;
        case 1:
            if (tile->change != 0) {
                Hu3DModelShadowMapObjReset(tile->mdl);
                Hu3DModelKill(tile->mdl);
                mdl = Hu3DModelLink(stage->mdl5AC);
                tile->mdl = mdl;
                Hu3DModelAmbSet(tile->mdl, light->amb.x, light->amb.y, light->amb.z);
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(mdl, camera->camNo);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelAttrReset(mdl, 1);
                Hu3DModelAttrSet(mdl, 0x1000);
                Hu3DModelShadowMapSet(mdl);
                Hu3DModelPosSet(mdl, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DMotionTimeSet(stage->mdl5B6, 0.0f);
                Hu3DModelPosSet(stage->mdl5B6, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DModelAttrReset(stage->mdl5B6, 1);
                stage->play5BC = 1;
                tile->change = 0;
                tile->state++;
            }
            break;
        case 2:
            if (tile->change != 0) {
                Hu3DModelShadowMapObjReset(tile->mdl);
                Hu3DModelKill(tile->mdl);
                mdl = Hu3DModelLink(stage->mdl5A8);
                tile->mdl = mdl;
                Hu3DModelAmbSet(tile->mdl, light->amb.x, light->amb.y, light->amb.z);
                Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(mdl, camera->camNo);
                Hu3DModelLayerSet(mdl, 0);
                Hu3DModelAttrSet(mdl, 0x1000);
                Hu3DModelShadowMapSet(mdl);
                Hu3DModelPosSet(mdl, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DMotionTimeSet(stage->mdl5C0, 0.0f);
                Hu3DModelPosSet(stage->mdl5C0, tile->pos.x, tile->pos.y, tile->pos.z);
                Hu3DModelAttrReset(stage->mdl5C0, 1);
                stage->play5C4 = 1;
                Hu3DModelAttrSet(mdl, 1);
                tile->change = 0;
                tile->state = 3;
            }
            break;
        case 10:
            tile->fallSpeed = 0.0f;
            t = (float)(frand() % 10000) / 10000.0f;
            tile->rotSpeed.x = 3.0f * t;
            t = (float)(frand() % 10000) / 10000.0f;
            tile->rotSpeed.y = 3.0f * t;
            t = (float)(frand() % 10000) / 10000.0f;
            tile->rotSpeed.z = 3.0f * t;
            tile->state++;
            // fallthrough
        case 11:
            tile->fallSpeed -= 1.5f;
            tile->pos.y += tile->fallSpeed;
            if (tile->pos.y < -1000.0f) {
                tile->fallSpeed = 0.0f;
                tile->state = 20;
            }
            break;
        case 20:
            tile->pos.y = -5000.0f;
            t = (float)(frand() % 10000) / 10000.0f;
            tile->vel.x = 200.0f * (t - 0.5f);
            t = (float)(frand() % 10000) / 10000.0f;
            tile->vel.y = 50.0f * (t - 0.5f);
            tile->vel.z = 0.0f;
            tile->state++;
            // fallthrough
        case 21:
            VECSubtract(&lbl_1_data_108, &tile->pos, &dir);
            dist = VECMag(&dir);
            t = dist / 20000.0f;
            if (t > 1.0f) {
                clamped = 1.0f;
            } else {
                if (t < 0.0f) {
                    lo = 0.0f;
                } else {
                    lo = t;
                }
                clamped = lo;
            }
            t = 1.0f - clamped;
            t = 0.1f + 0.9f * (t * t);
            VECNormalize(&dir, &dir);
            VECScale(&dir, &dir, 100.0f);
            tile->vel.x += dir.x * t;
            tile->vel.y += dir.y * t;
            tile->vel.z += 0.2f * (dir.z * t);
            VECAdd(&tile->pos, &tile->vel, &tile->pos);
            if (dist < 1000.0f || tile->pos.z < lbl_1_data_108.z) {
                Hu3DModelAttrSet(tile->mdl, 1);
                tile->state = 30;
            }
            break;
        case 30:
            break;
    }
    tile->rot.x += tile->rotSpeed.x;
    tile->rot.y += tile->rotSpeed.y;
    tile->rot.z += tile->rotSpeed.z;
    Hu3DModelPosSet(tile->mdl, tile->pos.x, tile->pos.y, tile->pos.z);
    Hu3DModelRotSet(tile->mdl, tile->rot.x, tile->rot.y, tile->rot.z);
}

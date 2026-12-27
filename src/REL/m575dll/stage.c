#define _MATH_H
#include "game/data.h"
#include "game/frand.h"
#include "game/hu3d.h"
#include "string.h"

#include "REL/m575dll.h"

static void fn_1_4538(M575StageItem *item, s16 index, M575Stage *stage);
static void fn_1_463C(M575StageItem *item);
PORT_GLOBAL s32 fn_1_46B4(M575StageItem *item);

void fn_1_3DE0(M575Stage *stage, M575Player *playerArg)
{
    s32 i;
    M575StageItem *item;
    M575Player *player;
    M575CameraData *camera;

    player = playerArg;
    camera = &player->camera;
    memset(stage, 0, 0xB68);
    stage->player = playerArg;
    if (player->index == 0) {
        s16 model;

        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820000, 0x10000000, HEAP_MODEL));
        stage->modelId8 = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, 0x11);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        stage->motId14 = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x82000F, 0x10000000, HEAP_MODEL));
        Hu3DMotionSet(model, stage->motId14);
        Hu3DModelAttrSet(model, 0x40000001);
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820001, 0x10000000, HEAP_MODEL));
        stage->modelIdA = model;
        Hu3DModelAttrSet(model, 1);
        for (i = 0; i < 0x3C; i++) {
            item = &stage->items[i];
            fn_1_4538(item, i, stage);
            item->pos = (Vec){ 0.0f, 0.0f, 0.0f };
            item->home = item->pos;
            item->home.z = item->pos.z = 50.0f + (400.0f + (100.0f * (f32)i));
        }
        stage->itemsActive = 1;
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820002, 0x10000000, HEAP_MODEL));
        stage->modelIdC = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, 0x11);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        stage->motId16 = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820010, 0x10000000, HEAP_MODEL));
        Hu3DMotionSet(model, stage->motId16);
        Hu3DModelAttrSet(model, 0x40000001);
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820003, 0x10000000, HEAP_MODEL));
        stage->modelIdE = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, 1);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        stage->motId18 = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820011, 0x10000000, HEAP_MODEL));
        Hu3DMotionSet(model, stage->motId18);
        Hu3DModelAttrSet(model, 0x40000001);
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820004, 0x10000000, HEAP_MODEL));
        stage->modelId10 = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, 0x11);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        model = Hu3DModelCreate(HuDataSelHeapReadNum(0x820005, 0x10000000, HEAP_MODEL));
        stage->modelId12 = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 8000.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, 0x11);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        stage->motId1A = Hu3DJointMotion(model, HuDataSelHeapReadNum(0x820012, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrReset(model, 0x40000001);
    }
    stage->motTime = 0.0f;
}

void fn_1_4360(M575Stage *stage)
{
    s32 i;
    M575Player *player;

    player = stage->player;
    if (player->index == 0) {
        for (i = 0; i < 0x3C; i++) {
            fn_1_463C(&stage->items[i]);
        }
        Hu3DMotionKill(stage->motId1A);
        Hu3DMotionKill(stage->motId18);
        Hu3DMotionKill(stage->motId16);
        Hu3DMotionKill(stage->motId14);
        Hu3DModelKill(stage->modelId12);
        Hu3DModelKill(stage->modelId10);
        Hu3DModelKill(stage->modelIdE);
        Hu3DModelKill(stage->modelIdC);
        Hu3DModelKill(stage->modelIdA);
        Hu3DModelKill(stage->modelId8);
    }
    memset(stage, 0, 0xB68);
}

void fn_1_442C(M575Stage *stage)
{
    M575Player *player;
    M575Game *game;
    s32 i;
    f32 time;

    player = stage->player;
    game = player->game;
    if (player->index == 0 && stage->itemsActive != 0) {
        for (i = 0; i < 0x3C; i++) {
            fn_1_46B4(&stage->items[i]);
        }
    }
    if (game->state == 4) {
        time = Hu3DMotionTimeGet(stage->modelIdC);
        if (stage->motTime < 90.0f && time >= 90.0f) {
            if (player->index == 0) {
                fn_1_530(0x932);
            } else if (player->index == 1) {
                fn_1_530(0x933);
            }
        }
        stage->motTime = time;
    }
}

static void fn_1_4538(M575StageItem *item, s16 index, M575Stage *stageArg)
{
    M575Stage *stage;
    M575Player *player;
    M575CameraData *camera;
    s16 model;

    stage = stageArg;
    player = stage->player;
    camera = &player->camera;
    memset(item, 0, 0x30);
    if (player->index == 0) {
        item->stage = stageArg;
        item->index = index;
        model = Hu3DModelLink(stage->modelIdA);
        item->modelId = model;
        Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, camera->cameraBit);
        Hu3DModelLayerSet(model, 0);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelShadowMapSet(model);
    }
}

static void fn_1_463C(M575StageItem *item)
{
    M575Stage *stage;
    M575Player *player;

    stage = item->stage;
    player = stage->player;
    if (player->index != 0) {
        memset(item, 0, 0x30);
        return;
    }
    Hu3DModelKill(item->modelId);
    memset(item, 0, 0x30);
}

PORT_GLOBAL s32 fn_1_46B4(M575StageItem *item)
{
    Vec delta;
    Vec spawn;
    f32 t;
    f32 clamped;
    f32 clampA;
    f32 dir;
    f32 absV;
    f32 limit;
    M575Char *chara;
    M575Stage *stage;
    M575Player *player;
    M575Char *chara1;
    s32 ret;

    stage = item->stage;
    player = stage->player;
    chara = &player->chara[0];
    chara1 = &player->chara[1];
    t = ((chara->pos->z - 400.0f) - 50.0f) / 5000.0f;
    if (t > 1.0f) {
        clamped = 1.0f;
    } else {
        if (t < 0.0f) {
            clampA = 0.0f;
        } else {
            clampA = t;
        }
        clamped = clampA;
    }
    t = clamped;
    ret = 0;
    switch (item->state) {
    case 0:
        limit = (item->pos.z - 50.0f) + (100.0f * (1.0f - t));
        if (chara->pos->z < limit) {
            item->state++;
        }
        break;
    case 1:
        item->velY = (-20.0f * (1.0f - t)) - 0.1f;
        item->state++;
        break;
    case 2:
        item->velY += 1.5f;
        if (!(item->pos.y < 0.0f)) {
            spawn.x = (item->pos.x - 100.0f) + (200.0f * ((f32)(frand() % 10000) / 10000.0f));
            spawn.y = item->pos.y;
            spawn.z = item->pos.z;
            fn_1_E55C(1, &spawn);
            item->state++;
        }
        break;
    case 3:
        item->velY += 1.5f;
        if (item->pos.y > 100.0f) {
            item->rotTarget = 20.0f + (60.0f * ((f32)(frand() % 10000) / 10000.0f));
            if ((frand() & 1) != 0) {
                dir = -1.0f;
            } else {
                dir = 1.0f;
            }
            item->rotTarget *= dir;
            item->state++;
        }
        break;
    case 4:
        if (0.1f * item->velY >= 0.0f) {
            absV = 0.1f * item->velY;
        } else {
            absV = -(0.1f * item->velY);
        }
        item->velY -= 0.8f + absV;
        if (item->pos.y < -3000.0f) {
            Hu3DModelAttrSet(item->modelId, 1);
            item->state++;
        }
        break;
    case 5:
        break;
    }
    item->home.y += item->velY;
    PSVECSubtract(&item->home, &item->pos, &delta);
    PSVECScale(&delta, &delta, 0.2f);
    PSVECAdd(&item->pos, &delta, &item->pos);
    Hu3DModelPosSet(item->modelId, item->pos.x, item->pos.y, item->pos.z);
    item->rot += 0.05f * (item->rotTarget - item->rot);
    Hu3DModelRotSet(item->modelId, 0.0f, 0.0f, item->rot);
    return ret;
}

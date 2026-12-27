#define _MATH_H
#define HU_ORIG_Hu3D_NOPROTO // original has no prototype for Hu3D3Dto2D (implicit int)
#include "game/data.h"
#include "game/charman.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/mg/colman.h"
#include "game/object.h"
#include "string.h"

#include "REL/m575dll.h"

// original callers passed the pan as a plain int (no s16 narrowing): K&R-style declaration
extern void fn_1_5B0();

static void fn_1_B2E0(M575CoinItem *item, M575Coin *volatile coin);
static void fn_1_B324(M575CoinItem *volatile item);
static s32 fn_1_B354(M575CoinItem *item);
static void fn_1_B91C(M575CoinItem *item, u16 type, Vec *pos, Vec *vel, f32 launch);
static void fn_1_BB6C(M575CoinItem *item);
static void fn_1_BC18(M575CoinItem *item, M575Ten *ten);
static s32 fn_1_C184(M575CoinItem *item, M575Char *chara);

// NONMATCHING: reg weights; original keeps coin in r31/model r30, reproduced with one coin->modelId2 read (99%)
void fn_1_AEF0(M575Coin *coin, M575Player *volatile player)
{
    s32 i;
    s16 model;

    memset(coin, 0, 0x2A8);
    coin->player = player;
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x82000A, 0x10000000, HEAP_MODEL));
    coin->modelId = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(model, 1);
    model = Hu3DModelCreate(HuDataSelHeapReadNum(0x82000B, 0x10000000, HEAP_MODEL));
    coin->modelId2 = model;
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(coin->modelId2, 1);
    for (i = 0; i < 8; i++) {
        fn_1_B2E0(&coin->items[i], coin);
    }
}

void fn_1_B074(M575Coin *coin)
{
    s32 i;

    for (i = 0; i < 8; i++) {
        fn_1_B324(&coin->items[i]);
    }
    Hu3DModelKill(coin->modelId2);
    Hu3DModelKill(coin->modelId);
    memset(coin, 0, 0x2A8);
}

void fn_1_B0E8(M575Coin *coin)
{
    M575Player *player;
    M575Char *chara0;
    M575Char *chara1;
    M575CoinItem *item;
    Vec diff;
    f32 dist;
    s32 i;

    player = coin->player;
    chara0 = &player->chara[0];
    chara1 = &player->chara[1];
    chara0->target = NULL;
    chara0->targetDist = 1000000.0f;
    chara1->target = NULL;
    chara1->targetDist = 1000000.0f;
    for (i = 0; i < 8; i++) {
        item = &coin->items[i];
        if (fn_1_B354(item) != 0) {
            fn_1_BB6C(item);
        }
        if (item->active != 0) {
            PSVECSubtract(chara0->pos, item->pos, &diff);
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            if (dist < chara0->targetDist || item->type == 1) {
                chara0->target = item;
                chara0->targetDist = dist;
            }
            PSVECSubtract(chara1->pos, item->pos, &diff);
            diff.y = 0.0f;
            dist = PSVECMag(&diff);
            if (dist < chara1->targetDist || item->type == 1) {
                chara1->target = item;
                chara1->targetDist = dist;
            }
        }
    }
}

// NONMATCHING: original calls fn_1_B91C without a prototype (lhz r4 straight into the arg, no clrlwi) (95%)
M575CoinItem *fn_1_B240(M575Coin *coin, volatile u16 type, Vec *volatile pos, Vec *volatile vel, volatile f32 launch)
{
    M575CoinItem *item;
    s32 i;

    item = NULL;
    for (i = 0; i < 8; i++) {
        if (coin->items[i].active == 0) {
            item = &coin->items[i];
            fn_1_B91C(item, type, pos, vel, launch);
            break;
        }
    }
    return item;
}

static void fn_1_B2E0(M575CoinItem *item, M575Coin *volatile coin)
{
    memset(item, 0, 0x54);
    item->coin = coin;
}

static void fn_1_B324(M575CoinItem *volatile item)
{
    memset(item, 0, 0x54);
}

static s32 fn_1_B354(M575CoinItem *item)
{
    M575Player *player;
    M575Game *game;
    M575Coin *coin;
    M575Ten *ten;
    Vec next;
    f32 ratio;
    f32 angle;

    coin = item->coin;
    player = coin->player;
    ten = &player->ten;
    game = player->game;
    if (item->active == 0) {
        return 0;
    }
    if (game->state >= 5) {
        if ((item->frame & 1) != 0) {
            Hu3DModelAttrReset(item->modelId, 1);
        } else {
            Hu3DModelAttrSet(item->modelId, 1);
        }
        if (item->frame++ > 0x3C) {
            return 1;
        }
        return 0;
    }
    item->vel.y += -0.8f;
    if (item->pos->y < -3000.0f) {
        return 1;
    }
    if (item->landed == 0) {
        next = *item->pos;
        if (item->vel.y > 0.0f) {
            ratio = (item->vel.y >= 0.0f ? item->vel.y : -item->vel.y) / (item->launch >= 0.0f ? item->launch : -item->launch);
            ratio = 1.0f - (ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio));
            next.x = item->home.x + (ratio * (0.2f * (item->goal.x - item->home.x)));
            next.z = item->home.z + (ratio * (0.2f * (item->goal.z - item->home.z)));
            item->peakY = item->pos->y;
        } else {
            if (item->pos->y < 0.0f) {
                ratio = 1.0f;
            } else {
                ratio = (item->pos->y >= 0.0f ? item->pos->y : -item->pos->y) / (item->peakY >= 0.0f ? item->peakY : -item->peakY);
                ratio = 1.0f - (ratio > 1.0f ? 1.0f : (ratio < 0.0f ? 0.0f : ratio));
            }
            next.x = item->home.x + ((0.2f + (0.8f * ratio)) * (item->goal.x - item->home.x));
            next.z = item->home.z + ((0.2f + (0.8f * ratio)) * (item->goal.z - item->home.z));
        }
        next.y = item->pos->y + item->vel.y;
        PSVECSubtract(&next, item->pos, &item->vel);
        *item->pos = next;
    } else {
        PSVECAdd(item->pos, &item->vel, item->pos);
    }
    if (item->type == 0) {
        angle = (f32)(game->frameCnt % 30) / 30.0f;
        angle *= 360.0f;
        Hu3DModelRotSet(item->modelId, 0.0f, angle, 0.0f);
    } else {
        Hu3DModelRotSet(item->modelId, 0.0f, 0.0f, 0.0f);
    }
    fn_1_BC18(item, ten);
    if (fn_1_C184(item, &player->chara[0]) != 0) {
        return 1;
    }
    if (fn_1_C184(item, &player->chara[1]) != 0) {
        return 1;
    }
    return 0;
}

static void fn_1_B91C(M575CoinItem *item, u16 type, Vec *pos, Vec *vel, f32 launch)
{
    M575Coin *coin;
    M575Player *player;
    M575CameraData *camera;
    s16 model;

    coin = item->coin;
    player = coin->player;
    camera = &player->camera;
    if (item->active == 0 && ColMapInitCheck() != 0) {
        item->type = type;
        item->launch = launch;
        model = 0;
        if (type == 1) {
            model = Hu3DModelLink(coin->modelId2);
            item->modelId = model;
            Hu3DModelScaleSet(model, 1.0f, 1.0f, 1.0f);
        } else {
            model = Hu3DModelLink(coin->modelId);
            item->modelId = model;
            Hu3DModelScaleSet(model, 1.33f, 1.33f, 1.33f);
        }
        Hu3DModelPosSet(model, pos->x, pos->y, pos->z);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(model, camera->cameraBit);
        Hu3DModelLayerSet(model, 4);
        Hu3DModelAttrReset(model, 1);
        Hu3DModelShadowSet(model);
        item->pos = &Hu3DData[model].pos;
        item->mtx = Hu3DData[model].mtx;
        item->pos->x = pos->x;
        item->pos->y = pos->y;
        item->pos->z = pos->z;
        item->home.x = pos->x;
        item->home.y = pos->y;
        item->home.z = pos->z;
        item->vel.x = 0.0f;
        item->vel.y = launch;
        item->vel.z = 0.0f;
        item->goal.x = vel->x;
        item->goal.y = 0.0f;
        item->goal.z = vel->z;
        item->unk4 = 0;
        item->frame = 0;
        item->landed = 0;
        item->active = 1;
    }
}

static void fn_1_BB6C(M575CoinItem *item)
{
    Hu3DModelKill(item->modelId);
    item->unk4 = 0;
    item->frame = 0;
    item->type = 0;
    item->modelId = 0;
    item->pos = 0;
    item->mtx = 0;
    item->vel = (Vec){ 0.0f, 0.0f, 0.0f };
    item->active = 0;
}

static void fn_1_BC18(M575CoinItem *item, M575Ten *ten)
{
    M575Player *player;
    M575Rigid *rb;
    Mtx invMtx;
    Mtx rotMtx;
    Vec rel;
    Vec rel2;
    Vec normal;
    Vec cross;
    Vec pos2d;
    Vec up;
    f32 dist;
    f32 pan;
    f32 dot;
    s32 seId;
    s32 seHandle;

    player = ten->player;
    rb = &ten->rigid;
    normal.x = rb->rot[1][0];
    normal.y = rb->rot[1][1];
    normal.z = rb->rot[1][2];
    rel = *item->pos;
    PSMTXCopy(rb->rotInv, invMtx);
    PSMTXMultVec(invMtx, &rel, &rel);
    rel.x *= -1.0f;
    rel.z *= -1.0f;
    PSVECSubtract(&rel, ten->modelPos, &rel);
    item->rel = rel;
    rel2 = rel;
    rel2.y = 0.0f;
    dist = PSVECMag(&rel2);
    if (rel.y < 115.0f && dist < 450.0f && rel.y > -115.0f) {
        if (item->vel.y < -16.0f) {
            Hu3D3Dto2D(item->pos, player->camera.cameraBit, &pos2d);
            pan = 2.0f * ((pos2d.x / 576.0f) - 0.5f);
            pan = player->index == 0 ? 48.0f + (16.0f * pan) : 80.0f + (16.0f * pan);
            if (item->type == 1) {
                seId = 0x14;
            } else {
                seId = 0x12;
            }
            seHandle = fn_1_530(seId);
            fn_1_5B0(seHandle, (s32)pan);
        }
        dist = 115.0f - rel.y;
        PSVECNormalize(&normal, &rel2);
        PSVECScale(&rel2, &rel2, dist);
        PSVECAdd(item->pos, &rel2, item->pos);
        up = (Vec){ 0.0f, 1.0f, 0.0f };
        rel2.x = normal.x;
        rel2.y = 0.0f;
        rel2.z = normal.z;
        if (rel2.x || rel2.z) {
            PSVECNormalize(&rel2, &rel2);
            PSVECCrossProduct(&up, &rel2, &cross);
            PSMTXRotAxisRad(rotMtx, &cross, 0.017453292f * (0.25f * ten->angle));
            PSMTXMultVec(rotMtx, &up, &normal);
        }
        dot = PSVECDotProduct(&normal, &item->vel);
        rel2.x = 2.0f * dot * normal.x;
        rel2.y = 2.0f * dot * normal.y;
        rel2.z = 2.0f * dot * normal.z;
        PSVECSubtract(&rel2, &item->vel, &rel2);
        rel2.y *= -0.7f;
        if ((rel2.y >= 0.0f ? rel2.y : -rel2.y) < 8.0f) {
            rel2.y = rel2.y < 0.0f ? -8.0f : 8.0f;
        }
        item->vel.y = rel2.y;
        rel2.y = 0.0f;
        PSVECScale(&rel2, &rel2, -0.7f);
        dist = PSVECMag(&rel2);
        if (dist < 2.0f) {
            PSVECNormalize(&rel2, &rel2);
            PSVECScale(&rel2, &rel2, 2.0f);
        }
        item->vel.x = rel2.x;
        item->vel.z = rel2.z;
        item->landed = 1;
        PSVECAdd(item->pos, &item->vel, item->pos);
    }
}

static s32 fn_1_C184(M575CoinItem *item, M575Char *chara)
{
    M575Player *player;
    M575Score *score;
    M575Game *game;
    M575CameraData *camera;
    s32 hit;
    s32 seId;
    s32 seHandle;
    f32 charTop;
    f32 pan;
    f32 coinBot;
    f32 coinTop;
    f32 charY;
    f32 dist;
    Vec diff;
    Vec pos2d;

    player = chara->player;
    game = player->game;
    score = &player->score;
    camera = &player->camera;
    charY = chara->pos->y;
    charTop = chara->pos->y + chara->height;
    coinBot = item->pos->y - 50.0f;
    coinTop = 50.0f + item->pos->y;
    if (game->state >= 5) {
        return 0;
    }
    hit = 0;
    if ((charY >= coinBot && charTop < coinTop) || (charY <= coinBot && charTop > coinTop) || (charTop >= coinBot && charTop < coinTop)) {
        diff.x = chara->pos->x - item->pos->x;
        diff.y = 0.0f;
        diff.z = chara->pos->z - item->pos->z;
        dist = PSVECMag(&diff);
        if (chara->grabbed == 0 && dist < 100.0f) {
            CharEffectCoinGlowCreate(camera->cameraBit, item->pos);
            if (item->type == 1) {
                score->value += 5;
            } else {
                score->value += 1;
            }
            Hu3D3Dto2D(item->pos, player->camera.cameraBit, &pos2d);
            pan = 2.0f * ((pos2d.x / 576.0f) - 0.5f);
            pan = player->index == 0 ? 48.0f + (16.0f * pan) : 80.0f + (16.0f * pan);
            if (item->type == 1) {
                seId = 0x13;
            } else {
                seId = 7;
            }
            seHandle = fn_1_530(seId);
            fn_1_5B0(seHandle, (s32)pan);
            omVibrate(chara->slot, 0xF, 6, 6);
            hit = 1;
        }
    }
    return hit;
}

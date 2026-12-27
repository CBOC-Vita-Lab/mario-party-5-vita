#include "dolphin.h"
#include "game/data.h"
#include "game/charman.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "string.h"

#include "REL/m510dll.h"


// ending scene work (size 0x9C0), lbl_1_bss_7824
typedef struct M510End_s {
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s16 mdlA;
    /* 0x006 */ s16 mdlB;
    /* 0x008 */ s16 mdlC;
    /* 0x00A */ s16 mdlD;
    /* 0x00C */ s16 mdlE;
    /* 0x00E */ s16 mdlF;
    /* 0x010 */ s16 mdlG;
    /* 0x012 */ s16 mdlH;
    /* 0x014 */ s16 mtnA;
    /* 0x016 */ s16 mtnB;
    /* 0x018 */ s16 mtnC;
    /* 0x01A */ s16 mtnD;
    /* 0x01C */ s16 mtnE;
    /* 0x01E */ char unk1E[2];
    /* 0x020 */ M510EndSmall small[16];
    /* 0x1A0 */ M510EndTile tile[64];
    /* 0x9A0 */ s32 unk9A0;
    /* 0x9A4 */ s32 unk9A4;
    /* 0x9A8 */ float unk9A8;
    /* 0x9AC */ float unk9AC;
    /* 0x9B0 */ float unk9B0;
    /* 0x9B4 */ float unk9B4;
    /* 0x9B8 */ float unk9B8;
    /* 0x9BC */ float unk9BC;
} M510End;

#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"

extern double sin(double x);
extern double cos(double x);

extern M510Game *lbl_1_bss_0;

s32 fn_1_75C(s32 arg);
s32 fn_1_5B4(s32 seNo);
float fn_1_2840(float start, float end, float time);

void fn_1_9B0C(M510Game *game);
void fn_1_A454(void);
s32 fn_1_A4F4(M510Game *game);
s32 fn_1_B350(M510Game *game);
void fn_1_B4A4(M510Game *game);
void fn_1_B8F4(M510Game *game);
void fn_1_B958(M510EndSmall *small);
void fn_1_BE48(M510Game *game, Vec *pos);
void fn_1_BEC4(M510EndTile *tile);

static Vec lbl_1_data_450 = { 0.0f, 2935.0f, 30070.0f };
static Vec lbl_1_data_45C = { 0.0f, 230.0f, 400.0f };
static Vec lbl_1_data_468 = { 0.0f, 0.0f, 0.0f };
static Vec lbl_1_data_474 = { 0.0f, 0.0f, 0.0f };
static s32 lbl_1_data_480 = 1;
static Vec lbl_1_data_4A4 = { 385.0f, 130.0f, -940.0f };
static Vec lbl_1_data_4B0 = { 670.0f, 185.0f, -860.0f };
static Vec lbl_1_data_4BC = { 360.0f, 40.0f, -850.0f };
static Vec lbl_1_data_4C8 = { 635.0f, 65.0f, -720.0f };

static s16 lbl_1_bss_7820;
static M510End lbl_1_bss_7824;

// NONMATCHING: register allocation / stack layout only
void fn_1_9B0C(M510Game *volatile game)
{
    M510Camera *camera = &game->camera;
    s16 mdl;
    s32 i;

    memset(&lbl_1_bss_7824, 0, sizeof(M510End));
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x440008, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlA = mdl;
    Hu3DModelPosSet(mdl, -300.0f, 300.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 10.0f, 10.0f, 10.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    lbl_1_bss_7824.mtnA = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x440019, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, lbl_1_bss_7824.mtnA);
    Hu3DModelAttrSet(mdl, 0x40000001);
    lbl_1_bss_7824.mdlB = Hu3DModelCreate(HuDataSelHeapReadNum(0x440009, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlC = Hu3DModelCreate(HuDataSelHeapReadNum(0x44000A, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlD = Hu3DModelCreate(HuDataSelHeapReadNum(0x44000B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlE = Hu3DModelCreate(HuDataSelHeapReadNum(0x44000C, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlB, 1);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlC, 1);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlD, 1);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlE, 1);
    lbl_1_bss_7824.mtnB = Hu3DJointMotion(lbl_1_bss_7824.mdlB, HuDataSelHeapReadNum(0x44001A, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_7824.mdlB, lbl_1_bss_7824.mtnB);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlB, 0x40000001);
    lbl_1_bss_7824.mtnC = Hu3DJointMotion(lbl_1_bss_7824.mdlC, HuDataSelHeapReadNum(0x44001B, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_7824.mdlC, lbl_1_bss_7824.mtnC);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlC, 0x40000001);
    lbl_1_bss_7824.mtnD = Hu3DJointMotion(lbl_1_bss_7824.mdlD, HuDataSelHeapReadNum(0x44001C, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_7824.mdlD, lbl_1_bss_7824.mtnD);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlD, 0x40000001);
    lbl_1_bss_7824.mtnE = Hu3DJointMotion(lbl_1_bss_7824.mdlE, HuDataSelHeapReadNum(0x44001D, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_7824.mdlE, lbl_1_bss_7824.mtnE);
    Hu3DModelAttrSet(lbl_1_bss_7824.mdlE, 0x40000001);
    for (i = 0; i < 16; i++) {
        M510EndSmall *small = &lbl_1_bss_7824.small[i];

        memset(small, 0, sizeof(M510EndSmall));
        mdl = Hu3DModelLink(lbl_1_bss_7824.mdlA);
        small->mdlId = mdl;
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdl, 10.0f, 10.0f, 10.0f);
        Hu3DModelCameraSet(mdl, camera->camNo);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelAttrSet(mdl, 1);
        small->idx = i;
    }
    for (i = 0; i < 64; i++) {
        M510EndTile *tile = &lbl_1_bss_7824.tile[i];

        memset(tile, 0, sizeof(M510EndTile));
        if (i % 4 == 0) {
            mdl = Hu3DModelLink(lbl_1_bss_7824.mdlB);
            tile->mdlId = mdl;
        } else if (i % 4 == 1) {
            mdl = Hu3DModelLink(lbl_1_bss_7824.mdlC);
            tile->mdlId = mdl;
        } else if (i % 4 == 2) {
            mdl = Hu3DModelLink(lbl_1_bss_7824.mdlD);
            tile->mdlId = mdl;
        } else {
            mdl = Hu3DModelLink(lbl_1_bss_7824.mdlE);
            tile->mdlId = mdl;
        }
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdl, 10.0f, 10.0f, 10.0f);
        Hu3DModelCameraSet(mdl, camera->camNo);
        Hu3DModelLayerSet(mdl, 4);
        Hu3DModelAttrSet(mdl, 1);
        tile->idx = i;
    }
    lbl_1_data_480 = 1;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x44000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlF = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x440010, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlG = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x440011, 0x10000000, HEAP_MODEL));
    lbl_1_bss_7824.mdlH = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, camera->camNo);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 1);
    lbl_1_bss_7824.unk9A8 = lbl_1_bss_7824.unk9AC = 0.0f;
    lbl_1_bss_7824.unk9B0 = lbl_1_bss_7824.unk9B4 = 0.0f;
    lbl_1_bss_7824.unk9B8 = lbl_1_bss_7824.unk9BC = 0.0f;
    lbl_1_bss_7824.unk9A4 = 0;
    lbl_1_bss_7820 = 0;
}

void fn_1_A454(void)
{

    Hu3DModelKill(lbl_1_bss_7824.mdlH);
    Hu3DModelKill(lbl_1_bss_7824.mdlG);
    Hu3DModelKill(lbl_1_bss_7824.mdlF);
    Hu3DModelKill(lbl_1_bss_7824.mdlB);
    Hu3DModelKill(lbl_1_bss_7824.mdlA);
    Hu3DMotionKill(lbl_1_bss_7824.mtnB);
    Hu3DMotionKill(lbl_1_bss_7824.mtnA);
    memset(&lbl_1_bss_7824, 0, sizeof(M510End));
}

s32 fn_1_A4F4(M510Game *game)
{
    M510Camera *camera = &game->camera;
    M510Stage *stage = &game->stage;
    s32 done = 0;
    s32 i;
    s32 ok;
    s32 count;
    s32 slot;
    s32 winners[4];
    M510Player *player;
    M510PlayerModel *model;
    M510Fan *fan;
    float (*mtx)[4];
    float t;
    float ang;

    switch (game->unkE) {
    case 0:
        lbl_1_data_468 = camera->pos;
        lbl_1_data_474 = camera->at;
        camera->pos = lbl_1_data_450;
        camera->pos.x = lbl_1_data_468.x;
        camera->at = lbl_1_data_45C;
        camera->at.x = lbl_1_data_474.x;
        camera->smooth = 0.05f;
        for (i = 0; i < 4; i++) {
            player = &game->player[i];
            model = &player->model;
            Hu3DModelHookReset(model->mdlId);
            mtx = Hu3DData[model->batMdl].mtx;
            Hu3DModelObjMtxGet(model->mdlId, CharModelItemHookGet(model->charNo, 1, 1), mtx);
            Hu3DModelObjPosGet(model->mdlId, CharModelItemHookGet(model->charNo, 1, 1), &model->hand);
            mtx[0][3] = mtx[1][3] = mtx[2][3] = 0.0f;
            Hu3DModelPosSet(model->batMdl, model->hand.x, model->hand.y, model->hand.z);
            Hu3DMotionShiftSet(model->mdlId, model->obj->mtnId[1], 0.0f, 4.0f, 0x40000001);
            model->state = 0;
        }
        game->step = 0;
        game->unkE = 1;
        break;
    case 1:
        ok = 1;
        t = (float)game->step / 60.0f;
        t = M510_CLAMP(t, 0.0f, 1.0f);
        for (i = 0; i < 4; i++) {
            player = &game->player[i];
            model = &player->model;
            ang = (model->rot.y >= 0.0f) ? model->rot.y : -model->rot.y;
            if (ang > 3.0f) {
                model->rot.y = M510_ANGLE(fn_1_2840(0.0f, M510_ANGLE(model->rot.y), 0.9f));
                omSetRot(model->obj, 0.0f, model->rot.y, 0.0f);
                ok = 0;
            } else if (model->state == 0) {
                Hu3DMotionShiftSet(model->mdlId, model->obj->mtnId[0], 0.0f, 4.0f, 0x40000001);
                model->state = 1;
                ok = 0;
            }
            mtx = Hu3DData[model->batMdl].mtx;
            Hu3DModelRotSet(model->batMdl, 2.0f * (360.0f * t), 0.0f, 0.0f);
            Hu3DModelPosSet(model->batMdl, model->hand.x, model->hand.y + (400.0f * t), model->hand.z - (300.0f * t));
            Hu3DModelScaleSet(model->batMdl, 1.0f - t, 1.0f - t, 1.0f - t);
        }
        game->step++;
        if (ok != 0 && game->step > 60) {
            for (i = 0; i < 4; i++) {
                player = &game->player[i];
                model = &player->model;
                Hu3DModelAttrSet(model->batMdl, 1);
            }
            game->step = 0;
            game->unkE = 2;
        }
        break;
    case 2:
        if (fn_1_B350(game) != 0) {
            game->unk2530 = GameMesCreate(14, game->record);
            game->step = 0;
            game->unkE = 3;
            fn_1_75C(0x86);
            if (lbl_1_bss_0->isCom == 0) {
                game->score.value = game->record;
                game->score.pulse = 1;
            }
        } else {
            game->step = 0;
            game->unkE = 5;
        }
        break;
    case 3:
        if (game->unk2530 >= 0 && GameMesStatGet(game->unk2530) == 0) {
            game->unk2530 = -1;
            game->step = 0;
            game->unkE = 4;
        }
        break;
    case 4:
        if (game->step++ > 30) {
            game->step = 0;
            game->unkE = 5;
        }
        break;
    case 5:
        count = 0;
        winners[3] = winners[2] = winners[1] = winners[0] = -1;
        for (i = 0; i < 4; i++) {
            player = &game->player[i];
            model = &player->model;
            if (model->winner != 0) {
                Hu3DMotionShiftSet(model->mdlId, model->obj->mtnId[5], 0.0f, 4.0f, 0);
                winners[count] = model->charNo;
                slot = model->slot;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[slot].mgCoinBonus = 10;
                }
                count++;
            } else {
                Hu3DMotionShiftSet(model->mdlId, model->obj->mtnId[6], 0.0f, 4.0f, 0);
            }
        }
        if (count != 0) {
            game->unk2530 = GameMesCreate(4, 3, winners[0], winners[1], winners[2], winners[3]);
            lbl_1_bss_7824.unk9A0 = 1;
            fn_1_5B4(0x69F);
            fn_1_5B4(0x398);
            for (i = 0; i < 16; i++) {
                fan = &stage->fan[i];
                Hu3DModelAttrSet(fan->mdlId, 0x40000001);
                Hu3DMotionSet(fan->mdlId, fan->mtnCheer);
            }
            if (game->jingleId < 0) {
                game->jingleId = fn_1_75C(0x79);
            }
        } else {
            game->unk2530 = GameMesCreate(2, 2);
            if (game->jingleId < 0) {
                game->jingleId = fn_1_75C(0x7B);
            }
            CharLoseVoicePlay(game->player[0].model.charNo, game->player[1].model.charNo, game->player[2].model.charNo,
                game->player[3].model.charNo);
        }
        game->step = 0;
        game->unkE = 6;
        break;
    case 6:
        if (++game->step >= 209) {
            game->unk2530 = -1;
            game->step = 0;
            game->unkE = 7;
        }
        break;
    case 7:
        done = 1;
        break;
    }
    if (game->unkE >= 5 && lbl_1_bss_7824.unk9A4 >= 30) {
        if (lbl_1_bss_7824.unk9A8 <= 0.0f) {
            Hu3DModelAttrReset(lbl_1_bss_7824.mdlF, 1);
            Hu3DModelAttrReset(lbl_1_bss_7824.mdlG, 1);
            Hu3DModelAttrReset(lbl_1_bss_7824.mdlH, 1);
        }
        if (++lbl_1_bss_7820 == 60) {
            fn_1_5B4(0x6A0);
        }
        lbl_1_bss_7824.unk9AC += 0.02f;
        lbl_1_bss_7824.unk9A8 += lbl_1_bss_7824.unk9AC;
        Hu3DModelPosSet(lbl_1_bss_7824.mdlF, 380.0f, lbl_1_bss_7824.unk9A8 - 200.0f, 0.0f);
        lbl_1_bss_7824.unk9B4 += 0.03f;
        lbl_1_bss_7824.unk9B0 += lbl_1_bss_7824.unk9B4;
        Hu3DModelPosSet(lbl_1_bss_7824.mdlG, 380.0f, lbl_1_bss_7824.unk9B0 - 200.0f, 0.0f);
        lbl_1_bss_7824.unk9BC += 0.04f;
        lbl_1_bss_7824.unk9B8 += lbl_1_bss_7824.unk9BC;
        Hu3DModelPosSet(lbl_1_bss_7824.mdlH, 380.0f, lbl_1_bss_7824.unk9B8 - 200.0f, 0.0f);
    }
    if (lbl_1_bss_7824.unk9A0 != 0) {
        fn_1_B4A4(game);
        lbl_1_bss_7824.unk0++;
    }
    return done;
}

// NONMATCHING: register allocation / stack layout only
s32 fn_1_B350(M510Game *game)
{
    s32 i;
    M510Score *score;
    s32 best;
    M510Player *player;
    M510PlayerModel *model;
    s32 newRecord;
    M510Com *com;
    s32 found;

    newRecord = 0;
    best = 0;
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        model = &player->model;
        score = &player->score;
        if (best < score->value) {
            best = score->value;
        }
        model->winner = 0;
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        player = &game->player[i];
        model = &player->model;
        score = &player->score;
        com = &model->input.com;
        if (best == score->value && best > 0) {
            model->winner = 1;
            if (com->type == 0) {
                found = 1;
            }
        }
    }
    if (best > game->record) {
        game->record = best;
        if (found != 0) {
            if (_CheckFlag(0x1000F) != 0) {
                game->score.value = game->record;
                game->score.pulse = 1;
                newRecord = 0;
            } else {
                if (lbl_1_bss_0->isCom == 0) {
                    GWMgRecordSet(1, game->record);
                }
                newRecord = 1;
            }
        }
    }
    lbl_1_bss_7824.unk9A4 = best;
    return newRecord;
}

void fn_1_B4A4(M510Game *game)
{
    Vec p;
    Vec a;
    Vec b;
    Vec c;
    s32 i;
    float t;

    if (lbl_1_bss_7824.unk0 % 30 == 0) {
        fn_1_B8F4(game);
        fn_1_B8F4(game);
    }
    if (lbl_1_data_480 != 0) {
        lbl_1_data_480 = 0;
        for (i = 0; i < 32; i++) {
            t = 0.03125f * i;
            PSVECSubtract(&lbl_1_data_4B0, &lbl_1_data_4A4, &a);
            PSVECScale(&a, &a, t);
            PSVECAdd(&a, &lbl_1_data_4A4, &a);
            PSVECSubtract(&lbl_1_data_4C8, &lbl_1_data_4BC, &b);
            PSVECScale(&b, &b, t);
            PSVECAdd(&b, &lbl_1_data_4BC, &b);
            t = (float)(frand() % 10000) / 10000.0f;
            t = 0.2f + (0.6f * t);
            PSVECSubtract(&b, &a, &c);
            PSVECScale(&c, &c, t);
            PSVECAdd(&c, &a, &c);
            p = c;
            p.x = 380.0f + c.x;
            fn_1_BE48(game, &p);
        }
        for (i = 0; i < 32; i++) {
            t = 0.03125f * i;
            PSVECSubtract(&lbl_1_data_4B0, &lbl_1_data_4A4, &a);
            PSVECScale(&a, &a, t);
            PSVECAdd(&a, &lbl_1_data_4A4, &a);
            PSVECSubtract(&lbl_1_data_4C8, &lbl_1_data_4BC, &b);
            PSVECScale(&b, &b, t);
            PSVECAdd(&b, &lbl_1_data_4BC, &b);
            t = (float)(frand() % 10000) / 10000.0f;
            t = 0.2f + (0.6f * t);
            PSVECSubtract(&b, &a, &c);
            PSVECScale(&c, &c, t);
            PSVECAdd(&c, &a, &c);
            p = c;
            p.x = 380.0f + -c.x;
            fn_1_BE48(game, &p);
        }
    }
    for (i = 0; i < 16; i++) {
        M510EndSmall *small = &lbl_1_bss_7824.small[i];

        fn_1_B958(small);
    }
    for (i = 0; i < 64; i++) {
        M510EndTile *tile = &lbl_1_bss_7824.tile[i];

        fn_1_BEC4(tile);
    }
}

void fn_1_B8F4(M510Game *game)
{
    s32 i;
    M510EndSmall *small;

    for (i = 0; i < 16; i++) {
        small = &lbl_1_bss_7824.small[i];
        if (small->active == 0) {
            small->state = 0;
            small->active = 1;
            return;
        }
    }
}

void fn_1_B958(M510EndSmall *small)
{
    float t;
    float c;
    float s;
    float r;

    if (small->active != 0) {
        switch (small->state) {
        case 0:
            small->pos.x = 380.0f + (450.0f * ((float)(small->idx % 3) - 1.0f));
            small->pos.x = small->pos.x + (150.0f * (((float)(frand() % 10000) / 10000.0f) - 0.5f));
            small->pos.y = 1500.0f;
            s = (small->idx & 1) ? 300.0f : -300.0f;
            small->pos.z = 3100.0f + s;
            r = (small->idx & 1) ? 0.0f : 180.0f;
            Hu3DModelRotSet(small->mdlId, 0.0f, r, 0.0f);
            Hu3DModelScaleSet(small->mdlId, 0.2f, 0.2f, 0.2f);
            Hu3DModelAttrReset(small->mdlId, 1);
            small->timer = 0;
            small->state++;
            break;
        case 1:
            t = (float)((lbl_1_bss_7824.unk0 + ((small->idx % 4) * 30)) % 90) / 90.0f;
            small->pos.y = small->pos.y - (6.0 + (5.0 * sin((3.141592653589793 * (180.0f * t)) / 180.0)));
            small->pos.x = small->pos.x + (1.5 * sin((3.141592653589793 * (360.0f * t)) / 180.0));
            t = (float)small->timer / 180.0f;
            c = M510_CLAMP(t, 0.0f, 1.0f);
            s = 14.0f * (0.2f + (0.8f * c));
            Hu3DModelScaleSet(small->mdlId, s, s, s);
            small->timer++;
            if (small->pos.y < -300.0f) {
                Hu3DModelAttrSet(small->mdlId, 1);
                small->active = 0;
                small->state = 0;
            }
            break;
        }
        Hu3DModelPosSet(small->mdlId, small->pos.x, small->pos.y, small->pos.z);
    }
}

void fn_1_BE48(M510Game *game, Vec *pos)
{
    s32 i;
    M510EndTile *tile;

    for (i = 0; i < 64; i++) {
        tile = &lbl_1_bss_7824.tile[i];
        if (tile->active == 0) {
            tile->state = 0;
            tile->active = 1;
            tile->pos = *pos;
            return;
        }
    }
}

void fn_1_BEC4(M510EndTile *tile)
{
    float t;
    float s;
    float d;
    s32 r;

    if (tile->active != 0) {
        switch (tile->state) {
        case 0:
            t = (float)(frand() % 10000) / 10000.0f;
            tile->dir = 90.0f * (t - 0.5f);
            if (tile->pos.x < 380.0f) {
                d = 20.0f;
            } else {
                d = -20.0f;
            }
            tile->dir = tile->dir + d;
            Hu3DModelRotSet(tile->mdlId, 0.0f, tile->dir - 90.0f, 0.0f);
            Hu3DModelScaleSet(tile->mdlId, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(tile->mdlId, 1);
            tile->speed = 5.0f + (5.0f * ((float)(frand() % 10000) / 10000.0f));
            r = frand() % 10000;
            if (r < 3000) {
                t = (float)(frand() % 10000) / 10000.0f;
                Hu3DMotionSpeedSet(tile->mdlId, 1.5f + (2.5f * t));
            } else {
                t = (float)(frand() % 10000) / 10000.0f;
                Hu3DMotionSpeedSet(tile->mdlId, 0.3f + (0.7f * t));
            }
            tile->timer = 0;
            tile->state++;
            break;
        case 1:
            t = (float)tile->timer / 30.0f;
            t = M510_CLAMP(t, 0.0f, 1.0f);
            s = 7.0f + (float)(tile->idx % 5);
            s = s * (0.2f + (0.8f * t));
            Hu3DModelScaleSet(tile->mdlId, s, s, s);
            tile->pos.x = tile->pos.x + (t * (tile->speed * sin((3.141592653589793 * tile->dir) / 180.0)));
            tile->pos.z = tile->pos.z + (3.0 + (t * (tile->speed * cos((3.141592653589793 * tile->dir) / 180.0))));
            t = (float)tile->timer / 90.0f;
            t = M510_CLAMP(t, 0.0f, 1.0f);
            tile->pos.y = tile->pos.y + (1.0 + ((4.0f + (2.0f * (float)(tile->idx % 3))) * sin((3.141592653589793 * (90.0f * t)) / 180.0)));
            tile->timer++;
            if (tile->pos.y > 1200.0f) {
                Hu3DModelAttrSet(tile->mdlId, 1);
                tile->active = 0;
                tile->state = 0;
            }
            break;
        }
        Hu3DModelPosSet(tile->mdlId, tile->pos.x, tile->pos.y, tile->pos.z);
    }
}

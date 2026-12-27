#include "REL/m502dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

extern s32 lbl_1_data_B60[8]; // camera.c
s32 fn_1_198(s32 id);
void fn_1_1C0(s32 id);
void fn_1_1E8(s32 id, s32 time);
s32 fn_1_340(s16 streamId);
void fn_1_3380(float speed);
void fn_1_3390(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

s32 fn_1_A914(M502Game *game);
static void fn_1_C1EC(M502Game *game, float amount);
static void fn_1_C3C4(s32 player, s32 type, s32 strength);

Vec lbl_1_data_1068 = { 0.0f, 4000.0f, 6476.0f };
Vec lbl_1_data_1074 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_1080 = { 13.0f, 2029.0f, -1070.0f };
Vec lbl_1_data_108C = { 0.0f, 6544.0f, 6476.0f };
Vec lbl_1_data_1098 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_10A4 = { 13.0f, 1829.0f, -1070.0f };
Vec lbl_1_data_10B0 = { 156.0f, 5698.0f, 872.0f };
Vec lbl_1_data_10BC = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_10C8 = { -77.0f, 1388.0f, -800.0f };
s16 lbl_1_data_10D4 = -1;
Vec lbl_1_data_10D8 = { 0.0f, 4000.0f, 500.0f };
Vec lbl_1_data_10E4 = { -0.25f, -1.0f, -0.5f };
Vec lbl_1_data_10F0 = { 500.0f, 2500.0f, 500.0f };
Vec lbl_1_data_10FC = { -0.3f, 1.0f, -0.3f };

s32 lbl_1_bss_5068;
s32 lbl_1_bss_506C;
s32 lbl_1_bss_5070;
float lbl_1_bss_5074;
float lbl_1_bss_5078;
float lbl_1_bss_507C;
float lbl_1_bss_5080;
float lbl_1_bss_5084;
float lbl_1_bss_5088;

s32 fn_1_A914(M502Game *game)
{
    M502Player *player = &game->slots[game->winner].player;
    M502Opening *opening = &game->opening;
    M502Res *res = &game->res;
    M502Field *sp18[4];
    M502Stage *sp8[4];
    s32 i;
    s32 j;
    float time;
    float max;

    switch (game->unkC) {
        case 0:
            lbl_1_data_10D4 = Hu3DLLightCreate(res->model[0x78], 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
            Hu3DLLightPointSet(res->model[0x78], lbl_1_data_10D4, 1000.0f, 1.0f, GX_DA_GENTLE);
            Hu3DLLightPosSetV(res->model[0x78], lbl_1_data_10D4, &lbl_1_data_10F0, &lbl_1_data_10FC);
            Hu3DLLightColorSet(res->model[0x78], lbl_1_data_10D4, 0x80, 0x80, 0x80, 0xFF);
            Hu3DLLightStaticSet(res->model[0x78], lbl_1_data_10D4, 1);
            Hu3DGLightPosSetV(game->light.id, &lbl_1_data_10D8, &lbl_1_data_10E4);
            fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_1068, &lbl_1_data_1074, &lbl_1_data_1080);
            player->obj->trans.x = 0.0f;
            player->obj->trans.y = 1300.0f;
            player->obj->trans.z = -300.0f;
            player->obj->rot.z = player->obj->rot.y = 0.0f;
            player->obj->rot.x = -45.0f;
            Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[5], 0.0f, 0.0f, 0x40000001);
            Hu3DMotionTimeSet(player->obj->mdlId[0], 0.0f);
            Hu3DMotionSpeedSet(player->obj->mdlId[0], 0.0f);
            Hu3DModelAttrSet(game->slots[0].player.obj->mdlId[0], 1);
            Hu3DModelAttrSet(game->slots[1].player.obj->mdlId[0], 1);
            Hu3DModelAttrSet(game->slots[2].player.obj->mdlId[0], 1);
            Hu3DModelAttrSet(game->slots[3].player.obj->mdlId[0], 1);
            Hu3DModelAttrReset(player->obj->mdlId[0], 1);
            Hu3DModelLayerSet(player->obj->mdlId[0], 5);
            Hu3DModelCameraSet(player->obj->mdlId[0], lbl_1_data_B60[4]);
            for (i = 0; i < 4; i++) {
                sp8[i] = &game->slots[i].stage;
                sp18[i] = &game->slots[i].field;
                for (j = 0; j < 5; j++) {
                    Hu3DModelAttrSet(sp8[i]->pillar[j], 1);
                }
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 27; j++) {
                    // ORIGINAL BUG?: cell.model is an index into the model list, not a model id
                    Hu3DModelAttrSet(sp18[0]->cells[i][j].model, 1);
                    Hu3DModelAttrSet(sp18[1]->cells[i][j].model, 1);
                    Hu3DModelAttrSet(sp18[2]->cells[i][j].model, 1);
                    Hu3DModelAttrSet(sp18[3]->cells[i][j].model, 1);
                }
            }
            espPosSet(opening->esp[0], 576.0f, 240.0f);
            espPosSet(opening->esp[1], 576.0f, 240.0f);
            espPosSet(opening->esp[2], 576.0f, 240.0f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
            Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(0x10, 20.0f, 20.0f, 30000.0f, 1.2f);
            Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
            for (i = 1; i < 4; i++) {
                Hu3DCameraViewportSet(lbl_1_data_B60[i], 0.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
                Hu3DCameraPerspectiveSet(lbl_1_data_B60[i], 20.0f, 20.0f, 30000.0f, 0.0f);
                Hu3DCameraScissorSet(lbl_1_data_B60[i], 0, 0, 0, 480);
                Hu3DCameraViewportSet(lbl_1_data_B60[i + 4], 0.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
                Hu3DCameraPerspectiveSet(lbl_1_data_B60[i + 4], 20.0f, 20.0f, 30000.0f, 0.0f);
                Hu3DCameraScissorSet(lbl_1_data_B60[i + 4], 0, 0, 0, 480);
            }
            lbl_1_bss_507C = 0.0f;
            fn_1_3380(0.002f);
            Hu3DModelAttrSet(res->model[0x77], 0x40000040);
            Hu3DMotionShapeSpeedSet(res->model[0x77], lbl_1_bss_507C);
            Hu3DMotionShapeTimeSet(res->model[0x77], 0.01f);
            Hu3DModelAttrReset(res->model[0x77], 1);
            Hu3DModelCameraSet(res->model[0x77], lbl_1_data_B60[4]);
            Hu3DModelMatHookSet(res->model[0x77], fn_1_3390);
            Hu3DModelLayerSet(res->model[0x77], 1);
            Hu3DModelLayerSet(res->model[0x78], 5);
            Hu3DModelAttrReset(res->model[0x78], 1);
            HuAudAUXSet(0, 1);
            HuAudAUXVolSet(-1, -1);
            CharModelVoicePanSet(player->charNo, 0x40);
            game->timer = 0;
            game->unkC = 1;
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                if (game->seId >= 0) {
                    fn_1_1C0(game->seId);
                    game->seId = -1;
                }
                if (game->seId < 0) {
                    game->seId = fn_1_198(0x3A1);
                }
                game->unkC = 2;
            }
            break;
        case 2:
            game->timer++;
            if ((float)game->timer >= 0.0f) {
                game->timer = 0;
                fn_1_1E00(&game->slots[0].camera, &lbl_1_data_108C, &lbl_1_data_1098, &lbl_1_data_10A4);
                game->unkC = 3;
            }
            break;
        case 3:
            game->timer++;
            time = 0.3f * (float)game->timer;
            if (time > 20.0f) {
                time = 20.0f;
            }
            if ((float)game->timer > 30.0f) {
                fn_1_1E64(&game->slots[0].camera, 60.0f, &lbl_1_data_1098);
            }
            fn_1_C1EC(game, time);
            if ((float)game->timer > 120.0f) {
                fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_108C, &lbl_1_data_1098, &lbl_1_data_10A4);
                game->unkC = 4;
                game->timer = 0;
            }
            break;
        case 4:
            game->timer++;
            fn_1_C1EC(game, 60.0f);
            if (game->timer >= 8) {
                game->unkC = 5;
                game->timer = 0;
            }
            break;
        case 5:
            if (game->unk5020 >= 0) {
                fn_1_1C0(game->unk5020);
                game->unk5020 = -1;
            }
            if (game->seId >= 0) {
                fn_1_1C0(game->seId);
                game->seId = -1;
            }
            fn_1_198(0x633);
            if (game->seId < 0) {
                game->seId = fn_1_198(0x634);
            }
            Hu3DModelPosSet(res->model[0x72], 0.0f, 0.0f, 0.0f);
            Hu3DModelRotSet(res->model[0x72], 0.0f, 0.0f, 0.0f);
            Hu3DModelCameraSet(res->model[0x72], lbl_1_data_B60[4]);
            Hu3DMotionSpeedSet(res->model[0x72], 1.0f);
            Hu3DMotionTimeSet(res->model[0x72], 0.01f);
            Hu3DModelLayerSet(res->model[0x72], 5);
            Hu3DModelAttrReset(res->model[0x72], 1);
            fn_1_3380(0.008f);
            lbl_1_bss_507C = 2.0f;
            Hu3DMotionShapeSpeedSet(res->model[0x77], lbl_1_bss_507C);
            fn_1_1E00(&game->slots[0].camera, &lbl_1_data_10B0, &lbl_1_data_10BC, &lbl_1_data_10C8);
            time = Hu3DMotionMaxTimeGet(res->model[0x72]);
            lbl_1_bss_5080 = 1700.0f / time;
            game->timer = 0;
            game->unkC = 6;
            break;
        case 6:
            fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_108C, &lbl_1_data_1098, &lbl_1_data_10A4);
            time = Hu3DData[res->model[0x72]].motWork.time;
            max = Hu3DMotionMaxTimeGet(res->model[0x72]);
            if (time >= max) {
                lbl_1_bss_5080 *= 0.64f;
                Hu3DModelAttrSet(res->model[0x72], 1);
                Hu3DModelPosSet(res->model[0x73], 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(res->model[0x73], 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(res->model[0x73], lbl_1_data_B60[4]);
                Hu3DMotionShapeSpeedSet(res->model[0x73], 1.0f);
                Hu3DMotionShapeTimeSet(res->model[0x73], 0.01f);
                Hu3DModelAttrSet(res->model[0x73], 0x40000041);
                Hu3DModelLayerSet(res->model[0x73], 5);
                Hu3DModelAttrReset(res->model[0x73], 1);
                Hu3DModelPosSet(res->model[0x74], 0.0f, 0.0f, 0.0f);
                Hu3DModelRotSet(res->model[0x74], 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(res->model[0x74], lbl_1_data_B60[4]);
                Hu3DMotionShapeSpeedSet(res->model[0x74], 1.0f);
                Hu3DMotionShapeTimeSet(res->model[0x74], 0.01f);
                Hu3DModelLayerSet(res->model[0x74], 5);
                Hu3DModelAttrSet(res->model[0x74], 0x40000041);
                Hu3DModelAttrReset(res->model[0x74], 1);
                Hu3DModelPosSet(res->model[0x75], 0.0f, -200.0f, 0.0f);
                Hu3DModelRotSet(res->model[0x75], 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(res->model[0x75], lbl_1_data_B60[4]);
                Hu3DMotionShapeSpeedSet(res->model[0x75], 1.0f);
                Hu3DMotionShapeTimeSet(res->model[0x75], 0.01f);
                Hu3DModelLayerSet(res->model[0x75], 6);
                Hu3DModelAttrSet(res->model[0x75], 0x40000041);
                Hu3DModelLayerSet(player->obj->mdlId[0], 7);
                lbl_1_bss_5078 = -125.0f;
                lbl_1_bss_5074 = 40.0f;
                lbl_1_bss_5070 = 180;
                lbl_1_bss_5088 = 180.0f;
                lbl_1_bss_5084 = 0.0f;
                game->timer = 0;
                game->unkC = 7;
            }
            break;
        case 7:
            time = Hu3DData[res->model[0x75]].motShapeWork.time;
            max = Hu3DMotionShapeMaxTimeGet(res->model[0x75]);
            if (time >= 1.0f + max * 0.5f) {
                Hu3DModelPosSet(res->model[0x76], 0.0f, -200.0f, 0.0f);
                Hu3DModelRotSet(res->model[0x76], 0.0f, 0.0f, 0.0f);
                Hu3DModelCameraSet(res->model[0x76], lbl_1_data_B60[4]);
                Hu3DMotionShapeSpeedSet(res->model[0x76], 1.0f);
                Hu3DMotionShapeTimeSet(res->model[0x76], 0.01f);
                Hu3DModelLayerSet(res->model[0x76], 6);
                Hu3DModelAttrSet(res->model[0x76], 0x40000041);
                game->timer = 0;
                game->unkC = 8;
            }
            break;
        case 9:
            if (++game->timer >= 210) {
                game->unkC = 10;
                game->timer = 0;
                game->mesId = -1;
            }
            break;
        case 10:
            game->timer++;
            game->mesId = -1;
            WipeCreate(2, 6, 60);
            if (game->seId >= 0) {
                fn_1_1E8(game->seId, 1000);
                game->seId = -1;
            }
            game->unkC = 11;
            break;
        case 11:
            if (WipeCheckEnd() == 0) {
                Hu3DLLightKill(res->model[0x78], lbl_1_data_10D4);
                return 1;
            }
            break;
    }
    if (game->unkC >= 6 && game->unkC <= 9) {
        lbl_1_bss_5078 += 1.8f;
        if (lbl_1_bss_5078 > 0.0f) {
            lbl_1_bss_5078 = 0.0f;
        }
        if (fn_1_1E64(&game->slots[0].camera, 60.0f, &lbl_1_data_10BC) != 0) {
            fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_10B0, &lbl_1_data_10BC, &lbl_1_data_10C8);
        }
    }
    if (game->unkC == 6) {
        player->obj->trans.y += lbl_1_bss_5080;
    } else if (game->unkC > 6) {
        if (game->unkC < 9) {
            lbl_1_bss_5080 -= 3.5f;
            if (lbl_1_bss_5080 < -70.0f) {
                lbl_1_bss_5080 = -70.0f;
            }
            player->obj->trans.y += lbl_1_bss_5080;
            if (player->obj->trans.y < 3200.0f && lbl_1_bss_5080 < 0.0f) {
                Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
                game->mesId = GameMesCreate(4, 3, player->charNo, -1, -1, -1);
                player->obj->trans.y = 3200.0f;
                game->timer = 0;
                game->unkC = 9;
                lbl_1_bss_5080 = 0.0f;
                game->unk5020 = CharFXPlay(player->charNo, 0x1FA);
                game->jingleId = fn_1_340(0x79);
            }
        } else {
            lbl_1_bss_5080 *= 0.75f;
            lbl_1_bss_5070++;
            max = Hu3DMotionMaxTimeGet(res->model[0x74]);
            lbl_1_bss_5088 = 360.0f * (float)lbl_1_bss_5070 / max;
            if (lbl_1_bss_5088 < 360.0f) {
                lbl_1_bss_5088 -= 180.0f;
            }
            lbl_1_bss_5084 = lbl_1_bss_5074 * sin(3.141592653589793 * (100.0f + lbl_1_bss_5088) / 180.0);
            if ((float)lbl_1_bss_5070 - 180.0f < 25.0f) {
                lbl_1_bss_5080 = -100.0 * sin(3.141592653589793 * (180.0f * (((float)lbl_1_bss_5070 - 180.0f) / 25.0f)) / 180.0);
            }
            player->obj->trans.y = 3200.0f;
            player->obj->trans.y += lbl_1_bss_5084;
            player->obj->trans.y += lbl_1_bss_5080;
        }
    }
    if (game->unkC >= 6) {
        time = Hu3DData[res->model[0x74]].motShapeWork.time;
        max = Hu3DMotionMaxTimeGet(res->model[0x74]);
        lbl_1_bss_5088 = 180.0f + 360.0f * time / max;
        if (lbl_1_bss_5088 > 360.0f) {
            lbl_1_bss_5088 -= 360.0f;
        }
        Hu3DData[res->model[0x75]].pos.y = lbl_1_bss_5078 + 75.0 * cos(3.141592653589793 * lbl_1_bss_5088 / 180.0);
        Hu3DData[res->model[0x76]].pos.y = lbl_1_bss_5078 + 75.0 * cos(3.141592653589793 * lbl_1_bss_5088 / 180.0);
    }
    if (game->unkC >= 8) {
        time = Hu3DData[res->model[0x77]].motShapeWork.time;
        max = Hu3DMotionShapeMaxTimeGet(res->model[0x77]);
        lbl_1_bss_507C = 0.025f * (max - time);
        if (lbl_1_bss_507C > 2.0f) {
            lbl_1_bss_507C = 2.0f;
        }
        Hu3DMotionShapeSpeedSet(res->model[0x77], lbl_1_bss_507C);
    }
    return 0;
}

static void fn_1_C1EC(M502Game *game, float amount)
{
    M502Camera *camera = &game->slots[0].camera;

    if (amount > 0.0f) {
        if (amount < 20.0f) {
            if (lbl_1_bss_506C % 6 == 0) {
                fn_1_C3C4(game->winner, 0, 2);
            }
        } else if (amount < 50.0f) {
            if (lbl_1_bss_506C % 6 == 0) {
                fn_1_C3C4(game->winner, 1, 4);
            }
        } else {
            fn_1_C3C4(game->winner, 2, 12);
        }
    }
    if (lbl_1_bss_5068 < 2) {
        camera->posGoal.y = camera->pos.y -= amount;
        camera->targetGoal.y = camera->target.y -= amount;
    } else {
        camera->posGoal.y = camera->pos.y += amount;
        camera->targetGoal.y = camera->target.y += amount;
    }
    lbl_1_bss_5068++;
    lbl_1_bss_506C++;
    lbl_1_bss_5068 = lbl_1_bss_5068 % 4;
}

static void fn_1_C3C4(s32 player, s32 type, s32 strength)
{
    switch (type) {
        case 0:
            omVibrate(player, strength, 6, 6);
            break;
        case 1:
            omVibrate(player, strength, 4, 2);
            break;
        case 2:
            omVibrate(player, strength, 12, 0);
            break;
    }
}

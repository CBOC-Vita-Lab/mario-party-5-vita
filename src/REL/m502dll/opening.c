#include "REL/m502dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/hu3d.h"
#include "game/wipe.h"
#include "game/mg/timer.h"
#include "humath.h"
#include "math.h"
#include "string.h"

extern M502Game *lbl_1_data_0; // m502.c
extern s32 lbl_1_data_B60[8]; // camera.c
s32 fn_1_198(s32 id);
s32 fn_1_318(s32 id);

void fn_1_9468(M502Opening *opening, M502Game *game);
void fn_1_95B4(M502Opening *opening);
void fn_1_9604(M502Opening *opening);
s32 fn_1_9644(M502Game *game);

Vec lbl_1_data_FE0 = { 0.0f, -100.0f, -150.0f };
Vec lbl_1_data_FEC = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_FF8 = { 0.0f, 1400.0f, -150.5f };
Vec lbl_1_data_1004 = { 0.0f, 300.0f, 3400.0f };
Vec lbl_1_data_1010 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_101C = { 0.0f, -70.0f, -150.0f };
Vec lbl_1_data_1028 = { 0.0f, 300.0f, 4550.0f };
Vec lbl_1_data_1034 = { 0.0f, 4000.0f, 500.0f };
Vec lbl_1_data_1040[3] = {
    { 0.0f, -1.0f, -1.0f },
    { 50.0f, 1400.0f, -200.0f },
    { -1.0f, -1.0f, -1.0f },
};

float lbl_1_bss_5050;
float lbl_1_bss_5054;
float lbl_1_bss_5058;
float lbl_1_bss_505C;
float lbl_1_bss_5060;

void fn_1_9468(M502Opening *opening, M502Game *game)
{
    memset(opening, 0, sizeof(M502Opening));
    opening->game = game;
    opening->esp[0] = espEntry(0x3C0090, 12, 0);
    espDispOff(opening->esp[0]);
    espDrawNoSet(opening->esp[0], 0);
    espPosSet(opening->esp[0], 576.0f, 240.0f);
    espAttrSet(opening->esp[0], 1);
    opening->esp[1] = espEntry(0x3C0090, 12, 0);
    espDispOff(opening->esp[1]);
    espDrawNoSet(opening->esp[1], 0);
    espPosSet(opening->esp[1], 576.0f, 240.0f);
    espAttrSet(opening->esp[1], 1);
    opening->esp[2] = espEntry(0x3C0090, 12, 0);
    espDispOff(opening->esp[2]);
    espDrawNoSet(opening->esp[2], 0);
    espPosSet(opening->esp[2], 576.0f, 240.0f);
    espAttrSet(opening->esp[2], 1);
}

void fn_1_95B4(M502Opening *opening)
{
    espKill(opening->esp[0]);
    espKill(opening->esp[1]);
    espKill(opening->esp[2]);
    memset(opening, 0, sizeof(M502Opening));
}

void fn_1_9604(M502Opening *opening)
{
    espDispOn(opening->esp[0]);
    espDispOn(opening->esp[1]);
    espDispOn(opening->esp[2]);
}

s32 fn_1_9644(M502Game *game)
{
    M502Player *player;
    M502Opening *opening;
    M502Stage *stage;
    s32 i;
    float t;
    float t2;

    player = &game->slots[0].player;
    opening = &game->opening;
    stage = &game->slots[0].stage;
    switch (game->unkC) {
        case 0:
            Hu3DGLightPosSetV(game->light.id, &lbl_1_data_1034, lbl_1_data_1040);
            Hu3DModelAttrSet(game->slots[1].player.obj->mdlId[0], 1);
            Hu3DModelAttrSet(game->slots[2].player.obj->mdlId[0], 1);
            Hu3DModelAttrSet(game->slots[3].player.obj->mdlId[0], 1);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
            fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_FE0, &lbl_1_data_FEC, &lbl_1_data_FF8);
            Hu3DCameraViewportSet(2, 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 30000.0f, 0.0f);
            Hu3DCameraScissorSet(2, 640, 0, 0, 480);
            fn_1_1CB4(&game->slots[1].camera, &lbl_1_data_1004, &lbl_1_data_1010, &lbl_1_data_101C);
            Hu3DCameraViewportSet(4, 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(4, 20.0f, 20.0f, 30000.0f, 0.0f);
            Hu3DCameraScissorSet(4, 320, 0, 0, 480);
            fn_1_1CB4(&game->slots[2].camera, &lbl_1_data_1004, &lbl_1_data_1010, &lbl_1_data_101C);
            Hu3DCameraViewportSet(8, 640.0f, 0.0f, 0.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(8, 20.0f, 20.0f, 30000.0f, 0.0f);
            Hu3DCameraScissorSet(8, 640, 0, 0, 480);
            fn_1_1CB4(&game->slots[3].camera, &lbl_1_data_1004, &lbl_1_data_1010, &lbl_1_data_101C);
            player->obj->trans.y = 16800.0f;
            Hu3DMotionSet(player->obj->mdlId[0], player->obj->mtnId[4]);
            Hu3DData[player->obj->mdlId[0]].motAttr &= 0xBFFFFFFE;
            Hu3DMotionTimeSet(player->obj->mdlId[0], 0.0f);
            Hu3DMotionSpeedSet(player->obj->mdlId[0], 0.0f);
            for (i = 0; i < 4; i++) {
                player = &game->slots[i].player;
                player->obj->trans.z = -150.0f;
            }
            game->unkC = 1;
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                lbl_1_bss_5058 = 24.0f;
                fn_1_198(0x636);
                game->unkC = 2;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            lbl_1_bss_5058 *= 1.04f;
            if (player->obj->trans.y >= 2400.0f) {
                if (lbl_1_bss_5058 >= 180.0f) {
                    lbl_1_bss_5058 = 180.0f;
                }
            } else {
                if (lbl_1_bss_5058 >= 60.000004f) {
                    lbl_1_bss_5058 = 60.000004f;
                }
            }
            player->obj->trans.y -= lbl_1_bss_5058;
            if (game->unkC == 2) {
                if (player->obj->trans.y < 3800.0f) {
                    fn_1_1E00(&game->slots[0].camera, &lbl_1_data_1004, &lbl_1_data_1010, &lbl_1_data_101C);
                    lbl_1_bss_5054 = 0.0f;
                    game->unkC = 3;
                }
            } else {
                if (game->unkC == 3) {
                    if (player->obj->trans.y < 0.0f) {
                        player->obj->trans.y = 0.0f;
                        {
                        Vec dustCopy;
                        Vec dust = { 0.0f, 0.0f, 0.0f };
                        Vec *p;

                        dust.x = player->obj->trans.x;
                        dust.y = player->obj->trans.y - 10.0f;
                        dust.z = player->obj->trans.z;
                        p = &dust;
                        dustCopy = *p;
                        CharModelLandDustCreate(player->charNo, &dustCopy);
                        }
                        CharFXPlay(player->charNo, 0x96);
                        Hu3DModelAttrReset(player->obj->mdlId[0], 0x40000001);
                        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[4], 0.0f, 0.0f, 0);
                        Hu3DMotionSpeedSet(player->obj->mdlId[0], 1.0f);
                        game->unkC = 4;
                        fn_1_198(0x21);
                    }
                } else {
                    if (game->unkC == 4 && Hu3DMotionEndCheck(player->obj->mdlId[0]) != 0) {
                        Hu3DMotionShiftSet(player->obj->mdlId[0], player->obj->mtnId[0], 0.0f, 16.0f, 0x40000001);
                        game->unkC = 5;
                    }
                    player->obj->trans.y = 0.0f;
                }
                if (fn_1_1E64(&game->slots[0].camera, 70.0f, &lbl_1_data_1010) != 0) {
                    lbl_1_bss_5054 = 0.0f;
                    fn_1_1CB4(&game->slots[0].camera, &lbl_1_data_1004, &lbl_1_data_1010, &lbl_1_data_101C);
                    lbl_1_bss_505C = 0.0f;
                    Hu3DModelAttrReset(game->slots[1].player.obj->mdlId[0], 1);
                    Hu3DModelAttrReset(game->slots[2].player.obj->mdlId[0], 1);
                    Hu3DModelAttrReset(game->slots[3].player.obj->mdlId[0], 1);
                    game->unkC = 6;
                }
            }
            break;
        case 6:
            lbl_1_bss_5060 = HuSin(90.0f * lbl_1_bss_505C);
            lbl_1_bss_5060 = 1.0f - 0.75f * (lbl_1_bss_5060 * lbl_1_bss_5060);
            lbl_1_bss_505C += 0.016666668f;
            if (lbl_1_bss_505C >= 1.0f) {
                lbl_1_bss_5060 = 0.25f;
                game->unkC = 7;
            }
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f * lbl_1_bss_5060, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f * lbl_1_bss_5060);
            Hu3DCameraScissorSet(1, 0, 0, (u32)(640.0f * lbl_1_bss_5060), 480);
            Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f * lbl_1_bss_5060, 480.0f, 0.0f, 1.0f);
            Hu3DCameraPerspectiveSet(0x10, 20.0f, 20.0f, 30000.0f, 1.2f * lbl_1_bss_5060);
            Hu3DCameraScissorSet(0x10, 0, 0, (u32)(640.0f * lbl_1_bss_5060), 480);
            for (i = 0; i < 3; i++) {
                t = (0.5f + 0.25f * (float)i) - lbl_1_bss_5060;
                if (t < 0.0f) {
                    t = 0.0f;
                }
                if (t > 0.25f) {
                    t = 0.25f;
                }
                Hu3DCameraViewportSet(lbl_1_data_B60[i + 1], (320.0f + 160.0f * (float)i) - 640.0f * t, 0.0f, 640.0f * t, 480.0f, 0.0f, 1.0f);
                Hu3DCameraPerspectiveSet(lbl_1_data_B60[i + 1], 20.0f, 20.0f, 30000.0f, 1.2f * t);
                Hu3DCameraScissorSet(lbl_1_data_B60[i + 1], (u32)((320.0f + 160.0f * (float)i) - 640.0f * t), 0, (u32)(640.0f * t), 480);
                Hu3DCameraViewportSet(lbl_1_data_B60[i + 5], (320.0f + 160.0f * (float)i) - 640.0f * t, 0.0f, 640.0f * t, 480.0f, 0.0f, 1.0f);
                Hu3DCameraPerspectiveSet(lbl_1_data_B60[i + 5], 20.0f, 20.0f, 30000.0f, 1.2f * t);
                Hu3DCameraScissorSet(lbl_1_data_B60[i + 5], (u32)((320.0f + 160.0f * (float)i) - 640.0f * t), 0, (u32)(640.0f * t), 480);
                t2 = lbl_1_bss_5060;
                if (t2 < 0.25f + 0.25f * (float)i) {
                    t2 = 0.25f + 0.25f * (float)i;
                }
                espPosSet(opening->esp[i], 576.0f * t2, 240.0f);
                fn_1_1E00(&game->slots[0].camera, &lbl_1_data_1028, &lbl_1_data_1010, &lbl_1_data_101C);
                fn_1_1E00(&game->slots[1].camera, &lbl_1_data_1028, &lbl_1_data_1010, &lbl_1_data_101C);
                fn_1_1E00(&game->slots[2].camera, &lbl_1_data_1028, &lbl_1_data_1010, &lbl_1_data_101C);
                fn_1_1E00(&game->slots[3].camera, &lbl_1_data_1028, &lbl_1_data_1010, &lbl_1_data_101C);
            }
            break;
        case 7:
            fn_1_1E64(&game->slots[0].camera, 30.0f, &lbl_1_data_1010);
            fn_1_1E64(&game->slots[1].camera, 30.0f, &lbl_1_data_1010);
            fn_1_1E64(&game->slots[2].camera, 30.0f, &lbl_1_data_1010);
            fn_1_1E64(&game->slots[3].camera, 30.0f, &lbl_1_data_1010);
            if (game->mesId < 0) {
                game->mesId = GameMesCreate(2, 0);
                if (lbl_1_data_0->multi != 0) {
                    for (i = 0; i < 4; i++) {
                        M502Slot *slot = &game->slots[i];

                        slot->timer = MgTimerCreate(2);
                        MgTimerPosSet(slot->timer, 8.0f + (72.0f + 144.0f * (float)slot->idx), 64.0f);
                        MgTimerDigitColorSet(slot->timer, 255, 255, 255);
                        MgTimerParamSet(slot->timer, 0, 0, 0);
                        MgTimerModeOnSet(slot->timer, 0);
                    }
                }
                break;
            }
            if (game->jingleId < 0) {
                game->jingleId = fn_1_318(0x3C);
            }
            if (GameMesStatGet(game->mesId) == 0) {
                game->state = 2;
                game->unkC = 0;
                game->mesId = -1;
                return 1;
            }
            break;
    }
    return 0;
}

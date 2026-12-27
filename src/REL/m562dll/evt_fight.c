#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/types.h"

#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/window.h"

extern double sin(double x);

// TODO(shared header): prototypes of other units of this module
void fn_1_16F0(M562Work *work, s16 arg1);
void fn_1_4748(void *sub, s16 arg1, float arg2);
void fn_1_7D58(M562Player *player);
s32 fn_1_AD98(M562Player *player, Vec *dir, float speed);
void fn_1_B578(M562Koopa *koopa);
void fn_1_2DC08(s16 arg0, Vec *pos, s16 type);

s32 fn_1_260B8(M562Work *work);
static void fn_1_277C8(M562Work *work, float t);

Vec lbl_1_data_D28[2] = {
    { 0.0f, 347.9f, 26.0f },
    { 0.0f, 1000.0f, 1400.0f },
};
Vec lbl_1_data_D40[2] = {
    { 0.0f, 346.54f, 21.37f },
    { 0.0f, 100.0f, -200.0f },
};
s32 lbl_1_data_D58 = -1;

float lbl_1_bss_7958;

// NONMATCHING: register allocation and compiler temporaries (flags ternary, HuWinStatGet/fn_1_814 results) differ; logic follows the asm
// Stage 2 event: Bowser stomps the floor, then the camera shakes the tiles loose
s32 fn_1_260B8(M562Work *work)
{
    M562Light *light = &work->light;
    void *hud = &work->unk2858;
    M562Camera *camera = &work->camera[0];
    M562Stage *stage = &work->stageTiles;
    M562Player *player = &work->player;
    M562PlayerInput *input = (M562PlayerInput *)((char *)player + 0x6C);
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562Back *back = &work->back;
    void *fire = &work->fire;
    s32 ret = 0;
    Vec diff;
    Vec tgt;
    float t;
    float lo;
    float clamped;
    float lo2;
    float clamped2;
    float dist;
    u32 flags;

    switch (work->unk10) {
        case 0:
            back->unk24 = 1;
            back->unk28 = 0;
            fn_1_16F0(work, 2);
            koopa->unk14 = 1;
            koopa->unk4 = 2;
            koopa->unk6 = 10;
            koopa->unk4A = 0;
            koopa->unk4C = 1;
            koopa->unk1C = 0;
            Hu3DModelCameraSet(koopa->mdl20, work->camera[0].camNo | work->camera[1].camNo);
            {
                s32 sub = GwSystem.subGameNo;

                if (sub >= 2) {
                    camera->mode = 1;
                    camera->posGoal = lbl_1_data_D28[1];
                    camera->lookGoal = lbl_1_data_D40[1];
                    camera->modeOld = 0;
                    camera->rate = 0.04f;
                    camera->slerpRate = 0.04f;
                    work->unk1C = 0;
                    work->unk10 = 10;
                    break;
                }
            }
            camera->mode = 1;
            camera->posGoal = lbl_1_data_D28[0];
            camera->lookGoal = lbl_1_data_D40[0];
            camera->modeOld = 0;
            camera->rate = 0.04f;
            camera->slerpRate = 0.03f;
            player->unk9A = 1;
            player->unk9C = 1;
            lbl_1_data_D58 = -1;
            work->unk10++;
            // fallthrough
        case 1:
            t = work->unk1C / 120.0f;
            fn_1_22694(light, 2, t);
            fn_1_4748(back, 2, t);
            Hu3DMotionSpeedSet(back->mdl40, 0.25 + 2.0 * sin(3.141592653589793 * (180.0f * t) / 180.0));
            if (work->unk1C < 60) {
                if (work->unk28AC < 0) {
                    work->unk28AC = fn_1_814(0x8B5);
                }
            } else if (work->unk1C == 60 && work->unk28AC >= 0) {
                fn_1_864(work->unk28AC, 3000);
            }
            {
                Vec v0 = { 0.0f, 0.0f, 375.0f };
                Vec *p0 = &v0;

                tgt = *p0;
            }
            VECSubtract(&tgt, &player->pos, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (dist > 50.0f) {
                VECNormalize(&diff, &diff);
                input->unk8 = input->unkC = input->stickX = input->stickY = 0;
                input->stickX = 56.0f * diff.x;
                input->stickY = 56.0f * -diff.z;
                fn_1_7D58(player);
            }
            if (work->unk1C++ > 120) {
                {
                    Vec v1 = { 0.0f, 0.0f, 375.0f };
                    Vec *p1 = &v1;

                    player->pos = *p1;
                }
                player->unk94 = player->unk90 = 180.0f;
                player->unkB0 = player->unk90;
                player->unk9A = 28;
                player->unk9C = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 2:
            HuWinExOpen(work->winId);
            HuWinMesSet(work->winId, 0x410002);
            fn_1_814(0x8C6);
            koopa->unk4A = 5;
            koopa->unk50 = 30;
            koopa->unk4C = 1;
            work->unk1C = 0;
            work->unk10++;
            break;
        case 3:
            if (HuWinStatGet(work->winId) != 2) {
                if (HuWinStatGet(work->winId) == 1) {
                    koopa->unk48 = 0;
                    koopa->unk4A = 5;
                    koopa->unk4C = 1;
                } else if (HuWinStatGet(work->winId) == 0) {
                    koopa->unk4A = koopa->unk48 = 11;
                    koopa->unk4C = 0;
                    koopa->unk52 = 0;
                    if (koopa->unk4C != 0) {
                        flags = 0x40000001;
                    } else {
                        flags = 0;
                    }
                    Hu3DMotionShiftSet(koopa->mdl20, koopa->mot[koopa->unk4A], 4.0f, 0.0f, flags);
                    HuWinExClose(work->winId);
                    HuWinHomeClear(work->winId);
                    work->unk1C = 0;
                    work->unk10++;
                }
            }
            break;
        case 4:
            if (work->unk1C == 10) {
                fn_1_21B68(camera, 1, 50, 40.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 20, 12, 0);
                Hu3DMotionSpeedSet(back->mdl20, 1.0f);
                Hu3DModelAttrReset(back->mdl20, 1);
                back->unk30 = 0;
            }
            if (work->unk1C == 10) {
                fn_1_814(0x8B8);
            }
            if (work->unk1C == 40) {
                fn_1_814(0x8A3);
            }
            if (work->unk1C < 40) {
                back->unk24 = 1;
                back->unk28 = 0;
            } else if (work->unk1C < 80) {
                back->unk24 = 1;
                back->unk28 = 1;
            } else {
                back->unk24 = 0;
                back->unk28 = 0;
            }
            if (work->unk1C == 80) {
                fn_1_814(0x8BF);
            }
            if (work->unk1C >= 80 && work->unk1C < 100) {
                t = (float)(work->unk1C - 80) / 20.0f;
                fn_1_277C8(work, t);
            }
            work->unk1C++;
            if (work->unk1C >= 120) {
                camera->modeOld = 0;
                camera->posGoal = lbl_1_data_D28[1];
                camera->lookGoal = lbl_1_data_D40[1];
                camera->rate = 0.06f;
                camera->slerpRate = 0.06f;
                koopa->unk14 = 1;
                koopa->unk4 = 3;
                koopa->unk6 = 0;
                koopa->unk1C = 0;
                fn_1_22694(light, 2, 1.0f);
                fn_1_B578(koopa);
                {
                    Vec v2 = { 0.0f, 1000.0f, -125.0f };
                    Vec *p2 = &v2;

                    koopa->pos = *p2;
                }
                Hu3DModelPosSet(koopa->mdl20, koopa->pos.x, koopa->pos.y, koopa->pos.z);
                Hu3DModelScaleSet(koopa->mdl20, 0.0f, 0.0f, 0.0f);
                koopa->unk6 = 1;
                koopa->unk4A = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            t = work->unk1C / 20.0f;
            koopa->pos.y = 1000.0f;
            Hu3DModelScaleSet(koopa->mdl20, 1.5f * t, 1.5f * t, 1.5f * t);
            if (++work->unk1C >= 20) {
                koopa->unk4C = 0;
                koopa->unk48 = koopa->unk4A = 3;
                Hu3DModelAttrReset(koopa->mdl20, 0x40000001);
                if (koopa->unk4C != 0) {
                    flags = 0x40000001;
                } else {
                    flags = 0;
                }
                Hu3DMotionShiftSet(koopa->mdl20, koopa->mot[koopa->unk48], 0.0f, 4.0f, flags);
                Hu3DMotionTimeSet(koopa->mdl20, 40.0f);
                Hu3DModelScaleSet(koopa->mdl20, 1.5f, 1.5f, 1.5f);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 6:
            t = work->unk1C / 20.0f;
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
            koopa->pos.x = 0.0f;
            koopa->pos.y = 1000.0f * (1.0f - clamped);
            koopa->pos.z = -125.0f;
            work->unk1C++;
            if (work->unk1C == 20) {
                fn_1_814(0x8A7);
                fn_1_21B68(camera, 1, 50, 40.0f, 0.95f, 90.0f);
                fn_1_2DC08(camera->camNo, &koopa->pos, 0);
                omVibrate(player->unk14, 20, 12, 0);
                {
                    M562Tile *tile = &stage->tile[7];

                    tile->change = 1;
                    stage->shakePos = tile->pos;
                }
                stage->shake = 1;
            } else if (work->unk1C == 40) {
                koopa->unk4A = 0;
                koopa->unk4C = 1;
            } else if (work->unk1C >= 60) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 7:
            HuWinExOpen(work->winId);
            HuWinMesSet(work->winId, 0x410003);
            fn_1_814(0x2CA);
            koopa->unk4A = 5;
            koopa->unk50 = 30;
            koopa->unk4C = 1;
            work->unk1C = 0;
            work->unk10++;
            break;
        case 8:
            if (HuWinStatGet(work->winId) != 2 && HuWinStatGet(work->winId) != 1 && HuWinStatGet(work->winId) == 0) {
                koopa->unk4A = koopa->unk48 = 0;
                koopa->unk4C = 1;
                koopa->unk52 = 0;
                if (koopa->unk4C != 0) {
                    flags = 0x40000001;
                } else {
                    flags = 0;
                }
                Hu3DMotionShiftSet(koopa->mdl20, koopa->mot[koopa->unk4A], 0.0f, 20.0f, flags);
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 9:
            if (work->unk28AC >= 0) {
                fn_1_83C(work->unk28AC);
                work->unk28AC = -1;
            }
            {
                s32 sub = GwSystem.subGameNo;

                if (sub < 2) {
                    GwSystem.subGameNo = 2;
                }
            }
            player->unk4 = player->unk6 = 0;
            work->unk10 = 0;
            ret = 1;
            break;
        case 10:
            t = work->unk1C / 120.0f;
            fn_1_22694(light, 2, t);
            fn_1_4748(back, 2, t);
            Hu3DMotionSpeedSet(back->mdl40, 0.25 + 2.0 * sin(3.141592653589793 * (180.0f * t) / 180.0));
            if (work->unk1C < 60) {
                if (work->unk28AC < 0) {
                    work->unk28AC = fn_1_814(0x8B5);
                }
            } else if (work->unk1C == 60 && work->unk28AC >= 0) {
                fn_1_864(work->unk28AC, 3000);
            }
            koopa->unk4A = 0;
            koopa->unk4C = 1;
            {
                Vec v3 = { 0.0f, 0.0f, 375.0f };
                Vec *p3 = &v3;

                tgt = *p3;
            }
            VECSubtract(&tgt, &player->pos, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (dist > 5.0f) {
                VECNormalize(&diff, &diff);
                input->unk8 = input->unkC = input->stickX = input->stickY = 0;
                input->stickX = 56.0f * diff.x;
                input->stickY = 56.0f * -diff.z;
                fn_1_7D58(player);
            } else {
                player->unk9A = 0;
                player->unk9C = 1;
            }
            work->unk1C++;
            if (work->unk1C > 120 && dist <= 10.0f) {
                {
                    Vec v4 = { 0.0f, 0.0f, 375.0f };
                    Vec *p4 = &v4;

                    tgt = *p4;
                }
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 11:
            diff.x = 0.0f;
            diff.y = 0.0f;
            diff.z = -1.0f;
            if (fn_1_AD98(player, &diff, 0.9f) != 0) {
                player->unk9A = 28;
                player->unk9C = 0;
                koopa->unk4A = koopa->unk48 = 11;
                koopa->unk4C = 0;
                koopa->unk52 = 0;
                if (koopa->unk4C != 0) {
                    flags = 0x40000001;
                } else {
                    flags = 0;
                }
                Hu3DMotionShiftSet(koopa->mdl20, koopa->mot[koopa->unk4A], 4.0f, 0.0f, flags);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 12:
            if (work->unk1C == 20) {
                fn_1_21B68(camera, 1, 50, 40.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 20, 12, 0);
                Hu3DMotionSpeedSet(back->mdl20, 1.0f);
                Hu3DModelAttrReset(back->mdl20, 1);
                back->unk30 = 0;
            }
            if (work->unk1C == 10) {
                fn_1_814(0x8B8);
            }
            if (work->unk1C == 40) {
                fn_1_814(0x8A3);
            }
            if (work->unk1C < 40) {
                back->unk24 = 1;
                back->unk28 = 0;
            } else if (work->unk1C < 80) {
                back->unk24 = 1;
                back->unk28 = 1;
            } else {
                back->unk24 = 0;
                back->unk28 = 0;
            }
            if (work->unk1C == 80) {
                fn_1_814(0x8BF);
            }
            if (work->unk1C >= 80 && work->unk1C < 100) {
                t = (float)(work->unk1C - 80) / 20.0f;
                fn_1_277C8(work, t);
            }
            work->unk1C++;
            if (work->unk1C >= 120) {
                koopa->unk14 = 1;
                koopa->unk4 = 3;
                koopa->unk6 = 0;
                koopa->unk1C = 0;
                fn_1_22694(light, 2, 1.0f);
                fn_1_B578(koopa);
                {
                    Vec v5 = { 0.0f, 1000.0f, -125.0f };
                    Vec *p5 = &v5;

                    koopa->pos = *p5;
                }
                Hu3DModelPosSet(koopa->mdl20, koopa->pos.x, koopa->pos.y, koopa->pos.z);
                Hu3DModelScaleSet(koopa->mdl20, 0.0f, 0.0f, 0.0f);
                koopa->unk6 = 1;
                koopa->unk4A = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 13:
            t = work->unk1C / 20.0f;
            koopa->pos.y = 1000.0f;
            Hu3DModelScaleSet(koopa->mdl20, 1.5f * t, 1.5f * t, 1.5f * t);
            if (++work->unk1C >= 20) {
                koopa->unk4C = 0;
                koopa->unk48 = koopa->unk4A = 3;
                Hu3DModelAttrReset(koopa->mdl20, 0x40000001);
                if (koopa->unk4C != 0) {
                    flags = 0x40000001;
                } else {
                    flags = 0;
                }
                Hu3DMotionShiftSet(koopa->mdl20, koopa->mot[koopa->unk48], 0.0f, 4.0f, flags);
                Hu3DMotionTimeSet(koopa->mdl20, 40.0f);
                Hu3DModelScaleSet(koopa->mdl20, 1.5f, 1.5f, 1.5f);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 14:
            t = work->unk1C / 20.0f;
            if (t > 1.0f) {
                clamped2 = 1.0f;
            } else {
                if (t < 0.0f) {
                    lo2 = 0.0f;
                } else {
                    lo2 = t;
                }
                clamped2 = lo2;
            }
            koopa->pos.x = 0.0f;
            koopa->pos.y = 1000.0f * (1.0f - clamped2);
            koopa->pos.z = -125.0f;
            work->unk1C++;
            if (work->unk1C == 20) {
                fn_1_21B68(camera, 1, 50, 40.0f, 0.95f, 90.0f);
                fn_1_2DC08(camera->camNo, &koopa->pos, 0);
                omVibrate(player->unk14, 20, 12, 0);
                {
                    M562Tile *tile = &stage->tile[7];

                    tile->change = 1;
                    stage->shakePos = tile->pos;
                }
                stage->shake = 1;
                fn_1_814(0x8A7);
            } else if (work->unk1C == 40) {
                koopa->unk4A = 0;
                koopa->unk4C = 1;
            } else if (work->unk1C >= 60) {
                work->unk1C = 0;
                work->unk10 = 9;
            }
            break;
    }
    return ret;
}

static void fn_1_277C8(M562Work *work, float t)
{
    M562Back *back = &work->back;
    float s;
    float k;

    if (t < 0.7f) {
        k = 1.0f;
    } else {
        k = 1.0f - (t - 0.7f) / 0.3f;
    }
    s = k;
    back->unk38 -= 6.0f * s;
    lbl_1_bss_7958 += 0.5f * s;
    Hu3DModelRotSet(back->mdl1A, 0.0f, 0.0f, lbl_1_bss_7958);
    Hu3DModelRotSet(back->mdl1C, 0.0f, 0.0f, lbl_1_bss_7958);
    Hu3DModelRotSet(back->mdl20, 0.0f, 0.0f, lbl_1_bss_7958);
}

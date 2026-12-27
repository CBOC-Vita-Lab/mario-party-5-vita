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

s32 fn_1_252B4(M562Work *work);

// Camera goals, two entries (pos, look) per stage group
Vec lbl_1_data_CC8[2] = {
    { 0.0f, 347.9f, 26.0f },
    { 0.0f, 1000.0f, 1400.0f },
};
Vec lbl_1_data_CE0[2] = {
    { 0.0f, 346.54f, 21.37f },
    { 0.0f, 100.0f, -200.0f },
};

s16 lbl_1_bss_7930;
Vec lbl_1_bss_7934;
Vec lbl_1_bss_7940;
Vec lbl_1_bss_794C;

// Fire-ring event: the rings drop in around the player, Bowser talks, the rings close in
// NONMATCHING: register allocation of the work-struct pointers and constant/temporary placement differ; logic follows the asm
// VARS OK: only the store order of one value into e0/e1/e2->pos.y differs (original stores e2,e1,e0); same result.
s32 fn_1_252B4(M562Work *work)
{
    M562Light *light = &work->light;
    void *hud = &work->unk2858;
    M562Camera *camera = &work->camera[0];
    M562Player *player = &work->player;
    M562PlayerInput *input = (M562PlayerInput *)((char *)player + 0x6C);
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562FireRing *ring = (M562FireRing *)work->firering;
    M562FireElem *e0 = &ring->elem[0];
    M562FireElem *e1 = &ring->elem[1];
    M562FireElem *e2 = &ring->elem[2];
    M562Back *back = &work->back;
    void *fire = &work->fire;
    s32 ret = 0;
    Vec diff;
    Vec tgt;
    float t;
    float dist;

    switch (work->unk10) {
        case 0:
            back->unk24 = 1;
            back->unk28 = 0;
            fn_1_16F0(work, 1);
            lbl_1_bss_794C = e0->pos;
            lbl_1_bss_7940 = e1->pos;
            lbl_1_bss_7934 = e2->pos;
            {
                Vec v0 = { 0.0f, 1000.0f, 0.0f };
                Vec *p0 = &v0;

                e2->pos = *p0;
            }
            e1->pos = e2->pos;
            e0->pos = e1->pos;
            player->unk9A = 1;
            player->unk9C = 1;
            {
                s32 sub = GwSystem.subGameNo;

                if (sub >= 1) {
                    camera->mode = 1;
                    camera->posGoal = lbl_1_data_CC8[1];
                    camera->lookGoal = lbl_1_data_CE0[1];
                    camera->modeOld = 0;
                    camera->rate = 0.04f;
                    camera->slerpRate = 0.04f;
                    work->unk1C = 0;
                    work->unk10 = 10;
                    break;
                }
            }
            camera->mode = 1;
            camera->posGoal = lbl_1_data_CC8[0];
            camera->lookGoal = lbl_1_data_CE0[0];
            camera->modeOld = 0;
            camera->rate = 0.04f;
            camera->slerpRate = 0.03f;
            work->unk10++;
            // fallthrough
        case 1:
            t = work->unk1C / 120.0f;
            fn_1_22694(light, 1, t);
            fn_1_4748(back, 1, t);
            Hu3DMotionSpeedSet(back->mdl40, 0.25 + 2.0 * sin(3.141592653589793 * (180.0f * t) / 180.0));
            if (work->unk1C < 60) {
                if (work->unk28AC < 0) {
                    work->unk28AC = fn_1_814(0x8B5);
                }
            } else if (work->unk1C == 60 && work->unk28AC >= 0) {
                fn_1_864(work->unk28AC, 3000);
            }
            {
                Vec v1 = { 0.0f, 0.0f, 0.0f };
                Vec *p1 = &v1;

                tgt = *p1;
            }
            VECSubtract(&tgt, &player->pos, &diff);
            diff.y = 0.0f;
            dist = VECMag(&diff);
            if (dist > 40.0f) {
                VECNormalize(&diff, &diff);
                input->unk8 = input->unkC = input->stickX = input->stickY = 0;
                input->stickX = 56.0f * diff.x;
                input->stickY = 56.0f * -diff.z;
                fn_1_7D58(player);
            } else {
                player->unk9A = 0;
                player->unk9C = 1;
            }
            if (work->unk1C++ > 120 && dist <= 50.0f) {
                {
                    Vec v2 = { 0.0f, 0.0f, 0.0f };
                    Vec *p2 = &v2;

                    player->pos = *p2;
                }
                player->unk9A = 0;
                player->unk9C = 1;
                player->unk94 = player->unk90 = 0.0f;
                player->unkB0 = player->unk90;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 2:
            HuWinExOpen(work->winId);
            HuWinMesSet(work->winId, 0x410001);
            koopa->unk4A = 5;
            koopa->unk50 = 30;
            koopa->unk4C = 1;
            koopa->unk6 = 10;
            fn_1_814(0x8C5);
            lbl_1_bss_7930 = 0;
            work->unk1C = 0;
            work->unk10++;
            break;
        case 3:
            if (HuWinStatGet(work->winId) == 2) {
                lbl_1_bss_7930 = 0;
            } else if (HuWinStatGet(work->winId) == 1) {
                if (++lbl_1_bss_7930 == 5) {
                    koopa->unk48 = 0;
                    koopa->unk4A = 5;
                    koopa->unk4C = 1;
                }
            } else if (HuWinStatGet(work->winId) == 0) {
                lbl_1_bss_7930 = 0;
                koopa->unk4A = 0;
                koopa->unk4C = 1;
                player->unk9A = 26;
                player->unk9C = 1;
                camera->modeOld = 0;
                camera->posGoal = lbl_1_data_CC8[1];
                camera->lookGoal = lbl_1_data_CE0[1];
                camera->rate = 0.06f;
                camera->slerpRate = 0.06f;
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                ring->unk10 = 1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 4:
            Hu3DMotionSpeedSet(player->unk24, 3.0f);
            t = (float)work->unk1C / 60.0f;
            e2->pos.y = e1->pos.y = e0->pos.y = 40.0f + 1000.0f * (1.0f - t);
            if (work->unk1C == 20 && ring->unkCC < 0) {
                ring->unkCC = fn_1_814(0x8A2);
            }
            if (++work->unk1C > 60) {
                fn_1_21B68(camera, 1, 50, 30.0f, 0.55f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
                Hu3DMotionSpeedSet(player->unk24, 1.0f);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            t = work->unk1C / 60.0f;
            input->unk8 = input->unkC = input->stickX = input->stickY = 0;
            if (work->unk1C >= 10) {
                if (work->unk1C == 10) {
                    input->unkC = 0x100;
                }
                input->unk8 = 0x100;
            }
            fn_1_7D58(player);
            e0->pos.x = lbl_1_bss_794C.x * t;
            e0->pos.z = lbl_1_bss_794C.z * t;
            e1->pos.x = lbl_1_bss_7940.x * t;
            e1->pos.z = lbl_1_bss_7940.z * t;
            e2->pos.x = lbl_1_bss_7934.x * t;
            e2->pos.z = lbl_1_bss_7934.z * t;
            if (++work->unk1C > 60) {
                input->unk8 = input->unkC = input->stickX = input->stickY = 0;
                player->unk6 = 0;
                player->unk4 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 6:
            player->unk9A = 28;
            player->unk9C = 0;
            if (++work->unk1C > 30) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 7:
            if (work->unk28AC >= 0) {
                fn_1_83C(work->unk28AC);
                work->unk28AC = -1;
            }
            {
                s32 sub = GwSystem.subGameNo;

                if (sub < 1) {
                    GwSystem.subGameNo = 1;
                }
            }
            player->unk4 = player->unk6 = 0;
            work->unk10 = 0;
            ret = 1;
            break;
        case 10:
            t = work->unk1C / 120.0f;
            fn_1_22694(light, 1, t);
            fn_1_4748(back, 1, t);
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
                Vec v3 = { 0.0f, 0.0f, 0.0f };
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
                diff.x = 0.0f;
                diff.y = 0.0f;
                diff.z = 1.0f;
                if (fn_1_AD98(player, &diff, 0.9f) != 0) {
                    player->unk9A = 0;
                    player->unk9C = 1;
                }
            }
            work->unk1C++;
            if (work->unk1C > 120 && dist <= 10.0f) {
                {
                    Vec v4 = { 0.0f, 0.0f, 0.0f };
                    Vec *p4 = &v4;

                    player->pos = *p4;
                }
                player->unk94 = player->unk90 = 0.0f;
                player->unkB0 = player->unk90;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 11:
            diff.x = 0.0f;
            diff.y = 0.0f;
            diff.z = 1.0f;
            if (fn_1_AD98(player, &diff, 0.9f) != 0) {
                player->unk9A = 26;
                player->unk9C = 1;
                ring->unk10 = 1;
                work->unk1C = 0;
                work->unk10 = 4;
            }
            break;
    }
    return ret;
}

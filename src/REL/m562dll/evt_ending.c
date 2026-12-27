#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "humath.h"
#include "math.h"

#include "REL/m562dll.h"
#include "REL/m562dll/effect.h"
#include "REL/m562dll/types.h"

// Views of sub-objects that belong to other units (TODO(shared header): m562dll.h)
typedef struct M562EndBack_s {
    /* 0x000 */ char unk0[0x5B4];
    /* 0x5B4 */ s16 modelId;
} M562EndBack;

typedef struct M562EndSub160_s {
    /* 0x00 */ char unk0[0x12];
    /* 0x12 */ s16 modelId[2];
} M562EndSub160;

// TODO(shared header): prototypes of other units of this module
void fn_1_1D9C(M562Work *work);
void fn_1_2DC08(s16 arg0, Vec *pos, s16 type);
void fn_1_4748(void *sub, s16 arg1, float arg2);
void fn_1_7D58(M562Player *player);
s32 fn_1_AD98(M562Player *player, Vec *dir, float speed);
s32 fn_1_814(s32 seNo);
void fn_1_83C(s32 seNo);
void fn_1_864(s32 seNo, s32 speed);
// fn_1_A6C declared in m562dll.h

s32 fn_1_29DF8(M562Work *work);

Vec lbl_1_data_EA8[5] = {
    { 0.0f, 800.0f, 1400.0f },
    { 0.0f, 468.0f, 810.0f },
    { 0.0f, 1796.0f, 873.0f },
    { 0.0f, 1072.0f, 739.0f },
    { 0.0f, 400.0f, 1280.0f },
};

Vec lbl_1_data_EE4[5] = {
    { 0.0f, 100.0f, -200.0f },
    { 0.0f, 210.0f, -1111.0f },
    { 0.0f, 483.0f, -1111.0f },
    { 0.0f, 483.0f, -1111.0f },
    { 0.0f, 85.0f, 7.0f },
};

Vec lbl_1_data_F20 = { 0.0f, 0.0f, 500.0f };
Vec lbl_1_data_F2C = { 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_F38 = 1;
Vec lbl_1_data_F3C = { 0.0f, -3800.0f, -26000.0f };
Vec lbl_1_data_F48 = { -680.0f, 370.0f, -2100.0f };
s32 lbl_1_data_F54 = 1;
Vec lbl_1_data_F58 = { 680.0f, 370.0f, -2100.0f };
s32 lbl_1_data_F64 = 1;

s32 lbl_1_bss_79A0;
Vec lbl_1_bss_79A4;
Vec lbl_1_bss_79B0;
Vec lbl_1_bss_79BC;
Vec lbl_1_bss_79C8;
Vec lbl_1_bss_79D4;
Vec lbl_1_bss_79E0;
Vec lbl_1_bss_79EC;

#define M562_ABS(x) (((x) >= 0.0f) ? (x) : -(x))
#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))

s32 fn_1_29DF8(M562Work *work)
{
    M562Camera *camera;
    M562Boss *koopa;
    M562Player *player;
    M562PlayerInput *input;
    M562EndSub160 *sub160;
    s16 modelId;
    s32 ret;
    M562EndBack *back;
    float dist;
    void *boss;
    void *fire;
    Vec dir;
    Vec pos;
    float t;
    float ease;
    void *fade;
    double yy;

    fade =(char *)work + 0x2858;
    camera = &work->camera[0];
    back = (M562EndBack *)((char *)work + 0x227C);
    player = &work->player;
    input = (M562PlayerInput *)((char *)player + 0x6C);
    boss = (char *)work + 0x30C;
    koopa = M562_BOSS(work);
    sub160 = (M562EndSub160 *)((char *)work + 0x160);
    fire = (char *)work + 0x88C;
    ret = 0;
    switch (work->unk10) {
        case 0:
            fn_1_1D9C(work);
            player->unk4 = player->unk6 = 0;
            Hu3DModelAttrReset(back->modelId, 1);
            camera->mode = 1;
            camera->posGoal = lbl_1_data_EA8[0];
            camera->lookGoal = lbl_1_data_EE4[0];
            camera->modeOld = 0;
            camera->rate = 0.04f;
            camera->slerpRate = 0.04f;
            lbl_1_bss_79EC = koopa->pos;
            lbl_1_data_F38 = 1;
            lbl_1_bss_79A0 = 0;
            lbl_1_bss_79E0 = lbl_1_data_F48;
            {
                Vec zeroA = { 0.0f, 0.0f, 0.0f };
                Vec *pA = &zeroA;
                lbl_1_bss_79D4 = *pA;
            }
            lbl_1_bss_79C8.x = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_bss_79C8.y = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_bss_79C8.z = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_data_F54 = 1;
            lbl_1_bss_79BC = lbl_1_data_F58;
            {
                Vec zeroB = { 0.0f, 0.0f, 0.0f };
                Vec *pB = &zeroB;
                lbl_1_bss_79B0 = *pB;
            }
            lbl_1_bss_79A4.x = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_bss_79A4.y = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_bss_79A4.z = 3.0f * ((float)(frand() % 10000) / 10000.0f);
            lbl_1_data_F64 = 1;
            work->unk1C = 0;
            work->unk10++;
        case 1:
            if (++work->unk1C >= 90) {
                camera->mode = 1;
                camera->posGoal = lbl_1_data_EA8[1];
                camera->lookGoal = lbl_1_data_EE4[1];
                camera->modeOld = 0;
                camera->rate = 0.02f;
                camera->slerpRate = 0.02f;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 2:
            if (work->unk28AC < 0) {
                work->unk28AC = fn_1_814(0x8B5);
            }
            fn_1_4748(sub160, 4, (float)work->unk1C / 180.0f);
            if (work->unk1C % 30 == 0) {
                fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
            }
            work->unk1C++;
            if (work->unk1C >= 180) {
                camera->mode = 1;
                camera->posGoal = lbl_1_data_EA8[2];
                camera->lookGoal = lbl_1_data_EE4[2];
                camera->modeOld = 0;
                camera->rate = 0.02f;
                camera->slerpRate = 0.02f;
                fn_1_A6C(0x7C);
                koopa->unk52 = 0x11;
                koopa->unk54 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 3:
            t = Hu3DMotionMaxTimeGet(koopa->modelId);
            if (Hu3DMotionTimeGet(koopa->modelId) >= t) {
                Hu3DMotionTimeSet(koopa->modelId, 13.0f);
            }
            t = (float)work->unk1C / 300.0f;
            if (work->unk1C % 20 == 0) {
                fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
            }
            if (work->unk1C == 60) {
                pos = koopa->pos;
                pos.y = -100.0f;
                fn_1_2DC08(camera->camNo, &pos, 2);
            }
            koopa->pos.z = koopa->pos.z + 80.0 * HuSin(200.0f * (360.0f * t));
            work->unk1C++;
            if (work->unk1C >= 300) {
                lbl_1_data_F2C.x = 3.0f * ((float)(frand() % 10000) / 10000.0f);
                lbl_1_data_F2C.y = 3.0f * ((float)(frand() % 10000) / 10000.0f);
                lbl_1_data_F2C.z = 3.0f * ((float)(frand() % 10000) / 10000.0f);
                koopa->unk52 = 10;
                koopa->unk54 = 0;
                camera->mode = 1;
                camera->posGoal = lbl_1_data_EA8[3];
                camera->lookGoal = lbl_1_data_EE4[3];
                camera->modeOld = 0;
                camera->rate = 0.01f;
                camera->slerpRate = 0.01f;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 4:
            if (lbl_1_data_F38 != 0) {
                t = Hu3DMotionMaxTimeGet(koopa->modelId);
                if (Hu3DMotionTimeGet(koopa->modelId) >= t) {
                    Hu3DMotionTimeSet(koopa->modelId, 48.0f);
                }
                dist = M562_ABS(lbl_1_data_F3C.z - koopa->pos.z);
                ease = dist / 22000.0f;
                ease = 1.0f - M562_CLAMP01(ease);
                if (ease < 0.3f) {
                    if (work->unk1C % 15 == 0) {
                        fn_1_21B68(camera, 1, 50, 10.0f, 0.95f * (1.0f - ease), 90.0f);
                        omVibrate(player->unk14, 10, 12, 0);
                    }
                }
                else if (ease < 0.6f) {
                    if (work->unk1C % 20 == 0) {
                        fn_1_21B68(camera, 1, 50, 10.0f, 0.55f, 90.0f);
                        omVibrate(player->unk14, 10, 4, 2);
                    }
                }
                else if (work->unk1C % 30 == 0) {
                    fn_1_21B68(camera, 1, 50, 10.0f, 0.25f, 90.0f);
                    omVibrate(player->unk14, 10, 6, 6);
                }
                pos.x = 2500.0 * HuSin(10.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
                if (ease < 0.5f) {
                    yy = 200.0 * HuSin(90.0 * (ease / 0.5f));
                }
                else {
                    yy = 200.0 + (lbl_1_data_F3C.y - 200.0f) * HuSin(90.0f * ((ease - 0.5f) / 0.5f));
                }
                pos.y = yy;
                pos.y = pos.y + 2500.0 * HuCos(10.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
                koopa->pos.x = pos.x;
                koopa->pos.y = lbl_1_bss_79EC.y + pos.y;
                koopa->pos.z = koopa->pos.z - (30.0f + 30.0f * ease);
                t = 5.5f + -5.0f * ease;
                Hu3DModelScaleSet(koopa->modelId, t, t, t);
                if (ease > 0.1f) {
                    VECAdd(&koopa->rot, &lbl_1_data_F2C, &koopa->rot);
                }
                if (dist < 100.0f || koopa->pos.z < lbl_1_data_F3C.z) {
                    Hu3DModelAttrSet(koopa->modelId, 1);
                    lbl_1_data_F38 = 0;
                }
            }
            if (work->unk1C == 180) {
                fn_1_814(0x8C7);
            }
            if (work->unk1C == 300) {
                camera->mode = 1;
                camera->posGoal = lbl_1_data_EA8[4];
                camera->lookGoal = lbl_1_data_EE4[4];
                camera->modeOld = 0;
                camera->rate = 0.02f;
                camera->slerpRate = 0.02f;
                if (work->unk28AC >= 0) {
                    fn_1_864(work->unk28AC, 5000);
                }
            }
            work->unk1C++;
            if (lbl_1_data_F38 == 0 && work->unk1C >= 300) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = 1.0f;
            if (fn_1_AD98(player, &dir, 0.9f) != 0) {
                player->unk9A = 0x18;
                player->unk9C = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 6:
            if (work->unk28AC >= 0) {
                fn_1_83C(work->unk28AC);
                work->unk28AC = -1;
            }
            t = (float)work->unk1C / 120.0f;
            fn_1_4748(sub160, 4, 1.0f - M562_CLAMP01(t));
            if (++work->unk1C >= 300) {
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer->mgCoinBonus = 10;
                }
                player->unk4 = 0;
                player->unk6 = 0;
                work->unk1C = 0;
                work->unk10 = 0;
                ret = 1;
                return ret;
            }
            break;
    }
    if (work->unk10 < 4) {
        VECSubtract(&lbl_1_data_F20, &player->pos, &dir);
        dir.y = 0.0f;
        if (VECMag(&dir) > 30.0f) {
            VECNormalize(&dir, &dir);
            input->unk8 = input->unkC = input->stickX = input->stickY = 0;
            input->stickX = 56.0f * dir.x;
            t = -dir.z;
            input->stickY = 56.0f * t;
            fn_1_7D58(player);
        }
        else {
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = -1.0f;
            fn_1_AD98(player, &dir, 0.9f);
        }
    }
    if (work->unk10 >= 2) {
        if (lbl_1_bss_79A0 == 0x1FE) {
            pos = lbl_1_data_F48;
            fn_1_2DC08(camera->camNo, &pos, 2);
            pos.y = 50.0f;
            fn_1_2DC08(camera->camNo, &pos, 2);
            fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
            omVibrate(player->unk14, 10, 12, 0);
            fn_1_814(0x8C4);
        }
        else if (lbl_1_bss_79A0 == 0x208) {
            pos = lbl_1_data_F58;
            fn_1_2DC08(camera->camNo, &pos, 2);
            pos.y = 50.0f;
            fn_1_2DC08(camera->camNo, &pos, 2);
            fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
            omVibrate(player->unk14, 10, 12, 0);
            fn_1_814(0x8C4);
        }
        else if (lbl_1_bss_79A0 == 0x23A) {
            Hu3DMotionSpeedSet(sub160->modelId[0], 0.1f);
        }
        else if (lbl_1_bss_79A0 == 0x244) {
            Hu3DMotionSpeedSet(sub160->modelId[1], 0.1f);
        }
        if (lbl_1_bss_79A0 > 0x1FE && lbl_1_data_F54 != 0) {
            modelId = sub160->modelId[0];
            dist = M562_ABS(lbl_1_data_F3C.z - lbl_1_bss_79E0.z);
            t = dist / 23900.0f;
            ease = 1.0f - M562_CLAMP01(t);
            lbl_1_bss_79E0.x = lbl_1_data_F48.x + 2000.0 * HuSin(3.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
            if (ease < 0.5f) {
                yy = 200.0 * HuSin(90.0 * (ease / 0.5f));
            }
            else {
                yy = 200.0 + (lbl_1_data_F3C.y - 1000.0f) * HuSin(90.0f * ((ease - 0.5f) / 0.5f));
            }
            lbl_1_bss_79E0.y = yy;
            lbl_1_bss_79E0.y += 2000.0 * HuCos(3.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
            lbl_1_bss_79E0.y += lbl_1_data_F48.y;
            lbl_1_bss_79E0.z -= (5.0f + 200.0f * ease);
            lbl_1_bss_79D4.x += lbl_1_bss_79C8.x * (0.3f + 0.7f * ease);
            lbl_1_bss_79D4.y += lbl_1_bss_79C8.y * (0.3f + 0.7f * ease);
            lbl_1_bss_79D4.z += lbl_1_bss_79C8.z * (0.3f + 0.7f * ease);
            Hu3DModelPosSet(modelId, lbl_1_bss_79E0.x, lbl_1_bss_79E0.y, lbl_1_bss_79E0.z);
            t = 1.0f - ease;
            Hu3DModelScaleSet(modelId, t, t, t);
            Hu3DModelRotSet(modelId, lbl_1_bss_79D4.x, lbl_1_bss_79D4.y, lbl_1_bss_79D4.z);
            if (dist < 100.0f || lbl_1_bss_79E0.z < lbl_1_data_F3C.z) {
                Hu3DModelAttrSet(modelId, 1);
                lbl_1_data_F54 = 0;
            }
        }
        if (lbl_1_bss_79A0 > 0x208 && lbl_1_data_F64 != 0) {
            modelId = sub160->modelId[1];
            dist = M562_ABS(lbl_1_data_F3C.z - lbl_1_bss_79BC.z);
            t = dist / 23900.0f;
            ease = 1.0f - M562_CLAMP01(t);
            lbl_1_bss_79BC.x = lbl_1_data_F58.x + 1500.0 * HuSin(4.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
            if (ease < 0.5f) {
                yy = 200.0 * HuSin(90.0 * (ease / 0.5f));
            }
            else {
                yy = 200.0 + (lbl_1_data_F3C.y - 1000.0f) * HuSin(90.0f * ((ease - 0.5f) / 0.5f));
            }
            lbl_1_bss_79BC.y = yy;
            lbl_1_bss_79BC.y += 1500.0 * HuCos(4.0f * (360.0f * ease)) * HuSin(180.0f * (1.0f - ((1.0f - ease) * (1.0f - ease))));
            lbl_1_bss_79BC.y += lbl_1_data_F58.y;
            lbl_1_bss_79BC.z -= (5.0f + 200.0f * ease);
            lbl_1_bss_79B0.x += lbl_1_bss_79A4.x * (0.3f + 0.7f * ease);
            lbl_1_bss_79B0.y += lbl_1_bss_79A4.y * (0.3f + 0.7f * ease);
            lbl_1_bss_79B0.z += lbl_1_bss_79A4.z * (0.3f + 0.7f * ease);
            Hu3DModelPosSet(modelId, lbl_1_bss_79BC.x, lbl_1_bss_79BC.y, lbl_1_bss_79BC.z);
            t = 1.0f - ease;
            Hu3DModelScaleSet(modelId, t, t, t);
            Hu3DModelRotSet(modelId, lbl_1_bss_79B0.x, lbl_1_bss_79B0.y, lbl_1_bss_79B0.z);
            if (dist < 100.0f || lbl_1_bss_79BC.z < lbl_1_data_F3C.z) {
                Hu3DModelAttrSet(modelId, 1);
                lbl_1_data_F64 = 0;
            }
        }
        lbl_1_bss_79A0++;
    }
    return ret;
}

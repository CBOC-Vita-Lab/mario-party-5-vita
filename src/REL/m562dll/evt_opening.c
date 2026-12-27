#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/types.h"

#include "game/audio.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/window.h"

extern double sin(double x);

// Views of objects owned by other units (TODO(shared header): m562dll.h)
typedef struct M562OpenFireObj_s {
    /* 0x00 */ char unk0[0x10];
    /* 0x10 */ u16 state;
    /* 0x12 */ char unk12[0xA];
    /* 0x1C */ s16 mdl1C;
    /* 0x1E */ char unk1E[0x10];
    /* 0x2E */ s16 mdl2E;
    /* 0x30 */ char unk30[0x14];
    /* 0x44 */ float x;
    /* 0x48 */ char unk48[4];
    /* 0x4C */ float z;
    /* 0x50 */ char unk50[0x2C];
} M562OpenFireObj; // size 0x7C

typedef struct M562OpenFire_s {
    /* 0x0000 */ char unk0[0xC];
    /* 0x000C */ M562OpenFireObj obj[0x23];
    /* 0x1100 */ s16 life;
} M562OpenFire;

typedef struct M562OpenHud_s {
    /* 0x0 */ M562Work *work;
    /* 0x4 */ s16 mdl4;
    /* 0x6 */ s16 mot6;
} M562OpenHud;

// TODO(shared header): prototypes of other units of this module
void fn_1_16F0(M562Work *work, s16 arg1);
s32 fn_1_AD98(M562Player *player, Vec *dir, float speed);

s32 fn_1_2446C(M562Work *work);

Vec lbl_1_data_C30[4] = {
    { 0.0f, 420.0f, 2040.0f },
    { 0.0f, 500.0f, 578.0f },
    { 0.0f, 347.9f, 26.0f },
    { 0.0f, 1000.0f, 1400.0f },
};
Vec lbl_1_data_C60[4] = {
    { 0.0f, 580.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 346.54f, 21.37f },
    { 0.0f, 100.0f, -200.0f },
};
s32 lbl_1_data_C90 = -1;

s16 lbl_1_bss_7900;
s16 lbl_1_bss_7902;
float lbl_1_bss_7904[3];
float lbl_1_bss_7910[3];
Vec lbl_1_bss_791C;
s16 lbl_1_bss_7928[4];

// NONMATCHING: register allocation of temporaries and post-increment codegen differ; same behavior
// Opening event: Bowser's flame balls fly in, then the player and Bowser exchange words
s32 fn_1_2446C(M562Work *work)
{
    M562OpenHud *hud = (M562OpenHud *)&work->unk2858;
    M562Camera *camera = &work->camera[0];
    M562Player *player = &work->player;
    M562Koopa *koopa = &work->koopa;
    M562KoopaPart *part = &work->koopa.part;
    M562PlayerInput *input = (M562PlayerInput *)((char *)player + 0x6C);
    M562Back *back = &work->back;
    M562OpenFire *fire = (M562OpenFire *)work->fire;
    s32 ret = 0;
    s32 i;
    s16 idx;
    s32 cur;
    s32 low;
    s32 n;
    M562OpenFireObj *obj;
    Vec dir;
    float t;

    switch (work->unk10) {
        case 0:
            fn_1_16F0(work, 0);
            lbl_1_bss_0->unk28B0 = fn_1_814(0x8CA);
            {
            s32 sub = GwSystem.subGameNo;

            if (sub >= 0) {
                back->unk24 = 1;
                back->unk28 = 0;
                player->unk9A = 28;
                player->unk9C = 0;
                player->unk94 = player->unk90 = 180.0f;
                player->unkB0 = player->unk90;
                ret = 1;
            } else {
                player->unk9A = 30;
                player->unk9C = 0;
                work->gauge[0].show = 0;
                for (i = 0; i < 35; i++) {
                    obj = &fire->obj[i];
                    Hu3DModelAttrSet(obj->mdl1C, 1);
                    Hu3DModelAttrSet(obj->mdl2E, 1);
                }
                back->unk24 = 0;
                back->unk28 = 0;
                Hu3DModelAttrSet(hud->mdl4, 1);
                for (i = 0; i < 3; i++) {
                    s16 mdl = Hu3DModelLink(hud->mdl4);

                    lbl_1_bss_7928[i] = mdl;
                    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
                    Hu3DModelScaleSet(mdl, 15.0f, 15.0f, 15.0f);
                    Hu3DModelCameraSet(mdl, camera->camNo);
                    Hu3DModelLayerSet(mdl, 4);
                    Hu3DModelAttrSet(mdl, 1);
                    Hu3DMotionSet(mdl, hud->mot6);
                    Hu3DModelAttrSet(mdl, 0x40000001);
                    t = (float)(frand() % 10000) / 10000.0f;
                    lbl_1_bss_7910[i] = 360.0f * t;
                    t = (float)(frand() % 10000) / 10000.0f;
                    lbl_1_bss_7904[i] = 30.0f * t;
                }
                camera->mode = 1;
                camera->pos = lbl_1_data_C30[0];
                camera->posGoal = camera->pos;
                camera->look = lbl_1_data_C60[0];
                camera->lookGoal = camera->look;
                camera->modeOld = 0;
                camera->posGoal = lbl_1_data_C30[1];
                camera->lookGoal = lbl_1_data_C60[1];
                camera->rate = 0.04f;
                camera->slerpRate = 0.03f;
                lbl_1_data_C90 = fn_1_814(0x8B5);
                Hu3DMotionSpeedSet(back->mdl40, 1.25f);
                work->unk1C = 0;
                work->unk10++;
            }
            }
            break;
        case 1:
            Hu3DMotionTimeSet(player->unk24, 0.0f);
            if (work->unk1C++ > 180) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 2:
            if (work->unk1C == 5) {
                CharFXPlay(player->unk18, 0x9E);
            }
            if (++work->unk1C >= 30) {
                player->unk9A = 26;
                player->unk9C = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 3:
            Hu3DMotionSpeedSet(player->unk24, 3.0f);
            if (++work->unk1C >= 40) {
                Hu3DMotionSpeedSet(player->unk24, 1.0f);
                player->unk9A = 1;
                player->unk9C = 1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 4:
            dir.x = 0.0f;
            dir.y = 0.0f;
            dir.z = -1.0f;
            if (fn_1_AD98(player, &dir, 0.9f) != 0) {
                player->unk94 = player->unk90 = 180.0f;
                player->unk9A = 0;
                player->unk9C = 1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            if (++work->unk1C >= 30) {
                camera->modeOld = 0;
                camera->posGoal = lbl_1_data_C30[2];
                camera->lookGoal = lbl_1_data_C60[2];
                camera->rate = 0.05f;
                camera->slerpRate = 0.06f;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 6:
            t = (float)work->unk1C / 60.0f;
            if (work->unk1C++ > 60) {
                camera->posGoal = lbl_1_data_C30[2];
                camera->lookGoal = lbl_1_data_C60[2];
                fn_1_814(0x8C2);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 7:
            if (work->unk1C < 20) {
                back->unk24 = 1;
                back->unk28 = 1;
            } else {
                back->unk24 = 1;
                back->unk28 = 0;
            }
            work->unk1C++;
            if (work->unk1C > 60) {
                back->unk28 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 8:
            HuWinExOpen(work->winId);
            HuWinMesSet(work->winId, 0x410000);
            koopa->unk4A = 5;
            koopa->unk4C = 1;
            koopa->unk50 = 30;
            koopa->unk6 = 10;
            fn_1_814(0x8B3);
            lbl_1_bss_7900 = 0;
            work->unk1C = 0;
            work->unk10++;
            break;
        case 9:
            if (HuWinStatGet(work->winId) == 2) {
                lbl_1_bss_7900 = 0;
            } else if (HuWinStatGet(work->winId) == 1) {
                if (++lbl_1_bss_7900 == 5) {
                    koopa->unk48 = 0;
                    koopa->unk4A = 5;
                    koopa->unk4C = 1;
                }
            } else if (HuWinStatGet(work->winId) == 0) {
                lbl_1_bss_7900 = 0;
                koopa->unk4A = 0;
                koopa->unk4C = 1;
                player->unk9A = 26;
                player->unk9C = 1;
                camera->modeOld = 0;
                camera->posGoal = lbl_1_data_C30[3];
                camera->lookGoal = lbl_1_data_C60[3];
                camera->rate = 0.06f;
                camera->slerpRate = 0.06f;
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                lbl_1_bss_7902 = -1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 10:
            Hu3DMotionSpeedSet(player->unk24, 3.0f);
            t = (float)work->unk1C / 120.0f;
            idx = t * (float)((fire->life + 2) / 3);
            if (idx > (fire->life + 2) / 3) {
                cur = (fire->life + 2) / 3;
            } else {
                if (idx < 0) {
                    low = 0;
                } else {
                    low = idx;
                }
                cur = low;
            }
            idx = cur;
            if (idx != lbl_1_bss_7902 && fire->obj[idx * 3].state != 7) {
                fn_1_814(0x8B7);
                fn_1_21B68(camera, 1, 50, 30.0f, 0.55f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
            }
            lbl_1_bss_7902 = idx;
            for (i = 0; i < 3; i++) {
                obj = &fire->obj[i + idx * 3];
                if (obj->state != 7 && i + idx * 3 < 35) {
                    Hu3DModelAttrReset(obj->mdl1C, 1);
                    Hu3DModelAttrReset(obj->mdl2E, 1);
                    {
                        Vec v = { 0.0f, 0.0f, 0.0f };
                        Vec *p = &v;

                        v.x = obj->x;
                        v.z = obj->z;
                        lbl_1_bss_791C = *p;
                    }
                    Hu3DModelPosSet(lbl_1_bss_7928[i], lbl_1_bss_791C.x, lbl_1_bss_791C.y, lbl_1_bss_791C.z);
                    Hu3DModelAttrReset(lbl_1_bss_7928[i], 1);
                } else {
                    Hu3DModelAttrSet(lbl_1_bss_7928[i], 1);
                }
                Hu3DModelRotSet(lbl_1_bss_7928[i], lbl_1_bss_7904[i], lbl_1_bss_7910[i], 0.0f);
                lbl_1_bss_7910[i] += 6.0f;
            }
            if (++work->unk1C > 120) {
                Hu3DMotionSpeedSet(player->unk24, 1.0f);
                player->unk9A = 28;
                player->unk9C = 0;
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_7928[i], 1);
                }
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 11:
            t = (float)work->unk1C / 30.0f;
            Hu3DMotionSpeedSet(back->mdl40, 0.25 + sin(3.141592653589793 * (90.0f + 90.0f * t) / 180.0));
            if (work->unk1C++ > 30) {
                for (i = 0; i < 3; i++) {
                    Hu3DModelKill(lbl_1_bss_7928[i]);
                }
                fn_1_864(lbl_1_data_C90, 1000);
                lbl_1_data_C90 = -1;
                {
                    s32 sub = GwSystem.subGameNo;
                    if (sub < 0) {
                        GwSystem.subGameNo = 0;
                    }
                }
                work->unk1C = 0;
                work->gauge[0].show = 1;
                ret = 1;
            }
            break;
    }
    return ret;
}

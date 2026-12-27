#define _MATH_H
#include "REL/m562dll.h"
#include "REL/m562dll/main.h"

#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/object.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/audio.h"

extern double sin(double x);

#define M562_CLAMP01(x) (((x) > 1.0f) ? 1.0f : (((x) < 0.0f) ? 0.0f : (x)))

// View of the Bowser boss object at M562Work+0x3C4 (koopaboss.c) as used by this event
// TODO(shared header): m562dll.h
typedef struct M562GrowBoss_s {
    /* 0x000 */ char unk0[4];
    /* 0x004 */ s16 unk4;
    /* 0x006 */ char unk6[0x1A];
    /* 0x020 */ s16 mdl20;
    /* 0x022 */ char unk22[0x2E];
    /* 0x050 */ s16 unk50;
    /* 0x052 */ s16 unk52;
    /* 0x054 */ s32 unk54;
    /* 0x058 */ Vec pos;
    /* 0x064 */ char unk64[0xCE];
    /* 0x132 */ s16 mdl132;
} M562GrowBoss;

// Layout of the 0xC byte HUD block at M562Work+0x2858 (main.c)
typedef struct M562GrowHud_s {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ s16 mdl8;
} M562GrowHud;

// TODO(shared header): prototypes of other units of this module
float (*fn_1_1010C(void *boss))[4];
void fn_1_2DC08(s16 arg0, Vec *pos, s16 type);
void fn_1_4748(M562Back *back, s16 stage, float t);

s32 fn_1_280C8(M562Work *work);

// Camera positions (pos, then look) of the growth sequence
Vec lbl_1_data_DB0[4] = {
    { 0.0f, 478.0f, 485.0f },
    { 0.0f, 262.0f, 540.0f },
    { 0.0f, 1800.0f, 785.0f },
    { 0.0f, 800.0f, 1400.0f },
};
Vec lbl_1_data_DE0[4] = {
    { 0.0f, -76.0f, -1280.0f },
    { 0.0f, 1040.0f, -1280.0f },
    { 0.0f, 285.0f, -1026.0f },
    { 0.0f, 100.0f, -200.0f },
};
Vec lbl_1_data_E10 = { 0.0f, 1000.0f, 1000.0f };
Vec lbl_1_data_E1C = { 0.0f, -1.0f, -1.0f };
GXColor lbl_1_data_E28 = { 0, 0, 0, 0 };
GXColor lbl_1_data_E2C = { 0x80, 0xB0, 0xFF, 0xFF };
Vec lbl_1_data_E30 = { 0.0f, 1000.0f, -280.0f };
Vec lbl_1_data_E3C = { 0.0f, 55.0f, -1250.0f };
Vec lbl_1_data_E48 = { 0.0f, 0.0f, 0.0f };
Vec lbl_1_data_E54 = { 0.0f, 0.0f, 0.0f };
s16 lbl_1_data_E60 = -1;
s32 lbl_1_data_E64 = -1;

s16 lbl_1_bss_7990;
float lbl_1_bss_7994;
s16 lbl_1_bss_7998;
s16 lbl_1_bss_799A;
s16 lbl_1_bss_799C;

// NONMATCHING: register allocation of temporaries and constant hoisting differ; logic follows the asm
// Koopa growth event: Bowser inhales the flame ball and grows into the giant boss
s32 fn_1_280C8(M562Work *work)
{
    M562Light *light = &work->light;
    M562GrowHud *hud = (M562GrowHud *)&work->unk2858;
    M562Camera *camera = &work->camera[0];
    M562Stage *stage = &work->stageTiles;
    M562Player *player = &work->player;
    void *input = (char *)player + 0x6C;
    M562Koopa *koopa = &work->koopa;
    M562Mecha *mecha = (M562Mecha *)work->mecha;
    M562GrowBoss *boss = (M562GrowBoss *)((char *)work + 0x3C4);
    M562Back *back = &work->back;
    void *fire = work->fire;
    s32 ret = 0;
    float t;
    Vec pos;
    float (*mp)[4];
    float (*dst)[4];
    s32 sub2;
    Mtx mtx;
    s32 sub;
    float v;
    float s;

    switch (work->unk10) {
        case 0:
            fn_1_16F0(work, 3);
            back->unk24 = 0;
            back->unk28 = 0;
            mecha->enable = 0;
            lbl_1_bss_7998 = 0;
            lbl_1_data_E64 = -1;
            fn_1_864(lbl_1_bss_0->unk28B0, 1000);
            lbl_1_bss_0->unk28B0 = -1;
            HuAudAUXSet(4, 1);
            if (work->unk28AC >= 0) {
                fn_1_864(work->unk28AC, 3000);
            }
            Hu3DModelAttrReset(stage->mdl5B4, 1);
            sub2 = GwSystem.subGameNo;
            if (sub2 >= 3) {
                camera->mode = 1;
                camera->pos = lbl_1_data_DB0[3];
                camera->posGoal = camera->pos;
                camera->look = lbl_1_data_DE0[3];
                camera->lookGoal = camera->look;
                camera->modeOld = 0;
                camera->rate = 0.05f;
                camera->slerpRate = 0.05f;
                boss->pos = lbl_1_data_E3C;
                boss->pos.y = -500.0f;
                boss->unk50 = boss->unk52 = 1;
                boss->unk54 = 1;
                player->pos = lbl_1_data_E30;
                player->pos.y = 0.0f;
                player->pos.z = 500.0f;
                player->unk94 = player->unk90 = 180.0f;
                player->unkB0 = player->unk90;
                player->unk9A = 28;
                player->unk9C = 0;
                Hu3DModelAttrSet(stage->mdl5B0, 1);
                Hu3DModelAttrSet(hud->mdl8, 1);
                Hu3DModelAttrSet(stage->mdl5B4, 1);
                fn_1_22694(light, 3, 1.0f);
                fn_1_4748(back, 3, 1.0f);
                work->unk1C = 0;
                work->unk10 = 14;
            } else {
                if (work->bgmStream < 0) {
                    work->bgmStream = fn_1_A44(0x57);
                    fn_1_9BC(work->bgmStream, 127, 0);
                }
                camera->mode = 1;
                camera->pos = lbl_1_data_DB0[0];
                camera->posGoal = camera->pos;
                camera->look = lbl_1_data_DE0[0];
                camera->lookGoal = camera->look;
                camera->modeOld = 0;
                camera->rate = 1.0f;
                camera->slerpRate = 1.0f;
                boss->pos = lbl_1_data_E3C;
                boss->unk52 = 11;
                boss->unk54 = 1;
                boss->unk4 = 0;
                s = 1.5f;
                Hu3DModelScaleSet(boss->mdl20, s, s, s);
                Hu3DModelAttrReset(hud->mdl8, 1);
                player->unk4 = 0;
                player->unk9A = 3;
                player->unk9C = 0;
                player->pos = lbl_1_data_E30;
                player->unk94 = player->unk90 = 180.0f;
                player->unkB0 = player->unk90;
                player->unkC4 = 0.0f;
                fn_1_22694(light, 3, 1.0f);
                fn_1_4748(back, 3, 1.0f);
                lbl_1_data_E60 = -1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 1:
            player->unkC4 -= 1.5f;
            player->pos.y += player->unkC4;
            if (player->unkC4 < 0.0f) {
                if (player->pos.y <= 0.0f) {
                    player->pos.y = 0.0f;
                    player->unkC4 = 0.0f;
                    player->unk9A = 4;
                    player->unk9C = 0;
                    work->unk1C = 0;
                    work->unk10++;
                }
            }
            break;
        case 2:
            if (work->unk1C == 12) {
                player->unk9A = 28;
                player->unk9C = 0;
            }
            work->unk1C++;
            if (work->unk1C >= 120) {
                HuWinExOpen(work->winId);
                HuWinMesSet(work->winId, 0x410004);
                boss->unk52 = 18;
                boss->unk54 = 1;
                lbl_1_bss_799A = 2;
                lbl_1_bss_799C = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 3:
            if (HuWinStatGet(work->winId) == 2) {
                lbl_1_bss_799A = 2;
            } else if (HuWinStatGet(work->winId) == 1) {
                if (lbl_1_bss_799A == 2) {
                    if (lbl_1_bss_799C == 0) {
                        fn_1_814(0x2CA);
                    } else if (lbl_1_bss_799C == 2) {
                        fn_1_814(0x2CB);
                    }
                    lbl_1_bss_799C++;
                }
                lbl_1_bss_799A = 1;
            } else if (HuWinStatGet(work->winId) == 0) {
                lbl_1_bss_799A = 0;
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                boss->unk52 = 12;
                boss->unk54 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 4:
            if (work->unk1C > 20 && work->unk1C < 120 && work->unk1C % 30 == 0) {
                fn_1_814(0x8BB);
            }
            if (++work->unk1C >= 125) {
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 5:
            if (++work->unk1C >= 120) {
                boss->unk52 = 13;
                boss->unk54 = 0;
                pos = boss->pos;
                Hu3DModelPosSet(boss->mdl132, pos.x, pos.y, pos.z);
                Hu3DMotionSpeedSet(boss->mdl132, 9.66f);
                Hu3DModelAttrSet(boss->mdl132, 0x40000004);
                s = 1.5f;
                Hu3DModelScaleSet(boss->mdl132, s, s, s);
                lbl_1_data_E60 = Hu3DGLightCreateV(&lbl_1_data_E10, &lbl_1_data_E1C, &lbl_1_data_E28);
                Hu3DGLightStaticSet(lbl_1_data_E60, 1);
                Hu3DGLightSpotSet(lbl_1_data_E60, GX_SP_COS, 30.0f);
                Hu3DGLightInfinitytSet(lbl_1_data_E60);
                lbl_1_data_E64 = fn_1_814(0x8BA);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 6:
            if (work->unk1C == 30) {
                Hu3DModelAttrReset(boss->mdl132, 1);
            }
            if (lbl_1_data_E60 >= 0) {
                if (work->unk1C < 20) {
                    t = (float)work->unk1C / 20.0f;
                    Hu3DGLightColorSet(lbl_1_data_E60, (u8)(lbl_1_data_E2C.r * t), (u8)(lbl_1_data_E2C.g * t), (u8)(lbl_1_data_E2C.b * t), (u8)(lbl_1_data_E2C.a * t));
                } else if (work->unk1C > 260) {
                    t = (float)(work->unk1C - 260) / 40.0f;
                    t = 1.0f - t;
                    Hu3DGLightColorSet(lbl_1_data_E60, (u8)(lbl_1_data_E2C.r * t), (u8)(lbl_1_data_E2C.g * t), (u8)(lbl_1_data_E2C.b * t), (u8)(lbl_1_data_E2C.a * t));
                } else {
                    v = (float)work->unk1C / 300.0f;
                    t = 0.9f + 0.1f * sin(3.141592653589793 * (30.0f * (360.0f * v)) / 180.0);
                    Hu3DGLightColorSet(lbl_1_data_E60, (u8)(lbl_1_data_E2C.r * t), (u8)(lbl_1_data_E2C.g * t), (u8)(lbl_1_data_E2C.b * t), (u8)(lbl_1_data_E2C.a * t));
                }
            }
            v = (float)work->unk1C / 300.0f;
            if (work->unk1C % 20 == 0) {
                omVibrate(player->unk14, 10, 6, 6);
                fn_1_21B68(camera, 1, 50, 10.0f, 0.75f, 90.0f);
            }
            s = 1.5f + 4.0f * v + 0.04f * sin(3.141592653589793 * (200.0f * (360.0f * v)) / 180.0);
            Hu3DModelScaleSet(boss->mdl20, s, s, s);
            s = 1.5f + 4.0f * v;
            Hu3DModelScaleSet(boss->mdl132, s, s, s);
            t = Hu3DMotionMaxTimeGet(boss->mdl20);
            if (Hu3DMotionTimeGet(boss->mdl20) >= t) {
                Hu3DMotionTimeSet(boss->mdl20, 65.0f);
            }
            if (work->unk1C == 30) {
                fn_1_814(0x8C7);
            }
            if (work->unk1C == 120) {
                player->unkC = 0;
            } else if (work->unk1C == 290) {
                player->unkC = 1;
            }
            if (++work->unk1C == 60) {
                camera->posGoal = lbl_1_data_DB0[1];
                camera->lookGoal = lbl_1_data_DE0[1];
                camera->modeOld = 0;
                camera->rate = 0.01f;
                camera->slerpRate = 0.01f;
            } else if (work->unk1C >= 300) {
                Hu3DModelAttrSet(boss->mdl132, 1);
                Hu3DGLightKill(lbl_1_data_E60);
                lbl_1_data_E60 = -1;
                fn_1_83C(lbl_1_data_E64);
                lbl_1_data_E64 = -1;
                boss->unk52 = 0;
                boss->unk54 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 7:
            if (work->unk1C == 20) {
                fn_1_814(0x8BC);
            }
            work->unk1C++;
            if (work->unk1C >= 30) {
                camera->posGoal = lbl_1_data_DB0[2];
                camera->lookGoal = lbl_1_data_DE0[2];
                camera->modeOld = 0;
                camera->rate = 0.04f;
                camera->slerpRate = 0.04f;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 8:
            work->unk1C++;
            if (work->unk1C == 120) {
                fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
                omVibrate(player->unk14, 10, 12, 0);
                pos = boss->pos;
                pos.y = lbl_1_data_E3C.y;
                fn_1_2DC08(camera->camNo, &pos, 2);
                fn_1_814(0x8C0);
            } else if (work->unk1C == 130) {
                pos = boss->pos;
                pos.y = lbl_1_data_E3C.y;
                fn_1_2DC08(camera->camNo, &pos, 2);
            } else if (work->unk1C >= 140) {
                boss->unk52 = 14;
                boss->unk54 = 0;
                if (work->bgmStream >= 0) {
                    fn_1_9F4(work->bgmStream, 100);
                    work->bgmStream = -1;
                }
                HuWinExOpen(work->winId);
                HuWinMesSet(work->winId, 0x410005);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 9:
            work->unk1C++;
            t = Hu3DMotionMaxTimeGet(boss->mdl20);
            if (Hu3DMotionTimeGet(boss->mdl20) >= t) {
                Hu3DMotionTimeSet(boss->mdl20, 20.0f);
            }
            if (work->unk1C >= 90) {
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                lbl_1_data_E64 = fn_1_814(0x8BE);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 10:
            v = (float)work->unk1C / 300.0f;
            boss->pos.y = 55.0f + -555.0f * v;
            boss->pos.y = boss->pos.y + 10.0 * sin(3.141592653589793 * (200.0f * (360.0f * v)) / 180.0);
            if (work->unk1C % 10 == 0) {
                fn_1_21B68(camera, 1, 50, 10.0f, 0.95f, 90.0f);
            }
            if (work->unk1C % 30 == 0) {
                pos = boss->pos;
                pos.y = lbl_1_data_E3C.y;
                fn_1_2DC08(camera->camNo, &pos, 2);
                omVibrate(player->unk14, 10, 12, 0);
            }
            if ((work->unk1C + 15) % 30 == 0) {
                omVibrate(player->unk14, 10, 6, 6);
            }
            if (work->unk1C == 10) {
                boss->unk52 = 15;
                boss->unk54 = 0;
            } else if (work->unk1C == 20) {
                Hu3DMotionSpeedSet(stage->mdl5B0, 0.3f);
                fn_1_814(0x8BD);
            } else if (work->unk1C == 90) {
                camera->posGoal = lbl_1_data_DB0[3];
                camera->lookGoal = lbl_1_data_DE0[3];
                camera->modeOld = 0;
                camera->rate = 0.01f;
                camera->slerpRate = 0.01f;
                HuWinExOpen(work->winId);
                HuWinMesSet(work->winId, 0x410006);
                boss->unk52 = 15;
                boss->unk54 = 1;
            } else if (work->unk1C == 240) {
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
            }
            if (work->unk1C < 10) {
                t = Hu3DMotionMaxTimeGet(boss->mdl20);
                if (Hu3DMotionTimeGet(boss->mdl20) >= t) {
                    Hu3DMotionTimeSet(boss->mdl20, 20.0f);
                }
            } else if (work->unk1C < 90) {
                Hu3DMotionSpeedSet(boss->mdl20, 0.5f);
            } else if (work->unk1C < 120) {
                Hu3DMotionSpeedSet(boss->mdl20, 0.75f);
            } else {
                Hu3DMotionSpeedSet(boss->mdl20, 1.0f);
            }
            if (++work->unk1C >= 300) {
                fn_1_83C(lbl_1_data_E64);
                lbl_1_data_E64 = -1;
                fn_1_814(0x8C9);
                Hu3DModelAttrSet(stage->mdl5B0, 1);
                camera->rate = 0.05f;
                camera->slerpRate = 0.05f;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 11:
            if (++work->unk1C >= 60) {
                HuWinExOpen(work->winId);
                HuWinMesSet(work->winId, 0x410007);
                fn_1_814(0x8C8);
                boss->unk52 = 16;
                boss->unk54 = 1;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 12:
            if (HuWinStatGet(work->winId) == 0) {
                HuWinExClose(work->winId);
                HuWinHomeClear(work->winId);
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 13:
            work->unk1C++;
            if (work->unk1C >= 30) {
                Hu3DModelAttrSet(stage->mdl5B4, 1);
                boss->unk52 = 1;
                boss->unk54 = 0;
                player->unk4 = player->unk6 = 0;
                work->unk1C = 0;
                work->unk10++;
            }
            break;
        case 14:
            if (work->unk28AC >= 0) {
                fn_1_83C(work->unk28AC);
                work->unk28AC = -1;
            }
            sub = GwSystem.subGameNo;
            if (sub < 3) {
                GwSystem.subGameNo = 3;
            }
            if (WipeCheckEnd() == 0) {
                mecha->enable = 1;
                work->unk1C = 0;
                work->unk10 = 0;
                ret = 1;
                return ret;
            }
            break;
    }
    if (work->unk10 < 5) {
        mp = fn_1_1010C(boss);
        PSMTXCopy(mp, mtx);
        Hu3DMtxTransGet(mtx, &pos);
        lbl_1_data_E48 = pos;
        mtx[0][3] = 0.0f;
        mtx[1][3] = 0.0f;
        mtx[2][3] = 0.0f;
        dst = Hu3DData[hud->mdl8].mtx;
        PSMTXCopy(mtx, dst);
        lbl_1_bss_7990 = 0;
    } else if (work->unk10 >= 5 && work->unk10 < 6) {
        if (lbl_1_bss_7990 == 0) {
            lbl_1_data_E54.x = -5.0f;
            lbl_1_data_E54.y = 0.0f;
            lbl_1_data_E54.z = -15.0f;
            fn_1_814(0x8C1);
        } else if (lbl_1_bss_7990 < 120) {
            lbl_1_bss_7994 += 6.0f;
            lbl_1_data_E54.y -= 1.5f;
            PSVECAdd(&lbl_1_data_E48, &lbl_1_data_E54, &lbl_1_data_E48);
            if (lbl_1_data_E48.z > -2200.0f && lbl_1_data_E48.y < 55.0f) {
                lbl_1_data_E48.y = 55.0f;
                lbl_1_data_E54.y *= -1.0f;
                fn_1_814(0x8B9);
            }
        } else {
            Hu3DModelAttrSet(hud->mdl8, 1);
        }
        lbl_1_bss_7990++;
    }
    Hu3DModelPosSet(hud->mdl8, lbl_1_data_E48.x, lbl_1_data_E48.y, lbl_1_data_E48.z);
    Hu3DModelRotSet(hud->mdl8, lbl_1_bss_7994, lbl_1_bss_7994, 0.0f);
    lbl_1_bss_7998++;
    t = (float)lbl_1_bss_7998 / 60.0f;
    Hu3DMotionSpeedSet(back->mdl40, 0.25 + 2.0 * sin(3.141592653589793 * (90.0f + 90.0f * M562_CLAMP01(t)) / 180.0));
    if (work->unk10 >= 6) {
        if (player->pos.z < 500.0f) {
            player->unk9A = 27;
            player->unk9C = 1;
            player->unk90 = fn_1_36EC(0.0f, player->unk90, 0.9f);
            player->unkB0 = player->unk90;
            player->pos.z += 5.0f;
        } else {
            player->pos.z = 500.0f;
            player->unk9A = 28;
            player->unk9C = 0;
            player->unk94 = player->unk90 = 180.0f;
            player->unkB0 = player->unk90;
        }
    }
    return ret;
}

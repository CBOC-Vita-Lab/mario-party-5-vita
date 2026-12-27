#define _MATH_H
#include "REL/m552dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/wipe.h"
#include "game/mg/score.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "string.h"

// math.h is not included (its inline sqrtf emits weak rodata that shifts the labels).
double sin(double x);
double cos(double x);

// cube.c / com.c / stage.c
void fn_1_82BC(s32 arg0);
void fn_1_8644(s32 arg0, s32 arg1);
void fn_1_879C(s32 arg0, s32 arg1);
void fn_1_88EC(void);
s32 fn_1_8D4C(s8 arg0, s32 arg1, f32 arg2);
void fn_1_8F2C(s32 arg0, s32 arg1);
void fn_1_9238(s32 arg0);
void fn_1_BADC(void);

extern s32 lbl_1_data_410[]; // piece sizes: (w, h) pairs per shape

void fn_1_1C40(void);
void fn_1_1FF4(void);
void fn_1_2180(void);
void fn_1_26BC(void);
void fn_1_27B4(void);
void fn_1_2890(void);
void fn_1_2930(void);
void fn_1_2AA0(void);
void fn_1_2AC4(OMOBJ *obj);
void fn_1_2E48(void);
void fn_1_3374(s32 arg0);
void fn_1_385C(s32 arg0, s32 arg1);
s32 fn_1_3B98(s32 arg0);
s32 fn_1_41C0(s32 arg0);
void fn_1_4450(s32 arg0, s32 arg1);
void fn_1_4534(s32 arg0);
s32 fn_1_462C(s32 arg0, s32 arg1);
void fn_1_4C50(s32 arg0);
void fn_1_4DA4(s32 arg0);
s32 fn_1_4E94(s32 arg0);
s32 fn_1_57D4(s32 arg0);
s32 fn_1_5A34(s32 arg0);
void fn_1_5EBC(s32 arg0);
void fn_1_63A0(s32 arg0);
s32 fn_1_6650(s32 arg0);
s32 fn_1_6758(s32 arg0, s32 arg1);
void fn_1_6834(s32 arg0);
s32 fn_1_6920(void);
void fn_1_6B58(s32 arg0, s32 arg1, s32 arg2);
s32 fn_1_6DE0(void);
s32 fn_1_7134(s32 arg0);
s32 fn_1_7400(s32 arg0);
s32 fn_1_7574(s32 arg0);
void fn_1_7800(s32 arg0, s32 arg1);

#define MDL(i) (lbl_1_bss_4794.models[(i)])
#define MDLX(base, i) ((&lbl_1_bss_4794.models[(base)])[(i)])

// Digit texture-scroll offsets (u, v) per digit 0-9, then the blank digit and one unused pair.
f32 lbl_1_data_360[0x16] = {
    0.0f, 0.0f,
    0.0f, 0.25f,
    0.0f, 0.5f,
    0.0f, 0.75f,
    0.25f, 0.0f,
    0.25f, 0.25f,
    0.25f, 0.5f,
    0.25f, 0.75f,
    0.5f, 0.0f,
    0.5f, 0.25f,
    0.5f, 0.5f,
};
s32 lbl_1_data_3B8 = -1;
s32 lbl_1_data_3BC = -1;
// Score pulse state: [2] = grow/shrink phase, [3] = frame counter
s32 lbl_1_data_3C0[4] = { 0, 0, 0, 0 };
f32 lbl_1_data_3F4 = 5.0f;
f32 lbl_1_data_3F8[6] = { 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.0f };

s16 lbl_1_bss_4908;
MGTIMER *lbl_1_bss_490C;
s32 lbl_1_bss_4910;
MGSCORE *lbl_1_bss_4914;
s16 lbl_1_bss_4918;

void fn_1_1C40(void)
{
    s32 i;

    if (lbl_1_bss_4794.cnt[0] == 0) {
        switch (lbl_1_bss_0) {
            case 0:
                lbl_1_bss_4910 = GWMgRecordGet(8);
                break;
            case 1:
                lbl_1_bss_4910 = GWMgRecordGet(0xA);
                break;
            case 2:
                lbl_1_bss_4910 = GWMgRecordGet(0xB);
                break;
        }
        lbl_1_bss_4918 = MgScoreWinCreate(0x88, 0x28);
        MgScoreWinPosSet(lbl_1_bss_4918, 288.0f, 420.0f);
        MgScoreWinTPLvlSet(lbl_1_bss_4918, 0.7f);
        lbl_1_bss_4914 = MgScoreInit(0x960030);
        lbl_1_bss_4914->dispLeadZeroF = 1;
        MgScoreMaxDigitSet(lbl_1_bss_4914, 6);
        MgScoreValueSet(lbl_1_bss_4914, lbl_1_bss_4910);
        MgScoreColorSet(lbl_1_bss_4914, 0x42, 0xFF, 0x7A);
        MgScorePosSet(lbl_1_bss_4914, 259.0f, 420.0f);
        espDispOn(lbl_1_bss_33C0);
        espPosSet(lbl_1_bss_33C0, 239.0f, 420.0f);
    }
    for (i = 0; i < 2; i++) {
        MDL(i).pos.x += 9.0 * cos(3.141592653589793 * (f64)(i * 0x1E + 0x4B) / 180.0);
        MDL(i).pos.z -= 9.0 * sin(1.3089969389957472);
    }
    if (lbl_1_bss_4794.cnt[0] == 8) {
        omCameraViewMoveSimpleMulti(1, lbl_1_bss_14, 0x98);
        omCameraViewMoveSimpleMulti(2, lbl_1_bss_14, 0x98);
        omCameraViewMoveSimpleMulti(4, lbl_1_bss_14, 0x98);
    }
    lbl_1_bss_4794.cnt[0]++;
    if (lbl_1_bss_4794.cnt[0] >= 0x41) {
        lbl_1_bss_4794.flow[0]++;
        lbl_1_bss_4794.flow[0]++;
        lbl_1_bss_4794.cnt[0] = 0;
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreate(2, 0, 0x37);
    }
    if (lbl_1_bss_4794.cnt[0] == 0x1E) {
        lbl_1_data_3B8 = HuAudBGMPlay(0x3E);
    }
}

void fn_1_1FF4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (MDL(i).pos.z > -380.0f) {
            MDL(i).pos.x += 8.0 * cos(3.141592653589793 * (f64)(i * 0x1E + 0x4B) / 180.0);
            MDL(i).pos.z -= 8.0 * sin(1.3089969389957472);
        }
    }
    if (lbl_1_bss_4794.cnt[0]++ >= 0xA) {
        lbl_1_bss_4794.flow[0]++;
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreate(2, 0, 0x3C);
        lbl_1_bss_4794.cnt[0] = 0;
    }
}

void fn_1_2180(void)
{
    u8 i;

    for (i = 0; i < 2; i++) {
        if (MDL(i).pos.z > -400.0f) {
            MDL(i).pos.x += 9.0 * cos(3.141592653589793 * (f64)(i * 0x1E + 0x4B) / 180.0);
            MDL(i).pos.z -= 9.0 * sin(1.3089969389957472);
        }
    }
    if (WipeCheckEnd() == 0) {
        lbl_1_bss_4794.flow[0]++;
        for (i = 0; i < 8; i++) {
            Hu3DModelAttrSet(MDL(i).mdl, 1);
        }
        lbl_1_bss_4794.plr[0].mot = 0;
        lbl_1_bss_4794.plr[1].mot = 0;
        for (i = 0; i < 2; i++) {
            Hu3DModelAttrReset(MDLX(0x23, i).mdl, 1);
        }
        for (i = 0; i < 0xB; i++) {
            Hu3DModelAttrReset(MDL(i + 8).mdl, 1);
            if (i == 0 || i == 1) {
                Hu3DMotionSpeedSet(MDL(i + 8).mdl, 2.0f);
                Hu3DMotionTimeSet(MDL(i + 8).mdl, 0.0f);
                Hu3DModelAttrSet(MDL(i + 8).mdl, 0x40000001);
            }
            if (i == 8 || i == 9) {
                Hu3DMotionSpeedSet(MDL(i + 8).mdl, 1.0f);
                Hu3DMotionTimeSet(MDL(i + 8).mdl, 0.0f);
                Hu3DModelAttrSet(MDL(i + 8).mdl, 0x40000001);
            }
        }
        for (i = 0; i < 0xC; i++) {
            Hu3DModelAttrReset(MDLX(0x13, i).mdl, 1);
        }
        for (i = 0; i < 4; i++) {
            Hu3DModelAttrReset(MDLX(0x1F, i).mdl, 1);
            Hu3DMotionSpeedSet(MDLX(0x1F, i).mdl, 2.0f);
            Hu3DMotionTimeSet(MDLX(0x1F, i).mdl, 0.0f);
            Hu3DModelAttrSet(MDLX(0x1F, i).mdl, 0x40000001);
        }
        WipeColorSet(0xFF, 0xFF, 0xFF);
        WipeCreate(1, 0, 0x3C);
        omCameraViewMoveSimpleMulti(1, &lbl_1_bss_14[1], 1);
        omCameraViewMoveSimpleMulti(2, &lbl_1_bss_14[1], 1);
        omCameraViewMoveSimpleMulti(4, &lbl_1_bss_14[1], 1);
        lbl_1_bss_3700.p[0].score = -1;
        lbl_1_bss_3700.p[1].score = -1;
        fn_1_6920();
        Hu3DModelAttrSet(MDL(0x12).mdl, 0x40000001);
        Hu3DMotionSpeedSet(MDL(0x12).mdl, 2.16f);
        lbl_1_data_3BC = HuAudFXPlay(0x869);
    }
}

void fn_1_26BC(void)
{
    u8 sp8[1];

    if ((sp8[0] = WipeCheckEnd()) == 0) {
        lbl_1_bss_4794.flow[0] = 0;
        MgSeqModeNext();
        if (lbl_1_bss_0 != 0) {
            lbl_1_bss_490C = MgTimerCreate(3);
            if (lbl_1_bss_0 == 1) {
                MgTimerParamSet(lbl_1_bss_490C, 0x2A30, 0, 0);
            } else {
                MgTimerParamSet(lbl_1_bss_490C, 0x4650, 0, 0);
            }
            MgTimerPosSet(lbl_1_bss_490C, 294.0f, 64.0f);
            MgTimerModeOnSet(lbl_1_bss_490C, 0);
        }
    }
}

void fn_1_27B4(void)
{
    switch (lbl_1_bss_0) {
        case 0:
            lbl_1_bss_490C = MgTimerCreate(0);
            MgTimerParamSet(lbl_1_bss_490C, 0xE10, 0, 0);
            MgTimerPosSet(lbl_1_bss_490C, 288.0f, 64.0f);
            MgTimerModeOnSet(lbl_1_bss_490C, 1);
            break;
        case 1:
        case 2:
            MgTimerModeOnSet(lbl_1_bss_490C, 1);
            break;
    }
    lbl_1_bss_4794.flow[0]++;
    fn_1_88EC();
}

void fn_1_2890(void)
{
    s32 i;

    fn_1_BADC();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_4794.rec[i].dif != 0) {
            fn_1_9238(i);
        }
        fn_1_3374(i);
    }
    fn_1_88EC();
    if (MgTimerDoneCheck(lbl_1_bss_490C) != 0) {
        lbl_1_bss_4794.flow[0]++;
    }
    fn_1_6920();
    fn_1_6DE0();
}

void fn_1_2930(void)
{
    s32 r29;
    s32 r31;
    s32 cnt;

    cnt = 0;
    for (r31 = 0, r29 = 0; r31 < 2; r31++) {
        if ((&lbl_1_bss_4794.flow[0])[r31 + 2] == 4 || (&lbl_1_bss_4794.flow[0])[r31 + 2] == 5
            || (&lbl_1_bss_4794.flow[0])[r31 + 2] == 6) {
            if (fn_1_5A34(r31) != 0) {
                (&lbl_1_bss_4794.flow[0])[r31 + 2] = 0;
            }
        } else {
            cnt++;
        }
    }
    r31 = fn_1_6920();
    r29 = fn_1_6DE0();
    if (r31 != 0 && r29 == 0 && cnt == 2) {
        lbl_1_bss_4794.flow[0] = 0;
        MgSeqModeNext(&lbl_1_bss_4794);
        Hu3DMotionSpeedSet(MDL(0x12).mdl, 0.0f);
        HuAudSStreamFadeOut(lbl_1_data_3B8, 0x3E8);
        HuAudFXFadeOut(lbl_1_data_3BC, 0x14);
        return;
    }
    fn_1_88EC();
}

void fn_1_2AA0(void)
{
    lbl_1_bss_4794.flow[0] = 0;
    lbl_1_bss_4794.flow[1] = 0;
}

void fn_1_2AC4(OMOBJ *obj)
{
    if (lbl_1_data_3C0[2] == 0) {
        lbl_1_data_3C0[3]++;
        MgScoreDigitScaleSet(lbl_1_bss_4914, 1.0f + 0.02f * lbl_1_data_3C0[3], 1.0f + 0.02f * lbl_1_data_3C0[3]);
        espScaleSet(lbl_1_bss_33C0, 1.0f + 0.02f * lbl_1_data_3C0[3], 1.0f + 0.02f * lbl_1_data_3C0[3]);
        if (lbl_1_data_3C0[3] == 0xA) {
            lbl_1_data_3C0[2] = 1;
            lbl_1_data_3C0[3] = 0;
        }
    } else {
        lbl_1_data_3C0[3]++;
        MgScoreDigitScaleSet(lbl_1_bss_4914, 1.2f - 0.04f * lbl_1_data_3C0[3], 1.2f - 0.04f * lbl_1_data_3C0[3]);
        espScaleSet(lbl_1_bss_33C0, 1.2f - 0.04f * lbl_1_data_3C0[3], 1.2f - 0.04f * lbl_1_data_3C0[3]);
        if (lbl_1_data_3C0[3] == 5) {
            lbl_1_data_3C0[2] = 0;
            lbl_1_data_3C0[3] = 0;
        }
    }
}

void fn_1_2E48(void)
{
    s32 winner;
    s32 chr;

    switch (lbl_1_bss_4794.flow[1]) {
        case 0:
            espDispOn(lbl_1_bss_33C0);
            espTPLvlSet(lbl_1_bss_33C0, 1.0f);
            lbl_1_bss_4794.cnt[0] = 0;
            if (lbl_1_bss_3700.p[0].score == lbl_1_bss_3700.p[1].score) {
                lbl_1_bss_4908 = GameMesCreate(2, 2);
                HuAudJinglePlay(0x7B);
                CharFXPlayPan(lbl_1_bss_4794.rec[0].chr, 0x200, 0x30);
                CharFXPlayPan(lbl_1_bss_4794.rec[1].chr, 0x200, 0x50);
                fn_1_7800(0, 2);
                fn_1_7800(1, 2);
            } else {
                winner = 0;
                if (lbl_1_bss_3700.p[0].score < lbl_1_bss_3700.p[1].score) {
                    winner = 1;
                }
                chr = lbl_1_bss_4794.rec[winner].player;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[chr].mgCoinBonus = 0xA;
                }
                if (lbl_1_bss_3700.p[winner].score > lbl_1_bss_4910 && lbl_1_bss_4794.rec[winner].dif == 0) {
                    lbl_1_bss_4908 = GameMesCreate(0xE, lbl_1_bss_3700.p[winner].score);
                    switch (lbl_1_bss_0) {
                        case 0:
                            GWMgRecordSet(8, lbl_1_bss_3700.p[winner].score);
                            break;
                        case 1:
                            GWMgRecordSet(0xA, lbl_1_bss_3700.p[winner].score);
                            break;
                        case 2:
                            GWMgRecordSet(0xB, lbl_1_bss_3700.p[winner].score);
                            break;
                    }
                    MgScoreValueSet(lbl_1_bss_4914, lbl_1_bss_3700.p[winner].score);
                    lbl_1_bss_4794.flow[1]++;
                    lbl_1_bss_4794.flow[2] = winner;
                    omAddObjEx(lbl_1_bss_4794.objMan, 0x7FDA, 0, 0, -1, fn_1_2AC4);
                    if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                        HuAudJinglePlay(0x86);
                    } else {
                        lbl_1_bss_4794.cnt[0] = 0x96;
                    }
                } else {
                    lbl_1_bss_4908 = GameMesCreate(4, 3, lbl_1_bss_4794.rec[winner].chr, -1, -1, -1);
                    HuAudJinglePlay(0x79);
                    CharFXPlayPan(lbl_1_bss_4794.rec[winner].chr, 0x1FA, (s16)((winner << 5) + 0x30));
                }
                fn_1_7800(winner, 1);
                fn_1_7800(winner ^ 1, 2);
            }
            lbl_1_bss_4794.flow[1]++;
            return;
        case 1:
            lbl_1_bss_4794.cnt[0]++;
            if (GameMesStatGet(lbl_1_bss_4908) == 0 && lbl_1_bss_4794.cnt[0] >= 0xD0) {
                GameMesKill(lbl_1_bss_4908);
                MgSeqModeNext(&lbl_1_bss_4794);
                return;
            }
            return;
        case 2:
            lbl_1_bss_4794.cnt[0]++;
            if (GameMesStatGet(lbl_1_bss_4908) == 0 && lbl_1_bss_4794.cnt[0] >= 0x96) {
                GameMesKill(lbl_1_bss_4908);
                lbl_1_bss_4908 = GameMesCreate(4, 3, lbl_1_bss_4794.rec[lbl_1_bss_4794.flow[2]].chr, -1, -1, -1);
                lbl_1_bss_4794.flow[1]--;
                lbl_1_bss_4794.cnt[0] = 0;
                HuAudJinglePlay(0x79);
                CharFXPlayPan(lbl_1_bss_4794.rec[lbl_1_bss_4794.flow[2]].chr, 0x1FA, (s16)((lbl_1_bss_4794.flow[2] << 5) + 0x30));
            }
            break;
    }
}

#define PLY(i) (lbl_1_bss_3700.p[(i)])
#define WK lbl_1_bss_4794

void fn_1_3374(s32 arg0)
{
    M552Ply *p = &PLY(arg0);

    if (WK.cnt[arg0 + 2] != 0) {
        fn_1_4534(arg0);
    }
    switch (WK.flow[arg0 + 2]) {
        case 0:
            fn_1_385C(arg0, 0);
            if (fn_1_3B98(arg0) != 0) {
                WK.flow[arg0 + 2] = 1;
            }
            p->unk244 = 0;
            p->unk248 = 0;
            break;
        case 1:
            fn_1_385C(arg0, 1);
            if (fn_1_41C0(arg0) != 0) {
                WK.flow[arg0 + 2] = 2;
            }
            break;
        case 2:
            PLY(arg0).timer++;
            fn_1_385C(arg0, 2);
            if (fn_1_4E94(arg0) != 0 && WK.cnt[arg0 + 2] == 0) {
                WK.flow[arg0 + 2] = 3;
            }
            if (WK.cnt[arg0 + 2] == 0) {
                if (fn_1_7134(arg0) != 0) {
                    WK.flow[arg0 + 2] = 7;
                }
            } else {
                fn_1_4DA4(arg0);
            }
            if (WK.flow[arg0 + 2] == 2) {
                fn_1_4C50(arg0);
                if ((WK.rec[arg0].btnDown & 0x100) != 0) {
                    if (arg0 != 0) {
                        HuAudFXPlay(0x86F);
                    } else {
                        HuAudFXPlay(0x86E);
                    }
                }
            } else {
                fn_1_8644(arg0, 1);
            }
            break;
        case 3:
            if (fn_1_57D4(arg0) != 0) {
                if (fn_1_6650(arg0) != 0) {
                    WK.flow[arg0 + 2] = 4;
                } else {
                    WK.flow[arg0 + 2] = 0;
                }
            }
            break;
        case 4:
            fn_1_385C(arg0, 0);
            if (fn_1_5A34(arg0) != 0) {
                WK.flow[arg0 + 2] = 0;
            }
            if (fn_1_3B98(arg0) != 0) {
                if (WK.flow[arg0 + 2] == 0) {
                    WK.flow[arg0 + 2] = 1;
                } else {
                    WK.flow[arg0 + 2] = 5;
                }
            }
            break;
        case 5:
            fn_1_385C(arg0, 1);
            if (fn_1_5A34(arg0) != 0) {
                WK.flow[arg0 + 2] = 1;
            }
            if (fn_1_41C0(arg0) != 0) {
                if (WK.flow[arg0 + 2] == 1) {
                    WK.flow[arg0 + 2] = 2;
                } else {
                    WK.flow[arg0 + 2] = 6;
                }
            }
            break;
        case 6:
            PLY(arg0).timer++;
            fn_1_385C(arg0, 2);
            if (fn_1_5A34(arg0) != 0) {
                WK.flow[arg0 + 2] = 2;
            }
            break;
        case 7:
            if (fn_1_7400(arg0) != 0) {
                WK.flow[arg0 + 2] = 8;
            }
            break;
        case 8:
            fn_1_385C(arg0, 0);
            if (fn_1_7574(arg0) != 0) {
                WK.flow[arg0 + 2] = 0;
            }
            break;
    }
    fn_1_6834(arg0);
}

void fn_1_385C(s32 arg0, s32 arg1)
{
    f32 spd[5] = { 11.5f, 10.5f, 11.5f, 12.8f, 13.5f };
    M552Ply *p = &PLY(arg0);

    if (WK.rec[arg0].stkX > 0) {
        p->pos.x += spd[WK.rec[arg0].dif];
    }
    if (WK.rec[arg0].stkX < 0) {
        p->pos.x -= spd[WK.rec[arg0].dif];
    }
    if (WK.rec[arg0].stkY > 0) {
        p->pos.y += spd[WK.rec[arg0].dif];
    }
    if (WK.rec[arg0].stkY < 0) {
        p->pos.y -= spd[WK.rec[arg0].dif];
    }
    if (p->pos.y > 300.0f) {
        p->pos.y = 300.0f;
    }
    if (p->pos.y < -525.0f) {
        p->pos.y = -525.0f;
    }
    if (arg0 != 0) {
        if (p->pos.x > 750.0f) {
            p->pos.x = 750.0f;
        }
        if (p->pos.x < -150.0f) {
            p->pos.x = -150.0f;
        }
    } else {
        if (p->pos.x > 150.0f) {
            p->pos.x = 150.0f;
        }
        if (p->pos.x < -750.0f) {
            p->pos.x = -750.0f;
        }
    }
    if (arg1 == 2) {
        p->cx = p->pos.x;
        p->cy = p->pos.y;
    }
    if (arg1 != 0) {
        if ((WK.rec[arg0].btnDown & 0x40) != 0 && p->held != 0) {
            fn_1_4450(arg0, 0);
        }
        if ((WK.rec[arg0].btnDown & 0x20) != 0 && p->held != 0) {
            fn_1_4450(arg0, 1);
        }
    }
}

s32 fn_1_3B98(s32 arg0)
{
    f32 time;
    f32 ad;
    f32 hi;
    f32 lo;
    s32 i;
    s32 k;
    s32 a;
    s32 b;
    M552Eff *eff;

    time = -1.0f;
    if ((WK.rec[arg0].btnDown & 0x100) != 0) {
        for (i = 0; i < 0x14; i++) {
            if (lbl_1_bss_3700.cube[i].on != 0) {
                if (lbl_1_bss_3700.cube[i].ang == 0.0f || lbl_1_bss_3700.cube[i].ang == 180.0f) {
                    a = lbl_1_data_410[lbl_1_bss_3700.cube[i].type * 2];
                    b = lbl_1_data_410[lbl_1_bss_3700.cube[i].type * 2 + 1];
                } else {
                    a = lbl_1_data_410[lbl_1_bss_3700.cube[i].type * 2 + 1];
                    b = lbl_1_data_410[lbl_1_bss_3700.cube[i].type * 2];
                }
                hi = 15.0f + (lbl_1_bss_3700.cube[i].x + 100.0f * (f32)a * 0.5f);
                lo = (lbl_1_bss_3700.cube[i].x - 100.0f * (f32)a * 0.5f) - 15.0f;
                if (arg0 == 0) {
                    hi += 40.0f;
                } else {
                    lo -= 40.0f;
                }
                if (!(PLY(arg0).pos.x > hi) && !(PLY(arg0).pos.x < lo)) {
                    ad = (lbl_1_bss_3700.cube[i].y - PLY(arg0).pos.y) >= 0.0f
                        ? (lbl_1_bss_3700.cube[i].y - PLY(arg0).pos.y)
                        : -(lbl_1_bss_3700.cube[i].y - PLY(arg0).pos.y);
                    if (!(ad > (f32)(b * 100 / 2 + 25))) {
                        WK.mv[arg0].dx = lbl_1_bss_3700.cube[i].x - PLY(arg0).pos.x;
                        WK.mv[arg0].dy = lbl_1_bss_3700.cube[i].y - PLY(arg0).pos.y;
                        memcpy(&PLY(arg0).held, &lbl_1_bss_3700.cube[i].on, 0x98);
                        for (k = 0; k < 0x19; k++) {
                            if (PLY(arg0).grid[k] != 0) {
                                if (time < 0.0f) {
                                    time = Hu3DMotionTimeGet(lbl_1_bss_3700.cube[i].mdl[k].idx);
                                }
                                PLY(arg0).mdl[k].idx = fn_1_8D4C(PLY(arg0).grid[k], 1, time);
#ifdef TARGET_PC
                                // ORIGINAL BUG: -1 (no free effect slot) is later used as an index into lbl_1_bss_1340
                                if (PLY(arg0).mdl[k].idx < 0) {
                                    PLY(arg0).mdl[k].idx = 0;
                                }
#endif
                            }
                        }
                        fn_1_8F2C(arg0, 1);
                        for (k = 0; k < 0x19; k++) {
                            if (PLY(arg0).grid[k] != 0) {
                                eff = &lbl_1_bss_1340[PLY(arg0).mdl[k].idx];
                                Hu3DModelPosSetV(eff->mdl, &eff->pos);
                            }
                        }
                        fn_1_879C(i, 0);
                        fn_1_82BC(arg0);
                        WK.cnt[arg0] = 8;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 fn_1_41C0(s32 arg0)
{
    WK.cnt[arg0]--;
    PLY(arg0).cx = PLY(arg0).pos.x + WK.mv[arg0].dx * (f32)WK.cnt[arg0] * 0.125f;
    PLY(arg0).cy = PLY(arg0).pos.y + WK.mv[arg0].dy * (f32)WK.cnt[arg0] * 0.125f;
    if (arg0 == 0) {
        PLY(arg0).cz += 15.0f;
    } else {
        PLY(arg0).cz += 14.65;
    }
    Hu3DMotionTimeSet(MDLX(12, arg0).mdl, (f32)((5 - WK.cnt[arg0]) * 10));
    if (WK.cnt[arg0] == 0) {
        PLY(arg0).timer = 0;
        return 1;
    }
    if (WK.cnt[arg0] == 7) {
        if (arg0 != 0) {
            HuAudFXPlay(0x86B);
        } else {
            HuAudFXPlay(0x86A);
        }
    }
    return 0;
}

void fn_1_4450(s32 arg0, s32 arg1)
{
    s32 sp8;

    sp8 = arg1;
    if (WK.cnt[arg0 + 2] == 0) {
        WK.cnt[arg0 + 2] = 0xF;
        WK.mv[arg0].rotStep = (0x5A - sp8 * 0xB4) / 15;
        if (arg0 != 0) {
            HuAudFXPlay(0x877);
            return;
        }
        HuAudFXPlay(0x876);
    }
}

void fn_1_4534(s32 arg0)
{
    PLY(arg0).ang += WK.mv[arg0].rotStep;
    WK.cnt[arg0 + 2]--;
    if (PLY(arg0).ang >= 360.0f) {
        PLY(arg0).ang -= 360.0f;
    }
    if (PLY(arg0).ang < 0.0f) {
        PLY(arg0).ang += 360.0f;
    }
}

s32 fn_1_462C(s32 arg0, s32 arg1)
{
    f32 fx;
    s32 i;
    s32 j;

    if (arg1 == 0) {
        if (PLY(arg0).pos.x < -800.0f + 1100.0f * (f32)arg0) {
            return -1;
        }
        if (PLY(arg0).pos.x > -300.0f + 1100.0f * (f32)arg0) {
            return -1;
        }
        if (PLY(arg0).pos.y < -400.0f) {
            return -1;
        }
        if (PLY(arg0).pos.y > 300.0f) {
            return -1;
        }
        fx = -700.0f + 1100.0f * (f32)arg0;
        for (i = 0; i < 4; i++, fx += 100.0f) {
            if (PLY(arg0).pos.x < fx) {
                break;
            }
        }
        fx = 200.0f;
        for (j = 0; j < 6; j++, fx -= 100.0f) {
            if (PLY(arg0).pos.y > fx) {
                break;
            }
        }
    } else {
        if (PLY(arg0).pos.x < -780.0f + 1100.0f * (f32)arg0) {
            return -1;
        }
        if (PLY(arg0).pos.x > -320.0f + 1100.0f * (f32)arg0) {
            return -1;
        }
        if (PLY(arg0).pos.y < -390.0f) {
            return -1;
        }
        if (PLY(arg0).pos.y > 290.0f) {
            return -1;
        }
        fx = -650.0f + 1100.0f * (f32)arg0;
        for (i = 0; i < 3; i++, fx += 100.0f) {
            if (PLY(arg0).pos.x < fx) {
                break;
            }
        }
        fx = 150.0f;
        for (j = 0; j < 5; j++, fx -= 100.0f) {
            if (PLY(arg0).pos.y > fx) {
                break;
            }
        }
        return i + j * 4;
    }
    return i + j * 5;
}

// Start cell of a piece span: arg0 = axis (0 = x, 1 = y), arg1 = cell index, arg2 = span length. -1 if outside.
static s32 fn_1_4A78(s32 arg0, s32 arg1, s32 arg2)
{
    s32 res = -1;
    s32 lim[2] = { 4, 6 };
    s32 lo;
    s32 hi;

    if (arg2 % 2 != 0) {
        if (arg0 != 0) {
            lo = arg1 / 5 - arg2 / 2;
            hi = arg1 / 5 + arg2 / 2;
        } else {
            lo = arg1 % 5 - arg2 / 2;
            hi = arg1 % 5 + arg2 / 2;
        }
    } else {
        if (arg1 < 0) {
            return res;
        }
        if (arg0 != 0) {
            lo = arg1 / 4 - arg2 / 2 + 1;
            hi = arg1 / 4 + arg2 / 2;
        } else {
            lo = arg1 % 4 - arg2 / 2 + 1;
            hi = arg1 % 4 + arg2 / 2;
        }
    }
    if (lo >= 0 && lim[arg0] >= hi) {
        res = lo;
    }
    return res;
}

void fn_1_4C50(s32 arg0)
{
    s32 st;
    s32 k;
    M552Ply *p = &PLY(arg0);

    if (p->unk244 != p->unk248) {
        p->unk248 = p->unk244;
        p->unk24C = 3;
        if (p->unk244 == 1) {
            fn_1_8644(arg0, 0);
            st = 3;
        } else {
            fn_1_8644(arg0, 1);
            st = 1;
        }
        for (k = 0; k < 0x19; k++) {
            if (PLY(arg0).grid[k] != 0) {
                lbl_1_bss_1340[PLY(arg0).mdl[k].idx].state = st;
            }
        }
        return;
    }
    if (p->unk244 == 1) {
        p->unk24C++;
        if (p->unk24C >= 6) {
            p->unk24C = 0;
            p->unk250 ^= 1;
            fn_1_8644(arg0, p->unk250);
        }
    }
}

void fn_1_4DA4(s32 arg0)
{
    s32 sp8;
    M552Ply *p;

    sp8 = 0;
    p = &PLY(arg0);
    if (p->pos.x < (f32)(arg0 * 0x4B0 - 0x320) || p->pos.x > (f32)(arg0 * 0x4B0 - 0x190)) {
        return;
    }
    if (p->pos.y < -625.0f || p->pos.y > -425.0f) {
        return;
    }
    PLY(arg0).unk244 = 1;
}

// VARS OK: the original spills sy (and one more local) to the stack while we keep it in r18, so the commutative adds
// in the board[] index differ in operand order only; same variables, same expression tree.
s32 fn_1_4E94(s32 arg0)
{
    s32 ret = 0;
    s32 cell[2];
    s32 w;
    s32 h;
    s32 sx;
    s32 sy;
    s32 i;
    s32 j;
    s32 cx;
    s32 cy;

    PLY(arg0).unk244 = 0;
    cell[0] = fn_1_462C(arg0, 0);
    if (cell[0] < 0) {
        return ret;
    }
    cell[1] = fn_1_462C(arg0, 1);
    if (PLY(arg0).ang == 0.0f || PLY(arg0).ang == 180.0f) {
        w = lbl_1_data_410[PLY(arg0).type * 2];
        h = lbl_1_data_410[PLY(arg0).type * 2 + 1];
    } else {
        w = lbl_1_data_410[PLY(arg0).type * 2 + 1];
        h = lbl_1_data_410[PLY(arg0).type * 2];
    }
    if (w % 2 != 0) {
        sx = fn_1_4A78(0, cell[0], w);
        if (sx == -1) {
            return ret;
        }
    } else {
        sx = fn_1_4A78(0, cell[1], w);
        if (sx == -1) {
            return ret;
        }
    }
    if (h % 2 != 0) {
        sy = fn_1_4A78(1, cell[0], h);
        if (sy == -1) {
            return ret;
        }
    } else {
        sy = fn_1_4A78(1, cell[1], h);
        if (sy == -1) {
            return ret;
        }
    }
    for (j = 0; j < h; j++) {
        for (i = 0; i < w; i++) {
            if (PLY(arg0).board[sx + (i + (sy + j) * 5)] != 0) {
                return ret;
            }
        }
    }
    cx = sx + w / 2;
    cy = sy + h / 2;
    if (w % 2 != 0) {
        WK.mv[arg0].dx = (f32)(arg0 * 0x44C + cx * 0x64 - 0x2EE) - PLY(arg0).pos.x;
    } else {
        WK.mv[arg0].dx = (f32)(arg0 * 0x44C + cx * 0x64 - 0x320) - PLY(arg0).pos.x;
    }
    if (h % 2 != 0) {
        WK.mv[arg0].dy = (f32)(0xFA - cy * 0x64) - PLY(arg0).pos.y;
    } else {
        WK.mv[arg0].dy = (f32)(0x12C - cy * 0x64) - PLY(arg0).pos.y;
    }
    WK.cnt[arg0] = 5;
    PLY(arg0).cellX = cell[0];
    PLY(arg0).cellY = cell[1];
    ret = 1;
    PLY(arg0).unk244 = 1;
    if ((WK.rec[arg0].btnDown & 0x100) == 0) {
        ret = 0;
    }
    return ret;
}

s32 fn_1_57D4(s32 arg0)
{
    s32 r29;
    M552Ply *p = &PLY(arg0);

    p->pos.x += WK.mv[arg0].dx / 5.0f;
    p->pos.y += WK.mv[arg0].dy / 5.0f;
    p->cx = p->pos.x;
    p->cy = p->pos.y;
    if (arg0 == 0) {
        p->cz -= 24.0f;
    } else {
        p->cz -= 23.65f;
    }
    WK.cnt[arg0]--;
    Hu3DMotionTimeSet(MDLX(12, arg0).mdl, (f32)((5 - WK.cnt[arg0]) * 10 + 0x32));
    if (WK.cnt[arg0] == 0) {
        fn_1_879C(arg0, 1);
        Hu3DMotionTimeSet(MDLX(12, arg0).mdl, 0.0f);
        r29 = p->timer * 0x19 / 60;
        if (r29 > 0x64) {
            r29 = 0x64;
        }
        p->target += 0x64 - r29;
        fn_1_5EBC(arg0);
        memset(&p->held, 0, 0x98);
        return 1;
    }
    if (WK.cnt[arg0] == 4) {
        if (arg0 != 0) {
            HuAudFXPlay(0x86D);
        } else {
            HuAudFXPlay(0x86C);
        }
    }
    return 0;
}

s32 fn_1_5A34(s32 arg0)
{
    s32 r;
    M552Eff *eff;
    M552Ply *p = &PLY(arg0);

    switch (p->step) {
        case 0:
            p->step++;
            p->timer = 0;
            p->idx = 0;
            break;
        case 1:
            r = arg0 + (p->board[p->idx] - 1) * 2;
            lbl_1_bss_710[p->idx + arg0 * 0x23].state = 1;
            lbl_1_bss_710[p->idx + arg0 * 0x23].mdl = Hu3DModelLink(lbl_1_bss_1200[r].mdl);
            Hu3DModelAttrSet(lbl_1_bss_710[p->idx + arg0 * 0x23].mdl, 1);
            Hu3DModelCameraSet(lbl_1_bss_710[p->idx + arg0 * 0x23].mdl, 1);
            lbl_1_bss_710[p->idx + arg0 * 0x23].pos.x = lbl_1_bss_1340[p->bmdl[p->idx]].pos.x;
            lbl_1_bss_710[p->idx + arg0 * 0x23].pos.y = lbl_1_bss_1340[p->bmdl[p->idx]].pos.y;
            lbl_1_bss_710[p->idx + arg0 * 0x23].pos.z = lbl_1_bss_1340[p->bmdl[p->idx]].pos.z;
            p->idx++;
            if (p->idx == 0x23) {
                p->step++;
                p->timer = 0x14;
                p->idx = 0;
                fn_1_7800(arg0, 1);
                CharFXPlayPan(WK.rec[arg0].chr, 0x1F8, (s16)((arg0 << 5) + 0x30));
            }
            break;
        case 2:
            if (p->timer++ > 0x14) {
                p->step++;
            }
            break;
        case 3:
            if (arg0 != 0) {
                HuAudFXPlay(0x875);
            } else {
                HuAudFXPlay(0x874);
            }
            for (r = 0; r < 0x23; r++) {
                if (p->board[r] == p->idx + 1) {
                    eff = &lbl_1_bss_1340[p->bmdl[r]];
                    eff->state = 0;
                    Hu3DModelAttrSet(eff->mdl, 1);
                    eff->unk8 = 0;
                    eff->cnt = 0;
                    p->board[r] = 0;
                    Hu3DModelAttrReset(lbl_1_bss_710[r + arg0 * 0x23].mdl, 1);
                    lbl_1_bss_710[r + arg0 * 0x23].state = 2;
                    lbl_1_bss_710[r + arg0 * 0x23].cnt = 0;
                }
            }
            r = fn_1_6758(arg0, p->idx);
            fn_1_6B58(arg0, p->idx, r);
            p->target += r;
            if (r != 0) {
                omVibrate(WK.rec[arg0].player, 0xF, 0xC, 0);
            }
            p->idx++;
            if (p->idx > 3) {
                p->step = 0;
                p->timer = 0;
                p->idx = 0;
                fn_1_7800(arg0, 0);
                return 1;
            }
            if (r != 0) {
                p->timer = 0;
            } else {
                p->timer = 0x14;
            }
            p->step--;
            break;
    }
    return 0;
}

void fn_1_5EBC(s32 arg0)
{
    s32 cell0;
    s32 cell1;
    f32 time;
    s32 i;
    s32 j;
    s32 ox;
    s32 oy;
    s32 w;
    s32 h;
    M552Eff *eff;
    M552Ply *p;

    time = -1.0f;
    p = &PLY(arg0);
    if (p->ang != 0.0f) {
        fn_1_63A0(arg0);
    }
    cell0 = p->cellX;
    cell1 = p->cellY;
    if (p->ang == 0.0f || p->ang == 180.0f) {
        w = lbl_1_data_410[p->type * 2];
        h = lbl_1_data_410[p->type * 2 + 1];
    } else {
        w = lbl_1_data_410[p->type * 2 + 1];
        h = lbl_1_data_410[p->type * 2];
    }
    if (w % 2 != 0) {
        ox = cell0 % 5 - 2;
    } else {
        ox = cell1 % 4 - 2;
    }
    if (h % 2 != 0) {
        oy = cell0 / 5 - 2;
    } else {
        oy = cell1 / 4 - 1;
    }
    for (j = 0; j < 5; j++) {
        if (j + oy >= 0) {
            for (i = 0; i < 5; i++) {
                if (i + ox >= 0 && p->grid[i + j * 5] != 0) {
                    if (time < 0.0f) {
                        time = Hu3DMotionTimeGet(p->mdl[i + j * 5].idx);
                    }
                    p->board[i + ox + (j + oy) * 5] = p->grid[i + j * 5];
                    p->bmdl[i + ox + (j + oy) * 5] = fn_1_8D4C(p->grid[i + j * 5], 0, time);
#ifdef TARGET_PC
                    // ORIGINAL BUG: -1 (no free effect slot) is used as an index into lbl_1_bss_1340
                    if (p->bmdl[i + ox + (j + oy) * 5] < 0) {
                        p->bmdl[i + ox + (j + oy) * 5] = 0;
                    }
#endif
                    eff = &lbl_1_bss_1340[p->bmdl[i + ox + (j + oy) * 5]];
                    Hu3DModelPosSet(eff->mdl, 50.0f + (1100.0f * (f32)arg0 + 100.0f * (f32)(i + ox) - 800.0f),
                        250.0f - 100.0f * (f32)(j + oy), 0.0f);
                    eff->pos.x = 50.0f + (1100.0f * (f32)arg0 + 100.0f * (f32)(i + ox) - 800.0f);
                    eff->pos.y = 250.0f - 100.0f * (f32)(j + oy);
                    eff->pos.z = 0.0f;
                }
            }
        }
    }
}

// Rotates the held piece's 5x5 grid into its final orientation and re-centres it.
void fn_1_63A0(s32 arg0)
{
    s8 tmp[25];
    s32 idx;
    s32 minx;
    s32 miny;
    s32 maxx;
    s32 maxy;
    s32 i;
    s32 j;

#ifdef TARGET_PC
    idx = 0; // ORIGINAL BUG: idx is uninitialised when ang is not 90/180/270
#endif
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 5; i++) {
            if (PLY(arg0).ang == 90.0f) {
                idx = (5 - (j + 1)) + i * 5;
            }
            if (PLY(arg0).ang == 270.0f) {
                idx = j + (0x14 - i * 5);
            }
            if (PLY(arg0).ang == 180.0f) {
                idx = 0x18 - (i + j * 5);
            }
            tmp[i + j * 5] = PLY(arg0).grid[idx];
        }
    }
    minx = miny = -1;
    maxx = maxy = 0;
    for (j = 0; j < 5; j++) {
        for (i = 0; i < 5; i++) {
            if (tmp[i + j * 5] > 0) {
                if (minx == -1) {
                    minx = i;
                }
                if (miny == -1) {
                    miny = j;
                }
                if (maxx < i) {
                    maxx = i;
                }
                if (maxy < j) {
                    maxy = j;
                }
            }
        }
    }
    if (2 - minx > maxx - 2) {
        for (j = 0; j < 5; j++) {
            for (i = 0; i < 4; i++) {
                tmp[j * 5 + 4 - i] = tmp[j * 5 + 3 - i];
            }
            tmp[j * 5] = 0;
        }
    }
    if (2 - miny < maxy - 2) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 5; i++) {
                tmp[i + j * 5] = tmp[i + (j + 1) * 5];
            }
        }
        for (i = 0; i < 5; i++) {
            tmp[20 + i] = 0;
        }
    }
    memcpy(PLY(arg0).grid, tmp, 0x19);
}

s32 fn_1_6650(s32 arg0)
{
    s32 total;
    s32 i;
    s32 j;

    total = 0;
    for (i = 0; i < 4; i++) {
        PLY(arg0).cnt[i] = 0;
    }
    for (j = 0; j < 7; j++) {
        for (i = 0; i < 5; i++) {
            if (PLY(arg0).board[i + j * 5] != 0) {
                PLY(arg0).cnt[PLY(arg0).board[i + j * 5] - 1]++;
                total++;
            }
        }
    }
    if (total == 0x23) {
        return 1;
    }
    return 0;
}

s32 fn_1_6758(s32 arg0, s32 arg1)
{
    s32 r;
    s32 k;
    s8 mx;
    M552Ply *p;

    mx = 0;
    p = &PLY(arg0);
    for (k = 0; k < 4; k++) {
        if (p->cnt[k] > mx) {
            mx = p->cnt[k];
        }
    }
    if (mx == p->cnt[arg1]) {
        r = p->cnt[arg1] * 0x64 + p->cnt[arg1] * 0x2710 / 35;
    } else {
        r = p->cnt[arg1] * 0x64;
    }
    return r;
}

void fn_1_6834(s32 arg0)
{
    s32 k;
    M552Ply *p;
    M552Model *m;

    p = &PLY(arg0);
    m = &MDLX(12, arg0);
    for (k = 0; k < 3; k++) {
        m->pos.x = p->pos.x;
        m->pos.y = p->pos.y;
        if (arg0 == 0) {
            m->pos.z = p->pos.z + lbl_1_data_3F4;
        } else {
            m->pos.z = p->pos.z - lbl_1_data_3F4;
        }
        m += 2;
    }
    if (p->held != 0) {
        fn_1_8F2C(arg0, 1);
    }
}

s32 fn_1_6920(void)
{
    s32 digits[6];
    s32 done;
    s32 i;
    s32 j;
    s32 div;
    s32 nz;
    M552Ply *p;

    done = 0;
    for (i = 0; i < 2; i++) {
        p = &PLY(i);
        if (p->score < p->target) {
            if (p->score < p->target - 0x64) {
                if (p->score < p->target - 0x3E8) {
                    p->score += 0x14D;
                } else {
                    p->score += 0x21;
                }
            } else {
                p->score += 3;
            }
            if (p->score > p->target) {
                p->score = p->target;
            }
            j = 0;
            div = 100000;
            for (; j < 6; j++) {
                digits[j] = p->score % (div * 10) / div;
                div = div / 10;
            }
            j = 0;
            nz = 0;
            for (; j < 6; j++) {
                nz += digits[j];
                if (nz != 0 || j == 5) {
                    Hu3DTexScrollPosSet(lbl_1_bss_36E2[i][5 - j], lbl_1_data_360[digits[j] * 2],
                        lbl_1_data_360[digits[j] * 2 + 1], 0.0f);
                } else {
                    Hu3DTexScrollPosSet(lbl_1_bss_36E2[i][5 - j], lbl_1_data_360[0x14], lbl_1_data_360[0x15], 0.0f);
                }
            }
        } else {
            done++;
        }
    }
    return done;
}

void fn_1_6B58(s32 arg0, s32 arg1, s32 arg2)
{
    s32 digits[5];
    s32 j;
    s32 div;
    s32 nz;
    M552Pop *q;

    q = &PLY(arg0).pop[arg1];
    if (q->active == 0 || arg2 != 0) {
        q->active = 1;
        q->val = arg2;
        q->unk14 = 0;
        q->t = 0;
        q->phase = 0;
        q->x = (f32)(arg1 % 2 * 0x28 + arg0 * 0x140 + 0x28);
        q->y = (f32)(arg1 * 0x30 + 0xE4);
        j = 0;
        div = 0x2710;
        for (; j < 5; j++) {
            digits[j] = q->val % (div * 10) / div;
            div = div / 10;
        }
        j = 0;
        nz = 0;
        for (; j < 5; j++) {
            nz += digits[j];
            if (nz != 0) {
                q->spr[j] = arg1 * 0x32 + (j * 0xA + digits[j]);
                espPosSet(lbl_1_bss_33C2[arg0][q->spr[j]], q->x + (f32)(j << 5), q->y);
                espDispOn(lbl_1_bss_33C2[arg0][q->spr[j]]);
                espTPLvlSet(lbl_1_bss_33C2[arg0][q->spr[j]], 0.0f);
            } else {
                q->spr[j] = -1;
            }
        }
    }
}

s32 fn_1_6DE0(void)
{
    f32 alpha;
    s32 n;
    s32 i;
    s32 k;
    s32 j;
    M552Pop *q;

    n = 0;
    for (i = 0; i < 2; i++) {
        for (k = 0; k < 4; k++) {
            q = &PLY(i).pop[k];
            alpha = 1.0f;
            if (q->active != 0) {
                n++;
                switch (q->phase) {
                    case 0:
                        q->t++;
                        alpha = (f32)q->t * 0.125f;
                        q->y = q->y - 1.5;
                        if (q->t == 8) {
                            q->phase++;
                            q->t = 0;
                        }
                        break;
                    case 1:
                        q->t++;
                        q->y = q->y - 1.5;
                        if (q->t == 0x20) {
                            q->phase++;
                            q->t = 0;
                        }
                        break;
                    case 2:
                        q->t++;
                        q->y = q->y - 1.5;
                        alpha = (f32)(0x10 - q->t) * 0.0625f;
                        if (q->t == 0x10) {
                            q->phase++;
                            q->t = 0;
                        }
                        break;
                    case 3:
                        alpha = 0.0f;
                        q->active = 0;
                        for (j = 0; j < 5; j++) {
#ifdef TARGET_PC
                            if (q->spr[j] >= 0) /* a number of fewer digits */
#endif
                            espDispOff(lbl_1_bss_33C2[i][q->spr[j]]);
                            q->spr[j] = -1;
                        }
                        espDispOn(lbl_1_bss_33C0);
                        break;
                }
                for (j = 0; j < 5; j++) {
                    if (q->spr[j] >= 0) {
                        espPosSet(lbl_1_bss_33C2[i][q->spr[j]], q->x + (f32)(j << 5), q->y);
                        espTPLvlSet(lbl_1_bss_33C2[i][q->spr[j]], alpha);
                    }
                }
            }
        }
    }
    return n;
}

s32 fn_1_7134(s32 arg0)
{
    M552Ply *p;
    s32 ret = 0;

    p = &PLY(arg0);
    if (p->pos.x < (f32)(arg0 * 0x4B0 - 0x320) || p->pos.x > (f32)(arg0 * 0x4B0 - 0x190)) {
        return ret;
    }
    if (p->pos.y < -625.0f || p->pos.y > -425.0f) {
        return ret;
    }
    ret = 1;
    PLY(arg0).unk244 = 1;
    if ((WK.rec[arg0].btnDown & 0x100) == 0) {
        return 0;
    }
    WK.mv[arg0].dx = (f32)(arg0 * 0x4B0 - 0x258) - p->pos.x;
    WK.mv[arg0].dy = -525.0f - p->pos.y;
    WK.cnt[arg0] = 0xF;
    if (p->type >= 2 && p->type != 4 && (p->ang == 0.0f || p->ang == 180.0f) && WK.cnt[arg0 + 2] == 0) {
        WK.cnt[arg0 + 2] = 0xF;
        WK.mv[arg0].rotStep = (0x5A - arg0 * 0xB4) / 15;
        if (arg0 != 0) {
            HuAudFXPlay(0x877);
        } else {
            HuAudFXPlay(0x876);
        }
    }
    return ret;
}

s32 fn_1_7400(s32 arg0)
{
    M552Ply *p;

    p = &PLY(arg0);
    p->pos.x += WK.mv[arg0].dx / 15.0f;
    p->pos.y += WK.mv[arg0].dy / 15.0f;
    p->cx = p->pos.x;
    p->cy = p->pos.y;
    WK.cnt[arg0]--;
    if (WK.cnt[arg0] == 0) {
        Hu3DMotionTimeSet(MDLX(10, arg0).mdl, 0.0f);
        Hu3DMotionSpeedSet(MDLX(10, arg0).mdl, 5.0f);
        p->timer = 0;
        p->step = 0;
        if (arg0 != 0) {
            HuAudFXPlay(0x871);
        } else {
            HuAudFXPlay(0x870);
        }
        return 1;
    }
    return 0;
}

s32 fn_1_7574(s32 arg0)
{
    M552Ply *p;

    p = &PLY(arg0);
    switch (p->step) {
        case 0:
            if (p->timer++ <= 5) {
                Hu3DMotionTimeSet(MDLX(12, arg0).mdl, (f32)(p->timer * 10 + 0x32));
            }
            if (p->timer >= 0xA) {
                Hu3DMotionTimeSet(MDLX(10, arg0).mdl, 50.0f);
                Hu3DMotionSpeedSet(MDLX(10, arg0).mdl, 0.0f);
                p->timer = 0;
                p->step++;
                Hu3DMotionTimeSet(MDLX(12, arg0).mdl, 0.0f);
            }
            break;
        case 1:
            p->cz -= 50.0f;
            if (p->timer++ >= 0xA) {
                Hu3DMotionSpeedSet(MDLX(10, arg0).mdl, 5.0f);
                p->timer = 0;
                p->step++;
                if (arg0 != 0) {
                    HuAudFXPlay(0x873);
                } else {
                    HuAudFXPlay(0x872);
                }
            }
            break;
        case 2:
            if (p->timer++ >= 0xA) {
                Hu3DMotionTimeSet(MDLX(10, arg0).mdl, 0.0f);
                Hu3DMotionSpeedSet(MDLX(10, arg0).mdl, 0.0f);
                p->timer = 0;
                p->step = 0;
                fn_1_879C(arg0, 1);
                memset(&p->held, 0, 0x98);
                return 1;
            }
            break;
    }
    return 0;
}

void fn_1_7800(s32 arg0, s32 arg1)
{
    s32 sp8;

    sp8 = arg0;
    Hu3DTexScrollPosSet(lbl_1_bss_36E2[sp8][6], lbl_1_data_3F8[arg1 * 2], lbl_1_data_3F8[arg1 * 2 + 1], 0.0f);
}

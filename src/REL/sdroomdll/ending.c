#include "REL/sdroomdll.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

// The original calls sprintf without crclr (no varargs prototype in view).
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif

static void fn_1_21E04(void);
static void fn_1_22C44(s16 layerNo);
static void fn_1_22CA0(void);
static float fn_1_22E40(float z);
static void fn_1_22EE8(s32 on);
static void fn_1_22FB0(s32 on);
static void fn_1_230A0(void);
static void fn_1_23578(void);
static void fn_1_23ABC(s32 tied);
static void fn_1_245F0(void);
static void fn_1_24758(s16 time);
static void fn_1_247F0(void);
static void fn_1_248F4(void);
static void fn_1_24B24(SdRoomMachine *m, float speed);
static u32 fn_1_24D20(s16 charNo);
static void fn_1_24D6C(void);
static void fn_1_24DC0(HU3DMODEL *model, Mtx *mtxP);
static void fn_1_24F14(void);
static void fn_1_25040(void);
static void fn_1_2515C(void);
static void fn_1_25198(float *pos, s32 num);

// TODO(shared header): provided by garage.c (light ids at 0x568/0x56A)
#define LIGHT_ID(i) (lbl_1_bss_568[i])

typedef struct SdEndSpark_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 landed;
    /* 0x08 */ Vec pos;
    /* 0x14 */ Vec vel;
    /* 0x20 */ Vec rot;
    /* 0x2C */ Vec rotVel;
    /* 0x38 */ GXColor color;
    /* 0x3C */ s32 timer;
} SdEndSpark;

typedef struct SdEndSparkWork_s {
    /* 0x0 */ s16 modelId;
    /* 0x2 */ s16 hookId;
    /* 0x4 */ float groundY;
    /* 0x8 */ s32 count;
} SdEndSparkWork;

static OMCAMERAVIEW lbl_1_data_1DE0 = { { 37.0f, -32.0f, -3090.0f }, { -26.0f, 50.0f, 0.0f }, 815.0f };
static OMCAMERAVIEW lbl_1_data_1DFC = { { 0.0f, 140.0f, -40.0f }, { -10.0f, 0.0f, 0.0f }, 1200.0f };
static OMCAMERAVIEW lbl_1_data_1E18 = { { 36.0f, -10.0f, -95.0f }, { -41.0f, 154.0f, 0.0f }, 5815.0f };
static OMCAMERAVIEW lbl_1_data_1E34 = { { 0.0f, 80.0f, -3100.0f }, { -15.0f, 0.0f, 0.0f }, 1610.0f };
static OMCAMERAVIEW lbl_1_data_1E50[3] = {
    { { -56.0f, 188.0f, 110.0f }, { 10.0f, -29.0f, 0.0f }, 786.0f },
    { { 42.0f, 171.0f, -15.0f }, { -15.0f, -100.0f, 0.0f }, 2122.0f },
    { { 42.0f, 171.0f, -15.0f }, { -15.0f, 20.0f, 0.0f }, 2122.0f },
};
static OMCAMERAVIEW lbl_1_data_1EA4 = { { 240.0f, 77.0f, 350.0f }, { -15.0f, -90.0f, 0.0f }, 1100.0f };
static OMCAMERAVIEW lbl_1_data_1EC0 = { { 0.0f, 160.0f, -48.0f }, { -5.0f, -90.0f, 0.0f }, 1780.0f };
static OMCAMERAVIEW lbl_1_data_1EDC = { { 0.0f, 160.0f, -48.0f }, { -10.0f, 0.0f, 0.0f }, 1780.0f };
static OMCAMERAVIEW lbl_1_data_1EF8 = { { -15.0f, 100.0f, -74.0f }, { -3.0f, -68.0f, 0.0f }, 3456.0f };
static OMCAMERAVIEW lbl_1_data_1F14 = { { -7.0f, 192.0f, -104.0f }, { -3.0f, 312.0f, 0.0f }, 1300.0f };
static OMCAMERAVIEW lbl_1_data_1F30 = { { 8.0f, 160.0f, -48.0f }, { -15.0f, 0.0f, 0.0f }, 3600.0f };
static OMCAMERAVIEW lbl_1_data_1F4C = { { 8.0f, 160.0f, -48.0f }, { -10.0f, 0.0f, 0.0f }, 1360.0f };
static OMCAMERAVIEW lbl_1_data_1F68 = { { 92.0f, 100.0f, -154.0f }, { -10.0f, 44.0f, 0.0f }, 700.0f };
static OMCAMERAVIEW lbl_1_data_1F84 = { { 0.0f, 140.0f, -40.0f }, { 0.0f, 180.0f, 0.0f }, 3246.0f };
static OMCAMERAVIEW lbl_1_data_1FA0 = { { 8.0f, 110.0f, -40.0f }, { -10.0f, 0.0f, 0.0f }, 1070.0f };
// preset parts of the 12 opponent machines: body, tire, gun, armor
static s16 lbl_1_data_1FBC[12][4] = {
    { 8, 8, 8, 0xA },
    { 2, 4, 6, 0xB },
    { 6, 9, 1, 1 },
    { 3, 1, 9, 0 },
    { 9, 7, 3, 2 },
    { 2, 6, 5, 4 },
    { 7, 5, 7, 8 },
    { 4, 1, 4, 3 },
    { 5, 1, 2, 6 },
    { 1, 2, 3, 5 },
    { 0, 0, 0, 7 },
    { 1, 2, 1, 9 },
};
static HU3DPARMANPARAM lbl_1_data_201C = {
    0x14,
    0,
    10.0f,
    30.0f,
    15.0f,
    { 0.0f, -0.8f, 0.0f },
    70.0f,
    0.95f,
    40.0f,
    0.97f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x40, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0x80, 0x80, 0 },
        { 0xFF, 0x40, 0x20, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};
static HU3DPARMANPARAM lbl_1_data_206C = {
    0x14,
    0,
    2.0f,
    30.0f,
    15.0f,
    { 0.0f, 0.5f, 0.0f },
    20.0f,
    0.97f,
    50.0f,
    1.05f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xC0, 0xC0, 0xE0, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xA0, 0xA0, 0xA0, 0 },
        { 0xA0, 0xA0, 0xA0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};
static HU3DPARMANPARAM lbl_1_data_20BC = {
    0x19,
    0,
    4.0f,
    50.0f,
    5.0f,
    { 0.0f, -1.0f, 0.0f },
    0.0f,
    1.0f,
    40.0f,
    0.98f,
    2,
    {
        { 0xFF, 0xFF, 0, 0xFF },
        { 0xFF, 0x80, 0x80, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0xFF, 0, 0 },
        { 0xFF, 0x80, 0x80, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};
static char lbl_1_data_210C[9] = "daidai01";
static char lbl_1_data_2115[6] = "dummy";
static char lbl_1_data_211B[10] = "%f,%f,%f\n";
static char lbl_1_data_2125[16] = "d1_p-inf_light3";
static char lbl_1_data_2135[16] = "d1_p-inf_light4";
static char lbl_1_data_2145[3] = "%d";
static s16 lbl_1_data_2148[12] = { 0xA, 0xB, 1, 0, 2, 4, 8, 3, 6, 5, 7, 9 };
static char lbl_1_data_2160[7] = "chn_tr";
static char lbl_1_data_2167[7] = "chn_tl";
static GXColor lbl_1_data_216E[4] = {
    { 0xFF, 0x40, 0x40, 0xFF },
    { 0xFF, 0xFF, 0x00, 0xFF },
    { 0x00, 0x80, 0xFF, 0xFF },
    { 0x40, 0xFF, 0x40, 0xFF },
};
static char lbl_1_data_217E[9] = "m569_ef2";

static HUPROCESS *lbl_1_bss_C38;
static HUPROCESS *lbl_1_bss_C3C;
static SdEndSparkWork lbl_1_bss_C40;
static SdEndSpark lbl_1_bss_C4C[50];
static ANIMDATA *lbl_1_bss_18CC[2];
static s16 lbl_1_bss_18D4;
static s32 lbl_1_bss_18D8;
static s16 lbl_1_bss_18DC;
static HUPROCESS *lbl_1_bss_18E0;
static HUPROCESS *lbl_1_bss_18E4;
static ANIMDATA *lbl_1_bss_18EC;
static void *lbl_1_bss_18F0;
static SdRoomMachine lbl_1_bss_18F4[2];
static s16 lbl_1_bss_194C;
static s16 lbl_1_bss_194E[5];
static s16 lbl_1_bss_1958[3];
static s16 lbl_1_bss_195E[0x11];

void fn_1_20870(s16 *pair)
{
    Vec pos;
    u32 ins[3];
    HuVec2f size;
    float ground[2];
    u8 empty[1] = { 0 };
    float t;
    float rotX;
    s16 i;
    s16 j;
    s32 se;
    s16 win;
    HUWIN *wp;
    s16 ch;
    float winX;
    float winY;

    fn_1_21E04();
    omCameraViewSetMulti(4, &lbl_1_data_1E18);
    HuAudBGMPlay(0x25);
    WipeCreate(1, 0, 0x3C);
    HuPrcSleep(0xA);
    omCameraViewMoveMulti(4, &lbl_1_data_1DFC, 0x64, 2);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(0x5A);
    for (i = 0; i < 2; i++) {
        if (i == 1) {
            omCameraViewSetMulti(4, &lbl_1_data_1EA4);
        }
        ins[0] = fn_1_24D20(GwSdBattle.machine[i].charNo);
        if (i == 0) {
            ins[1] = 0x1C0002;
        } else {
            ins[1] = 0x1C0004;
        }
        HuWinInsertMesSizeGet(ins[0], 0);
        HuWinMesMaxSizeGet(1, &size, ins[1]);
        win = HuWinExCreate(-10000.0f, 300.0f, size.x, size.y, -1);
        HuWinExOpen(win);
        HuWinInsertMesSet(win, ins[0], 0);
        fn_1_24758(0x3C);
        HuWinMesSet(win, ins[1]);
        HuAudFXPlay(0x2EE);
        HuWinMesWait(win);
        HuAudSStreamAllFadeOut(0x1F4);
        HuWinExClose(win);
        HuWinKill(win);
        if (i == 1) {
            fn_1_4534(&lbl_1_bss_18F4[0], 400.0f, 0.0f, 310.0f);
            fn_1_4590(&lbl_1_bss_18F4[0], 0.0f, 180.0 + 180.0 * (atan2(310.0, 400.0) / M_PI), 0.0f);
        }
        if (i == 0) {
            HuAudJinglePlay(0x2B);
        } else {
            HuAudBGMPlay(0x4A);
        }
        Hu3DModelAttrSet(lbl_1_bss_195E[3], 1);
        fn_1_22EE8(1);
        fn_1_22FB0(1);
        Hu3DGLightColorSet(lbl_1_bss_18DC, 0, 0, 0, 0xFF);
        Hu3DModelAttrSet(lbl_1_bss_195E[5], 1);
        Hu3DModelAttrSet(lbl_1_bss_195E[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_195E[6], 1);
        Hu3DMotionTimeSet(lbl_1_bss_195E[2], 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_195E[2], 0x40000002);
        omCameraViewSetMulti(4, &lbl_1_data_1E34);
        omCameraViewSetMulti(1, &lbl_1_data_1DE0);
        HuPrcSleep(0x1E);
        Hu3DMotionShapeTimeSet(lbl_1_bss_195E[6], 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_195E[6], 1);
        Hu3DModelAttrReset(lbl_1_bss_195E[6], 0x40000080);
        Hu3DModelAttrReset(lbl_1_bss_195E[2], 0x40000002);
        Hu3DMotionCalc(lbl_1_bss_195E[2]);
        HuAudFXPlay(0x515);
        while (Hu3DMotionEndCheck(lbl_1_bss_195E[2]) == 0) {
            Hu3DModelObjPosGet(lbl_1_bss_195E[2], lbl_1_data_210C, &pos);
            fn_1_4534(&lbl_1_bss_18F4[i], pos.x, pos.y, pos.z);
            fn_1_46C4(&lbl_1_bss_18F4[i], 1);
            if (Hu3DMotionTimeGet(lbl_1_bss_195E[2]) == 90.0f) {
                se = HuAudFXPlay(0x516);
            }
            if (Hu3DMotionTimeGet(lbl_1_bss_195E[2]) == 120.0f) {
                HuAudFXPlay(0x517);
                fn_1_230A0();
            }
            HuPrcVSleep();
        }
        HuAudFXStop(se);
        HuAudFXPlay(0x51C);
        Hu3DModelObjPosGet(lbl_1_bss_195E[2], lbl_1_data_210C, &pos);
        fn_1_4534(&lbl_1_bss_18F4[i], pos.x, pos.y, pos.z);
        HuPrcSleep(0x1E);
        ch = GwSdBattle.machine[i].charNo;
        if (ch < 0x20) {
            ins[0] = (u32)empty;
        } else {
            ins[0] = ch + 0x1CFFED;
        }
        ins[1] = fn_1_24D20(ch);
        if (ch < 0x20) {
            ins[2] = (u32)GwSdBattle.machine[i].name;
        } else {
            ins[2] = ch + 0x1CFFE1;
        }
        HuWinInsertMesSizeGet(ins[0], 0);
        HuWinInsertMesSizeGet(ins[1], 1);
        HuWinInsertMesSizeGet(ins[2], 2);
        HuWinMesMaxSizeGet(1, &size, 0x1C0002);
        win = HuWinCreate(-10000.0f, 364.0f, size.x, size.y, 0);
        HuWinInsertMesSet(win, ins[0], 0);
        HuWinInsertMesSet(win, ins[1], 1);
        HuWinInsertMesSet(win, ins[2], 2);
        HuWinMesSpeedSet(win, 0);
        HuWinMesSet(win, 0x1C0003);
        wp = &winData[win];
        winX = wp->pos.x;
        winY = wp->pos.y;
        HuWinPosSet(win, -1000.0f, -1000.0f);
        for (j = 1; j <= 0x12C; j++) {
            t = (double)j / 300.0;
            ground[0] = fn_1_22E40(pos.z + 2000.0f * t - 50.0f);
            ground[1] = fn_1_22E40(50.0f + (pos.z + 2000.0f * t));
            rotX = 180.0 * (atan2(ground[0] - ground[1], 100.0) / M_PI);
            pos.y = fn_1_22E40(pos.z + 2000.0f * t);
            fn_1_4534(&lbl_1_bss_18F4[i], pos.x, (ground[0] + ground[1]) * 0.5f, pos.z + 2000.0f * t);
            fn_1_4590(&lbl_1_bss_18F4[i], rotX, 0.0f, 0.0f);
            CenterM[2].z = CenterM[0].z = -3100.0f + 2000.0f * t;
            CenterM[0].y = 148.0f + (ground[0] + ground[1]) * 0.5f;
            CenterM[2].y = 260.0f + (ground[0] + ground[1]) * 0.5f;
            if (j > 0x3C && j <= 0x50) {
                HuWinPosSet(win, winX + 640.0 * (float)(1.0 - (double)(j - 0x3C) / 20.0), winY);
            }
            fn_1_24B24(&lbl_1_bss_18F4[i], 1.0f);
            HuPrcVSleep();
        }
        fn_1_22FB0(0);
        HuWinKill(win);
        Hu3DModelAttrReset(lbl_1_bss_195E[3], 1);
        fn_1_22EE8(0);
        Hu3DGLightColorSet(lbl_1_bss_18DC, 0xC0, 0xC0, 0xC0, 0xFF);
        omCameraViewSetMulti(4, &lbl_1_data_1EC0);
        omCameraViewSetMulti(1, lbl_1_data_1E50);
        Hu3DModelRotSet(lbl_1_bss_195E[8], 0.0f, -90.0f, 0.0f);
        Hu3DModelPosSet(lbl_1_bss_195E[8], 0.0f, 150.0f, 350.0f);
        for (j = 1; j <= 0x3C; j++) {
            t = 1.0 - sin(M_PI * (90.0 * ((double)j / 60.0)) / 180.0);
            fn_1_4534(&lbl_1_bss_18F4[i], 0.0f, 0.0f, -500.0f * t);
            fn_1_4590(&lbl_1_bss_18F4[i], 0.0f, 0.0f, 0.0f);
            fn_1_24B24(&lbl_1_bss_18F4[i], 0.3 + 0.7 * t);
            HuPrcVSleep();
        }
        Hu3DModelAttrReset(lbl_1_bss_195E[0x10], 1);
        Hu3DModelAttrReset(lbl_1_bss_195E[0x10], 0x40000002);
        Hu3DMotionSpeedSet(lbl_1_bss_195E[0x10], 3.0f);
        Hu3DMotionTimeSet(lbl_1_bss_195E[0x10], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_195E[0x10], 1.0f, 1.0f, 1.0f);
        HuAudFXPlay(0x51D);
        for (j = 1; j <= 0x32; j++) {
            t = sin(M_PI * (90.0 * ((double)j / 50.0)) / 180.0);
            fn_1_4590(&lbl_1_bss_18F4[i], 0.0f, 720.0f * t, 0.0f);
            rotX = 1.0 + 0.2 * t;
            Hu3DModelScaleSet(lbl_1_bss_195E[0x10], rotX, 1.0f, rotX);
            HuPrcVSleep();
        }
        HuPrcSleep(0x1E);
        Hu3DModelAttrSet(lbl_1_bss_195E[0x10], 1);
        while (omCameraViewCheck(4) == 0) {
            HuPrcVSleep();
        }
    }
    HuAudSStreamAllFadeOut(0x1F4);
    HuAudSStreamVolSet(2, 0, 0);
    HuAudJinglePlay(0x25);
    WipeCreate(2, 0x81, 0xA);
    HuPrcVSleep();
    HuAudSStreamVolSet(2, 0x7F, 0x1F4);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    omCameraViewSetMulti(1, &lbl_1_data_1EF8);
    omCameraViewSetMulti(4, &lbl_1_data_1EDC);
    fn_1_4534(&lbl_1_bss_18F4[1], -400.0f, 0.0f, -310.0f);
    fn_1_4590(&lbl_1_bss_18F4[1], 0.0f, 180.0 + 180.0 * (atan2(-310.0, -400.0) / M_PI), 0.0f);
    Hu3DGLightColorSet(lbl_1_bss_18DC, 0xC0, 0xC0, 0xC0, 0xFF);
    Hu3DModelPosSet(lbl_1_bss_195E[8], 0.0f, 400.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_195E[8], 0.0f, 0.0f, 0.0f);
    fn_1_22FB0(0);
    WipeCreate(1, 0x81, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(0x1E);
    Hu3DModelPosSet(lbl_1_bss_195E[7], 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_195E[7], 0.0f, 0.0f, 0.0f);
    Hu3DParManAttrReset(lbl_1_bss_194E[4], 1);
    for (j = 1; j <= 0x32; j++) {
        t = (double)j / 50.0;
        Hu3DModelRotSet(lbl_1_bss_195E[8], 0.0f, 720.0 * (1.0 - cos(M_PI * (180.0f * t) / 180.0)), 0.0f);
        if (j > 0x1E) {
            t = (double)(j - 0x1E) / 20.0;
            Hu3DModelScaleSet(lbl_1_bss_195E[7], t, 1.0f, t);
        }
        HuPrcVSleep();
    }
    Hu3DParManAttrSet(lbl_1_bss_194E[4], 1);
    HuPrcSleep(0x1E);
    HuWinMesMaxSizeGet(1, &size, 0x1C0005);
    HuAudFXPlay(0x2EF);
    win = HuWinExCreate(-10000.0f, 364.0f, size.x, size.y, -1);
    HuWinExOpen(win);
    fn_1_24758(0x3C);
    HuWinMesSet(win, 0x1C0005);
    HuWinMesWait(win);
    HuWinExClose(win);
    HuWinKill(win);
    lbl_1_bss_18D8 = 0;
    HuAudFXPlay(0x518);
    for (j = 1; j <= 0x1E; j++) {
        t = (double)j / 30.0;
        fn_1_4534(&lbl_1_bss_18F4[0], 400.0 * (1.0 - t), 300.0 * sin(M_PI * (180.0f * t) / 180.0), 310.0 * (1.0 - t));
        rotX = 0.5 + 0.5 * (1.0 - t);
        fn_1_45E4(&lbl_1_bss_18F4[0], rotX, rotX, rotX);
        HuPrcVSleep();
    }
    fn_1_46C4(&lbl_1_bss_18F4[0], 0);
    HuAudFXPlay(0x518);
    for (j = 1; j <= 0x1E; j++) {
        t = (double)j / 30.0;
        fn_1_4534(&lbl_1_bss_18F4[1], -400.0 * (1.0 - t), 300.0 * sin(M_PI * (180.0f * t) / 180.0), -310.0 * (1.0 - t));
        rotX = 0.5 + 0.5 * (1.0 - t);
        fn_1_45E4(&lbl_1_bss_18F4[1], rotX, rotX, rotX);
        HuPrcVSleep();
    }
    fn_1_46C4(&lbl_1_bss_18F4[1], 0);
    WipeCreate(2, 0, 0x3C);
    HuAudSStreamAllFadeOut(0x3E8);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

static void fn_1_21E04(void)
{
    ANIMDATA *anim;
    s16 i;
    s16 mdl;
    s16 ch;
    s16 grp;
    s16 spr;
    void *data;

    mdl = lbl_1_bss_195E[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0000, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    mdl = lbl_1_bss_195E[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0001, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    data = HuDataSelHeapReadNum(0xBD0002, 0x10000000, HEAP_MODEL);
    mdl = Hu3DModelCreate(data);
    lbl_1_bss_195E[2] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelCameraSet(mdl, 5);
    data = HuDataSelHeapReadNum(0xBD0003, 0x10000000, HEAP_MODEL);
    mdl = Hu3DModelCreate(data);
    lbl_1_bss_195E[3] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0005, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[4] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0006, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[5] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 1.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.0f, 3.0f, 1.0f);
    Hu3DModelLayerSet(mdl, 2);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0007, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[6] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000080);
    Hu3DModelCameraSet(mdl, 5);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0004, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[7] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelPosSet(mdl, 0.0f, -1000.0f, 0.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0011, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[8] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 200.0f, 0.0f);
    Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
    data = HuDataSelHeapReadNum(sdWorkInt[3] * 3 + 0xBD0000 + sdWorkInt[6] + 0xA, 0x10000000, HEAP_MODEL);
    mdl = Hu3DModelCreate(data);
    lbl_1_bss_195E[9] = mdl;
    Hu3DModelReflectTypeSet(mdl, 2);
    Hu3DModelAttrSet(mdl, 0x4001);
    Hu3DModelCameraSet(mdl, 5);
    data = HuDataSelHeapReadNum(0xBD0008, 0x10000000, HEAP_MODEL);
    mdl = Hu3DModelCreate(data);
    lbl_1_bss_195E[0xA] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0009, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[0xB] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 5);
    fn_1_22FB0(0);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_195E[0xC] = mdl;
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
    for (i = 0; i < 3; i++) {
        mdl = lbl_1_bss_195E[i + 0xD] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0013, 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelCameraSet(mdl, 4);
        Hu3DModelScaleSet(mdl, 4.0f, 0.0f, 4.0f);
        Hu3DModelLayerSet(mdl, 1);
    }
    mdl = lbl_1_bss_195E[0x10] = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0016, 0x10000000, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 4);
    lbl_1_bss_1958[0] = Hu3DJointMotion(lbl_1_bss_195E[8], HuDataSelHeapReadNum(0xBE0012, 0x10000000, HEAP_MODEL));
    lbl_1_bss_1958[1] = Hu3DJointMotion(lbl_1_bss_195E[8], HuDataSelHeapReadNum(0xBE0013, 0x10000000, HEAP_MODEL));
    lbl_1_bss_1958[2] = Hu3DJointMotion(lbl_1_bss_195E[8], HuDataSelHeapReadNum(0xBE0014, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(lbl_1_bss_195E[8], lbl_1_bss_1958[0]);
    Hu3DModelAttrSet(lbl_1_bss_195E[8], 0x40000001);
    grp = HuSprGrpCreate(1);
    lbl_1_bss_194C = grp;
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBD001F, 0x10000000, HEAP_MODEL)), 0x64, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprAttrSet(grp, 0, 4);
    HuSprPriSet(grp, 0, 0x64);
    HuDataDirClose(0xBE0000);
    HuDataDirClose(0xBD0000);
    for (i = 0; i < 2; i++) {
        fn_1_480C(&lbl_1_bss_18F4[i]);
        ch = GwSdBattle.machine[i].charNo;
        if (ch < 0x20) {
            fn_1_42E0(&lbl_1_bss_18F4[i], GwSdBattle.machine[i].partNo[0], GwSdBattle.machine[i].partNo[1], GwSdBattle.machine[i].partNo[3], ch);
        } else {
            ch -= 0x20;
            fn_1_42E0(&lbl_1_bss_18F4[i], lbl_1_data_1FBC[ch][0], lbl_1_data_1FBC[ch][1], lbl_1_data_1FBC[ch][2], lbl_1_data_1FBC[ch][3]);
        }
        fn_1_4534(&lbl_1_bss_18F4[i], i * 0x190 - 0xC8, 0.0f, 0.0f);
        fn_1_4638(&lbl_1_bss_18F4[i], 5);
        fn_1_46C4(&lbl_1_bss_18F4[i], 0);
        Hu3DModelAttrReset(lbl_1_bss_18F4[i].bodyMdl, 0x40000082);
        Hu3DModelAttrSet(lbl_1_bss_18F4[i].bodyMdl, 0x40000041);
    }
    HuDataDirClose(0xBC0000);
    Hu3DCameraPerspectiveSet(1, 40.0f, 30.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x100, 0xC0);
    lbl_1_bss_18F0 = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(0x100, 0xC0, 5, 0, 0), 0x10000000);
    Hu3DLayerHookSet(9, fn_1_22C44);
    anim = HuSprAnimMake(0x100, 0xC0, 2);
    lbl_1_bss_18EC = anim;
    anim->bmp->data = lbl_1_bss_18F0;
    lbl_1_bss_18D4 = Hu3DAnimCreate(anim, lbl_1_bss_195E[0], lbl_1_data_2115);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD001C, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 2; i++) {
        mdl = Hu3DParManCreate(anim, 0xC8, &lbl_1_data_201C);
        lbl_1_bss_194E[i] = mdl;
        Hu3DParManAttrSet(mdl, 0x69);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(mdl), 1);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(mdl), 1);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(mdl), 4);
    }
    mdl = Hu3DParManCreate(anim, 0x64, &lbl_1_data_20BC);
    lbl_1_bss_194E[4] = mdl;
    Hu3DParManAttrSet(mdl, 0x61);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(mdl), 1);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(mdl), 1);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(mdl), 4);
    Hu3DParManPosSet(lbl_1_bss_194E[4], 0.0f, 400.0f, -50.0f);
    Hu3DParManVecSet(lbl_1_bss_194E[4], 0.0f, -1.0f, 0.0f);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD001D, 0x10000000, HEAP_MODEL));
    for (i = 2; i < 4; i++) {
        mdl = Hu3DParManCreate(anim, 0x28, &lbl_1_data_206C);
        lbl_1_bss_194E[i] = mdl;
        Hu3DParManAttrSet(mdl, 0x23);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(mdl), 1);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(mdl), 1);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(mdl), 5);
    }
    Hu3DGLightKill(LIGHT_ID(1));
    lbl_1_bss_18DC = Hu3DGLightCreate(0.0f, 100.0f, 1000.0f, 0.0f, -0.1f, -1.0f, 0x80, 0x80, 0x80);
    Hu3DGLightInfinitytSet(lbl_1_bss_18DC);
    lbl_1_bss_18E4 = HuPrcChildCreate(fn_1_248F4, 1000, 0x3000, 0, HuPrcCurrentGet());
    lbl_1_bss_18D8 = 1;
    fn_1_25040();
}

static void fn_1_22C44(s16 layerNo)
{
    if (Hu3DCameraNo == 0) {
        Hu3DFbCopyExec(0, 0, 0x100, 0xC0, GX_TF_RGB5A3, 0, lbl_1_bss_18F0);
        Hu3DZClear();
    }
}

// Debug helper: moves machine 0 with the second pad and prints its position
static void fn_1_22CA0(void)
{
    Vec pos;

    pos.x = 0.0f;
    pos.y = -190.0f;
    pos.z = -3100.0f;
    while (1) {
        pos.x += HuPadStkX[1] / 5;
        if ((HuPadBtn[1] & 0x100) != 0) {
            pos.y += 1.0f;
        }
        if ((HuPadBtn[1] & 0x200) != 0) {
            pos.y -= 1.0f;
        }
        pos.z += HuPadStkY[1] / 5;
        fn_1_4534(&lbl_1_bss_18F4[0], pos.x, pos.y, pos.z);
        if ((HuPadBtnDown[1] & 0x400) != 0) {
            OSReport(lbl_1_data_211B, pos.x, pos.y, pos.z);
        }
        HuPrcVSleep();
    }
}

static float fn_1_22E40(float z)
{
    float t;

    if (z < -2700.0f) {
        return -180.0f;
    }
    if (z > -765.0f) {
        return 0.0f;
    }
    t = 1.0 - (z - -2700.0f) / 1935.0f;
    return -180.0f * t;
}

static void fn_1_22EE8(s32 on)
{
    s16 light;

    if (on != 0) {
        Hu3DModelAttrReset(lbl_1_bss_195E[0xA], 1);
        return;
    }
    Hu3DModelAttrSet(lbl_1_bss_195E[0xA], 1);
    light = Hu3DModelLightIdGet(lbl_1_bss_195E[0xA], lbl_1_data_2125);
    Hu3DGLightColorSet(light, 0, 0, 0, 0xFF);
    light = Hu3DModelLightIdGet(lbl_1_bss_195E[0xA], lbl_1_data_2135);
    Hu3DGLightColorSet(light, 0, 0, 0, 0xFF);
}

static void fn_1_22FB0(s32 on)
{
    if (on != 0) {
        Hu3DMotionTimeSet(lbl_1_bss_195E[1], Hu3DMotionTimeGet(lbl_1_bss_195E[0xB]));
        Hu3DModelAttrReset(lbl_1_bss_195E[1], 1);
        Hu3DModelAttrSet(lbl_1_bss_195E[1], 0x40000001);
        Hu3DModelAttrSet(lbl_1_bss_195E[0xB], 1);
        return;
    }
    Hu3DMotionTimeSet(lbl_1_bss_195E[0xB], Hu3DMotionTimeGet(lbl_1_bss_195E[1]));
    Hu3DModelAttrReset(lbl_1_bss_195E[0xB], 1);
    Hu3DModelAttrSet(lbl_1_bss_195E[0xB], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_195E[1], 1);
}

static void fn_1_230A0(void)
{
    s16 i;

    for (i = 0; i < 2; i++) {
        if ((i & 1) != 0) {
            Hu3DParManPosSet(lbl_1_bss_194E[i], 670.0f, -175.0f, -2840.0f);
        } else {
            Hu3DParManPosSet(lbl_1_bss_194E[i], -670.0f, -175.0f, -2840.0f);
        }
        Hu3DParManTimeLimitSet(lbl_1_bss_194E[i], 0x78);
        Hu3DParManAttrReset(lbl_1_bss_194E[i], 1);
    }
    Hu3DParManVecSet(lbl_1_bss_194E[0], 0.8f, 1.0f, 0.0f);
    Hu3DParManVecSet(lbl_1_bss_194E[1], -0.8f, 1.0f, 0.0f);
    Hu3DParManVecSet(lbl_1_bss_194E[2], 0.8f, 1.0f, 0.0f);
    Hu3DParManVecSet(lbl_1_bss_194E[3], -0.8f, 1.0f, 0.0f);
}

void fn_1_23280(void)
{
    s16 tied;
    s16 i;
    s16 light;

    tied = 0;
    fn_1_21E04();
    Hu3DModelAttrSet(lbl_1_bss_195E[0xA], 1);
    light = Hu3DModelLightIdGet(lbl_1_bss_195E[0xA], lbl_1_data_2125);
    Hu3DGLightColorSet(light, 0, 0, 0, 0xFF);
    light = Hu3DModelLightIdGet(lbl_1_bss_195E[0xA], lbl_1_data_2135);
    Hu3DGLightColorSet(light, 0, 0, 0, 0xFF);
    Hu3DMotionTimeSet(lbl_1_bss_195E[0xB], Hu3DMotionTimeGet(lbl_1_bss_195E[1]));
    Hu3DModelAttrReset(lbl_1_bss_195E[0xB], 1);
    Hu3DModelAttrSet(lbl_1_bss_195E[0xB], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_195E[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_195E[6], 1);
    Hu3DModelCameraSet(lbl_1_bss_195E[0], 4);
    fn_1_4638(&lbl_1_bss_18F4[0], 4);
    fn_1_4638(&lbl_1_bss_18F4[1], 4);
    lbl_1_bss_18E0 = HuPrcChildCreate(fn_1_245F0, 1000, 0x3000, 0, HuPrcCurrentGet());
    if (GwSdBattle.winnerNo == -1) {
        fn_1_23578();
        tied = 1;
    }
    HuAudJinglePlay(0x47);
    fn_1_23ABC(tied);
    WipeCreate(2, 0, 0x3C);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_C3C != 0) {
        HuPrcKill(lbl_1_bss_C3C);
    }
    HuPrcKill(lbl_1_bss_18E4);
    Hu3DLayerHookReset(9);
    if (lbl_1_bss_C38 != 0) {
        HuPrcKill(lbl_1_bss_C38);
    }
    for (i = 0; i < 0x11; i++) {
        Hu3DModelKill(lbl_1_bss_195E[i]);
    }
    for (i = 0; i < 3; i++) {
        Hu3DMotionKill(lbl_1_bss_1958[i]);
    }
    fn_1_4724(&lbl_1_bss_18F4[0]);
    fn_1_4724(&lbl_1_bss_18F4[1]);
    HuSprGrpKill(lbl_1_bss_194C);
    fn_1_2515C();
    HuPrcKill(lbl_1_bss_18E0);
}

static void fn_1_23578(void)
{
    char buf2[8];
    char buf1[8];
    HuVec2f size;
    s16 hp[2];
    s16 win;
    s16 winner;
    s16 i;
    u32 nameMsg;
    u8 *winStat;
    s16 ch;

    HuAudBGMPlay(0x25);
    omCameraViewSetMulti(1, &lbl_1_data_1F14);
    omCameraViewSetMulti(4, &lbl_1_data_1F30);
    for (i = 0; i < 2; i++) {
        fn_1_4534(&lbl_1_bss_18F4[i], i * 0x258 - 0x12C, 0.0f, 0.0f);
        fn_1_46C4(&lbl_1_bss_18F4[i], 1);
    }
    Hu3DModelPosSet(lbl_1_bss_195E[8], 0.0f, 200.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_195E[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_195E[4], 1);
    WipeCreate(1, 0, 0x3C);
    HuPrcSleep(0xA);
    omCameraViewMoveMulti(4, &lbl_1_data_1F4C, 0x5A, 2);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(0x1E);
    hp[0] = sdHealthLoss[0];
    hp[1] = sdHealthLoss[1];
    if (hp[0] == hp[1]) {
        if (frandmod(0) != 0) {
            hp[0] += 1;
        } else {
            hp[1] += 1;
        }
    }
    if (sdWorkInt[3] == 0) {
        hp[0] = 0x32 - hp[0];
        hp[1] = 0x32 - hp[1];
    } else {
        hp[0] = 0x32 + hp[0];
        hp[1] = 0x32 + hp[1];
    }
    if (hp[0] > hp[1]) {
        winner = 0;
    } else {
        winner = 1;
    }
    sprintf(buf1, lbl_1_data_2145, hp[0]);
    sprintf(buf2, lbl_1_data_2145, hp[1]);
    ch = GwSdBattle.machine[winner].charNo;
    nameMsg = fn_1_24D20(ch);
    HuWinInsertMesSizeGet((u32)buf1, 0);
    HuWinInsertMesSizeGet((u32)buf2, 1);
    HuWinInsertMesSizeGet(winner + 0x1C000E, 2);
    HuWinInsertMesSizeGet(nameMsg, 3);
    HuWinMesMaxSizeBetGet(&size, 0x1C0006, 0x1C0007);
    win = HuWinExCreate(-10000.0f, 364.0f, size.x, size.y, -1);
    HuWinInsertMesSet(win, (u32)buf1, 0);
    HuWinInsertMesSet(win, (u32)buf2, 1);
    HuWinInsertMesSet(win, winner + 0x1C000E, 2);
    HuWinInsertMesSet(win, nameMsg, 3);
    HuWinExOpen(win);
    fn_1_24758(0x3C);
    HuWinMesSet(win, 0x1C0006);
    HuAudFXPlay(0x2EF);
    HuWinMesWait(win);
    fn_1_24758(0x3C);
    HuWinMesSet(win, 0x1C0007);
    winStat = &winData[win].stat;
    while (*winStat != 2) {
        HuPrcVSleep();
    }
    while (*winStat != 1) {
        HuPrcVSleep();
    }
    HuAudFXPlay(0x2EE);
    HuWinMesWait(win);
    GwSdBattle.winnerNo = winner;
    Hu3DModelAttrReset(lbl_1_bss_195E[5], 1);
    Hu3DModelScaleSet(lbl_1_bss_195E[5], 1.0f, 2.0f, 1.0f);
    Hu3DModelPosSet(lbl_1_bss_195E[5], winner * 0x258 - 0x12C, 5.0f, 0.0f);
    if (winner == 0) {
        HuAudFXPlay(0x51F);
    } else {
        HuAudFXPlay(0x520);
    }
    HuWinExClose(win);
    HuWinKill(win);
    HuPrcSleep(0x3C);
    HuAudSStreamAllFadeOut(1000);
    WipeCreate(2, 0, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

static void fn_1_23ABC(s32 tied)
{
    char numBuf[8];
    HuVec2f size;
    s16 wins[3];
    s16 i;
    s16 win;
    s16 choice;
    s16 winner;
    s16 charNo;
    char *name;

    omCameraViewSetMulti(1, &lbl_1_data_1F68);
    if (tied != 0) {
        omCameraViewSetMulti(4, &lbl_1_data_1FA0);
    } else {
        omCameraViewSetMulti(4, &lbl_1_data_1F84);
    }
    winner = GwSdBattle.winnerNo;
    charNo = GwSdBattle.machine[winner].charNo;
    fn_1_4534(&lbl_1_bss_18F4[winner], 200.0f, 0.0f, 0.0f);
    fn_1_4590(&lbl_1_bss_18F4[winner], 0.0f, -15.0f, 0.0f);
    fn_1_46C4(&lbl_1_bss_18F4[winner], 1);
    fn_1_46C4(&lbl_1_bss_18F4[winner ^ 1], 0);
    Hu3DModelPosSet(lbl_1_bss_195E[9], -200.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_195E[9], 0.0f, 15.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_195E[9], 3.0f, 3.0f, 3.0f);
    Hu3DModelPosSet(lbl_1_bss_195E[8], 0.0f, 200.0f, 0.0f);
    Hu3DMotionSet(lbl_1_bss_195E[8], lbl_1_bss_1958[2]);
    Hu3DModelAttrSet(lbl_1_bss_195E[8], 0x40000001);
    Hu3DModelAttrReset(lbl_1_bss_195E[5], 1);
    Hu3DModelScaleSet(lbl_1_bss_195E[5], 1.5f, 2.0f, 1.5f);
    Hu3DModelPosSet(lbl_1_bss_195E[5], 0.0f, 5.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_195E[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_195E[9], 1);
    WipeCreate(1, 0, 0x3C);
    if (tied == 0) {
        HuPrcSleep(0xA);
        omCameraViewMoveMulti(4, &lbl_1_data_1FA0, 0x50, 2);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
    }
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuPrcSleep(0x1E);
    Hu3DModelAttrSet(lbl_1_bss_195E[3], 1);
    sprintf(numBuf, lbl_1_data_2145, GwSdCommon.picNo + 1);
    if (charNo < 0x20) {
        name = GwSdBattle.machine[winner].name;
    } else {
        name = (char *)(charNo + 0x1CFFED);
    }
    HuSprPosSet(lbl_1_bss_194C, 0, 288.0f, 380.0f);
    HuSprAttrReset(lbl_1_bss_194C, 0, 4);
    for (i = 1; i <= 0x14; i++) {
        HuSprTPLvlSet(lbl_1_bss_194C, 0, (double)i / 20.0);
        HuPrcVSleep();
    }
    win = HuWinCreate(-10000.0f, 332.0f, 0x200, 0x2A, 0);
    wins[0] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x32);
    HuWinInsertMesSet(win, (u32)numBuf, 0);
    HuWinMesSet(win, 0x1C0008);
    HuPrcSleep(5);
    win = HuWinCreate(-10000.0f, 362.0f, 0x200, 0x2A, 0);
    wins[1] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinPriSet(win, 0x32);
    HuWinMesSpeedSet(win, 0);
    HuWinInsertMesSet(win, sdWorkInt[3] + 0x190035, 1);
    HuWinInsertMesSet(win, sdWorkInt[6] + 0x190038, 2);
    HuWinMesSet(win, 0x1C0009);
    HuPrcSleep(5);
    win = HuWinCreate(-10000.0f, 392.0f, 0x200, 0x2A, 0);
    wins[2] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinAttrSet(win, 0x800);
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 0x32);
    HuWinInsertMesSet(win, (u32)name, 3);
    HuWinMesSet(win, 0x1C000A);
    lbl_1_bss_C3C = HuPrcChildCreate(fn_1_24D6C, 1000, 0x3000, 0, HuPrcCurrentGet());
    while ((fn_1_4FD0(3) & 0x100) == 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 3; i++) {
        HuWinKill(wins[i]);
    }
    for (i = 1; i <= 10; i++) {
        HuSprTPLvlSet(lbl_1_bss_194C, 0, 1.0 - (double)i / 10.0);
        HuPrcVSleep();
    }
    if (winner == 0) {
        HuWinMesMaxSizeGet(2, &size, 0x1C0010, 0x1C0011);
        win = HuWinExCreate(-10000.0f, 364.0f, size.x, size.y, -1);
        HuWinExOpen(win);
        fn_1_24758(0x3C);
        HuWinMesSet(win, 0x1C0010);
        HuWinMesWait(win);
        choice = HuWinChoiceGet(win, -1);
        if (choice == 0) {
            for (i = 0; i < 10; i++) {
                if (GwSdCommon.picture[i].number == 0xFFFF) {
                    HuAudFXPlay(0x519);
                    GwSdCommon.picture[i].machine = GwSdBattle.machine[winner];
                    GwSdCommon.picture[i].type = sdWorkInt[3];
                    GwSdCommon.picture[i].diff = sdWorkInt[6];
                    GwSdCommon.picture[i].number = GwSdCommon.picNo + 1;
                    break;
                }
            }
            if (i == 10) {
                HuWinMesSet(win, 0x1C0011);
                fn_1_24758(0x3C);
                HuWinMesWait(win);
                choice = HuWinChoiceGet(win, -1);
        if (choice == 0) {
                    GwSdCommon.picture[0].number = 0xFFFF;
                    fn_1_1C13C();
                    GwSdCommon.picture[9].machine = GwSdBattle.machine[winner];
                    GwSdCommon.picture[9].type = sdWorkInt[3];
                    GwSdCommon.picture[9].diff = sdWorkInt[6];
                    GwSdCommon.picture[9].number = GwSdCommon.picNo + 1;
                    HuAudFXPlay(0x519);
                }
            }
        }
        HuWinExClose(win);
        HuWinKill(win);
    }
}

static void fn_1_245F0(void)
{
    HU3DTEXANIM *texAnim;
    s16 i;
    s16 ch;

    ch = GwSdBattle.machine[0].charNo;
    if (ch >= 0x20) {
        ch = lbl_1_data_2148[ch - 0x20];
    }
    lbl_1_bss_18CC[0] = HuSprAnimRead(HuDataSelHeapReadNum(ch + 0xBD0020, 0x10000000, HEAP_MODEL));
    ch = GwSdBattle.machine[1].charNo;
    if (ch >= 0x20) {
        ch = lbl_1_data_2148[ch - 0x20];
    }
    lbl_1_bss_18CC[1] = HuSprAnimRead(HuDataSelHeapReadNum(ch + 0xBD0020, 0x10000000, HEAP_MODEL));
    texAnim = &Hu3DTexAnimData[lbl_1_bss_18D4];
    i = 0;
    while (1) {
        if (GwSdBattle.winnerNo == -1) {
            texAnim->anim = lbl_1_bss_18CC[i & 1];
        } else {
            texAnim->anim = lbl_1_bss_18CC[GwSdBattle.winnerNo & 1];
        }
        i++;
        HuPrcSleep(0x3C);
    }
}

static void fn_1_24758(s16 time)
{
    if (lbl_1_bss_C38 != 0) {
        HuPrcKill(lbl_1_bss_C38);
        lbl_1_bss_C38 = NULL;
        return;
    }
    lbl_1_bss_C38 = HuPrcChildCreate(fn_1_247F0, 1000, 0x3000, 0, HuPrcCurrentGet());
    lbl_1_bss_C38->property = (void *)(s32)time;
}

static void fn_1_247F0(void)
{
    HUPROCESS *proc;
    s16 time;

    proc = HuPrcCurrentGet();
    time = (u16)(s32)proc->property;
    time -= 0xA;
    if (time < 0) {
        time = 0xA;
    }
    if (lbl_1_bss_1958[1] != Hu3DMotionIDGet(lbl_1_bss_195E[8])) {
        Hu3DMotionShiftSet(lbl_1_bss_195E[8], lbl_1_bss_1958[1], 0.0f, 10.0f, 0x40000001);
    }
    HuPrcSleep(time - 0xA);
    Hu3DMotionShiftSet(lbl_1_bss_195E[8], lbl_1_bss_1958[0], 0.0f, 10.0f, 0x40000001);
    lbl_1_bss_C38 = NULL;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

static void fn_1_248F4(void)
{
    HU3DMODEL *model;
    float y;

    while (1) {
        model = &Hu3DData[8];
        Hu3DModelPosSet(lbl_1_bss_195E[0xC], model->pos.x, 5.0f, model->pos.z);
        model = &Hu3DData[lbl_1_bss_18F4[0].bodyMdl];
        if ((model->attr & 1) == 0) {
            if (lbl_1_bss_18D8 != 0) {
                y = 15.0f + (model->pos.y - lbl_1_bss_18F4[0].hookOfs);
            } else {
                y = 15.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_195E[0xD], model->pos.x, y, model->pos.z);
            Hu3DModelRotSetV(lbl_1_bss_195E[0xD], &model->rot);
            Hu3DModelAttrReset(lbl_1_bss_195E[0xD], 1);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_195E[0xD], 1);
        }
        model = &Hu3DData[lbl_1_bss_18F4[1].bodyMdl];
        if ((model->attr & 1) == 0) {
            if (lbl_1_bss_18D8 != 0) {
                y = 15.0f + (model->pos.y - lbl_1_bss_18F4[0].hookOfs); // ORIGINAL BUG: uses machine 0's hook offset
            } else {
                y = 15.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_195E[0xE], model->pos.x, y, model->pos.z);
            Hu3DModelRotSetV(lbl_1_bss_195E[0xE], &model->rot);
            Hu3DModelAttrReset(lbl_1_bss_195E[0xE], 1);
        } else {
            Hu3DModelAttrSet(lbl_1_bss_195E[0xE], 1);
        }
        model = &Hu3DData[9];
        if ((model->attr & 1) == 0) {
            Hu3DModelPosSet(lbl_1_bss_195E[0xF], model->pos.x, 5.0f, model->pos.z);
        }
        HuPrcVSleep();
    }
}

static void fn_1_24B24(SdRoomMachine *m, float speed)
{
    HSFOBJECT *obj;
    HU3DMODEL *model;
    s16 i;

    for (i = 0; i < 4; i++) {
        if (m->tireMdl[i] != -1) {
            model = &Hu3DData[m->tireMdl[i]];
            if (m->tireNo == 2 || m->tireNo == 5 || m->tireNo == 6 || m->tireNo == 7 || m->tireNo == 9) {
                model->motWork.time += 2.0f * speed;
                if (model->motWork.time >= Hu3DMotionMaxTimeGet(m->tireMdl[i])) {
                    model->motWork.time = 0.0f;
                }
                Hu3DMotionCalc(lbl_1_bss_195E[m->tireMdl[i]]); // ORIGINAL BUG: model id used as index into lbl_1_bss_195E
            } else {
                if ((i & 1) != 0) {
                    obj = Hu3DModelObjPtrGet(m->tireMdl[i], lbl_1_data_2160);
                } else {
                    obj = Hu3DModelObjPtrGet(m->tireMdl[i], lbl_1_data_2167);
                }
                obj->mesh.base.rot.x += 4.0f * speed;
                if (obj->mesh.base.rot.x > 360.0f) {
                    obj->mesh.base.rot.x -= 360.0f;
                }
            }
        }
    }
}

static u32 fn_1_24D20(s16 charNo)
{
    if (charNo < 0x20) {
        if (charNo > 9) {
            return 0x190060;
        }
        return charNo;
    }
    return lbl_1_data_1DAC[charNo - 0x20];
}

static void fn_1_24D6C(void)
{
    Vec pos;

    pos.x = 200.0f;
    pos.y = 500.0f;
    pos.z = 0.0f;
    while (1) {
        fn_1_25198(&pos.x, 1);
        fn_1_24F14();
        HuPrcVSleep();
    }
}

static void fn_1_24DC0(HU3DMODEL *model, Mtx *mtxP)
{
    Mtx local;
    HU3DMODEL *m;
    HSFMATERIAL *mat;
    HSFOBJECT *obj;
    SdEndSpark *spark;
    s32 i;
    HSFDATA *hsf;
    s32 j;

    Hu3DModelObjDrawInit();
    m = &Hu3DData[lbl_1_bss_C40.modelId];
    hsf = m->hsf;
    obj = Hu3DModelObjPtrGet(lbl_1_bss_C40.modelId, lbl_1_data_217E);
    for (i = 0; i < 0x32; i++) {
        spark = &lbl_1_bss_C4C[i];
        if (spark->active != 0) {
            mtxRot(local, spark->rot.x, spark->rot.y, spark->rot.z);
            mtxTransCat(local, spark->pos.x, spark->pos.y, spark->pos.z);
            mtxScaleCat(local, 1.5f, 1.5f, 1.5f);
            PSMTXConcat(*mtxP, local, local);
            Hu3DModelObjPtrDraw(lbl_1_bss_C40.modelId, obj, local);
            for (j = 0, mat = hsf->material; j < hsf->materialNum; j++, mat++) {
                mat->color[0] = spark->color.r;
                mat->color[1] = spark->color.g;
                mat->color[2] = spark->color.b;
            }
        }
    }
}

static void fn_1_24F14(void)
{
    s32 i;
    SdEndSpark *spark;

    if (lbl_1_bss_C40.count != 0) {
        for (i = 0; i < 0x32; i++) {
            spark = &lbl_1_bss_C4C[i];
            if (spark->active != 0) {
                if (spark->landed != 0) {
                    spark->timer++;
                    if (spark->timer > 3) {
                        spark->landed = spark->active = 0;
                        lbl_1_bss_C40.count--;
                    }
                } else {
                    PSVECAdd(&spark->pos, &spark->vel, &spark->pos);
                    PSVECAdd(&spark->rot, &spark->rotVel, &spark->rot);
                    if (spark->pos.y <= lbl_1_bss_C40.groundY) {
                        spark->pos.y = lbl_1_bss_C40.groundY;
                        spark->rot.x = -90.0f;
                        spark->rot.z = 0.0f;
                        spark->landed = 1;
                    }
                }
            }
        }
    }
}

static void fn_1_25040(void)
{
    s32 i;

    lbl_1_bss_C40.modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD001E, 0x10000000, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_C40.modelId, 1);
    Hu3DModelAttrSet(lbl_1_bss_C40.modelId, 1);
    lbl_1_bss_C40.hookId = Hu3DHookFuncCreate(fn_1_24DC0);
    Hu3DModelCameraSet(lbl_1_bss_C40.hookId, 5);
    Hu3DModelLayerSet(lbl_1_bss_C40.hookId, 1);
    lbl_1_bss_C40.groundY = 0.1f;
    lbl_1_bss_C40.count = 0;
    for (i = 0; i < 0x32; i++) {
        lbl_1_bss_C4C[i].active = 0;
        lbl_1_bss_C4C[i].landed = 0;
    }
}

static void fn_1_2515C(void)
{
    Hu3DModelKill(lbl_1_bss_C40.modelId);
    Hu3DModelKill(lbl_1_bss_C40.hookId);
}

static void fn_1_25198(float *pos, s32 num)
{
    s32 made;
    s32 i;
    SdEndSpark *spark;
    float angX;
    float angY;
    float dist;

    made = 0;
    for (i = 0; i < 0x32; i++) {
        if (made == num) {
            break;
        }
        spark = &lbl_1_bss_C4C[i];
        if (spark->active == 0) {
            spark->active = 1;
            made++;
            lbl_1_bss_C40.count++;
            dist = (float)frandmod(0x3A98) / 100.0f;
            angX = frandmod(0x168);
            angY = frandmod(0x168);
            spark->pos.x = pos[0] + dist * (sin(M_PI * angY / 180.0) * cos(M_PI * angX / 180.0));
            spark->pos.y = pos[1] + dist * -sin(M_PI * angX / 180.0);
            spark->pos.z = pos[2] + dist * (cos(M_PI * angY / 180.0) * cos(M_PI * angX / 180.0));
            spark->vel.x = 0.8f * (((float)frandmod(0xC9) - 100.0) / 100.0);
            spark->vel.y = -6.5f * ((float)frandmod(0x64) / 100.0f);
            if (spark->vel.y > -2.6000001f) {
                spark->vel.y = -2.6000001f;
            }
            spark->vel.z = 0.5 * (((float)frandmod(0xC9) - 100.0) / 100.0);
            spark->rot.x = spark->rot.y = spark->rot.z = 0.0f;
            spark->rotVel.x = 14.0 * (((float)frandmod(0xC9) - 100.0) / 100.0);
            spark->rotVel.y = 14.0 * (((float)frandmod(0xC9) - 100.0) / 100.0);
            spark->rotVel.z = 14.0 * (((float)frandmod(0xC9) - 100.0) / 100.0);
            spark->color = lbl_1_data_216E[frandmod(4)];
            spark->timer = 0;
        }
    }
}

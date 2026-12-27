// The real math.h instantiates sqrtf's static consts (0.5, 3.0) as extra rodata that the original does not have,
// so this unit declares its own math subset (same code, literals instead of statics).
#ifdef TARGET_PC
#include <math.h>
#ifndef M_PI
#define M_PI 3.141592653589793
#endif
#else
#define _MATH_H
#define M_PI 3.141592653589793

extern int __float_nan[];
extern int __float_huge[];
extern int __double_huge[];

#define INFINITY (*(float*)__float_huge)
#define NAN      (*(float*)__float_nan)
#define HUGE_VAL (*(double*)__double_huge)

#pragma cplusplus on

extern inline float sqrtf(float x)
{
    volatile float y;
    if (x > 0.0f)
    {
        double guess = __frsqrte((double)x);
        guess = .5*guess*(3.0 - guess*guess*x);
        guess = .5*guess*(3.0 - guess*guess*x);
        guess = .5*guess*(3.0 - guess*guess*x);
        y = (float)(x*guess);
        return y ;
    }
    return x;
}

extern inline double sqrt(double x)
{
    if(x > 0.0)
    {
        double guess = __frsqrte(x);
        guess = .5*guess*(3.0 - guess*guess*x);
        guess = .5*guess*(3.0 - guess*guess*x);
        guess = .5*guess*(3.0 - guess*guess*x);
        guess = .5*guess*(3.0 - guess*guess*x);
        return x*guess ;
    }
    else if ( x == 0 )
        return 0;
    else if ( x )
        return NAN;

    return INFINITY;
}

#pragma cplusplus reset
#endif

double cos(double x);
double sin(double x);
double fmod(double x, double y);
double atan2(double y, double x);

#include <humath.h>

#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/timer.h"

#include "datadir_enum.h"

#include "REL/m508Dll.h"

#ifndef __MWERKS__
#include "game/audio.h"
#endif

#define M508_DATA(n) DATANUM(DATA_m508, n) // data number in the m508 data dir

typedef struct M508Point_s {
    int unk0;
    float unk4;
    float unk8;
    float unkC;
} M508Point;

typedef struct M508CharaWork_s {
    int pickedF;
    int pick;
} M508CharaWork;

typedef struct M508ScoreWork_s {
    s16 grp;
    s16 spr[7];
    float x;
    float y;
    int score;
    s16 scoreWin;
} M508ScoreWork;

static const s16 lbl_1_rodata_C4[4] = { 0x28, 0x38, 0x48, 0x58 };
static const s32 lbl_1_rodata_CC[3] = { 0x43, 0x44, 0x42 };
#define M508_CHARMOT(dir) { 0x##dir##0006, 0x##dir##0031, 0x##dir##003B, 0x##dir##003C, 0x##dir##003D, \
    0x##dir##0046, 0x##dir##0047, 0x##dir##0048, 0x##dir##0049 }
static const s32 lbl_1_rodata_4FC[13][9] = {
    M508_CHARMOT(8C), M508_CHARMOT(33), M508_CHARMOT(B7), M508_CHARMOT(ED), M508_CHARMOT(E6),
    M508_CHARMOT(17), M508_CHARMOT(E0), M508_CHARMOT(2D), M508_CHARMOT(C9), M508_CHARMOT(B0),
    M508_CHARMOT(B0), M508_CHARMOT(B0), M508_CHARMOT(B0),
};
static const s32 lbl_1_rodata_6D0[4] = { 10, 40, 60, 85 };
static const s32 lbl_1_rodata_6F0[13] = { 0x960000, 0x960001, 0x960002, 0x960003, 0x960004, 0x960006, 0x960007,
    0x960008, 0x960009, 0x96000A, 0x96000B, 0x96000C, 0x96000D };

static s32 lbl_1_bss_0;
static s32 lbl_1_bss_4;
static M508Model *lbl_1_bss_8[5];
static M508Model *lbl_1_bss_1C[6];
static M508Task *lbl_1_bss_34[4];
static M508Model *lbl_1_bss_44[6][4];
static M508Chara *lbl_1_bss_A4[4];
static M508Model *lbl_1_bss_B4[5];
static M508Model *lbl_1_bss_C8[5];
static M508Model *lbl_1_bss_DC;
static M508Model *lbl_1_bss_E0;
static M508Model *lbl_1_bss_E4;
static M508Model *lbl_1_bss_E8;
static M508Task *lbl_1_bss_EC;
static M508_CAMERA *lbl_1_bss_F0;
static s32 lbl_1_bss_F4[4];
static s32 lbl_1_bss_104;
static s32 lbl_1_bss_108;
static s32 lbl_1_bss_10C;
static s32 lbl_1_bss_110;
static M508Point lbl_1_bss_114[5];

// ---- library (m508lib.inc) ----
void fn_1_8D30(M508_CAMERA *camera);
void fn_1_926C(M508_CAMERA *camera);
void fn_1_8C70(M508_CAMERA *camera);
M508_STEP *fn_1_7848(int prio, u32 stackSize, int funcNum, M508_STEP_FUNC *funcs);
void fn_1_797C(M508_STEP *step);
void fn_1_79BC(void);
void fn_1_7A24(void);
M508_MODEL *fn_1_7A3C(int prio, u32 stackSize, int mdlData, int motNum, int *motData, int funcNum, M508_STEP_FUNC *funcs);
void fn_1_7CC0(M508_MODEL *model);
void fn_1_7D60(M508_MODEL *model, float x, float y, float z);
void fn_1_7DB4(M508_MODEL *model, float *x, float *y, float *z);
void fn_1_7DF4(M508_MODEL *model, float x, float y, float z);
void fn_1_7E48(M508_MODEL *model, float *x, float *y, float *z);
void fn_1_7E88(M508_MODEL *model, float x, float y, float z);
void fn_1_7EDC(M508_MODEL *model, float *x, float *y, float *z);
void fn_1_7F1C(M508_MODEL *model, float tpLvl);
float fn_1_7F58(M508_MODEL *model);
void fn_1_7F60(M508_MODEL *model);
void fn_1_7F9C(M508_MODEL *model);
int fn_1_7FD8(M508_MODEL *model);
void fn_1_7FE0(M508_MODEL *model, int time);
void fn_1_803C(M508_MODEL *model, int loopF);
void fn_1_80B4(M508_MODEL *model);
int fn_1_80EC(M508_MODEL *model);
void fn_1_8290(M508_MODEL *model, char *objName, M508_MODEL *hookModel);
void fn_1_82D8(M508_MODEL *model);
M508_CHAR *fn_1_8308(int prio, u32 stackSize, int playerNo, int motNum, int *motData, int funcNum, M508_STEP_FUNC *funcs, s16 model);
M508_CAMERA *fn_1_86F0(s16 cameraBit);
void fn_1_8918(void);
void fn_1_8E28(M508_CAMERA *camera, HuVecF *center, HuVecF *rot, float *zoom, int speed);
void fn_1_95D8(M508_CAMERA *camera, float fov, float near, float far, float aspect);
void fn_1_9B3C(int time, int waitF);
void fn_1_9B98(int time, int waitF);
void fn_1_9BF4(int time);
void fn_1_9C80(int time);

// ---- game code ----
void ObjectSetup(void);
void fn_1_538(void);
M508_STEP *fn_1_5B0(void);
void fn_1_6FC(M508_STEP *task);
void fn_1_A3C(M508_STEP *task);
void fn_1_10D4(M508_STEP *task);
void fn_1_15B4(M508_STEP *task);
void fn_1_1BB4(void);
M508_MODEL *fn_1_1D88(void);
M508_MODEL *fn_1_1E64(void);
M508_MODEL *fn_1_1F34(void);
void fn_1_1FD0(M508_MODEL *obj);
void fn_1_1FDC(M508_MODEL *obj);
void fn_1_2084(M508_MODEL *obj, int animNo);
void fn_1_20A8(M508_MODEL *obj);
void fn_1_21C8(M508_MODEL *obj, int id);
M508_MODEL *fn_1_2260(void);
void fn_1_22C0(M508_MODEL *obj);
void fn_1_2388(M508_MODEL *obj);
void fn_1_2394(M508_MODEL *obj);
M508_MODEL *fn_1_24DC(void);
void fn_1_25B4(M508_MODEL *obj);
void fn_1_265C(M508_MODEL *obj, int motIdx, float rotSpeed, float shiftStart, float shiftSpeed);
void fn_1_268C(M508_MODEL *obj);
void fn_1_2838(M508_MODEL *obj);
void fn_1_2844(M508_MODEL *obj);
void fn_1_2C7C(M508_MODEL *obj);
void fn_1_2C88(M508_MODEL *obj);
void fn_1_2F80(M508_MODEL *obj);
f32 fn_1_2F8C(f32 from, f32 to, f32 t);
void fn_1_3090(M508_MODEL *obj);
void fn_1_33D8(M508_MODEL *obj);
void fn_1_33E4(M508_MODEL *obj);
M508_MODEL *fn_1_37E0(s32 no);
void fn_1_38CC(M508_MODEL *obj, float x, float y, float z);
M508_CHAR *fn_1_3958(s32 player);
void fn_1_3A44(M508_CHAR *obj);
void fn_1_3B98(M508_CHAR *obj);
void fn_1_4150(M508_CHAR *obj);
void fn_1_415C(M508_CHAR *obj);
void fn_1_4380(M508_CHAR *obj);
s32 fn_1_4654(M508_CHAR *obj);
void fn_1_469C(M508_CHAR *obj);
void fn_1_46A8(M508_CHAR *obj);
void fn_1_4790(M508_CHAR *obj);
void fn_1_479C(M508_CHAR *obj);
void fn_1_4884(M508_CHAR *obj);
void fn_1_4890(M508_CHAR *obj);
void fn_1_49EC(M508_CHAR *obj);
void fn_1_49F8(M508_CHAR *obj);
M508_STEP *fn_1_4B54(s32 player);
void fn_1_4F48(M508_STEP *task, float x, float y);
void fn_1_4FA8(M508_STEP *task);
void fn_1_5010(M508_STEP *task);
void fn_1_5084(M508_STEP *task);
void fn_1_512C(M508_STEP *task);
void fn_1_5164(M508_STEP *task);
M508_MODEL *fn_1_5394(s32 no);
M508_MODEL *fn_1_5414(int unused);
void fn_1_5470(M508_MODEL *obj);
void fn_1_5518(M508_MODEL *obj);
void fn_1_5524(M508_MODEL *obj);
M508_MODEL *fn_1_5758(s32 no);
void fn_1_57D4(M508_MODEL *obj);
void fn_1_57E0(M508_MODEL *obj);
void fn_1_58B8(M508_MODEL *obj);
void fn_1_58C4(M508_MODEL *obj);
void fn_1_5C7C(s32 playerNo, s32 type, s32 time);

static void (*lbl_1_data_0[3])(M508_CAMERA *camera) = {
    fn_1_8D30,
    fn_1_926C,
    fn_1_8C70,
};
static s32 lbl_1_data_C = -1;

// Helper library (inline functions: emitted after the game code, inlined into it)
#include "REL/m508Dll/m508lib.inc"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

int _prolog(void) {
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void) {
    s32 i;
    s32 j;
    s32 k;

    omGameSysInit(omInitObjMan(1, 0x2000));
    lbl_1_bss_F0 = fn_1_86F0(1);
    lbl_1_bss_F0->mode = 2;
    fn_1_95D8(lbl_1_bss_F0, 40.0f, 10.0f, 8000.0f, 1.2f);
    lbl_1_bss_E8 = fn_1_5414(0);
    lbl_1_bss_EC = fn_1_5B0();
    lbl_1_bss_EC->step = 1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_F4[i] = 0;
    }
    lbl_1_bss_E4 = fn_1_1D88();
    lbl_1_bss_E0 = fn_1_1F34();
    lbl_1_bss_DC = fn_1_1E64();
    fn_1_7F60(lbl_1_bss_DC);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_C8[i] = fn_1_2260();
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_B4[i] = fn_1_37E0(i);
    }
    for (k = 0; k < 4; k++) {
        lbl_1_bss_A4[k] = fn_1_3958(k);
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_8[i] = fn_1_24DC();
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 6; j++) {
            lbl_1_bss_44[j][i] = fn_1_5394(j);
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_34[i] = fn_1_4B54(i);
        fn_1_5010(lbl_1_bss_34[i]);
    }
    for (i = 0; i < 6; i++) {
        lbl_1_bss_1C[i] = fn_1_5758(i);
    }
    HuPrcChildCreate(fn_1_538, 0xFFF, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_538(void) {
    while (omSysExitReq == 0) {
        HuPrcVSleep();
    }
    HuAudFadeOut(1000);
    fn_1_9B98(60, 1);
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

M508Task *fn_1_5B0(void) {
    static M508TaskFunc lbl_1_data_10[5] = { NULL, (M508TaskFunc)fn_1_6FC, (M508TaskFunc)fn_1_A3C, (M508TaskFunc)fn_1_10D4,
        (M508TaskFunc)fn_1_15B4 };

    return fn_1_7848(0x1000, 0x2000, 5, lbl_1_data_10);
}

void fn_1_6FC(M508Task *task) {
    s32 i;
    M508Model *obj;
    M508Model *obj2;
    M508Model *obj3;
    M508Model *obj4;
    static const float pos[4][2] = { { 70.0f, 58.0f }, { 190.0f, 58.0f }, { 388.0f, 58.0f }, { 508.0f, 58.0f } };

    obj = (M508Model *)lbl_1_bss_E4;
    fn_1_7D60(obj, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < 5; i++) {
        obj2 = lbl_1_bss_C8[i];
        fn_1_7D60(obj2, -500.0f + 250.0f * i, 250.0f, -450.0f);
    }
    for (i = 0; i < 5; i++) {
        fn_1_38CC(lbl_1_bss_B4[i], -500.0f + 250.0f * i, 250.0f, -450.0f);
    }
    for (i = 0; i < 4; i++) {
        obj3 = (M508Model *)lbl_1_bss_A4[i];
        fn_1_7D60(obj3, -300.0f + 200.0f * i, 0.0f, 0.0f);
        fn_1_4150(lbl_1_bss_A4[i]);
    }
    for (i = 0; i < 5; i++) {
        obj4 = lbl_1_bss_8[i];
        fn_1_7D60(obj4, -500.0f + 250.0f * i, 0.0f, -450.0f);
    }
    for (i = 0; i < 4; i++) {
        fn_1_4F48(lbl_1_bss_34[i], pos[i][0], pos[i][1]);
    }
    lbl_1_bss_EC->step = 2;
}

void fn_1_A3C(M508Task *task) {
    s16 light;
    s32 i;
    s32 j;
    static const struct {
        Vec center;
        Vec rot;
        float zoom;
    } cam = { { 0.0f, 579.0f, -1070.79f }, { 11.6f, -0.1f, 7.0f }, 2202.3f };
    static const Vec lightPos = { 0.0f, 500.0f, 1000.0f };
    static const Vec lightAim = { 0.0f, 0.0f, -300.0f };
    static const GXColor lightCol = { 255, 255, 255, 255 };

    light = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(light, (Vec *)&lightPos, (Vec *)&lightAim);
    Hu3DGLightColorSet(light, lightCol.r, lightCol.g, lightCol.b, lightCol.a);
    Hu3DGLightStaticSet(light, 1);
    lbl_1_bss_F0->mode = 2;
    fn_1_5518(lbl_1_bss_E8);
    fn_1_58B8(lbl_1_bss_1C[0]);
    fn_1_2084(lbl_1_bss_E0, 0);
    lbl_1_data_C = HuAudFXPlay(0x39A);
    fn_1_9B3C(60, 1);
    HuPrcSleep(0x81);
    WipeCreate(2, 0x81, 60);
    fn_1_8E28(lbl_1_bss_F0, (Vec *)&cam.center, (Vec *)&cam.rot, (float *)&cam.zoom, 0);
    HuPrcSleep(0);
    WipeCreate(1, 0x81, 30);
    fn_1_2084(lbl_1_bss_E0, 5);
    lbl_1_bss_4 = HuAudSStreamPlay((s16)lbl_1_rodata_CC[0]);
    fn_1_9BF4(120);
    fn_1_1FD0(lbl_1_bss_E0);
    for (i = 0; i < 5; i++) {
        fn_1_2388(lbl_1_bss_C8[i]);
    }
    HuPrcSleep(0x13);
    HuAudFXStop(lbl_1_data_C);
    task->step = 4;
}

void fn_1_10D4(M508Task *task) {
    s32 i;
    s32 j;
    s32 maxScore;
    s32 num;
    s32 winnerNum;
    s32 winner[4];
    s32 perfectF = 0;
    GAMEMESID mesId;

    fn_1_58B8(lbl_1_bss_1C[1]);
    fn_1_2084(lbl_1_bss_E0, 4);
    HuAudFXStop(lbl_1_data_C);
    fn_1_9C80(-1);
    maxScore = 0;
    for (i = 0; i < 4; i++) {
        if (maxScore < lbl_1_bss_F4[i]) {
            maxScore = lbl_1_bss_F4[i];
        }
    }
    num = 0;
    for (i = 0; i < 4; i++) {
        if (maxScore == lbl_1_bss_F4[i]) {
            num++;
        }
    }
    if (i == num && maxScore == 0) {
        HuAudJinglePlay(0x7B);
        HuPrcSleep(0);
        mesId = GameMesCreate(2, 2);
        CharLoseVoicePlay(lbl_1_bss_A4[0]->charNo, lbl_1_bss_A4[1]->charNo, lbl_1_bss_A4[2]->charNo, lbl_1_bss_A4[3]->charNo);
        for (i = 0; i < 4; i++) {
            CharModelVoicePanSet(lbl_1_bss_A4[i]->charNo, lbl_1_rodata_C4[i]);
            fn_1_49EC(lbl_1_bss_A4[i]);
        }
        for (i = 0; i < 5; i++) {
            HuAudFXPlay(0x68E);
            fn_1_2C7C(lbl_1_bss_8[i]);
            HuPrcSleep(9);
        }
        HuPrcSleep(0xA9);
    } else {
        winnerNum = 0;
        for (i = 0; i < 4; i++) {
            if (maxScore == lbl_1_bss_F4[i]) {
                winner[winnerNum++] = lbl_1_bss_A4[i]->charNo;
                GwPlayer[i].mgCoin = 10;
                fn_1_4884(lbl_1_bss_A4[i]);
            } else {
                fn_1_49EC(lbl_1_bss_A4[i]);
            }
        }
        while (winnerNum < i) {
            winner[winnerNum] = -1;
            winnerNum++;
        }
        HuAudJinglePlay(0x79);
        HuPrcSleep(0);
        mesId = GameMesCreate(4, 3, winner[0], winner[1], winner[2], winner[3]);
        lbl_1_data_C = HuAudFXPlay(0x39A);
        perfectF = 0;
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_F4[i] == 3) {
                num = 0;
                for (j = 0; j < 4; j++) {
                    if (j != i && lbl_1_bss_F4[j] == 0) {
                        num++;
                    }
                }
                if (num == 3) {
                    perfectF = 1;
                    break;
                }
            }
        }
        if (perfectF != 0) {
            for (i = 0; i < 5; i++) {
                fn_1_33D8(lbl_1_bss_8[i]);
                HuPrcSleep(9);
            }
            HuPrcSleep(0xA9);
        } else {
            for (i = 0; i < 5; i++) {
                fn_1_265C(lbl_1_bss_8[i], lbl_1_bss_114[lbl_1_bss_110].unk0, 0.0f, 0.0f, 1.0f);
            }
            HuPrcSleep(0xD1);
        }
    }
    HuAudFadeOut(1000);
    fn_1_9B98(60, 1);
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_15B4(M508Task *task) {
    s32 round;
    s32 i;
    f32 z;
    f32 y;
    f32 x;
    MGTIMER *timer;
    M508Model *obj;

    timer = MgTimerCreate(0);
    MgTimerPosSet(timer, 288.0f, 64.0f);
    for (round = 0; round < 3;) {
        lbl_1_bss_104 = round;
        if (round > 0) {
            for (i = 0; i < 4; i++) {
                lbl_1_bss_A4[i]->step =2;
            }
        }
        fn_1_1BB4();
        HuAudFXPlay(0x688);
        for (i = 0; i < 5; i++) {
            fn_1_2838(lbl_1_bss_8[i]);
        }
        HuPrcSleep(0x2D);
        for (i = 0; i < 5; i++) {
            fn_1_265C(lbl_1_bss_8[i], lbl_1_bss_114[i].unk0, lbl_1_bss_114[i].unk4, lbl_1_bss_114[i].unk8, lbl_1_bss_114[i].unkC);
        }
        fn_1_2084(lbl_1_bss_E0, lbl_1_bss_104 + 1);
        fn_1_58B8(lbl_1_bss_1C[round + 2]);
        MgTimerParamSet(timer, 300, 0, 0);
        MgTimerModeOnSet(timer, 1);
        for (i = 0; i < 4; i++) {
            fn_1_4FA8(lbl_1_bss_34[i]);
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_A4[i]->step =1;
        }
        lbl_1_bss_0 = 0;
        while (1) {
            if (MgTimerDoneCheck(timer) != 0) {
                break;
            }
            if (lbl_1_bss_0 >= 4) {
                if (timer->stopF == 0) {
                    timer->stopF = 1;
                    timer->mode = 1;
                }
                break;
            }
            HuPrcSleep(0);
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_A4[i]->step =3;
        }
        HuPrcSleep(0x3B);
        for (i = 0; i < 5; i++) {
            fn_1_2F80(lbl_1_bss_8[i]);
        }
        HuAudSStreamFadeOut(lbl_1_bss_4, 2000);
        fn_1_2084(lbl_1_bss_E0, 5);
        HuPrcSleep(0x77);
        lbl_1_bss_1C[round + 2]->step =0;
        fn_1_1FD0(lbl_1_bss_E0);
        for (i = 0; i < 5; i++) {
            fn_1_265C(lbl_1_bss_8[i], lbl_1_bss_114[i].unk0, 0.0f, 0.0f, 1.0f);
        }
        HuAudFXPlay(0x68D);
        obj = lbl_1_bss_8[lbl_1_bss_110];
        fn_1_7DB4(obj, &x, &y, &z);
        fn_1_7D60(lbl_1_bss_1C[5], x, y, z);
        fn_1_58B8(lbl_1_bss_1C[5]);
        lbl_1_data_C = HuAudFXPlay(0x39A);
        for (i = 0; i < 4; i++) {
            if (fn_1_4654(lbl_1_bss_A4[i]) != 0) {
                fn_1_469C(lbl_1_bss_A4[i]);
                fn_1_512C(lbl_1_bss_34[i]);
                lbl_1_bss_F4[i]++;
            } else {
                fn_1_4790(lbl_1_bss_A4[i]);
            }
        }
        HuPrcSleep(0x77);
        if (round == 2) {
            break;
        }
        HuAudFXStop(lbl_1_data_C);
        fn_1_2084(lbl_1_bss_E0, 5);
        fn_1_57D4(lbl_1_bss_1C[5]);
        HuAudFXPlay(0x68E);
        for (i = 0; i < 5; i++) {
            fn_1_2C7C(lbl_1_bss_8[i]);
        }
        lbl_1_bss_4 = HuAudSStreamPlay((s16)lbl_1_rodata_CC[++round]);
        HuPrcSleep(0x77);
    }
    MgTimerKill(timer);
    task->step = 3;
}

void fn_1_1BB4(void) {
    s32 a;
    s32 b;
    s32 i;
    static const s32 tbl150[3][4] = { { 4, 6, 3, 6 }, { 1, 2, 3, 4 }, { 1, 5, 0, 4 } };
    static const s32 tbl180[3][2] = { { 0, 2 }, { 3, 4 }, { 1, 5 } };
    static const float tbl198[3][2] = { { 2.0f, -2.0f }, { 1.0f, -1.0f }, { 3.0f, -3.0f } };
    static const float tbl1B0[3] = { 1.0f, 0.4f, 2.0f };

    a = tbl180[lbl_1_bss_104][frandmod(2)];
    do {
        b = tbl150[lbl_1_bss_104][frandmod(4)];
    } while (a == b);
    lbl_1_bss_110 = frandmod(5);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_114[i].unk0 = b;
        lbl_1_bss_114[i].unk4 = tbl198[lbl_1_bss_104][frandmod(2)];
        lbl_1_bss_114[i].unk8 = (s32)frandmod(30);
        lbl_1_bss_114[i].unkC = tbl1B0[lbl_1_bss_104];
    }
    lbl_1_bss_114[lbl_1_bss_110].unk0 = a;
    lbl_1_bss_10C = a;
    lbl_1_bss_108 = b;
}

typedef struct M508LightWork_s {
    s16 light;
} M508LightWork;

typedef struct M508AnimWork_s {
    int unk0;
    int animNo;
} M508AnimWork;

typedef struct M508Anim_s {
    int id;
    int wait;
} M508Anim;

M508Model *fn_1_1D88(void) {
    M508Model *obj;
    M508LightWork *work;
    s16 modelId;
    static M508TaskFunc tbl[1] = { NULL };
    static const Vec lightPos = { 0.0f, 1000.0f, 800.0f };
    static const Vec lightAim = { 0.0f, 0.0f, -400.0f };
    static const GXColor lightCol = { 255, 255, 255, 255 };

    obj = fn_1_7A3C(0x1000, 0x2000, M508_DATA(0xB), 0, NULL, 1, tbl);
    work = (M508LightWork *)obj->pad18;
    work->light = Hu3DLLightCreateV(obj->mdlId, (Vec *)&lightPos, (Vec *)&lightAim, (GXColor *)&lightCol);
    Hu3DLLightInfinitytSet(obj->mdlId, work->light);
    fn_1_7F60(obj);
    fn_1_803C(obj, 1);
    return obj;
}

void fn_1_1E58(M508Model *obj) {
    obj->step = 0;
}

M508Model *fn_1_1E64(void) {
    M508Model *obj;
    M508LightWork *work;
    s16 modelId;
    static M508TaskFunc tbl[1] = { NULL };
    static const Vec lightPos = { 0.0f, 1000.0f, 800.0f };
    static const Vec lightAim = { 0.0f, 0.0f, -600.0f };
    static const GXColor lightCol = { 255, 255, 255, 255 };

    obj = fn_1_7A3C(0x1000, 0x2000, M508_DATA(0x1F), 0, NULL, 1, tbl);
    work = (M508LightWork *)obj->pad18;
    work->light = Hu3DLLightCreateV(obj->mdlId, (Vec *)&lightPos, (Vec *)&lightAim, (GXColor *)&lightCol);
    Hu3DLLightInfinitytSet(obj->mdlId, work->light);
    fn_1_7F60(obj);
    fn_1_803C(obj, 1);
    return obj;
}

M508Model *fn_1_1F34(void) {
    M508Model *obj;
    M508AnimWork *work;
    static M508TaskFunc tbl[2] = { (M508TaskFunc)fn_1_1FDC, (M508TaskFunc)fn_1_20A8 };

    obj = fn_1_7A3C(0x1000, 0x2000, M508_DATA(0xC), 0, NULL, 2, tbl);
    work = (M508AnimWork *)obj->pad18;
    fn_1_7F60(obj);
    fn_1_803C(obj, 1);
    return obj;
}

void fn_1_1FD0(M508Model *obj) {
    obj->step = 0;
}

void fn_1_1FDC(M508Model *obj) {
    while (1) {
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_2084(M508Model *obj, int animNo) {
    M508AnimWork *work = (M508AnimWork *)obj->pad18;
    work->animNo = animNo;
    obj->step = 1;
}

void fn_1_20A8(M508Model *obj) {
    M508AnimWork *work = (M508AnimWork *)obj->pad18;
    int idx = 0;
    int wait = 0;
    int id;
    static const M508Anim tbl[6][10] = {
        { { 1, 10 }, { 2, 10 }, { 3, 10 }, { 4, 10 }, { 255, 10 } },
        { { 1, 30 }, { 0, 4 }, { 2, 30 }, { 0, 4 }, { 255, 10 } },
        { { 2, 60 }, { 0, 30 }, { 3, 60 }, { 0, 30 }, { 255, 10 } },
        { { 1, 10 }, { 3, 10 }, { 1, 10 }, { 2, 10 }, { 255, 10 } },
        { { 0, 15 }, { 1, 15 }, { 2, 15 }, { 3, 15 }, { 4, 15 }, { 255, 10 } },
        { { 0, 90 }, { 255, 60 } },
    };

    while (1) {
        if (wait > 0) {
            wait--;
        } else {
            while (1) {
#ifdef TARGET_PC /* the place in the list stays when the list changes, and may be behind the end of a shorter one: the last list ran out of the table */
                if (work->animNo * 10 + idx >= 60) {
                    idx = 0;
                }
#endif
                id = tbl[work->animNo][idx].id;
                wait = tbl[work->animNo][idx].wait;
                if (id == 0xFF) {
                    idx = 0;
                    continue;
                }
                break;
            }
            idx++;
            fn_1_21C8(obj, id);
        }
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_21C8(M508Model *obj, int id) {
    static const float range[5][2] = { { 0.0f, 1.0f }, { 10.0f, 19.0f }, { 20.0f, 29.0f }, { 30.0f, 39.0f }, { 40.0f, 49.0f } };

    Hu3DModelAttrReset(obj->mdlId, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrReset(obj->mdlId, HU3D_MOTATTR_LOOP);
    Hu3DMotionStartEndSet(obj->mdlId, range[id][0], range[id][1]);
    Hu3DMotionTimeSet(obj->mdlId, 0.0f);
}

M508Model *fn_1_2260(void) {
    static M508TaskFunc tbl[2] = { (M508TaskFunc)fn_1_22C0, (M508TaskFunc)fn_1_2394 };

    M508Model *obj;

    obj = fn_1_7A3C(0x1000, 0x2000, M508_DATA(0x20), 0, NULL, 2, tbl);
    return obj;
}

void fn_1_22B4(M508Model *obj) {
    obj->step = 0;
}

void fn_1_22C0(M508Model *obj) {
    fn_1_7F9C(obj);
    while (1) {
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_2388(M508Model *obj) {
    obj->step = 1;
}

void fn_1_2394(M508Model *obj) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_1_5C7C(i, 2, 40);
    }
    HuAudFXPlay(0x687);
    fn_1_7F60(obj);
    fn_1_803C(obj, 0);
    fn_1_7FE0(obj, 0);
    while (fn_1_80EC(obj) != 0) {
        M508_SLEEP(M508Model, 1);
    }
    obj->step = 0;
}

typedef struct M508ActorWork_s {
    int motIdx;
    float rotSpeed;
    float shiftStart;
    float shiftSpeed;
    s16 light;
} M508ActorWork;

M508Model *fn_1_24DC(void) {
    M508Model *obj;
    M508ActorWork *work;
    static const int motData[9] = { M508_DATA(1), M508_DATA(2), M508_DATA(3), M508_DATA(4), M508_DATA(5),
        M508_DATA(6), M508_DATA(7), M508_DATA(8), M508_DATA(9) };
    static M508TaskFunc tbl[6] = { (M508TaskFunc)fn_1_25B4, (M508TaskFunc)fn_1_268C, (M508TaskFunc)fn_1_2844,
        (M508TaskFunc)fn_1_2C88, (M508TaskFunc)fn_1_3090, (M508TaskFunc)fn_1_33E4 };

    static const Vec lightPos = { 0.0f, 1000.0f, 800.0f };
    static const Vec lightAim = { 0.0f, 0.0f, -400.0f };
    static const GXColor lightCol = { 255, 255, 255, 255 };

    obj = fn_1_7A3C(0x1000, 0x2000, M508_DATA(0), 9, (int *)motData, 6, tbl);
    work = (M508ActorWork *)obj->pad18;
    work->motIdx = 0;
    work->light = Hu3DLLightCreateV(obj->mdlId, (Vec *)&lightPos, (Vec *)&lightAim, (GXColor *)&lightCol);
    Hu3DLLightInfinitytSet(obj->mdlId, work->light);
    obj->motNo = 0;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[0], 0.0f, 8.0f, 0);
    return obj;
}

void fn_1_25A8(M508Model *obj) {
    obj->step = 0;
}

void fn_1_25B4(M508Model *obj) {
    while (1) {
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_265C(M508Model *obj, int motIdx, float rotSpeed, float shiftStart, float shiftSpeed) {
    M508ActorWork *work = (M508ActorWork *)obj->pad18;
    work->motIdx = motIdx;
    work->rotSpeed = rotSpeed;
    work->shiftStart = shiftStart;
    work->shiftSpeed = shiftSpeed;
    obj->step = 1;
}

void fn_1_268C(M508Model *obj) {
    M508ActorWork *work = (M508ActorWork *)obj->pad18;
    float x;
    float y;
    float z;
    static const int motTbl[7] = { 1, 2, 3, 4, 5, 6, 7 };

    Hu3DMotionShiftSet(obj->mdlId, obj->motId[motTbl[work->motIdx]], work->shiftStart, 16.0f, HU3D_MOTATTR_SHIFT_LOOP);
    Hu3DMotionShiftSpeedSet(obj->mdlId, work->shiftSpeed);
    fn_1_7E48(obj, &x, &y, &z);
    while (1) {
        y += work->rotSpeed;
        fn_1_7DF4(obj, x, y, z);
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_2838(M508Model *obj) {
    obj->step = 2;
}

void fn_1_2844(M508Model *obj) {
    float rx;
    float ry;
    float rz;
    float x;
    float y;
    float z;
    float peak;
    float t;
    float s;
    s32 i;

    obj->motNo = 8;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[8], 0.0f, 8.0f, HU3D_MOTATTR_SHIFT_REV);
    Hu3DMotionShiftStartEndSet(obj->mdlId, 0.0f, 45.0f);
    fn_1_7E48(obj, &rx, &ry, &rz);
    ry = 45.0f * (s32)frandmod(8);
    fn_1_7DF4(obj, rx, ry, rz);
    fn_1_7DB4(obj, &x, &y, &z);
    peak = 410.0 + (410.0 - (410.0 * HuSin(90.0)));
    for (i = 0; i < 45; i++) {
        t = 0.022222223f * (i + 1);
        s = HuSin(90.0f * t);
        y = peak * (s * (s * s));
        fn_1_7D60(obj, x, y, z);
        fn_1_7E88(obj, t, t, t);
        M508_SLEEP(M508Model, 1);
    }
    fn_1_7E88(obj, 1.0f, 1.0f, 1.0f);
    fn_1_7D60(obj, x, 410.0f, z);
    obj->step = 0;
}

void fn_1_2C7C(M508Model *obj) {
    obj->step = 3;
}

void fn_1_2C88(M508Model *obj) {
    float x;
    float y;
    float z;
    float t;
    float s;
    s32 i;

    Hu3DMotionSpeedSet(obj->mdlId, 1.0f);
    obj->motNo = 8;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[8], 0.0f, 16.0f, 0);
    fn_1_7DB4(obj, &x, &y, &z);
    for (i = 0; i < 45; i++) {
        t = 0.022222223f * (i + 1);
        s = HuSin(90.0f * t);
        y = 410.0f - (410.0f * (s * (s * s)));
        fn_1_7D60(obj, x, y, z);
        fn_1_7E88(obj, 1.0f - t, 1.0f - t, 1.0f - t);
        M508_SLEEP(M508Model, 1);
    }
    fn_1_7D60(obj, x, 0.0f, z);
    obj->step = 0;
}

void fn_1_2F80(M508Model *obj) {
    obj->step = 4;
}

f32 fn_1_2F8C(f32 from, f32 to, f32 t) {
    f32 diff;
    f32 res;

    diff = fmod(to - from, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    res = fmod(from + (diff * t), 360.0);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

void fn_1_3090(M508Model *obj) {
    float x;
    float y;
    float z;
    float diff;
    float res;

    obj->motNo = 0;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[0], 9.0f, 9.0f, HU3D_MOTATTR_LOOP);
    fn_1_7E48(obj, &x, &y, &z);
    while (1) {
        y = fn_1_2F8C(y, 180.0 * (atan2(0.0, 2.0) / M_PI), 0.1f);
        fn_1_7DF4(obj, x, y, z);
        if (y < 1.0f && y > -1.0f) {
            break;
        }
        M508_SLEEP(M508Model, 1);
    }
    fn_1_7DF4(obj, 0.0f, 0.0f, 0.0f);
    obj->step = 0;
}

void fn_1_33D8(M508Model *obj) {
    obj->step = 5;
}

void fn_1_33E4(M508Model *obj) {
    float x;
    float y;
    float z;
    s32 i;
    s32 j;

    obj->motNo = 0;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    while (1) {
        fn_1_7DB4(obj, &x, &y, &z);
        for (i = 0; i < 10; i++) {
            y = 400.0 - (80.0 * HuSin(180.0f * (0.1f * (i + 1))));
            fn_1_7D60(obj, x, y, z);
            M508_SLEEP(M508Model, 1);
        }
        for (j = 0; j < 30; j++) {
            y = 400.0 + (200.0 * HuSin(180.0f * (0.033333335f * (j + 1))));
            fn_1_7D60(obj, x, y, z);
            M508_SLEEP(M508Model, 1);
        }
        fn_1_7D60(obj, x, 400.0f, z);
    }
}

typedef struct M508ItemWork_s {
    s16 model2;
    s16 light1;
    s16 light2;
} M508ItemWork;

M508Model *fn_1_37E0(s32 no) {
    M508Model *obj;
    M508ItemWork *work;
    static const int dataTbl[5] = { M508_DATA(0x15), M508_DATA(0x14), M508_DATA(0x17), M508_DATA(0x16), M508_DATA(0x18) };
    static const Vec lightPos = { 0.0f, 1000.0f, 800.0f };
    static const Vec lightAim = { 0.0f, 0.0f, -600.0f };
    static const GXColor lightCol = { 255, 255, 255, 255 };

    obj = fn_1_7A3C(0x1000, 0x2000, dataTbl[no], 0, NULL, 1, NULL);
    work = (M508ItemWork *)obj->pad18;
    work->model2 = Hu3DModelCreate(HuDataSelHeapReadNum(M508_DATA(0x13), 0x10000000, HEAP_MODEL));
    work->light1 = Hu3DLLightCreateV(obj->mdlId, (Vec *)&lightPos, (Vec *)&lightAim, (GXColor *)&lightCol);
    Hu3DLLightInfinitytSet(obj->mdlId, work->light1);
    work->light2 = Hu3DLLightCreateV(work->model2, (Vec *)&lightPos, (Vec *)&lightAim, (GXColor *)&lightCol);
    Hu3DLLightInfinitytSet(work->model2, work->light2);
    return obj;
}

void fn_1_38CC(M508Model *obj, float x, float y, float z) {
    M508ItemWork *work = (M508ItemWork *)obj->pad18;
    Hu3DModelPosSet(work->model2, x, y, z);
    fn_1_7D60(obj, x, y, z);
}

M508Chara *fn_1_3958(s32 player) {
    M508Chara *obj;
    M508CharaWork *work;
    static M508TaskFunc tbl[8] = { (M508TaskFunc)fn_1_3A44, (M508TaskFunc)fn_1_3B98, (M508TaskFunc)fn_1_415C, (M508TaskFunc)fn_1_4380,
        (M508TaskFunc)fn_1_46A8, (M508TaskFunc)fn_1_479C, (M508TaskFunc)fn_1_4890, (M508TaskFunc)fn_1_49F8 };

    obj = fn_1_8308(0x1000, 0x2800, player, 9, (int *)lbl_1_rodata_4FC, 8, tbl, 2);
    obj->motNo = 5;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[5], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    CharModelVoicePanSet(player, lbl_1_rodata_C4[player]);
    work = (M508CharaWork *)obj->pad18;
    work->pickedF = 0;
    work->pick = -1;
    obj->step = 0;
    return obj;
}

void fn_1_3A38(M508Chara *obj) {
    obj->step = 0;
}

void fn_1_3A44(M508Chara *obj) {
    M508Model *item;

    obj->motNo = 5;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[5], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    item = lbl_1_bss_44[0][obj->playerNo];
    fn_1_8290((M508Model *)obj, CharModelItemHookGet(obj->charNo, 2, 0), item);
    item = lbl_1_bss_44[0][obj->playerNo];
    fn_1_7F60(item);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

void fn_1_3B8C(M508Chara *obj) {
    obj->step = 1;
}

void fn_1_3B98(M508Chara *obj) {
    M508CharaWork *work = (M508CharaWork *)obj->pad18;
    M508Model *item;
    s32 sel;
    s16 pad;
    s32 time;
    s32 i;
    s32 k;

    if (work->pick != -1) {
        fn_1_82D8((M508Model *)obj);
        item = lbl_1_bss_44[work->pick][obj->playerNo];
        fn_1_7F9C(item);
    }
    item = lbl_1_bss_44[5][obj->playerNo];
    fn_1_8290((M508Model *)obj, CharModelItemHookGet(obj->charNo, 2, 0), item);
    item = lbl_1_bss_44[5][obj->playerNo];
    fn_1_7F60(item);
    work->pickedF = 0;
    work->pick = -1;
    if (obj->comF != 0) {
        sel = -1;
        while (sel == -1) {
            time = frandmod(120) + 30;
            M508_SLEEP(M508Chara, time);
            if ((s32)frandmod(100) < lbl_1_rodata_6D0[obj->dif]) {
                sel = lbl_1_bss_110;
            } else {
                sel = frandmod(5);
            }
            break;
        }
    } else {
        pad = obj->padNo;
        sel = -1;
        while (sel == -1) {
            if ((HuPadBtnDown[pad] & 0x200) != 0) {
                sel = 0;
            }
            if ((HuPadBtnDown[pad] & 0x100) != 0) {
                sel = 1;
            }
            if ((HuPadBtnDown[pad] & 0x800) != 0) {
                sel = 2;
            }
            if ((HuPadBtnDown[pad] & 0x400) != 0) {
                sel = 3;
            }
            if ((HuPadBtnDown[pad] & 0x20) != 0) {
                sel = 4;
            }
            M508_SLEEP(M508Chara, 1);
        }
    }
    lbl_1_bss_0++;
    work->pickedF = 1;
    work->pick = sel;
    item = lbl_1_bss_44[5][obj->playerNo];
    fn_1_7F9C(item);
    fn_1_82D8((M508Model *)obj);
    fn_1_8290((M508Model *)obj, "test11_tex_we-itemhook-r", lbl_1_bss_44[sel][obj->playerNo]);
    item = lbl_1_bss_44[sel][obj->playerNo];
    fn_1_7F60(item);
    switch (obj->playerNo) {
        case 0:
            HuAudFXPlay(0x689);
            break;
        case 1:
            HuAudFXPlay(0x68A);
            break;
        case 2:
            HuAudFXPlay(0x68B);
            break;
        case 3:
            HuAudFXPlay(0x68C);
            break;
    }
    obj->motNo = 2;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[2], 0.0f, 8.0f, 0);
    M508_SLEEP(M508Chara, 20);
    obj->motNo = 3;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[3], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

void fn_1_4150(M508Chara *obj) {
    obj->step = 2;
}

void fn_1_415C(M508Chara *obj) {
    float y;
    s32 i;

    obj->motNo = 6;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[6], 0.0f, 8.0f, 0);
    fn_1_7E48((M508Model *)obj, NULL, &y, NULL);
    for (i = 0; i < 46; i++) {
        float t = 0.02173913f * (i + 1);
        float ry = y + ((-180.0f - y) * t);
        fn_1_7DF4((M508Model *)obj, 0.0f, ry, 0.0f);
        M508_SLEEP(M508Chara, 1);
    }
    fn_1_7DF4((M508Model *)obj, 0.0f, -180.0f, 0.0f);
    obj->step = 0;
}

void fn_1_4374(M508Chara *obj) {
    obj->step = 3;
}

void fn_1_4380(M508Chara *obj) {
    M508CharaWork *work = (M508CharaWork *)obj->pad18;
    float y;
    s32 i;

    HuPrcSleep(0x3B);
    if (work->pickedF != 0) {
        obj->motNo = 4;
        Hu3DMotionShiftSet(obj->mdlId, obj->motId[4], 0.0f, 8.0f, 0);
    } else {
        obj->motNo = 6;
        Hu3DMotionShiftSet(obj->mdlId, obj->motId[6], 0.0f, 8.0f, 0);
    }
    fn_1_7E48((M508Model *)obj, NULL, &y, NULL);
    for (i = 0; i < 60; i++) {
        float t = 0.016666668f * (i + 1);
        float ry = y + ((-360.0f - y) * t);
        fn_1_7DF4((M508Model *)obj, 0.0f, ry, 0.0f);
        M508_SLEEP(M508Chara, 1);
    }
    fn_1_7DF4((M508Model *)obj, 0.0f, 0.0f, 0.0f);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

s32 fn_1_4654(M508Chara *obj) {
    M508CharaWork *work = (M508CharaWork *)obj->pad18;
    s32 ret;

    if (lbl_1_bss_110 == work->pick) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void fn_1_469C(M508Chara *obj) {
    obj->step = 4;
}

void fn_1_46A8(M508Chara *obj) {
    obj->motNo = 7;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[7], 0.0f, 8.0f, 0);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

void fn_1_4790(M508Chara *obj) {
    obj->step = 5;
}

void fn_1_479C(M508Chara *obj) {
    obj->motNo = 8;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[8], 0.0f, 8.0f, 0);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

void fn_1_4884(M508Chara *obj) {
    obj->step = 6;
}

void fn_1_4890(M508Chara *obj) {
    M508CharaWork *work = (M508CharaWork *)obj->pad18;
    Mtx mtx;
    Vec pos;

    CharModelHookDustCreate(obj->charNo, CharModelItemHookGet(obj->charNo, 2, 0));
    Hu3DModelObjMtxGet(obj->mdlId, CharModelItemHookGet(obj->charNo, 2, 0), mtx);
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    CharEffectSmokeCreate(1, &pos);
    obj->motNo = 0;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[0], 0.0f, 8.0f, 0);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

void fn_1_49EC(M508Chara *obj) {
    obj->step = 7;
}

void fn_1_49F8(M508Chara *obj) {
    M508CharaWork *work = (M508CharaWork *)obj->pad18;
    Mtx mtx;
    Vec pos;

    CharModelHookDustCreate(obj->charNo, CharModelItemHookGet(obj->charNo, 2, 0));
    Hu3DModelObjMtxGet(obj->mdlId, CharModelItemHookGet(obj->charNo, 2, 0), mtx);
    pos.x = mtx[0][3];
    pos.y = mtx[1][3];
    pos.z = mtx[2][3];
    CharEffectSmokeCreate(1, &pos);
    obj->motNo = 1;
    Hu3DMotionShiftSet(obj->mdlId, obj->motId[1], 0.0f, 8.0f, 0);
    while (1) {
        M508_SLEEP(M508Chara, 1);
    }
}

// NONMATCHING: original has a redundant extsh on the s16 HuSprCreate result before the store (value already in s16 range); harmless
M508Task *fn_1_4B54(s32 player) {
    M508Task *task;
    M508ScoreWork *work;
    s32 i;
    s32 data;
    static M508TaskFunc tbl[2] = { (M508TaskFunc)fn_1_5084, (M508TaskFunc)fn_1_5164 };

    task = fn_1_7848(0x1000, 0x2000, 2, tbl);
    work = (M508ScoreWork *)task->pad18;
    work->grp = HuSprGrpCreate(7);
    work->scoreWin = MgScoreWinCreate(0x70, 0x28);
    for (i = 0; i < 7; i++) {
        switch (i) {
            case 0:
                data = lbl_1_rodata_6F0[GwPlayerConf[player].charNo];
                break;
            case 1:
            case 2:
            case 3:
                data = M508_DATA(0x30);
                break;
            case 4:
            case 5:
            case 6:
                data = M508_DATA(0x31);
                break;
        }
        work->spr[i] = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(data, 0x10000000, HEAP_MODEL)), 0, 0);
        HuSprGrpMemberSet(work->grp, i, work->spr[i]);
    }
    MgScoreWinPosSet(work->scoreWin, 0.0f, 0.0f);
    HuSprPosSet(work->grp, 0, -36.0f, 0.0f);
    HuSprPosSet(work->grp, 1, -8.0f, 0.0f);
    HuSprPosSet(work->grp, 2, 14.0f, 0.0f);
    HuSprPosSet(work->grp, 3, 36.0f, 0.0f);
    HuSprPosSet(work->grp, 4, -8.0f, 0.0f);
    HuSprPosSet(work->grp, 5, 14.0f, 0.0f);
    HuSprPosSet(work->grp, 6, 36.0f, 0.0f);
    HuSprPriSet(work->grp, 0, 0xB);
    HuSprPriSet(work->grp, 1, 0xB);
    HuSprPriSet(work->grp, 2, 0xB);
    HuSprPriSet(work->grp, 3, 0xB);
    HuSprPriSet(work->grp, 4, 0xA);
    HuSprPriSet(work->grp, 5, 0xA);
    HuSprPriSet(work->grp, 6, 0xA);
    MgScoreWinDispSet(work->scoreWin, 0);
    HuSprAttrSet(work->grp, 4, 4);
    HuSprAttrSet(work->grp, 5, 4);
    HuSprAttrSet(work->grp, 6, 4);
    work->score = 0;
    return task;
}

void fn_1_4F48(M508Task *task, float x, float y) {
    M508ScoreWork *work = (M508ScoreWork *)task->pad18;
    work->x = x;
    work->y = y;
    HuSprGrpPosSet(work->grp, x, y);
    MgScoreWinPosSet(work->scoreWin, work->x, work->y);
}

void fn_1_4FA8(M508Task *task) {
    M508ScoreWork *work = (M508ScoreWork *)task->pad18;
    s32 i;

    for (i = 0; i < 4; i++) {
        HuSprAttrReset(work->grp, i, 4);
    }
    MgScoreWinDispSet(work->scoreWin, 1);
}

void fn_1_5010(M508Task *task) {
    M508ScoreWork *work = (M508ScoreWork *)task->pad18;
    s32 i;

    for (i = 0; i < 7; i++) {
        HuSprAttrSet(work->grp, i, 4);
    }
    MgScoreWinDispSet(work->scoreWin, 0);
}

void fn_1_5078(M508Task *task) {
    task->step = 0;
}

void fn_1_5084(M508Task *task) {
    while (1) {
        M508_SLEEP(M508Task, 1);
    }
}

void fn_1_512C(M508Task *task) {
    M508ScoreWork *work = (M508ScoreWork *)task->pad18;
    if (work->score < 3) {
        work->score++;
    }
    task->step = 1;
}

void fn_1_5164(M508Task *task) {
    M508ScoreWork *work = (M508ScoreWork *)task->pad18;
    s32 idx = work->score;
    s32 i;
    float s;

    HuSprAttrReset(work->grp, idx + 3, 4);
    for (i = 0; i < 60; i++) {
        s = HuSin(90.0f * (0.016666668f * (i + 1)));
        HuSprScaleSet(work->grp, idx + 3, 1.0f + (2.0f - (2.0f * s)), 1.0f + (2.0f - (2.0f * s)));
        HuSprTPLvlSet(work->grp, idx + 3, s);
        M508_SLEEP(M508Task, 1);
    }
    HuSprScaleSet(work->grp, idx + 3, 1.0f, 1.0f);
    HuSprTPLvlSet(work->grp, idx + 3, 1.0f);
    task->step = 0;
}

M508Model *fn_1_5394(s32 no) {
    M508Model *obj;
    M508Task *work;
    static const int dataTbl[7] = { M508_DATA(0x1A), M508_DATA(0x19), M508_DATA(0x1C), M508_DATA(0x1B), M508_DATA(0x1D), M508_DATA(0x1E), M508_DATA(0xA) };

    obj = fn_1_7A3C(0x1000, 0x2000, dataTbl[no], 0, NULL, 1, NULL);
    fn_1_7F9C(obj);
    work = (M508Task *)obj->pad18;
    return obj;
}

M508Model *fn_1_5414(int unused) {
    static M508TaskFunc tbl[2] = { (M508TaskFunc)fn_1_5470, (M508TaskFunc)fn_1_5524 };

    M508Model *obj;

    obj = fn_1_7A3C(0x1000, 0x2000, -1, 0, NULL, 2, tbl);
    return obj;
}

void fn_1_5464(M508Model *obj) {
    obj->step = 0;
}

void fn_1_5470(M508Model *obj) {
    while (1) {
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_5518(M508Model *obj) {
    obj->step = 1;
}

void fn_1_5524(M508Model *obj) {
    s16 cam;

    cam = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(M508_DATA(0xA), 0x10000000, HEAP_MODEL)), 1);
    Hu3DCameraMotionStart(cam, 1);
    M508_SLEEP(M508Model, 180);
    Hu3DModelKill(cam);
    obj->step = 0;
}

M508Task *fn_1_560C(void) {
    static M508TaskFunc tbl[1] = { NULL };

    M508Task *task;

    task = fn_1_7848(0x1000, 0x2000, 1, tbl);
    return task;
}

M508Model *fn_1_5758(s32 no) {
    M508Model *obj;
    static const int dataTbl[6] = { M508_DATA(0xD), M508_DATA(0x11), M508_DATA(0xE), M508_DATA(0xF), M508_DATA(0x10), M508_DATA(0x12) };
    static M508TaskFunc tbl[2] = { (M508TaskFunc)fn_1_57E0, (M508TaskFunc)fn_1_58C4 };

    int *work;

    obj = fn_1_7A3C(0x1000, 0x2000, dataTbl[no], 0, NULL, 2, tbl);
    work = (int *)obj->pad18;
    *work = no;
    return obj;
}

void fn_1_57D4(M508Model *obj) {
    obj->step = 0;
}

void fn_1_57E0(M508Model *obj) {
    fn_1_7F9C(obj);
    fn_1_80B4(obj);
    while (1) {
        M508_SLEEP(M508Model, 1);
    }
}

void fn_1_58B8(M508Model *obj) {
    obj->step = 1;
}

void fn_1_58C4(M508Model *obj) {
    float x;
    float y;
    float z;
    int *work = (int *)obj->pad18;

    switch (*work) {
        case 0:
        case 2:
        case 3:
        case 4:
            fn_1_7F60(obj);
            fn_1_803C(obj, 0);
            fn_1_7FE0(obj, 0);
            while (fn_1_80EC(obj) != 0) {
                M508_SLEEP(M508Model, 1);
            }
            break;
        case 1:
            fn_1_7F60(obj);
            fn_1_803C(obj, 1);
            fn_1_7FE0(obj, 0);
            while (fn_1_80EC(obj) != 0) {
                M508_SLEEP(M508Model, 1);
            }
            break;
        case 5:
            fn_1_7DB4(obj, &x, &y, &z);
            y = -20.0f;
            fn_1_7D60(obj, x, y, z);
            Hu3DModelAttrReset(obj->mdlId, HU3D_MOTATTR_REV);
            fn_1_7F60(obj);
            fn_1_803C(obj, 0);
            fn_1_7FE0(obj, 0);
            M508_SLEEP(M508Model, 110);
            break;
    }
    obj->step = 0;
}

void fn_1_5C7C(s32 playerNo, s32 type, s32 time) {
    switch (type) {
        case 0:
            omVibrate(playerNo, time, 6, 6);
            break;
        case 1:
            omVibrate(playerNo, time, 4, 2);
            break;
        case 2:
            omVibrate(playerNo, time, 12, 0);
            break;
    }
}

static float fn_1_A154(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->x)+(a->y*b->y);
}

static float fn_1_A174(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->y)-(a->y*b->x);
}

// ---- END OF CODE ----

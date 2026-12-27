#define _MATH_H
#ifdef TARGET_PC
#include "port/ws_overrides.h"
#endif
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/score.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/printfunc.h"

#include "REL/m547dll.h"

double sin(double);
double cos(double);

// Engine random generator (src/game/main.c); signed, so % compiles as in the original.
int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

void ObjectSetup(void);
void fn_1_17C(s16 arg0, s16 frameNo);
void fn_1_A84(s16 mode, s16 frameNo);
void fn_1_ACC(s16 arg0, s16 frameNo);
void fn_1_B24(s16 arg0, s16 frameNo);
void fn_1_C70(s16 arg0, s16 frameNo);
void fn_1_CF0(s16 mode, s16 frameNo);
void fn_1_D7C(s16 mode, s16 frameNo);
void fn_1_DA8(s16 mode, s16 frameNo);
void fn_1_DE4(s16 mode, s16 frameNo);
void fn_1_DE8(void);
void fn_1_E88(OMOBJ *obj);
void fn_1_10D0(OMOBJ *obj);
void fn_1_1544(OMOBJ *obj);
void fn_1_162C(void);
void fn_1_1BA8(void);
void fn_1_21BC(s32 arg0, f32 alpha);
void fn_1_223C(s16 arg0);
void fn_1_231C(void);
void fn_1_23A8(void);
void fn_1_243C(s32 arg0, s16 arg1);
void fn_1_2648(s32 arg0);
void fn_1_2678(OMOBJ *obj);
void fn_1_2CE4(void);
void fn_1_376C(void);
void fn_1_3ADC(OMOBJ *obj);

s32 lbl_1_data_0[13] = {
    0x690000, 0x690001, 0x690002, 0x690003, 0x690004, 0x690005, 0x690006,
    0x690007, 0x690008, 0x690009, 0x69000A, 0x69000B, 0x69000C,
};

s32 lbl_1_data_34[11] = {
    0x69000D, 0x69000E, 0x69000F, 0x690010, 0x690011, 0x690013,
    0x690014, 0x690015, 0x690016, 0x690017, 0x690018,
};

s32 lbl_1_data_60 = 0x690012;

M547Anim lbl_1_data_64[13] = {
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x00330000, 0x00330003, 0x00330004, 0x0033004E, 0x0033002B, 0x0033004F, 0x00330007 } },
    { { 0x00B70000, 0x00B70003, 0x00B70004, 0x00B7004E, 0x00B7002B, 0x00B7004F, 0x00B70007 } },
    { { 0x00ED0000, 0x00ED0003, 0x00ED0004, 0x00ED004E, 0x00ED002B, 0x00ED004F, 0x00ED0007 } },
    { { 0x00E60000, 0x00E60003, 0x00E60004, 0x00E6004E, 0x00E6002B, 0x00E6004F, 0x00E60007 } },
    { { 0x00170000, 0x00170003, 0x00170004, 0x0017004E, 0x0017002B, 0x0017004F, 0x00170007 } },
    { { 0x00E00000, 0x00E00003, 0x00E00004, 0x00E0004E, 0x00E0002B, 0x00E0004F, 0x00E00007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
    { { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C004E, 0x008C002B, 0x008C004F, 0x008C0007 } },
};

void fn_1_41B0(void);
void fn_1_43A0(void);
void fn_1_47E0(void);
void fn_1_4A94(void);
void fn_1_5894(void);
void fn_1_5DC4(void);
void fn_1_6FF4(void);
void fn_1_7A08(void);
void fn_1_7DAC(void);
void fn_1_7F2C(void);
void fn_1_4094(void);
void fn_1_750C(void);
void fn_1_7724(void);
void fn_1_8298(void);

MGSEQ_PARAM lbl_1_data_1D0 = {
    0,
    0,
    fn_1_17C,
    fn_1_A84,
    fn_1_ACC,
    fn_1_B24,
    fn_1_C70,
    fn_1_CF0,
    fn_1_D7C,
    fn_1_DA8,
    fn_1_DE4,
};

M547DrawFunc lbl_1_data_1F8[2] = { fn_1_41B0, fn_1_43A0 };
M547DrawFunc lbl_1_data_200[5] = { fn_1_47E0, fn_1_4A94, fn_1_5894, fn_1_5DC4, fn_1_6FF4 };
M547DrawFunc lbl_1_data_214[3] = { fn_1_7A08, fn_1_7DAC, fn_1_7F2C };
f32 lbl_1_data_220 = 1.0f; // sits directly after lbl_1_data_214 in the original data section

s16 lbl_1_bss_0;
s16 lbl_1_bss_2;
s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
MGSCORE *lbl_1_bss_18;
MGSCORE *lbl_1_bss_1C;
s16 lbl_1_bss_20;
s32 lbl_1_bss_24[4];
u32 lbl_1_bss_34;
HuVecF lbl_1_bss_38[3];
s16 lbl_1_bss_5C[2][7];
OMCAMERAVIEW lbl_1_bss_78[4];
M547Models lbl_1_bss_E8;
s32 lbl_1_bss_430[4];
HuVecF lbl_1_bss_440[2];
HuVecF lbl_1_bss_458;
HuVecF lbl_1_bss_464;
s16 lbl_1_bss_470[8];
s16 lbl_1_bss_480[2];
OMOBJ *lbl_1_bss_484;
M547Work lbl_1_bss_488;

typedef void (*M547VoidFunc)(void);
extern M547VoidFunc _ctors[];
extern M547VoidFunc _dtors[];

int _prolog(void)
{
    M547VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    M547VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    fn_1_86B8(&lbl_1_bss_488, &lbl_1_bss_E8, lbl_1_data_0);
    lbl_1_bss_488.chara[0].objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_488.chara[0].objMan);
    lbl_1_bss_484 = omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, omOutViewMulti);
    lbl_1_bss_484->work[0] = 2;
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_8D2C);
    MgSeqCreate(&lbl_1_data_1D0);
}

void fn_1_17C(s16 arg0, s16 frameNo)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s16 light;
    s32 i;

    fn_1_8904(1);
    fn_1_8B9C(lbl_1_data_64[lbl_1_bss_488.chara[0].charNo].ids, lbl_1_data_64[lbl_1_bss_488.chara[1].charNo].ids);
    fn_1_8BC0(lbl_1_bss_5C[0], lbl_1_bss_5C[1]);
    fn_1_8BE4();
    fn_1_2CE4();
    fn_1_376C();
    Hu3DModelPosSet(lbl_1_bss_488.slots->chara[0].model, -150.0f, 800.0f, 0.0f);
    Hu3DModelPosSet(lbl_1_bss_488.slots->chara[1].model, 150.0f, 800.0f, 0.0f);
    lbl_1_bss_488.pos[0].x = -150.0f;
    lbl_1_bss_488.pos[0].y = 800.0f;
    lbl_1_bss_488.pos[0].z = 0.0f;
    lbl_1_bss_488.pos[1].x = 150.0f;
    lbl_1_bss_488.pos[1].y = 800.0f;
    lbl_1_bss_488.pos[1].z = 0.0f;
    fn_1_91E8();
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_933C);
    CenterM[0].x = 0.0f;
    CenterM[0].y = 275.0f;
    CenterM[0].z = 0.0f;
    CRotM[0].x = -40.0f;
    CRotM[0].y = 0.0f;
    CRotM[0].z = 0.0f;
    CZoomM[0] = 1000.0f;
    lbl_1_bss_78[0].center.x = 0.0f;
    lbl_1_bss_78[0].center.y = 275.0f;
    lbl_1_bss_78[0].center.z = 0.0f;
    lbl_1_bss_78[0].rot.x = -20.0f;
    lbl_1_bss_78[0].rot.y = 0.0f;
    lbl_1_bss_78[0].rot.z = 0.0f;
    lbl_1_bss_78[0].zoom = 600.0f;
    CenterM[1].x = 0.0f;
    CenterM[1].y = 100.0f;
    CenterM[1].z = 0.0f;
    CRotM[1].x = 0.0f;
    CRotM[1].y = 0.0f;
    CRotM[1].z = 0.0f;
    CZoomM[1] = 500.0f;
    Hu3DCameraCreate(3);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x280, 0x1E0);
    Hu3DCameraPerspectiveSet(2, 45.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 360.0f, 256.0f, 240.0f, 180.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0x140, 0xF0, 0, 0);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(light);
    Hu3DGLightStaticSet(light, 1);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_954C);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_E88);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_10D0);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_1544);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_2678);
    omAddObjEx(lbl_1_bss_488.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_3ADC);
    Hu3DBGColorSet(0xBA, 0xF5, 0xFF);
    Hu3DShadowCreate(45.0f, 20.0f, 15000.0f);
    pos.x = 0.0f;
    pos.y = 1500.0f;
    pos.z = 250.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    target.x = 0.0f;
    target.y = 100.0f;
    target.z = 0.0f;
    Hu3DShadowTPLvlSet(0.25f);
    Hu3DModelShadowSet(lbl_1_bss_488.slots->chara[0].model);
    Hu3DModelShadowSet(lbl_1_bss_488.slots->chara[1].model);
    Hu3DModelShadowMapSet(lbl_1_bss_488.slots->slot[0].model);
    Hu3DModelShadowMapSet(lbl_1_bss_488.slots->spot[0].model);
    Hu3DModelShadowMapSet(lbl_1_bss_488.slots->spot[1].model);
    Hu3DShadowPosSet(&pos, &up, &target);
    lbl_1_bss_488.rec[0].motion = 2;
    lbl_1_bss_488.rec[0].speed = 0.0f;
    lbl_1_bss_488.rec[0].time = 0.0f;
    lbl_1_bss_488.rec[0].attrReset = 0x40000001;
    lbl_1_bss_488.rec[1].motion = 2;
    lbl_1_bss_488.rec[1].speed = 0.0f;
    lbl_1_bss_488.rec[1].time = 0.0f;
    lbl_1_bss_488.rec[1].attrReset = 0x40000001;
    lbl_1_bss_34 = GWMgRecordGet(7);
    for (i = 0; i < 4; i++) {
        lbl_1_bss_430[i] = 0;
        lbl_1_bss_24[i] = 0;
    }
    lbl_1_bss_430[2] = (rand8() % 50) + 0x64;
    Hu3DZClearLayerSet(0xE);
    MgSeqModeDelaySet(arg0 + 1, -1);
    MgSeqModeNext();
    fn_1_162C();
}

void fn_1_A84(s16 mode, s16 frameNo)
{
    lbl_1_data_1F8[lbl_1_bss_488.state]();
    fn_1_4094();
}

void fn_1_ACC(s16 arg0, s16 frameNo)
{
    lbl_1_bss_488.state = 0;
    lbl_1_bss_488.substate = 0;
    MgSeqModeDelaySet(arg0 + 1, -1);
    fn_1_4094();
}

void fn_1_B24(s16 arg0, s16 frameNo)
{
    lbl_1_data_200[lbl_1_bss_488.state]();
    if (lbl_1_bss_2 >= 0x28) {
        if ((frameNo / 16) % 2 != 0) {
            espPosSet(lbl_1_bss_470[6], 350.0f, 416.0f);
        } else {
            espPosSet(lbl_1_bss_470[6], -100.0f, 0.0f);
        }
    }
    if (lbl_1_bss_2 < 0x64) {
        fn_1_162C();
    }
    if (lbl_1_bss_2 > 0x64) {
        fn_1_1BA8();
        espPosSet(lbl_1_bss_470[6], -100.0f, 0.0f);
    }
    fn_1_231C();
    if (lbl_1_bss_2 != 0) {
        fn_1_23A8();
    }
    fn_1_4094();
}

void fn_1_C70(s16 arg0, s16 frameNo)
{
    MgSeqModeDelaySet(arg0 + 1, -1);
    fn_1_7724();
    if (lbl_1_bss_2 > 0x64) {
        fn_1_1BA8();
        espPosSet(lbl_1_bss_470[6], -100.0f, 0.0f);
    }
    fn_1_23A8();
    fn_1_4094();
}

void fn_1_CF0(s16 mode, s16 frameNo)
{
    lbl_1_data_214[lbl_1_bss_488.state]();
    if (lbl_1_bss_2 > 0x64) {
        fn_1_1BA8();
        espPosSet(lbl_1_bss_470[6], -100.0f, 0.0f);
    }
    fn_1_23A8();
    fn_1_4094();
}

void fn_1_D7C(s16 mode, s16 frameNo)
{
    fn_1_750C();
    fn_1_23A8();
    fn_1_4094();
    MgSeqModeNext();
}

void fn_1_DA8(s16 mode, s16 frameNo)
{
    fn_1_750C();
    fn_1_23A8();
    fn_1_4094();
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_DE4(s16 mode, s16 frameNo)
{
}

void fn_1_DE8(void)
{
    print8(8, 0x78, 1.5f, "A BUTTON");
    print8(8, 0x84, 1.5f, "1P=%04d", lbl_1_bss_488.cnt[1]);
    print8(8, 0x90, 1.5f, "2P=%04d", lbl_1_bss_488.cnt[2]);
}

s32 lbl_1_data_240[2] = { 0, 0 };
M547Pair lbl_1_data_248[2] = { { 0, 0 }, { 0, 0 } };

void fn_1_E88(OMOBJ *obj)
{
    f32 yoff[13] = { 102.0f, 102.0f, 114.0f, 98.0f, 102.0f, 114.0f, 90.0f, 100.0f, 102.0f, 102.0f, 102.0f, 102.0f, 102.0f };
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.pos[i].x, lbl_1_bss_488.pos[i].y, lbl_1_bss_488.pos[i].z);
        if (lbl_1_bss_488.cnt[0] != 0 && MgSeqModeGet() == 5) {
            if (lbl_1_bss_488.chara[i].dif != 0) {
                fn_1_243C(i, lbl_1_bss_488.chara[i].dif - 1);
            }
            if ((lbl_1_bss_488.chara[i].btnDown & 0x100) != 0 && lbl_1_bss_488.cnt[i + 1] < 200) {
                lbl_1_bss_488.cnt[i + 1]++;
            }
        }
        if (lbl_1_data_2A4[0] == i) {
            Hu3DModelPosSet(lbl_1_bss_488.slots->para.model, lbl_1_bss_488.pos[i].x, lbl_1_bss_488.pos[i].y + yoff[lbl_1_bss_488.chara[i].charNo], lbl_1_bss_488.pos[i].z);
        }
    }
}

void fn_1_10D0(OMOBJ *obj)
{
    f32 alpha;
    s32 i;

    if (MgSeqModeGet() == 5) {
        if (lbl_1_bss_488.state == 2) {
            for (i = 0; i < 2; i++) {
                Hu3DModelPosSet(lbl_1_bss_488.slots->ball[i].model, lbl_1_bss_488.pos[i].x, lbl_1_bss_488.pos[i].y, lbl_1_bss_488.pos[i].z);
                alpha = 1.0f;
                if (lbl_1_bss_488.pos[i].y >= 7500.0f) {
                    alpha = 1.0 - ((lbl_1_bss_488.pos[i].y - 7500.0f) / 2500.0f);
                }
                if (10000.0f == lbl_1_bss_488.pos[i].y) {
                    alpha = 0.0f;
                }
                if (alpha > 1.0f) {
                    alpha = 1.0f;
                }
                if (alpha < 0.0f) {
                    alpha = 0.0f;
                }
                Hu3DModelScaleSet(lbl_1_bss_488.slots->ball[i].model, 0.5 + (0.3f * (1.0 - alpha)), 0.5 + (0.3f * (1.0 - alpha)), 0.5 + (0.3f * (1.0 - alpha)));
                fn_1_21BC(i, alpha);
            }
        }
        if (lbl_1_bss_488.state == 3) {
            for (i = 0; i < 2; i++) {
                if (i != lbl_1_data_2A4[0] && i != lbl_1_data_2A4[1]) {
                    Hu3DModelPosSet(lbl_1_bss_488.slots->ball[i].model, lbl_1_bss_488.pos[i + 2].x, lbl_1_bss_488.pos[i + 2].y, lbl_1_bss_488.pos[i + 2].z);
                } else if (i == lbl_1_data_2A4[1] && lbl_1_bss_6D4[0] == 1) {
                    Hu3DModelPosSet(lbl_1_bss_488.slots->ball[i].model, lbl_1_bss_488.pos[i + 2].x, lbl_1_bss_488.pos[i].y, lbl_1_bss_488.pos[i].z);
                    alpha = 1.0f;
                    if (lbl_1_bss_488.pos[i].y >= 7500.0f) {
                        alpha = 1.0 - ((lbl_1_bss_488.pos[i].y - 7500.0f) / 2500.0f);
                    }
                    if (lbl_1_bss_488.pos[i].y > 10000.0f) {
                        alpha = 0.0f;
                    }
                    fn_1_21BC(i, alpha);
                }
            }
        }
    }
}

void fn_1_1544(OMOBJ *obj)
{
    s32 model;
    f32 diff;
    s32 i;

    for (i = 0; i < 2; i++) {
        model = lbl_1_bss_488.slots->spot[i].model;
        if (lbl_1_bss_488.pos[i].y >= 200.0f) {
            Hu3DMotionTimeSet(model, 0.0f);
        } else {
            diff = 200.0f - lbl_1_bss_488.pos[i].y;
            Hu3DMotionTimeSet(model, 2.0f * diff);
        }
    }
}

void fn_1_162C(void)
{
    f32 f28;
    s16 a;
    f32 f30;
    f32 f31;
    f32 f29;
    s32 i;
    s16 idx;

    fn_1_223C(lbl_1_bss_2);
    if (lbl_1_bss_2 > 0xA) {
        a = 0xA;
    } else {
        a = lbl_1_bss_2;
    }
    f31 = (f32) (((a * 0xF0) / 10) + 1);
    f29 = (1.5f * (f32) a) / 10.0f;
    f29 = (576.0f * f29) / 640.0f;
    if (lbl_1_bss_2 < 0xA) {
        a = 0;
    } else if (lbl_1_bss_2 > 0x14) {
        a = 0xA;
    } else {
        a = lbl_1_bss_2 - 0xA;
    }
    f30 = (f32) (((a * 0xB4) / 10) + 3);
    f28 = (f32) ((1.5 * (f64) a) / 10.0);
    if (lbl_1_bss_2 == 0) {
        f31 = f30 = f29 = f28 = 0.0f;
    }
    espPosSet(lbl_1_bss_470[0], 0.9f * (480.0f + (f31 * 0.5f)), 346.0f);
    espPosSet(lbl_1_bss_470[1], 0.9f * (480.0f - (f31 * 0.5f)), 346.0f);
    espPosSet(lbl_1_bss_470[2], 432.0f, 346.0f + (0.5f * f30));
    espPosSet(lbl_1_bss_470[3], 432.0f, 346.0f - (0.5f * f30));
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            espScaleSet(lbl_1_bss_470[i], 1.0f, f30 / 480.0f);
        } else {
            espScaleSet(lbl_1_bss_470[i], f31 / 640.0f, 1.0f);
        }
    }
    if (lbl_1_bss_2 % 2 != 0) {
        idx = 5;
    } else {
        idx = 4;
    }
    espPosSet(lbl_1_bss_470[idx], 432.0f, 346.0f);
    espScaleSet(lbl_1_bss_470[idx], f29, f28);
    espScaleSet(lbl_1_bss_470[idx ^ 1], 0.0f, 0.0f);
    if (lbl_1_bss_2 >= 0x1E && lbl_1_bss_2 <= 0x5A) {
        f31 = 1.0f - ((f32) (lbl_1_bss_2 - 0x1E) / 60.0f);
        if (lbl_1_bss_2 > 0x5A) {
            f31 = 0.0f;
        }
        espTPLvlSet(lbl_1_bss_470[idx], f31);
    }
}

void fn_1_1BA8(void)
{
    s16 t;
    s32 i;
    u32 x;
    u32 y;
    u32 w;
    u32 h;

    t = lbl_1_bss_2 - 0x65;
    if (t > 0x3C) {
        t = 0x3C;
    }
    w = ((t * 0x190) / 60) + 0xF0;
    h = ((t * 0x12C) / 60) + 0xB4;
    x = 0x168 - ((t * 0x168) / 60);
    y = 0x100 - ((t << 8) / 60);
    Hu3DCameraScissorSet(2, x, y, w, h);
    Hu3DCameraViewportSet(2, (f32) x, (f32) y, (f32) w, (f32) h, 0.0f, 1.0f);
    espPosSet(lbl_1_bss_470[0], 0.9f * (f32) (x + w), (f32) (y + (h >> 1)));
    espPosSet(lbl_1_bss_470[1], 0.9f * (f32) x, (f32) (y + (h >> 1)));
    espPosSet(lbl_1_bss_470[2], 0.9f * (f32) (x + (w >> 1)), (f32) (y + h));
    espPosSet(lbl_1_bss_470[3], 0.9f * (f32) (x + (w >> 1)), (f32) y);
    lbl_1_data_280.x = (f32) ((t * (0x78 - (lbl_1_data_2A4[1] * 0xF0))) / 60);
    lbl_1_data_298.x = (f32) ((t * (0x78 - (lbl_1_data_2A4[1] * 0xF0))) / 60);
    lbl_1_data_280.y = 200.0f + (((lbl_1_bss_488.pos[lbl_1_data_2A4[0]].y - 100.0f) * (f32) t) / 60.0f);
    lbl_1_data_298.y = 200.0f + (((lbl_1_bss_488.pos[lbl_1_data_2A4[0]].y - 100.0f) * (f32) t) / 60.0f);
    Hu3DCameraPosSetV(2, &lbl_1_data_280, &lbl_1_data_28C, &lbl_1_data_298);
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            espScaleSet(lbl_1_bss_470[i], 1.0f, (f32) h / 480.0f);
        } else {
            espScaleSet(lbl_1_bss_470[i], (f32) w / 640.0f, 1.0f);
        }
    }
}

void fn_1_21BC(s32 arg0, f32 alpha)
{
    HU3DMODEL *model;
    HSFMATERIAL *mat;
    HSFDATA *hsf;
    s32 i;

    model = &Hu3DData[lbl_1_bss_488.slots->ball[arg0].model];
    hsf = model->hsf;
    mat = hsf->material;
    for (i = 0; i < model->hsf->materialNum; i++, mat++) {
        mat->invAlpha = alpha;
    }
}

void fn_1_223C(s16 arg0)
{
    u32 w;
    u32 x;
    u32 y;
    u32 h;

    if (arg0 < 0xA) {
        w = (arg0 * 0xF0) / 10;
        x = 0x1E0 - (w >> 1);
        y = 0x159;
        h = 2;
    } else if (arg0 < 0x14) {
        x = 0x168;
        w = 0xF0;
        h = (((arg0 - 0xA) * 0xB4) / 10) + 2;
        y = 0x15A - (h >> 1);
    } else {
        x = 0x168;
        w = 0xF0;
        y = 0x100;
        h = 0xB4;
    }
    Hu3DCameraScissorSet(2, x, y, w, h);
}

void fn_1_231C(void)
{
    Hu3DModelPosSet(lbl_1_bss_488.slots->item[0].model, lbl_1_bss_464.x, lbl_1_bss_464.y, lbl_1_bss_464.z);
    Hu3DModelRotSet(lbl_1_bss_488.slots->item[0].model, lbl_1_bss_458.x, lbl_1_bss_458.y, lbl_1_bss_458.z);
}

void fn_1_23A8(void)
{
    s32 i;

    fn_1_8298();
    for (i = 0; i < 2; i++) {
        Hu3DModelPosSet(lbl_1_bss_488.slots->light[i].model, lbl_1_bss_440[i].x, lbl_1_bss_440[i].y, lbl_1_bss_440[i].z);
    }
}

void fn_1_243C(s32 arg0, s16 arg1)
{
    s32 table[4] = { 40, 50, 85, 110 };

    if (lbl_1_data_240[arg0] == 0) {
        if (arg1 == 3) {
            lbl_1_data_240[arg0] = (rand8() % 15) + table[arg1];
        } else {
            lbl_1_data_240[arg0] = (rand8() % 20) + table[arg1];
        }
        lbl_1_data_248[arg0].a = 0x258 / lbl_1_data_240[arg0];
    }
    lbl_1_data_248[arg0].b++;
    if (lbl_1_data_248[arg0].b >= lbl_1_data_248[arg0].a) {
        lbl_1_data_248[arg0].b = 0;
        if (lbl_1_bss_488.cnt[arg0 + 1] < lbl_1_data_240[arg0]) {
            lbl_1_bss_488.chara[arg0].btnDown = 0x100;
        }
    }
}

void fn_1_2648(s32 arg0)
{
    lbl_1_bss_488.cnt[arg0 + 1] = lbl_1_data_240[arg0];
}

void fn_1_2678(OMOBJ *obj)
{
    switch (lbl_1_bss_24[0]) {
    case 0:
        lbl_1_bss_20 = MgScoreWinCreate(0x8C, 0x30);
        MgScoreWinPosSet(lbl_1_bss_20, 288.0f, 68.0f);
        MgScoreWinTPLvlSet(lbl_1_bss_20, 0.7f);
        MgScoreWinColorSet(lbl_1_bss_20, 0, 0, 0);
        lbl_1_bss_1C = MgScoreCreate(0x960030, 0x960035, 0);
        MgScoreMaxDigitSet(lbl_1_bss_1C, 3);
        MgScoreValueSet(lbl_1_bss_1C, lbl_1_bss_34);
        MgScoreColorSet(lbl_1_bss_1C, 0x42, 0xFF, 0x7A);
        MgScorePosSet(lbl_1_bss_1C, 259.0f, 60.0f);
        espPosSet(lbl_1_bss_470[7], 238.0f, 60.0f);
        lbl_1_bss_18 = MgScoreCreate(0x960030, 0x960035, 0);
        MgScoreMaxDigitSet(lbl_1_bss_18, 3);
        MgScoreValueSet(lbl_1_bss_18, lbl_1_bss_24[1]);
        MgScoreColorSet(lbl_1_bss_18, 0xFF, 0xFF, 0xFF);
        MgScorePosSet(lbl_1_bss_18, 259.0f, 76.0f);
        lbl_1_bss_24[1] = lbl_1_bss_24[2] = 0;
        lbl_1_bss_24[0] = 0x63;
        return;
    case 1:
        if (lbl_1_bss_24[3] == 0) {
            lbl_1_bss_24[1]++;
        }
        MgScoreValueSet(lbl_1_bss_18, lbl_1_bss_24[1]);
        return;
    case 2:
        MgScoreValueSet(lbl_1_bss_1C, lbl_1_bss_24[1]);
        MgScoreValueSet(lbl_1_bss_18, lbl_1_bss_24[1]);
        lbl_1_bss_24[0] = 3;
        lbl_1_bss_24[2] = 0;
        lbl_1_bss_24[3] = 0;
        return;
    case 3:
        if (lbl_1_bss_24[2] == 0) {
            lbl_1_bss_24[3]++;
            MgScoreDigitScaleSet(lbl_1_bss_1C, 1.0f + (0.02f * (f32) lbl_1_bss_24[3]), 1.0f + (0.02f * (f32) lbl_1_bss_24[3]));
            espScaleSet(lbl_1_bss_470[7], 1.0f + (0.02f * (f32) lbl_1_bss_24[3]), 1.0f + (0.02f * (f32) lbl_1_bss_24[3]));
            if (lbl_1_bss_24[3] == 0xA) {
                lbl_1_bss_24[2] = 1;
                lbl_1_bss_24[3] = 0;
                return;
            }
        } else {
            lbl_1_bss_24[3]++;
            MgScoreDigitScaleSet(lbl_1_bss_1C, 1.2f - (0.04f * (f32) lbl_1_bss_24[3]), 1.2f - (0.04f * (f32) lbl_1_bss_24[3]));
            espScaleSet(lbl_1_bss_470[7], 1.2f - (0.04f * (f32) lbl_1_bss_24[3]), 1.2f - (0.04f * (f32) lbl_1_bss_24[3]));
            if (lbl_1_bss_24[3] == 5) {
                lbl_1_bss_24[2] = 0;
                lbl_1_bss_24[3] = 0;
            }
        }
        break;
    }
}

void fn_1_2CE4(void)
{
    HSFMATERIAL *mat;
    HU3DMODEL *model;
    HSFDATA *hsf;
    s16 mdl;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        mdl = lbl_1_bss_488.slots->spot[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[0], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSet(mdl, -150.0f + (300.0f * (f32) i), 100.0f, 5.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DMotionSpeedSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, 1);
    }
    mdl = lbl_1_bss_488.slots->sky.model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[1], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 2);
    Hu3DModelAttrReset(mdl, 1);
    lbl_1_bss_480[0] = Hu3DTexScrollCreate(mdl, "m547sky01");
    for (i = 0; i < 2; i++) {
        mdl = lbl_1_bss_488.slots->ball[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[i + 2], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSet(mdl, -150.0f + (300.0f * (f32) i), 250.0f, 0.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(mdl, 0.5f, 0.5f, 0.5f);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 7);
        Hu3DModelAttrReset(mdl, 1);
        model = &Hu3DData[lbl_1_bss_488.slots->ball[i].model];
        hsf = model->hsf;
        mat = hsf->material;
        for (j = 0; j < model->hsf->materialNum; j++, mat++) {
            mat->invAlpha = 1.0f;
        }
    }
    for (i = 0; i < 2; i++) {
        mdl = lbl_1_bss_488.slots->item[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[i + 4], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, 1);
        if (i != 0) {
            Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
            Hu3DModelHookSet(lbl_1_bss_488.slots->item[0].model, "itemhook_sao", mdl);
        } else {
            lbl_1_bss_464.x = 2000.0f;
            Hu3DModelPosSet(mdl, 2000.0f, 0.0f, 0.0f);
            lbl_1_bss_0 = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(lbl_1_data_60, HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DMotionSet(mdl, lbl_1_bss_0);
            Hu3DMotionSpeedSet(mdl, 1.0f);
            Hu3DModelAttrSet(mdl, 0x40000001);
        }
        Hu3DModelAttrReset(mdl, 1);
    }
    mdl = lbl_1_bss_488.slots->para.model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[6], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 2);
    Hu3DMotionSpeedSet(mdl, 0.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    Hu3DModelAttrReset(mdl, 0x40000001);
    lbl_1_bss_480[1] = Hu3DTexScrollCreate(mdl, "m547para01");
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            mdl = lbl_1_bss_488.slots->frame[0].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[7], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            mdl = lbl_1_bss_488.slots->frame[1].model = Hu3DModelLink(lbl_1_bss_488.slots->frame[0].model);
        }
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSet(mdl, -130.0f + (260.0f * (f32) i), 180.0f, 85.0f);
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DMotionSpeedSet(mdl, 0.0f);
        Hu3DModelAttrReset(mdl, 0x40000001);
        Hu3DModelScaleSet(mdl, 1.9f, 1.6f, 1.5f);
    }
    for (i = 0; i < 2; i++) {
        mdl = lbl_1_bss_488.slots->cloud[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[i + 8], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(mdl, 1);
        if (i != 0) {
            Hu3DModelPosSet(mdl, -4000.0f, 18000.0f, 3000.0f);
        } else {
            Hu3DModelPosSet(mdl, -5000.0f, 19000.0f, 4000.0f);
        }
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, 1);
        Hu3DModelLayerSet(mdl, 7);
        Hu3DModelAttrReset(mdl, 1);
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            mdl = lbl_1_bss_488.slots->light[0].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_34[0xA], HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            mdl = lbl_1_bss_488.slots->light[1].model = Hu3DModelLink(lbl_1_bss_488.slots->light[0].model);
        }
        Hu3DModelAttrSet(mdl, 1);
        Hu3DModelPosSet(mdl, 0.0f, 0.0f, -100.0f);
        lbl_1_bss_440[i].x = (f32) ((i * 0xC8) - 0x64);
        lbl_1_bss_440[i].y = (f32) ((i * 0x64) - 0x32);
        lbl_1_bss_440[i].z = -100.0f;
        Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
        Hu3DModelCameraSet(mdl, 2);
        Hu3DModelLayerSet(mdl, 3);
    }
}

void fn_1_376C(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i < 2) {
            lbl_1_bss_470[i] = espEntry(0x690019, 0xD2, 0);
        } else {
            lbl_1_bss_470[i] = espEntry(0x69001A, 0xD2, 0);
        }
        espDispOff(lbl_1_bss_470[i]);
        espDrawNoSet(lbl_1_bss_470[i], 0);
        espPosSet(lbl_1_bss_470[i], 288.0f, 240.0f);
        espAttrSet(lbl_1_bss_470[i], 1);
        espDispOn(lbl_1_bss_470[i]);
#ifdef TARGET_PC
        espWsSet(lbl_1_bss_470[i], PORT_WSA_FILL);   /* 16:9: the frame of the inset view: placed and sized from its viewport */
#endif
    }
    for (i = 0; i < 2; i++) {
        if (i != 0) {
            lbl_1_bss_470[i + 4] = espEntry(0x69001C, 0xD7, 0);
        } else {
            lbl_1_bss_470[i + 4] = espEntry(0x69001B, 0xD7, 0);
        }
        espDispOff(lbl_1_bss_470[i + 4]);
        espDrawNoSet(lbl_1_bss_470[i + 4], 0);
        espPosSet(lbl_1_bss_470[i + 4], 288.0f, 240.0f);
        espAttrSet(lbl_1_bss_470[i + 4], 1);
        espDispOn(lbl_1_bss_470[i + 4]);
#ifdef TARGET_PC
        espWsSet(lbl_1_bss_470[i + 4], PORT_WSA_FILL);
#endif
    }
    lbl_1_bss_470[6] = espEntry(0x69001D, 0xF, 0);
    espDispOff(lbl_1_bss_470[6]);
    espDrawNoSet(lbl_1_bss_470[6], 0);
    espPosSet(lbl_1_bss_470[6], -100.0f, 0.0f);
    espAttrSet(lbl_1_bss_470[6], 1);
    espDispOn(lbl_1_bss_470[6]);
    lbl_1_bss_470[7] = espEntry(0x69001E, 0xF, 0);
    espDispOff(lbl_1_bss_470[7]);
    espDrawNoSet(lbl_1_bss_470[7], 0);
    espPosSet(lbl_1_bss_470[7], -100.0f, 0.0f);
    espAttrSet(lbl_1_bss_470[7], 1);
    espDispOn(lbl_1_bss_470[7]);
}

f32 lbl_1_data_27C = 1.0f;

void fn_1_3ADC(OMOBJ *obj)
{
    HSFMATERIAL *mat0;
    HSFDATA *hsf0;
    HU3DMODEL *model0;
    s32 k0;
    HSFMATERIAL *mat2;
    HSFDATA *hsf2;
    HU3DMODEL *model2;
    s32 k2;
    HSFMATERIAL *mat3;
    HSFDATA *hsf3;
    HU3DMODEL *model3;
    s32 k3;
    HSFMATERIAL *mat4;
    HSFDATA *hsf4;
    HU3DMODEL *model4;
    s32 k4;
    f32 alpha0;
    f32 alpha2;

    lbl_1_bss_14 = (lbl_1_bss_14 + 1) % 360;
    lbl_1_bss_488.slots->cloud[1].rot[1] = 2.0 * sin((3.141592653589793 * (f64) lbl_1_bss_14) / 180.0);
    Hu3DModelRotSet(lbl_1_bss_488.slots->cloud[1].model, 0.0f, lbl_1_bss_488.slots->cloud[1].rot[1], 0.0f);
    switch (lbl_1_bss_8) {
    case 0:
        alpha0 = lbl_1_data_27C;
        model0 = &Hu3DData[lbl_1_bss_488.slots->cloud[1].model];
        hsf0 = model0->hsf;
        mat0 = hsf0->material;
        for (k0 = 0; k0 < model0->hsf->materialNum; k0++, mat0++) {
            mat0->invAlpha = alpha0;
        }
        lbl_1_bss_8++;
        return;
    case 1:
        if (MgSeqModeGet() == 5 && lbl_1_bss_488.state == 2) {
            if (lbl_1_bss_4++ > 0x1E) {
                lbl_1_bss_8++;
                lbl_1_bss_4 = 0;
                return;
            }
        }
        break;
    case 2:
        lbl_1_bss_4++;
        lbl_1_data_27C = 1.0 - (0.4 * sin((3.141592653589793 * (f64) ((lbl_1_bss_4 * 0x5A) / 16)) / 180.0));
        alpha2 = lbl_1_data_27C;
        model2 = &Hu3DData[lbl_1_bss_488.slots->cloud[1].model];
        hsf2 = model2->hsf;
        mat2 = hsf2->material;
        for (k2 = 0; k2 < model2->hsf->materialNum; k2++, mat2++) {
            mat2->invAlpha = alpha2;
        }
        if (lbl_1_bss_4 == 0x10) {
            lbl_1_bss_4 = 0;
            lbl_1_bss_8++;
            lbl_1_bss_C = (rand8() % 60) + 0x40;
            return;
        }
        break;
    case 3:
        if (lbl_1_bss_4++ >= lbl_1_bss_C) {
            model3 = &Hu3DData[lbl_1_bss_488.slots->cloud[1].model];
            hsf3 = model3->hsf;
            mat3 = hsf3->material;
            for (k3 = 0; k3 < model3->hsf->materialNum; k3++, mat3++) {
                mat3->invAlpha = 1.0f;
            }
            lbl_1_bss_10 = (lbl_1_bss_10 + 1) % 5;
            if (lbl_1_bss_10 == 1 || lbl_1_bss_10 == 4) {
                lbl_1_bss_8 = 2;
            } else {
                lbl_1_bss_8++;
            }
            lbl_1_bss_4 = 0;
            return;
        }
        break;
    case 4:
        if (lbl_1_bss_4++ >= 6) {
            model4 = &Hu3DData[lbl_1_bss_488.slots->cloud[1].model];
            hsf4 = model4->hsf;
            mat4 = hsf4->material;
            for (k4 = 0; k4 < model4->hsf->materialNum; k4++, mat4++) {
                mat4->invAlpha = 0.6f;
            }
            lbl_1_bss_8 = 2;
            lbl_1_bss_4 = 0;
        }
        break;
    }
}

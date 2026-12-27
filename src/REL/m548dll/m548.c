#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/charman.h"
#include "game/sprite.h"
#include "game/audio.h"
#include "game/printfunc.h"
#include "game/mg/timer.h"
#include "datanum/char.h"

#include "REL/m548dll.h"



void fn_1_15C(s16 arg0, s16 frameNo);
void fn_1_8C0(s16 mode, s16 frameNo);
void fn_1_934(s16 arg0, s16 frameNo);
void fn_1_9B4(s16 mode, s16 frameNo);
void fn_1_9FC(s16 arg0, s16 frameNo);
void fn_1_A54(s16 mode, s16 frameNo);
void fn_1_A78(s16 mode, s16 frameNo);
void fn_1_A9C(s16 mode, s16 frameNo);
void fn_1_AD0(s16 mode, s16 frameNo);
void fn_1_AD4(s16 arg0);
void fn_1_D6C(void);
void fn_1_1204(OMOBJ *obj);
void fn_1_1264(s16 arg0);
void fn_1_167C(void);
void fn_1_194C(void);
s32 fn_1_196C(void);
void fn_1_19A4(OMOBJ *obj);
void fn_1_1CB4(void);
void fn_1_1D84(OMOBJ *obj);
extern int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

extern s32 lbl_1_data_398;

M548Layout lbl_1_data_0[0xD] = {
    { 148.03f, 173.65f, 138.69f, 182.5f, 125.0f, 207.0f },
    { 154.95f, 180.53f, 142.9f, 190.31f, 141.0f, 217.0f },
    { 126.02f, 206.1f, 101.54f, 218.15f, 127.0f, 233.0f },
    { 131.71f, 199.45f, 90.45f, 191.7f, 130.0f, 210.0f },
    { 151.55f, 240.86f, 116.39f, 246.55f, 144.0f, 228.0f },
    { 124.06f, 202.75f, 100.98f, 214.31f, 126.0f, 227.0f },
    { 130.47f, 206.43f, 117.83f, 236.28f, 138.5f, 228.2f },
    { 126.35f, 195.32f, 111.63f, 202.39f, 126.0f, 196.0f },
    { 83.79f, 228.14f, 62.16f, 227.45f, 130.0f, 276.0f },
    { 122.57f, 164.46f, 108.48f, 208.13f, 109.0f, 181.0f },
    { 122.57f, 164.46f, 108.48f, 208.13f, 109.0f, 181.0f },
    { 122.57f, 164.46f, 108.48f, 208.13f, 109.0f, 181.0f },
    { 122.57f, 164.46f, 108.48f, 208.13f, 109.0f, 181.0f },
};

s32 lbl_1_data_138[12] = {
    0x6A0000, 0x6A0001, 0x6A0002, 0x6A0003, 0x6A0004, 0x6A0005,
    0x6A0006, 0x6A0007, 0x6A0008, 0x6A0009, 0x6A000A, 0x6A000B,
};

s32 lbl_1_data_168[7] = { 0x6A000C, 0x6A000D, 0x6A000E, 0x6A000E, 0x6A000E, 0x6A000E, 0x6A000E };

M548Anim lbl_1_data_184[0xD] = {
    { { 0x008C0000, 0x008C0023, 0x008C0022, 0x008C0006, 0x008C0079 } },
    { { 0x00330000, 0x00330023, 0x00330022, 0x00330006, 0x00330079 } },
    { { 0x00B70000, 0x00B70023, 0x00B70022, 0x00B70006, 0x00B70079 } },
    { { 0x00ED0000, 0x00ED0023, 0x00ED0022, 0x00ED0006, 0x00ED0079 } },
    { { 0x00E60000, 0x00E60023, 0x00E60022, 0x00E60006, 0x00E60079 } },
    { { 0x00170000, 0x00170023, 0x00170022, 0x00170006, 0x00170079 } },
    { { 0x00E00000, 0x00E00023, 0x00E00022, 0x00E00006, 0x00E00079 } },
    { { 0x002D0000, 0x002D0023, 0x002D0022, 0x002D0006, 0x002D0079 } },
    { { 0x00C90000, 0x00C90023, 0x00C90022, 0x00C90006, 0x00C90079 } },
    { { 0x00B00000, 0x00B00023, 0x00B00022, 0x00B00006, 0x00B00079 } },
    { { 0x00B00000, 0x00B00023, 0x00B00022, 0x00B00006, 0x00B00079 } },
    { { 0x00B00000, 0x00B00023, 0x00B00022, 0x00B00006, 0x00B00079 } },
    { { 0x00B00000, 0x00B00023, 0x00B00022, 0x00B00006, 0x00B00079 } },
};

M548Pair lbl_1_data_288[13] = {
    { 0.0f, -0.15f }, { -5.0f, -0.3f }, { 10.0f, -0.25f }, { 0.0f, -0.1f },
    { -5.0f, -0.35f }, { 10.0f, -0.25f }, { -10.0f, -0.5f }, { 0.0f, 0.2f },
    { 0.0f, -0.15f }, { 0.0f, -0.15f }, { 0.0f, -0.15f }, { 0.0f, -0.15f },
    { 0.0f, -0.15f },
};

MGSEQ_PARAM lbl_1_data_2F0 = {
    0,
    0,
    fn_1_15C,
    fn_1_8C0,
    fn_1_934,
    fn_1_9B4,
    fn_1_9FC,
    fn_1_A54,
    fn_1_A78,
    fn_1_A9C,
    fn_1_AD0,
};

M548DrawFunc lbl_1_data_318[8] = {
    fn_1_2AD4,
    fn_1_309C,
    fn_1_2AD4,
    fn_1_309C,
    fn_1_3DCC,
    fn_1_54C0,
    fn_1_59FC,
    fn_1_5D84,
};

char lbl_1_data_338[0x19] = "test11_tex_we-itemhook-r";
char lbl_1_data_351[8] = "POStest";
char lbl_1_data_359[7] = "X=%.2f";
char lbl_1_data_360[7] = "Y=%.2f";
char lbl_1_data_367[7] = "Z=%.2f";
char lbl_1_data_36E[0xB] = "BOM X=%.2f";
char lbl_1_data_379[0xB] = "BOM Y=%.2f";
char lbl_1_data_384[0xB] = "BOM Z=%.2f";
char lbl_1_data_38F[9] = "m548time";

M548Rand lbl_1_bss_0[2];
s32 lbl_1_bss_20[2];
f32 lbl_1_bss_28;
M548Pos lbl_1_bss_38;
M548Pos lbl_1_bss_44;
s16 lbl_1_bss_50;
MGTIMER *lbl_1_bss_54;
OMCAMERAVIEW lbl_1_bss_58[8];
s16 lbl_1_bss_138[2][7];
M548Models lbl_1_bss_154;
M548Layout lbl_1_bss_384[2];
s16 lbl_1_bss_3B4;
M548Mot lbl_1_bss_3B8;
M548Ctl lbl_1_bss_3D0;
M548Work lbl_1_bss_3F0;
s16 lbl_1_bss_5D0;
M548Count lbl_1_bss_5D2;



typedef void (*M548VoidFunc)(void);
extern M548VoidFunc _ctors[];
extern M548VoidFunc _dtors[];
void ObjectSetup(void);

int _prolog(void)
{
    M548VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    M548VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    fn_1_6104(&lbl_1_bss_3F0, &lbl_1_bss_154, lbl_1_data_138);
    lbl_1_bss_3F0.chara[0].objMan = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_3F0.chara[0].objMan);
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, omOutView);
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_6890);
    MgSeqCreate(&lbl_1_data_2F0);
}

void fn_1_15C(s16 arg0, s16 frameNo)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    s32 i;
    s16 light;

    lbl_1_bss_3D0.unk4 = 9;
    fn_1_6350(1);
    fn_1_65E8(lbl_1_data_184[lbl_1_bss_3F0.chara[0].charNo].ids, lbl_1_data_184[lbl_1_bss_3F0.chara[1].charNo].ids);
    fn_1_660C(lbl_1_bss_138[0], lbl_1_bss_138[1]);
    fn_1_6630();
    for (i = 0; i < 2; i++) {
        lbl_1_bss_384[i].unk0 = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unk0;
        lbl_1_bss_384[i].unk4 = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unk4;
        lbl_1_bss_384[i].unk8 = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unk8;
        lbl_1_bss_384[i].unkC = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unkC;
        lbl_1_bss_384[i].unk10 = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unk10;
        lbl_1_bss_384[i].unk14 = lbl_1_data_0[lbl_1_bss_3F0.chara[i].charNo].unk14;
    }
    fn_1_167C();
    fn_1_6D4C();
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_6EA0);
    for (i = 0; i < 2; i++) {
        CharMotionUpdateSet(lbl_1_bss_3F0.chara[i].charNo, lbl_1_data_184[lbl_1_bss_3F0.chara[i].charNo].ids[1], 0);
    }
    lbl_1_bss_58[0].center.x = Center.x = -lbl_1_bss_384[0].unk10;
    lbl_1_bss_58[0].center.y = Center.y = lbl_1_bss_384[0].unk14;
    lbl_1_bss_58[0].center.z = Center.z = 0.0f;
    lbl_1_bss_58[0].rot.x = CRot.x = -20.0f;
    lbl_1_bss_58[0].rot.y = CRot.y = 0.0f;
    lbl_1_bss_58[0].rot.z = CRot.z = 0.0f;
    lbl_1_bss_58[0].zoom = CZoom = 200.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(light);
    Hu3DGLightStaticSet(light, 1);
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_1204);
    fn_1_1CB4();
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_1D84);
    fn_1_4F44();
    Hu3DBGColorSet(0xBA, 0xF5, 0xFF);
    Hu3DShadowCreate(45.0f, 20.0f, 10000.0f);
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
    Hu3DShadowPosSet(&pos, &up, &target);
    Hu3DShadowSizeSet(0xC8);
    Hu3DModelShadowSet(lbl_1_bss_3F0.slots->chara[0].model);
    Hu3DModelShadowSet(lbl_1_bss_3F0.slots->chara[1].model);
    Hu3DModelShadowSet(lbl_1_bss_3F0.slots->shadow.model);
    lbl_1_bss_3F0.rec[0].motion = 1;
    lbl_1_bss_3F0.rec[0].speed = 0.0f;
    lbl_1_bss_3F0.rec[0].time = 50.0f;
    lbl_1_bss_3F0.rec[0].attrReset = 0x40000001;
    lbl_1_bss_3F0.rec[1].motion = 0;
    lbl_1_bss_3F0.rec[1].speed = 1.0f;
    lbl_1_bss_3F0.rec[1].time = 0.0f;
    lbl_1_bss_3F0.rec[1].attr = 0x40000001; // ORIGINAL BUG: record 0 sets attrReset, record 1 sets attr
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_19A4);
    lbl_1_bss_20[0] = lbl_1_bss_20[1] = 0;
    omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_70B0);
    lbl_1_bss_54 = 0;
    MgSeqModeDelaySet(arg0 + 1, -1);
    MgSeqModeNext();
}

void fn_1_8C0(s16 mode, s16 frameNo)
{
    if (WipeCheckEnd() == 0) {
        switch (lbl_1_bss_3F0.state) {
        case 0:
            fn_1_23A4();
            break;
        case 1:
            fn_1_257C();
            break;
        case 2:
            fn_1_282C();
            break;
        }
    }
    fn_1_202C();
}

void fn_1_934(s16 arg0, s16 frameNo)
{
    lbl_1_bss_3F0.state = 0;
    lbl_1_bss_3F0.substate = 0;
    MgSeqModeDelaySet(arg0 + 1, -1);
    fn_1_202C();
    if (lbl_1_data_398 < 0) {
        lbl_1_data_398 = HuAudBGMPlay(0x3B);
    }
}

void fn_1_9B4(s16 mode, s16 frameNo)
{
    lbl_1_data_318[lbl_1_bss_3F0.state]();
    fn_1_202C();
}

void fn_1_9FC(s16 arg0, s16 frameNo)
{
    MgSeqModeDelaySet(arg0 + 1, -1);
    lbl_1_bss_3F0.state = 0;
    lbl_1_bss_3F0.substate = 0;
    fn_1_202C();
}

void fn_1_A54(s16 mode, s16 frameNo)
{
    fn_1_5DF4();
    fn_1_202C();
}

void fn_1_A78(s16 mode, s16 frameNo)
{
    fn_1_202C();
    MgSeqModeNext();
}

void fn_1_A9C(s16 mode, s16 frameNo)
{
    fn_1_202C();
    if (WipeCheckEnd() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_AD0(s16 mode, s16 frameNo)
{
}

void fn_1_AD4(s16 arg0)
{
    s32 btn;
    s32 btnDown;
    s32 stickX;
    s32 stickY;
    s32 subStickX;
    s32 subStickY;
    s32 absX;
    s32 dzX;
    s32 absY;
    s32 dzY;
    s32 absSubX;
    s32 dzSubX;
    s32 absSubY;
    s32 dzSubY;

    /* The original keeps these reads and stick deadzone computations; their results are unused. */
    btn = HuPadBtn[arg0];
    btnDown = HuPadBtnDown[arg0];
    stickX = (s8) HuPadStkX[arg0];
    if (stickX >= 0) {
        absX = (s8) stickX;
    } else {
        absX = -(s8) stickX;
    }
    if (absX < 10) {
        dzX = 0;
    } else {
        dzX = (s8) stickX;
    }
    stickX = (s8) dzX;
    stickY = (s8) HuPadStkY[arg0];
    if (stickY >= 0) {
        absY = (s8) stickY;
    } else {
        absY = -(s8) stickY;
    }
    if (absY < 10) {
        dzY = 0;
    } else {
        dzY = (s8) stickY;
    }
    stickY = (s8) dzY;
    subStickX = (s8) HuPadSubStkX[arg0];
    if (subStickX >= 0) {
        absSubX = (s8) subStickX;
    } else {
        absSubX = -(s8) subStickX;
    }
    if (absSubX < 8) {
        dzSubX = 0;
    } else {
        dzSubX = (s8) subStickX;
    }
    subStickX = (s8) dzSubX;
    subStickY = (s8) HuPadSubStkY[arg0];
    if (subStickY >= 0) {
        absSubY = (s8) subStickY;
    } else {
        absSubY = -(s8) subStickY;
    }
    if (absSubY < 8) {
        dzSubY = 0;
    } else {
        dzSubY = (s8) subStickY;
    }
    subStickY = (s8) dzSubY;
    if (btnDown & 0x400) {
        lbl_1_bss_44.z += 10.0f;
    }
    if (btnDown & 0x800) {
        lbl_1_bss_44.z -= 10.0f;
    }
    if (btnDown & 8) {
        lbl_1_bss_44.y += 1.0f;
    }
    if (btnDown & 4) {
        lbl_1_bss_44.y -= 1.0f;
    }
    if (btnDown & 1) {
        lbl_1_bss_44.x = lbl_1_bss_44.x - 1.0f;
    }
    if (btnDown & 2) {
        lbl_1_bss_44.x = lbl_1_bss_44.x + 1.0f;
    }
}

// Debug position readout; the pad block below is the same marker mover as fn_1_AD4, with pad 2.
void fn_1_D6C(void)
{
    HuVecF pos;
    s32 btn;
    s32 btnDown;
    s32 subStickY;
    s32 subStickX;
    s32 stickY;
    s32 stickX;
    s32 absX;
    s32 dzX;
    s32 absY;
    s32 dzY;
    s32 absSubX;
    s32 dzSubX;
    s32 absSubY;
    s32 dzSubY;

    if (lbl_1_bss_3F0.slots->chara[0].model != 0) {
        Hu3DModelObjPosGet(lbl_1_bss_3F0.slots->chara[0].model, lbl_1_data_338, &pos);
    }
    print8(8, 0x90, 1.5f, lbl_1_data_351);
    print8(8, 0x9C, 1.5f, lbl_1_data_359, pos.x);
    print8(8, 0xA8, 1.5f, lbl_1_data_360, pos.y);
    print8(8, 0xB4, 1.5f, lbl_1_data_367, pos.z);
    if (lbl_1_bss_3F0.slots->chara[1].model != 0) {
        Hu3DModelObjPosGet(lbl_1_bss_3F0.slots->chara[1].model, lbl_1_data_338, &pos);
    }
    print8(8, 0xC0, 1.5f, lbl_1_data_351);
    print8(8, 0xCC, 1.5f, lbl_1_data_359, pos.x);
    print8(8, 0xD8, 1.5f, lbl_1_data_360, pos.y);
    print8(8, 0xE4, 1.5f, lbl_1_data_367, pos.z);
    btn = HuPadBtn[2];
    btnDown = HuPadBtnDown[2];
    stickX = (s8) HuPadStkX[2];
    if (stickX >= 0) {
        absX = (s8) stickX;
    } else {
        absX = -(s8) stickX;
    }
    if (absX < 10) {
        dzX = 0;
    } else {
        dzX = (s8) stickX;
    }
    stickX = (s8) dzX;
    stickY = (s8) HuPadStkY[2];
    if (stickY >= 0) {
        absY = (s8) stickY;
    } else {
        absY = -(s8) stickY;
    }
    if (absY < 10) {
        dzY = 0;
    } else {
        dzY = (s8) stickY;
    }
    stickY = (s8) dzY;
    subStickX = (s8) HuPadSubStkX[2];
    if (subStickX >= 0) {
        absSubX = (s8) subStickX;
    } else {
        absSubX = -(s8) subStickX;
    }
    if (absSubX < 8) {
        dzSubX = 0;
    } else {
        dzSubX = (s8) subStickX;
    }
    subStickX = (s8) dzSubX;
    subStickY = (s8) HuPadSubStkY[2];
    if (subStickY >= 0) {
        absSubY = (s8) subStickY;
    } else {
        absSubY = -(s8) subStickY;
    }
    if (absSubY < 8) {
        dzSubY = 0;
    } else {
        dzSubY = (s8) subStickY;
    }
    subStickY = (s8) dzSubY;
    if (btnDown & 0x400) {
        lbl_1_bss_44.z += 10.0f;
    }
    if (btnDown & 0x800) {
        lbl_1_bss_44.z -= 10.0f;
    }
    if (btnDown & 8) {
        lbl_1_bss_44.y += 1.0f;
    }
    if (btnDown & 4) {
        lbl_1_bss_44.y -= 1.0f;
    }
    if (btnDown & 1) {
        lbl_1_bss_44.x = lbl_1_bss_44.x - 1.0f;
    }
    if (btnDown & 2) {
        lbl_1_bss_44.x = lbl_1_bss_44.x + 1.0f;
    }
    print8(8, 0xF0, 1.5f, lbl_1_data_36E, lbl_1_bss_44.x);
    print8(8, 0xFC, 1.5f, lbl_1_data_379, lbl_1_bss_44.y);
    print8(8, 0x108, 1.5f, lbl_1_data_384, lbl_1_bss_44.z);
}

void fn_1_1204(OMOBJ *obj)
{
    Hu3DModelPosSet(lbl_1_bss_50, lbl_1_bss_44.x, lbl_1_bss_44.y + lbl_1_bss_28, lbl_1_bss_44.z);
}

// Debug camera control (pad arg0): zoom/centre/rotation adjust.
void fn_1_1264(s16 arg0)
{
    s32 btnDown;
    s32 stickX;
    s32 stickY;
    s32 subStickX;
    s32 subStickY;
    s32 btn;
    s32 absX;
    s32 dzX;
    s32 absY;
    s32 dzY;
    s32 absSubX;
    s32 dzSubX;
    s32 absSubY;
    s32 dzSubY;

    btn = HuPadBtn[arg0];
    btnDown = HuPadBtnDown[arg0];
    stickX = (s8) HuPadStkX[arg0];
    if (stickX >= 0) {
        absX = (s8) stickX;
    } else {
        absX = -(s8) stickX;
    }
    if (absX < 10) {
        dzX = 0;
    } else {
        dzX = (s8) stickX;
    }
    stickX = (s8) dzX;
    stickY = (s8) HuPadStkY[arg0];
    if (stickY >= 0) {
        absY = (s8) stickY;
    } else {
        absY = -(s8) stickY;
    }
    if (absY < 10) {
        dzY = 0;
    } else {
        dzY = (s8) stickY;
    }
    stickY = (s8) dzY;
    subStickX = (s8) HuPadSubStkX[arg0];
    if (subStickX >= 0) {
        absSubX = (s8) subStickX;
    } else {
        absSubX = -(s8) subStickX;
    }
    if (absSubX < 8) {
        dzSubX = 0;
    } else {
        dzSubX = (s8) subStickX;
    }
    subStickX = (s8) dzSubX;
    subStickY = (s8) HuPadSubStkY[arg0];
    if (subStickY >= 0) {
        absSubY = (s8) subStickY;
    } else {
        absSubY = -(s8) subStickY;
    }
    if (absSubY < 8) {
        dzSubY = 0;
    } else {
        dzSubY = (s8) subStickY;
    }
    subStickY = (s8) dzSubY;
    if (btn & 0x400) {
        CZoom += 20.0f;
    }
    if (btn & 0x800) {
        CZoom -= 20.0f;
    }
    if ((s8) stickX > 0) {
        Center.x += 10.0f;
    }
    if ((s8) stickX < 0) {
        Center.x -= 10.0f;
    }
    if ((s8) stickY > 0) {
        Center.y += 10.0f;
    }
    if ((s8) stickY < 0) {
        Center.y -= 10.0f;
    }
    if ((s8) subStickX > 0) {
        CRot.y += 1.0f;
    }
    if ((s8) subStickX < 0) {
        CRot.y -= 1.0f;
    }
    if ((s8) subStickY > 0) {
        CRot.x += 1.0f;
    }
    if ((s8) subStickY < 0) {
        CRot.x -= 1.0f;
    }
    if (btn & 0x2000) {
        CRot.z += 1.0f;
    }
    if (btn & 0x4000) {
        CRot.z -= 1.0f;
    }
    if (btn & 8) {
        Center.z += 10.0f;
    }
    if (btn & 4) {
        Center.z -= 10.0f;
    }
}

void fn_1_167C(void)
{
    HU3DMODELID model;
    s32 i;

    model = lbl_1_bss_3F0.slots->shadow.model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_168[0], 0x10000000, HEAP_MODEL));
    lbl_1_bss_50 = model;
    Hu3DModelAttrSet(model, 1);
    Hu3DModelPosSet(model, -140.0f, 215.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelCameraSet(model, 1);
    Hu3DModelAttrReset(model, 1);
    lbl_1_bss_3B4 = Hu3DTexScrollCreate(model, lbl_1_data_38F);
    lbl_1_bss_44.x = -lbl_1_bss_384[0].unk10;
    lbl_1_bss_44.y = lbl_1_bss_384[0].unk14;
    lbl_1_bss_44.z = 0.0f;
    lbl_1_bss_38.x = 0.0f;
    lbl_1_bss_38.y = 0.0f;
    lbl_1_bss_38.z = 0.0f;
    for (i = 0; i < 5; i++) {
        model = lbl_1_bss_3F0.slots->extra[i].model = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_168[i + 1], 0x10000000, HEAP_MODEL));
        Hu3DModelAttrSet(model, 1);
        Hu3DModelPosSet(model, -500.0f + (1000.0f * (f32) i), 500.0f, 200.0f);
        Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(model, 7);
        Hu3DModelCameraSet(model, 1);
        Hu3DMotionSpeedSet(model, 1.0f);
        Hu3DMotionTimeSet(model, 0.0f);
    }
    fn_1_5014(1);
}

void fn_1_194C(void)
{
    lbl_1_bss_20[0] = lbl_1_bss_20[1] = 0;
}

s32 fn_1_196C(void)
{
    return lbl_1_bss_20[lbl_1_bss_3D0.unk6] % 32;
}

void fn_1_19A4(OMOBJ *obj)
{
    s32 i;
    f32 scaleY;

    lbl_1_bss_28 = 0.0f;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_3F0.rec[i].time == 50.0f || lbl_1_bss_3F0.rec[i].time == 51.0f) {
            if (lbl_1_bss_3F0.rec[i].motion == 1) {
                lbl_1_bss_20[i] = (lbl_1_bss_20[i] + 1) % 64;
                scaleY = 1.0 - (0.01f * sin((3.141592653589793 * (f64) ((lbl_1_bss_20[i] * 0x168) / 64)) / 180.0));
                Hu3DModelScaleSet(lbl_1_bss_3F0.slots->chara[i].model, 1.0f, scaleY, 1.0f);
                lbl_1_bss_28 = -1.0 * sin((3.141592653589793 * (f64) ((lbl_1_bss_20[i] * 0x168) / 64)) / 180.0);
            } else {
                lbl_1_bss_20[i] = 0;
                Hu3DModelScaleSet(lbl_1_bss_3F0.slots->chara[i].model, 1.0f, 1.0f, 1.0f);
            }
        } else {
            lbl_1_bss_20[i] = 0;
            Hu3DModelScaleSet(lbl_1_bss_3F0.slots->chara[i].model, 1.0f, 1.0f, 1.0f);
        }
    }
}

void fn_1_1CB4(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        lbl_1_bss_0[i].unk0 = 0;
        lbl_1_bss_0[i].unk4 = 0;
        lbl_1_bss_0[i].unk8 = (rand8() % 10) + 0x1E;
        lbl_1_bss_0[i].unkC = (rand8() % 2) + 6;
    }
}

// NONMATCHING: stick and pad reads are kept as dead locals; remaining diff is operand order of float updates

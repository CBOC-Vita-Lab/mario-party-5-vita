#include "game/audio.h"
#include "game/charman.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/process.h"
#include "math.h"

#include "REL/m574Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// TODO(shared header): other m574Dll units
void fn_1_1044(void);
void fn_1_2028(HUPROCESS *process);
void fn_1_20C8(void);
void fn_1_6650(HUPROCESS *process);
void fn_1_66F0(void);
s32 fn_1_6CC8(s32 side);
void fn_1_7130(HUPROCESS *process);
void fn_1_71B8(void);
s32 fn_1_7948(s32 side);
s32 fn_1_797C(void);
void fn_1_7A48(HUPROCESS *process);
void fn_1_7AD0(void);
void fn_1_E98(HUPROCESS *process);

void ObjectSetup(void);
void fn_1_348(s16 mode, s16 frameNo);
void fn_1_3B8(s16 mode, s16 frameNo);
void fn_1_548(s16 mode, s16 frameNo);
void fn_1_54C(s16 mode, s16 frameNo);
void fn_1_5A8(s16 mode, s16 frameNo);
void fn_1_730(s16 mode, s16 frameNo);
void fn_1_82C(s16 mode, s16 frameNo);
void fn_1_8E4(s16 mode, s16 frameNo);
void fn_1_8E8(s16 mode, s16 frameNo);

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

OMCAMERAVIEW lbl_1_data_0[2] = {
    { { 0.0f, 1350.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1180.0f },
    { { 0.0f, 800.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 2750.0f },
};
Vec lbl_1_data_38 = { 100.0f, 800.0f, -100.0f };
Vec lbl_1_data_44 = { 0.3f, -0.8f, 0.3f };
Vec lbl_1_data_50 = { 20.0f, 45.0f, 1000.0f };
GXColor lbl_1_data_5C = { 0xFF, 0xFF, 0xFF, 0xFF };
Vec lbl_1_data_60 = { 0.0f, 1000.0f, 1500.0f };
Vec lbl_1_data_6C = { 0.0f, 0.0f, 1.0f };
Vec lbl_1_data_78 = { 0.0f, 0.0f, 0.0f };
MGSEQ_PARAM lbl_1_data_84 = {
    60,
    1,
    fn_1_348,
    fn_1_3B8,
    fn_1_548,
    fn_1_54C,
    fn_1_5A8,
    fn_1_730,
    fn_1_82C,
    fn_1_8E4,
    fn_1_8E8,
};

static s16 lbl_1_bss_0[4];
static s16 lbl_1_bss_8[4];
static s16 lbl_1_bss_10[4];
static s32 lbl_1_bss_18;
static s16 lbl_1_bss_1C;
static s16 lbl_1_bss_1E;
static s32 lbl_1_bss_20;
static s32 lbl_1_bss_24;
static s32 lbl_1_bss_28;
static s32 lbl_1_bss_2C;
static OMOBJ *lbl_1_bss_30;
static HUPROCESS *lbl_1_bss_34;

void ObjectSetup(void)
{
    Mtx mtx;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec back = { 0.0f, 0.0f, -1.0f };
    Vec aim;
    Vec pos;
    HU3DLIGHT *light;

    lbl_1_bss_2C = 0;
    lbl_1_bss_20 = 0;
    lbl_1_bss_1E = 60;
    lbl_1_bss_18 = -1;
    lbl_1_bss_34 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_34);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 10000.0f, 1.2f);
#ifdef TARGET_PC
    /* 16:9: the board goes on at both sides (kBackdrop in ws_overrides.c), with the reel windows of its copy just in view: the board's sky instead of black holes */
    Hu3DBGColorSet(0x7A, 0xAC, 0xB6);
#endif
    lbl_1_bss_30 = omAddObjEx(lbl_1_bss_34, 0x7FDA, 0, 0, -1, omOutView);
    omCameraViewSet(lbl_1_data_0);
    lbl_1_bss_1C = Hu3DGLightCreateV(&lbl_1_data_38, &lbl_1_data_44, &lbl_1_data_5C);
    Hu3DGLightInfinitytSet(lbl_1_bss_1C);
    light = &Hu3DGlobalLight[lbl_1_bss_1C];
    light->type |= 0x8000;
    aim.x = aim.y = aim.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = lbl_1_data_50.z;
    mtxRot(mtx, lbl_1_data_50.x, lbl_1_data_50.y, 0.0f);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DGLightPosAimSetV(lbl_1_bss_1C, &pos, &aim);
    Hu3DShadowCreate(80.0f, 20.0f, 5000.0f);
    Hu3DShadowPosSet(&lbl_1_data_60, &lbl_1_data_6C, &lbl_1_data_78);
    Hu3DShadowColSet(0x32, 0x32, 0x32);
    Hu3DShadowSizeSet(0xF0);
    MgSeqCreate(&lbl_1_data_84);
}

void fn_1_348(s16 mode, s16 frameNo)
{
    fn_1_7130(lbl_1_bss_34);
    fn_1_7A48(lbl_1_bss_34);
    fn_1_2028(lbl_1_bss_34);
    fn_1_E98(lbl_1_bss_34);
    fn_1_6650(lbl_1_bss_34);
    MgSeqModeNext();
}

// NONMATCHING: switch dispatch emits one extra beq for the empty case 4 (same behaviour)
void fn_1_3B8(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_28 = 0;
        lbl_1_bss_24 = 0;
    }
    if (lbl_1_bss_18 == -1 && frameNo >= 0x12) {
        lbl_1_bss_18 = HuAudBGMPlay(0x54);
    }
    switch (lbl_1_bss_28) {
        case 0:
            if (++lbl_1_bss_24 >= 0x1E) {
                lbl_1_bss_28++;
                omCameraViewMove(&lbl_1_data_0[1], 0x5A, 1);
        // ORIGINAL QUIRK: cases 1 and 2 are nested inside the previous case's if
        case 1:
                if (omCameraViewCheck(1) != 0) {
                    lbl_1_bss_28++;
                    lbl_1_bss_24 = 0;
        case 2:
                    if (++lbl_1_bss_24 >= 0x5A) {
                        lbl_1_bss_28++;
                        MgSeqModeNext();
                    }
                }
            }
            break;
        case 4:
            break;
    }
}

void fn_1_548(s16 mode, s16 frameNo)
{
}

void fn_1_54C(s16 mode, s16 frameNo)
{
    lbl_1_bss_1E = 60 - (frameNo / 60);
    if (lbl_1_bss_1E < 0) {
        lbl_1_bss_1E = 0;
    }
}

void fn_1_5A8(s16 mode, s16 frameNo)
{
    s32 scoreL;
    s32 scoreR;
    s32 i;
    u16 winner;

    if (frameNo == 0) {
        if (lbl_1_bss_18 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_18, 100);
            lbl_1_bss_18 = -1;
        }
        lbl_1_bss_1E = 0;
        scoreL = fn_1_7948(0);
        scoreR = fn_1_7948(1);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_10[i] = -1;
            if ((scoreL > scoreR && lbl_1_bss_8[i] == 0) || (scoreL < scoreR && lbl_1_bss_8[i] == 1)) {
                lbl_1_bss_10[i] = lbl_1_bss_0[i];
            }
        }
        winner = MgSeqWinnerSet(lbl_1_bss_10[0], lbl_1_bss_10[1], lbl_1_bss_10[2], lbl_1_bss_10[3]);
        lbl_1_bss_20 = fn_1_797C();
    }
}

void fn_1_730(s16 mode, s16 frameNo)
{
    s32 wait;

    if (frameNo == 0) {
        wait = 0;
        while (fn_1_6CC8(0) != 0 || fn_1_6CC8(1) != 0) {
            if (omSysExitReq != 0) {
                break;
            }
            if (++wait > 300) {
                break;
            }
            HuPrcVSleep();
        }
    }
    if (frameNo == 0x5A && lbl_1_bss_20 != 0 && _CheckFlag(FLAG_MG_PRACTICE) == 0) {
        HuAudJinglePlay(0x86);
    }
    if ((lbl_1_bss_20 == 0 || _CheckFlag(FLAG_MG_PRACTICE) != 0) && frameNo >= 0x5A) {
        MgSeqModeNext();
    }
}

void fn_1_82C(s16 mode, s16 frameNo)
{
    s32 i;
    s16 bonus;

    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_10[i] >= 0) {
                bonus = GWMgCoinBonusGet(i) + 10;
                GWMgCoinBonusSet(i, bonus);
            }
        }
    }
}

void fn_1_8E4(s16 mode, s16 frameNo)
{
}

void fn_1_8E8(s16 mode, s16 frameNo)
{
    fn_1_20C8();
    fn_1_66F0();
    fn_1_1044();
    fn_1_7AD0();
    fn_1_71B8();
}

s16 fn_1_918(void)
{
    return lbl_1_bss_1E;
}

s16 fn_1_928(s32 idx)
{
    return lbl_1_bss_10[idx];
}

u32 fn_1_940(u32 side)
{
    s32 i;
    u32 result;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_10[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (side == lbl_1_bss_8[i]) {
            if (lbl_1_bss_10[i] >= 0) {
                result = 1;
            } else {
                result = -1;
            }
            return result;
        }
    }
    return side;
}

void fn_1_9FC(s32 idx, s32 side, s32 charNo)
{
    idx &= 3;
    lbl_1_bss_8[idx] = side;
    lbl_1_bss_0[idx] = charNo;
}

s16 fn_1_A34(u32 side, u32 nth)
{
    s32 i;
    u32 count = 0;

    for (i = 0; i < 4; i++) {
        if (side == lbl_1_bss_8[i]) {
            if (nth == count) {
                return lbl_1_bss_0[i];
            }
            count++;
        }
    }
    return -1;
}

void fn_1_AAC(void)
{
    if (++lbl_1_bss_2C == 4) {
        CharLoseVoicePlay(lbl_1_bss_0[0], lbl_1_bss_0[1], lbl_1_bss_0[2], lbl_1_bss_0[3]);
    }
}

s32 fn_1_B20(f32 x)
{
    s32 pan;

    x *= 0.11111111f;
    pan = 32.0f + x;
    if (pan < 0x20) {
        pan = 0x20;
    }
    if (pan > 0x60) {
        pan = 0x60;
    }
    return pan;
}

s32 fn_1_B7C(Vec *pos)
{
    Vec screen;

    Hu3D3Dto2D(pos, 1, &screen);
    return fn_1_B20(screen.x);
}

void fn_1_C10(s32 seId, Vec *pos)
{
    HuAudFXPlayPan(seId, fn_1_B7C(pos));
}

f32 fn_1_CC8(f32 from, f32 to, f32 rate)
{
    f32 val;
    f32 tmp1;
    f32 tmp2;

    tmp1 = fmod(to - from, 360.0);
    val = tmp1;
    if (val < 0.0f) {
        val += 360.0f;
    }
    if (val > 180.0f) {
        val -= 360.0f;
    }
    tmp2 = fmod(from + rate * val, 360.0);
    val = tmp2;
    if (val < 0.0f) {
        val += 360.0f;
    }
    return val;
}

f32 fn_1_DE4(f32 from, f32 to)
{
    f32 diff;
    f32 tmp;

    tmp = fmod(to - from, 360.0);
    diff = tmp;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

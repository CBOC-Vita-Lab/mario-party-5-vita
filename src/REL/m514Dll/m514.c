#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/mg/seqman.h"
#include "humath.h"
#include "math.h"
#include "string.h"

#include "REL/m514Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Camera helper work (lbl_1_bss_64->data)
typedef struct M514CamWork_s {
    /* 0x0 */ s32 motF; // 1 while the opening camera motion is playing
    /* 0x4 */ HU3DMOTID mot;
    /* 0x6 */ HU3DMODELID camMdl;
} M514CamWork; // size 0x8

void ObjectSetup(void);
void fn_1_3A0(s16 mode, s16 frameNo);
void fn_1_448(s16 mode, s16 frameNo);
void fn_1_540(s16 mode, s16 frameNo);
void fn_1_580(s16 mode, s16 frameNo);
void fn_1_600(s16 mode, s16 frameNo);
void fn_1_7B0(s16 mode, s16 frameNo);
void fn_1_8A0(s16 mode, s16 frameNo);
void fn_1_958(s16 mode, s16 frameNo);
void fn_1_95C(s16 mode, s16 frameNo);
void fn_1_98C(OMOBJ *obj);
void fn_1_9E4(OMOBJ *obj);
void fn_1_14F4(Vec *dir, Vec *target, float dist);
void fn_1_163C(void *motData);
s32 fn_1_16AC(void);

float lbl_1_data_0 = 20.0f;
float lbl_1_data_4 = 25000.0f;
float lbl_1_data_8 = 48.0f;
OMCAMERAVIEW lbl_1_data_C[2] = {
    { { -1500.0f, 1250.0f, 0.0f }, { -10.0f, 0.0f, 0.0f }, 1180.0f },
    { { -2500.0f, 120.0f, 0.0f }, { -15.0f, 0.0f, 0.0f }, 750.0f },
};
Vec lbl_1_data_44 = { 100.0f, 800.0f, -100.0f };
Vec lbl_1_data_50 = { 0.3f, -0.8f, 0.3f };
Vec lbl_1_data_5C = { 40.0f, -60.0f, 1000.0f };
GXColor lbl_1_data_68 = { 0xFF, 0xFF, 0xFF, 0xFF };
float lbl_1_data_6C[9] = { 0.0f, 5000.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
MGSEQ_PARAM lbl_1_data_90 = {
    0,
    1,
    fn_1_3A0,
    fn_1_448,
    fn_1_540,
    fn_1_580,
    fn_1_600,
    fn_1_7B0,
    fn_1_8A0,
    fn_1_958,
    fn_1_95C,
};

s32 lbl_1_bss_0;
s32 lbl_1_bss_4;
s16 lbl_1_bss_8[4];
s16 lbl_1_bss_10[4];
s16 lbl_1_bss_18[4];
s16 lbl_1_bss_20[4];
Vec lbl_1_bss_28;
Vec lbl_1_bss_34;
Vec lbl_1_bss_40;
s32 lbl_1_bss_4C;
s32 lbl_1_bss_50;
s16 lbl_1_bss_54;
s16 lbl_1_bss_56;
s32 lbl_1_bss_58;
s32 lbl_1_bss_5C;
s32 lbl_1_bss_60;
OMOBJ *lbl_1_bss_64;
HUPROCESS *lbl_1_bss_68;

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

void ObjectSetup(void)
{
    Mtx mtx;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec back = { 0.0f, 0.0f, -1.0f };
    s32 i;
    HU3DLIGHT *light;

    lbl_1_bss_60 = 0;
    lbl_1_bss_58 = 0;
    lbl_1_bss_56 = 0;
    lbl_1_bss_50 = -1;
    lbl_1_bss_4C = -1;
    for (i = 0; i < 4; i++) {
#ifdef TARGET_PC
        lbl_1_bss_18[i] = lbl_1_bss_10[i] = -1;
        lbl_1_bss_8[i] = 0;
#else
        // ORIGINAL BUG: index is the constant 4, not i (writes past the end of each array)
        lbl_1_bss_18[4] = lbl_1_bss_10[4] = -1;
        lbl_1_bss_8[4] = 0;
#endif
    }
    lbl_1_bss_68 = omInitObjMan(0x32, 0x2000);
    omGameSysInit(lbl_1_bss_68);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, lbl_1_data_0, lbl_1_data_4, 1.2f);
    lbl_1_bss_64 = omAddObjEx(lbl_1_bss_68, 0x7FDA, 0, 0, -1, fn_1_98C);
    omCameraViewSet(lbl_1_data_C);
    lbl_1_bss_54 = Hu3DGLightCreateV(&lbl_1_data_44, &lbl_1_data_50, &lbl_1_data_68);
    Hu3DGLightInfinitytSet(lbl_1_bss_54);
    light = &Hu3DGlobalLight[lbl_1_bss_54];
    light->type |= 0x8000;
    lbl_1_bss_40.x = lbl_1_bss_40.y = lbl_1_bss_40.z = 0.0f;
    lbl_1_bss_34.x = lbl_1_bss_34.z = 0.0f;
    lbl_1_bss_34.y = lbl_1_data_5C.z;
    mtxRot(mtx, lbl_1_data_5C.x, lbl_1_data_5C.y, 0.0f);
    PSMTXMultVec(mtx, &lbl_1_bss_34, &lbl_1_bss_34);
    Hu3DGLightPosAimSetV(lbl_1_bss_54, &lbl_1_bss_34, &lbl_1_bss_40);
    PSVECSubtract(&lbl_1_bss_40, &lbl_1_bss_34, &lbl_1_bss_28);
    MgSeqCreate(&lbl_1_data_90);
}

void fn_1_3A0(s16 mode, s16 frameNo)
{
    fn_1_8268(lbl_1_bss_68);
    fn_1_5B04(lbl_1_bss_68);
    fn_1_510C(lbl_1_bss_68);
    fn_1_1D9C(lbl_1_bss_68);
    fn_1_4270(lbl_1_bss_68);
    lbl_1_bss_4 = 0;
    lbl_1_bss_0 = 0;
    fn_1_163C(HuDataSelHeapReadNum(0x480005, 0x10000000, HEAP_MODEL));
    MgSeqModeNext();
}

void fn_1_448(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_5C = 0;
    }
    if (lbl_1_bss_4C == -1 && frameNo >= 0x12) {
        lbl_1_bss_4C = HuAudFXPlay(0x6DD);
    }
    switch (lbl_1_bss_5C) {
        case 0:
            if (frameNo >= 0x1E) {
                lbl_1_bss_5C++;
            } else {
                break;
            }
        case 1:
            if (fn_1_16AC() == 0) {
                lbl_1_bss_5C++;
                MgSeqModeNext();
            }
            break;
        case 2:
            break;
    }
}

void fn_1_540(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_50 = HuAudBGMPlay(0x34);
    }
}

void fn_1_580(s16 mode, s16 frameNo)
{
    s32 next = 0;

    if (lbl_1_bss_0 != 0) {
        lbl_1_bss_0 = 0;
        if (++lbl_1_bss_4 >= 4) {
            next = 1;
        }
    }
    if (next != 0) {
        MgSeqModeNext();
    }
}

void fn_1_600(s16 mode, s16 frameNo)
{
    s32 i;
    s32 score;
    s32 maxScore;
    s32 scores[4];
    u16 winner;

    maxScore = 0;
    if (frameNo == 0) {
        if (lbl_1_bss_50 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_50, 100);
            lbl_1_bss_50 = -1;
        }
        lbl_1_bss_56 = 0;
        for (i = 0; i < 4; i++) {
            score = fn_1_95BC(i);
            if (score > maxScore) {
                maxScore = score;
            }
            scores[i] = score;
        }
        for (i = 0; i < 4; i++) {
            lbl_1_bss_20[i] = -1;
            if (lbl_1_bss_8[i] != 0 && maxScore == scores[i]) {
                lbl_1_bss_20[i] = lbl_1_bss_10[i];
            }
        }
        winner = MgSeqWinnerSet(lbl_1_bss_20[0], lbl_1_bss_20[1], lbl_1_bss_20[2], lbl_1_bss_20[3]);
        if (_CheckFlag(0x30002) == 0) {
            lbl_1_bss_58 = fn_1_9820();
        } else {
            fn_1_98F4();
        }
    }
}

void fn_1_7B0(s16 mode, s16 frameNo)
{
    if (_CheckFlag(0x30002) != 0) {
        MgSeqModeSet(9);
        return;
    }
    if (frameNo == 0) {
        lbl_1_data_C[1].center.x = fn_1_9688();
        omCameraViewMove(&lbl_1_data_C[1], 0x48, 0);
    }
    if (frameNo == 0x5A && lbl_1_bss_58 != 0 && _CheckFlag(0x1000F) == 0) {
        HuAudJinglePlay(0x86);
    }
    if ((lbl_1_bss_58 == 0 || _CheckFlag(0x1000F) != 0) && frameNo >= 0x5A) {
        MgSeqModeNext();
    }
}

void fn_1_8A0(s16 mode, s16 frameNo)
{
    s32 i;
    s16 coin;
    s16 cur;

    if (frameNo == 0) {
        for (i = 0; i < 4; i++) {
            if (lbl_1_bss_20[i] >= 0) {
                cur = GwPlayer[i].mgCoinBonus;
                coin = cur + 10;
                if (_CheckFlag(0x1000F) == 0) {
                    GwPlayer[i].mgCoinBonus = coin;
                }
            }
        }
    }
}

void fn_1_958(s16 mode, s16 frameNo)
{
}

void fn_1_95C(s16 mode, s16 frameNo)
{
    fn_1_5B8C();
    fn_1_51BC();
    fn_1_1EA0();
    fn_1_4344();
    fn_1_8300();
}

void fn_1_98C(OMOBJ *obj)
{
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M514CamWork), 0x10000000);
    memset(obj->data, 0, sizeof(M514CamWork));
    obj->objFunc = fn_1_9E4;
}

void fn_1_9E4(OMOBJ *obj)
{
    Vec pos;
    Vec target;
    Vec up;
    Vec rotDir;
    Vec dir;
    M514CamWork *work;
    float rotX;
    float rotY;
    float rotZ;

    work = obj->data;
    if ((lbl_1_data_8 += 0.40000002086162567) > 120.0) {
        lbl_1_data_8 = 120.0f;
    }
    Hu3DCameraPosGet(1, &pos, &up, &target);
    fn_1_14F4(&lbl_1_bss_28, &target, 1200.0f);
    if (work->motF != 0) {
        if (!Hu3DMotionEndCheck(work->camMdl)) {
            return;
        }
        Hu3DModelKill(work->camMdl);
        Center = target;
        dir.x = pos.x - target.x;
        dir.y = pos.y - target.y;
        dir.z = pos.z - target.z;
        CRot.x = 57.29578f * atan2(-dir.y, HuMagPoint2D(dir.x, dir.z));
        CRot.y = 57.29578f * atan2(dir.x, dir.z);
        CRot.z = 0.0f;
        CZoom = HuMagPoint3D(dir.x, dir.y, dir.z);
        work->motF = 0;
    }
    rotX = CRot.x;
    rotY = CRot.y;
    rotZ = CRot.z;
    pos.x = Center.x + (CZoom * (HuSin(rotY) * HuCos(rotX)));
    pos.y = Center.y + (CZoom * -HuSin(rotX));
    pos.z = Center.z + (CZoom * (HuCos(rotY) * HuCos(rotX)));
    target.x = Center.x;
    target.y = Center.y;
    target.z = Center.z;
    rotDir.x = HuSin(rotY) * HuSin(rotX);
    rotDir.y = HuCos(rotX);
    rotDir.z = HuCos(rotY) * HuSin(rotX);
    VECSubtract(&pos, &target, &dir);
    VECNormalize(&dir, &dir);
    up.x = (rotDir.x * ((dir.x * dir.x) + ((1.0f - (dir.x * dir.x)) * HuCos(rotZ))))
        + (rotDir.y * (((dir.x * dir.y) * (1.0 - HuCos(rotZ))) - (dir.z * HuSin(rotZ))))
        + (rotDir.z * (((dir.x * dir.z) * (1.0 - HuCos(rotZ))) + (dir.y * HuSin(rotZ))));
    up.y = (rotDir.y * ((dir.y * dir.y) + ((1.0f - (dir.y * dir.y)) * HuCos(rotZ))))
        + (rotDir.x * (((dir.x * dir.y) * (1.0 - HuCos(rotZ))) + (dir.z * HuSin(rotZ))))
        + (rotDir.z * (((dir.y * dir.z) * (1.0 - HuCos(rotZ))) - (dir.x * HuSin(rotZ))));
    up.z = (rotDir.z * ((dir.z * dir.z) + ((1.0f - (dir.z * dir.z)) * HuCos(rotZ))))
        + ((rotDir.x * (((dir.x * dir.z) * (1.0 - HuCos(rotZ))) - (dir.y * HuSin(rotZ))))
            + (rotDir.y * (((dir.y * dir.z) * (1.0 - HuCos(rotZ))) + (dir.x * HuSin(rotZ)))));
    VECNormalize(&up, &up);
    Hu3DCameraPosSet(1, pos.x, pos.y, pos.z, up.x, up.y, up.z, target.x, target.y, target.z);
}

// NONMATCHING: float register allocation of the tan()/fabs() temporaries differs (95%)
void fn_1_14F4(Vec *dir, Vec *target, float dist)
{
    static const Vec lbl_1_rodata_88[2] = { { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
    const Vec *up;
    Vec pos;
    Vec n;
    float tanv;
    float d;

    up = lbl_1_rodata_88;
    tanv = tan(0.1745329201221466);
    d = dist / tanv;
    PSVECNormalize(dir, &n);
    PSVECScale(&n, &pos, d);
    PSVECSubtract(target, &pos, &pos);
    if (fabs(n.y) > 0.5) {
        up++;
    }
    Hu3DShadowCreate(20.0f, d - dist, d + dist);
    Hu3DShadowPosSet(&pos, (Vec *)up, target);
    Hu3DShadowSizeSet(0x1E0);
    Hu3DShadowTPLvlSet(0.4f);
}

void fn_1_163C(void *motData)
{
    OMOBJ *obj;
    M514CamWork *work;

    obj = lbl_1_bss_64;
    work = obj->data;
    work->mot = Hu3DMotionCreate(motData);
    work->camMdl = Hu3DModelCameraCreate(work->mot, 1);
    Hu3DCameraMotionStart(work->camMdl, 1);
    work->motF = 1;
}

s32 fn_1_16AC(void)
{
    OMOBJ *obj;
    M514CamWork *work;

    obj = lbl_1_bss_64;
    work = obj->data;
    return work->motF;
}

s16 fn_1_16DC(void)
{
    return lbl_1_bss_56;
}

s32 fn_1_16EC(s32 idx)
{
    return lbl_1_bss_20[idx];
}

s32 fn_1_1704(u32 charNo)
{
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_20[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        for (i = 0; i < 4; i++) {
            if (charNo == lbl_1_bss_18[i] && lbl_1_bss_8[i] != 0) {
                return 1;
            }
        }
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (charNo == lbl_1_bss_18[i]) {
            if (lbl_1_bss_20[i] >= 0) {
                r = 1;
            } else {
                r = -1;
            }
            return r;
        }
    }
    // ORIGINAL BUG: no return when no player matches
    return charNo;
}

s32 fn_1_1814(void)
{
    return lbl_1_bss_4;
}

void fn_1_1824(s32 playerNo)
{
    lbl_1_bss_0 = 1;
}

void fn_1_1838(s32 playerNo, s32 charNo, s32 other)
{
    playerNo &= 3;
    lbl_1_bss_18[playerNo] = charNo;
    lbl_1_bss_10[playerNo] = other;
}

void fn_1_1870(s32 playerNo)
{
    lbl_1_bss_8[playerNo & 3] = 1;
}

void fn_1_1890(s32 playerNo)
{
    if (++lbl_1_bss_60 == 4) {
        CharLoseVoicePlay(lbl_1_bss_10[0], lbl_1_bss_10[1], lbl_1_bss_10[2], lbl_1_bss_10[3]);
    }
}

s32 fn_1_1904(float x)
{
    s32 pan;

    x *= 0.055555556f;
    pan = 48.0f + x;
    if (pan < 0x30) {
        pan = 0x30;
    }
    if (pan > 0x50) {
        pan = 0x50;
    }
    return pan;
}

s32 fn_1_1960(Vec *pos)
{
    Vec p;
    s32 pan;
    float x;

    Hu3D3Dto2D(pos, 1, &p);
    x = p.x;
    x *= 0.055555556f;
    pan = 48.0f + x;
    if (pan < 0x30) {
        pan = 0x30;
    }
    if (pan > 0x50) {
        pan = 0x50;
    }
    return pan;
}

s32 fn_1_19F4(Vec *pos)
{
    return lbl_1_data_8;
}

void fn_1_1A18(s32 sfxId, Vec *pos)
{
    s32 vol;
    s32 pan;

    vol = lbl_1_data_8;
    pan = fn_1_1960(pos);
    HuAudFXPlayVolPan(sfxId, vol, pan);
}

void fn_1_1AF4(s32 sfxId, Vec *pos)
{
    s32 pan;

    if (sfxId != -1 && HuAudFXStatusGet(sfxId) == 2) {
        pan = fn_1_1960(pos);
        HuAudFXPanning(sfxId, pan);
    }
}

float fn_1_1BCC(float a, float b, float c)
{
    float r;

    r = fmodf(b - a, 360.0);
    if (r < 0.0f) {
        r += 360.0f;
    }
    if (r > 180.0f) {
        r -= 360.0f;
    }
    r = fmodf(a + c * r, 360.0);
    if (r < 0.0f) {
        r += 360.0f;
    }
    return r;
}

float fn_1_1CE8(float a, float b)
{
    float r;

    r = fmodf(b - a, 360.0);
    if (r < 0.0f) {
        r += 360.0f;
    }
    if (r > 180.0f) {
        r -= 360.0f;
    }
    return r;
}

#include "REL/m580Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/process.h"
#include "humath.h"
#include "math.h"
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Camera work (OMOBJ.data of the camera object, 0x8C bytes)
typedef struct M580CamWork_s {
    /* 0x00 */ s32 playing; // camera motion is playing
    /* 0x04 */ s16 motionId;
    /* 0x06 */ s16 modelId;
    /* 0x08 */ s32 follow; // follow the tracked points
    /* 0x0C */ s32 pointCount;
    /* 0x10 */ Vec points[8]; // positions registered this frame (fn_1_1908)
    /* 0x70 */ Vec center;
    /* 0x7C */ Vec rot;
    /* 0x88 */ float zoom;
} M580CamWork; // size 0x8C

void ObjectSetup(void);
void fn_1_37C(s16 mode, s16 frameNo);
void fn_1_424(s16 mode, s16 frameNo);
void fn_1_510(s16 mode, s16 frameNo);
void fn_1_544(s16 mode, s16 frameNo);
void fn_1_548(s16 mode, s16 frameNo);
void fn_1_574(s16 mode, s16 frameNo);
void fn_1_6FC(s16 mode, s16 frameNo);
void fn_1_740(s16 mode, s16 frameNo);
void fn_1_78C(s16 mode, s16 frameNo);
void fn_1_790(s16 mode, s16 frameNo);
void fn_1_7C4(OMOBJ *obj);
void fn_1_834(OMOBJ *obj);
void fn_1_898(OMOBJ *obj);
void fn_1_C5C(OMOBJ *obj);
void fn_1_10D8(OMOBJ *obj);

OMCAMERAVIEW lbl_1_data_0 = { { 0.0f, 1350.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1180.0f };
Vec lbl_1_data_1C = { 100.0f, 800.0, -100.0f };
Vec lbl_1_data_28 = { 0.3f, -0.8f, 0.3f };
Vec lbl_1_data_34 = { 20.0f, 45.0f, 1000.0f };
GXColor lbl_1_data_40 = { 0xFF, 0xFF, 0xFF, 0xFF };
Vec lbl_1_data_44 = { 0.0f, 1000.0f, 1500.0f };
Vec lbl_1_data_50 = { 0.0f, 0.0f, 1.0f };
Vec lbl_1_data_5C = { 0.0f, 0.0f, 0.0f };
MGSEQ_PARAM lbl_1_data_68 = {
    0,
    1,
    fn_1_37C,
    fn_1_424,
    fn_1_510,
    fn_1_548,
    fn_1_574,
    fn_1_6FC,
    fn_1_740,
    fn_1_78C,
    fn_1_790,
};

s16 lbl_1_bss_0[4];
s16 lbl_1_bss_8[4];
s16 lbl_1_bss_10[4];
s16 lbl_1_bss_18[4];
s32 lbl_1_bss_20;
s32 lbl_1_bss_24;
s32 lbl_1_bss_28;
s32 lbl_1_bss_2C;
s16 lbl_1_bss_30;
s32 lbl_1_bss_34;
s32 lbl_1_bss_38;
s32 lbl_1_bss_3C;
s32 lbl_1_bss_40;
OMOBJ *lbl_1_bss_44;
HUPROCESS *lbl_1_bss_48;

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
    HuVecF unused0 = { 0.0f, 0.0f, 0.0f };
    HuVecF unused1 = { 0.0f, 0.0f, -1.0f };
    HuVecF aim;
    HuVecF pos;
    Mtx mtx;
    s32 i;

    lbl_1_bss_40 = 0;
    lbl_1_bss_3C = 0;
    lbl_1_bss_34 = 0;
    lbl_1_bss_2C = -1;
    lbl_1_bss_28 = -1;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_18[i] = 0;
    }
    lbl_1_bss_48 = omInitObjMan(0x50, 0x2000);
    omGameSysInit(lbl_1_bss_48);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 10000.0f, 1.2f);
    lbl_1_bss_44 = omAddObjEx(lbl_1_bss_48, 0x5A, 0, 0, -1, fn_1_7C4);
    omCameraViewSet(&lbl_1_data_0);
    lbl_1_bss_30 = Hu3DGLightCreateV(&lbl_1_data_1C, &lbl_1_data_28, &lbl_1_data_40);
    Hu3DGLightInfinitytSet(lbl_1_bss_30);
    Hu3DGLightStaticSet(lbl_1_bss_30, 1);
    aim.x = aim.y = aim.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = lbl_1_data_34.z;
    mtxRot(mtx, lbl_1_data_34.x, lbl_1_data_34.y, 0.0f);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DGLightPosAimSetV(lbl_1_bss_30, &pos, &aim);
    Hu3DShadowCreate(80.0f, 20.0f, 5000.0f);
    Hu3DShadowPosSet(&lbl_1_data_44, &lbl_1_data_50, &lbl_1_data_5C);
    Hu3DShadowColSet(0x32, 0x32, 0x32);
    Hu3DShadowSizeSet(0xF0);
    MgSeqCreate(&lbl_1_data_68);
    MgSeqModeHookAdd(4, fn_1_544);
}

void fn_1_37C(s16 mode, s16 frameNo)
{
    fn_1_EE34(lbl_1_bss_48);
    fn_1_110A0(lbl_1_bss_48);
    fn_1_8358(lbl_1_bss_48);
    fn_1_2804(lbl_1_bss_48);
    fn_1_8A64(lbl_1_bss_48);
    fn_1_C8F8(lbl_1_bss_48);
    fn_1_D7E0(lbl_1_bss_48);
    fn_1_1838(HuDataSelHeapReadNum(0x86000F, HU_MEMNUM_OVL, HEAP_MODEL));
    MgSeqModeNext();
}

void fn_1_424(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        lbl_1_bss_38 = 0;
    }
    if (lbl_1_bss_2C == -1 && frameNo >= 0x12) {
        lbl_1_bss_2C = HuAudBGMPlay(0x54);
        lbl_1_bss_28 = HuAudFXPlayVol(0x39C, 0x54);
    }
    switch (lbl_1_bss_38) {
        case 0:
            if (fn_1_18A8() == 0 && fn_1_D544() == 0) {
                lbl_1_bss_38++;
                MgSeqModeNext();
            }
            break;
        case 1:
            break;
    }
}

void fn_1_510(s16 mode, s16 frameNo)
{
    if (frameNo == 0) {
        fn_1_246C(0xB4);
    }
}

void fn_1_544(s16 mode, s16 frameNo)
{
}

void fn_1_548(s16 mode, s16 frameNo)
{
    if (fn_1_1104C() == 0) {
        MgSeqModeNext();
    }
}

void fn_1_574(s16 mode, s16 frameNo)
{
    u16 result;
    s32 score0;
    s32 score1;
    s32 i;

    if (frameNo == 0) {
        if (lbl_1_bss_2C != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_2C, 0x64);
            lbl_1_bss_2C = -1;
        }
        HuAudFXPlay(0x966);
        fn_1_246C(0xB4);
        score0 = fn_1_1100C(0);
        score1 = fn_1_1100C(1);
        for (i = 0; i < 4; i++) {
            lbl_1_bss_10[i] = -1;
            if ((score0 > score1 && lbl_1_bss_8[i] == 0) || (score0 < score1 && lbl_1_bss_8[i] == 1)) {
                lbl_1_bss_10[i] = lbl_1_bss_0[i];
            }
        }
        result = MgSeqWinnerSet(lbl_1_bss_10[0], lbl_1_bss_10[1], lbl_1_bss_10[2], lbl_1_bss_10[3]);
        lbl_1_bss_34 = fn_1_11044();
    }
}

void fn_1_6FC(s16 mode, s16 frameNo)
{
    if (lbl_1_bss_34 == 0 && frameNo >= 0x78) {
        MgSeqModeNext();
    }
}

void fn_1_740(s16 mode, s16 frameNo)
{
    s32 i;

    if (frameNo == 0) {
        for (i = 0; i < 0x13; i++) {
            HuPrcVSleep();
        }
    }
}

void fn_1_78C(s16 mode, s16 frameNo)
{
}

void fn_1_790(s16 mode, s16 frameNo)
{
    fn_1_83F8();
    fn_1_C998();
    fn_1_29EC();
    fn_1_8B60();
    fn_1_11128();
    fn_1_EEBC();
}

void fn_1_7C4(OMOBJ *obj)
{
    M580CamWork *work = obj->data;

    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580CamWork), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M580CamWork));
    fn_1_18D8(1);
    obj->objFunc = fn_1_834;
}

void fn_1_834(OMOBJ *obj)
{
    M580CamWork *work = obj->data;

    fn_1_898(obj);
    if (work->playing == 0) {
        fn_1_C5C(obj);
        fn_1_10D8(obj);
    }
    fn_1_248C();
    work->pointCount = 0;
}

void fn_1_898(OMOBJ *obj)
{
    M580CamWork *work = obj->data;
    HuVecF eye;
    HuVecF target;
    HuVecF up;
    HuVecF dir;

    if (work->playing != 0) {
        Hu3DCameraPosGet(1, &eye, &up, &target);
        Center = target;
        work->center = Center;
        dir.x = eye.x - target.x;
        dir.y = eye.y - target.y;
        dir.z = eye.z - target.z;
        CRot.x = HuAtan(-dir.y, HuMagXZVecF(&dir));
        CRot.y = HuAtan(dir.x, dir.z);
        CRot.z = 0.0f;
        CZoom = HuMagVecF(&dir);
        if (Hu3DMotionEndCheck(work->modelId) != 0) {
            Hu3DModelKill(work->modelId);
            work->rot = CRot;
            work->zoom = CZoom;
            work->playing = 0;
        }
    }
}

void fn_1_C5C(OMOBJ *obj)
{
    M580CamWork *work = obj->data;
    Vec *pt = work->points;
    float cx;
    float cy;
    float cz;
    float rx;
    float zoom;
    s32 flag;
    s32 right;
    s32 left;
    s32 i;

    if (work->follow != 0) {
        cx = work->center.x;
        cy = work->center.y;
        cz = work->center.z;
        rx = work->rot.x;
        zoom = work->zoom;
        if (fn_1_1104C() == 0) {
            if (MgSeqModeGet() != 6) {
                cy -= 600.0;
                cz -= 1000.0;
                rx += 20.0;
            }
        } else if (fn_1_D544() != 0 || fn_1_D6EC() != 0) {
            flag = 0;
            lbl_1_bss_40++;
            for (i = 0; i < work->pointCount; i++, pt++) {
                if (pt->x > 650.0 || pt->x < -650.0) {
                    break;
                }
            }
            if (i >= work->pointCount) {
                if (MgSeqModeGet() == 5) {
                    if (lbl_1_bss_40 > 90.0) {
                        flag = 1;
                    }
                } else if (lbl_1_bss_40 > 0.0) {
                    flag = 1;
                }
            }
            if (flag != 0) {
                cz += 300.0;
                zoom -= 1200.0;
            } else {
                goto check_edges;
            }
        } else {
            lbl_1_bss_40 = 0;
        check_edges:
            right = 0;
            left = 0;
            for (i = 0; i < work->pointCount; i++, pt++) {
                if (pt->x > 800.0) {
                    right = 1;
                }
                if (pt->x < -800.0) {
                    left = 1;
                }
            }
            if (right != 0) {
                cx += 300.0;
                zoom += 300.0;
            }
            if (left != 0) {
                cx -= 300.0;
                zoom += 300.0;
                if (right != 0) {
                    zoom += 300.0;
                }
            }
        }
        Center.x += 0.03 * (cx - Center.x);
        Center.y += 0.03 * (cy - Center.y);
        Center.z += 0.03 * (cz - Center.z);
        CRot.x += 0.03 * (rx - CRot.x);
        CZoom += 0.03 * (zoom - CZoom);
    }
}

void fn_1_10D8(OMOBJ *obj)
{
    HuVecF eye;
    HuVecF target;
    HuVecF up;
    HuVecF axis;
    float rotX;
    float rotY;
    float rotZ;

    rotX = CRot.x;
    rotY = CRot.y;
    rotZ = CRot.z;
    eye.x = Center.x + CZoom * (HuSin(rotY) * HuCos(rotX));
    eye.y = Center.y + CZoom * -HuSin(rotX);
    eye.z = Center.z + CZoom * (HuCos(rotY) * HuCos(rotX));
    target.x = Center.x;
    target.y = Center.y;
    target.z = Center.z;
    up.x = HuSin(rotY) * HuSin(rotX);
    up.y = HuCos(rotX);
    up.z = HuCos(rotY) * HuSin(rotX);
    PSVECSubtract(&eye, &target, &axis);
    PSVECNormalize(&axis, &axis);
    // rotate the up vector around the viewing axis by rotZ (Rodrigues)
    {
        HuVecF newUp;

        newUp.x = up.x * (axis.x * axis.x + (1.0f - axis.x * axis.x) * HuCos(rotZ))
            + up.y * ((axis.x * axis.y) * (1.0 - HuCos(rotZ)) - axis.z * HuSin(rotZ))
            + up.z * ((axis.x * axis.z) * (1.0 - HuCos(rotZ)) + axis.y * HuSin(rotZ));
        newUp.y = up.y * (axis.y * axis.y + (1.0f - axis.y * axis.y) * HuCos(rotZ))
            + up.x * ((axis.x * axis.y) * (1.0 - HuCos(rotZ)) + axis.z * HuSin(rotZ))
            + up.z * ((axis.y * axis.z) * (1.0 - HuCos(rotZ)) - axis.x * HuSin(rotZ));
        newUp.z = up.z * (axis.z * axis.z + (1.0f - axis.z * axis.z) * HuCos(rotZ))
            + up.x * ((axis.x * axis.z) * (1.0 - HuCos(rotZ)) - axis.y * HuSin(rotZ))
            + up.y * ((axis.y * axis.z) * (1.0 - HuCos(rotZ)) + axis.x * HuSin(rotZ));
        PSVECNormalize(&newUp, &newUp);
        Hu3DCameraPosSet(1, eye.x, eye.y, eye.z, newUp.x, newUp.y, newUp.z, target.x, target.y, target.z);
    }
}

void fn_1_1838(void *motionData)
{
    OMOBJ *obj = lbl_1_bss_44;
    M580CamWork *work = obj->data;

    work->motionId = Hu3DMotionCreate(motionData);
    work->modelId = Hu3DModelCameraCreate(work->motionId, 1);
    Hu3DCameraMotionStart(work->modelId, 1);
    work->playing = 1;
}

s32 fn_1_18A8(void)
{
    OMOBJ *obj = lbl_1_bss_44;
    M580CamWork *work = obj->data;

    return work->playing;
}

void fn_1_18D8(s32 follow)
{
    OMOBJ *obj = lbl_1_bss_44;
    M580CamWork *work = obj->data;

    work->follow = follow;
}

void fn_1_1908(Vec *pos)
{
    OMOBJ *obj = lbl_1_bss_44;
    M580CamWork *work = obj->data;

    if (work->pointCount < 8) {
        work->points[work->pointCount++] = *pos;
    }
}

float fn_1_1970(void)
{
    float y;
    float z;
    float dist;
    float t;
    float u;

    y = Center.y + CZoom * -HuSin(CRot.x);
    z = Center.z + CZoom * (HuCos(CRot.y) * HuCos(CRot.x));
    dist = HuMagPoint2D(y, z);
    t = (dist - 800.0) / 2000.0;
    if (t < 0.0) {
        t = 0.0f;
    }
    if (t > 1.0) {
        t = 1.0f;
    }
    u = CRot.x;
    u = (20.0 - (48.0 + u)) / 20.0;
    if (u < 0.0) {
        u = 0.0f;
    }
    if (u > 1.0) {
        u = 1.0f;
    }
    u = 0.5 + 0.5 * u;
    return t * u;
}

s32 fn_1_1D04(void)
{
    return fn_1_1104C() / 60;
}

s32 fn_1_1D40(s32 idx)
{
    return lbl_1_bss_10[idx];
}

s32 fn_1_1D58(u32 team)
{
    s32 i;
    u32 ret;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_10[i] >= 0) {
            break;
        }
    }
    if (i >= 4) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        if (team == lbl_1_bss_8[i]) {
            if (lbl_1_bss_10[i] >= 0) {
                ret = 1;
            } else {
                ret = -1;
            }
            return ret;
        }
    }
    return team;
}

void fn_1_1E14(s32 player, s32 team, s32 charNo)
{
    player &= 3;
    lbl_1_bss_8[player] = team;
    lbl_1_bss_0[player] = charNo;
}

s16 fn_1_1E4C(u32 team, u32 nth)
{
    s32 i;
    u32 count = 0;

    for (i = 0; i < 4; i++) {
        if (team == lbl_1_bss_8[i]) {
            if (nth == count) {
                return lbl_1_bss_0[i];
            }
            count++;
        }
    }
    return -1;
}

void fn_1_1EC4(s32 player)
{
    player &= 3;
    lbl_1_bss_18[player] = 1;
}

s32 fn_1_1EE4(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_18[i] == 0) {
            return 0;
        }
    }
    return 1;
}

void fn_1_1F34(s32 player)
{
    if (++lbl_1_bss_3C == 4) {
        CharLoseVoicePlay(lbl_1_bss_0[0], lbl_1_bss_0[1], lbl_1_bss_0[2], lbl_1_bss_0[3]);
    }
}

s32 fn_1_1FA8(float x)
{
    s32 pan;

    x *= 0.11111111f;
    pan = 32.0f + x;
    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    return pan;
}

s32 fn_1_2004(Vec *pos)
{
    Vec pos2d;

    Hu3D3Dto2D(pos, 1, &pos2d);
    return fn_1_1FA8(pos2d.x);
}

s32 fn_1_2098(Vec *pos)
{
    float t = (pos->z - -700.0) / 1400.0;
    s32 vol;

    t *= 31.0f;
    vol = 96.0f + t;
    if (vol < 96) {
        vol = 96;
    }
    if (vol > 127) {
        vol = 127;
    }
    return vol;
}

void fn_1_212C(s32 sfx, Vec *pos)
{
    HuAudFXPlayVolPan(sfx, fn_1_2098(pos), fn_1_2004(pos));
}

void fn_1_2260(s32 sfx, Vec *pos)
{
    HuAudFXPlayPan(sfx, fn_1_2004(pos));
}

void fn_1_2318(s32 sfx, Vec *pos)
{
    if (sfx != -1 && HuAudFXStatusGet(sfx) == 2) {
        HuAudFXPanning(sfx, fn_1_2004(pos));
        HuAudFXVolSet(sfx, fn_1_2098(pos));
    }
}

void fn_1_246C(s32 time)
{
    lbl_1_bss_24 = time;
    lbl_1_bss_20 = 0x12;
}

void fn_1_248C(void)
{
    s32 vol;

    if (lbl_1_bss_28 != -1) {
        if (lbl_1_bss_24 > 0) {
            lbl_1_bss_24--;
        }
        if (lbl_1_bss_20 > 0) {
            lbl_1_bss_20--;
        }
        if (lbl_1_bss_24 == 0) {
            HuAudFXVolSet(lbl_1_bss_28, 0x54);
            return;
        }
        if (lbl_1_bss_20 != 0) {
            vol = 0x7F - (s32)(2.388888888888889 * lbl_1_bss_20);
        } else {
            vol = (s32)(0.7166666666666667 * lbl_1_bss_24) + 0x54;
        }
        if (vol < 0x54) {
            vol = 0x54;
        }
        if (vol > 0x7F) {
            vol = 0x7F;
        }
        HuAudFXVolSet(lbl_1_bss_28, vol);
    }
}

float fn_1_2634(float start, float end, float t)
{
    float result = fmodf(end - start, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(start + (t * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

float fn_1_2750(float start, float end)
{
    float result = fmodf(end - start, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    return result;
}

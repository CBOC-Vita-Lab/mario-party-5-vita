#pragma inline_max_total_size(200000)

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/timer.h"
#include "math.h"
#include "humath.h"
#include "string.h"

#include "REL/m503Dll.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct M503CameraWork_s {
    s32 playF; //0x00
    s32 step; //0x04
    s16 motionId; //0x08
    s16 modelId; //0x0A
} M503_CAMERA_WORK;

void fn_1_348(OMOBJ *obj);
void fn_1_6D0(OMOBJ *obj);
void fn_1_A38(OMOBJ *obj);
void fn_1_DF4(OMOBJ *obj);
void fn_1_10A4(OMOBJ *obj);
void fn_1_13F4(OMOBJ *obj);
void fn_1_16F4(OMOBJ *obj);
void fn_1_22FC(OMOBJ *obj);
void fn_1_2354(OMOBJ *obj);
void fn_1_298C(OMOBJ *obj);
void fn_1_2A08(OMOBJ *obj);
void fn_1_3440(HUPROCESS *process);
void fn_1_34F4(void);
void fn_1_5810(HUPROCESS *process);
void fn_1_5D4C(void);
void fn_1_A6FC(HUPROCESS *process);
void fn_1_A78C(void);
void fn_1_C574(HUPROCESS *process);
void fn_1_C598(void);
void fn_1_D7B0(HUPROCESS *process);
void fn_1_D838(void);

static HuVecF lbl_1_data_0 = { 100.0f, 800.0f, -100.0f };
static HuVecF lbl_1_data_C = { 0.3f, -0.8f, 0.3f };
static HuVecF lbl_1_data_18 = { 20.0f, 45.0f, 1000.0f };
static GXColor lbl_1_data_24 = { 0xFF, 0xFF, 0xFF, 0xFF };
// unreferenced in this module
static float lbl_1_data_28[9] = { 200.0f, 3000.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
static float lbl_1_data_4C[4] = { 81.0f, 158.0f, 210.0f, 10000.0f };

static MGTIMER *lbl_1_bss_0;
static s16 lbl_1_bss_4;
static s16 lbl_1_bss_6;
static float lbl_1_bss_8;
static int lbl_1_bss_C;
static int lbl_1_bss_10;
static s16 lbl_1_bss_14;
static int lbl_1_bss_18;
static OMOBJ *lbl_1_bss_1C;
static OMOBJ *lbl_1_bss_20;
static HUPROCESS *lbl_1_bss_24;

#define M503_WORK ((M503_MAIN_WORK *)lbl_1_bss_20->data)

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
    HU3DLIGHT *light;
    HUPROCESS *process;
    HuVecF aim;
    HuVecF pos;
    Mtx mtx;

    lbl_1_bss_10 = -1;
    lbl_1_bss_C = -1;
    lbl_1_bss_8 = 127.0f;
    lbl_1_bss_0 = NULL;
    lbl_1_bss_14 = Hu3DGLightCreateV(&lbl_1_data_0, &lbl_1_data_C, &lbl_1_data_24);
    Hu3DGLightInfinitytSet(lbl_1_bss_14);
    light = &Hu3DGlobalLight[lbl_1_bss_14];
    light->type |= 0x8000;
    aim.x = aim.y = aim.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = lbl_1_data_18.z;
    mtxRot(mtx, lbl_1_data_18.x, lbl_1_data_18.y, 0.0f);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DGLightPosAimSetV(lbl_1_bss_14, &pos, &aim);
    process = omInitObjMan(0x32, 0x2000);
    lbl_1_bss_24 = process;
    omGameSysInit(process);
    lbl_1_bss_18 = 0;
    lbl_1_bss_6 = lbl_1_bss_4 = -1;
    Hu3DFogSet(3000.0f, 70000.0f, 0xC8, 0xC8, 0xC8);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 30000.0f, 1.2f);
#ifdef TARGET_PC
    /* WS4: the tree wall ends short of the widened bottom-right corner; clear to the fog grey instead of black */
    Hu3DBGColorSet(0xC8, 0xC8, 0xC8);
#endif
    lbl_1_bss_1C = omAddObjEx(process, 0x5A, 0, 0, -1, fn_1_22FC);
    lbl_1_bss_20 = omAddObjEx(process, 0xA, 0, 0, -1, fn_1_348);
    fn_1_D1B4(process);
    fn_1_D7B0(process);
    fn_1_C574(process);
    fn_1_A6FC(process);
    fn_1_3440(process);
    fn_1_5810(process);
}

void fn_1_348(OMOBJ *obj)
{
    M503_MAIN_WORK *work;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_MAIN_WORK), HU_MEMNUM_OVL);
    work = obj->data;
    memset(work, 0, sizeof(M503_MAIN_WORK));
    work->mode = 0;
    work->modeTime = 0;
    work->openingState = 0;
    work->openingTime = 0;
    work->playState = 0;
    work->playTime = 0;
    work->resultState = 0;
    work->resultTime = 0;
    work->hold = 0;
    work->wipeF = 0;
    work->resultType = 2;
    work->winChar[0] = work->winChar[1] = work->winChar[2] = work->winChar[3] = -1;
    work->unk74 = 0;
    work->unk78 = 0;
    work->unk7C = 0;
    obj->objFunc = fn_1_6D0;
}

void fn_1_430(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    work->modeTime++;
    work->openingTime++;
    work->playTime++;
    work->resultTime++;
    if (work->wipeF == 0) {
        if (work->mode == 1 && work->openingTime > 6.0) {
            WipeCreate(1, 5, 60);
            work->wipeF = 1;
        }
    } else if (work->mode == 1 && work->openingTime == 24) {
        lbl_1_bss_10 = HuAudBGMPlay(0x51);
        lbl_1_bss_C = HuAudFXPlay(0x3A3);
    }
    if (omSysExitReq != 0 && work->mode != 5) {
        work->mode = 4;
        if (lbl_1_bss_10 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_10, 1000);
            lbl_1_bss_10 = -1;
        }
        HuAudFadeOut(1000);
        fn_1_5B0(obj);
    }
}

void fn_1_5B0(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    if (work->hold == 0) {
        switch ((s32)work->mode) {
            case 0:
                work->mode = 1;
                work->openingTime = 0;
                obj->objFunc = fn_1_2D4C(lbl_1_bss_24);
                break;
            case 1:
                work->mode = 2;
                work->playTime = 0;
                obj->objFunc = fn_1_10A4;
                break;
            case 2:
                work->mode = 3;
                work->resultTime = 0;
                obj->objFunc = fn_1_2E80(lbl_1_bss_24, obj);
                break;
            case 3:
            case 4:
                work->hold = 1;
                work->mode = 5;
                obj->objFunc = fn_1_A38;
                break;
            case 5:
            default:
                work->mode = 5;
                obj->objFunc = fn_1_DF4;
                break;
        }
        work->modeTime = 0;
    }
}

void fn_1_6D0(OMOBJ *obj)
{
    fn_1_430(obj);
    fn_1_5B0(obj);
}

void fn_1_A38(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    fn_1_430(obj);
    if (WipeCheckEnd() == 0) {
        WipeCreate(2, 6, 60);
        if (lbl_1_bss_C != -1) {
            HuAudFXFadeOut(lbl_1_bss_C, 1000);
            lbl_1_bss_C = -1;
        }
        work->hold = 0;
        fn_1_5B0(obj);
    }
}

void fn_1_DF4(OMOBJ *obj)
{
    fn_1_430(obj);
    if (WipeCheckEnd() == 0) {
        fn_1_C598();
        fn_1_A78C();
        fn_1_5D4C();
        fn_1_34F4();
        fn_1_D838();
        fn_1_D23C();
        GameMesClose();
        HuAudFadeOut(1);
        omOvlReturnEx(1, 1);
    }
}

void fn_1_10A4(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    fn_1_430(obj);
    switch (work->playState) {
        case 0:
            lbl_1_bss_6 = GameMesCreate(2, 0);
            work->playState = 1;
            work->playTime = 0;
            break;
        case 1:
            if (GameMesStatGet(lbl_1_bss_6) == 0 && work->hold == 0) {
                lbl_1_bss_0 = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_0, 1800, 0, 0);
                MgTimerModeOnSet(lbl_1_bss_0, 1);
                work->playState = 2;
                work->playTime = 0;
                obj->objFunc = fn_1_13F4;
            }
            break;
    }
}

void fn_1_13F4(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;
    int doneF = 0;

    fn_1_430(obj);
    if (MgTimerDoneCheck(lbl_1_bss_0)) {
        doneF = 1;
    }
    if (doneF) {
        lbl_1_bss_4 = GameMesCreate(2, 1);
        if (lbl_1_bss_10 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_10, 100);
        }
        work->playState = 3;
        work->playTime = 0;
        if (work->hold == 0) {
            obj->objFunc = fn_1_16F4;
        }
    }
}

void fn_1_16F4(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    if (lbl_1_bss_0 != NULL) {
        MgTimerKill(lbl_1_bss_0);
        lbl_1_bss_0 = NULL;
    }
    fn_1_430(obj);
    if (fn_1_1CB0() && work->unk74 == 0x1111) {
        work->playState = 4;
        work->playTime = 0;
        fn_1_5B0(obj);
    }
}

s32 fn_1_1AB0(void)
{
    return M503_WORK->mode;
}

s32 fn_1_1AC8(void)
{
    return M503_WORK->openingState;
}

u32 fn_1_1AE0(void)
{
    return M503_WORK->playState;
}

u32 fn_1_1AF8(void)
{
    return M503_WORK->resultState;
}

u32 fn_1_1B10(void)
{
    return M503_WORK->resultType;
}

void fn_1_1B28(s32 arg0)
{
    M503_WORK->resultType = arg0;
}

s32 fn_1_1B40(s32 arg0)
{
    M503_MAIN_WORK *work = lbl_1_bss_20->data;
    return work->winChar[arg0];
}

void fn_1_1B70(s32 arg0)
{
    M503_WORK->unk74 |= 1 << ((arg0 & 3) * 4);
}

void fn_1_1BA0(s32 arg0, s32 arg1)
{
    M503_MAIN_WORK *work = M503_WORK;
    s32 shift = (arg0 & 3) * 4;

    work->unk78 &= ~(0xF << shift);
    work->unk78 |= arg1 << shift;
}

s32 fn_1_1BFC(s32 arg0)
{
    u32 val = M503_WORK->unk78;

    switch (arg0) {
        case 0:
            return val == 0;
        case 1:
            return val == 0x1111;
        case 2:
            return val == 0x2222;
        default:
            return 0;
    }
}

void fn_1_1C80(s32 arg0)
{
    M503_WORK->unk7C |= 1 << ((arg0 & 3) * 4);
}

s32 fn_1_1CB0(void)
{
    return GameMesStatGet(lbl_1_bss_4) == 0;
}

u32 fn_1_1CE8(void)
{
    return M503_WORK->winCount;
}

u32 fn_1_1D00(void)
{
    return M503_WORK->loseCount;
}

u32 *fn_1_1D18(void)
{
    return M503_WORK->rank;
}

s32 fn_1_1D30(void)
{
    if (lbl_1_bss_0 == NULL) {
        return 30;
    }
    return MgTimerValueGet(lbl_1_bss_0) / 60;
}

void fn_1_1D98(s32 arg0, s32 arg1, s32 arg2)
{
    M503_MAIN_WORK *work = M503_WORK;
    arg0 &= 3;

    work->unk28[arg0] = arg1;
    work->charNo[arg0] = arg2;
}

void fn_1_1DD8(s32 idx) // idx unused (original passes the player index)
{
    M503_MAIN_WORK *work = M503_WORK;

    if (++lbl_1_bss_18 == 4) {
        CharLoseVoicePlay(work->charNo[0], work->charNo[1], work->charNo[2], work->charNo[3]);
    }
}

s32 fn_1_1E54(float x)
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

s32 fn_1_1EB0(HuVecF *pos)
{
    HuVecF pos2d;

    Hu3D3Dto2D(pos, 1, &pos2d);
    return fn_1_1E54(pos2d.x);
}

s32 fn_1_1F44(HuVecF *pos)
{
    float t = (pos->z - -400.0) / 800.0;
    s32 vol;

    t *= 15.0f;
    vol = 112.0f + t;

    if (vol < 112) {
        vol = 112;
    }
    if (vol > 127) {
        vol = 127;
    }
    return vol;
}

s32 fn_1_1FD8(s32 sfx, HuVecF *pos)
{
    return HuAudFXPlayVolPan(sfx, fn_1_1F44(pos), fn_1_1EB0(pos));
}

void fn_1_210C(s32 sfx, HuVecF *pos)
{
    if (sfx != -1 && HuAudFXStatusGet(sfx) == 2) {
        HuAudFXPanning(sfx, fn_1_1EB0(pos));
        HuAudFXVolSet(sfx, fn_1_1F44(pos));
    }
}

void fn_1_2260(s32 sfx, float x)
{
    HuAudFXPlayPan(sfx, fn_1_1E54(x));
}

void fn_1_22FC(OMOBJ *obj)
{
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M503_CAMERA_WORK), HU_MEMNUM_OVL);
    memset(obj->data, 0, sizeof(M503_CAMERA_WORK));
    obj->objFunc = fn_1_2354;
}

void fn_1_2354(OMOBJ *obj)
{
    M503_CAMERA_WORK *work = obj->data;
    HuVecF eye;
    HuVecF target;
    HuVecF up;
    HuVecF dir;
    float rotX;
    float rotY;
    float rotZ;

    fn_1_2A08(obj);
    if (work->playF != 0) {
        fn_1_298C(obj);
        if (Hu3DMotionEndCheck(work->modelId) == 0) {
            return;
        }
        Hu3DModelKill(work->modelId);
        Hu3DCameraPosGet(1, &eye, &up, &target);
        Center = target;
        dir.x = eye.x - target.x;
        dir.y = eye.y - target.y;
        dir.z = eye.z - target.z;
        CRot.x = 57.29578f * atan2(-dir.y, HuMagXZVecF(&dir));
        CRot.y = 57.29578f * atan2(dir.x, dir.z);
        CRot.z = 0.0f;
        CZoom = HuMagVecF(&dir);
        work->playF = 0;
    }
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
    Hu3DCameraPosSet(1, eye.x, eye.y, eye.z, up.x, up.y, up.z, target.x, target.y, target.z);
}

void fn_1_298C(OMOBJ *obj)
{
    M503_CAMERA_WORK *work = obj->data;
    float time;

    time = Hu3DMotionTimeGet(work->modelId);
    if (Hu3DMotionTimeGet(work->modelId) > lbl_1_data_4C[work->step]) {
        work->step++;
        HuAudFXPlay(0x63D);
    }
}

void fn_1_2A08(OMOBJ *obj)
{
    M503_CAMERA_WORK *work = obj->data;

    if (work->step >= 3) {
        if (lbl_1_bss_8 > 96.0) {
            lbl_1_bss_8 -= 1.0333333333333334;
        }
        if (lbl_1_bss_C != -1) {
            HuAudFXVolSet(lbl_1_bss_C, (s32)lbl_1_bss_8);
        }
    }
}

void fn_1_2AD4(void *volatile arg0)
{
    OMOBJ *camObj = lbl_1_bss_1C;
    M503_CAMERA_WORK *work = camObj->data;

    work->motionId = Hu3DMotionCreate(arg0);
    work->modelId = Hu3DModelCameraCreate(work->motionId, 1);
    Hu3DCameraMotionStart(work->modelId, 1);
    work->playF = 1;
    work->step = 0;
}

s32 fn_1_2B4C(void)
{
    OMOBJ *camObj = lbl_1_bss_1C;
    M503_CAMERA_WORK *work = camObj->data;
    return work->playF;
}

float fn_1_2B7C(float arg0, float arg1, float arg2)
{
    float result;

    result = fmodf(arg1 - arg0, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    result = fmodf(arg0 + (arg2 * result), 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    return result;
}

float fn_1_2C98(float arg0, float arg1)
{
    float result;

    result = fmodf(arg1 - arg0, 360.0);
    if (result < 0.0f) {
        result += 360.0f;
    }
    if (result > 180.0f) {
        result -= 360.0f;
    }
    return result;
}

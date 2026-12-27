#include "REL/m516Dll.h"

#include "game/charman.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/hsfex.h"
#include "string.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];


static HuVecF lbl_1_data_0 = { 100.0f, 800.0f, -100.0f };
static HuVecF lbl_1_data_C = { 0.3f, -0.8f, 0.3f };
static HuVecF lbl_1_data_18 = { 20.0f, 45.0f, 1000.0f };
static GXColor lbl_1_data_24 = { 0xFF, 0xFF, 0xFF, 0xFF };
// TODO: unreferenced table (camera poses?)
static float lbl_1_data_28[9] = { 200.0f, 3000.0f, 100.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

static MGTIMER *lbl_1_bss_0;
static s16 lbl_1_bss_4;
static s16 lbl_1_bss_6;
static s32 lbl_1_bss_8;
static s16 lbl_1_bss_C;
static s32 lbl_1_bss_10;
static OMOBJ *lbl_1_bss_14;
static OMOBJ *lbl_1_bss_18;
static HUPROCESS *lbl_1_bss_1C;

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
    HuVecF unusedA = { 0.0f, 0.0f, 0.0f };
    HuVecF unusedB = { 0.0f, 0.0f, -1.0f };
    HuVecF aim;
    HuVecF pos;
    Mtx rotMtx;
    HU3DLIGHT *light;
    HUPROCESS *objMan;

    lbl_1_bss_8 = -1;
    lbl_1_bss_0 = NULL;
    lbl_1_bss_C = Hu3DGLightCreateV(&lbl_1_data_0, &lbl_1_data_C, &lbl_1_data_24);
    Hu3DGLightInfinitytSet(lbl_1_bss_C);
    light = &Hu3DGlobalLight[lbl_1_bss_C];
    light->type |= 0x8000;
    aim.x = aim.y = aim.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = lbl_1_data_18.z;
    mtxRot(rotMtx, lbl_1_data_18.x, lbl_1_data_18.y, 0.0f);
    PSMTXMultVec(rotMtx, &pos, &pos);
    Hu3DGLightPosAimSetV(lbl_1_bss_C, &pos, &aim);
    objMan = omInitObjMan(50, 0x2000);
    lbl_1_bss_1C = objMan;
    omGameSysInit(objMan);
    lbl_1_bss_10 = 0;
    lbl_1_bss_6 = lbl_1_bss_4 = -1;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 30000.0f, 1.2f);
    lbl_1_bss_14 = omAddObjEx(objMan, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_18 = omAddObjEx(objMan, 10, 0, 0, -1, fn_1_330);
    fn_1_79F8(objMan);
    fn_1_80C0(objMan);
    fn_1_6F24(objMan);
    fn_1_48CC(objMan);
    fn_1_254C(objMan);
}

void fn_1_330(OMOBJ *obj)
{
    M516Work *work;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516Work), 0x10000000);
    work = obj->data;
    memset(work, 0, sizeof(M516Work));
    work->state = 0;
    work->timer04 = 0;
    work->introState = 0;
    work->timer14 = 0;
    work->subState = 0;
    work->timer1C = 0;
    work->outroState = 0;
    work->timer24 = 0;
    work->lockAdvance = 0;
    work->unk0C = 0;
    work->unk58 = 1;
    work->coinPlayer[0] = work->coinPlayer[1] = work->coinPlayer[2] = work->coinPlayer[3] = -1;
    work->unk5C = 0;
    work->unk60 = 0;
    obj->objFunc = fn_1_654;
}

void fn_1_410(OMOBJ *obj)
{
    M516Work *work = obj->data;

    work->timer04++;
    work->timer14++;
    work->timer1C++;
    work->timer24++;
    if (lbl_1_bss_8 == -1 && work->state == 1 && work->timer14 == 18) {
        lbl_1_bss_8 = HuAudBGMPlay(0x54);
    }
    if (omSysExitReq != 0 && work->state != 5) {
        work->state = 4;
        if (lbl_1_bss_8 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_8, 1000);
            lbl_1_bss_8 = -1;
        }
        HuAudFadeOut(1000);
        fn_1_524(obj);
    }
}

void fn_1_524(OMOBJ *obj)
{
    M516Work *work = obj->data;

    if (work->lockAdvance == 0) {
        switch (work->state) {
            case 0:
                WipeCreate(1, 5, 60);
                work->state = 1;
                work->timer14 = 0;
                obj->objFunc = fn_1_1F04(lbl_1_bss_1C);
                break;
            case 1:
                work->state = 2;
                work->timer1C = 0;
                obj->objFunc = fn_1_EF8;
                break;
            case 2:
                work->state = 3;
                work->timer24 = 0;
                obj->objFunc = fn_1_2108(lbl_1_bss_1C, obj);
                break;
            case 3:
            case 4:
                work->lockAdvance = 1;
                work->state = 5;
                obj->objFunc = fn_1_970;
                break;
            case 5:
            default:
                work->state = 5;
                obj->objFunc = fn_1_CA8;
                break;
        }
        work->timer04 = 0;
    }
}

void fn_1_654(OMOBJ *obj)
{
    fn_1_410(obj);
    fn_1_524(obj);
}

void fn_1_970(OMOBJ *obj)
{
    M516Work *work = obj->data;

    fn_1_410(obj);
    if (WipeCheckEnd() == 0) {
        WipeCreate(2, 6, 60);
        work->lockAdvance = 0;
        fn_1_524(obj);
    }
}

void fn_1_CA8(OMOBJ *obj)
{
    fn_1_410(obj);
    if (WipeCheckEnd() == 0) {
        fn_1_6F80();
        fn_1_495C();
        fn_1_2600();
        fn_1_8148();
        fn_1_7A80();
        GameMesClose();
        HuAudFadeOut(1);
        omOvlReturnEx(1, 1);
    }
}

void fn_1_EF8(OMOBJ *obj)
{
    M516Work *work = obj->data;

    fn_1_410(obj);
    switch (work->subState) {
        case 0:
            lbl_1_bss_6 = GameMesCreate(2, 0);
            work->subState = 1;
            work->timer1C = 0;
            break;
        case 1:
            if (GameMesStatGet(lbl_1_bss_6) == 0 && work->lockAdvance == 0) {
                lbl_1_bss_0 = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_0, 1800, 0, 0);
                MgTimerModeOnSet(lbl_1_bss_0, 1);
                work->subState = 2;
                work->timer1C = 0;
                obj->objFunc = fn_1_11EC;
            }
            break;
    }
}

void fn_1_11EC(OMOBJ *obj)
{
    M516Work *work = obj->data;
    s32 done = 0;


    fn_1_410(obj);
    if (MgTimerDoneCheck(lbl_1_bss_0) != 0) {
        done = 1;
    }
    if (fn_1_6D78() <= 0) {
        done = 1;
    }
    if (done != 0) {
        lbl_1_bss_4 = GameMesCreate(2, 1);
        if (lbl_1_bss_8 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_8, 100);
            lbl_1_bss_8 = -1;
        }
        work->subState = 3;
        work->timer1C = 0;
        if (work->lockAdvance == 0) {
            obj->objFunc = fn_1_14B0;
        }
    }
}

void fn_1_14B0(OMOBJ *obj)
{
    M516Work *work = obj->data;

    if (lbl_1_bss_0 != NULL) {
        MgTimerKill(lbl_1_bss_0);
        lbl_1_bss_0 = NULL;
    }
    fn_1_410(obj);
    if (fn_1_1940() != 0 && work->unk5C == 0x1111) {
        work->subState = 4;
        work->timer1C = 0;
        fn_1_524(obj);
    }
}

s32 fn_1_1820(void)
{
    return ((M516Work *)lbl_1_bss_18->data)->state;
}

s32 fn_1_1838(void)
{
    return ((M516Work *)lbl_1_bss_18->data)->introState;
}

u32 fn_1_1850(void)
{
    return ((M516Work *)lbl_1_bss_18->data)->subState;
}

s32 fn_1_1868(void)
{
    return ((M516Work *)lbl_1_bss_18->data)->outroState;
}

s32 fn_1_1880(void)
{
    return ((M516Work *)lbl_1_bss_18->data)->unk58;
}

void fn_1_1898(s32 arg0)
{
    ((M516Work *)lbl_1_bss_18->data)->unk58 = arg0;
}

s32 fn_1_18B0(s32 arg0)
{
    M516Work *work = lbl_1_bss_18->data;
    return work->coinPlayer[arg0];
}

void fn_1_18E0(s32 arg0)
{
    ((M516Work *)lbl_1_bss_18->data)->unk5C |= 1 << ((arg0 & 3) * 4);
}

void fn_1_1910(s32 arg0)
{
    ((M516Work *)lbl_1_bss_18->data)->unk60 |= 1 << ((arg0 & 3) * 4);
}

s32 fn_1_1940(void)
{
    return GameMesStatGet(lbl_1_bss_4) == 0;
}

u32 fn_1_1978(void)
{
    if (lbl_1_bss_0 == NULL) {
        return 30;
    }
    return MgTimerValueGet(lbl_1_bss_0) / 60;
}

void fn_1_19E0(s32 arg0, s32 arg1, s32 arg2)
{
    M516Work *work = lbl_1_bss_18->data;

    arg0 &= 3;
    work->unk28[arg0] = arg1;
    work->charNo[arg0] = arg2;
}

void fn_1_1A20(s32 arg0)
{
    M516Work *work = lbl_1_bss_18->data;

    if ((lbl_1_bss_10 += 1) == 4) {
        CharLoseVoicePlay((s16)work->charNo[0], (s16)work->charNo[1], (s16)work->charNo[2], (s16)work->charNo[3]);
    }
}

s32 fn_1_1A9C(float arg0)
{
    s32 pan;

    arg0 *= 0.11111111f;
    pan = 32.0f + arg0;

    if (pan < 32) {
        pan = 32;
    }
    if (pan > 96) {
        pan = 96;
    }
    return pan;
}

s32 fn_1_1AF8(HuVecF *arg0)
{
    HuVecF screen;

    Hu3D3Dto2D(arg0, 1, &screen);
    return fn_1_1A9C(screen.x);
}

s32 fn_1_1B8C(s32 arg0, HuVecF *arg1)
{
    s32 pan;

    pan = fn_1_1AF8(arg1);
    if (pan == -1) {
        return -1;
    }
    return HuAudFXPlayPan(arg0, pan);
}

void fn_1_1C60(s32 arg0, HuVecF *arg1)
{
    s32 pan;

    if (arg0 != -1 && HuAudFXStatusGet(arg0) == 2) {
        pan = fn_1_1AF8(arg1);
        if (pan != -1) {
            HuAudFXPanning(arg0, pan);
        }
    }
}

float fn_1_1D34(float arg0, float arg1, float arg2)
{
    float tmp1;
    float tmp2;
    float diff;

    tmp1 = fmod(arg1 - arg0, 360.0);
    diff = tmp1;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    tmp2 = fmod(arg0 + (arg2 * diff), 360.0);
    diff = tmp2;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    return diff;
}

float fn_1_1E50(float arg0, float arg1)
{
    float tmp;
    float diff;

    tmp = fmod(arg1 - arg0, 360.0);
    diff = tmp;
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

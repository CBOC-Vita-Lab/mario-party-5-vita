#include "game/audio.h"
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

#include "string.h"
#include "REL/m534Dll.h"

void fn_1_648(OMOBJ *obj);
void fn_1_924(OMOBJ *obj);
void fn_1_C1C(OMOBJ *obj);
void fn_1_E28(OMOBJ *obj);
void fn_1_10F0(OMOBJ *obj);
void fn_1_1364(OMOBJ *obj);

// TODO(shared header): provided by the other units of the module
void fn_1_3360(OMOBJMAN *objman);
void fn_1_33E8(void);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

Vec lbl_1_data_0 = { 100.0f, 800.0f, -100.0f };
Vec lbl_1_data_C = { 0.3f, -0.8f, 0.3f };
Vec lbl_1_data_18 = { 40.0f, 45.0f, 1000.0f };
GXColor lbl_1_data_24 = { 0xFF, 0xFF, 0xFF, 0xFF };
Vec lbl_1_data_28 = { 200.0f, 3000.0f, 100.0f };
Vec lbl_1_data_34 = { 0.0f, 1.0f, 0.0f };
Vec lbl_1_data_40 = { 0.0f, 0.0f, 0.0f };

MGTIMER *lbl_1_bss_0;
s16 lbl_1_bss_4;
s16 lbl_1_bss_6;
s32 lbl_1_bss_8;
s16 lbl_1_bss_C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14;
OMOBJ *lbl_1_bss_18;
OMOBJ *lbl_1_bss_1C;
OMOBJMAN *lbl_1_bss_20;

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
    OMOBJMAN *objman;
    Mtx mtx;
    Vec zero = { 0.0f, 0.0f, 0.0f };
    Vec back = { 0.0f, 0.0f, -1.0f };
    Vec aim;
    Vec pos;

    lbl_1_bss_8 = -1;
    lbl_1_bss_0 = NULL;
    lbl_1_bss_C = Hu3DGLightCreateV(&lbl_1_data_0, &lbl_1_data_C, &lbl_1_data_24);
    Hu3DGLightInfinitytSet(lbl_1_bss_C);
    Hu3DGLightStaticSet(lbl_1_bss_C, 1);
    aim.x = aim.y = aim.z = 0.0f;
    pos.x = pos.z = 0.0f;
    pos.y = lbl_1_data_18.z;
    mtxRot(mtx, lbl_1_data_18.x, lbl_1_data_18.y, 0.0f);
    PSMTXMultVec(mtx, &pos, &pos);
    Hu3DGLightPosAimSetV(lbl_1_bss_C, &pos, &aim);
    Hu3DShadowCreate(80.0f, 20.0f, 10000.0f);
    Hu3DShadowPosSet(&lbl_1_data_28, &lbl_1_data_34, &lbl_1_data_40);
    Hu3DShadowColSet(0, 0, 0x40);
    objman = omInitObjMan(0x32, 0x2000);
    lbl_1_bss_20 = objman;
    omGameSysInit(objman);
    lbl_1_bss_14 = 0;
    lbl_1_bss_10 = 0;
    lbl_1_bss_6 = lbl_1_bss_4 = -1;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 10.0f, 20000.0f, 1.2f);
#ifdef TARGET_PC
    /* WS5: the sky board ends short of the widened top corners; sky-blue clear colour instead of black wedges */
    Hu3DBGColorSet(0x6E, 0xB4, 0xCD);
#endif
    lbl_1_bss_18 = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_1C = omAddObjEx(objman, 0xA, 0, 0, -1, fn_1_36C);
    fn_1_6BDC(objman);
    fn_1_6314(objman);
    fn_1_3360(objman);
    fn_1_2290(objman);
}

void fn_1_36C(OMOBJ *obj)
{
    M534Work *work;

    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x60, 0x10000000);
    work = obj->data;
    memset(work, 0, 0x60);
    work->mode = 0;
    work->modeTimer = 0;
    work->camState = 0;
    work->camTimer = 0;
    work->gameState = 0;
    work->gameTimer = 0;
    work->resultState = 0;
    work->resultTimer = 0;
    work->pauseFlag = 0;
    work->winSide = 3;
    work->winner[0] = work->winner[1] = work->winner[2] = work->winner[3] = -1;
    work->readyFlags = 0;
    work->doneFlags = 0;
    obj->objFunc = fn_1_648;
}

void fn_1_444(OMOBJ *obj)
{
    M534Work *work;

    work = obj->data;
    work->modeTimer++;
    work->camTimer++;
    work->gameTimer++;
    work->resultTimer++;
    if (omSysExitReq != 0 && work->mode != 5) {
        work->mode = 4;
        if (lbl_1_bss_8 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_8, 0x3E8);
            lbl_1_bss_8 = -1;
        }
        HuAudFadeOut(0x3E8);
        fn_1_518(obj);
    }
}

void fn_1_518(OMOBJ *obj)
{
    M534Work *work;

    work = obj->data;
    if (work->pauseFlag == 0) {
        switch (work->mode) {
            case 0:
                WipeCreate(1, 5, 0x3C);
                work->mode = 1;
                work->camTimer = 0;
                obj->objFunc = fn_1_19E8(lbl_1_bss_20);
                break;
            case 1:
                work->mode = 2;
                work->gameTimer = 0;
                obj->objFunc = fn_1_E28;
                break;
            case 2:
                work->mode = 3;
                work->resultTimer = 0;
                obj->objFunc = fn_1_1DF4(lbl_1_bss_20, obj);
                break;
            case 3:
            case 4:
                work->pauseFlag = 1;
                work->mode = 5;
                obj->objFunc = fn_1_924;
                break;
            case 5:
            default:
                work->mode = 5;
                obj->objFunc = fn_1_C1C;
                break;
        }
        work->modeTimer = 0;
    }
}

void fn_1_648(OMOBJ *obj)
{
    fn_1_444(obj);
    fn_1_518(obj);
}

void fn_1_924(OMOBJ *obj)
{
    M534Work *work;

    work = obj->data;
    fn_1_444(obj);
    if (WipeCheckEnd() == 0) {
        WipeCreate(2, 6, 0x3C);
        work->pauseFlag = 0;
        fn_1_518(obj);
    }
}

void fn_1_C1C(OMOBJ *obj)
{
    fn_1_444(obj);
    if (WipeCheckEnd() == 0) {
        fn_1_33E8();
        fn_1_2438();
        fn_1_6338();
        fn_1_6C74();
        GameMesClose();
        HuAudFadeOut(1);
        omOvlReturnEx(1, 1);
    }
}

void fn_1_E28(OMOBJ *obj)
{
    M534Work *work;

    work = obj->data;
    fn_1_444(obj);
    switch (work->gameState) {
        case 0:
            lbl_1_bss_6 = GameMesCreate(2, 0);
            lbl_1_bss_8 = HuAudBGMPlay(0x37);
            work->gameState = 1;
            work->gameTimer = 0;
            break;
        case 1:
            if (GameMesStatGet(lbl_1_bss_6) == 0 && work->pauseFlag == 0) {
                lbl_1_bss_0 = MgTimerCreate(0);
                MgTimerParamSet(lbl_1_bss_0, 0x258, 0, 0);
                MgTimerModeOnSet(lbl_1_bss_0, 1);
                work->gameState = 2;
                work->gameTimer = 0;
                obj->objFunc = fn_1_10F0;
            }
            break;
    }
}

void fn_1_10F0(OMOBJ *obj)
{
    M534Work *work;
    s32 done;

    work = obj->data;
    done = 0;
    fn_1_444(obj);
    if (MgTimerDoneCheck(lbl_1_bss_0) != 0) {
        done = 1;
    }
    if (done != 0) {
        lbl_1_bss_4 = GameMesCreate(2, 1);
        if (lbl_1_bss_8 != -1) {
            HuAudSStreamFadeOut(lbl_1_bss_8, 0x64);
            lbl_1_bss_8 = -1;
        }
        work->gameState = 3;
        work->gameTimer = 0;
        if (work->pauseFlag == 0) {
            obj->objFunc = fn_1_1364;
        }
    }
}

void fn_1_1364(OMOBJ *obj)
{
    M534Work *work;

    work = obj->data;
    if (lbl_1_bss_0 != NULL) {
        MgTimerKill(lbl_1_bss_0);
        lbl_1_bss_0 = NULL;
    }
    fn_1_444(obj);
    if (fn_1_17C8() != 0 && work->readyFlags == 0x1111) {
        work->gameState = 4;
        work->gameTimer = 0;
        fn_1_518(obj);
    }
}

s32 fn_1_1694(void)
{
    return ((M534Work *)lbl_1_bss_1C->data)->mode;
}

u32 fn_1_16AC(void)
{
    return ((M534Work *)lbl_1_bss_1C->data)->camState;
}

u32 fn_1_16C4(void)
{
    return ((M534Work *)lbl_1_bss_1C->data)->gameState;
}

u32 fn_1_16DC(void)
{
    return ((M534Work *)lbl_1_bss_1C->data)->resultState;
}

void fn_1_16F4(s32 side)
{
    ((M534Work *)lbl_1_bss_1C->data)->winSide = side;
}

s32 fn_1_170C(s32 no)
{
    M534Work *work = lbl_1_bss_1C->data;
    return work->winner[no];
}

void fn_1_173C(s32 no)
{
    ((M534Work *)lbl_1_bss_1C->data)->readyFlags |= 1 << ((no & 3) * 4);
}

void fn_1_176C(s32 no)
{
    ((M534Work *)lbl_1_bss_1C->data)->doneFlags |= 1 << ((no & 3) * 4);
}

s32 fn_1_179C(void)
{
    return lbl_1_bss_4 != -1;
}

s32 fn_1_17C8(void)
{
    return GameMesStatGet(lbl_1_bss_4) == 0;
}

void fn_1_1800(s32 no, s32 side, s32 team)
{
    M534Work *work = lbl_1_bss_1C->data;
    no &= 3;
    work->side[no] = side;
    work->team[no] = team;
}

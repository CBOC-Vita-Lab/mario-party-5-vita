#include "REL/mgfreeDll.h"

#include "game/audio.h"
#include "game/armem.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/thpmain.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_A0(s32 arg0);
void fn_1_114(s32 arg0);
void fn_1_160(s32 mdl, float start, float end);
void fn_1_1C8(u32 arg0);
void fn_1_1E4(u32 arg0);
s32 fn_1_200(s32 arg0);
u8 fn_1_218(void);
s32 fn_1_244(void);
void fn_1_26C(s32 arg0);
float fn_1_2B4(float arg0, float arg1, float arg2);
s32 fn_1_2C4(float *arg0, float arg1, float arg2);
void fn_1_4CC(void);
void fn_1_684(void);
void fn_1_708(void);
void fn_1_8C0(void);
void fn_1_944(s32 arg0);
void fn_1_128C(void);
void fn_1_1568(void);
void fn_1_15B8(void);
void fn_1_1828(void);
void fn_1_19F8(s32 arg0);
void fn_1_1B84(void);
void fn_1_1F50(void);
void fn_1_205C(void);
void fn_1_21AC(void);
void fn_1_2C40(void);
void fn_1_37A4(void);
void fn_1_3C8C(void);
void fn_1_45A4(void);
u32 fn_1_46AC(s32 arg0);



Vec lbl_1_data_0[2] = {
    { 0.0f, 970.0f, -900.0f },
    { 0.0f, 3000.0f, -900.0f },
};

typedef struct {
    s32 dataNum;
    s32 camBit;
    s32 layer;
    s32 attr1;
    s32 attr2;
} MgfreeModelDef;

MgfreeModelDef lbl_1_data_18[13] = {
    { 0x970002, 0x10, 0, 0, 0x40000001 },
    { 0x970003, 0x10, 3, 0, 0x40000001 },
    { 0x970004, 0x10, 5, 0, 0x40000001 },
    { 0x970005, 0x10, 5, 0, 0x40000001 },
    { 0x970006, 0x10, 3, 0, 0x40000001 },
    { 0x970008, 0x10, 3, 0, 0x40000001 },
    { 0x97000A, 0x10, 3, 0, 0x40000001 },
    { 0x97000C, 0x10, 3, 0, 0x40000001 },
    { 0x97000D, 0x10, 3, 0, 0x40000001 },
    { 0x97000B, 0x10, 3, 0, 0x40000001 },
    { 0x970009, 0x10, 3, 0, 0x40000001 },
    { 0x970007, 0x10, 3, 0, 0x40000001 },
    { 0x97000E, 0x10, 4, 0, 0x40000001 },
};

struct {
    s32 type;
    s32 mesId;
} lbl_1_data_11C[8] = {
    { 0, 0xE0007 },
    { 1, 0xE0008 },
    { 2, 0xE0009 },
    { 3, 0xE000A },
    { 6, 0xE000B },
    { 4, 0xE000C },
    { 8, 0xE000D },
    { 5, 0xE000E },
};

Vec lbl_1_data_15C = { 0.0f, 650.0f, -900.0f };

float lbl_1_data_168[8] = { 20.0f, 120.0f, 220.0f, 320.0f, 370.0f, 320.0f, 220.0f, 120.0f };
float lbl_1_data_188[8] = { 1.0f, 0.9f, 0.8f, 0.7f, 0.6f, 0.7f, 0.8f, 0.9f };

Vec lbl_1_data_1A8[2] = {
    { 270.0f, 0.0f, 200.0f },
    { 5000.0f, 0.0f, 5000.0f },
};

Vec lbl_1_data_1C0[2] = {
    { -60.0f, -80.0f, 400.0f },
    { 2000.0f, -80.0f, 400.0f },
};

// Shift-JIS debug strings
char lbl_1_data_1D8[] = "\t\tMovie Phase : \x8F\x89\x8A\xFA\x89\xBB\n";
char lbl_1_data_1F0[] = "\t\tMovie Phase : \x8A\x4A\x8E\x6E\x83\x4A\x83\x45\x83\x93\x83\x67\x8A\x4A\x8E\x6E\n";
char lbl_1_data_212[] = "\t\tMovie Phase : \x8A\x4A\x8E\x6E\x83\x4A\x83\x45\x83\x93\x83\x67\x8F\x49\x97\xB9\n";
char lbl_1_data_234[] = "\t\tMovie Phase : \x83\x80\x81\x5B\x83\x72\x81\x5B\x8F\x49\x97\xB9\x91\xD2\x8B\x40\n";
char lbl_1_data_256[] = "\t\tMovie Phase : \x83\x80\x81\x5B\x83\x72\x81\x5B\x8F\x49\x97\xB9\n";
char lbl_1_data_274[] = "\t\tMovie Phase : \x83\x80\x81\x5B\x83\x72\x81\x5B\x93\xC7\x82\xDD\x8D\x9E\x82\xDD\x8A\x4A\x8E\x6E\n";
char lbl_1_data_29A[] = "\t\tMovie Phase : \x83\x80\x81\x5B\x83\x72\x81\x5B\x93\xC7\x82\xDD\x8D\x9E\x82\xDD\x8F\x49\x97\xB9\n";

MGFREE_WORK *lbl_1_bss_0;
MGFREE_MODE *lbl_1_bss_4;
MGFREE_WORK lbl_1_bss_8;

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

void fn_1_A0(s32 arg0)
{
    if (WipeTypeGet() == 0x89) {
        WipeCreate(1, 0, arg0);
    } else {
        WipeCreate(1, 5, arg0);
    }
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_114(s32 arg0)
{
    WipeCreate(2, 6, arg0);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_160(s32 mdl, float start, float end)
{
    Hu3DMotionStartEndSet(mdl, start, end);
    Hu3DMotionTimeSet(mdl, start);
    Hu3DMotionShapeTimeSet(mdl, start);
}

void fn_1_1C8(u32 arg0)
{
    lbl_1_bss_0->flags |= arg0;
}

void fn_1_1E4(u32 arg0)
{
    lbl_1_bss_0->flags &= ~arg0;
}

s32 fn_1_200(s32 arg0)
{
    return lbl_1_bss_0->flags & arg0;
}

u8 fn_1_218(void)
{
    return lbl_1_data_11C[lbl_1_bss_4->idx].type;
}

s32 fn_1_244(void)
{
    return lbl_1_data_11C[lbl_1_bss_4->idx].mesId;
}

void fn_1_26C(s32 arg0)
{
    OMOVLHIS *his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, arg0, his->stat);
}

float fn_1_2B4(float arg0, float arg1, float arg2)
{
    return arg1 + (arg2 * (arg0 - arg1));
}

// NONMATCHING: register/local-variable allocation differs from original
s32 fn_1_2C4(float *arg0, float arg1, float arg2)
{
    float diff;
    float absDiff;
    float diff2;

    diff = *arg0 - arg1;
    diff2 = fmodf(diff, 180.0f);
    if (fabsf(fmodf(diff, 360.0f)) > 180.0f) {
        if (diff2 > 0.0f) {
            diff2 = -(180.0f - fabsf(diff2));
        } else {
            diff2 = 180.0f - fabsf(diff2);
        }
    }
    absDiff = fabsf(diff2);
    if (absDiff < arg2) {
        *arg0 = arg1;
        return 1;
    }
    if (diff2 > 0.0f) {
        diff2 -= arg2;
    } else {
        diff2 += arg2;
    }
    *arg0 = arg1 + diff2;
    return 0;
}

void fn_1_4CC(void)
{
    s32 mdl = lbl_1_bss_0->mdl[3];

    lbl_1_bss_0->flags &= ~4;
    Hu3DModelAttrReset(mdl, 0x40000001);
    fn_1_160(mdl, 121.0f, 145.0f);
    while (Hu3DMotionEndCheck(mdl) == 0) {
        if (lbl_1_bss_0->flags & 4) {
            fn_1_160(mdl, 121.0f, 145.0f);
            lbl_1_bss_0->flags &= ~4;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    fn_1_160(mdl, 0.0f, 120.0f);
    lbl_1_bss_0->prcR = 0;
    HuPrcEnd();
}

void fn_1_684(void)
{
    lbl_1_bss_0->flags |= 4;
    if (lbl_1_bss_0->prcR == 0) {
        lbl_1_bss_0->prcR = (u32)HuPrcChildCreate(fn_1_4CC, 100, 0x1000, 0, lbl_1_bss_0->objman);
    }
}

void fn_1_708(void)
{
    s32 mdl = lbl_1_bss_0->mdl[2];

    lbl_1_bss_0->flags &= ~8;
    Hu3DModelAttrReset(mdl, 0x40000001);
    fn_1_160(mdl, 121.0f, 145.0f);
    while (Hu3DMotionEndCheck(mdl) == 0) {
        if (lbl_1_bss_0->flags & 8) {
            fn_1_160(mdl, 121.0f, 145.0f);
            lbl_1_bss_0->flags &= ~8;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrReset(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x40000001);
    fn_1_160(mdl, 0.0f, 120.0f);
    lbl_1_bss_0->prcL = 0;
    HuPrcEnd();
}

void fn_1_8C0(void)
{
    lbl_1_bss_0->flags |= 8;
    if (lbl_1_bss_0->prcL == 0) {
        lbl_1_bss_0->prcL = (u32)HuPrcChildCreate(fn_1_708, 100, 0x1000, 0, lbl_1_bss_0->objman);
    }
}

// NONMATCHING: register/local-variable allocation differs from original
void fn_1_944(s32 arg0)
{
    Vec pos;
    float t;
    float rad;
    float angle;
    MGFREE_ICON *icon;
    s32 step;
    s32 max;
    s32 i;

    fn_1_A454();
    lbl_1_bss_4->idx += arg0;
    if (lbl_1_bss_4->idx < 0) {
        lbl_1_bss_4->idx += 8;
    }
    lbl_1_bss_4->idx %= 8;
    HuAudFXPlay(0x4F3);
    if (arg0 > 0) {
        fn_1_8C0();
        icon = &lbl_1_bss_0->icon[0];
        for (i = 8; i-- != 0; icon++) {
            icon->slot++;
            icon->slot = icon->slot % 8;
        }
    } else if (arg0 < 0) {
        fn_1_684();
        icon = &lbl_1_bss_0->icon[0];
        for (i = 8; i-- != 0; icon++) {
            icon->slot--;
            if (icon->slot < 0) {
                icon->slot += 8;
            }
        }
    }
    max = 15;
    step = 0;
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[12], 1);
    icon = &lbl_1_bss_0->icon[0];
    for (i = 8; i-- != 0; icon++) {
        angle = 90.0f + (45.0f * icon->slot);
        if (angle > 360.0f) {
            angle -= 360.0f;
        }
        icon->unk8 = 0.0f;
        icon->fromAngle = icon->angle;
        icon->fromY = icon->y;
        icon->fromScale = icon->scale;
        icon->toAngle = angle;
        icon->toY = lbl_1_data_168[icon->slot];
        icon->toScale = lbl_1_data_188[icon->slot];
        if (arg0 < 0 && icon->fromAngle < icon->toAngle) {
            icon->fromAngle += 360.0f;
        }
    }
    while (step != max) {
        step++;
        icon = &lbl_1_bss_0->icon[0];
        t = (float)step / (float)max;
        t = sin(M_PI * (float)sin(M_PI * t / 2.0) / 2.0);
        for (i = 8; i-- != 0; icon++) {
            icon->angle = fn_1_2B4(icon->toAngle, icon->fromAngle, t);
            icon->y = fn_1_2B4(icon->toY, icon->fromY, t);
            icon->scale = fn_1_2B4(icon->toScale, icon->fromScale, t);
        }
        icon = &lbl_1_bss_0->icon[0];
        for (i = 8; i-- != 0; icon++) {
            rad = M_PI * icon->angle / 180.0;
            pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[0].x * cos(rad);
            pos.y = lbl_1_data_15C.y + icon->y;
            pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[0].z * sin(rad);
            Hu3DModelPosSetV(icon->mdlId, &pos);
            Hu3DModelScaleSet(icon->mdlId, icon->scale, icon->scale, icon->scale);
        }
        HuPrcVSleep();
    }
    icon = &lbl_1_bss_0->icon[0];
    for (i = 8; i-- != 0; icon++) {
        t = (float)step / (float)max;
        icon->angle = fn_1_2B4(icon->toAngle, icon->fromAngle, t);
        icon->y = fn_1_2B4(icon->toY, icon->fromY, t);
        icon->scale = fn_1_2B4(icon->toScale, icon->fromScale, t);
        if (icon->angle >= 360.0f) {
            icon->angle -= 360.0f;
        }
        if (icon->angle >= 360.0f) {
            icon->angle -= 360.0f;
        }
        if (icon->angle >= 360.0f) {
            icon->angle -= 360.0f;
        }
        rad = M_PI * icon->angle / 180.0;
        pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[0].x * cos(rad);
        pos.y = lbl_1_data_15C.y + icon->y;
        pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[0].z * sin(rad);
        Hu3DModelPosSetV(icon->mdlId, &pos);
        Hu3DModelScaleSet(icon->mdlId, icon->scale, icon->scale, icon->scale);
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[12], 1);
    Hu3DMotionTimeSet(lbl_1_bss_0->mdl[12], 0.0f);
}

void fn_1_128C(void)
{
    s32 thpSpr = -1;
    s32 loop = 1;
    s32 timer;
    s32 mgNo;
    char *path;

    while (loop != 0) {
        switch (lbl_1_bss_0->thpState) {
            case 0:
                OSReport(lbl_1_data_1D8);
                if (thpSpr >= 0) {
                    HuTHPClose();
                    Hu3DModelMatHookSet(lbl_1_bss_0->mdl[1], NULL);
                    thpSpr = -1;
                }
                timer = 120;
                OSReport(lbl_1_data_1F0);
                lbl_1_bss_0->thpState = 1;
                break;
            case 1:
                timer--;
                if (timer == 0) {
                    OSReport(lbl_1_data_212);
                    OSReport(lbl_1_data_234);
                    lbl_1_bss_0->thpState = 2;
                }
                break;
            case 2:
                if (HuTHPProcCheck() == 0) {
                    OSReport(lbl_1_data_256);
                    lbl_1_bss_0->thpState = 3;
                }
                break;
            case 3:
                mgNo = fn_1_A4DC();
                if (mgNo >= 0) {
                    path = mgDataTbl[mgNo].movie[0];
                    if (mgNo + 0x1F5 == 0x207) {
                        path = mgDataTbl[mgNo].movie[(s8)fn_1_4D4C()];
                    }
                    OSReport(lbl_1_data_274);
                    thpSpr = HuTHPSprCreateVol(path, 1, 0, 0.0f);
                    lbl_1_bss_0->thpState = 4;
                }
                break;
            case 4:
                if (HuTHPStartCheck() != 0) {
                    OSReport(lbl_1_data_29A);
                    Hu3DModelMatHookSet(lbl_1_bss_0->mdl[1], HuTHPMatHook);
                    lbl_1_bss_0->thpState = 5;
                }
                break;
            case 6:
                if (thpSpr >= 0) {
                    HuTHPClose();
                    Hu3DModelMatHookSet(lbl_1_bss_0->mdl[1], NULL);
                    thpSpr = -1;
                }
                lbl_1_bss_0->thpState = 5;
                break;
            case 7:
                if (thpSpr >= 0) {
                    HuTHPClose();
                    Hu3DModelMatHookSet(lbl_1_bss_0->mdl[1], NULL);
                    thpSpr = -1;
                }
                if (HuTHPProcCheck() == 0) {
                    loop = 0;
                }
                break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_0->prcThp = 0;
    HuPrcEnd();
}

void fn_1_1568(void)
{
    lbl_1_bss_0->thpState = 7;
    while (lbl_1_bss_0->prcThp != 0) {
        HuPrcVSleep();
    }
}

void fn_1_15B8(void)
{
    s32 mgNo = fn_1_A4DC();

    if (lbl_1_bss_0->anim >= 0) {
        Hu3DAnimKill(lbl_1_bss_0->anim);
    }
    if (mgNo >= 0) {
        if (mgNo + 0x1F5 == 0x207) {
            switch ((s8)fn_1_4D4C()) {
                case 0:
                    lbl_1_bss_0->anim = Hu3DAnimCreate(lbl_1_bss_0->instPic[mgNo], lbl_1_bss_0->mdl[1], "mg_shot");
                    break;
                case 1:
                    lbl_1_bss_0->anim = Hu3DAnimCreate(lbl_1_bss_0->instPic2[0], lbl_1_bss_0->mdl[1], "mg_shot");
                    break;
                case 2:
                    lbl_1_bss_0->anim = Hu3DAnimCreate(lbl_1_bss_0->instPic2[1], lbl_1_bss_0->mdl[1], "mg_shot");
                    break;
            }
        } else {
            lbl_1_bss_0->anim = Hu3DAnimCreate(lbl_1_bss_0->instPic[mgNo], lbl_1_bss_0->mdl[1], "mg_shot");
        }
        lbl_1_bss_0->thpState = 0;
        if (lbl_1_bss_0->prcThp == 0) {
            lbl_1_bss_0->prcThp = (u32)HuPrcChildCreate(fn_1_128C, 200, 0x1000, 0, lbl_1_bss_0->objman);
        }
    } else {
        lbl_1_bss_0->anim = Hu3DAnimCreate(lbl_1_bss_0->noPic, lbl_1_bss_0->mdl[1], "mg_shot");
        lbl_1_bss_0->thpState = 6;
    }
}

void fn_1_1828(void)
{
    s32 i;

    if (lbl_1_bss_0->camCur >= 0) {
        Hu3DCameraMotionOff(lbl_1_bss_0->mdl[lbl_1_bss_0->camCur]);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[lbl_1_bss_0->camCur], 0x40000002);
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[lbl_1_bss_0->camNext], 0x40000002);
    Hu3DCameraMotionOn(lbl_1_bss_0->mdl[lbl_1_bss_0->camNext], 0x10);
    Hu3DCameraMotionStart(lbl_1_bss_0->mdl[lbl_1_bss_0->camNext], 0x10);
    lbl_1_bss_0->camCur = lbl_1_bss_0->camNext;
    i = Hu3DMotionMaxTimeGet(lbl_1_bss_0->mdl[lbl_1_bss_0->camNext]);
    while (i-- != 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flags |= 2;
    HuPrcEnd();
}

void fn_1_19F8(s32 arg0)
{
    lbl_1_bss_0->flags &= ~2;
    if (lbl_1_bss_0->camCur == arg0) {
        lbl_1_bss_0->flags |= 2;
        return;
    }
    lbl_1_bss_0->camNext = arg0;
    if (arg0 < 0) {
        if (lbl_1_bss_0->camCur >= 0) {
            Hu3DCameraMotionOff(lbl_1_bss_0->mdl[lbl_1_bss_0->camCur]);
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[lbl_1_bss_0->camCur], 0x40000002);
        }
        lbl_1_bss_0->camCur = lbl_1_bss_0->camNext;
        lbl_1_bss_0->flags |= 2;
        return;
    }
    lbl_1_bss_0->flags &= ~2;
    HuPrcChildCreate(fn_1_1828, 100, 0x1000, 0, lbl_1_bss_0->objman);
    HuPrcVSleep();
}

void fn_1_1B84(void)
{
    s32 i;
    s32 mdl;
    MgfreeModelDef *e;

    for (i = 13; i-- != 0;) {
        e = &lbl_1_data_18[i];
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(e->dataNum, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[i] = mdl;
        Hu3DModelCameraSet(mdl, e->camBit);
        Hu3DModelLayerSet(mdl, e->layer);
        if (e->attr1 != 0) {
            Hu3DModelAttrSet(mdl, e->attr1);
        }
        if (e->attr2 != 0) {
            Hu3DModelAttrSet(mdl, e->attr2);
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[1], &lbl_1_data_1C0[0]);
    fn_1_160(lbl_1_bss_0->mdl[12], 0.0f, 300.0f);
    Hu3DModelPosSet(lbl_1_bss_0->mdl[3], 20.0f, 0.0f, 400.0f);
    Hu3DModelPosSet(lbl_1_bss_0->mdl[2], -20.0f, 0.0f, 400.0f);
    Hu3DModelScaleSet(lbl_1_bss_0->mdl[3], 0.8f, 0.8f, 0.8f);
    Hu3DModelScaleSet(lbl_1_bss_0->mdl[2], 0.8f, 0.8f, 0.8f);
    fn_1_160(lbl_1_bss_0->mdl[3], 0.0f, 120.0f);
    fn_1_160(lbl_1_bss_0->mdl[2], 0.0f, 120.0f);
    {
    int camData[1] = { 0x970039 };
    for (i = 1; i-- != 0;) {
        mdl = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(camData[i], 0x10000000, HEAP_MODEL)), 0x10);
        lbl_1_bss_0->mdl[i + 13] = mdl;
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DCameraMotionOff(mdl);
    }
    }
}

void ObjectSetup(void)
{
    _SetFlag(0xB);
    mgPauseExitF = 1;
    GwSystem.subGameNo = 0;
    HuPrcChildCreate(fn_1_1F50, 200, 0x3000, 0, HuPrcCurrentGet());
}

void fn_1_1F50(void)
{
    OMOVLHIS *his;
    s32 loop;

    his = omOvlHisGet(0);
    fn_1_21AC();
    loop = 1;
    while (loop != 0) {
        switch (his->evtno) {
            case 0:
                fn_1_2C40();
                break;
            case 1:
                fn_1_37A4();
                break;
            case 2:
                fn_1_3C8C();
                break;
            case 3:
                fn_1_205C();
                break;
            case 4:
                HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 1000);
                lbl_1_bss_0->bgm = -1;
                WipeCreate(2, 6, 60);
                while (WipeCheckEnd() != 0) {
                    HuPrcVSleep();
                }
                loop = 0;
                break;
        }
        HuPrcVSleep();
    }
    fn_1_45A4();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_205C(void)
{
    OMOVLHIS *his;
    s32 mgNo;

    HuAudSStreamFadeOut(lbl_1_bss_0->bgm, 1000);
    lbl_1_bss_0->bgm = -1;
    WipeCreate(2, 6, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->thpState = 7;
    while (lbl_1_bss_0->prcThp != 0) {
        HuPrcVSleep();
    }
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, his->stat);
    HuDataDirClose(0x970000);
    HuDataDirClose(0x270000);
    GwSystem.mgNo = lbl_1_bss_0->sel;
    mgNo = lbl_1_bss_0->sel + 0x1F5;
    GWMgUnlockSet(mgNo);
    GwSystem.mgNo = mgNo - 0x1F5;
    GwSystem.mgInstF = 1;
    omOvlCallEx(DLL_instdll, 1, 0, 0);
    while (1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: register/local-variable allocation differs from original
void fn_1_21AC(void)
{
    s32 slot;
    s16 light;
    s32 i;
    s32 j;
    s32 mdl;
    s16 logo;
    MGFREE_ICON *icon;
    MgfreeModelDef *e;
    s32 idx;
    float scale;
    OMOVLHIS *his;
    ANIMDATA *anim;

    his = omOvlHisGet(0);
    lbl_1_bss_4 = (MGFREE_MODE *)mgModeWork;
    lbl_1_bss_0 = &lbl_1_bss_8;
    HuDataSelHeapReadNum(0x270000, 0x10000000, HEAP_MODEL);
    HuAR_DVDtoARAM(0x970000);
    lbl_1_bss_0->camCur = -1;
    lbl_1_bss_0->anim = -1;
    lbl_1_bss_0->prcR = 0;
    lbl_1_bss_0->prcL = 0;
    lbl_1_bss_0->prcThp = 0;
    lbl_1_bss_0->bgm = -1;
    lbl_1_bss_0->thpState = 0;
    {
    Vec lightDir = { -1.0f, -1.0f, -1.0f };
    Vec lightPos = { 3000.0f, 3000.0f, 3000.0f };
    lbl_1_bss_0->objman = omInitObjMan(200, 1000);
    omGameSysInit(lbl_1_bss_0->objman);
    Hu3DCameraCreate(0x10);
    Hu3DCameraPerspectiveSet(0x10, 60.0f, 20.0f, 60000.0f, 1.2f);
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &lightPos, &lightDir);
    HuWinInit(1);
    if (his->evtno == 0) {
        _SetFlag(0x30003);
        _SetFlag(0x30001);
        mgInstExitF = 1;
        lbl_1_bss_4->idx = 0;
        lbl_1_bss_4->unk4 = 0;
        lbl_1_bss_4->unk8 = 0;
        lbl_1_bss_4->unkC = 0;
    }
    for (i = 13; i-- != 0;) {
        e = &lbl_1_data_18[i];
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(e->dataNum, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[i] = mdl;
        Hu3DModelCameraSet(mdl, e->camBit);
        Hu3DModelLayerSet(mdl, e->layer);
        if (e->attr1 != 0) {
            Hu3DModelAttrSet(mdl, e->attr1);
        }
        if (e->attr2 != 0) {
            Hu3DModelAttrSet(mdl, e->attr2);
        }
    }
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[1], &lbl_1_data_1C0[0]);
    fn_1_160(lbl_1_bss_0->mdl[12], 0.0f, 300.0f);
    Hu3DModelPosSet(lbl_1_bss_0->mdl[3], 20.0f, 0.0f, 400.0f);
    Hu3DModelPosSet(lbl_1_bss_0->mdl[2], -20.0f, 0.0f, 400.0f);
    Hu3DModelScaleSet(lbl_1_bss_0->mdl[3], 0.8f, 0.8f, 0.8f);
    Hu3DModelScaleSet(lbl_1_bss_0->mdl[2], 0.8f, 0.8f, 0.8f);
    fn_1_160(lbl_1_bss_0->mdl[3], 0.0f, 120.0f);
    fn_1_160(lbl_1_bss_0->mdl[2], 0.0f, 120.0f);
    {
    int camData[1] = { 0x970039 };
    for (i = 1; i-- != 0;) {
        mdl = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(camData[i], 0x10000000, HEAP_MODEL)), 0x10);
        lbl_1_bss_0->mdl[i + 13] = mdl;
        Hu3DModelAttrSet(mdl, 0x40000002);
        Hu3DCameraMotionOff(mdl);
    }
    }
    logo = Hu3DModelCreate(HuDataSelHeapReadNum(0x180000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->logoMdl = logo;
    lbl_1_bss_0->logoPos = lbl_1_data_0[0];
    Hu3DMotionSet(logo, Hu3DJointMotion(logo, HuDataSelHeapReadNum(0x180001, 0x10000000, HEAP_MODEL)));
    Hu3DModelAttrSet(logo, 0x40000001);
    Hu3DModelLayerSet(logo, 4);
    Hu3DModelCameraSet(logo, 0x10);
    Hu3DModelPosSetV(logo, &lbl_1_bss_0->logoPos);
    Hu3DModelScaleSet(logo, 4.0f, 4.0f, 4.0f);
    for (i = 0; i < 8; i++) {
        if (i != 0) {
            lbl_1_data_188[i] = 0.7 * lbl_1_data_188[i - 1];
        } else {
            lbl_1_data_188[i] = 1.0f;
        }
    }
    lbl_1_data_188[7] = lbl_1_data_188[1];
    lbl_1_data_188[6] = lbl_1_data_188[2];
    lbl_1_data_188[5] = lbl_1_data_188[3];
    for (slot = 0; slot < 8; slot++) {
        idx = (8 - lbl_1_bss_4->idx + slot) % 8;
        icon = &lbl_1_bss_0->icon[idx];
        scale = 90.0f + (45.0f * slot);
        if (scale >= 360.0f) {
            scale -= 360.0f;
        }
        icon->mdlId = lbl_1_bss_0->mdl[idx + 4];
        icon->angle = scale;
        icon->y = lbl_1_data_168[slot];
        icon->scale = lbl_1_data_188[slot];
        icon->slot = slot;
    }
    for (i = 0; mgDataTbl[i].ovl != 0xFFFF; i++) {
        for (j = 8; j-- != 0;) {
            if (lbl_1_data_11C[j].type == mgDataTbl[i].type) {
                anim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[i].instPic[0], 0x10000000, HEAP_MODEL));
                HuSprAnimLock(anim);
                lbl_1_bss_0->instPic[i] = anim;
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[18].instPic[i + 1], 0x10000000, HEAP_MODEL));
        HuSprAnimLock(anim);
        lbl_1_bss_0->instPic2[i] = anim;
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x97001C, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(anim);
    lbl_1_bss_0->noPic = anim;
    }
}

// NONMATCHING: register/local-variable allocation differs from original
void fn_1_2C40(void)
{
    CAMMOTIONWORK *camP;
    int camMax;
    Vec pos;
    OMOVLHIS *his;
    MGFREE_ICON *icon;
    float rad;
    float t;
    float f;
    float sx;
    float sz;
    s32 i;
    s32 j;

    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 2, his->stat);
    icon = &lbl_1_bss_0->icon[0];
    for (i = 8; i-- != 0; icon++) {
        rad = M_PI * icon->angle / 180.0;
        pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[1].x * cos(rad);
        pos.y = lbl_1_data_15C.y + icon->y;
        pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[1].z * sin(rad);
        Hu3DModelPosSetV(icon->mdlId, &pos);
        Hu3DModelScaleSet(icon->mdlId, 0.0f, 0.0f, 0.0f);
    }
    pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[0].x * cos(1.5707963267948966);
    pos.y = lbl_1_data_15C.y + lbl_1_data_168[0];
    pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[0].z * sin(1.5707963267948966);
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[12], &pos);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[12], 1);
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[1], &lbl_1_data_1C0[1]);
    Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[3], 0.0f);
    Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[2], 0.0f);
    lbl_1_bss_0->logoPos = lbl_1_data_0[1];
    Hu3DModelPosSetV(lbl_1_bss_0->logoMdl, &lbl_1_bss_0->logoPos);
    lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    camP = lbl_1_bss_0->camWork;
    camMax = 31;
    camP = lbl_1_bss_0->camWork;
    lbl_1_bss_0->camNum = CamMotionExPathGet(lbl_1_bss_0->mdl[13], 6, 48.0f, 0, &camP, &camMax);
    camP = &lbl_1_bss_0->camWork[lbl_1_bss_0->camNum - 1];
    lbl_1_bss_4->camPos = camP->pos;
    lbl_1_bss_4->camUp = camP->up;
    lbl_1_bss_4->camTarget = camP->target;
    lbl_1_bss_4->camFov = camP->fov;
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_4->camFov, 20.0f, 60000.0f, 1.2f);
    lbl_1_bss_0->flags &= ~2;
    if (lbl_1_bss_0->camCur == 13) {
        lbl_1_bss_0->flags |= 2;
    } else {
        lbl_1_bss_0->camNext = 13;
        lbl_1_bss_0->flags &= ~2;
        HuPrcChildCreate(fn_1_1828, 100, 0x1000, 0, lbl_1_bss_0->objman);
        HuPrcVSleep();
    }
    fn_1_6BC4(1, lbl_1_bss_4->unk4, lbl_1_bss_4->unk8, lbl_1_bss_4->unkC);
    if (WipeTypeGet() == 0x89) {
        WipeCreate(1, 0, 60);
    } else {
        WipeCreate(1, 5, 60);
    }
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; (f32)i <= 60.0f; i++) {
        t = (float)i / 60.0f;
        t = sin(M_PI * t / 2.0);
        t = sin(M_PI * t / 2.0);
        lbl_1_bss_0->logoPos.y = lbl_1_data_0[1].y + (t * (lbl_1_data_0[0].y - lbl_1_data_0[1].y));
        Hu3DModelPosSetV(lbl_1_bss_0->logoMdl, &lbl_1_bss_0->logoPos);
        Hu3DModelRotSet(lbl_1_bss_0->logoMdl, 0.0f, 1080.0f * ((float)i / 60.0f), 0.0f);
        HuPrcVSleep();
    }
    for (i = 60; i-- != 0;) {
        t = sin(M_PI * (float)sin(M_PI * ((float)i / 60.0f) / 2.0) / 2.0);
        icon = &lbl_1_bss_0->icon[0];
        for (j = 8; j-- != 0; icon++) {
            rad = M_PI * icon->angle / 180.0;
            pos.y = lbl_1_data_15C.y + icon->y;
            sx = lbl_1_data_1A8[0].x + (t * (lbl_1_data_1A8[1].x - lbl_1_data_1A8[0].x));
            pos.x = lbl_1_data_15C.x + sx * cos(rad);
            sz = lbl_1_data_1A8[0].z + (t * (lbl_1_data_1A8[1].z - lbl_1_data_1A8[0].z));
            pos.z = lbl_1_data_15C.z + sz * sin(rad);
            Hu3DModelPosSetV(icon->mdlId, &pos);
            f = icon->scale * (1.0f - t);
            if (f < 0.00001) {
                f = 0.00001f;
            }
            Hu3DModelScaleSet(icon->mdlId, f, f, f);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[12], 1);
    fn_1_A068();
    for (i = 60; i-- != 0;) {
        t = (float)i / 60.0f;
        pos = lbl_1_data_1C0[0];
        pos.x = lbl_1_data_1C0[0].x + (t * (lbl_1_data_1C0[1].x - lbl_1_data_1C0[0].x));
        Hu3DModelPosSetV(lbl_1_bss_0->mdl[1], &pos);
        HuPrcVSleep();
    }
    for (i = 0; (f32)i <= 30.0f; i++) {
        t = (float)i / 30.0f;
        Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[3], t);
        Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[2], t);
        HuPrcVSleep();
    }
}

void fn_1_37A4(void)
{
    CAMMOTIONWORK *camP;
    int camMax;
    Vec pos;
    OMOVLHIS *his;
    MGFREE_ICON *icon;
    float rad;
    s32 i;

    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 2, his->stat);
    icon = &lbl_1_bss_0->icon[0];
    for (i = 8; i-- != 0; icon++) {
        rad = M_PI * icon->angle / 180.0;
        pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[0].x * cos(rad);
        pos.y = lbl_1_data_15C.y + icon->y;
        pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[0].z * sin(rad);
        Hu3DModelPosSetV(icon->mdlId, &pos);
        Hu3DModelScaleSet(icon->mdlId, icon->scale, icon->scale, icon->scale);
    }
    pos.x = lbl_1_data_15C.x + lbl_1_data_1A8[0].x * cos(1.5707963267948966);
    pos.y = lbl_1_data_15C.y + lbl_1_data_168[0];
    pos.z = lbl_1_data_15C.z + lbl_1_data_1A8[0].z * sin(1.5707963267948966);
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[12], &pos);
    lbl_1_bss_0->bgm = HuAudBGMPlay(0x23);
    camP = lbl_1_bss_0->camWork;
    camMax = 31;
    camP = lbl_1_bss_0->camWork;
    lbl_1_bss_0->camNum = CamMotionExPathGet(lbl_1_bss_0->mdl[13], 6, 48.0f, 0, &camP, &camMax);
    camP = &lbl_1_bss_0->camWork[lbl_1_bss_0->camNum - 1];
    lbl_1_bss_4->camPos = camP->pos;
    lbl_1_bss_4->camUp = camP->up;
    lbl_1_bss_4->camTarget = camP->target;
    lbl_1_bss_4->camFov = camP->fov;
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_4->camPos, &lbl_1_bss_4->camUp, &lbl_1_bss_4->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_4->camFov, 20.0f, 60000.0f, 1.2f);
    lbl_1_bss_0->flags &= ~2;
    if (lbl_1_bss_0->camCur == 13) {
        lbl_1_bss_0->flags |= 2;
    } else {
        lbl_1_bss_0->camNext = 13;
        lbl_1_bss_0->flags &= ~2;
        HuPrcChildCreate(fn_1_1828, 100, 0x1000, 0, lbl_1_bss_0->objman);
        HuPrcVSleep();
    }
    fn_1_6BC4(0, lbl_1_bss_4->unk4, lbl_1_bss_4->unk8, lbl_1_bss_4->unkC);
    if (WipeTypeGet() == 0x89) {
        WipeCreate(1, 0, 60);
    } else {
        WipeCreate(1, 5, 60);
    }
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

// VARS OK: original keeps the two omOvlHisGet results in separate locals (r30 / r29); ours reuses one, same values
// NONMATCHING: register/local-variable allocation differs from original
void fn_1_3C8C(void)
{
    u32 state;
    s32 dif;
    MGDATA *mg;
    s32 sub;
    s32 mgNo;
    s32 p0, p1, p2, p3;
    OMOVLHIS *his;

    state = 0;
    lbl_1_bss_0->sel = -1;
    while (lbl_1_bss_0->sel < 0) {
        HuPrcVSleep();
        if (fn_1_A544() == 0) {
            continue;
        }
        switch (state) {
            case 0:
#ifdef TARGET_PC
                {
                    extern void MgFreeListTouch(void);
                    MgFreeListTouch();
                }
#endif
                if (HuPadDStkRep[0] & 2) {
                    fn_1_4D20(5);
                } else if (HuPadDStkRep[0] & 1) {
                    fn_1_4D20(4);
                } else if (HuPadDStkRep[0] & 8) {
                    fn_1_4D20(2);
                } else if (HuPadDStkRep[0] & 4) {
                    fn_1_4D20(3);
                }
                if (HuPadBtnDown[0] & 0x40) {
                    fn_1_944(-1);
                } else if (HuPadBtnDown[0] & 0x20) {
                    fn_1_944(1);
                } else if (HuPadBtnDown[0] & 0x100) {
                    mgNo = fn_1_A4DC();
                    if (mgNo >= 0) {
                        mg = &mgDataTbl[mgNo];
                        fn_1_4D20(0x13);
                        switch (mg->type) {
                            case 0:
                            case 3:
                            case 4:
                            case 8:
                                state = 7;
                                break;
                            case 2:
                                HuAudFXPlay(1);
                                state = 1;
                                break;
                            case 1:
                                HuAudFXPlay(1);
                                state = 2;
                                break;
                            case 6:
                                HuAudFXPlay(1);
                                state = 3;
                                break;
                            case 5:
                                HuAudFXPlay(1);
                                state = 4;
                                break;
                        }
                    } else {
                        HuAudFXPlay(4);
                    }
                } else if (HuPadBtnDown[0] & 0x200) {
                    state = 8;
                }
                break;
            case 1:
                if (HuPadBtnDown[0] & 0x100) {
                    GwPlayerConf[fn_1_4D60(0)].grp = 0;
                    GwPlayerConf[fn_1_4D60(1)].grp = 0;
                    GwPlayerConf[fn_1_4D60(2)].grp = 1;
                    GwPlayerConf[fn_1_4D60(3)].grp = 1;
                    state = 7;
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    state = 0;
                    fn_1_4D20(0x15);
                } else if (HuPadDStkRep[0] & 2) {
                    fn_1_4D20(8);
                } else if (HuPadDStkRep[0] & 1) {
                    fn_1_4D20(7);
                }
                break;
            case 2:
                if (HuPadBtnDown[0] & 0x100) {
                    GwPlayerConf[fn_1_4D60(0)].grp = 0;
                    GwPlayerConf[fn_1_4D60(1)].grp = 1;
                    GwPlayerConf[fn_1_4D60(2)].grp = 1;
                    GwPlayerConf[fn_1_4D60(3)].grp = 1;
                    if (fn_1_A4DC() + 0x1F5 == 0x207) {
                        HuAudFXPlay(1);
                        fn_1_4D20(0x14);
                        state = 5;
                    } else {
                        state = 7;
                    }
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    state = 0;
                    fn_1_4D20(0x15);
                } else if (HuPadDStkRep[0] & 2) {
                    fn_1_4D20(0xA);
                } else if (HuPadDStkRep[0] & 1) {
                    fn_1_4D20(9);
                }
                break;
            case 3:
                if (HuPadBtnDown[0] & 0x100) {
                    GwPlayerConf[fn_1_4D60(0)].grp = 0;
                    GwPlayerConf[fn_1_4D60(1)].grp = 1;
                    GwPlayerConf[fn_1_4D60(2)].grp = 3;
                    GwPlayerConf[fn_1_4D60(3)].grp = 3;
                    if (fn_1_A4DC() + 0x1F5 == 0x228) {
                        HuAudFXPlay(1);
                        fn_1_4D20(0x14);
                        state = 6;
                    } else {
                        state = 7;
                    }
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    state = 0;
                    fn_1_4D20(0x15);
                } else if (HuPadDStkRep[0] & 2) {
                    fn_1_4D20(0xC);
                } else if (HuPadDStkRep[0] & 1) {
                    fn_1_4D20(0xB);
                }
                break;
            case 4:
                if (HuPadBtnDown[0] & 0x100) {
                    int difTbl[4] = { 0, 1, 2, 3 };
                    dif = difTbl[(s8)fn_1_4D4C()];
                    GwPlayerConf[0].dif = dif;
                    GwSystem.subGameNo = -1;
                    state = 7;
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    state = 0;
                    fn_1_4D20(0x15);
                } else if (HuPadDStkRep[0] & 2) {
                    fn_1_4D20(0xE);
                } else if (HuPadDStkRep[0] & 1) {
                    fn_1_4D20(0xD);
                }
                break;
            case 5:
                if (HuPadBtnDown[0] & 0x100) {
                    sub = (s8)fn_1_4D4C();
                    GwSystem.subGameNo = sub;
                    state = 7;
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    fn_1_4D20(0x16);
                    state = 2;
                } else if (HuPadDStkRep[0] & 8) {
                    fn_1_4D20(0xF);
                } else if (HuPadDStkRep[0] & 4) {
                    fn_1_4D20(0x10);
                }
                break;
            case 6: {
                int subTbl[3] = { 0, 1, 2 };
                if (HuPadBtnDown[0] & 0x100) {
                    mgSubMode = subTbl[(s8)fn_1_4D4C()];
                    state = 7;
                } else if (HuPadBtnDown[0] & 0x200) {
                    HuAudFXPlay(3);
                    fn_1_4D20(0x16);
                    state = 3;
                } else if (HuPadDStkRep[0] & 8) {
                    fn_1_4D20(0x11);
                } else if (HuPadDStkRep[0] & 4) {
                    fn_1_4D20(0x12);
                }
                break;
            }
            case 7:
                if (fn_1_A4DC() >= 0) {
                    HuAudFXPlay(2);
                    lbl_1_bss_0->sel = fn_1_A4DC();
                    his = omOvlHisGet(0);
                    omOvlHisChg(0, his->ovl, 3, his->stat);
                } else {
                    state = 0;
                }
                break;
            case 8:
                HuAudFXPlay(3);
                his = omOvlHisGet(0);
                omOvlHisChg(0, his->ovl, 4, his->stat);
                lbl_1_bss_0->sel = 0;
                break;
        }
    }
    fn_1_6B80(&lbl_1_bss_4->unk4, &lbl_1_bss_4->unk8, &lbl_1_bss_4->unkC);
}

void fn_1_45A4(void)
{
    OMOVLHIS *his;

    lbl_1_bss_0->thpState = 7;
    while (lbl_1_bss_0->prcThp != 0) {
        HuPrcVSleep();
    }
    HuARDirFree(0x970000);
    HuDataDirClose(0x970000);
    HuDataDirClose(0x270000);
    mgInstExitF = 0;
    mgPauseExitF = 0;
    mgSubMode = 0;
    GwSystem.mgInstF = 1;
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    _ClearFlag(0x30003);
    _ClearFlag(0x30001);
    memset(lbl_1_bss_4, 0, 0x3C);
}

u32 fn_1_46AC(s32 arg0)
{
    return mgDataTbl[lbl_1_bss_974->entry[arg0].mgNo].nameMes;
}

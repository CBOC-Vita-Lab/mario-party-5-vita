// NOTE: math.h is deliberately not pulled in here: its inline sqrtf emits extra weak rodata
// that the original object does not have. sin/cos are declared by hand instead.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);

#include "REL/safDll.h"

#include "game/data.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "humath.h"

static HUPROCESS *objman;
u8 lbl_1_bss_534[0x40];
static OMOBJ *outview;
static OMOBJ *cameraObj;

void SafMotionObjectSetup(void)
{
    s16 lightId;

    OSReport("******* SAFObjectSetup *********\n");
    objman = omInitObjMan(50, 0x2000);
    CRot.x = -20.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    Center.x = 0.0f;
    Center.y = 0.0f;
    Center.z = 0.0f;
    CZoom = 500.0f;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    outview = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutView);
    cameraObj = omAddObjEx(objman, 0, 0x40, 0, -1, SafMotionCameraUpdate);
    HuPrcChildCreate(SafMotionMain, 100, 0x3000, 0, objman);
    lightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(lightId);
}

void SafMotionMain(void)
{
    s16 modelId;
    float t;

    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA000A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(modelId, 0x40000001);
    WipeCreate(1, 0, 20);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    t = 0.0f;
    while (1) {
        t += 1.0f;
        if (HuPadBtnDown[0] & PAD_BUTTON_START) {
            break;
        }
        HuPrcVSleep();
    }
    WipeCreate(2, 0, 20);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void SafMotionCameraUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;

    float rotZ;
    s8 stickPos;
    {
        CRot.x += HuPadStkY[0] / 20;
        CRot.y += HuPadStkX[0] / 20;
        CZoom += HuPadTrigL[0] / 2;
        CZoom -= HuPadTrigR[0] / 2;
        pos.x = Center.x + (CZoom * (HuSin(CRot.y) * HuCos(CRot.x)));
        pos.y = (Center.y + (CZoom * -HuSin(CRot.x)));
        pos.z = (Center.z + (CZoom * (HuCos(CRot.y) * HuCos(CRot.x))));
        offset.x = Center.x - pos.x;
        offset.y = Center.y - pos.y;
        offset.z = Center.z - pos.z;
        dir.x = (HuSin(CRot.y) * HuSin(CRot.x));
        dir.y = HuCos(CRot.x);
        dir.z = (HuCos(CRot.y) * HuSin(CRot.x));
        rotZ = CRot.z;
        yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
            + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
            + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

        yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
            + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
            + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

        yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
            + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
                + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));

        PSVECCrossProduct(&dir, &offset, &offset);
        PSVECNormalize(&offset, &offset);
        stickPos = (HuPadSubStkX[0] & 0xF8);
        if (stickPos != 0) {
            Center.x += 0.05f * (offset.x * stickPos);
            Center.y += 0.05f * (offset.y * stickPos);
            Center.z += 0.05f * (offset.z * stickPos);
        }
        PSVECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            Center.x += 0.05f * (offset.x * stickPos);
            Center.y += 0.05f * (offset.y * stickPos);
            Center.z += 0.05f * (offset.z * stickPos);
        }
    }
}

// NOTE: math.h is deliberately not pulled in here: its inline sqrtf emits extra weak rodata
// that the original object does not have. sin/cos are declared by hand instead.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);

#include "REL/safDll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif

#include "game/data.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "humath.h"

static void SafWaterFbCopy(s16 layerNo);
static void SafWaterMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

static float waterTransX;
static HUPROCESS *objman;
static ANIMDATA *waterSurfaceAnim;
static ANIMDATA *waterBumpAnim;
static void *waterFbCopyAnim;
static OMOBJ *outview;
static OMOBJ *cameraObj;

void SafObjectSetup(void)
{
    s16 i;
    s16 col;

    OSReport("******* SAFObjectSetup *********\n");
    objman = omInitObjMan(50, 0x2000);
    Hu3DCameraCreate(0xFF);
    for (i = 0; i < 8; i++) {
        CRotM[i].x = -20.0f;
        CRotM[i].y = 0.0f;
        CRotM[i].z = 0.0f;
        CenterM[i].x = 0.0f;
        CenterM[i].y = 0.0f;
        CenterM[i].z = 0.0f;
        CZoomM[i] = 500.0f;
        col = i % 4;
        Hu3DCameraPerspectiveSet(1 << i, 50.0f, 20.0f, 2000.0f, 0.31666666f);
        Hu3DCameraViewportSet(1 << i, col * 152 + 16, 0.0f, 152.0f, 480.0f, 0.0f, 1.0f);
        Hu3DCameraScissorSet(1 << i, col * 152 + 16, 0, 152, 480);
    }
    outview = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    outview->work[0] = 8;
    cameraObj = omAddObjEx(objman, 0, 0x40, 0, -1, SafCameraUpdate);
    HuPrcChildCreate(SafMain, 100, 0x3000, 0, objman);
    Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
}

void SafMain(void)
{
    s16 modelId;
    s16 floorId;

    floorId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0003, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(floorId, 0xF);
    waterFbCopyAnim = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(320, 240, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    waterBumpAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x21000A, HU_MEMNUM_OVL, HEAP_MODEL));
    waterSurfaceAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x21000C, HU_MEMNUM_OVL, HEAP_MODEL));
    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0009, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(modelId, 0xF0);
    Hu3DModelMatHookSet(modelId, SafWaterMatHook);
    Hu3DLayerHookSet(8, SafWaterFbCopy);
    Hu3DModelPosSet(modelId, 0.0f, 50.0f, 0.0f);
    Hu3DModelScaleSet(modelId, 0.2f, 0.2f, 0.2f);
    WipeCreate(1, 0, 20);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    while (1) {
        waterTransX += 0.002f;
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

void SafCameraUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;

    float rotZ;
    s16 i;
    s8 stickPos;
    {
        CRotM[0].x += -HuPadStkY[0] / 20;
        CRotM[0].y += HuPadStkX[0] / 20;
        CZoomM[0] += HuPadTrigL[0] / 2;
        CZoomM[0] -= HuPadTrigR[0] / 2;
        pos.x = CenterM[0].x + (CZoomM[0] * (HuSin(CRotM[0].y) * HuCos(CRotM[0].x)));
        pos.y = (CenterM[0].y + (CZoomM[0] * -HuSin(CRotM[0].x)));
        pos.z = (CenterM[0].z + (CZoomM[0] * (HuCos(CRotM[0].y) * HuCos(CRotM[0].x))));
        offset.x = CenterM[0].x - pos.x;
        offset.y = CenterM[0].y - pos.y;
        offset.z = CenterM[0].z - pos.z;
        dir.x = (HuSin(CRotM[0].y) * HuSin(CRotM[0].x));
        dir.y = HuCos(CRotM[0].x);
        dir.z = (HuCos(CRotM[0].y) * HuSin(CRotM[0].x));
        // ORIGINAL BUG: reads the roll of camera 1 instead of camera 0
        rotZ = CRotM[1].z;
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
            CenterM[0].x += 0.05f * (offset.x * stickPos);
            CenterM[0].y += 0.05f * (offset.y * stickPos);
            CenterM[0].z += 0.05f * (offset.z * stickPos);
        }
        PSVECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[0].x += 0.05f * (offset.x * stickPos);
            CenterM[0].y += 0.05f * (offset.y * stickPos);
            CenterM[0].z += 0.05f * (offset.z * stickPos);
        }
    }
    for (i = 0; i < 4; i++) {
        CRotM[i] = CRotM[0];
        CenterM[i] = CenterM[0];
        CZoomM[i] = CZoomM[0];
        CRotM[i + 4] = CRotM[0];
        CenterM[i + 4] = CenterM[0];
        CZoomM[i + 4] = CZoomM[0];
        CRotM[i].y += i * 90;
        CRotM[i + 4].y += i * 90;
    }
}

static void SafWaterFbCopy(s16 layerNo)
{
    HU3DWATER *waterP = &Hu3DWaterData;

    if (Hu3DCameraBit & 8) {
        GXSetTexCopySrc(0, 0, 640, 480);
        GXSetTexCopyDst(320, 240, GX_TF_RGB565, GX_TRUE);
        GXCopyTex(waterFbCopyAnim, GX_FALSE);
    }
}

static void SafWaterMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    static float indTexMtx[2][3] = { { 0.02f, 0.0f, 0.0f }, { 0.0f, 0.02f, 0.0f } };
    Mtx transMtx;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;
    GXTexObj texObj;
    GXColor color = { 0x40, 0x40, 0x40, 0x18 };
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];
    float vpOfs;

    GXInitTexObj(&texObj, waterFbCopyAnim, 320, 240, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    HuSprTexLoad(waterBumpAnim, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    HuSprTexLoad(waterSurfaceAnim, 0, 3, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(3);
    GXSetNumTevStages(3);
    vpOfs = 0.14375 + (0.2375 * (Hu3DCameraNo - 4));
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, cameraP->fov, PortWsViewAspect(1.3333334f, cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH), 0.5f, -0.5f, vpOfs, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, cameraP->fov, 1.3333334f, 0.5f, -0.5f, vpOfs, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, transMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1);
    PSMTXTrans(transMtx, waterTransX, 0.0f, 0.0f);
    PSMTXScale(scaleMtx, 0.8f, 0.8f, 1.0f);
    PSMTXConcat(scaleMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD2, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP3, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, indTexMtx, -1);
}

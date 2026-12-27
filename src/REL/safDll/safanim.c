#include "REL/safDll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

static void ObjectSetup(void);
static void SafBallMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material);

s32 lbl_1_data_0 = 0x64;
static s16 ballMdlId[32];
u8 lbl_1_bss_40[0x1C4];
static ANIMDATA *waterBumpAnim;
static void *waterFbCopyAnim;
u8 lbl_1_bss_20C[0x300];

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

static void ObjectSetup(void)
{
    SafObjectSetup();
}

// NONMATCHING: the original keeps its model/motion ids in stack slots (frame 0x3F0 with a large
// unused local area) and allocates only 5 callee-saved registers; locals could not be coaxed into that layout.
void SafAnimMain(void)
{
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF camUp;
    HuVecF waterMin;
    HuVecF waterMax;
    GXColor color;
    s16 charMdlId;
    s16 modelId;
    s16 grpId;
    s16 firstBall;
    s16 ballId;
    s16 motId;
    s16 shiftMotId;
    s16 i;
    float t;
    float posY;
    float posZ;

    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0005, HU_MEMNUM_OVL, HEAP_MODEL));
    charMdlId = modelId;
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DReflectModelSet(modelId);
    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0003, HU_MEMNUM_OVL, HEAP_MODEL));
    shiftMotId = modelId;
    Hu3DModelShadowMapSet(modelId);
    Hu3DModelScaleSet(modelId, 5.0f, 5.0f, 5.0f);
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DBGColorSet(32, 0, 0);
    Hu3DShadowCreate(30.0f, 20.0f, 2000.0f);
    camPos.x = 200.0f;
    camPos.y = 1000.0f;
    camPos.z = 200.0f;
    camUp.y = 1.0f;
    camUp.z = camUp.x = 0.0f;
    camTarget.z = camTarget.y = camTarget.x = 0.0f;
    Hu3DShadowPosSet(&camPos, &camUp, &camTarget);
    Hu3DShadowTPLvlSet(0.6f);
    grpId = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(Hu3DReflectModelAnim, 1000, 0));
    HuSprGrpPosSet(grpId, 64.0f, 64.0f);
    HuSprAttrSet(grpId, 0, 4);
    waterFbCopyAnim = HuMemDirectMallocNum(HEAP_MODEL, GXGetTexBufferSize(640, 480, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    waterBumpAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x21000A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DFbCopyLayerSet(2, 0, 0, 640, 480, GX_TF_RGB565, 0, waterFbCopyAnim);
    for (i = 0; i < 32; i++) {
        if (i == 0) {
            firstBall = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0006, HU_MEMNUM_OVL, HEAP_MODEL));
            ballId = firstBall;
        } else {
            ballId = Hu3DModelLink(firstBall);
        }
        ballMdlId[i] = ballId;
        posZ = (s32)(frandmod(400) - 200);
        posY = frandmod(100) + 200;
        Hu3DModelPosSet(ballId, (s32)(frandmod(400) - 200), posY, posZ);
        Hu3DModelScaleSet(ballId, 0.2f, 0.2f, 0.2f);
        Hu3DModelMatHookSet(ballId, SafBallMatHook);
        Hu3DModelLayerSet(ballId, 2);
    }
    modelId = CharModelCreate(0, 2);
    charMdlId = modelId;
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DModelPosSet(modelId, 200.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(modelId, 1);
    motId = CharMotionCreate(0, 0x8C0000);
    CharMotionSet(0, motId);
    shiftMotId = CharMotionCreate(0, 0x8C0001);
    CharEffectLayerSet(1);
    waterMin.x = -1000.0f;
    waterMin.y = 20.0f;
    waterMin.z = -1000.0f;
    waterMax.x = 1000.0f;
    waterMax.y = 20.0f;
    waterMax.z = 1000.0f;
    Hu3DWaterCreate(1, (void *)1, (void *)1, (void *)1, 1, &waterMin, &waterMax);
    color.r = 0x20;
    color.g = 0xFF;
    color.b = 0xFF;
    color.a = 0x80;
    Hu3DWaterTexScaleSet(1.0f, 1.0f, 1.0f);
    Hu3DWaterHiliteSet(0.5f);
    WipeCreate(1, 0, 20);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xBA0008, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraInfoSet(modelId, 1);
    Hu3DCameraMotionStart(modelId, 1);
    camPos.x = 0.0f;
    camPos.y = 100.0f;
    camPos.z = -200.0f;
    camTarget.z = camTarget.y = camTarget.x = 0.0f;
    camUp.z = camUp.x = 0.0f;
    camUp.y = 1.0f;
    t = 0.0f;
    while (1) {
        t += 1.0f;
        Hu3DWaterTexPosSet(0.0f, 0.001 * t, 0.0f);
        if (HuPadBtn[0] & PAD_BUTTON_A) {
            HuSprAttrReset(grpId, 0, 4);
        } else {
            HuSprAttrSet(grpId, 0, 4);
        }
        // no effect in the original either: the B button result is discarded
        HuPadBtnDown[0] & PAD_BUTTON_B;
        if (HuPadBtnDown[0] & PAD_BUTTON_X) {
            Hu3DModelAttrSet(charMdlId, 0x40000002);
            CharMotionShiftSet(0, shiftMotId, 0.0f, 100.0f, 0x40000001);
        }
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

void SafAnimExit(void)
{
    while (1) {
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            WipeCreate(2, 0x84, 60);
            while (WipeCheckEnd() != 0) {
                HuPrcVSleep();
            }
            HuPrcSleep(60);
            WipeCreate(1, 0x84, 60);
            while (WipeCheckEnd() != 0) {
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

void SafAnimCameraUpdate(void)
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

static void SafBallMatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    static float indTexMtx[2][3] = { { 0.5f, 0.0f, 0.0f }, { 0.0f, 0.5f, 0.0f } };
    GXTexObj texObj;
    Mtx transMtx;
    Mtx scaleMtx;
    Mtx texMtx;
    Mtx lightMtx;
    Mtx camInv;
    GXColor color = { 0x20, 0x20, 0x20, 0x18 };
    HU3DCAMERA *cameraP = &Hu3DCamera[Hu3DCameraNo];

    GXInitTexObj(&texObj, waterFbCopyAnim, 640, 480, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    HuSprTexLoad(waterBumpAnim, 0, 1, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetNumTexGens(2);
    GXSetNumTevStages(1);
#ifdef TARGET_PC
    C_MTXLightPerspective(lightMtx, cameraP->fov, PortWsViewAspect(1.2f, cameraP->viewportX, cameraP->viewportY, cameraP->viewportW, cameraP->viewportH), 0.5f, -0.5f, 0.5f, 0.5f); /* the screen copy holds the widened view */
#else
    C_MTXLightPerspective(lightMtx, cameraP->fov, 1.2f, 0.5f, -0.5f, 0.5f, 0.5f);
#endif
    PSMTXInverse(Hu3DCameraMtx, camInv);
    PSMTXConcat(camInv, drawObj->matrix, transMtx);
    PSMTXConcat(lightMtx, Hu3DCameraMtx, texMtx);
    PSMTXConcat(texMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX3x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX1);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_A0, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumIndStages(1);
    PSMTXTrans(transMtx, 0.0f, 0.0f, 0.0f);
    PSMTXScale(scaleMtx, 0.2f, 0.2f, 1.0f);
    PSMTXConcat(scaleMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, indTexMtx, -1);
    Hu3DMatLightSet(drawObj->model, 0, material->hiliteScale);
}

#include "REL/storyresultdll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/init.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/window.h"
#include "humath.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

PORT_GLOBAL void ObjectSetup(void);
static void PResExec(void);
static void PResCreate(void);
static void DebugCamUpdate(OMOBJ *obj);

static OMCAMERAVIEW CameraView1 = { { 0.0f, 250.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 7000.0f };
static OMCAMERAVIEW CameraView2 = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 8400.0f };

// debugCamOnF is never set in this module, so DebugCamUpdate does nothing
static s32 debugCamOnF;
s32 lbl_1_bss_4;
s32 PResGLight;
u8 lbl_1_bss_C[0x14];
SRankWork_t SRankWork;
s16 CapsuleMdlId;
static s16 CharMotId;
u8 lbl_1_bss_34[0x12];
s16 CharMdlId;
s16 PResDiff;
static u8 LanguageNo;
HUPROCESS *objman;
static OMOBJ *outViewObj;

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

PORT_GLOBAL void ObjectSetup(void)
{
    s32 lang;

    OSReport("******* PRES ObjectSetup *********\n");
    objman = omInitObjMan(50, 0x2000);
    omSysPauseEnable(FALSE);
    lang = GwCommon.languageNo;
    LanguageNo = lang;
    if (GwCommon.storyNo != -1 && GWPlayerCoinGet(0) <= 0) {
        omOvlGotoEx(DLL_storymodedll, 1, 0, 0);
        return;
    }
    Hu3DCameraCreate(7);
    Hu3DCameraPerspectiveSet(1, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(6, 5.0f, 100.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(6, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSetMulti(1, &CameraView1);
    omCameraViewSetMulti(6, &CameraView2);
    PResGLight = Hu3DGLightCreate(0.0f, 100.0f, 1000.0f, 0.0f, -0.5f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(PResGLight);
    outViewObj = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    outViewObj->work[0] = 3;
    omAddObjEx(objman, 0, 0x20, 0x20, -1, DebugCamUpdate);
    HuAudSStreamPlay(0x1B);
    Hu3DBGColorSet(0, 0, 0);
    HuWinInit(1);
    HuPrcChildCreate(PResExec, 1000, 0x3000, 0, objman);
}

static void PResExec(void)
{
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
    PResCreate();
    SRankCreate();
    SRankExec();
    if (RenderMode->aa != 0) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }
    if (_CheckFlag(0x1000F) == 0) {
        GwPlayer[0].mgCoinBonus = 0;
    }
    _ClearFlag(0x10000);
    SLSaveStoryExec();
    if (GwCommon.storyNo == 0) {
        omOvlReturnEx(1, 1);
    } else {
        omOvlGotoEx(DLL_storymodedll, 1, 0, 0);
    }
    while (1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: only register numbering differs (charNo/modelId land in r28/r29 instead of r29/r28); logic is identical
static void PResCreate(void)
{
    s16 i;
    s16 rank;
    s16 charNo;
    s16 boardNo;
    s16 modelId;

    charNo = GwPlayerConf[0].charNo;
    if (GwCommon.storyNo == -1) {
        SRankWork.dif = 0;
        SRankWork.totalRank = 4;
        SRankWork.mapNum = 1;
        for (i = 0; i < 5; i++) {
            SRankWork.mapRank[i] = (i > 3) ? 3 : i;
            GwCommon.storyBoardNo[i] = i;
        }
    } else {
        OSReport("%d\n", GwSystem.turnNo);
        if (GwPlayerConf[0].dif == 0) {
            if (GwSystem.turnNo <= 2) {
                rank = 3;
            } else if (GwSystem.turnNo <= 5) {
                rank = 2;
            } else if (GwSystem.turnNo <= 10) {
                rank = 1;
            } else {
                rank = 0;
            }
        } else if (GwPlayerConf[0].dif == 1) {
            if (GwSystem.turnNo <= 3) {
                rank = 3;
            } else if (GwSystem.turnNo <= 6) {
                rank = 2;
            } else if (GwSystem.turnNo <= 12) {
                rank = 1;
            } else {
                rank = 0;
            }
        } else if (GwPlayerConf[0].dif == 2) {
            if (GwSystem.turnNo <= 4) {
                rank = 3;
            } else if (GwSystem.turnNo <= 8) {
                rank = 2;
            } else if (GwSystem.turnNo <= 13) {
                rank = 1;
            } else {
                rank = 0;
            }
        } else if (GwPlayerConf[0].dif == 3) {
            if (GwSystem.turnNo <= 5) {
                rank = 3;
            } else if (GwSystem.turnNo <= 9) {
                rank = 2;
            } else if (GwSystem.turnNo <= 14) {
                rank = 1;
            } else {
                rank = 0;
            }
        }
        PResDiff = rank;
        boardNo = GwCommon.storyBoardNo[GwCommon.storyNo];
        if (GwCommon.charStoryRank[boardNo][charNo] < PResDiff) {
            GwCommon.charStoryRank[boardNo][charNo] = PResDiff;
        }
        GwCommon.storyRank[GwCommon.storyNo] = rank;
        GwCommon.charStoryPlayNum[boardNo][charNo]++;
        if (GwCommon.charStoryPlayNum[boardNo][charNo] > 999) {
            GwCommon.charStoryPlayNum[boardNo][charNo] = 999;
        }
        GwCommon.storyNo++;
        SRankWork.dif = GwPlayerConf[0].dif;
        SRankWork.mapNum = GwCommon.storyNo;
        for (i = 0; i < 5; i++) {
            SRankWork.mapRank[i] = 0;
        }
        i = rank = 0;
        for (; i < GwCommon.storyNo; i++) {
            SRankWork.mapRank[i] = GwCommon.storyRank[i];
            rank += GwCommon.storyRank[i];
            OSReport("Rank %d\n", rank);
        }
        if (rank <= 4) {
            SRankWork.totalRank = 0;
        } else if (rank <= 9) {
            SRankWork.totalRank = 1;
        } else if (rank <= 12) {
            SRankWork.totalRank = 2;
        } else if (rank <= 14) {
            SRankWork.totalRank = 3;
        } else {
            SRankWork.totalRank = 4;
        }
        for (i = 0; i < 7; i++) {
            OSReport("Rank Map%d:%d\n", i, GwCommon.charStoryRank[i][charNo]);
        }
        OSReport("Total Rank %d\n", SRankWork.totalRank);
    }
    modelId = CharModelCreate(charNo, 2);
    CharMdlId = modelId;
    CharMotId = CharMotionCreate(charNo, 0x8C0000);
    CharMotionSet(charNo, CharMotId);
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DModelCameraSet(modelId, 1);
    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xC2000F, HU_MEMNUM_OVL, HEAP_MODEL));
    CapsuleMdlId = modelId;
    Hu3DModelCameraSet(modelId, 4);
    Hu3DModelScaleSet(modelId, 0.6f, 0.6f, 0.2f);
    modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xC20010, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelCameraSet(modelId, 1);
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DReflectMapSet(HuDataSelHeapReadNum(0xC20018, HU_MEMNUM_OVL, HEAP_MODEL));
}

static void DebugCamUpdate(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;

    float rotZ;
    s8 stickPos;
    if (debugCamOnF) {
        CRotM[2].y += 0.1f * HuPadStkX[0];
        CRotM[2].x += 0.1f * HuPadStkY[0];
        CZoomM[2] += HuPadTrigL[0] / 2;
        CZoomM[2] -= HuPadTrigR[0] / 2;
        if (CZoomM[2] < 100.0f) {
            CZoomM[2] = 100.0f;
        }
        pos.x = CenterM[2].x + (CZoomM[2] * (HuSin(CRotM[2].y) * HuCos(CRotM[2].x)));
        pos.y = (CenterM[2].y + (CZoomM[2] * -HuSin(CRotM[2].x)));
        pos.z = (CenterM[2].z + (CZoomM[2] * (HuCos(CRotM[2].y) * HuCos(CRotM[2].x))));
        offset.x = CenterM[2].x - pos.x;
        offset.y = CenterM[2].y - pos.y;
        offset.z = CenterM[2].z - pos.z;
        dir.x = (HuSin(CRotM[2].y) * HuSin(CRotM[2].x));
        dir.y = HuCos(CRotM[2].x);
        dir.z = (HuCos(CRotM[2].y) * HuSin(CRotM[2].x));
        rotZ = CRotM[2].z;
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
            CenterM[2].x += 0.05f * (offset.x * stickPos);
            CenterM[2].y += 0.05f * (offset.y * stickPos);
            CenterM[2].z += 0.05f * (offset.z * stickPos);
        }
        PSVECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[2].x += 0.05f * (offset.x * stickPos);
            CenterM[2].y += 0.05f * (offset.y * stickPos);
            CenterM[2].z += 0.05f * (offset.z * stickPos);
        }
    }
}

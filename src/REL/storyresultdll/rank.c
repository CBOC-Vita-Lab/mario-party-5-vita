// NOTE: math.h is deliberately not pulled in here: its inline sqrtf emits weak rodata that the
// original object does not contain. sin/cos/atan2 are declared by hand instead.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);
double atan2(double y, double x);

#include "REL/storyresultdll.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"

static void RankObjRotExec(void);
static void RankBackDraw(s16 layerNo);

static HuVecF RankPosTbl[6] = {
    { 88.0f, 340.0f, 8400.0f },
    { 188.0f, 205.0f, 8400.0f },
    { 288.0f, 340.0f, 8400.0f },
    { 388.0f, 205.0f, 8400.0f },
    { 488.0f, 340.0f, 8400.0f },
    { 288.0f, 250.0f, 4400.0f },
};

static HU3DPARMANPARAM RankParmanParam = {
    0xA,
    0,
    50.0f,
    10.0f,
    90.0f,
    { 0.0f, -0.05f, 0.0f },
    15.0f,
    0.9f,
    8.0f,
    0.95f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x40, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0x80, 0x80, 0 },
        { 0xFF, 0x40, 0x20, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

static double BackScrollX;
static double BackScrollY;
static s16 RankParmanId;
static ANIMDATA *BackAnim;
static s16 RankEffModelId[4];
static s16 RankModelId[5];
static s16 RankBoardModelId[5];
static s16 RankHelpWin;
static s16 RankStoryWin;
static s16 RankBoardNameGrpId;
static s16 RankBarGrpId;

// NONMATCHING: ~96%, remaining differences are scratch-register choices and two dead `mr r4, r3` copies after Hu3D2Dto3D
void SRankCreate(void)
{
    HuVecF tmp;
    HuVecF pos;
    void *winP;
    s16 i;
    s16 modelId;
    s16 grpId;
    s16 sprId;
    s16 winW;
    s16 boardNo;
    s16 ang;

    BackAnim = HuSprAnimRead(HuDataSelHeapReadNum(0xC20001, HU_MEMNUM_OVL, HEAP_MODEL));
    winW = 0x160;
    RankStoryWin = HuWinCreate(10.0f + (510.0f - winW), 44.0f, winW, 0x5E, 0);
    winP = &winData[RankStoryWin];
    HuWinBGTPLvlSet(RankStoryWin, 0.0f);
    HuWinPriSet(RankStoryWin, 200);
    HuWinMesSpeedSet(RankStoryWin, 0);
    HuWinDrawNoSet(RankStoryWin, 0x40);
    HuWinInsertMesSet(RankStoryWin, GwPlayerConf[0].charNo, 0);
    HuWinInsertMesSet(RankStoryWin, SRankWork.dif + 0xB000C, 1);
    HuWinInsertMesSet(RankStoryWin, SRankWork.totalRank + 0xB0010, 2);
    HuWinMesSet(RankStoryWin, 0xB000B);
    grpId = HuSprGrpCreate(1);
    RankBarGrpId = grpId;
    sprId = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xC20000, HU_MEMNUM_OVL, HEAP_MODEL)), 300, 0);
    HuSprGrpMemberSet(grpId, 0, sprId);
    HuSprGrpDrawNoSet(grpId, 0x40);
    HuSprPosSet(grpId, 0, 288.0f, 90.0f);
    Hu3DLayerHookSet(0, RankBackDraw);
    HuPrcVSleep();
    ToueiDispInit();
    tmp.x = 122.0f;
    tmp.y = 88.0f;
    tmp.z = 8400.0f;
    Hu3D2Dto3D(&tmp, 4, &pos);
    Hu3DModelPosSetV(CapsuleMdlId, &pos);
    Hu3DModelLayerSet(CapsuleMdlId, 1);
    RankHelpWin = HuWinCreate(-10000.0f, 404.0f, 0x230, 0x29, 0);
    HuWinBGTPLvlSet(RankHelpWin, 0.0f);
    HuWinAttrSet(RankHelpWin, 0x800);
    HuWinMesSpeedSet(RankHelpWin, 0);
    HuWinDispOff(RankHelpWin);
    HuWinMesSet(RankHelpWin, 0x2000A);
    grpId = HuSprGrpCreate(5);
    RankBoardNameGrpId = grpId;
    for (i = 0; i < 5; i++) {
        boardNo = GwCommon.storyBoardNo[i];
        if (SRankWork.mapNum > i) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(boardNo + 0xC20011, HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xC2000A, HU_MEMNUM_OVL, HEAP_MODEL));
        }
        RankBoardModelId[i] = modelId;
        Hu3D2Dto3D(&RankPosTbl[i], 4, &pos);
        Hu3DModelPosSetV(modelId, &pos);
        Hu3DModelLayerSet(modelId, 0);
        Hu3DModelCameraSet(modelId, 4);
        Hu3DModelScaleSet(modelId, 0.9f, 0.9f, 0.9f);
        if (SRankWork.mapNum < i) {
            RankModelId[i] = -1;
        } else {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xC2000E - SRankWork.mapRank[i], HU_MEMNUM_OVL, HEAP_MODEL));
            RankModelId[i] = modelId;
            Hu3D2Dto3D(&RankPosTbl[i], 4, &pos);
            Hu3DModelPosSetV(modelId, &pos);
            Hu3DModelLayerSet(modelId, 1);
            Hu3DModelAttrSet(modelId, 0x40000001);
            Hu3DModelCameraSet(modelId, 4);
            Hu3DModelScaleSet(modelId, 1.5f, 1.5f, 1.5f);
            if (SRankWork.mapNum - 1 <= i) {
                Hu3DModelAttrSet(modelId, 1);
            }
        }
        sprId = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(boardNo + 0xC20002, HU_MEMNUM_OVL, HEAP_MODEL)), 100, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprPosSet(grpId, i, RankPosTbl[i].x, 50.0f + RankPosTbl[i].y);
        if (SRankWork.mapNum - 1 <= i) {
            HuSprScaleSet(grpId, i, 0.0f, 0.0f);
        }
    }
    HuSprGrpDrawNoSet(grpId, 0x40);
    modelId = RankBoardModelId[SRankWork.mapNum - 1];
    Hu3D2Dto3D(&RankPosTbl[5], 4, &pos);
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelLayerSet(modelId, 1);
    modelId = RankModelId[SRankWork.mapNum - 1];
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DModelLayerSet(modelId, 2);
    HuSprDrawNoSet(grpId, SRankWork.mapNum - 1, 0);
    for (i = 1; i < 5; i++) {
        if (SRankWork.mapNum > i) {
            modelId = Hu3DModelCreate(HuDataSelHeapReadNum(0xC20009, HU_MEMNUM_OVL, HEAP_MODEL));
            RankEffModelId[i - 1] = modelId;
            tmp = RankPosTbl[i - 1];
            PSVECSubtract(&tmp, &RankPosTbl[i], &tmp);
            ang = 180.0 * (atan2(tmp.x, tmp.y) / M_PI);
            tmp = RankPosTbl[i - 1];
            PSVECAdd(&tmp, &RankPosTbl[i], &tmp);
            PSVECScale(&tmp, &tmp, 0.5f);
            tmp.z = 8510.0f;
            Hu3D2Dto3D(&tmp, 4, &pos);
            Hu3DModelPosSetV(modelId, &pos);
            Hu3DModelLayerSet(modelId, 0);
            Hu3DModelCameraSet(modelId, 4);
            Hu3DModelScaleSet(modelId, 0.8f, 1.1f, 1.0f);
            Hu3DModelRotSet(modelId, 0.0f, 0.0f, ang);
            if (i == SRankWork.mapNum - 1) {
                Hu3DModelAttrSet(modelId, 1);
            }
        }
    }
    RankParmanId = Hu3DParManCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x210005, HU_MEMNUM_OVL, HEAP_MODEL)), 200, &RankParmanParam);
    Hu3DParManAttrSet(RankParmanId, 0x125);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(RankParmanId), 1);
    Hu3DParManRotSet(RankParmanId, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(RankParmanId), 3);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(RankParmanId), 4);
    Hu3D2Dto3D(&RankPosTbl[5], 4, &pos);
    Hu3DModelPosSetV(modelId, &pos);
    Hu3DParManPosSet(RankParmanId, pos.x, pos.y, pos.z);
    HuSprExecLayerCameraSet(0x40, 4, 1);
}

void SRankExec(void)
{
    HuVecF posA;
    HuVecF posB;
    HuVecF posC;
    s16 i;
    s16 modelId;
    s16 mapNo;
    float t;

    WipeCreate(1, 0, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    mapNo = SRankWork.mapNum - 1;
    modelId = RankModelId[mapNo];
    Hu3DModelAttrReset(modelId, 1);
    Hu3DModelCameraSet(modelId, 2);
    HuAudFXPlay(0x57F);
    for (i = 1; i <= 30; i++) {
        t = 1.5 + (7.0 * HuCos(90.0 * (i / 30.0)));
        Hu3DModelScaleSet(modelId, t, t, 1.5f);
        CapsuleGlowTPLvl = HuSin(90.0 * (i / 30.0));
        if (i == 29) {
            Hu3DParManTimeLimitSet(RankParmanId, 5);
            Hu3DParManAttrReset(RankParmanId, 1);
        }
        HuPrcVSleep();
    }
    if (PResDiff == 3) {
        HuAudFXPlay(0x57D);
    } else {
        HuAudFXPlay(0x57E);
    }
    Hu3DModelCameraSet(modelId, 6);
    for (i = 1; i <= 60; i++) {
        CapsuleGlowTPLvl = HuCos(90.0 * (i / 60.0));
        HuPrcVSleep();
    }
    HuPrcSleep(60);
    for (i = 1; i <= 30; i++) {
        t = HuSin(90.0 * (i / 30.0));
        modelId = RankBoardModelId[mapNo];
        Hu3D2Dto3D(&RankPosTbl[5], 4, &posA);
        Hu3D2Dto3D(&RankPosTbl[mapNo], 4, &posB);
        PSVECScale(&posA, &posA, 1.0 - t);
        PSVECScale(&posB, &posB, t);
        PSVECAdd(&posA, &posB, &posC);
        Hu3DModelPosSetV(modelId, &posC);
        modelId = RankModelId[mapNo];
        Hu3DModelPosSetV(modelId, &posC);
        HuPrcVSleep();
    }
    for (i = 1; i <= 30; i++) {
        t = HuSin(90.0 * (i / 30.0));
        HuSprScaleSet(RankBoardNameGrpId, mapNo, t, t);
        HuPrcVSleep();
    }
    HuPrcSleep(10);
    if (SRankWork.mapNum > 1) {
        mapNo = SRankWork.mapNum - 1;
        modelId = RankEffModelId[mapNo - 1];
        Hu3DModelAttrReset(modelId, 1);
        for (i = 1; i < 30; i++) {
            t = 0.5 * (i / 30.0);
            posA = RankPosTbl[mapNo - 1];
            posB = RankPosTbl[mapNo];
            PSVECScale(&posA, &posA, 1.0 - t);
            PSVECScale(&posB, &posB, t);
            PSVECAdd(&posA, &posB, &posA);
            posA.z = 8510.0f;
            Hu3D2Dto3D(&posA, 4, &posC);
            Hu3DModelPosSetV(modelId, &posC);
            HuPrcVSleep();
        }
    }
    HuWinDispOn(RankHelpWin);
    HuPrcChildCreate(RankObjRotExec, 1000, 0x3000, 0, objman);
    while ((HuPadBtnDown[0] & PAD_BUTTON_A) == 0) {
        HuPrcVSleep();
    }
    WipeCreate(2, 0, 60);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

static void RankObjRotExec(void)
{
    float rotStart[5];
    float rot;
    s16 i;
    s16 j;

    while (1) {
        i = frandmod(60) + 120;
        HuPrcSleep(i);
        for (i = 0; i < 5; i++) {
            rotStart[i] = (s32)(frandmod(10) + 10);
        }
        for (j = 1; j <= 20; j++) {
            for (i = 0; i < 5; i++) {
                rot = rotStart[i] + (360.0 * (1.0 - HuCos(90.0 * (j / 20.0))));
                if (RankModelId[i] == -1) {
                    break;
                }
                Hu3DModelRotSet(RankModelId[i], 0.0f, rot, 0.0f);
            }
            HuPrcVSleep();
        }
        for (j = 1; j <= 5; j++) {
            for (i = 0; i < 5; i++) {
                rot = rotStart[i] * (1.0 - HuSin(90.0 * (j / 5.0)));
                if (RankModelId[i] == -1) {
                    break;
                }
                Hu3DModelRotSet(RankModelId[i], 0.0f, rot, 0.0f);
            }
            HuPrcVSleep();
        }
    }
}

static void RankBackDraw(s16 layerNo)
{
    Mtx44 proj;
    Mtx modelview;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };

    if (Hu3DCameraNo == 2) {
        DispZClear();
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(modelview);
        GXLoadPosMtxImm(modelview, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXSetViewport(0, 0, 640, 480, 0, 1);
        GXSetScissor(0, 0, 640, 480);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetCullMode(GX_CULL_NONE);
        HuSprTexLoad(BackAnim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(0, 0);
        GXTexCoord2f32(BackScrollX, BackScrollY);
        GXPosition2u16(640, 0);
        GXTexCoord2f32(5.0 + BackScrollX, BackScrollY);
        GXPosition2u16(640, 480);
        GXTexCoord2f32(5.0 + BackScrollX, 5.0 + BackScrollY);
        GXPosition2u16(0, 480);
        GXTexCoord2f32(BackScrollX, 5.0 + BackScrollY);
        BackScrollX += 0.005;
        if (BackScrollX >= 1.0f) {
            BackScrollX = 0.0;
        }
        BackScrollY += 0.005;
        if (BackScrollY >= 1.0f) {
            BackScrollY = 0.0;
        }
    }
}

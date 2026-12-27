// The original object has no sqrtf local statics, so keep game/math.h's inline sqrtf out of this unit.
#define _MATH_H
#include "REL/partyresultdll/stat.h"

#include "game/audio.h"
#include "game/data.h"
#include "game/main.h"
#include "game/pad.h"
#include "game/wipe.h"
#include "game/hsfex.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "dolphin.h"

#define M_PI 3.141592653589793
double sin(double);
double cos(double);

// TODO(shared header): include/game/sprite.h
void HuSprAnimNoSetPause(HUSPRGRPID grpId, s16 memberNo, s16 animNo);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

static void PResStatRankCreate(void);
static void PResStatRankTeamCreate(void);
static void PResStatDetailCreate(void);
static void StatFingerPosSet(s16 no);
static void StatScorePosSet(s16 no, float x, float y);
static void StatDetailPosSet(float x, float y);
static void StatModelUpdate(void);
static void StatBackDraw(s16 layerNo);
static void StatGraphDraw(HUSPRITE *sprP);
static s32 StatLinePosGet(HuVec2f *p0, HuVec2f *d0, HuVec2f *p1, HuVec2f *d1, HuVec2f *out);
static void StatLineNorm(HuVec2f *src, HuVec2f *dst);
static void StatLineScale(HuVec2f *src, HuVec2f *dst, float scale);
static void StatLineTrans(HuVec2f *a, HuVec2f *b, HuVec2f *dst);

static OMCAMERAVIEW StatView = { { 0.0f, 110.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 6500.0f };

static double BackScrollX;
static double BackScrollY;
static HUSPRITE *GraphSprP[4];
static HUPROCESS *StatModelProc;
static s16 PlayerSel;
static s16 StatGraphMax[3];
static ANIMDATA *GraphAnimP;
static s16 FingerMdlId;
static float DetailGrpIdxOfsX;
static float DetailGrpOfsX;
static float DetailSelIdx;
static float DetailCursorPosX;
static s16 DetailGrpId;
static s16 DetailOverGrpId;
static s16 TeamNameWinId[2];
static ANIMDATA *BackAnimP;
static s16 MessWinId;
static s16 HelpWinId;
static s16 ScoreGrpId[4];
static s16 HeaderGrpId;
static s16 StageMdlId;
static s16 StarMdlId[4];
static s16 CoinMdlId[4];
static s16 ToueiMdlId[4];

// NONMATCHING: 1 insn (CharMotionSet arg: original uses mr, not extsh)
void PResStatCreate(void)
{
    s32 boardRaw;
    s16 boardNo;
    s16 i;
    s16 grpId;
    s16 turnIdx;
    s16 charNo;
    s16 mdlId;
    HUSPRID sprId;
    ANIMDATA *anim;

    boardRaw = GwSystem.boardNo;
    boardNo = boardRaw;
    if (boardNo < 0 || boardNo >= 7) {
        boardNo = 0;
    }
    Hu3DCameraPerspectiveSet(5, 5.0f, 20.0f, 15000.0f, 1.2f);
    omCameraViewSetMulti(5, &StatView);
    HuPrcVSleep();
    for (i = 0; i < 4; i++) {
        charNo = PResCharNo[i];
        mdlId = PResPlayerModelId[i];
        Hu3DModelPosSet(mdlId, i * 150 - 225, 0.0f, 0.0f);
        Hu3DModelRotSet(mdlId, 0.0f, 0.0f, 0.0f);
        CharMotionSet(charNo, PResPlayerMotion[i].motNo);
        Hu3DModelAttrSet(mdlId, 0x40000001);
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelCameraSet(mdlId, 1);
        if (charNo == 8) {
            Hu3DModelScaleSet(mdlId, 0.8f, 0.8f, 0.8f);
        } else if (charNo == 9) {
            Hu3DModelScaleSet(mdlId, 0.8f, 0.8f, 0.8f);
        } else {
            Hu3DModelScaleSet(mdlId, 1.0f, 1.0f, 1.0f);
        }
        Hu3DModelLayerSet(mdlId, 0);
    }
    mdlId = Hu3DModelCreateData(0xB10031);
    StageMdlId = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelCameraSet(mdlId, 1);
    grpId = HuSprGrpCreate(4);
    HeaderGrpId = grpId;
    anim = HuSprAnimDataRead(0xB1002B);
    sprId = HuSprCreate(anim, 0x5F, 0);
    HuSprGrpMemberSet(grpId, 0, sprId);
    HuSprPosSet(grpId, 0, 288.0f, 65.0f);
    anim = HuSprAnimDataRead(boardNo + 0xB10021);
    sprId = HuSprCreate(anim, 0x64, 0);
    HuSprGrpMemberSet(grpId, 1, sprId);
    HuSprPosSet(grpId, 1, 90.0f, 65.0f);
    anim = HuSprAnimDataRead(0xB1002A);
    sprId = HuSprCreate(anim, 0x64, 0);
    HuSprGrpMemberSet(grpId, 2, sprId);
    HuSprPosSet(grpId, 2, 490.0f, 65.0f);
    turnIdx = (GwSystem.turnMax - 10) / 5;
    if (turnIdx < 0 || turnIdx > 8) {
        turnIdx = 0;
    }
    anim = HuSprAnimDataRead(0xB1002C);
    sprId = HuSprCreate(anim, 0x5F, turnIdx);
    HuSprGrpMemberSet(grpId, 3, sprId);
    HuSprPosSet(grpId, 3, 465.0f, 65.0f);
    if (PResTeamF == 0) {
        PResStatRankCreate();
    } else {
        PResStatRankTeamCreate();
    }
    PResStatDetailCreate();
    BackAnimP = HuSprAnimDataRead(boardNo + 0xB1001A);
    HelpWinId = HuWinCreate(-10000.0f, 1000.0f, 560, 42, 0);
    HuWinBGTPLvlSet(HelpWinId, 0.0f);
    HuWinAttrSet(HelpWinId, 0x800);
    HuWinMesSpeedSet(HelpWinId, 0);
    HuWinMesSet(HelpWinId, 0x2000A);
    MessWinId = HuWinExCreateFrame(16.0f, 376.0f, 544, 64, -1, 0);
    HuWinMesSpeedSet(MessWinId, 0);
    HuSprExecLayerCameraSet(0x40, 4, 0);
    Hu3DLayerHookSet(1, StatBackDraw);
    HuPrcVSleep();
    ToueiDispInit(ToueiMdlId);
    StatModelProc = HuPrcChildCreate(StatModelUpdate, 1000, 0x2000, 0, objman);
    Hu3DGLightPosSet(PResLightId, 1000.0f, 1000.0f, 1000.0f, -1.0f, -1.0f, -1.0f);
}

// NONMATCHING: last inner loop compare uses r3 instead of r0
static void PResStatRankCreate(void)
{
    HuVecF pos;
    HuVecF pos3d;
    char str[16];
    s16 order[4];
    s16 charOrder[4];
    s16 rank[4];
    s16 i;
    s16 grpId;
    s16 j;
    s16 mdlId;
    ANIMDATA *anim;
    HUSPRID sprId;

    PResResultOrderGet(order, charOrder, rank);
    for (j = 0; j < 4; j++) {
        mdlId = Hu3DModelCreateData(0xB10030);
        ToueiMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.4f, 0.4f, 0.2f);
        pos.x = 140.0f;
        pos.y = rank[j] * 75 + 150;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
    }
    for (j = 0; j < 4; j++) {
        mdlId = Hu3DModelCreateData(0xB10004);
        StarMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.6f, 0.6f, 0.6f);
        pos.x = 210.0f;
        pos.y = rank[j] * 75 + 150;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
        mdlId = Hu3DModelCreateData(0xB10006);
        CoinMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.45f, 0.45f, 0.45f);
        pos.x = 380.0f;
        pos.y = rank[j] * 75 + 150;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
    }
    for (i = 0; i < 4; i++) {
        grpId = HuSprGrpCreate(13);
        ScoreGrpId[i] = grpId;
        anim = HuSprAnimDataRead(charOrder[i] + 0xB10032);
        sprId = HuSprCreate(anim, 0x64, 0);
        HuSprGrpMemberSet(grpId, 0, sprId);
        HuSprPosSet(grpId, 0, 288.0f, rank[i] * 75 + 150);
        HuSprDrawNoSet(grpId, 0, 0x40);
        anim = HuSprAnimDataRead(0xB1002E);
        sprId = HuSprCreate(anim, 0x5F, 0);
        HuSprGrpMemberSet(grpId, 1, sprId);
        HuSprPosSet(grpId, 1, 70.0f, rank[i] * 75 + 150);
        HuSprAnimNoSetPause(grpId, 1, charOrder[i]);
        if (rank[i] == 0) {
            anim = HuSprAnimDataRead(0xB1002D);
        sprId = HuSprCreate(anim, 0x5A, 0);
        HuSprGrpMemberSet(grpId, 2, sprId);
            HuSprPosSet(grpId, 2, 140.0f, rank[i] * 75 + 105);
        }
        sprintf(str, "%0d   ", PResPlayer[i].stars);
        anim = HuSprAnimDataRead(0xB1002F);
        for (j = 0; j < 4; j++) {
            if (j != 0 && str[j - 1] == ' ') {
                break;
            }
            sprId = HuSprCreate(anim, 0x5F, 0);
            HuSprGrpMemberSet(grpId, j + 3, sprId);
            HuSprPosSet(grpId, j + 3, j * 24 + 250, rank[i] * 75 + 150);
            if (j == 0) {
                HuSprBankSet(grpId, 3, 10);
            } else {
                HuSprBankSet(grpId, j + 3, str[j - 1] & 0xF);
            }
        }
        sprintf(str, "%0d    ", PResPlayer[i].coins);
        for (j = 0; j < 5; j++) {
            if (j != 0 && str[j - 1] == ' ') {
                break;
            }
            sprId = HuSprCreate(anim, 0x5F, 0);
            HuSprGrpMemberSet(grpId, j + 8, sprId);
            HuSprPosSet(grpId, j + 8, j * 24 + 420, rank[i] * 75 + 150);
            if (j == 0) {
                HuSprBankSet(grpId, 8, 10);
            } else {
                HuSprBankSet(grpId, j + 8, str[j - 1] & 0xF);
            }
        }
    }
}

// NONMATCHING: register allocation / loop temporaries
static void PResStatRankTeamCreate(void)
{
    HuVecF pos;
    HuVecF pos3d;
    char str[16];
    s16 tbl[4];
    s16 teamOrder[2];
    HUSPRID sprId;
    s32 ofs;
    s16 team;
    ANIMDATA *anim;
    s16 grpId;
    s16 mdlId;
    s16 i;
    s16 j;

    PResResultTeamOrderGet(teamOrder);
    if (teamOrder[0] == 0) {
        for (j = 0; j < 4; j++) {
            tbl[j] = j;
        }
    } else {
        for (j = 0; j < 2; j++) {
            tbl[j] = j + 2;
        }
        for (j = 0; j < 2; j++) {
            tbl[j + 2] = j;
        }
    }
    for (j = 0; j < 4; j++) {
        mdlId = Hu3DModelCreateData(0xB10030);
        ToueiMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.4f, 0.4f, 0.2f);
        pos.x = 140.0f;
        if (tbl[j] & 1) {
            ofs = 36;
        } else {
            ofs = -36;
        }
        pos.y = (tbl[j] / 2) * 150 + 180 + ofs;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
    }
    for (j = 0; j < 2; j++) {
        mdlId = Hu3DModelCreateData(0xB10004);
        StarMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.6f, 0.6f, 0.6f);
        pos.x = 210.0f;
        pos.y = j * 150 + 210;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
        mdlId = Hu3DModelCreateData(0xB10006);
        CoinMdlId[j] = mdlId;
        Hu3DModelCameraSet(mdlId, 4);
        Hu3DModelScaleSet(mdlId, 0.45f, 0.45f, 0.45f);
        pos.x = 380.0f;
        pos.y = j * 150 + 210;
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(mdlId, &pos3d);
    }
    for (i = 0; i < 2; i++) {
        team = teamOrder[i];
        grpId = HuSprGrpCreate(13);
        ScoreGrpId[i] = grpId;
        anim = HuSprAnimDataRead(team + 0xB10036);
        sprId = HuSprCreate(anim, 0x64, 0);
        HuSprGrpMemberSet(grpId, 0, sprId);
        HuSprPosSet(grpId, 0, 288.0f, i * 150 + 180);
        HuSprDrawNoSet(grpId, 0, 0x40);
        anim = HuSprAnimDataRead(0xB1002E);
        sprId = HuSprCreate(anim, 0x5F, 0);
        HuSprGrpMemberSet(grpId, 1, sprId);
        HuSprPosSet(grpId, 1, 70.0f, i * 150 + 180);
        HuSprAnimNoSetPause(grpId, 1, i);
        if (i == 0) {
            anim = HuSprAnimDataRead(0xB1002D);
        sprId = HuSprCreate(anim, 0x5A, 0);
        HuSprGrpMemberSet(grpId, 2, sprId);
            HuSprPosSet(grpId, 2, 70.0f, 135.0f);
        }
        sprintf(str, "%0d    ", PResPlayer[team * 2].stars + PResPlayer[team * 2 + 1].stars);
        anim = HuSprAnimDataRead(0xB1002F);
        for (j = 0; j < 5; j++) {
            if (j != 0 && str[j - 1] == ' ') {
                break;
            }
            sprId = HuSprCreate(anim, 0x5F, 0);
            HuSprGrpMemberSet(grpId, j + 3, sprId);
            HuSprPosSet(grpId, j + 3, j * 24 + 250, i * 150 + 210);
            if (j == 0) {
                HuSprBankSet(grpId, 3, 10);
            } else {
                HuSprBankSet(grpId, j + 3, str[j - 1] & 0xF);
            }
        }
        sprintf(str, "%0d    ", PResPlayer[team * 2].coins + PResPlayer[team * 2 + 1].coins);
        for (j = 0; j < 5; j++) {
            if (j != 0 && str[j - 1] == ' ') {
                break;
            }
            sprId = HuSprCreate(anim, 0x5F, 0);
            HuSprGrpMemberSet(grpId, j + 8, sprId);
            HuSprPosSet(grpId, j + 8, j * 24 + 420, i * 150 + 210);
            if (j == 0) {
                HuSprBankSet(grpId, 8, 10);
            } else {
                HuSprBankSet(grpId, j + 8, str[j - 1] & 0xF);
            }
        }
    }
    for (j = 0; j < 2; j++) {
        team = teamOrder[j];
        TeamNameWinId[j] = HuWinCreate(360.0f, j * 150 + 190, 236, 42, 0);
        HuWinBGTPLvlSet(TeamNameWinId[j], 0.0f);
        HuWinPriSet(TeamNameWinId[j], 500);
        HuWinAttrSet(TeamNameWinId[j], 0x800);
        HuWinMesSpeedSet(TeamNameWinId[j], 0);
        HuWinSprSet(TeamNameWinId[j], HuSprCreate(HuSprAnimDataRead(team + 0xB10028), 600, 0), 118.0f, 4.0f);
        HuWinMesSet(TeamNameWinId[j], PResTeamNameMesGet(PResCharNo[team * 2], PResCharNo[team * 2 + 1]));
        HuWinCenterPosSet(TeamNameWinId[j], 123.0f, 40.0f);
    }
}

// NONMATCHING: register allocation of locals and expression temporaries
static void PResStatDetailCreate(void)
{
    char str[16];
    s16 step;
    s16 j;
    s16 n;
    s32 grpTmp;
    s16 *histP;
    s16 i;
    ANIMDATA *anim;
    HUSPRID sprId;
    HUSPRITE *sprP;
    s16 grpId;
    s16 val;
    s16 turnNum;
    s16 k;
    s16 sprNo;

    for (i = 0; i < 4; i++) {
        PResPlayer[i].detail[0] = PResPlayer[i].stars;
        PResPlayer[i].detail[1] = PResPlayer[i].coins;
    }
    grpId = HuSprGrpCreate(0x15);
    DetailOverGrpId = grpId;
    anim = HuSprAnimDataRead(0xB10038);
    sprId = HuSprCreate(anim, 0x96, 0);
    HuSprGrpMemberSet(grpId, 0, sprId);
    HuSprPosSet(grpId, 0, 288.0f, 220.0f);
    anim = HuSprAnimDataRead(0xB10039);
    sprId = HuSprCreate(anim, 0x5A, 0);
    HuSprGrpMemberSet(grpId, 1, sprId);
    HuSprPosSet(grpId, 1, 318.0f, 220.0f);
    anim = HuSprAnimDataRead(0xB1003C);
    sprId = HuSprCreate(anim, 0x50, 0);
    HuSprGrpMemberSet(grpId, 2, sprId);
    HuSprPosSet(grpId, 2, 132.0f, 220.0f);
    HuSprColorSet(grpId, 2, 0xFF, 0xF7, 0x7F);
    if (PResTeamF != 0) {
        anim = HuSprAnimDataRead(0xB10042);
    sprId = HuSprCreate(anim, 0x64, 0);
    HuSprGrpMemberSet(grpId, 0x14, sprId);
        HuSprPosSet(grpId, 0x14, 58.0f, 224.0f);
    }
    anim = HuSprAnimDataRead(0xB1003E);
    sprId = HuSprCreate(anim, 0x6E, 0);
    HuSprGrpMemberSet(grpId, 3, sprId);
    HuSprPosSet(grpId, 3, 318.0f, 220.0f);
    anim = HuSprAnimDataRead(0xB1003D);
    sprId = HuSprCreate(anim, 0x6E, 0);
    HuSprGrpMemberSet(grpId, 4, sprId);
    HuSprPosSet(grpId, 4, 318.0f, 220.0f);
    if (PResTeamF != 0) {
        grpTmp = 2;
    } else {
        grpTmp = 4;
    }
    j = grpTmp;
    for (i = 0; i < j; i++) {
        sprId = HuSprFuncCreate(StatGraphDraw, i + 0x69);
        HuSprGrpMemberSet(grpId, i + 5, sprId);
        HuSprPosSet(grpId, i + 5, 318.0f, 220.0f);
        sprP = &HuSprData[sprId];
        GraphSprP[i] = sprP;
        sprP->work[0] = i;
        sprP->work[1] = 0;
    }
    anim = HuSprAnimDataRead(0xB10041);
    if (PResPlayer[0].turnNum <= 20) {
        step = 5;
    } else {
        step = 10;
    }
    turnNum = PResPlayer[0].turnNum + 1;
    for (i = 0; i < turnNum / step + 1; i++) {
        HuSprGrpMemberSet(grpId, i + 9, HuSprCreate(anim, 0x6B, 0));
        HuSprPosSet(grpId, i + 9, 5.0 + (99.0 + 438.0 * ((float)(i * step) / ((float)turnNum - 1.0))), 220.0f);
    }
    StatGraphMax[0] = StatGraphMax[1] = 0;
    for (i = 0; i < 4; i++) {
        turnNum = PResPlayer[i].turnNum + 2;
        PResPlayer[i].starHist[turnNum - 1] = PResPlayer[i].stars;
        PResPlayer[i].coinHist[turnNum - 1] = PResPlayer[i].coins;
    }
    if (PResTeamF != 0) {
        for (j = 0; j < turnNum; j++) {
            for (i = 0; i < 4; i += 2) {
                PResPlayer[i].starHist[j] += PResPlayer[i + 1].starHist[j];
                PResPlayer[i].coinHist[j] += PResPlayer[i + 1].coinHist[j];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        histP = PResPlayer[i].starHist;
        for (j = 0; j < turnNum; j++, histP++) {
            if (StatGraphMax[0] < *histP) {
                StatGraphMax[0] = *histP;
            }
        }
        histP = PResPlayer[i].coinHist;
        for (j = 0; j < turnNum; j++, histP++) {
            if (StatGraphMax[1] < *histP) {
                StatGraphMax[1] = *histP;
            }
        }
    }
    OSReport("Max %d:%d\n", StatGraphMax[0], StatGraphMax[1]);
    GraphAnimP = HuSprAnimDataRead(0xB1003F);
    HuSprGrpDrawNoSet(grpId, 0x40);
    DetailCursorPosX = DetailSelIdx = DetailGrpOfsX = DetailGrpIdxOfsX = 0.0f;
    grpId = HuSprGrpCreate(0xA1);
    DetailGrpId = grpId;
    if (PResTeamF == 0) {
        anim = HuSprAnimDataRead(0xB1003A);
    } else {
        anim = HuSprAnimDataRead(0xB1003B);
    }
    HuSprGrpMemberSet(grpId, 0, HuSprCreate(anim, 0x64, 0));
    HuSprPosSet(grpId, 0, 318.0f, 220.0f);
    anim = HuSprAnimDataRead(0xB1002F);
    sprNo = 1;
    for (i = 0; i < 10; i++) {
        if (PResTeamF == 0) {
            for (j = 0; j < 4; j++) {
                val = PResPlayer[j].detail[i];
                if (val < 0) {
                    val = 0;
                }
                sprintf(str, "%03d   ", val);
                for (k = n = 0; k < 3; k++) {
                    if ((u8)str[k] == ' ') {
                        break;
                    }
                    if ((u8)str[k] != '0' || n != 0 || k == 2) {
                        n++;
                        HuSprGrpMemberSet(grpId, sprNo, HuSprCreate(anim, 0x5F - k, 0));
                        HuSprPosSet(grpId, sprNo, -57.0f + (i * 74 + (k * 20 + 22)), j * 53 + 156);
                        HuSprScaleSet(grpId, sprNo, 0.95f, 1.0f);
                        HuSprBankSet(grpId, sprNo, str[k] & 0xF);
                        HuSprColorSet(grpId, sprNo, 0xFA, 0xDC, 0xA3);
                        HuSprAttrSet(grpId, sprNo, 8);
                        sprNo++;
                    }
                }
            }
        } else {
            for (j = 0; j < 2; j++) {
                val = PResPlayer[j * 2].detail[i] + PResPlayer[j * 2 + 1].detail[i];
                if (val < 0) {
                    val = 0;
                }
                if (val < 1000) {
                    sprintf(str, "%03d   ", val);
                    for (k = n = 0; k < 3; k++) {
                        if ((u8)str[k] == ' ') {
                            break;
                        }
                        if ((u8)str[k] != '0' || n != 0 || k == 2) {
                            n++;
                            HuSprGrpMemberSet(grpId, sprNo, HuSprCreate(anim, 0x5F - k, 0));
                            HuSprPosSet(grpId, sprNo, -57.0f + (i * 74 + (k * 20 + 22)), j * 53 * 2 + 182);
                            HuSprScaleSet(grpId, sprNo, 0.95f, 1.0f);
                            HuSprBankSet(grpId, sprNo, str[k] & 0xF);
                            HuSprColorSet(grpId, sprNo, 0xFA, 0xDC, 0xA3);
                            HuSprAttrSet(grpId, sprNo, 8);
                            sprNo++;
                        }
                    }
                } else {
                    sprintf(str, "%04d    ", val);
                    for (k = n = 0; k < 4; k++) {
                        if ((u8)str[k] == ' ') {
                            break;
                        }
                        if ((u8)str[k] != '0' || n != 0 || k == 2) {
                            n++;
                            HuSprGrpMemberSet(grpId, sprNo, HuSprCreate(anim, 0x5F - k, 0));
                            HuSprPosSet(grpId, sprNo, -57.0f + (i * 74 + (k * 15 + 18)), j * 53 * 2 + 182);
                            HuSprScaleSet(grpId, sprNo, 0.7125f, 1.0f);
                            HuSprBankSet(grpId, sprNo, str[k] & 0xF);
                            HuSprColorSet(grpId, sprNo, 0xFA, 0xDC, 0xA3);
                            HuSprAttrSet(grpId, sprNo, 8);
                            sprNo++;
                        }
                    }
                }
            }
        }
    }
    HuSprGrpDrawNoSet(grpId, 0x40);
    HuSprGrpPosSet(grpId, 149.0f, 0.0f);
#ifdef TARGET_PC
    {
        float x = 0x5F, w = 0x204;
        PortWsScissorX(&x, &w);
        HuSprGrpScissorSet(grpId, x, 0x5B, w, 0x102);
    }
#else
    HuSprGrpScissorSet(grpId, 0x5F, 0x5B, 0x204, 0x102);
#endif
    FingerMdlId = Hu3DModelCreateData(0xB10040);
    Hu3DModelCameraSet(FingerMdlId, 4);
    Hu3DModelAttrSet(FingerMdlId, 1);
    Hu3DModelAttrSet(FingerMdlId, 0x40000001);
}

#define STAT_RAD(deg) (M_PI * (deg) / 180.0)
#ifdef TARGET_PC
#define STAT_OUT(x) ((x) + PortWsPad())   /* 16:9: beyond the wider right edge (the tabs of the waiting page stood in the picture) */
#else
#define STAT_OUT(x) (x)
#endif

// NONMATCHING: register allocation and temporaries
void PResStatMain(void)
{
    s16 mode;
#ifdef TARGET_PC
    s32 mesNo;   /* a team's name is message 0x8xxxx: cut to 16 bits it was another message, and the game crashed on the team graphs */
#else
    s16 mesNo;
#endif
    s16 i;
    s16 comF;
    s16 grpNum;
    s32 grpTmp;
    s16 j;
    float t;

    if (PResTeamF != 0) {
        grpTmp = 2;
    } else {
        grpTmp = 4;
    }
    grpNum = grpTmp;
    for (i = 0; i < 4; i++) {
        StatScorePosSet(i, STAT_OUT(640.0f), 0.0f);
    }
    StatDetailPosSet(STAT_OUT(640.0f), 0.0f);
    WipeCreate(1, 0, 60);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for (j = 1; j < 25; j++) {
        for (i = 0; i < 4; i++) {
            if (j - i >= 0 && !((j - i) > 20.0)) {
                t = (j - i) / 20.0;
                StatScorePosSet(i, STAT_OUT(640.0) * (1.0 - sin(STAT_RAD(90.0f * t))), 0.0f);
            }
        }
        HuWinPosSet(HelpWinId, 8.0f, 406.0 + 100.0 * cos(STAT_RAD(90.0f * t)));
        HuPrcVSleep();
    }
top:
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == 0) {
            break;
        }
    }
    if (i == 4) {
        comF = 1;
    } else {
        comF = 0;
    }
    PResBtnAWait();
    HuAudFXPlay(1);
    for (j = 1; j <= 20; j++) {
        t = j / 20.0;
        for (i = 0; i < 4; i++) {
            StatScorePosSet(i, STAT_OUT(640.0) * (1.0 - cos(STAT_RAD(90.0f * t))), 0.0f);
        }
        HuWinPosSet(HelpWinId, 8.0f, 406.0 + 100.0 * sin(STAT_RAD(90.0f * t)));
        HuPrcVSleep();
    }
    HuWinMesSet(HelpWinId, 0x2001B);
    for (j = 1; j <= 20; j++) {
        t = j / 20.0;
        StatDetailPosSet(STAT_OUT(660.0) * (1.0 - sin(STAT_RAD(90.0f * t))), 0.0f);
        HuWinPosSet(HelpWinId, 8.0f, 340.0 + 150.0 * cos(STAT_RAD(90.0f * t)));
        HuPrcVSleep();
    }
    HuWinHomeClear(MessWinId);
    HuWinExOpen(MessWinId);
detail:
    HuWinMesSet(MessWinId, 655360.0f + DetailSelIdx + DetailGrpIdxOfsX);
    if (comF != 0) {
        HuPrcSleep(30);
    }
    while (!(HuPadBtnDown[0] & PAD_BUTTON_A) && comF == 0) {
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            HuWinExClose(MessWinId);
            for (j = 1; j <= 20; j++) {
                t = j / 20.0;
                StatDetailPosSet(STAT_OUT(660.0) * (1.0 - cos(STAT_RAD(90.0f * t))), 0.0f);
                HuWinPosSet(HelpWinId, 8.0f, 340.0 + 150.0 * sin(STAT_RAD(90.0f * t)));
                HuPrcVSleep();
            }
            HuWinMesSet(HelpWinId, 0x2000A);
            for (j = 1; j <= 20; j++) {
                t = j / 20.0;
                for (i = 0; i < 4; i++) {
                    StatScorePosSet(i, STAT_OUT(640.0) * (1.0 - sin(STAT_RAD(90.0f * t))), 0.0f);
                }
                HuWinPosSet(HelpWinId, 8.0f, 406.0 + 100.0 * cos(STAT_RAD(90.0f * t)));
                HuPrcVSleep();
            }
            goto top;
        }
        if (HuPadDStk[0] & PAD_BUTTON_LEFT) {
            if (DetailSelIdx == 0.0f) {
                if (DetailGrpIdxOfsX > 0.0f) {
                    HuAudFXPlay(0);
                    for (i = 1; i <= 10; i++) {
                        t = i / 10.0;
                        DetailGrpOfsX = 74.0f * -DetailGrpIdxOfsX + 74.0 * sin(STAT_RAD(90.0f * t));
                        StatDetailPosSet(0.0f, 0.0f);
                        HuPrcVSleep();
                    }
                    DetailGrpIdxOfsX -= 1.0f;
                    DetailGrpOfsX = 74.0f * -DetailGrpIdxOfsX;
                    HuWinMesSet(MessWinId, 655360.0f + DetailSelIdx + DetailGrpIdxOfsX);
                }
            } else {
                HuAudFXPlay(0);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0;
                    DetailCursorPosX = 74.0f * DetailSelIdx - 74.0 * sin(STAT_RAD(90.0f * t));
                    StatDetailPosSet(0.0f, 0.0f);
                    HuPrcVSleep();
                }
                DetailSelIdx -= 1.0f;
                DetailCursorPosX = 74.0f * DetailSelIdx;
                HuWinMesSet(MessWinId, 655360.0f + DetailSelIdx + DetailGrpIdxOfsX);
            }
        } else if (HuPadDStk[0] & PAD_BUTTON_RIGHT) {
            if (DetailSelIdx >= 5.0f) {
                if (DetailGrpIdxOfsX <= 3.0f) {
                    HuAudFXPlay(0);
                    for (i = 1; i <= 10; i++) {
                        t = i / 10.0;
                        DetailGrpOfsX = 74.0f * -DetailGrpIdxOfsX - 74.0 * sin(STAT_RAD(90.0f * t));
                        StatDetailPosSet(0.0f, 0.0f);
                        HuPrcVSleep();
                    }
                    DetailGrpIdxOfsX += 1.0f;
                    DetailGrpOfsX = 74.0f * -DetailGrpIdxOfsX;
                    HuWinMesSet(MessWinId, 655360.0f + DetailSelIdx + DetailGrpIdxOfsX);
                }
            } else {
                HuAudFXPlay(0);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0;
                    DetailCursorPosX = 74.0f * DetailSelIdx + 74.0 * sin(STAT_RAD(90.0f * t));
                    StatDetailPosSet(0.0f, 0.0f);
                    HuPrcVSleep();
                }
                DetailSelIdx += 1.0f;
                DetailCursorPosX = 74.0f * DetailSelIdx;
                HuWinMesSet(MessWinId, 655360.0f + DetailSelIdx + DetailGrpIdxOfsX);
            }
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    mode = 0;
    PlayerSel = 0;
    HuWinHomeClear(MessWinId);
    for (i = 0; i < grpNum; i++) {
        GraphSprP[i]->work[1] = mode;
    }
    HuWinMesSet(HelpWinId, 0x2001C);
    HuSprTPLvlSet(DetailOverGrpId, 3, 1.0f);
    HuSprTPLvlSet(DetailOverGrpId, 4, 0.0f);
    Hu3DModelAttrReset(FingerMdlId, 1);
    for (j = 0; j < grpNum; j++) {
        HuSprPriSet(DetailOverGrpId, j + 5, 0x6A);
    }
    HuSprPriSet(DetailOverGrpId, PlayerSel / 2 + 5, 0x69);
    StatFingerPosSet(PlayerSel);
    for (i = 1; i <= 20; i++) {
        t = i / 20.0;
        HuSprGrpTPLvlSet(DetailGrpId, 1.0 - t);
        HuSprTPLvlSet(DetailOverGrpId, 2, 1.0 - t);
        Hu3DModelScaleSet(FingerMdlId, 1.5 * t, 1.5 * t, 1.5 * t);
        HuPrcVSleep();
    }
    if (PResTeamF == 0) {
        mesNo = GwPlayerConf[PlayerSel].charNo;
    } else {
        mesNo = PResTeamNameMesGet(PResCharNo[PlayerSel & 2], PResCharNo[(PlayerSel & 2) + 1]);
    }
    HuWinInsertMesSet(MessWinId, mesNo, 0);
    HuWinMesSet(MessWinId, mode + 0xA000A);
    if (comF != 0) {
        HuPrcSleep(30);
    }
    while (!(HuPadBtnDown[0] & PAD_BUTTON_A) && comF == 0) {
        if (HuPadBtnDown[0] & PAD_BUTTON_B) {
            HuAudFXPlay(3);
            HuWinHomeClear(MessWinId);
            for (i = 1; i <= 20; i++) {
                t = i / 20.0;
                HuSprGrpTPLvlSet(DetailGrpId, t);
                HuSprTPLvlSet(DetailOverGrpId, 2, t);
                t = 1.0 - t;
                Hu3DModelScaleSet(FingerMdlId, 1.5 * t, 1.5 * t, 1.5 * t);
                HuPrcVSleep();
            }
            HuWinMesSet(HelpWinId, 0x2001B);
            goto detail;
        }
        if (HuPadBtnDown[0] & PAD_TRIGGER_R) {
            HuAudFXPlay(0);
            if (mode == 0) {
                HuSprPriSet(DetailOverGrpId, 3, 0x6E);
                HuSprPriSet(DetailOverGrpId, 4, 0x6F);
                HuSprTPLvlSet(DetailOverGrpId, 4, 1.0f);
            } else {
                HuSprPriSet(DetailOverGrpId, 3, 0x6F);
                HuSprPriSet(DetailOverGrpId, 4, 0x6E);
                HuSprTPLvlSet(DetailOverGrpId, 3, 1.0f);
            }
            for (i = 1; i <= 20; i++) {
                t = i / 20.0;
                if (mode == 0) {
                    HuSprTPLvlSet(DetailOverGrpId, 3, 1.0 - t);
                } else {
                    HuSprTPLvlSet(DetailOverGrpId, 4, 1.0 - t);
                }
                for (j = 0; j < grpNum; j++) {
                    HuSprTPLvlSet(DetailOverGrpId, j + 5, 1.0 - t);
                }
                HuPrcVSleep();
            }
            mode ^= 1;
            for (i = 0; i < grpNum; i++) {
                GraphSprP[i]->work[1] = mode;
            }
            if (PResTeamF == 0) {
                mesNo = GwPlayerConf[PlayerSel].charNo;
            } else {
                mesNo = PResTeamNameMesGet(PResCharNo[PlayerSel & 2], PResCharNo[(PlayerSel & 2) + 1]);
            }
            HuWinInsertMesSet(MessWinId, mesNo, 0);
            HuWinMesSet(MessWinId, mode + 0xA000A);
            for (i = 1; i <= 10; i++) {
                t = i / 10.0;
                for (j = 0; j < grpNum; j++) {
                    HuSprTPLvlSet(DetailOverGrpId, j + 5, t);
                }
                HuPrcVSleep();
            }
        }
        if (HuPadDStkRep[0] & PAD_BUTTON_UP) {
            HuAudFXPlay(0);
            PlayerSel--;
            if (PlayerSel < 0) {
                PlayerSel = 3;
            }
            if (PResTeamF == 0) {
                for (j = 0; j < 4; j++) {
                    HuSprPriSet(DetailOverGrpId, j + 5, 0x6A);
                }
                HuSprPriSet(DetailOverGrpId, PlayerSel + 5, 0x69);
                mesNo = GwPlayerConf[PlayerSel].charNo;
            } else {
                HuSprPriSet(DetailOverGrpId, (PlayerSel / 2 ^ 1) + 5, 0x6A);
                HuSprPriSet(DetailOverGrpId, PlayerSel / 2 + 5, 0x69);
                mesNo = PResTeamNameMesGet(PResCharNo[PlayerSel & 2], PResCharNo[(PlayerSel & 2) + 1]);
            }
            StatFingerPosSet(PlayerSel);
            HuWinInsertMesSet(MessWinId, mesNo, 0);
            HuWinMesSet(MessWinId, mode + 0xA000A);
        } else if (HuPadDStkRep[0] & PAD_BUTTON_DOWN) {
            HuAudFXPlay(0);
            PlayerSel++;
            if (PlayerSel >= 4) {
                PlayerSel = 0;
            }
            if (PResTeamF == 0) {
                for (j = 0; j < 4; j++) {
                    HuSprPriSet(DetailOverGrpId, j + 5, 0x6A);
                }
                HuSprPriSet(DetailOverGrpId, PlayerSel + 5, 0x69);
                mesNo = GwPlayerConf[PlayerSel].charNo;
            } else {
                HuSprPriSet(DetailOverGrpId, (PlayerSel / 2 ^ 1) + 5, 0x6A);
                HuSprPriSet(DetailOverGrpId, PlayerSel / 2 + 5, 0x69);
                mesNo = PResTeamNameMesGet(PResCharNo[PlayerSel & 2], PResCharNo[(PlayerSel & 2) + 1]);
            }
            StatFingerPosSet(PlayerSel);
            HuWinInsertMesSet(MessWinId, mesNo, 0);
            HuWinMesSet(MessWinId, mode + 0xA000A);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    WipeCreate(2, 0, 60);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
}

static void StatFingerPosSet(s16 no)
{
    HuVecF pos;
    HuVecF pos3d;

    pos.x = 27.0f;
    pos.y = no * 53 + 118;
    pos.z = 6500.0f;
    Hu3D2Dto3D(&pos, 4, &pos3d);
    Hu3DModelPosSetV(FingerMdlId, &pos3d);
}

static void StatScorePosSet(s16 no, float x, float y)
{
    HuVecF pos;
    HuVecF pos3d;
    s16 order[4];
    s16 charOrder[4];
    s16 rank[4];
    s16 tbl[4];
    s16 i;
    s32 ofs;

    if (PResTeamF == 0) {
        PResResultOrderGet(order, charOrder, rank);
        pos.x = 140.0f + x;
        pos.y = y + (no * 75 + 150);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(ToueiMdlId[order[no]], &pos3d);
        Hu3DModelScaleSet(ToueiMdlId[order[no]], 0.4f, 0.4f, 0.2f);
        pos.x = 210.0f + x;
        pos.y = y + (no * 75 + 150);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(StarMdlId[order[no]], &pos3d);
        pos.x = 380.0f + x;
        pos.y = y + (no * 75 + 150);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(CoinMdlId[order[no]], &pos3d);
        HuSprGrpPosSet(ScoreGrpId[order[no]], x, y);
        return;
    }
    if (no < 2) {
        PResResultTeamOrderGet(order);
        if (order[0] == 0) {
            for (i = 0; i < 4; i++) {
                tbl[i] = i;
            }
        } else {
            for (i = 0; i < 2; i++) {
                tbl[i] = i + 2;
            }
            for (i = 0; i < 2; i++) {
                tbl[i + 2] = i;
            }
        }
        for (i = 0; i < 2; i++) {
            pos.x = 140.0f + x;
            if (tbl[i] & 1) {
                ofs = 36;
            } else {
                ofs = -36;
            }
            pos.y = y + (no * 150 + 180 + ofs);
            pos.z = 6500.0f;
            Hu3D2Dto3D(&pos, 4, &pos3d);
            Hu3DModelPosSetV(ToueiMdlId[tbl[i + no * 2]], &pos3d);
            Hu3DModelScaleSet(ToueiMdlId[tbl[i + no * 2]], 0.4f, 0.4f, 0.2f);
        }
        pos.x = 210.0f + x;
        pos.y = y + (no * 150 + 210);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(StarMdlId[no], &pos3d);
        pos.x = 380.0f + x;
        pos.y = y + (no * 150 + 210);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(CoinMdlId[no], &pos3d);
        HuSprGrpPosSet(ScoreGrpId[no], x, y);
        HuWinPosSet(TeamNameWinId[no], 360.0f + x, y + (no * 150 + 190));
    }
}

static void StatDetailPosSet(float x, float y)
{
    HuVecF pos;
    HuVecF pos3d;
    float scX;
    float scY;
    float scW;
    float scH;
    s16 i;

    for (i = 0; i < 4; i++) {
        pos.x = 52.0f + x;
        pos.y = y + (i * 53 + 143);
        pos.z = 6500.0f;
        Hu3D2Dto3D(&pos, 4, &pos3d);
        Hu3DModelPosSetV(ToueiMdlId[i], &pos3d);
        Hu3DModelScaleSet(ToueiMdlId[i], 0.3f, 0.3f, 0.3f);
    }
    HuSprGrpPosSet(DetailOverGrpId, x, y);
    HuSprPosSet(DetailOverGrpId, 2, 134.0f + DetailCursorPosX, 220.0f);
    HuSprGrpPosSet(DetailGrpId, 149.0f + x + DetailGrpOfsX, y);
    scX = 95.33333333333334 + x;
    scY = 91.0f + y;
    scW = 515.55554f;
    scH = 258.0f;
    if (scX < 0.0f) {
        scW += scX;
        scX = 0.0f;
    } else if (scX > 640.0f) {
        HuSprGrpPosSet(DetailGrpId, 1500.0f, 0.0f);
        return;
    }
    if (scX + scW > 640.0f) {
        scW = 640.0f - scX;
    }
    if (scY < 0.0f) {
        scH += scY;
        scY = 0.0f;
    } else if (scY > 480.0f) {
        return;
    }
    if (scY + scH > 480.0f) {
        scH = 480.0f - scY;
    }
    if (scW <= 0.0f || scH <= 0.0f) {
        HuSprGrpPosSet(DetailGrpId, 1500.0f, 0.0f);
        return;
    }
#ifdef TARGET_PC
    PortWsScissorX(&scX, &scW);
#endif
    HuSprGrpScissorSet(DetailGrpId, scX, scY, scW, scH);
}

static void StatModelUpdate(void)
{
    float coinRot = 0.0f;
    float starRot = 0.0f;
    s16 i;
    s16 num;
    s32 tmp;

    while (1) {
        if (PResTeamF != 0) {
            tmp = 2;
        } else {
            tmp = 4;
        }
        num = tmp;
        for (i = 0; i < num; i++) {
            Hu3DModelRotSet(StarMdlId[i], 0.0f, starRot, 0.0f);
            Hu3DModelRotSet(CoinMdlId[i], 0.0f, coinRot, 0.0f);
        }
        coinRot += 1.0f;
        if (coinRot > 360.0f) {
            coinRot -= 360.0f;
        }
        starRot += 1.2;
        if (starRot > 360.0f) {
            starRot -= 360.0f;
        }
        Hu3DGLightPosSet(PResLightId, 0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f);
        HuPrcVSleep();
    }
}

static void StatBackDraw(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };

    if (Hu3DCameraNo == 1) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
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
        HuSprTexLoad(BackAnimP, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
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
        GXPosition2s16(0, 0);
        GXTexCoord2f32(BackScrollX, BackScrollY);
        GXPosition2s16(640, 0);
        GXTexCoord2f32(5.0 + BackScrollX, BackScrollY);
        GXPosition2s16(640, 480);
        GXTexCoord2f32(5.0 + BackScrollX, 5.0 + BackScrollY);
        GXPosition2s16(0, 480);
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

static GXColor lbl_1_data_257[6] = {
    { 0xDA, 0x32, 0x80, 0xFF },
    { 0x1E, 0xD7, 0x4B, 0xFF },
    { 0xF5, 0x91, 0x0F, 0xFF },
    { 0x0C, 0xC1, 0xF2, 0xFF },
    { 0xFF, 0x0C, 0x0C, 0xFF },
    { 0x0C, 0x0C, 0xFF, 0xFF },
};

// NONMATCHING: minor register differences
static void StatGraphDraw(HUSPRITE *sprP)
{
    Mtx mtx;
    HuVec2f p[4];
    HuVec2f o[3];
    HuVec2f d[3];
    HuVec2f n[3];
    HuVec2f q[4];
    GXColor tevColor;
    float alpha;
    s16 plNo;
    s16 kind;
    s16 turnNum;
    s16 i;
    s16 *histP;

    plNo = sprP->work[0];
    kind = sprP->work[1];
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    tevColor.r = tevColor.g = tevColor.b = tevColor.a = 0xFF;
    GXSetChanAmbColor(GX_COLOR0A0, tevColor);
    GXSetChanMatColor(GX_COLOR0A0, tevColor);
    if (PResTeamF == 0) {
        if (PlayerSel == plNo) {
            alpha = (GlobalCounter & 7) < 6 ? 1 : 0;
        } else {
            alpha = 1.0f;
        }
        tevColor.r = lbl_1_data_257[plNo].r;
        tevColor.g = lbl_1_data_257[plNo].g;
        tevColor.b = lbl_1_data_257[plNo].b;
    } else {
        if (PlayerSel / 2 == plNo) {
            alpha = (GlobalCounter & 7) < 6 ? 1 : 0;
        } else {
            alpha = 1.0f;
        }
        tevColor.r = lbl_1_data_257[plNo + 4].r;
        tevColor.g = lbl_1_data_257[plNo + 4].g;
        tevColor.b = lbl_1_data_257[plNo + 4].b;
    }
    tevColor.a = alpha * sprP->a;
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColor(GX_TEVREG0, tevColor);
    GXSetNumTevStages(1);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    if (sprP->attr & 0x80) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    } else if (sprP->attr & 0x100) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    }
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetZCompLoc(GX_FALSE);
    PSMTXScale(mtx, sprP->scale.x, sprP->scale.y, 1.0f);
    mtxTransCat(mtx, sprP->pos.x - 219.0, 126.0 + sprP->pos.y, 0.0f);
    PSMTXConcat(*sprP->groupMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    HuSprTexLoad(GraphAnimP, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    if (PResTeamF == 0) {
        histP = (s16 *)((u8 *)PResPlayer[plNo].starHist + kind * 0x68);
        turnNum = PResPlayer[plNo].turnNum + 2;
    } else {
        histP = (s16 *)((u8 *)PResPlayer[plNo * 2].starHist + kind * 0x68);
        turnNum = PResPlayer[plNo * 2].turnNum + 2;
    }
    for (i = 0; i < turnNum - 1; i++, histP++) {
        p[1].x = 5.0 + 438.0 * ((float)i / ((float)turnNum - 1.0));
        p[1].y = 252.0 * -(histP[0] / (3.0f + 1.1f * StatGraphMax[kind])) - 5.0;
        if (i != 0) {
            p[0].x = 5.0 + 438.0 * ((float)(i - 1) / ((float)turnNum - 1.0));
            p[0].y = 252.0 * -(histP[-1] / (3.0f + 1.1f * StatGraphMax[kind])) - 5.0;
        } else {
            p[0].x = p[1].x - 2.0f;
            p[0].y = p[1].y;
        }
        if (i + 1 < turnNum) {
            p[2].x = 5.0 + 438.0 * ((float)(i + 1) / ((float)turnNum - 1.0));
            p[2].y = 252.0 * -(histP[1] / (3.0f + 1.1f * StatGraphMax[kind])) - 5.0;
        } else {
            p[2].x = 2.0f + p[1].x;
            p[2].y = p[1].y;
        }
        if (i + 2 < turnNum) {
            p[3].x = 5.0 + 438.0 * ((float)(i + 2) / ((float)turnNum - 1.0));
            p[3].y = 252.0 * -(histP[2] / (3.0f + 1.1f * StatGraphMax[kind])) - 5.0;
        } else {
            p[3].x = 2.0f + p[2].x;
            p[3].y = p[2].y;
        }
        d[0].x = p[1].x - p[0].x;
        d[0].y = p[1].y - p[0].y;
        n[0].x = -d[0].y;
        n[0].y = d[0].x;
        d[1].x = p[2].x - p[1].x;
        d[1].y = p[2].y - p[1].y;
        n[1].x = -d[1].y;
        n[1].y = d[1].x;
        d[2].x = p[3].x - p[2].x;
        d[2].y = p[3].y - p[2].y;
        n[2].x = -d[2].y;
        n[2].y = d[2].x;
        StatLineNorm(&n[0], &n[0]);
        StatLineScale(&n[0], &n[0], 2.0f);
        StatLineTrans(&p[0], &n[0], &o[0]);
        StatLineNorm(&n[1], &n[1]);
        StatLineScale(&n[1], &n[1], 2.0f);
        StatLineTrans(&p[1], &n[1], &o[1]);
        StatLineNorm(&n[2], &n[2]);
        StatLineScale(&n[2], &n[2], 2.0f);
        StatLineTrans(&p[2], &n[2], &o[2]);
        if (StatLinePosGet(&o[0], &d[0], &o[1], &d[1], &q[0]) == 0) {
            q[0] = o[1];
        }
        if (StatLinePosGet(&o[1], &d[1], &o[2], &d[2], &q[1]) == 0) {
            q[1] = o[2];
        }
        StatLineScale(&n[0], &n[0], -1.0f);
        StatLineTrans(&p[0], &n[0], &o[0]);
        StatLineScale(&n[1], &n[1], -1.0f);
        StatLineTrans(&p[1], &n[1], &o[1]);
        StatLineScale(&n[2], &n[2], -1.0f);
        StatLineTrans(&p[2], &n[2], &o[2]);
        if (StatLinePosGet(&o[0], &d[0], &o[1], &d[1], &q[3]) == 0) {
            q[3] = o[1];
        }
        if (StatLinePosGet(&o[1], &d[1], &o[2], &d[2], &q[2]) == 0) {
            q[2] = o[2];
        }
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(q[0].x, q[0].y, 0.0f);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(q[1].x, q[1].y, 0.0f);
        GXTexCoord2f32(1.0f, 0.0f);
        GXPosition3f32(q[2].x, q[2].y, 0.0f);
        GXTexCoord2f32(1.0f, 1.0f);
        GXPosition3f32(q[3].x, q[3].y, 0.0f);
        GXTexCoord2f32(0.0f, 1.0f);
    }
}

static s32 StatLinePosGet(HuVec2f *p0, HuVec2f *d0, HuVec2f *p1, HuVec2f *d1, HuVec2f *out)
{
    s32 unused = 1;
    float t;
    float s;
    float det;
    float absDet;

    t = d0->x * (p1->y - p0->y) - d0->y * (p1->x - p0->x);
    det = d1->x * d0->y - d1->y * d0->x;
    if (det < 0.0f) {
        absDet = -det;
    } else {
        absDet = det;
    }
    if (absDet > 0.001f) {
        t = t / (d1->x * d0->y - d1->y * d0->x);
    } else {
        return 0;
    }
    if (0.0 != d0->x) {
        s = ((p1->x + t * d1->x) - p0->x) / d0->x;
    } else {
        s = ((p1->y + t * d1->y) - p0->y) / d0->y;
    }
    out->x = p0->x + s * d0->x;
    out->y = p0->y + s * d0->y;
    return 1;
}

static inline float StatSqrtf(float x)
{
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

static void StatLineNorm(HuVec2f *src, HuVec2f *dst)
{
    float len;
    float sq;

    sq = src->x * src->x + src->y * src->y;
    len = StatSqrtf(sq);
    dst->x = src->x / len;
    dst->y = src->y / len;
}

static void StatLineScale(HuVec2f *src, HuVec2f *dst, float scale)
{
    dst->x = src->x * scale;
    dst->y = src->y * scale;
}

static void StatLineTrans(HuVec2f *a, HuVec2f *b, HuVec2f *dst)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
}

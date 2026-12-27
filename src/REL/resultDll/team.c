#define RESULT_NO_HU3D2DTO3D_PROTO
#define _MATH_H
#include "REL/resultDll.h"
#include "game/board/player.h"
#include "game/mgdata.h"
#include "game/frand.h"
#include "game/sprite.h"
#include "game/hsfex.h"
double sin(double);
double cos(double);
#define M_PI 3.14159265358979323846

// The original calls these without a prototype (float args are passed as doubles); the real
// signatures are in game/esprite.h.
#ifndef TARGET_PC // TARGET_PC: the real prototypes come from game/esprite.h (floats must be passed as floats)
int espGrpIDGet();
int espTPLvlSet(); // KR-FLOAT: espTPLvlSet (real: void espTPLvlSet(s16 espId, float tpLvl))
int espPosSet(); // KR-FLOAT: espPosSet (real: void espPosSet(s16 espId, float posX, float posY))
#endif

void Result_TeamCoinMdlMain(void);
void Result_TeamCreate(void);
void Result_TeamCoinCount(void);
void Result_TeamUpdateRank(void);
void Result_TeamSetTPLvl(s16 team, float scale);
void Result_TeamUpdateOrder(void);
u32 Result_TeamNameMessGet(s16 charA, s16 charB);

StageModel Result_TeamModel[] = {
    { RESULT_DATA(0x16), 0x40000001, 0, -1, -1, 1, 2, { 240, 210, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x16), 0x40000001, 2, 0, -1, 1, 2, { 240, 360, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x17), 0x40000001, 0, -1, -1, 1, 2, { 410, 210, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 2, -1, 1, 2, { 410, 360, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x18), 0x40000001, 0, -1, -1, 0, 2, { 288, 240, 2500 }, { 0, 0, 0 }, { 1, 1, 1 } },
    { RESULT_DATA(0x1F), 0x40000001, 0, -1, -1, 0, 1, { 300, 800, 1600 }, { 0, 0, 0 }, { 1, 2, 2 } },
    { -1, 0, 0, -1, -1, -1, 0, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1 } },
};

StageSprite Result_TeamSprite[] = {
    { RESULT_DATA(6), 0, 10, 288, 70, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xA), 0, 20, 288, 180, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xB), 0, 20, 288, 330, { 255, 255, 255, 255 } },
    { 0, 0, 0, 0, 0, { 0, 0, 0, 0 } },
};

static s32 MgTypeBackFileTbl[9] = {
    RESULT_DATA(0x18), RESULT_DATA(0x1B), RESULT_DATA(0x19), RESULT_DATA(0x18), RESULT_DATA(0x1C),
    RESULT_DATA(0x1C), RESULT_DATA(0x1A), RESULT_DATA(0x18), RESULT_DATA(0x18),
};
static s16 RankPosTbl[4] = { 60, 180, 60, 330 };
static s16 BonusPosTbl[4] = { 160, 180, 160, 330 };
static s16 ScorePosTbl[8] = { 330, 210, 330, 360, 500, 210, 500, 360 };
static s16 CrownPosTbl[4] = { 268, 160, 268, 310 };
static Vec ToueiPosTbl[4] = {
    { 120, 145, 1600 },
    { 120, 215, 1600 },
    { 120, 295, 1600 },
    { 120, 365, 1600 },
};
static Vec ToueiCharPosTbl[4] = {
    { 240, 250, 1700 },
    { 240, 400, 1700 },
    { 320, 250, 1700 },
    { 320, 400, 1700 },
};
static s16 TeamBoxPosTbl[4] = { 420, 150, 420, 300 };
static Vec ToueiCharScaleTbl[13] = {
    { 0.7f, 0.7f, 0.7f },
    { 0.7f, 0.7f, 0.7f },
    { 0.7f, 0.7f, 0.7f },
    { 0.7f, 0.7f, 0.7f },
    { 0.6f, 0.6f, 0.6f },
    { 0.7f, 0.7f, 0.7f },
    { 0.7f, 0.7f, 0.7f },
    { 0.7f, 0.7f, 0.7f },
    { 0.5f, 0.5f, 0.5f },
    { 0.6f, 0.6f, 0.6f },
    { 0.6f, 0.6f, 0.6f },
    { 0.6f, 0.6f, 0.6f },
    { 0.6f, 0.6f, 0.6f },
};
static Vec ScoreSprPosTbl[4] = {
    { -52, 0, 0 },
    { -26, 0, 0 },
    { 0, 0, 0 },
    { 26, 0, 0 },
};
static Vec BonusSprPosTbl[4] = {
    { 12, -25, 0 },
    { 28, -25, 0 },
    { 44, -25, 0 },
    { 60, -25, 0 },
};
static s32 TeamFrameFileTbl[2] = { RESULT_DATA(0xA), RESULT_DATA(0xB) };

static s32 TeamFastF;
static s16 TeamCharNo[2][2]; // [team][member]
#define TEAM_CHAR_PAIR(team) (TeamCharNo[team])
Vec lbl_1_bss_1FA4[2];
static Vec TeamNamePos[2];
float lbl_1_bss_1FD4[2];
static s32 TeamNameWinId[2];
static s16 TeamGrpNo[4];
static s16 TeamPlayerNo[4];
static s16 TeamOrigCharNo[4];
static s16 TeamOrder[2];
static s16 TeamReqSort;
static s16 TeamPlayerIdx[2];
static s16 TeamCoinNum[2];
static s16 TeamStarNum[2];
static s16 TeamCoinAddNum[2];
static s16 ToueiCharNo[4];
static float StarRotSpeed[2];
static float CoinRotSpeed[2];
u8 lbl_1_bss_202C[16];
static s16 TeamBoxSprGrpId;
static s16 CrownSprGrpId;
static s16 BonusSprId[2][5];
static s16 BonusSprGrpId[2];
static s16 ScoreSprId[4][4];
static s16 ScoreSprGrpId[4];
static s16 RankSprGrpId;
static ANIMDATA *TeamBoxAnimP[2];
static ANIMDATA *CrownAnimP;
static ANIMDATA *RankAnimP;

void Result_TeamMain(void)
{
    HUPROCESS *proc;
    s16 winId;
    s16 i;
    s16 comNum;
    s32 done;

    done = 0;
    proc = HuPrcCurrentGet();
    Result_Debug();
    for (i = comNum = 0; i < 4; i++) {
        if (GwPlayerConf[i].type != 0) {
            comNum++;
        }
    }
    if (comNum == 4) {
        TeamFastF = 1;
    } else {
        TeamFastF = 0;
    }
    for (i = 0; i < 2; i++) {
        StarRotSpeed[i] = 1.0f;
        CoinRotSpeed[i] = 1.0f;
    }
    Result_TeamCreate();
    HuPrcChildCreate(Result_TeamCoinMdlMain, 100, 0x2000, 0, proc);
    WipeCreate(1, 0, 20);
    HuAudSStreamPlay(49);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    HuDataDirClose(DATA_result);
    Result_BgReadEndF = 0;
    HuPrcChildCreate(Result_BgRead, 100, 0x3000, 0, proc);
    HuPrcSleep(10);
    if (Result_FastF == 0) {
        HuPrcSleep(20);
    }
    Result_TeamCoinCount();
    Result_TeamUpdateRank();
    Result_AddBonusCoin();
    winId = HuWinCreate(-10000.0f, 400.0f, 320, 40, 0);
    HuWinMesSpeedSet(winId, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinPriSet(winId, 5);
    HuWinAttrSet(winId, 0x800);
    if (TeamFastF == 0) {
        HuWinMesSet(winId, 0x2000D);
    }
    HuPrcSleep(4);
    while (1) {
        if (TeamFastF != 0) {
            done = 1;
        } else {
            for (i = 0; i < 4; i++) {
                if (HuPadStatGet(i) == 0 && (HuPadBtnDown[i] & PAD_BUTTON_A) != 0) {
                    done = 1;
                    break;
                }
            }
        }
        if (done != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuWinKill(winId);
    WipeCreate(2, 0, 60);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    Result_BoardSave();
    ToueiDispClose();
    omSysPauseEnable(1);
    HuDataDirClose(DATA_result);
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void Result_TeamCoinMdlMain(void)
{
    float starRot[2];
    float coinRot[2];
    float tz, ty, tx; // original's dead Vec temp (as scalars it matches the stack layout)
    s16 i;

    tz = 0.0f;
    ty = 0.0f;
    tx = 0.0f;
    for (i = 0; i < 2; i++) {
        starRot[i] = 0.0f;
        coinRot[i] = 0.0f;
    }
    while (1) {
        if (TeamFastF != 0) {
            Result_FastF = 1;
        } else {
            for (i = 0; i < 4; i++) {
                if (HuPadStatGet(i) == 0) {
                    if ((HuPadBtn[i] & PAD_BUTTON_A) != 0) {
                        Result_FastF = 1;
                    } else {
                        Result_FastF = 0;
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            starRot[i] += 1.2f * StarRotSpeed[i];
            if (starRot[i] >= 360.0f) {
                starRot[i] -= 360.0f;
            }
            coinRot[i] += CoinRotSpeed[i];
            if (coinRot[i] >= 360.0f) {
                coinRot[i] -= 360.0f;
            }
        }
        Hu3DModelRotSet(StageMdlId[0], 0.0f, starRot[0], 0.0f);
        Hu3DModelRotSet(StageMdlId[1], 0.0f, starRot[1], 0.0f);
        Hu3DModelRotSet(StageMdlId[2], 0.0f, coinRot[0], 0.0f);
        Hu3DModelRotSet(StageMdlId[3], 0.0f, coinRot[1], 0.0f);
        HuPrcVSleep();
    }
}

void Result_TeamCreate(void)
{
    Vec pos;
    s16 winRank[2];
    s16 teamCnt[2];
    ANIMDATA *scoreAnim;
    ANIMDATA *numAnim;
    ANIMDATA *bonusAnim;
    s16 i;
    s16 j;
    s16 team0;
    s16 team1;
    s32 coin;
    s16 charNo;

    TeamCoinAddNum[0] = TeamCoinAddNum[1] = 0;
    TeamCoinNum[0] = TeamCoinNum[1] = 0;
    TeamPlayerIdx[0] = 0;
    TeamPlayerIdx[1] = 2;
    for (i = teamCnt[0] = teamCnt[1] = 0; i < 4; i++) {
        TeamGrpNo[i] = GwPlayer[i].grp;
        if (teamCnt[TeamGrpNo[i]] == 0) {
            TeamCoinAddNum[TeamGrpNo[i]] += MBPlayerCoinGet(i);
            j = MBPlayerCoinGet(i);
            TeamCoinNum[TeamGrpNo[i]] += MBPlayerStarGet(i);
            teamCnt[TeamGrpNo[i]]++;
        }
        TeamPlayerNo[TeamPlayerIdx[TeamGrpNo[i]]] = i;
        TeamOrigCharNo[TeamPlayerIdx[TeamGrpNo[i]]++] = GwPlayerConf[i].charNo;
    }
    for (i = 0; i < 4; i++) {
        coin = MBPlayerCoinGet(i);
        OSReport("PlayerNo=%d  CharNo=%d  teamNo=%d  Star=%d  Coin=%d \n", i, GwPlayerConf[i].charNo, GwPlayer[i].grp, MBPlayerStarGet(i), coin);
    }
    TeamOrder[0] = 0;
    TeamOrder[1] = 1;
    winRank[0] = 0;
    winRank[1] = 1;
    if (TeamCoinNum[0] > TeamCoinNum[1]) {
        TeamReqSort = 0;
    } else if (TeamCoinNum[0] == TeamCoinNum[1]) {
        if (TeamCoinAddNum[0] > TeamCoinAddNum[1]) {
            TeamReqSort = 0;
        } else if (TeamCoinAddNum[0] == TeamCoinAddNum[1]) {
            winRank[0] = winRank[1] = 0;
            TeamReqSort = 0;
        } else {
            TeamOrder[0] = 1;
            TeamOrder[1] = 0;
            TeamReqSort = 1;
        }
    } else {
        TeamOrder[0] = 1;
        TeamOrder[1] = 0;
        TeamReqSort = 1;
    }
    if (TeamReqSort == 1) {
        Result_TeamSprite[1].datanum = TeamFrameFileTbl[1];
        Result_TeamSprite[2].datanum = TeamFrameFileTbl[0];
    }
    Result_TeamModel[4].datanum = MgTypeBackFileTbl[mgDataTbl[GwSystem.mgNo].type];
    StageSpriteCreate(Result_TeamSprite);
    StageModelCreate(Result_TeamModel);
    Hu3DMotionSpeedSet(StageMdlId[4], 0.5f);
    scoreAnim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(1), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        ScoreSprGrpId[i] = HuSprGrpCreate(4);
        for (j = 0; j < 4; j++) {
            ScoreSprId[i][j] = HuSprCreate(scoreAnim, 0, 0);
            HuSprGrpMemberSet(ScoreSprGrpId[i], j, ScoreSprId[i][j]);
            HuSprPosSet(ScoreSprGrpId[i], j, ScoreSprPosTbl[j].x, ScoreSprPosTbl[j].y);
        }
        HuSprGrpPosSet(ScoreSprGrpId[i], ScorePosTbl[i * 2], ScorePosTbl[i * 2 + 1]);
    }
    numAnim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(3), HU_MEMNUM_OVL, HEAP_MODEL));
    bonusAnim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(8), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 2; i++) {
        BonusSprGrpId[i] = HuSprGrpCreate(5);
        BonusSprId[i][0] = HuSprCreate(bonusAnim, 10, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 0, BonusSprId[i][0]);
        HuSprPosSet(BonusSprGrpId[i], 0, 36.0f, -22.0f);
        for (j = 1; j < 5; j++) {
            BonusSprId[i][j] = HuSprCreate(numAnim, 0, 0);
            HuSprGrpMemberSet(BonusSprGrpId[i], j, BonusSprId[i][j]);
            HuSprPosSet(BonusSprGrpId[i], j, BonusSprPosTbl[j - 1].x, BonusSprPosTbl[j - 1].y);
        }
        HuSprBankSet(BonusSprGrpId[i], 1, 10);
        HuSprGrpPosSet(BonusSprGrpId[i], BonusPosTbl[i * 2], BonusPosTbl[i * 2 + 1]);
        HuSprGrpScaleSet(BonusSprGrpId[i], 0.0f, 0.0f);
    }
    CrownAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(9), HU_MEMNUM_OVL, HEAP_MODEL));
    CrownSprGrpId = HuSprGrpCreate(2);
    for (i = 0; i < 2; i++) {
        HuSprGrpMemberSet(CrownSprGrpId, i, HuSprCreate(CrownAnimP, i, 0));
        HuSprScaleSet(CrownSprGrpId, i, 0.0f, 0.0f);
        HuSprPosSet(CrownSprGrpId, i, CrownPosTbl[i * 2], CrownPosTbl[i * 2 + 1]);
        HuSprAttrSet(CrownSprGrpId, i, 4);
    }
    if (TeamReqSort == 1) {
        ToueiCharNo[0] = TeamOrigCharNo[2];
        ToueiCharNo[1] = TeamOrigCharNo[3];
        ToueiCharNo[2] = TeamOrigCharNo[0];
        ToueiCharNo[3] = TeamOrigCharNo[1];
    } else {
        ToueiCharNo[0] = TeamOrigCharNo[0];
        ToueiCharNo[1] = TeamOrigCharNo[1];
        ToueiCharNo[2] = TeamOrigCharNo[2];
        ToueiCharNo[3] = TeamOrigCharNo[3];
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            StageToueiMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            StageToueiMdlId[i] = Hu3DModelLink(StageToueiMdlId[0]);
        }
        Hu3D2Dto3D((HuVecF *)&ToueiPosTbl[i], 2, (HuVecF *)&pos);
        Hu3DModelScaleSet(StageToueiMdlId[i], 0.37f, 0.37f, 0.37f);
        Hu3DModelLayerSet(StageToueiMdlId[i], 1);
        Hu3DModelPosSetV(StageToueiMdlId[i], &pos);
        Hu3DModelCameraSet(StageToueiMdlId[i], 2);
        charNo = ToueiCharNo[i] * 4;
        StageCharMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(charNo + RESULT_DATA(0x20), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][0] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x21), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][1] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][2] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x23), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3D2Dto3D((HuVecF *)&ToueiCharPosTbl[i], 1, (HuVecF *)&pos);
        Hu3DMotionSet(StageCharMdlId[i], StageCharMotId[i][0]);
        Hu3DModelScaleSet(StageCharMdlId[i], ToueiCharScaleTbl[ToueiCharNo[i]].x, ToueiCharScaleTbl[ToueiCharNo[i]].y, ToueiCharScaleTbl[ToueiCharNo[i]].z);
        Hu3DModelLayerSet(StageCharMdlId[i], 0);
        Hu3DModelPosSetV(StageCharMdlId[i], &pos);
        Hu3DModelAttrSet(StageCharMdlId[i], 0x40000001);
        Hu3DModelCameraSet(StageCharMdlId[i], 1);
    }
    ToueiDispInit(ToueiCharNo);
    RankAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(5), HU_MEMNUM_OVL, HEAP_MODEL));
    RankSprGrpId = HuSprGrpCreate(2);
    for (i = 0; i < 2; i++) {
        HuSprGrpMemberSet(RankSprGrpId, i, HuSprCreate(RankAnimP, i, 0));
        HuSprPosSet(RankSprGrpId, i, RankPosTbl[i * 2], RankPosTbl[i * 2 + 1]);
        HuSprBankSet(RankSprGrpId, i, winRank[i]);
    }
    if (TeamReqSort == 0) {
        for (i = team0 = team1 = 0; i < 4; i++) {
            if (TeamGrpNo[i] == 0) {
                TeamCharNo[0][team0] = GwPlayerConf[i].charNo;
                team0++;
            } else if (TeamGrpNo[i] == 1) {
                TeamCharNo[1][team1] = GwPlayerConf[i].charNo;
                team1++;
            }
        }
    } else if (TeamReqSort == 1) {
        for (i = team0 = team1 = 0; i < 4; i++) {
            if (TeamGrpNo[i] == 0) {
                TeamCharNo[1][team0] = GwPlayerConf[i].charNo;
                team0++;
            } else if (TeamGrpNo[i] == 1) {
                TeamCharNo[0][team1] = GwPlayerConf[i].charNo;
                team1++;
            }
        }
    }
    if (TeamReqSort == 1) {
        TeamBoxAnimP[0] = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(0x10), HU_MEMNUM_OVL, HEAP_MODEL));
        TeamBoxAnimP[1] = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(0xF), HU_MEMNUM_OVL, HEAP_MODEL));
    } else {
        TeamBoxAnimP[0] = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(0xF), HU_MEMNUM_OVL, HEAP_MODEL));
        TeamBoxAnimP[1] = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(0x10), HU_MEMNUM_OVL, HEAP_MODEL));
    }
    TeamBoxSprGrpId = HuSprGrpCreate(2);
    for (i = 0; i < 2; i++) {
        HuSprGrpMemberSet(TeamBoxSprGrpId, i, HuSprCreate(TeamBoxAnimP[i], i, 0));
        HuSprPosSet(TeamBoxSprGrpId, i, TeamBoxPosTbl[i * 2], TeamBoxPosTbl[i * 2 + 1]);
        TeamNamePos[i].x = 300.0f;
        TeamNamePos[i].y = TeamBoxPosTbl[i * 2 + 1] - 5;
        TeamNameWinId[i] = HuWinCreate(TeamNamePos[i].x, TeamNamePos[i].y, 236, 35, 0);
        HuWinBGTPLvlSet(TeamNameWinId[i], 255.0f);
        HuWinPriSet(TeamNameWinId[i], 0);
        HuWinAttrSet(TeamNameWinId[i], 0x800);
        HuWinMesSpeedSet(TeamNameWinId[i], 0);
        HuWinMesSet(TeamNameWinId[i], Result_TeamNameMessGet(TEAM_CHAR_PAIR(i)[0], TEAM_CHAR_PAIR(i)[1]));
        lbl_1_bss_1FD4[i] = 0.0f;
        lbl_1_bss_1FA4[i].x = lbl_1_bss_1FA4[i].y = lbl_1_bss_1FA4[i].z = 1.0f;
    }
    Result_SetScoreSprNum(ScoreSprGrpId[0], TeamCoinNum[TeamOrder[0]]);
    Result_SetScoreSprNum(ScoreSprGrpId[1], TeamCoinNum[TeamOrder[1]]);
    Result_SetScoreSprNum(ScoreSprGrpId[2], TeamCoinAddNum[TeamOrder[0]]);
    Result_SetScoreSprNum(ScoreSprGrpId[3], TeamCoinAddNum[TeamOrder[1]]);
}

static s16 TopWinMotTbl[4] = { 2, 2, 1, 1 };
static s16 BottomWinMotTbl[4] = { 1, 1, 2, 2 };
static s8 TeamNoTbl[90] = {
    -1, 0, 1, 2, 3, 4, 5, 6, 7, 8,
    -1, -1, 9, 10, 11, 12, 13, 14, 15, 16,
    -1, -1, -1, 17, 18, 19, 20, 21, 22, 23,
    -1, -1, -1, -1, 24, 25, 26, 27, 28, 29,
    -1, -1, -1, -1, -1, 30, 31, 32, 33, 34,
    -1, -1, -1, -1, -1, -1, 35, 36, 37, 38,
    -1, -1, -1, -1, -1, -1, -1, 39, 40, 41,
    -1, -1, -1, -1, -1, -1, -1, -1, 42, 43,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, 44,
};

void Result_TeamCoinCount(void)
{
    s16 coin[4];
    s32 active[2] = { 0, 0 };
    float timer[2];
    s16 teamBonus[2];
    s16 bonusCopy[2];
    float scale;
    double crownInv;
    float crownY;
    float counter;
    float stepA;
    float stepB;
    float inc;
    s16 frame;
    s16 n;
    s16 max;
    s16 i;
    s16 j;
    s32 step;

    teamBonus[0] = teamBonus[1] = 0;
    for (i = 0; i < 4; i++) {
        coin[i] = 0;
    }
    Result_GetCoin(coin);
    for (i = 0; i < 4; i++) {
        teamBonus[TeamGrpNo[i]] += coin[i];
    }
    for (i = 0; i < 2; i++) {
        Result_SetBonusSprNum(BonusSprGrpId[i], teamBonus[TeamOrder[i]]);
        if (teamBonus[TeamOrder[i]] > 0) {
            active[i] = 1;
        }
        timer[i] = 0.0f;
    }
    max = (Result_FastF != 0) ? 3 : 10;
    for (n = 0; n <= max; n++) {
        scale = sin(M_PI * ((90.0 / max) * n) / 180.0);
        for (i = 0; i < 2; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        HuSprGrpScaleSet(BonusSprGrpId[i], 1.0f, 1.0f);
    }
    for (frame = 0; frame <= 14;) {
        for (i = 0; i < 2; i++) {
            if (teamBonus[TeamOrder[i]] >= 10) {
                HuSprAttrReset(CrownSprGrpId, i, 4);
            }
            crownInv = 1.0 / sin(2.0943951023931953);
            crownY = 0.1f + 0.8 * (sin(M_PI * (8.571428f * frame) / 180.0) * crownInv);
            crownInv = 0.8 * (1.0 / sin(2.0943951023931953));
            HuSprScaleSet(CrownSprGrpId, i, 0.1f + sin(M_PI * (8.571428f * frame) / 180.0) * crownInv, crownY);
        }
        if (Result_FastF != 0) {
            step = 2;
        } else {
            step = 1;
        }
        frame += step;
        HuPrcVSleep();
    }
    if (Result_FastF == 0) {
        HuPrcSleep(15);
    }
    for (i = n = 0; i < 2; i++) {
        bonusCopy[i] = teamBonus[i];
        n += teamBonus[i];
    }
    n = 0;
    counter = inc = n;
    n = 0;
    while (1) {
        if (Result_FastF != 0) {
            stepA = 1.0f;
        } else {
            stepA = 0.2f;
        }
        counter += stepA;
        if (Result_FastF != 0) {
            stepB = 1.0f;
        } else {
            stepB = 0.2f;
        }
        inc = stepB;
        n = counter;
        for (i = max = 0; i < 2; i++) {
            timer[i] += inc;
            if (bonusCopy[TeamOrder[i]] - n <= 0) {
                CoinRotSpeed[i] = 1.0f;
                active[i] = 0;
                max++;
                Result_SetBonusSprNum(BonusSprGrpId[i], 0);
                TeamStarNum[TeamOrder[i]] = teamBonus[TeamOrder[i]] + TeamCoinAddNum[TeamOrder[i]];
                Result_SetScoreSprNum(ScoreSprGrpId[i + 2], TeamStarNum[TeamOrder[i]]);
            } else {
                if (active[i] != 0) {
                    if (timer[i] >= 1.0f) {
                        HuAudFXPlay(7);
                        timer[i] = 0.0f;
                    }
                }
                Result_SetBonusSprNum(BonusSprGrpId[i], bonusCopy[TeamOrder[i]] - n);
                Result_SetScoreSprNum(ScoreSprGrpId[i + 2], n + TeamCoinAddNum[TeamOrder[i]]);
                CoinRotSpeed[i] = 3.0f;
            }
        }
        if (max != 2) {
            HuPrcVSleep();
            continue;
        }
        break;
    }
    if (max < 30) {
        HuPrcSleep(30 - max);
    }
    max = (Result_FastF != 0) ? 3 : 10;
    for (n = 0; n <= max; n++) {
        scale = cos(M_PI * ((90.0 / max) * n) / 180.0);
        for (i = 0; i < 2; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
            HuSprScaleSet(CrownSprGrpId, i, scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            HuSprAttrSet(BonusSprGrpId[i], j, 4);
        }
        HuSprAttrSet(CrownSprGrpId, i, 4);
    }
}

// VARS OK: the original initialises motCnt and i with a chained zero (li r30,0 / mr r31,r30) so their registers differ from ours; the s16 locals are used identically
void Result_TeamUpdateRank(void)
{
    s32 rnd[3];
    s32 wait[4] = { 60, 30, 0, 0 };
    s32 motActive[4];
    float scale[2];
    float boxScale[2];
    float tplvl[2];
    s32 active[2] = { 1, 1 };
    HUSPRITE *sprP;
    HUSPRITE *boxP;
    float shrink;
    float speed;
    s16 tmp;
    s16 other;
    s32 step;
    s16 frame;
    s16 motCnt;
    s16 score;
    s16 i;
    s16 j;
    s32 phase;
    s32 winTeam;
    s32 num;
    s32 swapDone;
    s16 step2;
    s16 grpId;

    phase = 0;
    swapDone = 0;
    grpId = espGrpIDGet();
    if (TeamReqSort == 0) {
        winTeam = 1;
    } else if (TeamReqSort == 1) {
        winTeam = 0;
    }
    for (i = 0; i < 2; i++) {
        scale[i] = 0.37f;
        boxScale[i] = 1.0f;
        tplvl[i] = 1.0f;
        sprP = &HuSprData[HuSprGrpData[grpId].sprId[StageSprId[i]]];
    }
    for (i = 0; i < 4; i++) {
        motActive[i] = 0;
    }
    if (TeamStarNum[TeamOrder[1]] == TeamStarNum[TeamOrder[0]] && TeamCoinNum[1] == TeamCoinNum[0]) {
        HuSprBankSet(RankSprGrpId, 0, 0);
        HuSprBankSet(RankSprGrpId, 1, 0);
        if (TeamCoinAddNum[0] != TeamCoinAddNum[1]) {
            for (i = 2; i < 4; i++) {
                Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][TopWinMotTbl[i]], 0.0f, 8.0f, 0);
                motActive[i] = 1;
            }
            for (i = 0; i < 4; i++) {
                if (winTeam == GwPlayer[i].grp) {
                    PlayerFXPlay(i, 0x1F8);
                }
            }
            phase = 1;
            while (1) {
                motCnt = 0;
                for (i = 2; i < 4; i++) {
                    if (phase != 0 && motActive[i] != 0 && Result_CharMotEnd(i) != 0) {
                        motActive[i] = 0;
                    }
                    motCnt += motActive[i];
                }
                if (phase != 0 && motCnt <= 0) {
                for (i = 0; i < 4; i++) {
                    Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][0], 0.0f, 8.0f, 0x40000001);
                }
                    break;
                }
                HuPrcVSleep();
            }
        }
        return;
    }
    if (TeamCoinNum[TeamOrder[0]] > TeamCoinNum[TeamOrder[1]]
        || (TeamCoinNum[TeamOrder[0]] == TeamCoinNum[TeamOrder[1]] && TeamStarNum[TeamOrder[0]] > TeamStarNum[TeamOrder[1]])) {
        HuSprBankSet(RankSprGrpId, 0, 0);
        HuSprBankSet(RankSprGrpId, 1, 1);
        if (TeamOrder[0] == 0 && TeamOrder[1] == 1 && TeamCoinAddNum[0] == TeamCoinAddNum[1]
            && TeamCoinNum[TeamOrder[0]] == TeamCoinNum[TeamOrder[1]]) {
            for (i = 2; i < 4; i++) {
                Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][BottomWinMotTbl[i]], 0.0f, 8.0f, 0);
                motActive[i] = 1;
            }
            phase = 1;
            while (1) {
                motCnt = 0;
                for (i = 0; i < 4; i++) {
                    if (phase != 0 && motActive[i] != 0 && Result_CharMotEnd(i) != 0) {
                        motActive[i] = 0;
                    }
                    motCnt += motActive[i];
                }
                if (phase != 0 && motCnt <= 0) {
                for (i = 0; i < 4; i++) {
                    Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][0], 0.0f, 8.0f, 0x40000001);
                }
                    break;
                }
                HuPrcVSleep();
            }
        }
        return;
    }
    tmp = TeamOrder[0];
    TeamOrder[0] = TeamOrder[1];
    TeamOrder[1] = tmp;
    score = 0;
    frame = 0;
    while (1) {
        if (Result_FastF != 0) {
            speed = 0.0296f;
        } else {
            speed = 0.0148f;
        }
        shrink = speed;
        if (Result_FastF != 0) {
            step = 2;
        } else {
            step = 1;
        }
        step2 = step;
        if (Result_FastF != 0) {
            frame += 3;
        } else {
            frame += 1;
        }
        if (swapDone == 0) {
            for (i = 1; i > -1; i--) {
                if (frame % 2 != 0) {
                    for (j = 0; j < 3; j++) {
                        rnd[j] = frandmod(10);
                        if (rnd[j] == 0) {
                            rnd[j] = frandmod(9) + 1;
                        }
                    }
                    num = rnd[0] * 100 + rnd[1] * 10 + rnd[2];
                    Result_SetScoreSprNum(ScoreSprGrpId[i], num);
                    Result_SetScoreSprNum(ScoreSprGrpId[i + 2], num);
                    CoinRotSpeed[i] = 4.0f;
                    StarRotSpeed[i] = 4.0f;
                }
                if (active[i] != 0) {
                    if ((scale[i] -= shrink) <= 0.0f) {
                        scale[i] = 0.001f;
                        active[i] = 0;
                        if (i != 0) {
                            Result_TeamUpdateOrder();
                        }
                        Result_TeamSetTPLvl(i, scale[i]);
                    }
                    if ((boxScale[i] -= 3.0f * speed) <= 0.0f) {
                        boxScale[i] = 0.0f;
                    }
                    HuSprScaleSet(TeamBoxSprGrpId, i, boxScale[i], 1.0f);
                    boxP = &HuSprData[HuSprGrpData[TeamBoxSprGrpId].sprId[i]];
                    HuWinPosSet(TeamNameWinId[i], boxP->pos.x - 118.0f * boxP->scale.x, TeamNamePos[i].y);
                    HuWinScaleSet(TeamNameWinId[i], boxScale[i], 1.0f);
                    if ((tplvl[i] -= 3.0f * speed) <= 0.1f) {
                        tplvl[i] = 0.1f;
                    }
                    espTPLvlSet(StageSprId[i + 1], tplvl[i]);
                } else {
                    if ((wait[i] -= step2) <= 0) {
                        if ((scale[i] += shrink) >= 0.37f) {
                            scale[i] = 0.37f;
                            Result_SetScoreSprNum(ScoreSprGrpId[i], TeamCoinNum[TeamOrder[i]]);
                            Result_SetScoreSprNum(ScoreSprGrpId[i + 2], TeamStarNum[TeamOrder[i]]);
                            CoinRotSpeed[i] = 1.0f;
                            StarRotSpeed[i] = 1.0f;
                            Result_TeamSetTPLvl(i, scale[i]);
                            if (i == 0) {
                                swapDone = 1;
                            }
                        }
                        if (i == 0) {
                            other = 1;
                        } else if (i != 0) {
                            other = 0;
                        }
                        if ((boxScale[other] += 3.0f * speed) >= 1.0f) {
                            boxScale[other] = 1.0f;
                        }
                        HuSprScaleSet(TeamBoxSprGrpId, other, boxScale[other], 1.0f);
                        boxP = &HuSprData[HuSprGrpData[TeamBoxSprGrpId].sprId[other]];
                        HuWinPosSet(TeamNameWinId[other], boxP->pos.x - 118.0f * boxP->scale.x, TeamNamePos[other].y);
                        HuWinScaleSet(TeamNameWinId[other], boxScale[other], 1.0f);
                        if ((tplvl[other] += 2.0f * speed) >= 1.0f) {
                            tplvl[other] = 1.0f;
                        }
                        espTPLvlSet(StageSprId[other + 1], tplvl[i]);
                    }
                }
                Result_TeamSetTPLvl(i, scale[i]);
            }
        } else if (phase == 0) {
            HuSprBankSet(RankSprGrpId, 0, 0);
            HuSprBankSet(RankSprGrpId, 1, 1);
            for (i = 0; i < 4; i++) {
                Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][TopWinMotTbl[i]], 0.0f, 8.0f, 0);
                if (winTeam == GwPlayer[i].grp) {
                    PlayerFXPlay(i, 0x1F8);
                }
                motActive[i] = 1;
            }
            phase = 1;
        }
        for (i = motCnt = 0; i < 4; i++) {
            if (phase != 0 && motActive[i] != 0 && Result_CharMotEnd(i) != 0) {
                motActive[i] = 0;
            }
            motCnt += motActive[i];
        }
        if (phase != 0 && motCnt <= 0) {
        for (i = 0; i < 4; i++) {
            Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][0], 0.0f, 8.0f, 0x40000001);
        }
            break;
        }
        HuPrcVSleep();
    }
}

void Result_TeamSetTPLvl(s16 team, float scale)
{
    if (team != 0) {
        Hu3DModelScaleSet(StageToueiMdlId[3], scale, scale, scale);
        Hu3DModelScaleSet(StageToueiMdlId[2], scale, scale, scale);
        return;
    }
    Hu3DModelScaleSet(StageToueiMdlId[1], scale, scale, scale);
    Hu3DModelScaleSet(StageToueiMdlId[0], scale, scale, scale);
}

void Result_TeamUpdateOrder(void)
{
    Vec posB;
    Vec posA;
    Vec tempPos;
    s16 mdl[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        mdl[i] = StageToueiMdlId[i];
    }
    StageToueiMdlId[0] = mdl[2];
    StageToueiMdlId[1] = mdl[3];
    StageToueiMdlId[2] = mdl[0];
    StageToueiMdlId[3] = mdl[1];
    Hu3D2Dto3D((HuVecF *)&ToueiPosTbl[0], 2, (HuVecF *)&posA);
    Hu3D2Dto3D((HuVecF *)&ToueiPosTbl[1], 2, (HuVecF *)&posB);
    Hu3DModelPosSetV(StageToueiMdlId[0], &posA);
    Hu3DModelPosSetV(StageToueiMdlId[1], &posB);
    Hu3D2Dto3D((HuVecF *)&ToueiPosTbl[2], 2, (HuVecF *)&posA);
    Hu3D2Dto3D((HuVecF *)&ToueiPosTbl[3], 2, (HuVecF *)&posB);
    Hu3DModelPosSetV(StageToueiMdlId[2], &posA);
    Hu3DModelPosSetV(StageToueiMdlId[3], &posB);
    HuSprPosSet(TeamBoxSprGrpId, 0, TeamBoxPosTbl[2], TeamBoxPosTbl[3]);
    HuSprPosSet(TeamBoxSprGrpId, 1, TeamBoxPosTbl[0], TeamBoxPosTbl[1]);
    tempPos = TeamNamePos[0];
    TeamNamePos[0] = TeamNamePos[1];
    TeamNamePos[1] = tempPos;
    for (i = 0; i < 2; i++) {
        HuWinPosSet(TeamNameWinId[i], TeamNamePos[i].x, TeamNamePos[i].y);
    }
    espPosSet(StageSprId[2], 288.0, 180.0);
    espPosSet(StageSprId[1], 288.0, 330.0);
}

u32 Result_TeamNameMessGet(s16 charA, s16 charB)
{
    s32 teamNo;

    if (charA > 9 || charB > 9) {
        return 0x8002D;
    }
    if (charA < charB) {
        teamNo = TeamNoTbl[charB + charA * 10];
    } else {
        teamNo = TeamNoTbl[charA + charB * 10];
    }
    OSReport("%d:%d->%d\n", charA, charB, teamNo);
    if (teamNo == -1) {
        return 0x8002D;
    }
    return teamNo + 0x80000;
}

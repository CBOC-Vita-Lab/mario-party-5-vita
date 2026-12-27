#define RESULT_NO_HU3D2DTO3D_PROTO
#define _MATH_H
#define RESULT_C
#include "REL/resultDll.h"
#include "game/board/player.h"
#include "game/mgdata.h"
#include "game/frand.h"
#include "game/sprite.h"
#include "game/hsfex.h"
#include "game/flag.h"
#include "game/saveload.h"
#ifdef TARGET_PC
extern int mp5net_game_turn_boundary(void);
#endif
double sin(double);
double cos(double);
#define M_PI 3.14159265358979323846

// TODO(shared header): include/game/gamework.h
static inline s16 GWPlayerCoinBattleGet(s32 playerNo)
{
    return GwPlayer[playerNo].coinBattle;
}

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void Result_Main(void);
void Result_CoinMdlMain(void);
void Result_PartyCreate(void);
void Result_StoryCreate(void);
void Result_CoinCount(void);
void Result_UpdateRank(void);
void Result_SetupPlayer(void);

static OMCAMERAVIEW ToueiCameraView = { { 0, 0, 0 }, { 0, 0, 0 }, 1600 };
static OMCAMERAVIEW MainCameraView = { { 0, 200, 0 }, { 0, 0, 0 }, 1600 };
static OMCAMERAVIEW FGCameraView = { { 0, 200, 0 }, { 0, 0, 0 }, 1600 };

StageModel Result_PartyModel[] = {
    { RESULT_DATA(0x16), 0x40000001, 0, -1, -1, 1, 2, { 250, 150, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x16), 0x40000001, 2, 0, -1, 1, 2, { 250, 225, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x16), 0x40000001, 2, 0, -1, 1, 2, { 250, 300, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x16), 0x40000001, 2, 0, -1, 1, 2, { 250, 375, 1600 }, { 0, 0, 0 }, { 0.6f, 0.6f, 0.6f } },
    { RESULT_DATA(0x17), 0x40000001, 0, -1, -1, 1, 2, { 420, 150, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 4, -1, 1, 2, { 420, 225, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 4, -1, 1, 2, { 420, 300, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 4, -1, 1, 2, { 420, 375, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x18), 0x40000001, 0, -1, -1, 0, 2, { 288, 240, 2500 }, { 0, 0, 0 }, { 1, 1, 1 } },
    { RESULT_DATA(0x1F), 0x40000001, 0, -1, -1, 0, 1, { 300, 800, 1600 }, { 0, 0, 0 }, { 1, 2, 2 } },
    { -1, 0x0, 0, -1, -1, -1, 0, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1 } },
};

StageModel Result_StoryModel[] = {
    { RESULT_DATA(0x17), 0x40000001, 0, -1, -1, 1, 2, { 340, 150, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 0, -1, 1, 2, { 340, 225, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 0, -1, 1, 2, { 340, 300, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x17), 0x40000001, 2, 0, -1, 1, 2, { 340, 375, 1600 }, { 0, 0, 0 }, { 0.53f, 0.53f, 0.53f } },
    { RESULT_DATA(0x1C), 0x40000001, 0, -1, -1, 0, 2, { 288, 240, 2500 }, { 0, 0, 0 }, { 1, 1, 1 } },
    { RESULT_DATA(0x1F), 0x40000001, 0, -1, -1, 0, 1, { 300, 800, 1600 }, { 0, 0, 0 }, { 1, 2, 2 } },
    { -1, 0x0, 0, -1, -1, -1, 0, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1 } },
};

StageSprite Result_Sprite[] = {
    { RESULT_DATA(6), 0, 60, 288, 70, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xD), 0, 20, 288, 150, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xD), 0, 20, 288, 225, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xD), 0, 20, 288, 300, { 255, 255, 255, 255 } },
    { RESULT_DATA(0xD), 0, 20, 288, 375, { 255, 255, 255, 255 } },
    { 0, 0, 0, 0, 0, { 0, 0, 0, 0 } },
};

static s32 MgTypeBackFileTbl[9] = {
    RESULT_DATA(0x18), RESULT_DATA(0x1B), RESULT_DATA(0x19), RESULT_DATA(0x18), RESULT_DATA(0x1C),
    RESULT_DATA(0x1C), RESULT_DATA(0x1A), RESULT_DATA(0x18), RESULT_DATA(0x18),
};
static s16 ScorePosTbl[16] = { 340, 150, 340, 225, 340, 300, 340, 375, 510, 150, 510, 225, 510, 300, 510, 375 };
static s16 RankPosTbl[8] = { 60, 150, 60, 225, 60, 300, 60, 375 };
static s16 CrownPosTbl[8] = { 134, 110, 134, 185, 134, 260, 134, 335 };
static s16 BonusPosTbl[8] = { 170, 150, 170, 225, 170, 300, 170, 375 };
static Vec ToueiPosTbl[4] = {
    { 133, 150, 1600 },
    { 133, 225, 1600 },
    { 133, 300, 1600 },
    { 133, 375, 1600 },
};
static Vec ToueiCharPosTbl[4] = {
    { 240, 250, 1700 },
    { 240, 400, 1700 },
    { 320, 250, 1700 },
    { 320, 400, 1700 },
};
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
static s32 MBDataDir[3] = { 0xCB0000, 0xCD0000, 0xCF0000 };

s32 Result_ReqSort;
s32 Result_AllComF;
static s16 ToueiPlayerOrder[4];
static s16 PlayerRankEnd[4];
static s16 PlayerRankStart[4];
static s16 Result_CharNo[4];
static float CoinRotSpeed[4];
static float StarRotSpeed[4];
static s16 BonusSprId[4][5];
static s16 BonusSprGrpId[4];
s16 lbl_1_bss_78;
static s16 PlayerRank[4];
static s16 PlayerOrder[4];
static s16 RankSprGrpId;
static s16 CrownSprGrpId;
static s16 ScoreSprId[8][4];
static s16 ScoreSprGrpId[8];
static ANIMDATA *CrownAnimP;
u8 lbl_1_bss_E4[0x9C];
static ANIMDATA *RankAnimP;
s16 Result_RandomCoinPlayer;
s32 Result_FastF;
s32 Result_BgReadEndF;
s16 Result_MgNo;
static OMOBJMAN *objman;
static OMOBJ *outview;

s32 _prolog(void)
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
    GXColor color = { 20, 0, 0, 0 };
    s16 light;
    s32 i;

    OSReport("******* RESULT ObjectSetup *********\n");
    objman = omInitObjMan(50, 0x2000);
    Result_MgNo = GwSystem.mgNo;
    for (i = 0; i < 4; i++) {
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
    if (_CheckFlag(FLAG_GROUP_COMMON | 0x10)) {
        omOvlReturnEx(1, 1);
        return;
    }
    if (GWPartyFGet() == 0) {
        omOvlReturnEx(1, 1);
        return;
    }
    switch (mgDataTbl[GwSystem.mgNo].type) {
        case 4:
        case 6:
        case 8:
            omOvlReturnEx(1, 1);
            return;
        default:
            if (Result_MgNo <= -1) {
                Result_MgNo = 0;
            }
            HuDataDirClose(mgDataTbl[Result_MgNo].dataDir);
            Hu3DCameraCreate(7);
            Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 15000.0f, 1.2f);
            Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(1, 0, 0, 640, 480);
            Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 15000.0f, 1.2f);
            Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(2, 0, 0, 640, 480);
            Hu3DCameraPerspectiveSet(4, 20.0f, 20.0f, 15000.0f, 1.2f);
            Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
            Hu3DCameraScissorSet(4, 0, 0, 640, 480);
            omCameraViewSetMulti(1, &ToueiCameraView);
            omCameraViewSetMulti(2, &MainCameraView);
            omCameraViewSetMulti(4, &FGCameraView);
            outview = omAddObjEx(objman, 0x7FDA, 100, 50, -1, omOutViewMulti);
            outview->work[0] = 3;
            light = (s16)Hu3DGLightCreate(0.0f, 100.0f, 1000.0f, 0.0f, -0.5f, -1.0f, 255, 255, 255);
            Hu3DGLightInfinitytSet(light);
            Result_FastF = 0;
            if (mgDataTbl[GwSystem.mgNo].type != 3) {
                if ((s32)GwSystem.teamF != 0) {
                    HuPrcChildCreate(Result_TeamMain, 100, 0x3000, 0, (HUPROCESS *)objman);
                } else {
                    HuPrcChildCreate(Result_Main, 100, 0x3000, 0, (HUPROCESS *)objman);
                }
            } else {
                HuPrcChildCreate(Result_BattleMain, 100, 0x3000, 0, (HUPROCESS *)objman);
            }
            HuWinInit(1);
            Result_RandomCoinPlayer = frandmod(4);
            return;
    }
}

void Result_Main(void)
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
        Result_AllComF = 1;
    } else {
        Result_AllComF = 0;
    }
    for (i = 0; i < 4; i++) {
        StarRotSpeed[i] = 1.0f;
        CoinRotSpeed[i] = 1.0f;
    }
    if (GWPartyFGet() == 0) {
        Result_StoryCreate();
    } else {
        Result_PartyCreate();
    }
    HuPrcChildCreate(Result_CoinMdlMain, 100, 0x2000, 0, (HUPROCESS *)objman);
    WipeCreate(1, 0, 20);
    HuAudSStreamPlay(49);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    HuDataDirClose(DATA_result);
    Result_BgReadEndF = 0;
    HuPrcChildCreate(Result_BgRead, 100, 0x3000, 0, (HUPROCESS *)objman);
    HuPrcSleep(10);
    if (Result_FastF == 0) {
        HuPrcSleep(20);
    }
    Result_CoinCount();
    Result_AddBonusCoin();
    Result_UpdateRank();
    winId = HuWinCreate(-10000.0f, 400.0f, 320, 40, 0);
    HuWinMesSpeedSet(winId, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinPriSet(winId, 5);
    HuWinAttrSet(winId, 0x800);
    if (Result_AllComF == 0) {
        HuWinMesSet(winId, 0x2000D);
    }
    HuPrcSleep(4);
    while (1) {
        if (Result_AllComF != 0) {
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

void Result_CoinMdlMain(void)
{
    float starRot[4];
    float coinRot[4];
    float temp;
    s16 i;

    temp = 0.0f;
    Result_ReqSort = 0;
    for (i = 0; i < 4; i++) {
        starRot[i] = 0.0f;
        coinRot[i] = 0.0f;
    }
    while (1) {
        if (Result_AllComF != 0) {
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
        for (i = 0; i < 4; i++) {
            starRot[i] += 1.2f * CoinRotSpeed[i];
            if (starRot[i] >= 360.0f) {
                starRot[i] -= 360.0f;
            }
            coinRot[i] += StarRotSpeed[i];
            if (coinRot[i] >= 360.0f) {
                coinRot[i] -= 360.0f;
            }
        }
        if (GWPartyFGet() == 0) {
            Hu3DModelRotSet(StageMdlId[0], 0.0f, coinRot[0], 0.0f);
            Hu3DModelRotSet(StageMdlId[1], 0.0f, coinRot[1], 0.0f);
            Hu3DModelRotSet(StageMdlId[2], 0.0f, coinRot[2], 0.0f);
            Hu3DModelRotSet(StageMdlId[3], 0.0f, coinRot[3], 0.0f);
        } else {
            Hu3DModelRotSet(StageMdlId[0], 0.0f, starRot[0], 0.0f);
            Hu3DModelRotSet(StageMdlId[1], 0.0f, starRot[1], 0.0f);
            Hu3DModelRotSet(StageMdlId[2], 0.0f, starRot[2], 0.0f);
            Hu3DModelRotSet(StageMdlId[3], 0.0f, starRot[3], 0.0f);
            Hu3DModelRotSet(StageMdlId[4], 0.0f, coinRot[0], 0.0f);
            Hu3DModelRotSet(StageMdlId[5], 0.0f, coinRot[1], 0.0f);
            Hu3DModelRotSet(StageMdlId[6], 0.0f, coinRot[2], 0.0f);
            Hu3DModelRotSet(StageMdlId[7], 0.0f, coinRot[3], 0.0f);
        }
        HuPrcVSleep();
    }
}

void Result_PartyCreate(void)
{
    Vec pos;
    ANIMDATA *anim;
    ANIMDATA *anim3;
    ANIMDATA *anim4;
    s16 coin[5];
    s16 charNo;
    s16 sprId;
    s16 i;

    Result_PartyModel[8].datanum = MgTypeBackFileTbl[mgDataTbl[Result_MgNo].type];
    StageSpriteCreate(Result_Sprite);
    StageModelCreate(Result_PartyModel);
    Hu3DMotionSpeedSet(StageMdlId[8], 0.5f);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(1), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 8; i++) {
        ScoreSprGrpId[i] = HuSprGrpCreate(4);
        ScoreSprId[i][0] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 0, ScoreSprId[i][0]);
        HuSprPosSet(ScoreSprGrpId[i], 0, -52.0f, 0.0f);
        ScoreSprId[i][1] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 1, ScoreSprId[i][1]);
        HuSprPosSet(ScoreSprGrpId[i], 1, -26.0f, 0.0f);
        ScoreSprId[i][2] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 2, ScoreSprId[i][2]);
        HuSprPosSet(ScoreSprGrpId[i], 2, 0.0f, 0.0f);
        ScoreSprId[i][3] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 3, ScoreSprId[i][3]);
        HuSprPosSet(ScoreSprGrpId[i], 3, 26.0f, 0.0f);
        HuSprGrpPosSet(ScoreSprGrpId[i], ScorePosTbl[i * 2], ScorePosTbl[i * 2 + 1]);
        Result_SetScoreSprNum(ScoreSprGrpId[i], 0);
    }
    Result_SetupPlayer();
    Result_GetCoin(coin);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(3), HU_MEMNUM_OVL, HEAP_MODEL));
    anim3 = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(7), HU_MEMNUM_OVL, HEAP_MODEL));
    anim4 = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(8), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        BonusSprGrpId[i] = HuSprGrpCreate(5);
        if (coin[PlayerOrder[i]] < 100) {
            BonusSprId[i][0] = HuSprCreate(anim3, 10, 0);
            HuSprGrpMemberSet(BonusSprGrpId[i], 0, BonusSprId[i][0]);
            HuSprPosSet(BonusSprGrpId[i], 0, 30.0f, -22.0f);
        } else {
            BonusSprId[i][0] = HuSprCreate(anim4, 10, 0);
            HuSprGrpMemberSet(BonusSprGrpId[i], 0, BonusSprId[i][0]);
            HuSprPosSet(BonusSprGrpId[i], 0, 36.0f, -22.0f);
        }
        BonusSprId[i][1] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 1, BonusSprId[i][1]);
        HuSprPosSet(BonusSprGrpId[i], 1, 12.0f, -25.0f);
        HuSprBankSet(BonusSprGrpId[i], 1, 10);
        BonusSprId[i][2] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 2, BonusSprId[i][2]);
        HuSprPosSet(BonusSprGrpId[i], 2, 28.0f, -25.0f);
        BonusSprId[i][3] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 3, BonusSprId[i][3]);
        HuSprPosSet(BonusSprGrpId[i], 3, 44.0f, -25.0f);
        BonusSprId[i][4] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 4, BonusSprId[i][4]);
        HuSprPosSet(BonusSprGrpId[i], 4, 60.0f, -25.0f);
        HuSprGrpPosSet(BonusSprGrpId[i], BonusPosTbl[i * 2], BonusPosTbl[i * 2 + 1]);
        HuSprGrpScaleSet(BonusSprGrpId[i], 0.0f, 0.0f);
    }
    CrownAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(9), HU_MEMNUM_OVL, HEAP_MODEL));
    CrownSprGrpId = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(CrownAnimP, i, 0);
        HuSprGrpMemberSet(CrownSprGrpId, i, sprId);
        HuSprScaleSet(CrownSprGrpId, i, 0.0f, 0.0f);
        HuSprPosSet(CrownSprGrpId, i, CrownPosTbl[i * 2], CrownPosTbl[i * 2 + 1]);
        HuSprAttrSet(CrownSprGrpId, i, 4);
    }
    RankAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(5), HU_MEMNUM_OVL, HEAP_MODEL));
    RankSprGrpId = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(RankAnimP, i, 0);
        HuSprGrpMemberSet(RankSprGrpId, i, sprId);
        HuSprPosSet(RankSprGrpId, i, RankPosTbl[i * 2], RankPosTbl[i * 2 + 1]);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            StageToueiMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            StageToueiMdlId[i] = Hu3DModelLink(StageToueiMdlId[0]);
        }
        Hu3D2Dto3D(&ToueiPosTbl[i], 2, &pos);
        Hu3DModelScaleSet(StageToueiMdlId[i], 0.37f, 0.37f, 0.37f);
        Hu3DModelLayerSet(StageToueiMdlId[i], 1);
        Hu3DModelPosSetV(StageToueiMdlId[i], &pos);
        Hu3DModelCameraSet(StageToueiMdlId[i], 2);
        Result_CharNo[i] = GwPlayerConf[PlayerOrder[i]].charNo;
        ToueiPlayerOrder[PlayerOrder[i]] = i;
        charNo = Result_CharNo[i] * 4;
        StageCharMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(charNo + RESULT_DATA(0x20), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][0] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x21), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][1] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][2] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x23), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3D2Dto3D(&ToueiCharPosTbl[i], 1, &pos);
        Hu3DMotionSet(StageCharMdlId[i], StageCharMotId[i][0]);
        Hu3DModelScaleSet(StageCharMdlId[i], ToueiCharScaleTbl[Result_CharNo[i]].x, ToueiCharScaleTbl[Result_CharNo[i]].y, ToueiCharScaleTbl[Result_CharNo[i]].z);
        Hu3DModelLayerSet(StageCharMdlId[i], 0);
        Hu3DModelPosSetV(StageCharMdlId[i], &pos);
        Hu3DModelAttrSet(StageCharMdlId[i], 0x40000001);
        Hu3DModelCameraSet(StageCharMdlId[i], 1);
    }
    ToueiDispInit(Result_CharNo);
    for (i = 0; i < 4; i++) {
        Result_SetScoreSprNum(ScoreSprGrpId[i], MBPlayerStarGet(PlayerOrder[i]));
        Result_SetScoreSprNum(ScoreSprGrpId[i + 4], MBPlayerCoinGet(PlayerOrder[i]));
        PlayerRankStart[i] = MBPlayerRankGet(i);
    }
    for (i = 0; i < 4; i++) {
        HuSprBankSet(RankSprGrpId, i, PlayerRankStart[PlayerOrder[i]]);
    }
}

void Result_StoryCreate(void)
{
    Vec pos;
    Vec posTemp;
    ANIMDATA *anim;
    ANIMDATA *anim3;
    ANIMDATA *anim4;
    s16 coin[5];
    s16 charNo;
    s16 sprId;
    s16 i;

    for (i = 0; i < 4; i++) {
        Result_Sprite[i + 1].datanum = RESULT_DATA(0xE);
    }
    Result_StoryModel[4].datanum = MgTypeBackFileTbl[mgDataTbl[Result_MgNo].type];
    StageSpriteCreate(Result_Sprite);
    StageModelCreate(Result_StoryModel);
    Hu3DMotionSpeedSet(StageMdlId[4], 0.5f);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(1), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 4; i < 8; i++) {
        ScoreSprGrpId[i] = HuSprGrpCreate(4);
        ScoreSprId[i][0] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 0, ScoreSprId[i][0]);
        HuSprPosSet(ScoreSprGrpId[i], 0, -52.0f, 0.0f);
        ScoreSprId[i][1] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 1, ScoreSprId[i][1]);
        HuSprPosSet(ScoreSprGrpId[i], 1, -26.0f, 0.0f);
        ScoreSprId[i][2] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 2, ScoreSprId[i][2]);
        HuSprPosSet(ScoreSprGrpId[i], 2, 0.0f, 0.0f);
        ScoreSprId[i][3] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(ScoreSprGrpId[i], 3, ScoreSprId[i][3]);
        HuSprPosSet(ScoreSprGrpId[i], 3, 26.0f, 0.0f);
        HuSprGrpPosSet(ScoreSprGrpId[i], ScorePosTbl[i * 2] - 75, ScorePosTbl[i * 2 + 1]);
        Result_SetScoreSprNum(ScoreSprGrpId[i], 0);
    }
    Result_SetupPlayer();
    Result_GetCoin(coin);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(3), HU_MEMNUM_OVL, HEAP_MODEL));
    anim3 = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(7), HU_MEMNUM_OVL, HEAP_MODEL));
    anim4 = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(8), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        BonusSprGrpId[i] = HuSprGrpCreate(5);
        if (coin[PlayerOrder[i]] < 100) {
            BonusSprId[i][0] = HuSprCreate(anim3, 10, 0);
            HuSprGrpMemberSet(BonusSprGrpId[i], 0, BonusSprId[i][0]);
            HuSprPosSet(BonusSprGrpId[i], 0, 30.0f, -22.0f);
        } else {
            BonusSprId[i][0] = HuSprCreate(anim4, 10, 0);
            HuSprGrpMemberSet(BonusSprGrpId[i], 0, BonusSprId[i][0]);
            HuSprPosSet(BonusSprGrpId[i], 0, 36.0f, -22.0f);
        }
        BonusSprId[i][1] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 1, BonusSprId[i][1]);
        HuSprPosSet(BonusSprGrpId[i], 1, 12.0f, -25.0f);
        BonusSprId[i][2] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 2, BonusSprId[i][2]);
        HuSprPosSet(BonusSprGrpId[i], 2, 28.0f, -25.0f);
        BonusSprId[i][3] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 3, BonusSprId[i][3]);
        HuSprPosSet(BonusSprGrpId[i], 3, 44.0f, -25.0f);
        BonusSprId[i][4] = HuSprCreate(anim, 0, 0);
        HuSprGrpMemberSet(BonusSprGrpId[i], 4, BonusSprId[i][4]);
        HuSprPosSet(BonusSprGrpId[i], 4, 60.0f, -25.0f);
        HuSprGrpPosSet(BonusSprGrpId[i], BonusPosTbl[i * 2] + 75, BonusPosTbl[i * 2 + 1]);
        HuSprGrpScaleSet(BonusSprGrpId[i], 0.0f, 0.0f);
    }
    CrownAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(9), HU_MEMNUM_OVL, HEAP_MODEL));
    CrownSprGrpId = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(CrownAnimP, i, 0);
        HuSprGrpMemberSet(CrownSprGrpId, i, sprId);
        HuSprScaleSet(CrownSprGrpId, i, 0.0f, 0.0f);
        HuSprPosSet(CrownSprGrpId, i, CrownPosTbl[i * 2] + 75, CrownPosTbl[i * 2 + 1]);
        HuSprAttrSet(CrownSprGrpId, i, 4);
    }
    RankAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(5), HU_MEMNUM_OVL, HEAP_MODEL));
    RankSprGrpId = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        sprId = HuSprCreate(RankAnimP, i, 0);
        HuSprGrpMemberSet(RankSprGrpId, i, sprId);
        HuSprPosSet(RankSprGrpId, i, RankPosTbl[i * 2] + 70, RankPosTbl[i * 2 + 1]);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            StageToueiMdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x1E), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            StageToueiMdlId[i] = Hu3DModelLink(StageToueiMdlId[0]);
        }
        posTemp.x = 75.0f + ToueiPosTbl[i].x;
        posTemp.y = ToueiPosTbl[i].y;
        posTemp.z = ToueiPosTbl[i].z;
        Hu3D2Dto3D(&posTemp, 2, &pos);
        Hu3DModelScaleSet(StageToueiMdlId[i], 0.37f, 0.37f, 0.37f);
        Hu3DModelLayerSet(StageToueiMdlId[i], 1);
        Hu3DModelPosSetV(StageToueiMdlId[i], &pos);
        Hu3DModelCameraSet(StageToueiMdlId[i], 2);
        Result_CharNo[i] = GwPlayerConf[PlayerOrder[i]].charNo;
        ToueiPlayerOrder[PlayerOrder[i]] = i;
        charNo = Result_CharNo[i] * 4;
        StageCharMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(charNo + RESULT_DATA(0x20), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][0] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x21), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][1] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][2] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x23), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3D2Dto3D(&ToueiCharPosTbl[i], 1, &pos);
        Hu3DMotionSet(StageCharMdlId[i], StageCharMotId[i][0]);
        Hu3DModelScaleSet(StageCharMdlId[i], ToueiCharScaleTbl[Result_CharNo[i]].x, ToueiCharScaleTbl[Result_CharNo[i]].y, ToueiCharScaleTbl[Result_CharNo[i]].z);
        Hu3DModelLayerSet(StageCharMdlId[i], 0);
        Hu3DModelPosSetV(StageCharMdlId[i], &pos);
        Hu3DModelAttrSet(StageCharMdlId[i], 0x40000001);
        Hu3DModelCameraSet(StageCharMdlId[i], 1);
    }
    ToueiDispInit(Result_CharNo);
    for (i = 0; i < 4; i++) {
        Result_SetScoreSprNum(ScoreSprGrpId[i + 4], MBPlayerCoinGet(PlayerOrder[i]));
        PlayerRankStart[i] = MBPlayerRankGet(i);
    }
    for (i = 0; i < 4; i++) {
        HuSprBankSet(RankSprGrpId, i, PlayerRankStart[PlayerOrder[i]]);
    }
}

void Result_CoinCount(void)
{
    s16 sfxCnt = 0;
    s32 flag[4] = { 0, 0, 0, 0 };
    float timer[4];
    s16 coin[5];
    float frame;
    double crownInv;
    float add;
    float stepB;
    float inc;
    s32 step;
    float crownY;
    s16 max;
    s16 i;
    s16 j;
    s16 time;
    s16 time2;
    float scale;

    Result_GetCoin(coin);
    for (i = 0; i < 4; i++) {
        Result_SetBonusSprNum(BonusSprGrpId[i], coin[PlayerOrder[i]]);
        if (coin[PlayerOrder[i]] != 0) {
            flag[i] = 1;
        }
        timer[i] = 0.0f;
    }
    max = (Result_FastF != 0) ? 3 : 10;
    for (time = 0; time <= max; time++) {
        scale = sin(M_PI * ((90.0 / max) * time) / 180.0);
        for (i = 0; i < 4; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        HuSprGrpScaleSet(BonusSprGrpId[i], 1.0f, 1.0f);
    }
    for (time2 = 0; time2 <= 14;) {
        for (i = 0; i < 4; i++) {
            if (GWMgCoinBonusGet(PlayerOrder[i]) >= 10) {
                HuSprAttrReset(CrownSprGrpId, i, 4);
            }
            crownInv = 1.0 / sin(2.0943951023931953);
            crownY = 0.1f + 0.8 * (sin(M_PI * (8.571428f * time2) / 180.0) * crownInv);
            crownInv = 0.8 * (1.0 / sin(2.0943951023931953));
            HuSprScaleSet(CrownSprGrpId, i, 0.1f + sin(M_PI * (8.571428f * time2) / 180.0) * crownInv, crownY);
        }
        if (Result_FastF != 0) {
            step = 2;
        } else {
            step = 1;
        }
        time2 += step;
        HuPrcVSleep();
    }
    if (Result_FastF == 0) {
        HuPrcSleep(15);
    }
    for (i = time = 0; i < 4; i++) {
        time += coin[i];
    }
    time = 0;
    frame = inc = time;
    time = 0;
    while (1) {
        if (Result_FastF != 0) {
            add = 1.0f;
        } else {
            add = 0.2f;
        }
        frame += add;
        if (Result_FastF != 0) {
            stepB = 1.0f;
        } else {
            stepB = 0.2f;
        }
        inc = stepB;
        time = frame;
        for (i = max = 0; i < 4; i++) {
            timer[i] += inc;
            if (coin[PlayerOrder[i]] - time < 0) {
                StarRotSpeed[i] = 1.0f;
                flag[i] = 0;
                max++;
                Result_SetBonusSprNum(BonusSprGrpId[i], 0);
                Result_SetScoreSprNum(ScoreSprGrpId[i + 4], coin[PlayerOrder[i]] + MBPlayerCoinGet(PlayerOrder[i]));
            } else {
                if (flag[i] != 0) {
                    if (timer[i] >= 1.0f) {
                        HuAudFXPlay(7);
                        timer[i] = 0.0f;
                        sfxCnt++;
                    }
                }
                Result_SetBonusSprNum(BonusSprGrpId[i], coin[PlayerOrder[i]] - time);
                Result_SetScoreSprNum(ScoreSprGrpId[i + 4], time + MBPlayerCoinGet(PlayerOrder[i]));
                StarRotSpeed[i] = 3.0f;
            }
        }
        if (max != 4) {
            HuPrcVSleep();
            continue;
        }
        break;
    }
    if (max < 30) {
        HuPrcSleep(30 - max);
    }
    max = (Result_FastF != 0) ? 3 : 10;
    for (time = 0; time <= max; time++) {
        scale = cos(M_PI * ((90.0 / max) * time) / 180.0);
        for (i = 0; i < 4; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
            HuSprScaleSet(CrownSprGrpId, i, scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            HuSprAttrSet(BonusSprGrpId[i], j, 4);
        }
        HuSprAttrSet(CrownSprGrpId, i, 4);
    }
}

void Result_UpdateRank(void)
{
    float scale[4];
    Vec pos;
    Vec posTemp;
    s32 rnd[3];
    s32 unused[4] = { -1, -1, -1, -1 };
    s32 wait[4] = { 120, 90, 60, 30 };
    s32 active[4] = { 1, 1, 1, 1 };
    s32 doneF[4];
    s32 motF[4];
    s16 mdl[4];
    s16 endF[4];
    s16 order[4];
    s16 coin[4];
    s32 num;
    s32 step;
    s32 sorted;
    s16 started;
    s16 step2;
    float shrink;
    float speed;
    s16 sum;
    s16 i;
    s16 frame;
    s16 j;

    sorted = 0;
    for (i = 0; i < 4; i++) {
        PlayerRankEnd[i] = MBPlayerRankGet(i);
        order[i] = PlayerOrder[i];
        coin[i] = MBPlayerCoinGet(PlayerOrder[i]);
        scale[i] = 0.37f;
        mdl[i] = StageToueiMdlId[i];
        endF[i] = 0;
        motF[i] = 0;
    }
    Result_SetupPlayer();
    for (i = 0; i < 4; i++) {
        if (order[i] == PlayerOrder[i]) {
            doneF[i] = 1;
        } else {
            doneF[i] = 0;
        }
    }
    if (i == -1) {
        Result_ReqSort = 1;
        return;
    }
    sum = 0;
    started = 0;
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
        for (i = 3; i > -1; i--) {
            if (started == 0) {
                started = 1;
            }
            if (doneF[i] == 0) {
                if (frame % 2 != 0) {
                    for (j = 0; j < 3; j++) {
                        rnd[j] = frandmod(10);
                        if (rnd[j] == 0) {
                            rnd[j] = frandmod(9) + 1;
                        }
                    }
                    num = rnd[0] * 100 + rnd[1] * 10 + rnd[2];
                    if (GWPartyFGet() != 0) {
                        Result_SetScoreSprNum(ScoreSprGrpId[i], num);
                    }
                    Result_SetScoreSprNum(ScoreSprGrpId[i + 4], num);
                    StarRotSpeed[i] = 4.0f;
                    CoinRotSpeed[i] = 4.0f;
                }
                if (active[i] != 0) {
                    if ((scale[i] -= shrink) <= 0.0f) {
                        scale[i] = 0.001f;
                        StageToueiMdlId[i] = mdl[ToueiPlayerOrder[PlayerOrder[i]]];
                        if (GWPartyFGet() == 0) {
                            posTemp.x = 75.0f + ToueiPosTbl[i].x;
                            posTemp.y = ToueiPosTbl[i].y;
                            posTemp.z = ToueiPosTbl[i].z;
                            Hu3D2Dto3D(&posTemp, 2, &pos);
                        } else {
                            Hu3D2Dto3D(&ToueiPosTbl[i], 2, &pos);
                        }
                        Hu3DModelScaleSet(StageToueiMdlId[i], scale[i], scale[i], scale[i]);
                        Hu3DModelPosSetV(StageToueiMdlId[i], &pos);
                        active[i] = 0;
                    }
                } else {
                    if ((wait[i] -= step2) <= 0) {
                        if ((scale[i] += shrink) >= 0.37f) {
                            scale[i] == 0.37f; // ORIGINAL BUG: dead comparison (no store)
                            if (GWPartyFGet() != 0) {
                                Result_SetScoreSprNum(ScoreSprGrpId[i], MBPlayerStarGet(PlayerOrder[i]));
                            }
                            Result_SetScoreSprNum(ScoreSprGrpId[i + 4], MBPlayerCoinGet(PlayerOrder[i]));
                            StarRotSpeed[i] = 1.0f;
                            CoinRotSpeed[i] = 1.0f;
                            doneF[i] = 1;
                        }
                    }
                }
                Hu3DModelScaleSet(StageToueiMdlId[i], scale[i], scale[i], scale[i]);
            } else {
                endF[i] = 1;
            }
        }
        sum = 0;
        for (i = 0; i < 4; i++) {
            sum += endF[i];
        }
        if (sum >= 4 && sorted == 0) {
            for (i = 0; i < 4; i++) {
                if (PlayerRankStart[i] > PlayerRankEnd[i]) {
                    Hu3DMotionShiftSet(StageCharMdlId[ToueiPlayerOrder[i]], StageCharMotId[ToueiPlayerOrder[i]][1], 0.0f, 8.0f, 0);
                    PlayerFXPlay(i, 0x1F8);
                    motF[ToueiPlayerOrder[i]] = 1;
                } else if (PlayerRankStart[i] < PlayerRankEnd[i]) {
                    Hu3DMotionShiftSet(StageCharMdlId[ToueiPlayerOrder[i]], StageCharMotId[ToueiPlayerOrder[i]][2], 0.0f, 8.0f, 0);
                    motF[ToueiPlayerOrder[i]] = 1;
                }
                HuSprBankSet(RankSprGrpId, i, PlayerRankEnd[PlayerOrder[i]]);
            }
            sorted = 1;
        }
        for (i = num = 0; i < 4; i++) {
            if (sorted != 0 && motF[i] != 0 && Result_CharMotEnd(i) != 0) {
                Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][0], 0.0f, 8.0f, 0x40000001);
                motF[i] = 0;
            }
            num += motF[i];
        }
        if (sorted == 0 || num > 0) {
            HuPrcVSleep();
            continue;
        }
        break;
    }
    Result_ReqSort = 1;
}

void Result_SetScoreSprNum(s16 grpId, s16 num)
{
    s16 digit;
    s16 i;

    if (num > 999) {
        num = 999;
    }
    digit = 0;
    HuSprBankSet(grpId, digit, 10);
    HuSprAttrReset(grpId, digit, 4);
    digit++;
    i = num / 100;
    if (i != 0) {
        HuSprBankSet(grpId, digit, i);
        HuSprAttrReset(grpId, digit, 4);
        digit++;
    }
    num -= i * 100;
    i = num / 10;
    if (i != 0 || digit == 2) {
        HuSprBankSet(grpId, digit, i);
        HuSprAttrReset(grpId, digit, 4);
        digit++;
    }
    num -= i * 10;
    HuSprBankSet(grpId, digit, num);
    HuSprAttrReset(grpId, digit, 4);
    digit++;
    for (i = digit; i < 4; i++) {
        HuSprAttrSet(grpId, i, 4);
    }
}

void Result_SetBonusSprNum(s16 grpId, s16 num)
{
    s16 digit;
    s16 i;

    if (num > 999) {
        num = 999;
    }
    digit = 1;
    HuSprBankSet(grpId, digit, 10);
    HuSprAttrReset(grpId, digit, 4);
    digit++;
    i = num / 100;
    if (i != 0) {
        HuSprBankSet(grpId, digit, i);
        HuSprAttrReset(grpId, digit, 4);
        digit++;
    }
    num -= i * 100;
    i = num / 10;
    if (i != 0 || digit == 3) {
        HuSprBankSet(grpId, digit, i);
        HuSprAttrReset(grpId, digit, 4);
        digit++;
    }
    num -= i * 10;
    HuSprBankSet(grpId, digit, num);
    HuSprAttrReset(grpId, digit, 4);
    digit++;
    for (i = digit; i < 5; i++) {
        HuSprAttrSet(grpId, i, 4);
    }
}

void Result_SetupPlayer(void)
{
    s16 i;
    s16 j;
    s16 tmp;

    for (i = 0; i < 4; i++) {
        PlayerRank[i] = MBPlayerRankGet(i);
        PlayerOrder[i] = i;
    }
    for (j = 1; j < 4; j++) {
        for (i = 0; i < 4 - j; i++) {
            if (PlayerRank[i] > PlayerRank[i + 1]) {
                tmp = PlayerRank[i];
                PlayerRank[i] = PlayerRank[i + 1];
                PlayerRank[i + 1] = tmp;
                tmp = PlayerOrder[i];
                PlayerOrder[i] = PlayerOrder[i + 1];
                PlayerOrder[i + 1] = tmp;
            }
        }
    }
}

void Result_BgRead(void)
{
    s32 status;

    if (_CheckFlag(FLAG_GROUP_COMMON | 0x0) == 0) {
        Result_BgReadEndF = 1;
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
#ifdef TARGET_PC /* three boards only: for the others the original asked for the directory number that lay behind the table */
    status = (GwSystem.boardNo < 3) ? HuDataDirReadAsync(MBDataDir[GwSystem.boardNo]) : -1;
#else
    status = HuDataDirReadAsync(MBDataDir[GwSystem.boardNo]);
#endif
    if (status != -1) {
        while (HuDataGetAsyncStat(status) == 0) {
            HuPrcVSleep();
        }
    }
    Result_BgReadEndF = 1;
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void Result_AddBonusCoin(void)
{
    s16 add = 0;
    s16 teamPlayer[2] = { -1, -1 };
    s16 teamCoin[2] = { 0, 0 };
    s16 coin[5];
    s16 rankTemp[4];
    s16 rank[4];
    s16 order[4];
    s16 tmp;
    s16 randPlayer;
    s16 n;
    s16 cnt;
    s16 j;
    s16 i;

    for (i = 0; i < 5; i++) {
        coin[i] = 0;
    }
    if (mgDataTbl[GwSystem.mgNo].type == 3) {
        for (i = 0; i < 4; i++) {
            for (j = cnt = 0; j < 4; j++) {
                if (i != j && GWMgCoinBonusGet(i) > GWMgCoinBonusGet(j)) {
                    cnt++;
                }
            }
            rankTemp[i] = cnt;
            rank[i] = cnt;
            order[i] = i;
        }
        for (n = 1; n < 4; n++) {
            for (i = 0; i < 4 - n; i++) {
                if (rank[i] > rank[i + 1]) {
                    tmp = rank[i];
                    rank[i] = rank[i + 1];
                    rank[i + 1] = tmp;
                    tmp = order[i];
                    order[i] = order[i + 1];
                    order[i + 1] = tmp;
                }
            }
        }
        for (i = 0; i < 4; i++) {
            if (Result_RandomCoinPlayer == i) {
                randPlayer = order[i];
            }
        }
        Result_GetCoin(coin);
        if ((s32)GwSystem.teamF != 0) {
            for (i = 0; i < 4; i++) {
                add = coin[rankTemp[i]];
                if (randPlayer == i) {
                    add += coin[4];
                }
                teamCoin[GwPlayer[i].grp] += add;
            }
            for (i = 0; i < 2; i++) {
                if (teamPlayer[i] == -1) {
                    for (j = 0; j < 4; j++) {
                        if (i == GwPlayer[j].grp) {
                            teamPlayer[i] = j;
                            break;
                        }
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                GWPlayerCoinAdd(teamPlayer[i], teamCoin[i]);
                GwPlayer[teamPlayer[i]].coinTotalMg += teamCoin[i];
                if (GwPlayer[teamPlayer[i]].coinTotalMg > 9999) {
                    GwPlayer[teamPlayer[i]].coinTotalMg = 9999;
                }
            }
            for (i = 0; i < 4; i++) {
                if (_CheckFlag(FLAG_GROUP_COMMON | 0xF) == 0) {
                    GwPlayer[i].mgCoinBonus = 0;
                }
                GwPlayer[i].mgCoin = 0;
            }
            return;
        }
        for (i = 0; i < 4; i++) {
            add = coin[rankTemp[i]];
            if (randPlayer == i) {
                add += coin[4];
            }
            GWPlayerCoinAdd(i, add);
            if (_CheckFlag(FLAG_GROUP_COMMON | 0xF) == 0) {
                GwPlayer[i].mgCoinBonus = 0;
            }
            GwPlayer[i].mgCoin = 0;
            GwPlayer[i].coinTotalMg += add;
            if (GwPlayer[i].coinTotalMg > 9999) {
                GwPlayer[i].coinTotalMg = 9999;
            }
        }
        return;
    }
    Result_GetCoin(coin);
    if ((s32)GwSystem.teamF != 0) {
        for (i = 0; i < 4; i++) {
            teamCoin[GwPlayer[i].grp] += coin[i];
        }
        for (i = 0; i < 2; i++) {
            if (teamPlayer[i] == -1) {
                for (j = 0; j < 4; j++) {
                    if (i == GwPlayer[j].grp) {
                        teamPlayer[i] = j;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 2; i++) {
            GWPlayerCoinAdd(teamPlayer[i], teamCoin[i]);
            GwPlayer[teamPlayer[i]].coinTotalMg += teamCoin[i];
            if (GwPlayer[teamPlayer[i]].coinTotalMg > 9999) {
                GwPlayer[teamPlayer[i]].coinTotalMg = 9999;
            }
        }
        for (i = 0; i < 4; i++) {
            if (_CheckFlag(FLAG_GROUP_COMMON | 0xF) == 0) {
                GwPlayer[i].mgCoinBonus = 0;
            }
            GwPlayer[i].mgCoin = 0;
        }
        return;
    }
    for (i = 0; i < 4; i++) {
        GWPlayerCoinAdd(i, coin[i]);
        if (_CheckFlag(FLAG_GROUP_COMMON | 0xF) == 0) {
            GwPlayer[i].mgCoinBonus = 0;
        }
        GwPlayer[i].mgCoin = 0;
        GwPlayer[i].coinTotalMg += coin[i];
        if (GwPlayer[i].coinTotalMg > 9999) {
            GwPlayer[i].coinTotalMg = 9999;
        }
    }
}

void Result_GetCoin(s16 *coin)
{
    float ratio[4];
    s16 bonus[4];
    s16 rank[4];
    s16 i;
    s16 j;
    u32 total;
    u32 sum;
    s16 tmp;
    u32 amount;
    s16 mgType;

    mgType = mgDataTbl[GwSystem.mgNo].type;
    switch (mgType) {
        case 3:
        for (i = total = 0; i < 4; i++) {
            total += GWPlayerCoinBattleGet(i);
        }
        bonus[0] = bonus[1] = bonus[2] = bonus[3] = 0;
        rank[0] = rank[1] = rank[2] = rank[3] = 0;
        for (i = 0; i < 4; i++) {
            bonus[i] = GWMgCoinBonusGet(i);
        }
        for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 4; j++) {
                if (bonus[i] > bonus[j]) {
                    tmp = bonus[i];
                    bonus[i] = bonus[j];
                    bonus[j] = tmp;
                }
            }
        }
        rank[0] = 0;
        tmp = 0;
        for (i = 1; i < 4; i++) {
            if (bonus[i] != bonus[i - 1]) {
                tmp++;
            }
            rank[i] = tmp;
        }
        ratio[0] = ratio[1] = ratio[2] = ratio[3] = 0.0f;
        if (rank[0] == 0 && rank[1] == 1 && rank[2] == 2 && rank[3] == 3) {
            ratio[0] = 0.7f;
            ratio[1] = 0.3f;
        } else if (rank[0] == 0 && rank[1] == 0 && rank[2] == 1 && rank[3] == 2) {
            ratio[0] = 0.5f;
            ratio[1] = 0.5f;
        } else if (rank[0] == 0 && rank[1] == 0 && rank[2] == 1 && rank[3] == 1) {
            ratio[0] = 0.5f;
            ratio[1] = 0.5f;
        } else if (rank[0] == 0 && rank[1] == 0 && rank[2] == 0 && rank[3] == 1) {
            ratio[0] = 0.3f;
            ratio[1] = 0.3f;
            ratio[2] = 0.3f;
        } else if (rank[0] == 0 && rank[1] == 1 && rank[2] == 1 && rank[3] == 2) {
            ratio[0] = 0.6f;
            ratio[1] = 0.2f;
            ratio[2] = 0.2f;
        } else if (rank[0] == 0 && rank[1] == 1 && rank[2] == 1 && rank[3] == 1) {
            ratio[0] = 0.7f;
            ratio[1] = 0.1f;
            ratio[2] = 0.1f;
            ratio[3] = 0.1f;
        } else if (rank[0] == 0 && rank[1] == 1 && rank[2] == 2 && rank[3] == 2) {
            ratio[0] = 0.7f;
            ratio[1] = 0.3f;
        } else if (rank[0] == 0 && rank[1] == 0 && rank[2] == 0 && rank[3] == 0) {
            ratio[0] = 0.25f;
            ratio[1] = 0.25f;
            ratio[2] = 0.25f;
            ratio[3] = 0.25f;
        }
        for (i = sum = 0; i < 4; i++) {
            amount = total * ratio[i];
            coin[i] = amount;
            sum += amount;
        }
        if (sum < total) {
            coin[4] = total - sum;
        } else {
            coin[4] = 0;
        }
            break;
        default:
            for (i = 0; i < 4; i++) {
                coin[i] = GWMgCoinBonusGet(i) + GWMgCoinGet(i);
            }
            break;
    }
}

s32 Result_CharMotEnd(s16 no)
{
    if (Hu3DMotionShiftIDGet(StageCharMdlId[no]) == -1 && Hu3DMotionEndCheck(StageCharMdlId[no]) != 0) {
        return 1;
    }
    return 0;
}

// NONMATCHING: value register (r5 vs r0) differs; behaviour identical (u16 store)
void Result_BoardSave(void)
{
    s16 i;
    s16 turn;

    turn = GwSystem.turnNo;
    for (i = 0; i < 4; i++) {
        GwPlayer[i].starStat[turn - 1] = (u16)GwPlayer[i].star;
        GwPlayer[i].coinStat[turn - 1] = (u16)GwPlayer[i].coin;
    }
#ifdef TARGET_PC
    if (mp5net_game_turn_boundary()) {   // port/net/mp5net_game.c: heals a multiplayer desync (or redirects survivors on rejoin; no-op offline)
        return;
    }
#endif
    SLSaveBoardTurnExec();
    if (SLSaveFlagGet() == 0) {
        GwSystem.saveMode = 1;
    }
}

void Result_Debug(void)
{
    s16 coin[5];
    s16 rank[4];
    s16 total;
    s32 i;

    if (mgDataTbl[GwSystem.mgNo].type != 3) {
        OSReport("\n");
        OSReport("--------------Result BonusCoin-------------- \n");
        for (i = 0; i < 4; i++) {
            coin[i] = GWMgCoinBonusGet(i) + GWMgCoinGet(i);
            OSReport("Player=%d  BonusCoin=%d \n", i, coin[i]);
        }
        OSReport("-------------------------------------------- \n");
        OSReport("\n");
        return;
    }
    OSReport("\n");
    OSReport("--------------BATTLE_MINIGAME------------- \n");
    OSReport("--------------Result GetCoin-------------- \n");
    Result_GetCoin(coin);
    for (i = total = 0; i < 5; i++) {
        total += coin[i];
    }
    OSReport("TotalCoin=%d \n", total);
    for (i = 0; i < 4; i++) {
        rank[i] = GWMgCoinBonusGet(i);
        OSReport("Player=%d  Rank=%d  GetCoin=%d \n", i, rank[i], coin[rank[i]]);
    }
    OSReport("RandomCoin=%d \n", coin[4]);
    OSReport("-------------------------------------------- \n");
    OSReport("\n");
}

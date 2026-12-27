#define _MATH_H
#include "REL/resultDll.h"
#include "game/sprite.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/charman.h"
double sin(double);
double cos(double);
#define M_PI 3.14159265358979323846

void Result_BattleCoinMdlMain(void);
void Result_BattleCreate(void);
void Result_BattleStart(void);
void Result_BattleAddCoin(void);
void Result_BattleAddRandomCoin(void);
void Result_BattleShowBonus(void);
void Result_BattleSetupPlayer(void);

StageModel Result_BattleModel[] = {
    { RESULT_DATA(0x18), 0x40000001, 0, -1, -1, 0, 2, { 288, 240, 2500 }, { 0, 0, 0 }, { 1, 1, 1 } },
    { RESULT_DATA(0x1F), 0x40000001, 0, -1, -1, 0, 1, { 300, 800, 1600 }, { 0, 0, 0 }, { 1, 2, 2 } },
    { -1, 0, 0, -1, -1, -1, 0, { 0, 0, 0 }, { 0, 0, 0 }, { 1, 1, 1 } },
};

StageSprite Result_BattleSprite[] = {
    { RESULT_DATA(6), 0, 10, 288, 70, { 255, 255, 255, 255 } },
    { RESULT_DATA(12), 0, 20, 108, -1050, { 255, 255, 255, 255 } },
    { RESULT_DATA(12), 0, 20, 228, -850, { 255, 255, 255, 255 } },
    { RESULT_DATA(12), 0, 20, 348, -550, { 255, 255, 255, 255 } },
    { RESULT_DATA(12), 0, 20, 468, -250, { 255, 255, 255, 255 } },
    { 0, 0, 0, 0, 0, { 0, 0, 0, 0 } },
};

static s16 RankPosTbl[8] = { 108, -1170, 228, -970, 348, -670, 468, -370 };
static s16 BonusPosTbl[8] = { 93, 300, 213, 300, 333, 300, 453, 300 };
static Vec ToueiPosTbl[4] = {
    { 105, -1110, 1600 },
    { 227, -910, 1600 },
    { 347, -610, 1600 },
    { 467, -310, 1600 },
};
static Vec ToueiRotTbl[4] = {
    { 0, 5, 0 },
    { 0, 1, 0 },
    { 0, -5, 0 },
    { 0, -10, 0 },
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
static Vec CoinBagPosTbl[4] = {
    { 108, 220, 1600 },
    { 228, 220, 1600 },
    { 348, 220, 1600 },
    { 468, 220, 1600 },
};
static Vec GuideEndPos = { 926, 220, 1600 };
static Vec CoinBagScaleTbl[4] = {
    { 0.8f, 0.8f, 0.8f },
    { 0.6f, 0.6f, 0.6f },
    { 0.5f, 0.5f, 0.5f },
    { 0.5f, 0.5f, 0.5f },
};
static float CoinMaxPosYTbl[4] = { 310, 330, 360, 360 };
static Vec BonusSprPosTbl[4] = {
    { 12, -25, 0 },
    { 28, -25, 0 },
    { 44, -25, 0 },
    { 60, -25, 0 },
};
static float CoinDropPosXTbl[4] = { 108, 228, 348, 468 };
static Vec CoinStartPosTbl[4] = {
    { 108, -100, 1600 },
    { 228, -100, 1600 },
    { 348, -100, 1600 },
    { 468, -100, 1600 },
};
static float CoinRandomPosXTbl[4] = { 108, 228, 348, 468 };

static s32 BattleSkipF;
static float GuideSpeed;
s16 lbl_1_bss_520;
static s16 GuideMdlId;
static float CoinYAccel[256];
static float CoinYSpeed[256];
static float CoinRotYSpeed[4][256];
static s16 CoinMdlId[256];
static s16 CoinBagFlatMdlId[4];
static s16 CoinBagMdlId[6];
static s16 BattleCoin[5];
static s16 BattleCharNo[4];
static s16 BonusSprId[4][5];
static s16 BonusSprGrpId[4];
s16 lbl_1_bss_1F7A;
static s16 BattleRank[4];
static s16 BattlePlayerNo[4];
static s16 RankSprGrpId;
static ANIMDATA *RankAnimP;

void Result_BattleMain(void)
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
        BattleSkipF = 1;
    } else {
        BattleSkipF = 0;
    }
    Result_BattleCreate();
    HuPrcChildCreate(Result_BattleCoinMdlMain, 100, 0x2000, 0, proc);
    WipeCreate(1, 0, 20);
    HuAudSStreamPlay(91);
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
    Result_BattleStart();
    Result_BattleAddCoin();
    Result_BattleAddRandomCoin();
    Result_BattleShowBonus();
    Result_AddBonusCoin();
    winId = HuWinCreate(-10000.0f, 400.0f, 320, 40, 0);
    HuWinMesSpeedSet(winId, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinPriSet(winId, 5);
    HuWinAttrSet(winId, 0x800);
    if (BattleSkipF == 0) {
        HuWinMesSet(winId, 0x2000D);
    }
    HuPrcSleep(4);
    while (1) {
        if (BattleSkipF != 0) {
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

void Result_BattleCoinMdlMain(void)
{
    Vec temp;
    s16 i;
    temp.z = 0.0f;
    temp.y = 0.0f;
    temp.x = 0.0f;
    while (1) {
        if (BattleSkipF != 0) {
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
        HuPrcVSleep();
    }
}

void Result_BattleCreate(void)
{
    Vec pos;
    Vec flatPos;
    ANIMDATA *numAnim;
    ANIMDATA *bonusAnim;
    s16 charNo;
    s16 i;
    s16 j;

    StageSpriteCreate(Result_BattleSprite);
    StageModelCreate(Result_BattleModel);
    Hu3DMotionSpeedSet(StageMdlId[0], 0.5f);
    espTPLvlSet(StageSprId[0], 0.3f);
    for (i = 1; i < 5; i++) {
        espScaleSet(StageSprId[i], 0.9f, 0.9f);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            CoinBagMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x12), HU_MEMNUM_OVL, HEAP_MODEL));
        } else if (i == 3 || i == 2) {
            CoinBagMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x12), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            CoinBagMdlId[i] = Hu3DModelLink(CoinBagMdlId[0]);
        }
        Hu3D2Dto3D((HuVecF *)&CoinBagPosTbl[i], 4, (HuVecF *)&pos);
        Hu3DModelScaleSet(CoinBagMdlId[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(CoinBagMdlId[i], 2);
        Hu3DModelPosSetV(CoinBagMdlId[i], &pos);
        Hu3DModelCameraSet(CoinBagMdlId[i], 4);
        Hu3DModelAttrSet(CoinBagMdlId[i], 0x40000082);
    }
    CoinBagFlatMdlId[0] = CoinBagFlatMdlId[1] = -1;
    for (i = 2; i < 4; i++) {
        CoinBagFlatMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x15), HU_MEMNUM_OVL, HEAP_MODEL));
        flatPos = CoinBagPosTbl[i];
        flatPos.y = 390.0f;
        Hu3D2Dto3D((HuVecF *)&flatPos, 4, (HuVecF *)&pos);
        Hu3DModelPosSetV(CoinBagFlatMdlId[i], &pos);
        Hu3DModelScaleSet(CoinBagFlatMdlId[i], CoinBagScaleTbl[i].x, CoinBagScaleTbl[i].y, CoinBagScaleTbl[i].z);
        Hu3DModelLayerSet(CoinBagFlatMdlId[i], 2);
        Hu3DModelCameraSet(CoinBagFlatMdlId[i], 4);
        Hu3DModelAttrSet(CoinBagFlatMdlId[i], 1);
        Hu3DModelAttrSet(CoinBagFlatMdlId[i], 0x40000082);
    }
    numAnim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(3), HU_MEMNUM_OVL, HEAP_MODEL));
    bonusAnim = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(8), HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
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
    Result_BattleSetupPlayer();
    RankAnimP = HuSprAnimRead(HuDataSelHeapReadNum(RESULT_DATA(5), HU_MEMNUM_OVL, HEAP_MODEL));
    RankSprGrpId = HuSprGrpCreate(4);
    for (i = 0; i < 4; i++) {
        HuSprGrpMemberSet(RankSprGrpId, i, HuSprCreate(RankAnimP, i, 0));
        HuSprPosSet(RankSprGrpId, i, RankPosTbl[i * 2], RankPosTbl[i * 2 + 1]);
        HuSprPriSet(RankSprGrpId, i, 15);
        HuSprBankSet(RankSprGrpId, i, BattleRank[i]);
    }
    HuSprGrpDrawNoSet(RankSprGrpId, 64);
    HuSprExecLayerCameraSet(64, 2, 1);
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
        Hu3DModelRotSetV(StageToueiMdlId[i], &ToueiRotTbl[i]);
        BattleCharNo[i] = GwPlayerConf[BattlePlayerNo[i]].charNo;
        charNo = BattleCharNo[i] * 4;
        StageCharMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(charNo + RESULT_DATA(0x20), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][0] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x21), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][1] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x22), HU_MEMNUM_OVL, HEAP_MODEL));
        StageCharMotId[i][2] = Hu3DJointMotion(StageCharMdlId[i], HuDataSelHeapReadNum(charNo + RESULT_DATA(0x23), HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3D2Dto3D((HuVecF *)&ToueiCharPosTbl[i], 1, (HuVecF *)&pos);
        Hu3DMotionSet(StageCharMdlId[i], StageCharMotId[i][0]);
        Hu3DModelScaleSet(StageCharMdlId[i], ToueiCharScaleTbl[BattleCharNo[i]].x, ToueiCharScaleTbl[BattleCharNo[i]].y, ToueiCharScaleTbl[BattleCharNo[i]].z);
        Hu3DModelLayerSet(StageCharMdlId[i], 0);
        Hu3DModelPosSetV(StageCharMdlId[i], &pos);
        Hu3DModelAttrSet(StageCharMdlId[i], 0x40000001);
        Hu3DModelCameraSet(StageCharMdlId[i], 1);
    }
    ToueiDispInit(BattleCharNo);
    for (i = 0; i < 256; i++) {
        if (i == 0) {
            CoinMdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x17), HU_MEMNUM_OVL, HEAP_MODEL));
        } else {
            CoinMdlId[i] = Hu3DModelLink(CoinMdlId[0]);
        }
        Hu3DModelAttrSet(CoinMdlId[i], 1);
        Hu3DModelCameraSet(CoinMdlId[i], 4);
        Hu3DModelLayerSet(CoinMdlId[i], 1);
        CoinYAccel[i] = 0.001f;
        Hu3DModelScaleSet(CoinMdlId[i], 0.5f, 0.5f, 0.5f);
        CoinYSpeed[i] = 0.0f;
    }
    GuideMdlId = Hu3DModelCreate(HuDataSelHeapReadNum(RESULT_DATA(0x55), HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(GuideMdlId, 0x40000001);
    Hu3DModelCameraSet(GuideMdlId, 4);
    Hu3D2Dto3D((HuVecF *)&GuideEndPos, 4, (HuVecF *)&pos);
    Hu3DModelPosSetV(GuideMdlId, &pos);
    Hu3DModelLayerSet(GuideMdlId, 1);
    Hu3DModelScaleSet(GuideMdlId, 0.8f, 0.8f, 0.8f);
    Result_GetCoin(BattleCoin);
}

void Result_BattleStart(void)
{
    Vec pos;
    float scale[4];
    s32 flatShown[4];
    s32 started[4];
    HU3DMODEL *modelP;
    HUSPRITE *sprP;
    HUSPRGRP *grpP;
    float tpLvl;
    double speedMul;
    float speedF;
    s16 grpId;
    s16 i;
    s32 done;

    tpLvl = 0.3f;
    done = 0;
    for (i = 0; i < 4; i++) {
        started[i] = 0;
        scale[i] = 0.0f;
        flatShown[i] = 0;
    }
    while (1) {
        if (Result_FastF != 0) {
            speedMul = 1.5;
        } else {
            speedMul = 1.0;
        }
        speedF = speedMul;
        GuideSpeed = 10.0f * speedF;
        modelP = &Hu3DData[GuideMdlId];
        Hu3D3Dto2D(&modelP->pos, 4, &pos);
        pos.x = pos.x - 0.7f * GuideSpeed;
        for (i = 3; i > -1; i--) {
            if (started[i] == 0) {
                if (pos.x <= CoinDropPosXTbl[i]) {
                    started[i] = 1;
                }
            }
        }
        if (pos.x <= -200.0f) {
            done = 1;
        }
        pos.z = 1600.0f;
        Hu3D2Dto3D(&pos, 4, &modelP->pos);
        for (i = 0; i < 4; i++) {
            if (started[i] != 0) {
                modelP = &Hu3DData[CoinBagMdlId[i]];
                scale[i] += 0.05f;
                if (scale[i] >= CoinBagScaleTbl[BattleRank[i]].x) {
                    scale[i] = CoinBagScaleTbl[BattleRank[i]].x;
                }
                Hu3DModelScaleSet(CoinBagMdlId[i], scale[i], scale[i], scale[i]);
                Hu3D3Dto2D(&modelP->pos, 4, &pos);
                pos.y += 0.5f * GuideSpeed;
                if (pos.y > 390.0f) {
                    pos.y = 390.0f;
                    if ((BattleRank[i] == 2 || BattleRank[i] == 3) && flatShown[i] == 0) {
                        Hu3DModelAttrReset(CoinBagMdlId[i], 0x40000082);
                        flatShown[i] = 1;
                    }
                }
                pos.z = 1600.0f;
                Hu3D2Dto3D(&pos, 4, &modelP->pos);
            }
        }
        for (i = 0; i < 4; i++) {
            modelP = &Hu3DData[StageToueiMdlId[i]];
            Hu3D3Dto2D(&modelP->pos, 2, &pos);
            pos.y += GuideSpeed;
            if (pos.y > 190.0f) {
                pos.y = 190.0f;
            }
            pos.z = 1600.0f;
            Hu3D2Dto3D(&pos, 2, &modelP->pos);
        }
        for (i = 0; i < 4; i++) {
            grpP = &HuSprGrpData[RankSprGrpId];
            sprP = &HuSprData[grpP->sprId[i]];
            sprP->pos.y += GuideSpeed;
            if (sprP->pos.y > 130.0f) {
                sprP->pos.y = 130.0f;
            }
        }
        grpId = (s16)(s32)espGrpIDGet();
        for (i = 1; i < 5; i++) {
            grpP = &HuSprGrpData[grpId];
            sprP = &HuSprData[grpP->sprId[i]];
            sprP->pos.y += GuideSpeed;
            if (sprP->pos.y > 250.0f) {
                sprP->pos.y = 250.0f;
            }
        }
        if (done != 0) {
            while (1) {
                tpLvl += 0.03f;
                if (tpLvl >= 1.0f) {
                    espTPLvlSet(StageSprId[0], 1.0f);
                    return;
                }
                espTPLvlSet(StageSprId[0], tpLvl);
                HuPrcVSleep();
            }
        }
        HuPrcVSleep();
    }
}

void Result_BattleAddCoin(void)
{
    s16 unused1[4][256];
    s16 unused2[4][256];
    s32 coinPlayer[256];
    float coinRotSpeed[256];
    Vec pos;
    Vec startPos;
    s32 spawned[4];
    s32 unusedCnt[4];
    s32 spawnTimer[4];
    s16 arrived[4];
    s32 temp10;
    s32 tempC;
    s32 temp8;
    HU3DMODEL *modelP;
    float speedF;
    double speedMul;
    s32 remain;
    s32 i;
    s32 j;
    s32 k;

    temp10 = 0;
    tempC = 0;
    temp8 = 0;
    remain = 0;
    for (i = 0; i < 4; i++) {
        remain += BattleCoin[i];
        spawned[i] = 0;
        unusedCnt[i] = 0;
        spawnTimer[i] = 0;
        arrived[i] = 0;
        for (j = 0; j < 256; j++) {
            unused1[i][j] = 0;
            unused2[i][j] = 0;
            CoinRotYSpeed[i][j] = 0.0f;
        }
    }
    while (1) {
        if (Result_FastF != 0) {
            speedMul = 1.5;
        } else {
            speedMul = 1.0;
        }
        speedF = speedMul;
        for (i = 0; i < 4; i++) {
            if (--spawnTimer[i] <= 0 && BattleCoin[i] > 0 && spawned[i] < BattleCoin[i]) {
                for (k = 0; k < 256; k++) {
                    if ((Hu3DModelAttrGet(CoinMdlId[k]) & 1) != 0) {
                        Hu3DModelAttrReset(CoinMdlId[k], 1);
                        Hu3D2Dto3D((HuVecF *)&CoinStartPosTbl[i], 2, (HuVecF *)&startPos);
                        Hu3DModelPosSetV(CoinMdlId[k], &startPos);
                        coinRotSpeed[k] = 5.0f;
                        CoinYSpeed[k] = 10.0f;
                        spawnTimer[i] = 6;
                        spawned[i]++;
                        coinPlayer[k] = i;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < 256; i++) {
            if ((Hu3DModelAttrGet(CoinMdlId[i]) & 1) == 0) {
                modelP = &Hu3DData[CoinMdlId[i]];
                Hu3D3Dto2D(&modelP->pos, 2, &pos);
                pos.y += speedF * CoinYSpeed[i];
                CoinYSpeed[i] += 0.002f * speedF;
                pos.z = 1600.0f;
                Hu3D2Dto3D(&pos, 2, &modelP->pos);
                modelP->rot.y += coinRotSpeed[i];
                if (pos.y >= CoinMaxPosYTbl[BattleRank[coinPlayer[i]]]) {
                    HuAudFXPlay(7);
                    if (BattleRank[coinPlayer[i]] == 3 && arrived[coinPlayer[i]] == 0) {
                        Hu3DModelAttrSet(CoinBagMdlId[coinPlayer[i]], 1);
                        Hu3DModelAttrReset(CoinBagFlatMdlId[coinPlayer[i]], 1);
                        Hu3DModelAttrReset(CoinBagFlatMdlId[coinPlayer[i]], 0x40000082);
                    }
                    if (BattleRank[coinPlayer[i]] == 2 && arrived[coinPlayer[i]] == 0) {
                        Hu3DModelAttrSet(CoinBagMdlId[coinPlayer[i]], 1);
                        Hu3DModelAttrReset(CoinBagFlatMdlId[coinPlayer[i]], 1);
                        Hu3DModelAttrReset(CoinBagFlatMdlId[coinPlayer[i]], 0x40000082);
                    }
                    CharEffectCoinGlowCreate(4, &modelP->pos);
                    Hu3DModelAttrSet(CoinMdlId[i], 1);
                    arrived[coinPlayer[i]]++;
                    remain--;
                }
            }
        }
        if (remain > 0) {
            HuPrcVSleep();
            continue;
        }
        break;
    }
    for (i = 0; i < 256; i++) {
        CoinYAccel[i] = 0.005f;
        Hu3DModelScaleSet(CoinMdlId[i], 0.5f, 0.5f, 0.5f);
        Hu3DModelAttrSet(CoinMdlId[i], 1);
        CoinYSpeed[i] = 0.0f;
    }
    HuPrcSleep(20);
}

void Result_BattleAddRandomCoin(void)
{
    s16 delay[256];
    Vec pos;
    Vec startPos;
    double speedMul;
    float speedF;
    s16 landed;
    HU3DMODEL *guideP;
    s32 coinNum;
    HU3DMODEL *modelP;
    s32 started;
    s32 done;
    s32 i;
    s32 j;

    coinNum = 0;
    landed = 0;
    started = 0;
    done = 0;
    for (i = 0; i < 256; i++) {
        delay[i] = 8;
    }
    while (1) {
        if (Result_FastF != 0) {
            speedMul = 1.5;
        } else {
            speedMul = 1.0;
        }
        speedF = speedMul;
        GuideSpeed = 10.0f * speedF;
        guideP = &Hu3DData[GuideMdlId];
        Hu3D3Dto2D(&guideP->pos, 2, &pos);
        pos.x = pos.x + 0.7f * GuideSpeed;
        pos.z = 1600.0f;
        Hu3D2Dto3D(&pos, 2, &guideP->pos);
        if (pos.x >= CoinRandomPosXTbl[Result_RandomCoinPlayer] - 0.07f * GuideSpeed && started == 0) {
            for (i = 0; i < BattleCoin[4]; i++) {
                for (j = 0; j < 256; j++) {
                    if ((Hu3DModelAttrGet(CoinMdlId[j]) & 1) != 0) {
                        Hu3DModelAttrReset(CoinMdlId[j], 1);
                        startPos = guideP->pos;
                        startPos.x -= 2.0f;
                        Hu3DModelPosSetV(CoinMdlId[j], &startPos);
                        CoinRotYSpeed[Result_RandomCoinPlayer][j] = 5.0f;
                        CoinYSpeed[j] = 2.0f;
                        coinNum++;
                        break;
                    }
                }
            }
            started = 1;
        }
        if (started != 0) {
            for (i = 0; i < 256; i++) {
                if ((Hu3DModelAttrGet(CoinMdlId[i]) & 1) == 0 && (i == 0 || (i != 0 && delay[i - 1] <= 0))) {
                    modelP = &Hu3DData[CoinMdlId[i]];
                    Hu3D3Dto2D(&modelP->pos, 2, &pos);
                    pos.y += CoinYSpeed[i];
                    CoinYSpeed[i] += 0.3f;
                    pos.z = 1600.0f;
                    Hu3D2Dto3D(&pos, 2, &modelP->pos);
                    modelP->rot.y += CoinRotYSpeed[Result_RandomCoinPlayer][i];
                    if (pos.y >= CoinMaxPosYTbl[BattleRank[Result_RandomCoinPlayer]]) {
                        HuAudFXPlay(7);
                        if (BattleRank[Result_RandomCoinPlayer] == 3 && landed == 0) {
                            Hu3DModelAttrSet(CoinBagMdlId[Result_RandomCoinPlayer], 1);
                            Hu3DModelAttrReset(CoinBagFlatMdlId[Result_RandomCoinPlayer], 1);
                            Hu3DModelAttrReset(CoinBagFlatMdlId[Result_RandomCoinPlayer], 0x40000082);
                        }
                        if (BattleRank[Result_RandomCoinPlayer] == 2 && landed == 0) {
                            Hu3DModelAttrSet(CoinBagMdlId[Result_RandomCoinPlayer], 1);
                            Hu3DModelAttrReset(CoinBagFlatMdlId[Result_RandomCoinPlayer], 1);
                            Hu3DModelAttrReset(CoinBagFlatMdlId[Result_RandomCoinPlayer], 0x40000082);
                        }
                        landed++;
                        CharEffectCoinGlowCreate(4, &modelP->pos);
                        Hu3DModelAttrSet(CoinMdlId[i], 1);
                        coinNum--;
                    }
                    delay[i]--;
                }
            }
            if (coinNum == 0 && pos.x > 776.0f) {
                done = 1;
            }
        }
        if (done == 0) {
            HuPrcVSleep();
            continue;
        }
        break;
    }
    HuPrcSleep(10);
}

void Result_BattleShowBonus(void)
{
    s32 unused[4];
    float scale;
    s16 total;
    s32 frames1;
    s32 frames2;
    s16 frames;
    s16 i;
    s16 j;
    s16 k;
    s16 done;

    for (i = 0; i < 4; i++) {
        if (Result_RandomCoinPlayer == i) {
            Result_SetBonusSprNum(BonusSprGrpId[i], BattleCoin[4] + BattleCoin[i]);
        } else {
            Result_SetBonusSprNum(BonusSprGrpId[i], BattleCoin[i]);
        }
        unused[i] = 0;
    }
    if (Result_FastF != 0) {
        frames1 = 3;
    } else {
        frames1 = 10;
    }
    frames = frames1;
    for (j = 0; j <= frames; j++) {
        scale = sin(M_PI * ((90.0 / frames) * j) / 180.0);
        for (i = 0; i < 4; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        HuSprGrpScaleSet(BonusSprGrpId[i], 1.0f, 1.0f);
    }
    if (Result_FastF == 0) {
        HuPrcSleep(15);
    }
    for (i = 0; i < 4; i++) {
        if (Result_RandomCoinPlayer == i) {
            total = BattleCoin[4] + BattleCoin[i];
        } else {
            total = BattleCoin[i];
        }
        if (total != 0) {
            Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][1], 0.0f, 8.0f, 0);
            PlayerFXPlay(BattlePlayerNo[i], 0x1F8);
        } else {
            Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][2], 0.0f, 8.0f, 0);
        }
    }
    while (1) {
        i = done = 0;
        for (; i < 4; i++) {
            if (Result_CharMotEnd(i) != 0) {
                done++;
            }
        }
        if (done >= 4) {
            for (i = 0; i < 4; i++) {
                Hu3DMotionShiftSet(StageCharMdlId[i], StageCharMotId[i][0], 0.0f, 8.0f, 0x40000001);
            }
            break;
        }
        HuPrcVSleep();
    }
    if (Result_FastF != 0) {
        frames2 = 3;
    } else {
        frames2 = 10;
    }
    frames = frames2;
    for (j = 0; j <= frames; j++) {
        scale = cos(M_PI * ((90.0 / frames) * j) / 180.0);
        for (i = 0; i < 4; i++) {
            HuSprGrpScaleSet(BonusSprGrpId[i], scale, scale);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        for (k = 0; k < 5; k++) {
            HuSprAttrSet(BonusSprGrpId[i], k, 4);
        }
    }
}

void Result_BattleSetupPlayer(void)
{
    s16 bonusA;
    s16 bonusB;
    s16 tmp;
    s16 rank;
    s16 pass;
    s16 j;
    s16 i;

    for (i = 0; i < 4; i++) {
        for (j = rank = 0; j < 4; j++) {
            if (i != j) {
                bonusA = GwPlayer[j].mgCoinBonus;
                bonusB = GwPlayer[i].mgCoinBonus;
                if (bonusB > bonusA) {
                    rank++;
                }
            }
        }
        BattleRank[i] = rank;
        BattlePlayerNo[i] = i;
    }
    for (pass = 1; pass < 4; pass++) {
        for (i = 0; i < 4 - pass; i++) {
            if (BattleRank[i] > BattleRank[i + 1]) {
                tmp = BattleRank[i];
                BattleRank[i] = BattleRank[i + 1];
                BattleRank[i + 1] = tmp;
                tmp = BattlePlayerNo[i];
                BattlePlayerNo[i] = BattlePlayerNo[i + 1];
                BattlePlayerNo[i + 1] = tmp;
            }
        }
    }
}

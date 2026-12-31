#ifdef TARGET_PC
#include "port/widescreen.h"
#ifdef TARGET_PC
#include "port/game_main.h"
#endif
#endif
// NOTE: math.h is deliberately not pulled in here: its inline sqrtf emits weak rodata that the
// original object does not contain. sin/cos are declared by hand instead.
#define _MATH_H
#define M_PI 3.141592653589793
double sin(double x);
double cos(double x);

#include "REL/partyresultdll.h"

// The original calls sprintf without a crclr, i.e. through a non-variadic prototype. stdio.h is
// pulled in with its variadic declaration renamed, and a fixed-argument one is declared instead.
#ifndef TARGET_PC
#define sprintf sprintf_variadicDecl
#include <stdio.h>
#undef sprintf
int sprintf(char *s, const char *format, s32 value);
#else
#include <stdio.h> // TARGET_PC: real variadic sprintf
#endif

// TODO(shared header): include/game/audio.h declares HuAudFXStop, HuAudSStreamPauseFadeOut,
// HuAudSStreamFadeOut, HuAudSStreamAllFadeOut and HuAudSStreamPause as void, but the original
// object copies their result (mr rX, r3) after the call, so they return int. Re-declared here.
// The pan argument is also passed without an extsh in the original, so HuAudFXPanning takes int.
#define HuAudFXStop HuAudFXStop_voidDecl
#define HuAudFXPanning HuAudFXPanning_s16Decl
#define HuAudSStreamPauseFadeOut HuAudSStreamPauseFadeOut_voidDecl
#define HuAudSStreamFadeOut HuAudSStreamFadeOut_voidDecl
#define HuAudSStreamAllFadeOut HuAudSStreamAllFadeOut_voidDecl
#define HuAudSStreamPause HuAudSStreamPause_voidDecl
#include "game/audio.h"
#undef HuAudFXStop
#undef HuAudFXPanning
#undef HuAudSStreamPauseFadeOut
#undef HuAudSStreamFadeOut
#undef HuAudSStreamAllFadeOut
#undef HuAudSStreamPause
int HuAudFXStop(int seNo);
int HuAudFXPanning(int seNo, int pan);
int HuAudSStreamPauseFadeOut(s16 streamNo, BOOL pause, s32 speed);
int HuAudSStreamFadeOut(int streamNo, s32 speed);
int HuAudSStreamAllFadeOut(s32 speed);
int HuAudSStreamPause(s16 streamNo, BOOL pause);
#include "game/data.h"
#include "game/charman.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/main.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "datadir_enum.h"
#include "humath.h"
#include "stdio.h"
#include "string.h"

#define PRES_DATA(n) (DATA_partyresult + (n))
#define PRES_READ(n) HuDataSelHeapReadNum(PRES_DATA(n), HU_MEMNUM_OVL, HEAP_MODEL)

void PResResultKill(void);
void PResResultFinal(void);
void PResResultFinalTeam(void);
s32 PResResultTie(void);
void PResResultWinnerExec(f32 height, s16 winner0, s16 winner1);
s32 PResResultOrderGet(s16 *order, s16 *charOrder, s16 *rank);
s32 PResResultTeamOrderGet(s16 *order);

static void TeamNameMain(void);
static void TeamNamePosUpdate(void);
static void DispStatTotal(void);
static void StatNumSet(s16 playerNo, s16 num);
static void ResultBonusExec(s16 no);
static void BlockPlayerProc(void);
static void BlockProc(void);
static void BonusFadeCreate(s16 mdlId, s16 type, Vec *pos);
static void BonusFadeFbCopy(s16 layerNo);
static void BonusFadeEffHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void BGFilter(s16 layerNo);
static void PlayerHover(void);
static void ResultCharFXUpdate(s16 no);
static s32 ResultCharFXPlay(s16 no, s16 mode);

static OMCAMERAVIEW MainResultView = { { 0.0f, 120.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1240.0f };
static OMCAMERAVIEW FinalResultView = { { 45.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 960.0f };
static Vec GuideCenterPos = { 0.0f, 120.0f, 700.0f };
static Vec GuideLeftPos = { -320.0f, 50.0f, 0.0f };
static Vec PlayerPosTbl[4] = {
    { -180.0f, -70.0f, 0.0f },
    { -30.0f, -70.0f, 0.0f },
    { 120.0f, -70.0f, 0.0f },
    { 270.0f, -70.0f, 0.0f },
};
static HU3DPARMANPARAM StarEffParManParam = {
    100,
    0,
    1.0f,
    25.0f,
    30.0f,
    { 0.0f, -0.03f, 0.0f },
    1.0f,
    1.0f,
    50.0f,
    0.98f,
    4,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xEB, 0x5A, 0x8C, 0xFF },
        { 0x8C, 0xB4, 0xFF, 0xFF },
        { 0x46, 0xF0, 0x9B, 0xFF },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xEB, 0x5A, 0x8C, 0 },
        { 0x8C, 0xB4, 0xFF, 0 },
        { 0x46, 0xF0, 0x9B, 0 },
    },
};

static s16 BonusFadeMode;
static s16 BGFadeTime;
static u8 CharFXVol[13];
static u8 CharFXPan[13];
static s16 BonusFadeSize[4];
static void *BonusFadeAddr;
static s32 BlockSeNo[4];
static s32 BlockMode;
static s16 BlockPlayerMode[4];
static s16 BlockResult[10];
static s16 BlockNum;
static HUPROCESS *PlayerHoverProc;
static HUPROCESS *TeamNameProc;
static s32 TeamNameFadeF;
static ANIMDATA *CircleAnimP;
static ANIMDATA *DustAnimP;
static s16 TeamNameWinId[2];
static s16 StarEffAnimP[4];
static s16 WinnerSprGrpId;
static s16 MessWinId;
static s16 NumberMdlId[4][10];
static s16 BlockMdlId[4];
static s16 BonusStarMdlId[3];
static s16 StarMdlId;
static s16 PlayerCoinMdlId[4];
static s16 PlayerStarMdlId[4];
static s16 PlayerNumAnimId[4][4];
static s16 PlayerNumMdlId[4][4];
static s16 GuideMotId[10];
static s16 GuideMdlId;
static s16 StageMdlId;

void PResResultCreate(void)
{
    ANIMDATA *anim;
    f32 x;
    s16 modelId;
    s16 i;
    s16 j;
    s16 grpId;
    s16 sprId;
    s16 parManId;
    s16 charNo;
    HU3DMODEL *modelP;

    modelId = Hu3DModelCreate(PRES_READ(3));
    StageMdlId = modelId;
    Hu3DModelScaleSet(modelId, 1.0f, 1.0f, 3.0f);
    Hu3DModelAttrSet(modelId, 0x40000001);
    Hu3DModelCameraSet(modelId, 4);
    Hu3DModelLayerSet(modelId, 0);
    GuideMdlId = Hu3DModelCreate(PRES_READ(0xB));
    Hu3DModelCameraSet(GuideMdlId, 4);
    Hu3DModelLayerSet(GuideMdlId, 1);
    GuideMotId[0] = Hu3DJointMotion(GuideMdlId, PRES_READ(0xC));
    GuideMotId[1] = Hu3DJointMotion(GuideMdlId, PRES_READ(0xD));
    GuideMotId[2] = Hu3DJointMotion(GuideMdlId, PRES_READ(0xE));
    Hu3DMotionSet(GuideMdlId, GuideMotId[0]);
    Hu3DModelAttrSet(GuideMdlId, 0x40000001);
    Hu3DModelPosSetV(GuideMdlId, &GuideCenterPos);
    if (PResTeamF != 0) {
        x = -180.0f;
        for (i = 0; i < 4; i++) {
            PlayerPosTbl[i].x = x;
            PlayerPosTbl[i].y = -70.0f;
            PlayerPosTbl[i].z = 0.0f;
            x += 130.0f;
            if (i == 1) {
                x += 80.0f;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        modelId = PResPlayerModelId[i];
        charNo = PResCharNo[i];
        CharMotionSet(charNo, PResPlayerMotion[i].motion[0]);
        Hu3DModelAttrSet(modelId, 0x40000001);
        Hu3DModelCameraSet(modelId, 4);
        Hu3DModelScaleSet(modelId, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(modelId, 1);
        modelP = &Hu3DData[modelId];
        PSMTXTrans(modelP->mtx, 0.0f, 70.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            modelId = Hu3DModelCreate(PRES_READ(4));
            PlayerStarMdlId[i] = modelId;
        } else {
            PlayerStarMdlId[i] = Hu3DModelLink(modelId);
        }
        Hu3DModelCameraSet(PlayerStarMdlId[i], 4);
        Hu3DModelAttrSet(PlayerStarMdlId[i], 1);
        Hu3DModelLayerSet(PlayerStarMdlId[i], 1);
    }
    StarMdlId = Hu3DModelCreate(PRES_READ(5));
    Hu3DModelAttrSet(StarMdlId, 1);
    Hu3DModelAttrSet(StarMdlId, 0x40000003);
    Hu3DMotionAttrSet(Hu3DMotionIDGet(StarMdlId), 1);
    Hu3DModelLayerSet(StarMdlId, 1);
    Hu3DModelCameraSet(StarMdlId, 4);
    for (i = 0; i < 4; i++) {
        if (i == 0) {
            modelId = Hu3DModelCreate(PRES_READ(6));
            PlayerCoinMdlId[i] = modelId;
        } else {
            PlayerCoinMdlId[i] = Hu3DModelLink(modelId);
        }
        Hu3DModelCameraSet(PlayerCoinMdlId[i], 4);
        Hu3DModelAttrSet(PlayerCoinMdlId[i], 1);
        Hu3DModelLayerSet(PlayerCoinMdlId[i], 1);
    }
    anim = HuSprAnimRead(PRES_READ(0));
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i == 0 && j == 0) {
                modelId = Hu3DModelCreate(PRES_READ(0xA));
                PlayerNumMdlId[i][j] = modelId;
            } else {
                PlayerNumMdlId[i][j] = Hu3DModelLink(modelId);
            }
            PlayerNumAnimId[i][j] = Hu3DAnimCreate(anim, PlayerNumMdlId[i][j], "test");
            Hu3DModelCameraSet(PlayerNumMdlId[i][j], 4);
            Hu3DModelAttrSet(PlayerNumMdlId[i][j], 1);
            Hu3DModelLayerSet(PlayerNumMdlId[i][j], 1);
        }
    }
    for (i = 0; i < 3; i++) {
        BonusStarMdlId[i] = Hu3DModelCreate(PRES_READ(i + 7));
        Hu3DModelAttrSet(BonusStarMdlId[i], 1);
        Hu3DModelCameraSet(BonusStarMdlId[i], 6);
        Hu3DModelLayerSet(BonusStarMdlId[i], 1);
    }
    for (i = 0; i < 4; i++) {
        BlockMdlId[i] = Hu3DModelCreate(PRES_READ(0xF));
        Hu3DModelAttrSet(BlockMdlId[i], 1);
        Hu3DModelCameraSet(BlockMdlId[i], 4);
        Hu3DMotionSpeedSet(BlockMdlId[i], 0.8f);
        Hu3DModelLayerSet(BlockMdlId[i], 1);
        for (j = 0; j < 10; j++) {
            if (i == 0) {
                NumberMdlId[i][j] = Hu3DModelCreate(PRES_READ(j + 0x10));
            } else {
                NumberMdlId[i][j] = Hu3DModelLink(NumberMdlId[0][j]);
            }
            Hu3DModelAttrSet(NumberMdlId[i][j], 1);
            Hu3DModelCameraSet(NumberMdlId[i][j], 4);
            Hu3DModelAttrSet(NumberMdlId[i][j], 0x40000002);
            Hu3DModelLayerSet(NumberMdlId[i][j], 1);
        }
    }
    grpId = HuSprGrpCreate(2);
    WinnerSprGrpId = grpId;
    anim = HuSprAnimRead(PRES_READ(GWLanguageGet() == HUWIN_LANG_FRANCE && !PResTeamF ? 67 : 1));
    for (i = 0; i < 2; i++) {
        sprId = HuSprCreate(anim, 100 - i, 0);
        HuSprGrpMemberSet(grpId, i, sprId);
        HuSprAttrSet(grpId, i, 0xC);
    }
    HuSprAttrSet(grpId, 1, 0x80);
    HuSprGrpPosSet(grpId, 288.0f, 380.0f);
    DustAnimP = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 4), HU_MEMNUM_OVL, HEAP_MODEL));
    anim = HuSprAnimRead(PRES_READ(2));
    for (i = 0; i < 4; i++) {
        parManId = Hu3DParManCreate(anim, 200, &StarEffParManParam);
        StarEffAnimP[i] = parManId;
        Hu3DParManAttrSet(parManId, 0x65);
        Hu3DParManRotSet(parManId, 90.0f, 0.0f, 0.0f);
        Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
        Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), 2);
        Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), 4);
    }
    CircleAnimP = HuSprAnimRead(HuDataSelHeapReadNum(DATANUM(DATA_effect, 5), HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(CircleAnimP);
    if (PResTeamF != 0) {
        for (i = 0; i < 2; i++) {
            TeamNameWinId[i] = HuWinCreate(320.0f, i * 100 + 100, 236, 42, 0);
            HuWinBGTPLvlSet(TeamNameWinId[i], 0.0f);
            HuWinPriSet(TeamNameWinId[i], 500);
            HuWinAttrSet(TeamNameWinId[i], 0x800);
            HuWinMesSpeedSet(TeamNameWinId[i], 0);
            sprId = HuSprCreate(HuSprAnimRead(PRES_READ(i + 0x28)), 600, 0);
            HuWinSprSet(TeamNameWinId[i], sprId, 118.0f, 4.0f);
            HuWinMesSet(TeamNameWinId[i], PResTeamNameMesGet(PResCharNo[i * 2], PResCharNo[i * 2 + 1]));
            HuWinCenterPosSet(TeamNameWinId[i], 123.0f, 40.0f);
            HuWinScaleSet(TeamNameWinId[i], 0.8f, 0.8f);
            HuWinDispOff(TeamNameWinId[i]);
        }
    }
    PlayerHoverProc = HuPrcChildCreate(PlayerHover, 1000, 0x2000, 0, objman);
    Hu3DFogSet(4700.0f, 5500.0f, 0xA0, 0xA0, 0x60);
    omCameraViewSetMulti(6, &MainResultView);
}

void PResResultMain(void)
{
    Vec pos;
    f32 t;
    HUWIN *winP;
    s16 i;
    s16 j;

    HuAudBGMPlay(0x15);
    WipeCreate(1, 0, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    MessWinId = HuWinExCreateFrame(16.0f, 376.0f, 544, 64, -1, 0);
    winP = &winData[MessWinId];
    winP->padMask = 1;
    HuWinExOpen(MessWinId);
    HuWinMesSet(MessWinId, 0x90001);
    HuAudFXPlay(0x2EF);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    for (j = 1; j <= 20; j++) {
        PSVECSubtract(&GuideLeftPos, &GuideCenterPos, &pos);
        PSVECScale(&pos, &pos, HuSin(90.0 * (j / 20.0)));
        PSVECAdd(&GuideCenterPos, &pos, &pos);
        pos.y += 50.0 * HuSin(180.0 * (j / 20.0));
        Hu3DModelPosSetV(GuideMdlId, &pos);
        Hu3DModelRotSet(GuideMdlId, 0.0f, 370.0 * (j / 20.0), 0.0f);
        HuPrcVSleep();
    }
    for (j = 1; j <= 45; j++) {
        for (i = 0; i < 4; i++) {
            if (j >= i * 3 && j <= i * 3 + 30) {
                t = (j - i * 3) / 30.0;
                Hu3DModelPosSet(PResPlayerModelId[i], PlayerPosTbl[i].x, PlayerPosTbl[i].y, PlayerPosTbl[i].z - 4000.0 * (1.0 - t));
                ResultCharFXUpdate(i);
                Hu3DModelRotSet(PResPlayerModelId[i], 40.0 * (1.0 - t), 0.0f, 0.0f);
                Hu3DModelScaleSet(PResPlayerModelId[i], 1.0f, 1.0f, 1.0f);
                Hu3DModelLayerSet(PResPlayerModelId[i], 0);
            }
        }
        if (j == 30 && PResTeamF != 0) {
            TeamNameProc = HuPrcChildCreate(TeamNameMain, 1000, 0x2000, 0, objman);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelLayerSet(PResPlayerModelId[i], 1);
    }
    DispStatTotal();
    if ((s32)GwSystem.bonusStarF != 0) {
        ResultBonusExec(0);
        ResultBonusExec(1);
        ResultBonusExec(2);
    }
    if (PResTeamF == 0) {
        PResResultFinal();
    } else {
        PResResultFinalTeam();
    }
    PResBtnAWait();
    WipeCreate(2, 0, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    PResResultKill();
    HuWinExKill(MessWinId);
    Hu3DFogClear();
}

void PResResultKill(void)
{
    HU3DMODEL *modelP;
    s16 i;
    s16 j;

    Hu3DModelKill(StageMdlId);
    Hu3DModelKill(GuideMdlId);
    for (i = 0; i < 4; i++) {
        modelP = &Hu3DData[PResPlayerModelId[i]];
        PSMTXIdentity(modelP->mtx);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(PlayerStarMdlId[i]);
    }
    Hu3DModelKill(StarMdlId);
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(PlayerCoinMdlId[i]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            Hu3DModelKill(PlayerNumMdlId[i][j]);
        }
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelKill(BonusStarMdlId[i]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelKill(BlockMdlId[i]);
        for (j = 0; j < 10; j++) {
            Hu3DModelKill(NumberMdlId[i][j]);
        }
    }
    HuSprGrpKill(WinnerSprGrpId);
    for (i = 0; i < 4; i++) {
        Hu3DParManKill(StarEffAnimP[i]);
    }
    HuSprAnimKill(CircleAnimP);
    if (PResTeamF != 0) {
        for (i = 0; i < 2; i++) {
            HuWinKill(TeamNameWinId[i]);
        }
        HuPrcKill(TeamNameProc);
    }
    Hu3DLayerHookReset(1);
    HuPrcKill(PlayerHoverProc);
}

static void TeamNameMain(void)
{
    f32 t;
    s16 i;
    s16 j;
    HUWIN *winP;

    while (1) {
        TeamNameFadeF = 0;
        for (i = 0; i < 2; i++) {
            HuWinDispOn(TeamNameWinId[i]);
        }
        for (j = 1; j <= 20; j++) {
            t = j / 20.0;
            // ORIGINAL BUG: loops i = 1..2 over the 2-entry TeamNameWinId (reads one element past the end, both here and below)
#ifdef TARGET_PC
            for (i = 1; i < 2; i++) { // on the console the element past the end is a small number; here it is a pointer
#else
            for (i = 1; i <= 2; i++) {
#endif
                winP = &winData[TeamNameWinId[i]];
                HuSprTPLvlSet(winP->grpId, 2, t);
                HuSprTPLvlSet(winP->grpId, 3, t);
            }
            TeamNamePosUpdate();
            HuPrcVSleep();
        }
        while (TeamNameFadeF == 0) {
            TeamNamePosUpdate();
            HuPrcVSleep();
        }
        for (j = 1; j <= 30; j++) {
            t = 1.0 - j / 30.0;
#ifdef TARGET_PC
            for (i = 1; i < 2; i++) { // on the console the element past the end is a small number; here it is a pointer
#else
            for (i = 1; i <= 2; i++) {
#endif
                winP = &winData[TeamNameWinId[i]];
                HuSprTPLvlSet(winP->grpId, 2, t);
                HuSprTPLvlSet(winP->grpId, 3, t);
            }
            TeamNamePosUpdate();
            HuPrcVSleep();
        }
        for (i = 0; i < 2; i++) {
            HuWinDispOff(TeamNameWinId[i]);
        }
        while (TeamNameFadeF != 0) {
            HuPrcVSleep();
        }
    }
}

static void TeamNamePosUpdate(void)
{
    Vec pos3D;
    Vec pos2D;
    s16 i;

    for (i = 0; i < 2; i++) {
        PSVECAdd(&PlayerPosTbl[i * 2], &PlayerPosTbl[i * 2 + 1], &pos3D);
        PSVECScale(&pos3D, &pos3D, 0.5f);
        Hu3D3Dto2D(&pos3D, 4, &pos2D);
        HuWinPosSet(TeamNameWinId[i], pos2D.x, pos2D.y - 10.0f);
    }
}

static void DispStatTotal(void)
{
    Vec pos[4];
    f32 t;
    s16 i;
    s16 j;
    s16 k;
    s16 num;

    HuWinMesSet(MessWinId, 0x90002);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    if (PResTeamF == 0) {
        num = 4;
        for (j = 0; j < 4; j++) {
            Hu3DParManColorSet(StarEffAnimP[j], 0);
            Hu3DParManAttrReset(StarEffAnimP[j], 1);
            pos[j] = PlayerPosTbl[j];
            pos[j].y += 70.0f;
        }
    } else {
        num = 2;
        for (j = 0; j < 2; j++) {
            Hu3DParManColorSet(StarEffAnimP[j], 0);
            Hu3DParManAttrReset(StarEffAnimP[j], 1);
            pos[j] = PlayerPosTbl[j];
            pos[j].x = PlayerPosTbl[j * 2].x + (PlayerPosTbl[j * 2 + 1].x - PlayerPosTbl[j * 2].x) / 2.0f;
            pos[j].y += 70.0f;
        }
    }
    for (j = 1; j <= 20; j++) {
        for (i = 0; i < num; i++) {
            Hu3DModelAttrReset(PlayerStarMdlId[i], 1);
            t = 0.1 + 0.9 * (j / 20.0);
            Hu3DModelScaleSet(PlayerStarMdlId[i], t, t, t);
            t = HuSin(90.0 * (j / 20.0));
            Hu3DModelPosSet(PlayerStarMdlId[i], pos[i].x, 70.0f + pos[i].y + 200.0f * t, pos[i].z);
            Hu3DParManPosSet(StarEffAnimP[i], pos[i].x, 70.0f + pos[i].y + 200.0f * t, pos[i].z - 20.0f);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < num; j++) {
        if (PResTeamF == 0) {
            StatNumSet(j, PResPlayer[j].star);
        } else {
            StatNumSet(j, PResPlayer[j * 2].star + PResPlayer[j * 2 + 1].star);
        }
        for (i = 0; i < 4; i++) {
            Hu3DModelRotSet(PlayerNumMdlId[j][i], 0.0f, 180.0f, 0.0f);
        }
    }
    for (j = 1; j <= 20; j++) {
        t = 180.0 * (1.0 - HuSin(90.0 * (j / 20.0)));
        for (i = 0; i < num; i++) {
            for (k = 0; k < 4; k++) {
                Hu3DModelRotSet(PlayerNumMdlId[i][k], 0.0f, t, 0.0f);
            }
            Hu3DModelRotSet(PlayerStarMdlId[i], 0.0f, 180.0f + t, 0.0f);
        }
        if (j == 10) {
            HuAudFXPlay(0x3E4);
        }
        HuPrcVSleep();
    }
    HuWinKeyWaitEntry(MessWinId);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    for (j = 1; j <= 20; j++) {
        t = 500.0 * (1.0 - HuCos(90.0 * (j / 20.0)));
        for (i = 0; i < num; i++) {
            for (k = 0; k < 4; k++) {
                Hu3DModelPosSet(PlayerNumMdlId[i][k], pos[i].x, 270.0f + pos[i].y + t, pos[i].z);
            }
            Hu3DModelPosSet(PlayerStarMdlId[i], pos[i].x, 270.0f + pos[i].y + t, pos[i].z);
            Hu3DParManPosSet(StarEffAnimP[i], pos[i].x, 270.0f + pos[i].y + t, pos[i].z - 20.0f);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < num; i++) {
        Hu3DModelAttrSet(PlayerStarMdlId[i], 1);
    }
    HuWinMesSet(MessWinId, 0x90003);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    for (j = 1; j <= 20; j++) {
        for (i = 0; i < num; i++) {
            Hu3DModelAttrReset(PlayerCoinMdlId[i], 1);
            t = 0.1 + 0.9 * (j / 20.0);
            Hu3DModelScaleSet(PlayerCoinMdlId[i], t, t, t);
            t = HuSin(90.0 * (j / 20.0));
            Hu3DModelPosSet(PlayerCoinMdlId[i], pos[i].x, 70.0f + pos[i].y + 200.0f * t, pos[i].z);
            Hu3DParManPosSet(StarEffAnimP[i], pos[i].x, 70.0f + pos[i].y + 200.0f * t, pos[i].z - 20.0f);
        }
        HuPrcVSleep();
    }
    for (j = 0; j < num; j++) {
        if (PResTeamF == 0) {
            StatNumSet(j, PResPlayer[j].coin);
        } else {
            StatNumSet(j, PResPlayer[j * 2].coin + PResPlayer[j * 2 + 1].coin);
        }
        for (i = 0; i < 4; i++) {
            Hu3DModelRotSet(PlayerNumMdlId[j][i], 0.0f, 180.0f, 0.0f);
        }
    }
    for (j = 1; j <= 20; j++) {
        t = 180.0 * (1.0 - HuSin(90.0 * (j / 20.0)));
        for (i = 0; i < num; i++) {
            for (k = 0; k < 4; k++) {
                Hu3DModelRotSet(PlayerNumMdlId[i][k], 0.0f, t, 0.0f);
            }
            Hu3DModelRotSet(PlayerCoinMdlId[i], 0.0f, 180.0f + t, 0.0f);
        }
        if (j == 10) {
            HuAudFXPlay(0x3E5);
        }
        HuPrcVSleep();
    }
    HuWinKeyWaitEntry(MessWinId);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    for (j = 1; j <= 20; j++) {
        t = 500.0 * (1.0 - HuCos(90.0 * (j / 20.0)));
        for (i = 0; i < num; i++) {
            for (k = 0; k < 4; k++) {
                Hu3DModelPosSet(PlayerNumMdlId[i][k], pos[i].x, 270.0f + pos[i].y + t, pos[i].z);
            }
            Hu3DModelPosSet(PlayerCoinMdlId[i], pos[i].x, 270.0f + pos[i].y + t, pos[i].z);
            Hu3DParManPosSet(StarEffAnimP[i], pos[i].x, 270.0f + pos[i].y + t, pos[i].z - 20.0f);
        }
        HuPrcVSleep();
    }
    for (i = 0; i < num; i++) {
        Hu3DModelAttrSet(PlayerCoinMdlId[i], 1);
        Hu3DParManAttrSet(StarEffAnimP[i], 1);
    }
}

static void StatNumSet(s16 playerNo, s16 value)
{
    char buf[8];
    HU3DMODEL *modelP;
    f32 x;
    s16 i;
    u8 len;
    if (value < 0 || value > 9999) {
        value = 0;
    }
    sprintf(buf, "%d", value);
    len = strlen(buf);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(PlayerNumMdlId[playerNo][i], 1);
    }
    x = -(len * 30 / 2 - 15);
    for (i = 0; i < len; i++) {
        Hu3DAnimBankSet(PlayerNumAnimId[playerNo][i], (u16)(buf[i] & 0xF));
        Hu3DModelAttrReset(PlayerNumMdlId[playerNo][i], 1);
        modelP = &Hu3DData[PlayerNumMdlId[playerNo][i]];
        PSMTXTrans(modelP->mtx, x, 0.0f, 25.0f);
        modelP = &Hu3DData[PlayerStarMdlId[playerNo]];
        if ((modelP->attr & 1) != 0) {
            modelP = &Hu3DData[PlayerCoinMdlId[playerNo]];
        }
        Hu3DModelPosSetV(PlayerNumMdlId[playerNo][i], &modelP->pos);
        Hu3DModelScaleSet(PlayerNumMdlId[playerNo][i], 0.8f, 0.8f, 0.8f);
        x += 30.0f;
    }
}

static u32 BonusStarMessTbl[5][3] = {
    { 0x90004, 0x9000B, 0x9000E },
    { 0x90005, 0x9000C, 0x9000F },
    { 0x90006, 0x9000D, 0x90010 },
    { 0x90007, 0x90007, 0x90007 },
    { 0x9001B, 0x9001C, 0x9001D },
};

#define PRES_SHIFT(i, mot) CharMotionShiftSet(PResCharNo[i], PResPlayerMotion[i].motion[mot], 0.0f, 8.0f, 0x40000001)

static void ResultBonusExec(s16 no)
{
    s16 winIdx[4];
    s16 flag[4];
    Vec basePos[4];
    Vec fadePos[4];
    Vec starPos;
    f32 t;
    u32 maxVal;
    s16 winNum;
    s16 w;
    s16 i;
    s16 j;
    s16 k;
    s32 seNo;

    Hu3DParManColorSet(StarEffAnimP[0], (s16)(no + 1));
    if (PResTeamF == 0) {
        HuWinMesSet(MessWinId, BonusStarMessTbl[0][no]);
    } else {
        HuWinMesSet(MessWinId, no + 0x90022);
    }
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    for (i = 0; i < 4; i++) {
        basePos[i] = PlayerPosTbl[i];
    }
    starPos.x = PlayerPosTbl[0].x + (PlayerPosTbl[3].x - PlayerPosTbl[0].x) / 2.0f;
    starPos.y = 70.0f + (270.0f + PlayerPosTbl[0].y);
    starPos.z = PlayerPosTbl[0].z;
    Hu3DModelPosSetV(BonusStarMdlId[no], &starPos);
    Hu3DParManPosSet(StarEffAnimP[0], starPos.x, starPos.y, starPos.z - 50.0f);
    seNo = HuAudFXPlay(0x3E6);
    HuAudFXPlay(0x1F);
    for (i = 1; i <= 20; i++) {
        Hu3DModelAttrReset(BonusStarMdlId[no], 1);
        t = 1.5 * (1.0 - HuCos(90.0 * (i / 20.0)));
        Hu3DModelScaleSet(BonusStarMdlId[no], t, t, t);
        if (i == 10) {
            Hu3DParManAttrReset(StarEffAnimP[0], 1);
        }
        HuPrcVSleep();
    }
    for (i = 1; i <= 120; i++) {
        if (i < 60) {
            t = 180.0 * (1.0 - HuCos(90.0 * (i / 60.0)));
        } else {
            t = 180.0 + 180.0 * HuSin(90.0 * ((i - 60) / 60.0));
        }
        Hu3DModelPosSet(BonusStarMdlId[no], starPos.x + 350.0 * HuSin(t), starPos.y + 40.0 * HuSin(2.0f * t), starPos.z + 100.0 * HuCos(t) - 100.0);
        Hu3DParManPosSet(StarEffAnimP[0], starPos.x + 350.0 * HuSin(t), starPos.y, starPos.z + 100.0 * HuCos(t) - 100.0 - 50.0);
        Hu3DModelRotSet(BonusStarMdlId[no], 0.0f, 25.0 * -HuSin(360.0 * (i / 120.0)), 0.0f);
        HuAudFXPanning(seNo, (s32)(32.0 * HuSin(t)) + 0x40);
        HuPrcVSleep();
    }
    if (PResTeamF != 0) {
        for (i = maxVal = 0; i < 4; i += 2) {
            PResPlayer[i].bonusStat[no] += PResPlayer[i + 1].bonusStat[no];
            PResPlayer[i + 1].bonusStat[no] = 0;
        }
    }
    for (i = maxVal = 0; i < 4; i++) {
        if ((u32)PResPlayer[i].bonusStat[no] >= maxVal) {
            maxVal = PResPlayer[i].bonusStat[no];
        }
    }
    if (maxVal != 0) {
        for (i = winNum = 0; i < 4; i++) {
            if (maxVal == (u32)PResPlayer[i].bonusStat[no]) {
                winIdx[winNum++] = i;
            }
        }
    } else {
        HuPrcSleep(60);
        winNum = 0;
        if (PResTeamF == 0) {
            HuWinMesSet(MessWinId, BonusStarMessTbl[4][no]);
        } else {
            HuWinMesSet(MessWinId, no + 0x9001F);
        }
        HuAudFXPlay(0x20);
        HuAudFXPlay(0x2F0);
        for (i = 0; i < 4; i++) {
            PRES_SHIFT(i, 3);
        }
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        for (i = 1; i <= 20; i++) {
            t = 1.5 * (1.0 - HuSin(90.0 * (i / 20.0)));
            Hu3DModelScaleSet(BonusStarMdlId[no], t, t, t);
            if (i == 5) {
                Hu3DParManAttrSet(StarEffAnimP[0], 1);
            }
            if (i == 10) {
                HuAudFXStop(seNo);
                for (j = 0; j < 4; j++) {
                    PRES_SHIFT(j, 0);
                }
            }
            HuPrcVSleep();
        }
        Hu3DModelAttrSet(BonusStarMdlId[no], 1);
        return;
    }
    HuPrcSleep(30);
    HuAudFXPlay(0x20);
    if (PResTeamF == 0) {
        if (winNum == 2) {
            HuWinMesSet(MessWinId, BonusStarMessTbl[1][no]);
            HuAudFXPlay(0x2EF);
            PResComInputWait(MessWinId);
            HuWinMesWait(MessWinId);
        } else if (winNum == 3) {
            HuWinMesSet(MessWinId, BonusStarMessTbl[2][no]);
            HuAudFXPlay(0x2EF);
            PResComInputWait(MessWinId);
            HuWinMesWait(MessWinId);
        } else if (winNum == 4) {
            HuWinMesSet(MessWinId, BonusStarMessTbl[3][no]);
            HuAudFXPlay(0x2EF);
            for (i = 0; i < 4; i++) {
                PRES_SHIFT(i, 3);
            }
            PResComInputWait(MessWinId);
            HuWinMesWait(MessWinId);
            for (i = 1; i <= 20; i++) {
                t = 1.5 * (1.0 - HuSin(90.0 * (i / 20.0)));
                Hu3DModelScaleSet(BonusStarMdlId[no], t, t, t);
                if (i == 5) {
                    Hu3DParManAttrSet(StarEffAnimP[0], 1);
                }
                if (i == 10) {
                    HuAudFXStop(seNo);
                    for (j = 0; j < 4; j++) {
                        PRES_SHIFT(j, 0);
                    }
                }
                HuPrcVSleep();
            }
            Hu3DModelAttrSet(BonusStarMdlId[no], 1);
            return;
        }
        HuAudFXStop(seNo);
        for (i = 0; i < winNum; i++) {
            fadePos[i] = basePos[winIdx[i]];
            fadePos[i].y += 340.0f;
        }
        BonusFadeCreate(BonusStarMdlId[no], winNum, (Vec *)fadePos);
        for (i = 0; i < winNum; i++) {
            HuWinInsertMesSet(MessWinId, PResCharNo[winIdx[i]], (s16)(s32)i);
        }
        if (winNum == 1) {
            HuWinMesSet(MessWinId, 0x90008);
        } else if (winNum == 2) {
            HuWinMesSet(MessWinId, 0x90009);
        } else if (winNum == 3) {
            HuWinMesSet(MessWinId, 0x9000A);
        }
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuPrcSleep(30);
        for (j = 1; j <= 30; j++) {
            for (i = 0; i < winNum; i++) {
                t = j / 30.0;
                Hu3DModelAttrReset(PlayerStarMdlId[i], 1);
                Hu3DModelPosSet(PlayerStarMdlId[i], basePos[winIdx[i]].x, 70.0 + (100.0 + (basePos[winIdx[i]].y + 170.0 * HuCos(90.0f * t))), basePos[winIdx[i]].z);
                Hu3DParManPosSet(StarEffAnimP[i], basePos[winIdx[i]].x, 70.0 + (100.0 + (basePos[winIdx[i]].y + 170.0 * HuCos(90.0f * t))), basePos[winIdx[i]].z - 20.0f);
                Hu3DModelRotSet(PlayerStarMdlId[i], 0.0f, 360.0f * t, 0.0f);
                t = 1.2 * HuCos(90.0f * t);
                Hu3DModelScaleSet(PlayerStarMdlId[i], t, t, t);
                if (j == 10) {
                    Hu3DParManAttrSet(StarEffAnimP[i], 1);
                }
            }
            if (j == 20) {
                flag[0] = flag[1] = flag[2] = flag[3] = 0;
                for (i = 0; i < winNum; i++) {
                    ResultCharFXPlay(PResCharNo[winIdx[i]], 0x1F8);
                    PRES_SHIFT(winIdx[i], 2);
                    flag[winIdx[i]] = 1;
                }
                for (i = 0; i < 4; i++) {
                    if (flag[i] == 0) {
                        PRES_SHIFT(i, 3);
                    }
                }
            }
            HuPrcVSleep();
        }
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            PRES_SHIFT(i, 0);
        }
        HuPrcSleep(8);
        for (i = 0; i < winNum; i++) {
            PResPlayer[winIdx[i]].star++;
        }
    } else {
        if (winNum > 1) {
            HuWinMesSet(MessWinId, 0x9001E);
            HuAudFXPlay(0x2EF);
            for (i = 0; i < 4; i++) {
                PRES_SHIFT(i, 3);
            }
            PResComInputWait(MessWinId);
            HuWinMesWait(MessWinId);
            for (i = 1; i <= 20; i++) {
                t = 1.5 * (1.0 - HuSin(90.0 * (i / 20.0)));
                Hu3DModelScaleSet(BonusStarMdlId[no], t, t, t);
                if (i == 5) {
                    Hu3DParManAttrSet(StarEffAnimP[0], 1);
                }
                if (i == 10) {
                    HuAudFXStop(seNo);
                    for (j = 0; j < 4; j++) {
                        PRES_SHIFT(j, 0);
                    }
                }
                HuPrcVSleep();
            }
            Hu3DModelAttrSet(BonusStarMdlId[no], 1);
            return;
        }
        HuAudFXStop(seNo);
        w = winIdx[0];
        fadePos[0].x = PlayerPosTbl[w].x + (PlayerPosTbl[w + 1].x - PlayerPosTbl[w].x) / 2.0f;
        fadePos[0].y = 70.0f + (270.0f + basePos[0].y);
        fadePos[0].z = basePos[0].z;
        BonusFadeCreate(BonusStarMdlId[no], 1, (Vec *)fadePos);
        HuWinInsertMesSet(MessWinId, PResTeamNameMesGet(PResCharNo[w], PResCharNo[w + 1]), 0);
        HuWinMesSet(MessWinId, 0x90008);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuPrcSleep(30);
        for (j = 1; j <= 30; j++) {
            t = j / 30.0;
            Hu3DModelAttrReset(PlayerStarMdlId[0], 1);
            Hu3DModelPosSet(PlayerStarMdlId[0], fadePos[0].x, (fadePos[0].y - 170.0f) + 170.0 * HuCos(90.0f * t), fadePos[0].z);
            Hu3DParManPosSet(StarEffAnimP[0], fadePos[0].x, (fadePos[0].y - 170.0f) + 170.0 * HuCos(90.0f * t), fadePos[0].z - 20.0f);
            Hu3DModelRotSet(PlayerStarMdlId[0], 0.0f, 360.0f * t, 0.0f);
            t = 1.2 * HuCos(90.0f * t);
            Hu3DModelScaleSet(PlayerStarMdlId[0], t, t, t);
            if (j == 10) {
                Hu3DParManAttrSet(StarEffAnimP[0], 1);
            }
            if (j == 20) {
                k = w & 2;
                for (i = 0; i < 2; i++) {
                    PRES_SHIFT(k + i, 2);
                    ResultCharFXPlay(PResCharNo[k + i], 0x1F8);
                }
                k = (w & 2) ^ 2;
                for (i = 0; i < 2; i++) {
                    PRES_SHIFT(k + i, 3);
                }
            }
            HuPrcVSleep();
        }
        HuPrcSleep(60);
        for (i = 0; i < 4; i++) {
            PRES_SHIFT(i, 0);
        }
        HuPrcSleep(8);
        PResPlayer[w].star++;
    }
}

void PResResultFinal(void)
{
    s16 order[4];
    s16 charOrder[4];
    s16 rank[4];
    Vec rot[4];
    Vec center;
    Vec pos;
    f32 t;
    f32 speed;
    s32 seNo;
    s32 loopSeNo;
    s16 tieNum;
    s16 sleepF;
    s32 jingleNo;
    s16 i;
    s16 j;
    s16 idx;

    center.x = PlayerPosTbl[0].x + (PlayerPosTbl[3].x - PlayerPosTbl[0].x) / 2.0f;
    center.y = PlayerPosTbl[0].y;
    center.z = PlayerPosTbl[0].z;
    for (i = 0; i < 4; i++) {
        rot[i].x = (s32)frandmod(10) - 5;
        rot[i].y = (s32)frandmod(10) - 5;
        rot[i].z = (s32)frandmod(10) - 5;
    }
    tieNum = PResResultOrderGet(order, charOrder, rank);
    HuWinMesSet(MessWinId, 0x90011);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    HuAudSStreamPauseFadeOut(0, 1, 500);
    HuWinMesSet(MessWinId, 0x90012);
    jingleNo = HuAudJinglePlay(0x46);
    for (i = 0, speed = 1.0f; i < 60; i++) {
        Hu3DMotionSpeedSet(StageMdlId, speed);
        speed += 0.1;
        if (i == 20) {
            loopSeNo = HuAudFXPlay(0x3E9);
            for (j = 0; j < 4; j++) {
                PRES_SHIFT(j, 5);
            }
        }
        HuPrcVSleep();
    }
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    HuWinExClose(MessWinId);
    omCameraViewMoveMulti(4, &FinalResultView, 10, 1);
    if (tieNum > 1) {
        HuPrcSleep(60);
        HuWinExOpen(MessWinId);
        HuWinMesSet(MessWinId, 0x90013);
        HuAudFXPlay(0x2EF);
        HuAudSStreamFadeOut(jingleNo, 1000);
        HuAudSStreamPause(0, 0);
        omCameraViewMoveMulti(4, &MainResultView, 30, 0);
        for (i = 0; i < 30; i++) {
            Hu3DMotionSpeedSet(StageMdlId, speed);
            if (i == 10) {
                for (j = 0; j < 4; j++) {
                    PRES_SHIFT(j, 0);
                }
                HuAudFXStop(loopSeNo);
            }
            speed -= 0.2;
            HuPrcVSleep();
        }
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuWinMesSet(MessWinId, 0x90014);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        order[0] = PResResultTie();
        PResPlayer[order[0]].rank = 1;
        HuWinMesSet(MessWinId, 0x90016);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuAudSStreamAllFadeOut(500);
        HuWinExClose(MessWinId);
        omCameraViewMoveMulti(4, &FinalResultView, 10, 1);
        HuAudJinglePlay(0x46);
        for (i = 0; i < 60; i++) {
            Hu3DMotionSpeedSet(StageMdlId, speed);
            speed += 0.1;
            if (i == 20) {
                loopSeNo = HuAudFXPlay(0x3E9);
                for (j = 0; j < 4; j++) {
                    PRES_SHIFT(j, 5);
                }
            }
            HuPrcVSleep();
        }
        HuPrcSleep(60);
        for (j = 0; j < 60; j++) {
            for (i = 0; i < 4; i++) {
                if (j >= i * 5 && j <= i * 5 + 30 && i != order[0]) {
                    if (j == i * 5) {
                        PRES_SHIFT(i, 6);
                        HuAudFXPlay(0x3EA);
                    }
                    t = j - i * 5;
                    Hu3DModelPosSet(PResPlayerModelId[i], PlayerPosTbl[i].x, PlayerPosTbl[i].y, PlayerPosTbl[i].z - 150.0f * t);
                    Hu3DModelRotSet(PResPlayerModelId[i], t * rot[i].x, t * rot[i].y, t * rot[i].z);
                    ResultCharFXUpdate(i);
                    t = 0.3 + 0.7 * (1.0 - t / 30.0);
                    Hu3DModelScaleSet(PResPlayerModelId[i], t, t, t);
                    Hu3DModelLayerSet(PResPlayerModelId[i], 0);
                    if (j == i * 5 + 30) {
                        Hu3DModelAttrSet(PResPlayerModelId[i], 1);
                    }
                }
            }
            HuPrcVSleep();
        }
    } else {
        for (i = 3; i >= 1; i--) {
            sleepF = frandmod(60) + 60;
            HuPrcSleep(sleepF);
            idx = order[i];
            PRES_SHIFT(idx, 6);
            HuAudFXPlay(0x3EA);
            for (j = 1; j <= 30; j++) {
                Hu3DModelPosSet(PResPlayerModelId[idx], PlayerPosTbl[idx].x, PlayerPosTbl[idx].y, PlayerPosTbl[idx].z - j * 150);
                ResultCharFXUpdate(idx);
                t = 0.3 + 0.7 * (1.0 - j / 30.0);
                Hu3DModelScaleSet(PResPlayerModelId[idx], t, t, t);
                Hu3DModelRotSet(PResPlayerModelId[idx], (f32)j * rot[idx].x, (f32)j * rot[idx].y, (f32)j * rot[idx].z);
                Hu3DModelLayerSet(PResPlayerModelId[idx], 0);
                HuPrcVSleep();
            }
            Hu3DModelAttrSet(PResPlayerModelId[idx], 1);
        }
    }
    HuWinExOpen(MessWinId);
    HuWinInsertMesSet(MessWinId, PResCharNo[order[0]], 0);
    HuWinMesSet(MessWinId, 0x90017);
    idx = order[0];
    for (j = 0; j < 4; j++) {
        PRES_SHIFT(j, 0);
    }
    for (i = 1; i <= 60; i++) {
        t = i / 60.0;
        PSVECSubtract(&center, &PlayerPosTbl[idx], &pos);
        PSVECScale(&pos, &pos, HuSin(90.0f * t));
        PSVECAdd(&PlayerPosTbl[idx], &pos, &pos);
        Hu3DModelPosSetV(PResPlayerModelId[idx], &pos);
        ResultCharFXUpdate(idx);
        speed -= 0.1;
        Hu3DMotionSpeedSet(StageMdlId, speed);
        if (i == 30) {
            HuAudFXStop(loopSeNo);
        }
        HuPrcVSleep();
    }
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    HuAudSStreamAllFadeOut(500);
    HuAudBGMPlay(0x47);
    HuWinExClose(MessWinId);
    PResResultWinnerExec(CharModelHeightGet(PResCharNo[idx]), idx, -1);
    PResBtnAWait();
}

s32 PResResultTie(void)
{
    s16 order[4];
    s16 charOrder[4];
    s16 rank[4];
    Vec start;
    Vec pos;
    Vec playerPos;
    f32 t;
    s16 i;
    s16 win;
    s16 j;
    s16 winId;
    s16 num;
    s16 tmp;
    s16 idx;
    s16 tries;
    s16 b;
    HUPROCESS *procP;

    start.x = PlayerPosTbl[0].x + (PlayerPosTbl[3].x - PlayerPosTbl[0].x) / 2.0f;
    start.y = 70.0f + (100.0f + PlayerPosTbl[0].y);
    start.z = PlayerPosTbl[0].z;
    tries = 0;
    while (1) {
        for (i = 0; i < 10; i++) {
            BlockResult[i] = i + 1;
        }
        for (i = 0; i < 50; i++) {
            j = frandmod(10);
            b = frandmod(10);
            tmp = BlockResult[j];
            BlockResult[j] = BlockResult[b];
            BlockResult[b] = tmp;
        }
        if (PResTeamF == 0) {
            num = PResResultOrderGet(order, charOrder, rank);
            break;
        }
        num = 4;
        for (i = 0; i < 4; i++) {
            order[i] = i;
        }
        if (BlockResult[0] + BlockResult[1] == BlockResult[2] + BlockResult[3]) {
            tries++;
            if (tries >= 100) {
                if ((s32)frandmod(100) < 50) {
                    BlockResult[0] = 8;
                    BlockResult[1] = 9;
                    BlockResult[2] = 6;
                    BlockResult[3] = 5;
                } else {
                    BlockResult[0] = 5;
                    BlockResult[1] = 7;
                    BlockResult[2] = 6;
                    BlockResult[3] = 9;
                }
                break;
            }
            continue;
        }
        break;
    }
    HuAudFXPlay(0x35C);
    HuAudFXPlay(0x2F9);
    for (j = 1; j <= 10; j++) {
        t = j / 10.0;
        for (i = 0; i < num; i++) {
            idx = order[i];
            Hu3DModelAttrReset(BlockMdlId[idx], 1);
            Hu3DModelAttrSet(BlockMdlId[idx], 0x40000001);
            playerPos = PlayerPosTbl[idx];
            playerPos.y += 370.0f;
            PSVECSubtract(&playerPos, &start, &pos);
            PSVECScale(&pos, &pos, HuSin(90.0f * t));
            PSVECAdd(&start, &pos, &pos);
            Hu3DModelPosSetV(BlockMdlId[idx], &pos);
        }
        HuPrcVSleep();
    }
    BlockNum = 0;
    BlockMode = 0;
    for (i = 0; i < num; i++) {
        procP = HuPrcChildCreate(BlockPlayerProc, 1000, 0x2000, 0, objman);
        procP->property = (void *)(s32)order[i];
        BlockPlayerMode[i] = 0;
        BlockSeNo[order[i]] = HuAudFXPlay(0x2F7);
    }
    winId = HuWinCreate(-10000.0f, 330.0f, 560, 42, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinPriSet(winId, 10);
    HuWinAttrSet(winId, 0x800);
    HuWinMesSpeedSet(winId, 0);
    if (PResTeamF != 0) {
        HuWinPosSet(winId, 40.0f, 300.0f);
    }
    HuWinMesSet(winId, 0x20009);
    while (BlockNum < num) {
        HuPrcVSleep();
    }
    HuWinKill(winId);
    if (PResTeamF == 0) {
        for (i = tmp = 0; i < num; i++) {
            if (tmp < BlockResult[order[i]]) {
                win = order[i];
                tmp = BlockResult[win];
            }
        }
        HuWinInsertMesSet(MessWinId, PResCharNo[win], 0);
        HuWinMesSet(MessWinId, 0x90015);
        ResultCharFXPlay(PResCharNo[win], 0x1F8);
        PRES_SHIFT(win, 2);
        for (i = 0; i < 4; i++) {
            if (i != win) {
                CharMotionShiftSet(PResCharNo[i], PResPlayerMotion[i].motion[3], 0.0f, 16.0f, 0x40000001);
            }
        }
        HuPrcSleep(60);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
    } else {
        if (BlockResult[0] + BlockResult[1] > BlockResult[2] + BlockResult[3]) {
            win = 0;
        } else {
            win = 1;
        }
        HuWinInsertMesSet(MessWinId, PResCharNo[win * 2], 0);
        HuWinInsertMesSet(MessWinId, PResCharNo[win * 2 + 1], 1);
        HuWinInsertMesSet(MessWinId, PResTeamNameMesGet(PResCharNo[win * 2], PResCharNo[win * 2 + 1]), 2);
        HuWinMesSet(MessWinId, 0x90019);
        if (win == 0) {
            ResultCharFXPlay(PResCharNo[0], 0x1F8);
            ResultCharFXPlay(PResCharNo[1], 0x1F8);
            CharMotionShiftSet(PResCharNo[0], PResPlayerMotion[0].motion[2], 0.0f, 8.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[1], PResPlayerMotion[1].motion[2], 0.0f, 8.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[2], PResPlayerMotion[2].motion[3], 0.0f, 16.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[3], PResPlayerMotion[3].motion[3], 0.0f, 16.0f, 0x40000001);
        } else {
            ResultCharFXPlay(PResCharNo[2], 0x1F8);
            ResultCharFXPlay(PResCharNo[3], 0x1F8);
            CharMotionShiftSet(PResCharNo[0], PResPlayerMotion[0].motion[3], 0.0f, 16.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[1], PResPlayerMotion[1].motion[3], 0.0f, 16.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[2], PResPlayerMotion[2].motion[2], 0.0f, 8.0f, 0x40000001);
            CharMotionShiftSet(PResCharNo[3], PResPlayerMotion[3].motion[2], 0.0f, 8.0f, 0x40000001);
        }
        HuPrcSleep(60);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
    }
    BlockMode = 1;
    for (i = 0; i < 4; i++) {
        CharMotionShiftSet(PResCharNo[i], PResPlayerMotion[i].motion[0], 0.0f, 4.0f, 0x40000001);
    }
    return win;
}

static void BlockPlayerProc(void)
{
    Vec pos;
    f32 t;
    s16 no;
    s16 i;
    HUPROCESS *procP;

    procP = HuPrcCurrentGet();
    no = (s16)(s32)procP->property;
    if (GwPlayerConf[PResPlayerOrder[no]].type == 0) {
        while ((HuPadBtnDown[GwPlayerConf[PResPlayerOrder[no]].padNo] & 0x100) == 0) {
            HuPrcVSleep();
        }
    } else {
        i = frandmod(30) + 30;
        HuPrcSleep(i);
    }
    CharMotionShiftSet(PResCharNo[no], PResPlayerMotion[no].motion[1], 0.0f, 4.0f, 0);
    for (i = 1; i <= 30; i++) {
        t = i / 30.0;
        pos = PlayerPosTbl[no];
        pos.y += HuSin(180.0f * t) * (300.0f - CharModelHeightGet(PResCharNo[no]));
        Hu3DModelPosSetV(PResPlayerModelId[no], &pos);
        ResultCharFXUpdate(no);
        if (i >= 12 && i <= 15) {
            pos = PlayerPosTbl[no];
            pos.y += (i - 7) * 5 + 370;
            Hu3DModelPosSetV(BlockMdlId[no], &pos);
            if (i == 15) {
                HuAudFXStop(BlockSeNo[no]);
                HuAudFXPlay(0x2FA);
                procP = HuPrcChildCreate(BlockProc, 1000, 0x2000, 0, objman);
                procP->property = (void *)(s32)no;
            }
        }
        HuPrcVSleep();
    }
    CharMotionShiftSet(PResCharNo[no], PResPlayerMotion[no].motion[0], 0.0f, 4.0f, 0x40000001);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

static HU3DPARMANPARAM BlockDustParManParam = {
    30,
    0,
    20.0f,
    10.0f,
    180.0f,
    { 0.0f, 0.0f, 0.0f },
    6.0f,
    0.97f,
    50.0f,
    1.03f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xC0, 0xC0, 0xC0, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xC0, 0xC0, 0xC0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

static void BlockProc(void)
{
    HU3DMODEL *modelP;
    HUPROCESS *procP;
    Vec pos;
    Vec digitPos;
    Vec basePos;
    s16 digit[2];
    s16 parMan;
    s16 no;
    s16 partner;
    s16 sum;
    s16 i;
    s16 j;
    f32 t;

    procP = HuPrcCurrentGet();
    no = (s16)(s32)procP->property;
    modelP = &Hu3DData[BlockMdlId[no]];
    parMan = Hu3DParManCreate(DustAnimP, 50, &BlockDustParManParam);
    Hu3DParManAttrSet(parMan, 0x25);
    Hu3DParManRotSet(parMan, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parMan), 2);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parMan), 4);
    Hu3DParManPosSet(parMan, modelP->pos.x, modelP->pos.y, 50.0f + modelP->pos.z);
    Hu3DParManTimeLimitSet(parMan, 2);
    Hu3DParManAttrReset(parMan, 1);
    HuPrcSleep(3);
    Hu3DModelAttrSet(BlockMdlId[no], 1);
    HuPrcSleep(10);
    if (BlockResult[no] > 9) {
        digit[0] = NumberMdlId[no][BlockResult[no] / 10];
        Hu3DModelAttrReset(digit[0], 1);
        Hu3DModelPosSet(digit[0], modelP->pos.x - 40.0f, modelP->pos.y, modelP->pos.z);
        digit[1] = NumberMdlId[no][BlockResult[no] % 10];
        Hu3DModelAttrReset(digit[1], 1);
        Hu3DModelPosSet(digit[1], 40.0f + modelP->pos.x, modelP->pos.y, modelP->pos.z);
    } else {
        digit[0] = NumberMdlId[no][BlockResult[no]];
        Hu3DModelAttrReset(digit[0], 1);
        Hu3DModelPosSet(digit[0], modelP->pos.x, modelP->pos.y, modelP->pos.z);
        digit[1] = -1;
    }
    for (i = 1; i <= 20; i++) {
        t = i / 20.0;
        for (j = 0; j < 2; j++) {
            if (digit[j] != -1) {
                Hu3DModelRotSet(digit[j], 0.0f, 360.0f * t, 0.0f);
                Hu3DModelScaleSet(digit[j], 0.5 + 0.5 * t, 0.5 + 0.5 * t, 0.5 + 0.5 * t);
                if (digit[1] == -1) {
                    Hu3DModelPosSet(digit[j], modelP->pos.x, modelP->pos.y - 50.0 * (1.0 - HuCos(90.0f * t)), modelP->pos.z);
                } else {
                    Hu3DModelPosSet(digit[j], (modelP->pos.x - 40.0f) + j * 80, modelP->pos.y - 50.0 * (1.0 - HuCos(90.0f * t)), modelP->pos.z);
                }
            }
        }
        HuPrcVSleep();
    }
    if (PResTeamF != 0) {
        partner = no ^ 1;
        BlockPlayerMode[no] = 2;
        while (BlockPlayerMode[partner] != 2) {
            HuPrcVSleep();
        }
        HuPrcSleep(30);
        basePos = PlayerPosTbl[no];
        basePos.x = (PlayerPosTbl[no].x + PlayerPosTbl[partner].x) / 2.0f;
        basePos.y = modelP->pos.y - 50.0f;
        for (i = 0; i < 10; i++) {
            t = i / 10.0;
            for (j = 0; j < 2; j++) {
                if (digit[j] != -1) {
                    digitPos = modelP->pos;
                    digitPos.y -= 50.0f;
                    if (digit[1] != -1) {
                        digitPos.x += j * 80 - 40;
                    }
                    PSVECSubtract(&basePos, &digitPos, &pos);
                    PSVECScale(&pos, &pos, HuSin(90.0f * t));
                    PSVECAdd(&digitPos, &pos, &pos);
                    Hu3DModelPosSetV(digit[j], &pos);
                }
            }
            HuPrcVSleep();
        }
        Hu3DModelAttrSet(digit[0], 1);
        if (digit[1] != -1) {
            Hu3DModelAttrSet(digit[1], 1);
        }
        sum = BlockResult[no] + BlockResult[partner];
        if ((no & 1) != 0) {
            if (sum >= 10) {
                digit[0] = NumberMdlId[no][sum / 10];
                Hu3DModelAttrReset(digit[0], 1);
                pos = basePos;
                pos.x -= 40.0f;
                Hu3DModelPosSetV(digit[0], &pos);
            }
        } else {
            digit[0] = NumberMdlId[no][sum % 10];
            Hu3DModelAttrReset(digit[0], 1);
            pos = basePos;
            if (sum >= 10) {
                pos.x += 40.0f;
            }
            Hu3DModelPosSetV(digit[0], &pos);
        }
        HuAudFXPlay(0x3ED);
        for (i = 1; i <= 15; i++) {
            t = 0.3 + 0.7 * HuSin(90.0 * (i / 15.0)) + 0.2 * HuSin(180.0 + 360.0 * (i / 15.0));
            Hu3DModelScaleSet(digit[0], t, t, t);
            HuPrcVSleep();
        }
    }
    BlockNum++;
    while (BlockMode == 0) {
        HuPrcVSleep();
    }
    for (i = 1; i <= 10; i++) {
        t = HuCos(90.0 * (i / 10.0));
        for (j = 0; j < 10; j++) {
            Hu3DModelTPLvlSet(NumberMdlId[no][j], t);
            Hu3DModelScaleSet(NumberMdlId[no][j], 1.0 + 0.5 * (1.0 - t), 1.0 + 0.5 * (1.0 - t), 1.0 + 0.5 * (1.0 - t));
        }
        HuPrcVSleep();
    }
    Hu3DParManKill(parMan);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

static s8 WinnerRotXTbl[13] = { 0, 15, 0, 35, 25, 0, 0, 0, 0, 20, 20, 20, 20 };

void PResResultWinnerExec(f32 height, s16 winner0, s16 winner1)
{
    Vec pos1;
    Vec pos0;
    Vec starPos;
    HU3DMODEL *modelP;
    f32 t;
    f32 dist;
    f32 ang;
    f32 zoomBase;
    f32 centerYBase;
    f32 pan;
    s32 seNo;
    s32 boardNo;
    s16 board;
    s16 charNo;
    s16 sum;
    s16 j;
    s16 i;

    Hu3DParManColorSet(StarEffAnimP[0], 0);
    Hu3DParManAttrReset(StarEffAnimP[0], 1);
    zoomBase = CZoomM[2];
    centerYBase = CenterM[2].y;
    Hu3DModelAttrReset(StarMdlId, 1);
    Hu3DModelAttrSet(StarMdlId, 0x40000002);
    Hu3DModelScaleSet(StarMdlId, 0.6f, 0.6f, 0.6f);
    modelP = &Hu3DData[PResPlayerModelId[winner0]];
    pos0 = modelP->pos;
    if (winner1 != -1) {
        modelP = &Hu3DData[PResPlayerModelId[winner1]];
        pos1 = modelP->pos;
    }
    seNo = HuAudFXPlay(0x3EB);
    for (i = 1; i <= 180; i++) {
        if (i < 90) {
            t = 0.5 * (1.0 - HuCos(90.0 * (i / 90.0)));
        } else {
            t = 0.5 + 0.5 * HuSin(90.0 * ((i - 90) / 90.0));
        }
        CRotM[2].x = 30.0 * -HuSin(330.0f * t);
        ang = 2.0f * (360.0f * t);
        t = i / 180.0;
        CZoomM[2] = zoomBase - 270.0f * t;
        CenterM[2].y = centerYBase + (height - 150.0f) / 2.0f * t;
        dist = 350.0 * (1.0 - t);
        starPos.x = CenterM[2].x - dist * (HuSin(ang) * HuCos(CRotM[2].x));
        starPos.y = CenterM[2].y - dist * -HuSin(CRotM[2].x);
        starPos.z = CenterM[2].z - dist * (HuCos(ang) * HuCos(CRotM[2].x));
        starPos.y += 150.0f * t;
        starPos.z -= 100.0f * t;
        pan = (dist / 350.0) * (32.0 * (HuSin(ang) * HuCos(CRotM[2].x)));
        HuAudFXPanning(seNo, (s32)pan + 0x40);
        Hu3DModelPosSetV(StarMdlId, &starPos);
        Hu3DParManPosSet(StarEffAnimP[0], starPos.x, starPos.y, starPos.z - 20.0f);
        if (i == 60) {
            CharMotionShiftSet(PResCharNo[winner0], PResPlayerMotion[winner0].motion[4], 0.0f, 10.0f, 0);
            if (winner1 != -1) {
                CharMotionShiftSet(PResCharNo[winner1], PResPlayerMotion[winner1].motion[4], 0.0f, 10.0f, 0);
            }
        }
        if (i > 60) {
            t = (i - 60) / 120.0;
            charNo = PResCharNo[winner0];
            Hu3DModelRotSet(PResPlayerModelId[winner0], t * WinnerRotXTbl[charNo], 0.0f, 0.0f);
            modelP = &Hu3DData[PResPlayerModelId[winner0]];
            if (charNo == 3) {
                modelP->pos.y = pos0.y + 15.0f * t;
            } else if (charNo == 6) {
                modelP->pos.y = pos0.y - 10.0f * t;
            }
            modelP->pos.z = pos0.z - 70.0 * HuSin(t * WinnerRotXTbl[charNo]);
            if (winner1 != -1) {
                charNo = PResCharNo[winner1];
                Hu3DModelRotSet(PResPlayerModelId[winner1], t * WinnerRotXTbl[charNo], 0.0f, 0.0f);
                modelP = &Hu3DData[PResPlayerModelId[winner1]];
                if (charNo == 3) {
                    modelP->pos.y = pos1.y + 15.0f * t;
                } else if (charNo == 6) {
                    modelP->pos.y = pos1.y - 10.0f * t;
                }
                modelP->pos.z = pos1.z - 70.0 * HuSin(t * WinnerRotXTbl[charNo]);
            }
        }
        HuPrcVSleep();
    }
    Hu3DLayerHookSet(1, BGFilter);
    Hu3DModelAttrReset(StarMdlId, 0x40000002);
    HuAudFXStop(seNo);
    HuAudFXPlay(0x3EC);
    HuPrcSleep(30);
    HuSprAttrReset(WinnerSprGrpId, 0, 4);
    HuSprAttrReset(WinnerSprGrpId, 1, 4);
    for (j = 1; j <= 40; j++) {
        HuSprTPLvlSet(WinnerSprGrpId, 0, j / 40.0);
        HuSprTPLvlSet(WinnerSprGrpId, 1, 1.0 - j / 40.0);
        HuPrcVSleep();
    }
    boardNo = GwSystem.boardNo;
    board = boardNo;
    GwCommon.playNum[board]++;
    if (GwCommon.playNum[board] > 9999) {
        GwCommon.playNum[board] = 9999;
    }
    charNo = PResCharNo[winner0];
    if (GwPlayerConf[PResPlayerOrder[winner0]].type == 0) {
        GwCommon.charPlayNum[board][charNo]++;
        if (GwCommon.charPlayNum[board][charNo] > 999) {
            GwCommon.charPlayNum[board][charNo] = 999;
        }
    }
    if (winner1 != -1) {
        charNo = PResCharNo[winner1];
        if (GwPlayerConf[PResPlayerOrder[winner1]].type == 0) {
            GwCommon.charPlayNum[board][charNo]++;
            if (GwCommon.charPlayNum[board][charNo] > 999) {
                GwCommon.charPlayNum[board][charNo] = 999;
            }
        }
        for (i = 0; i < 4; i += 2) {
            sum = 0;
            for (j = i; j < i + 2; j++) {
                sum += PResPlayer[j].star;
            }
            for (j = i; j < i + 2; j++) {
                charNo = PResCharNo[j];
                if (GwPlayerConf[PResPlayerOrder[j]].type == 0) {
                    if (GwCommon.boardMaxStar[board][charNo] < sum) {
                        GwCommon.boardMaxStar[board][charNo] = sum;
                    }
                    if (GwCommon.boardMaxCoin[board][charNo] < GwPlayer[PResPlayerOrder[j]].coinMax) {
                        GwCommon.boardMaxCoin[board][charNo] = GwPlayer[PResPlayerOrder[j]].coinMax;
                    }
                }
            }
        }
        return;
    }
    for (j = 0; j < 4; j++) {
        charNo = GwPlayerConf[j].charNo;
        if (GwPlayerConf[j].type == 0) {
            if (GwCommon.boardMaxStar[board][charNo] < PResPlayer[j].star) {
                GwCommon.boardMaxStar[board][charNo] = PResPlayer[j].star;
            }
            if (GwCommon.boardMaxCoin[board][charNo] < GwPlayer[j].coinMax) {
                GwCommon.boardMaxCoin[board][charNo] = GwPlayer[j].coinMax;
            }
        }
    }
}

s32 PResResultOrderGet(s16 *order, s16 *charOrder, s16 *rank)
{
    s16 sortOrder[4];
    s32 score[4];
    s16 i;
    s16 j;
    s16 num;
    s16 tmp;

    for (i = 0; i < 4; i++) {
        sortOrder[i] = i;
        score[i] = PResPlayer[i].star + PResPlayer[i].rank;
        score[i] <<= 16;
        score[i] |= PResPlayer[i].coin;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3 - i; j++) {
            if (score[sortOrder[j]] < score[sortOrder[j + 1]]) {
                tmp = sortOrder[j];
                sortOrder[j] = sortOrder[j + 1];
                sortOrder[j + 1] = tmp;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        order[i] = sortOrder[i];
    }
    i = j = 0;
    for (; i < 3; i++) {
        if (score[sortOrder[i]] != score[sortOrder[i + 1]]) {
            charOrder[sortOrder[i]] = j;
            j++;
        } else {
            charOrder[sortOrder[i]] = j;
        }
    }
    charOrder[sortOrder[i]] = j;
    i = j = 0;
    for (; i < 4; i++, j++) {
        rank[sortOrder[i]] = j;
    }
    i = num = 0;
    for (; i < 4; i++) {
        if (charOrder[i] == 0) {
            num++;
        }
    }
    return num;
}

void PResResultFinalTeam(void)
{
    s16 order[2];
    Vec rot[4];
    Vec center;
    Vec pos;
    f32 speed;
    f32 t;
    s32 loopSeNo;
    s16 maxH;
    s16 idx;
    s16 tieNum;
    s16 sleepF;
    s32 jingleNo;
    s16 i;
    s16 j;

    center.x = PlayerPosTbl[0].x + (PlayerPosTbl[3].x - PlayerPosTbl[0].x) / 2.0f;
    center.y = PlayerPosTbl[0].y;
    center.z = PlayerPosTbl[0].z;
    for (i = 0; i < 4; i++) {
        rot[i].x = (s32)frandmod(10) - 5;
        rot[i].y = (s32)frandmod(10) - 5;
        rot[i].z = (s32)frandmod(10) - 5;
    }
    tieNum = PResResultTeamOrderGet(order);
    HuWinMesSet(MessWinId, 0x90011);
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    HuAudSStreamPauseFadeOut(0, 1, 500);
    HuWinMesSet(MessWinId, 0x90012);
    jingleNo = HuAudJinglePlay(0x46);
    for (i = 0, speed = 1.0f; i < 60; i++) {
        Hu3DMotionSpeedSet(StageMdlId, speed);
        speed += 0.1;
        if (i == 10) {
            loopSeNo = HuAudFXPlay(0x3E9);
        }
        if (i == 20) {
            for (j = 0; j < 4; j++) {
                PRES_SHIFT(j, 5);
            }
        }
        HuPrcVSleep();
    }
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    TeamNameFadeF = 1;
    HuWinExClose(MessWinId);
    omCameraViewMoveMulti(4, &FinalResultView, 10, 1);
    if (tieNum > 1) {
        HuPrcSleep(60);
        HuWinExOpen(MessWinId);
        HuWinMesSet(MessWinId, 0x90018);
        HuAudFXPlay(0x2EF);
        HuAudSStreamFadeOut(jingleNo, 1000);
        HuAudSStreamPause(0, 0);
        TeamNameFadeF = 0;
        omCameraViewMoveMulti(4, &MainResultView, 30, 0);
        for (i = 0; i < 30; i++) {
            Hu3DMotionSpeedSet(StageMdlId, speed);
            speed -= 0.2;
            if (i == 20) {
                HuAudFXStop(loopSeNo);
                for (j = 0; j < 4; j++) {
                    PRES_SHIFT(j, 0);
                }
            }
            HuPrcVSleep();
        }
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuWinMesSet(MessWinId, 0x90014);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        order[0] = PResResultTie();
        PResPlayer[order[0] * 2].rank = 1;
        PResPlayer[order[0] * 2 + 1].rank = 1;
        HuWinMesSet(MessWinId, 0x90016);
        PResComInputWait(MessWinId);
        HuWinMesWait(MessWinId);
        HuAudSStreamAllFadeOut(500);
        TeamNameFadeF = 1;
        HuWinExClose(MessWinId);
        omCameraViewMoveMulti(4, &FinalResultView, 10, 1);
        HuAudJinglePlay(0x46);
        for (i = 0; i < 60; i++) {
            Hu3DMotionSpeedSet(StageMdlId, speed);
            speed += 0.1;
            if (i == 10) {
                loopSeNo = HuAudFXPlay(0x3E9);
            }
            if (i == 20) {
                HuAudFXPlay(0x3EA);
                for (j = 0; j < 4; j++) {
                    PRES_SHIFT(j, 5);
                }
            }
            HuPrcVSleep();
        }
    }
    sleepF = frandmod(60) + 60;
    HuPrcSleep(sleepF);
    for (j = 0; j < 60; j++) {
        for (i = 0; i < 4; i++) {
            if (j >= i * 5 && j <= i * 5 + 30 && order[0] != GwPlayerConf[PResPlayerOrder[i]].grp) {
                if (j == i * 5) {
                    HuAudFXPlay(0x3EA);
                    PRES_SHIFT(i, 6);
                }
                t = j - i * 5;
                Hu3DModelPosSet(PResPlayerModelId[i], PlayerPosTbl[i].x, PlayerPosTbl[i].y, PlayerPosTbl[i].z - 150.0f * t);
                Hu3DModelRotSet(PResPlayerModelId[i], t * rot[i].x, t * rot[i].y, t * rot[i].z);
                ResultCharFXUpdate(i);
                t = 0.3 + 0.7 * (1.0 - t / 30.0);
                Hu3DModelScaleSet(PResPlayerModelId[i], t, t, t);
                Hu3DModelLayerSet(PResPlayerModelId[i], 0);
                if (j == i * 5 + 30) {
                    Hu3DModelAttrSet(PResPlayerModelId[i], 1);
                }
            }
        }
        if (j == 30) {
            HuAudFXStop(loopSeNo);
        }
        HuPrcVSleep();
    }
    HuWinExOpen(MessWinId);
    HuWinInsertMesSet(MessWinId, PResCharNo[order[0] * 2], 0);
    HuWinInsertMesSet(MessWinId, PResCharNo[order[0] * 2 + 1], 1);
    HuWinInsertMesSet(MessWinId, PResTeamNameMesGet(PResCharNo[order[0] * 2], PResCharNo[order[0] * 2 + 1]), 2);
    HuWinMesSet(MessWinId, 0x9001A);
    for (j = 1; j <= 60; j++) {
        t = j / 60.0;
        for (i = 0; i < 2; i++) {
            idx = i + order[0] * 2;
            pos = center;
            pos.x += i * 140 - 70;
            PSVECSubtract(&pos, &PlayerPosTbl[idx], &pos);
            PSVECScale(&pos, &pos, HuSin(90.0f * t));
            PSVECAdd(&PlayerPosTbl[idx], &pos, &pos);
            Hu3DModelPosSetV(PResPlayerModelId[idx], &pos);
            ResultCharFXUpdate(idx);
        }
        speed -= 0.1;
        Hu3DMotionSpeedSet(StageMdlId, speed);
        if (j == 50) {
            for (i = 0; i < 4; i++) {
                PRES_SHIFT(i, 0);
            }
        }
        HuPrcVSleep();
    }
    PResComInputWait(MessWinId);
    HuWinMesWait(MessWinId);
    HuAudSStreamAllFadeOut(500);
    HuAudBGMPlay(0x47);
    HuWinExClose(MessWinId);
    i = CharModelHeightGet(PResCharNo[order[0] * 2]);
    j = CharModelHeightGet(PResCharNo[order[0] * 2 + 1]);
    if (i > j) {
        maxH = i;
    } else {
        maxH = j;
    }
    PResResultWinnerExec(maxH, order[0] * 2, order[0] * 2 + 1);
    PResBtnAWait();
}

s32 PResResultTeamOrderGet(s16 *order)
{
    s32 score[2];
    s16 i;

    for (i = 0; i < 2; i++) {
        score[i] = PResPlayer[i * 2].star + PResPlayer[i * 2 + 1].star;
        score[i] += PResPlayer[i * 2].rank + PResPlayer[i * 2 + 1].rank;
        score[i] <<= 16;
        score[i] |= PResPlayer[i * 2].coin + PResPlayer[i * 2 + 1].coin;
    }
    if (score[0] > score[1]) {
        order[0] = 0;
        order[1] = 1;
    } else if (score[0] < score[1]) {
        order[0] = 1;
        order[1] = 0;
    } else {
        order[0] = 0;
        order[1] = 0;
        return 2;
    }
    return 1;
}

static void BonusFadeCreate(s16 mdlId, s16 num, Vec *posP)
{
    Vec screenPos;
    HU3DMODEL *modelP;
    HU3DMODEL *effModelP;
    HU3DMODELID effId[4];
    HU3DPARTICLE *effP[4];
    f32 t;
    s16 i;
    s16 j;

    modelP = &Hu3DData[mdlId];
    BonusFadeAddr = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(192, 192, GX_TF_RGB565, GX_FALSE, 0), HU_MEMNUM_OVL);
    Hu3D3Dto2D(&modelP->pos, 2, &screenPos);
#ifdef TARGET_PC
    screenPos.x = PortWsEfbX(screenPos.x);
#else
    screenPos.x *= 1.1111111111111112;
#endif
    BonusFadeSize[0] = screenPos.x - 96.0f;
    BonusFadeSize[1] = screenPos.y - 96.0f;
    BonusFadeSize[2] = 192;
    BonusFadeSize[3] = 192;
    Hu3DLayerHookSet(9, BonusFadeFbCopy);
    HuPrcVSleep();
    Hu3DLayerHookReset(9);
    for (i = 0; i < num; i++) {
        effId[i] = Hu3DParticleCreate(CircleAnimP, 1100);
        Hu3DModelLayerSet(effId[i], 2);
        Hu3DModelCameraSet(effId[i], 4);
        Hu3DParticleHookSet(effId[i], BonusFadeEffHook);
        effModelP = &Hu3DData[effId[i]];
        effP[i] = effModelP->hookData;
        effP[i]->pos = modelP->pos;
        effP[i]->unk_10 = posP[i];
    }
    BonusFadeMode = 0;
    HuPrcVSleep();
    BonusFadeMode = 1;
    HuPrcVSleep();
    BonusFadeMode = 2;
    HuAudFXPlay(0x3E7);
    for (i = 0; i < 15; i++) {
        Hu3DModelTPLvlSet(mdlId, 1.0 - i / 15.0);
        if (i == 10) {
            Hu3DParManAttrSet(StarEffAnimP[0], 1);
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrSet(mdlId, 1);
    BonusFadeMode = 0;
    HuPrcSleep(30);
    BonusFadeMode = 3;
    for (i = 0; i < num; i++) {
        effP[i]->dataCnt = 0;
    }
    HuPrcSleep(40);
    BonusFadeMode = 4;
    HuAudFXPlay(0x3E8);
    for (i = 0; i < num; i++) {
        Hu3DModelAttrReset(PlayerStarMdlId[i], 1);
        Hu3DModelPosSetV(PlayerStarMdlId[i], &posP[i]);
        Hu3DModelRotSet(PlayerStarMdlId[i], 0.0f, 0.0f, 0.0f);
        Hu3DModelScaleSet(PlayerStarMdlId[i], 1.2f, 1.2f, 1.2f);
        effP[i]->dataCnt = 0;
    }
    for (j = 1; j <= 30; j++) {
        t = j / 30.0;
        for (i = 0; i < num; i++) {
            Hu3DModelScaleSet(PlayerStarMdlId[i], 1.2 * t, 1.2 * t, 1.2 * t);
            if (j == 15) {
                Hu3DParManAttrReset(StarEffAnimP[i], 1);
                Hu3DParManColorSet(StarEffAnimP[i], 0);
                Hu3DParManPosSet(StarEffAnimP[i], posP[i].x, posP[i].y, posP[i].z - 20.0f);
            }
        }
        HuPrcVSleep();
    }
    for (i = 0; i < num; i++) {
        Hu3DModelKill(effId[i]);
    }
    HuMemDirectFree(BonusFadeAddr);
}

static void BonusFadeFbCopy(s16 layerNo)
{
    if (Hu3DCameraNo == 1) {
#ifdef TARGET_PC
        port_gx_cpu_copy(BonusFadeAddr, GXGetTexBufferSize(192, 192, GX_TF_RGB565, GX_FALSE, 0)); /* PORT (readback2): BonusFadeEffHook reads these texels on the CPU */
#endif
        Hu3DFbCopyExec(BonusFadeSize[0], BonusFadeSize[1], BonusFadeSize[2], BonusFadeSize[3], GX_TF_RGB565, 0, BonusFadeAddr);
    }
}

#ifdef TARGET_PC
/* PORT (netplay): how many particles there are depends on the rendered picture, which differs between consoles (aspect, MSAA, stand-in
 * shaders).  Their scatter must therefore not draw from the game's RNG: a generator of the particle's own grid cell instead. */
static s32 BonusFadeRnd(s16 x, s16 y, s32 k)
{
    u32 z = (u32)((y * 192 + x) * 3 + k) * 0x9E3779B9u;
    z ^= z >> 16;
    z *= 0x85EBCA6Bu;
    return (s32)((z >> 13) % 10u);
}
#endif

static void BonusFadeEffHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *dataP;
    Vec dir;
    s16 pixNum;
    s16 sumR;
    s16 sumG;
    s16 sumB;
    s16 x;
    s16 y;
    s32 px;
    s32 py;
    s16 idx;
    s16 i;
    s16 pix;
    u8 *pixP;
    u8 r;
    u8 g;
    u8 b;
    s32 signY;
    s32 signX;

    if (particleP->count == 0) {
        dataP = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, dataP++) {
            dataP->scale = 0.0f;
        }
    }
    if (BonusFadeMode == 1) {
#ifdef TARGET_PC
        port_gx_cpu_sync(BonusFadeAddr, GXGetTexBufferSize(192, 192, GX_TF_RGB565, GX_FALSE, 0)); /* PORT (readback2): the copy is done when the CPU reads it */
#endif
        dataP = particleP->data;
        for (y = 0; y < 192; y += 6) {
            for (x = 0; x < 192; x += 6) {
                if (y >= 48 && y <= 144 && x >= 48 && x <= 144) {
                    pixNum = sumR = sumG = sumB = 0;
                    for (py = y; py < y + 6; py++) {
                        for (px = x; px < x + 6; px++) {
                            // ENDIAN: the GameCube framebuffer copy is big-endian RGB565 in 4x4 tiles
                            pixP = (u8 *)(((py >> 2) * 0x600 + (((px >> 2) << 5) + (px & 3) * 2) + (py & 3) * 4 * 2) + (u32)BonusFadeAddr);
                            pix = (pixP[0] << 8) | pixP[1];
                            r = (pix >> 8) & 0xF8;
                            g = (pix >> 3) & 0xFC;
                            b = (pix << 3) & 0xF8;
                            if (!(0.299 * r + 0.587 * g + 0.114 * b < 65.0)) {
                                sumR += r;
                                sumG += g;
                                sumB += b;
                                pixNum++;
                            }
                        }
                    }
                    if (pixNum != 0) {
                        dataP->color.r = sumR / pixNum;
                        dataP->color.g = sumG / pixNum;
                        dataP->color.b = sumB / pixNum;
                        dataP->pos = particleP->pos;
                        dataP->pos.x += 1.3 * (x - 96);
                        dataP->pos.y += 1.3 * (-y + 96);
                        dataP->pos.z += 30.0f;
                        dataP->accel = dataP->pos;
                        dataP->vel = dataP->accel;
                        dataP->scale = 0.1f;
#ifdef TARGET_PC
                        dataP->speedDecay = BonusFadeRnd(x, y, 0) - 5;
#else
                        dataP->speedDecay = (s32)frandmod(10) - 5;
#endif
                        if (dataP->speedDecay < 0.0f) {
                            signY = -5;
                        } else {
                            signY = 5;
                        }
                        dataP->speedDecay += signY;
#ifdef TARGET_PC
                        dataP->colorIdx = BonusFadeRnd(x, y, 1) - 5;
#else
                        dataP->colorIdx = (s32)frandmod(10) - 5;
#endif
                        if (dataP->colorIdx < 0.0f) {
                            signX = -5;
                        } else {
                            signX = 5;
                        }
                        dataP->colorIdx += signX;
#ifdef TARGET_PC
                        dataP->scaleBase = BonusFadeRnd(x, y, 2);
#else
                        dataP->scaleBase = (s32)frandmod(10);
#endif
                        dataP->time = 0;
                        dataP++;
                    }
                }
            }
        }
        DCFlushRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
        particleP->dataCnt = 0;
    } else if (BonusFadeMode == 2) {
        dataP = particleP->data;
        for (i = 0; i < particleP->maxCnt; i++, dataP++) {
            if (!(dataP->scale <= 0.0f) && dataP->scale < 15.0f) {
                dataP->scale += 1.0f;
            }
        }
        particleP->dataCnt++;
    } else if (BonusFadeMode == 3) {
        if (particleP->dataCnt <= 40) {
            dataP = particleP->data;
            for (i = 0; i < particleP->maxCnt; i++, dataP++) {
                if (!(dataP->scale <= 0.0f) && !((f32)particleP->dataCnt < dataP->scaleBase) && !((f32)particleP->dataCnt > 30.0f + dataP->scaleBase)) {
                    idx = (f32)particleP->dataCnt - dataP->scaleBase;
                    PSVECSubtract(&particleP->unk_10, &particleP->pos, &dir);
                    PSVECScale(&dir, &dir, HuSin(90.0 * (idx / 30.0)));
                    PSVECAdd(&dataP->vel, &dir, &dataP->accel);
                    pix = dataP->color.r + 5;
                    if (pix > 0xFF) {
                        dataP->color.r = 0xFF;
                    } else {
                        dataP->color.r = pix;
                    }
                    pix = dataP->color.g + 5;
                    if (pix > 0xFF) {
                        dataP->color.g = 0xFF;
                    } else {
                        dataP->color.g = pix;
                    }
                    pix = dataP->color.b + 5;
                    if (pix > 0xFF) {
                        dataP->color.b = 0xFF;
                    } else {
                        dataP->color.b = pix;
                    }
                }
            }
            DCFlushRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
            particleP->dataCnt++;
        }
    } else if (BonusFadeMode == 4) {
        if (particleP->dataCnt <= 30) {
            dataP = particleP->data;
            for (i = 0; i < particleP->maxCnt; i++, dataP++) {
                if (!(dataP->scale <= 0.0f)) {
                    dataP->color.a = (u8)(255.0 * (1.0 - HuSin(90.0 * (particleP->dataCnt / 30.0))));
                    dataP->scale *= 1.05;
                }
            }
            DCFlushRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
            particleP->dataCnt++;
        }
    }
    dataP = particleP->data;
    for (i = 0; i < particleP->maxCnt; i++, dataP++) {
        if (!(dataP->scale <= 0.0f)) {
            dataP->pos.x = dataP->accel.x + 3.0 * HuSin(dataP->time * dataP->speedDecay);
            dataP->pos.y = dataP->accel.y + 3.0 * HuCos(dataP->time * dataP->colorIdx);
            dataP->pos.z = dataP->accel.z;
            dataP->time++;
        }
    }
}

static void BGFilter(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;
    GXColor color = { 0, 0, 0, 0 };

    if (Hu3DCameraNo == 2) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(0);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 480);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        GXSetCullMode(GX_CULL_NONE);
        color.a = 160.0 * (BGFadeTime / 30.0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2s16(0, 0);
        GXPosition2s16(640, 0);
        GXPosition2s16(640, 480);
        GXPosition2s16(0, 480);
        BGFadeTime++;
        if (BGFadeTime > 30) {
            BGFadeTime = 30;
        }
    }
}

static void PlayerHover(void)
{
    HU3DMODEL *modelP;
    s16 i;

    while (1) {
        for (i = 0; i < 4; i++) {
            modelP = &Hu3DData[PResPlayerModelId[i]];
            if (PResPlayerMotion[i].motion[5] == Hu3DMotionIDGet(PResPlayerModelId[i])) {
                modelP->pos.y = (PlayerPosTbl[i].y + (f32)(((GlobalCounter + i) & 2) * 2)) - 2.0f;
            }
        }
        HuPrcVSleep();
    }
}

static void ResultCharFXUpdate(s16 no)
{
    HU3DMODEL *modelP;
    Vec pos;
    Vec pos2D;
    f32 pan;

    modelP = &Hu3DData[PResPlayerModelId[no]];
    pos = modelP->pos;
    Hu3D3Dto2D(&pos, 4, &pos2D);
    pan = (pos2D.x - 288.0f) / 288.0f;
    pan = 64.0 + 32.0 * pan;
    if (pan < 32.0f) {
        pan = 32.0f;
    }
    if (pan > 96.0f) {
        pan = 96.0f;
    }
    CharFXPan[PResCharNo[no]] = pan;
    CharFXVol[PResCharNo[no]] = 0x7F;
}

static s32 ResultCharFXPlay(s16 charNo, s16 seId)
{
    return CharFXPlayVolPan((s16)(s32)charNo, seId, CharFXVol[charNo], CharFXPan[charNo]);
}

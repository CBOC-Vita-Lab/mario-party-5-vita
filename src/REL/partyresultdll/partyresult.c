#include "REL/partyresultdll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/window.h"
#include "game/wipe.h"
#include "humath.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

PORT_GLOBAL void ObjectSetup(void);
static void PResMain(void);
static void PResPlayerCreate(void);
static void CameraMove(OMOBJ *obj);

u32 lbl_1_data_0 = 0x14000000;

static OMCAMERAVIEW StageCameraView = { { 0.0f, 250.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 7000.0f };
static OMCAMERAVIEW MainCameraView = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 1600.0f };
static OMCAMERAVIEW GuideCameraView = { { 0.0f, 150.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 140.0f };
static u32 BoardDataDir[6] = { 0xCB0000, 0xCD0000, 0xCF0000, 0xD10000, 0xD70000, 0 };

s32 lbl_1_bss_4;
s32 lbl_1_bss_8;
s32 PResLightId;
s32 PResTeamF;
s16 PResCharNo[PRES_PLAYER_MAX];
s16 PResPlayerOrder[PRES_PLAYER_MAX];
PResPlayerData PResPlayer[PRES_PLAYER_MAX];
PResMotionData PResPlayerMotion[PRES_PLAYER_MAX];
HU3DMODELID PResPlayerModelId[PRES_PLAYER_MAX * 2];
u8 lbl_1_bss_45C[0x30];
u8 PResLanguageNo;
HUPROCESS *objman;
static OMOBJ *outview;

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
    s16 i;
    s32 lang;

    OSReport("******* PRES ObjectSetup *********\n");
    objman = omInitObjMan(50, 0x2000);
    for (i = 0; BoardDataDir[i] != 0; i++) {
        HuDataDirClose(BoardDataDir[i]);
    }
    omSysPauseEnable(FALSE);
    lang = GwCommon.languageNo;
    PResLanguageNo = lang;
    Hu3DCameraCreate(7);
    Hu3DCameraPerspectiveSet(1, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(6, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(6, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSetMulti(1, &StageCameraView);
    omCameraViewSetMulti(2, &MainCameraView);
    omCameraViewSetMulti(4, &MainCameraView);
    PResLightId = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightInfinitytSet(PResLightId);
    outview = omAddObjEx(objman, 0x7FDA, 0, 0, -1, omOutViewMulti);
    outview->work[0] = 3;
    omAddObjEx(objman, 0, 0x20, 0x20, -1, CameraMove);
    Hu3DBGColorSet(0, 0, 0);
    HuWinInit(1);
    HuPrcChildCreate(PResMain, 1000, 0x3000, 0, objman);
}

static void PResMain(void)
{
    PResPlayerCreate();
    PResResultCreate();
    PResResultMain();
    PResStatCreate();
    PResStatMain();
    _ClearFlag(0x10000);
    SLSaveBoardEndExec();
    omOvlReturnEx(1, 1);
    while (1) {
        HuPrcVSleep();
    }
}

void PResExit(void)
{
    while (omSysExitReq == 0) {
        HuPrcVSleep();
    }
    WipeCreate(2, 0, 60);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    while (1) {
        HuPrcVSleep();
    }
}

static void PResPlayerCreate(void)
{
    GWPLAYER *playerP;
    PResPlayerData *pres;
    s16 charNo;
    s16 modelId;
    s16 i;
    s16 j;

    PResTeamF = GwSystem.teamF;
    if (PResTeamF != 0) {
        i = j = 0;
        for (; i < 4; i++) {
            if (GwPlayerConf[i].grp == 0) {
                PResPlayerOrder[j++] = i;
            }
        }
        for (i = 0; i < 4; i++) {
            if (GwPlayerConf[i].grp != 0) {
                PResPlayerOrder[j++] = i;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            PResPlayerOrder[i] = i;
        }
    }
    for (i = 0; i < 4; i++) {
        playerP = &GwPlayer[PResPlayerOrder[i]];
        pres = &PResPlayer[i];
        pres->charNo = playerP->charNo;
        pres->playerNo = PResPlayerOrder[i];
        pres->star = playerP->star;
        pres->coin = playerP->coin;
        pres->turnMax = GwSystem.turnMax;
        pres->bonusStat[0] = playerP->coinTotalMg;
        pres->bonusStat[1] = playerP->coinMax;
        pres->bonusStat[2] = playerP->hatenaMasuNum;
        pres->starStat[0] = playerP->handicap;
        pres->coinStat[0] = 10;
        for (j = 1; j < pres->turnMax; j++) {
            pres->starStat[j] = *(u16 *)&playerP->starStat[j];
            pres->coinStat[j] = *(u16 *)&playerP->coinStat[j];
        }
        pres->starStat[j] = playerP->star;
        pres->coinStat[j] = playerP->coin;
        pres->detail[PRES_DETAIL_STAR] = playerP->star;
        pres->detail[PRES_DETAIL_COIN] = playerP->coin;
        pres->detail[PRES_DETAIL_MGCOIN] = playerP->coinTotalMg;
        pres->detail[PRES_DETAIL_MAXCOIN] = playerP->coinMax;
        pres->detail[PRES_DETAIL_BLUE] = playerP->blueMasuNum;
        pres->detail[PRES_DETAIL_RED] = playerP->redMasuNum;
        pres->detail[PRES_DETAIL_CAPSULE] = playerP->capsuleMasuNum;
        pres->detail[PRES_DETAIL_HATENA] = playerP->hatenaMasuNum;
        pres->detail[PRES_DETAIL_KUPA] = playerP->kupaMasuNum;
        pres->detail[PRES_DETAIL_DONKEY] = playerP->donkeyMasuNum;
    }
    for (i = 0; i < 4; i++) {
        PResPlayer[i].rank = 0;
    }
    for (i = 0; i < 4; i++) {
        charNo = PResPlayer[i].charNo;
        PResCharNo[i] = charNo;
        modelId = CharModelCreate(charNo, 2);
        PResPlayerModelId[i] = modelId;
        PResPlayerMotion[i].motion[0] = CharMotionCreate(charNo, 0x8C007F);
        PResPlayerMotion[i].motion[1] = CharMotionCreate(charNo, 0x8C0003);
        PResPlayerMotion[i].motion[2] = CharMotionCreate(charNo, 0x8700DE);
        PResPlayerMotion[i].motion[3] = CharMotionCreate(charNo, 0x8C0085);
        PResPlayerMotion[i].motion[4] = CharMotionCreate(charNo, 0x8C0006);
        PResPlayerMotion[i].motion[5] = CharMotionCreate(charNo, 0x8C0082);
        PResPlayerMotion[i].motion[6] = CharMotionCreate(charNo, 0x8C002B);
        Hu3DMotionAttrSet(PResPlayerMotion[i].motion[2], 1);
        CharMotionSet(charNo, PResPlayerMotion[i].motion[0]);
        Hu3DModelAttrSet(modelId, 0x40000001);
    }
}

static void CameraMove(OMOBJ *obj)
{
    HuVecF pos;
    HuVecF offset;
    HuVecF dir;
    HuVecF yOfs;

    float rotZ;
    s8 stickPos;
    if(lbl_1_bss_4) {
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

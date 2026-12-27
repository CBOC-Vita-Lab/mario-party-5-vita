#include "game/board/main.h"
#include "game/board/effect.h"
#include "game/board/audio.h"
#include "game/board/model.h"
#include "game/board/masu.h"
#include "game/board/scroll.h"
#include "game/board/opening.h"
#include "game/board/capsule.h"
#include "game/board/branch.h"
#include "game/board/camera.h"
#include "game/board/player.h"
#include "game/board/guide.h"
#include "game/board/window.h"
#include "game/board/coin.h"
#include "game/board/com.h"
#include "game/board/status.h"

#include "game/sprite.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/pad.h"
#include "game/frand.h"

#include "datanum/w07.h"
#include "messnum/board_w07.h"

#include <math.h>
#include <string.h>

// Masu flags
#define MB7EV_HOU_FLAG MASU_FLAG_BIT(7)
#define MB7EV_CUBE_FLAG MASU_FLAG_BIT_MULTI(8, 2)
#define MB7EV_DOKANIN_FLAG (MASU_FLAG_BIT(10) | MASU_FLAG_BIT(12))
#define MB7EV_DOKAN_FLAG (MASU_FLAG_BIT(11) | MASU_FLAG_BIT(13))
#define MB7EV_KOOPAWALK_FLAG MASU_FLAG_BIT(15)

#define MB7_OBJ_MAX 11
#define MB7_BACK_MAX 24

typedef struct MB7Ev_Player_s {
    /* 0x00 */ int activeF;
    /* 0x04 */ int unk4;
    /* 0x08 */ int mode;
    /* 0x0C */ int masuId;
    /* 0x10 */ int step;
    /* 0x14 */ float timeMax;
    /* 0x18 */ int unk18;
    /* 0x1C */ float angleTarget;
    /* 0x20 */ s16 motId;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ int unk24;
    /* 0x28 */ int unk28;
    /* 0x2C */ HuVecF pos;
    /* 0x38 */ HuVecF rot;
    /* 0x44 */ HuVecF vel;
    /* 0x50 */ char unk50[0xC];
} MB7EV_PLAYER; // size 0x5C

typedef struct MB7Ev_Hou_s {
    /* 0x00 */ int step;
    /* 0x04 */ int unk4[3];
    /* 0x10 */ float angle;
    /* 0x14 */ float angleVel;
    /* 0x18 */ float alpha;
    /* 0x1C */ int fireF;
    /* 0x20 */ int unk20[4];
    /* 0x30 */ int effMdlId[4];
    /* 0x40 */ HuVecF firePos;
    /* 0x4C */ HuVecF rot;
    /* 0x58 */ char unk58[0xC];
    /* 0x64 */ HuVecF kupaPos;
    /* 0x70 */ char unk70[0x14];
} MB7EV_HOU; // size 0x84

typedef struct MB7Ev_Koopa_s {
    /* 0x00 */ int passF;
    /* 0x04 */ int nextPassF;
    /* 0x08 */ int busyF;
    /* 0x0C */ int state;
    /* 0x10 */ int masuIdPrev;
    /* 0x14 */ int masuId;
    /* 0x18 */ int turnF;
    /* 0x1C */ int landF;
    /* 0x20 */ int step;
    /* 0x24 */ float time;
    /* 0x28 */ float timeMax;
    /* 0x2C */ float accel;
    /* 0x30 */ float angleTarget;
    /* 0x34 */ int mdlId[4];
    /* 0x44 */ int motId[9];
    /* 0x68 */ int effMdlId;
    /* 0x6C */ int dataStatId;
    /* 0x70 */ int motNo;
    /* 0x74 */ int fxStep;
    /* 0x78 */ HuVecF pos;
    /* 0x84 */ HuVecF rot;
    /* 0x90 */ HuVecF vel;
    /* 0x9C */ MB7EV_HOU hou;
} MB7EV_KOOPA; // size 0x120

typedef struct MB7_Work_s {
    /* 0x000 */ int objMdlId[MB7_OBJ_MAX];
    /* 0x02C */ int backMdlId[MB7_BACK_MAX];
    /* 0x08C */ ANIMDATA *effAnim[2];
    /* 0x094 */ s16 effMdlId[4];
    /* 0x09C */ int unk9C;
    /* 0x0A0 */ MB7EV_KOOPA koopa;
    /* 0x1C0 */ MB7EV_PLAYER evPlayer[GW_PLAYER_MAX];
    /* 0x330 */ int masuNum;
    /* 0x334 */ u8 *redTbl;
} MB7_WORK; // size 0x338

typedef struct MB7SaveWork_s {
    u8 redF[2];
} MB7_SAVEWORK;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

void MB7_Create(void);
void MB7_Kill(void);
void MB7_LightSet(void);
void MB7_LightReset(void);
void MB7_MasuStub(void);
int MB7Ev_MasuWalkPre(int playerNo);
int MB7Ev_MasuWalkPost(int playerNo);
int MB7Ev_MasuHatena(int playerNo);
int MB7_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, BOOL endF);

void MB7Ev_KoopaWalk(int playerNo);
void MB7_EffDustHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_Dokan(int playerNo);
void MB7Ev_DokanIn(int playerNo);
void MB7Ev_Hou(int playerNo);

void MB7Ev_KoopaCreate(void);
void MB7Ev_KoopaMotionCreate(int no);
void MB7Ev_KoopaDataClose(void);
void MB7Ev_KoopaMotionNoSet(int no, int loopF);
void MB7Ev_KoopaMotionShiftSet(int no, int loopF);
BOOL MB7Ev_KoopaMotionCheck(void);
void MB7Ev_KoopaWalkFxPlay(void);
void MB7Ev_KoopaClose(void);
void MB7Ev_KoopaFire1Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire2Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire3Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire4Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);

void MB7Ev_MasuRedInit(void);
void MB7Ev_MasuRedClose(void);
void MB7Ev_MasuRedSet(int masuId);

float MB7_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir);
float MB7_AngleDiff(float start, float end);
unsigned int MB7Ev_BitGet(int outMask, unsigned int inMask);
unsigned int MB7Ev_MasuFlagGet(int outMask, unsigned int inMask);

static void MB7_ObjectCreate(void);
static void MB7_MainObjUpdate(OMOBJ *obj);
static void MB7Ev_KoopaWalkUpdate(void);
static void MB7Ev_KoopaWalkPlayerUpdate(void);
static void MB7Ev_KoopaWalkCoinLose(void);
static void MB7Ev_KoopaWalkDustCreate(int type);
static void MB7Ev_DokanSet(int playerNo, int masuId, BOOL inF);
static void MB7Ev_DokanPlayerSet(int playerNo, int masuId, BOOL inF);
static void MB7Ev_KoopaCube(int playerNo);
static void MB7Ev_KoopaAsibaUpdate(void);
static HU3DMODELID MB7Ev_KoopaCubeDustCreate(HuVecF *pos, int type);
static void MB7Ev_KoopaCubeDustEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB7Ev_HouPlayerUpdate(void);
static void MB7Ev_KoopaInit(void);
static int MB7Ev_RedResetWin(void);
static void MB7Ev_RedResetHook(void);

static unsigned int mb7_ObjFileTbl[MB7_OBJ_MAX] = {
    W07_HSF_obj00, W07_HSF_obj01, W07_HSF_obj02, W07_HSF_obj03,
    W07_HSF_obj04, W07_HSF_obj05, W07_HSF_obj06, W07_HSF_obj07,
    W07_HSF_obj08, W07_HSF_obj09, W07_HSF_obj10,
};

static unsigned int mb7_BackObjFileTbl[MB7_BACK_MAX] = {
    W07_HSF_back0, W07_HSF_back0, W07_HSF_back0, W07_HSF_back0, W07_HSF_back0, W07_HSF_back0,
    W07_HSF_back1, W07_HSF_back1, W07_HSF_back1, W07_HSF_back1,
    W07_HSF_back2, W07_HSF_back2, W07_HSF_back2, W07_HSF_back2, W07_HSF_back2, W07_HSF_back2,
    W07_HSF_back3, W07_HSF_back3, W07_HSF_back3, W07_HSF_back3, W07_HSF_back3, W07_HSF_back3, W07_HSF_back3, W07_HSF_back3,
};

static HuVecF mb7_BackObjPosTbl[MB7_BACK_MAX] = {
    { -685.0f, 685.0f, -4260.0f }, { 685.0f, 685.0f, -4260.0f },
    { -945.0f, 400.0f, -1120.0f }, { 945.0f, 400.0f, -1120.0f },
    { -615.0f, -315.0f, 645.0f }, { 615.0f, -315.0f, 645.0f },
    { -715.0f, -100.0f, -1600.0f }, { 715.0f, -100.0f, -1600.0f },
    { -715.0f, -100.0f, -2435.0f }, { 715.0f, -100.0f, -2435.0f },
    { -2270.0f, 1465.0f, -5835.0f }, { 2270.0f, 1465.0f, -5835.0f },
    { -3530.0f, 500.0f, -2660.0f }, { 3530.0f, 500.0f, -2660.0f },
    { -2895.0f, 500.0f, -2030.0f }, { 2895.0f, 500.0f, -2030.0f },
    { -615.0f, 1400.0f, -4950.0f }, { 615.0f, 1400.0f, -4950.0f },
    { -3025.0f, 500.0f, -3175.0f }, { 3025.0f, 500.0f, -3175.0f },
    { -2385.0f, 500.0f, -2545.0f }, { 2385.0f, 500.0f, -2545.0f },
    { -1245.0f, -400.0f, -300.0f }, { 1245.0f, -400.0f, -300.0f },
};

static float mb7_BackObjRotYTbl[MB7_BACK_MAX] = {
    -60.0f, 60.0f, -45.0f, 45.0f, 30.0f, -30.0f, 0.0f, 0.0f, 0.0f, 0.0f, -150.0f, 150.0f,
    -45.0f, 45.0f, -45.0f, 45.0f, 0.0f, 0.0f, -45.0f, 45.0f, -45.0f, 45.0f, 45.0f, -45.0f,
};

static HuVecF mb7ev_DoorPosTbl[2] = {
    { 4400.0f, 495.0f, -4000.0f },
    { -4400.0f, 495.0f, -4000.0f },
};

static HuVecF mb7ev_KoopaWalkStartPosTbl[2] = {
    { 4580.0f, 495.0f, -4260.0f },
    { -4580.0f, 495.0f, -4260.0f },
};

static OMOBJ *mb7_MainObj;
static MB7_WORK mb7_Work;
static MB7_SAVEWORK *mb7_SaveWorkP;
static MBMODELID mb7_MainMdlId;

int _prolog(void) {
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    GWPartyFSet(TRUE);
    MBObjectSetup(MBNO_WORLD_7, MB7_Create, MB7_Kill);
}

void MB7_Create(void)
{
    int boardNo = MBBoardNoGet();
    memset(&mb7_Work, 0, sizeof(MB7_WORK));
    HuAudSndGrpSetSet(MSM_GRP_BD7);
    mb7_SaveWorkP = MBSaveWorkPGet();
    MBMasuCreate(W07_BIN_masuData);
    mb7_MainMdlId = MBModelCreate(W07_HSF_map, NULL, FALSE);
    MBModelPosSet(mb7_MainMdlId, 0, 0, 0);
#ifdef TARGET_PC
    /* 16:9: the horizon and the lava lake reach the sides of the overview and the map view */
    MBModelWideExtend(mb7_MainMdlId, "grid139", 0, 6400, 2200, 0);
    MBModelWideExtend(mb7_MainMdlId, "grid139", 0, -6400, 2200, 0);
#endif
    MBModelAttrSet(mb7_MainMdlId, HU3D_MOTATTR_LOOP);
    MBScrollInit(W07_HSF_scrollCol, 21000, -2500);
    {
        HuVecF cameraPos = { 0, -1000, -4500 };
        HuVecF cameraRot = { -33, 0, 0 };
        HuVecF mapCameraPos = { 0, 0, -2500 };
        HuVecF mapCameraRot = { -78, 0, 0 };
        MBOpeningViewSet(&cameraRot, &cameraPos, 20000);
        MBMapViewCameraSet(&mapCameraRot, &mapCameraPos, 21000);
    }
    MBLightHookSet(MB7_LightSet, MB7_LightReset);
    MBCapsuleColCreate(W07_HSF_capsuleCol);
    MBBranchFlagSet(MASU_FLAG_BIT(6));
    MBBranchFlagSet(MASU_FLAG_BIT(5));
    MBMasuPathCheckHookSet(MB7_MasuPathCheck);
    if(GwSystem.last5Effect == MB_LAST5_EFF_REDKUPA) {
        MBMasuTypeChange(MASU_TYPE_RED, MASU_TYPE_KUPA);
    }
    MB7Ev_MasuRedInit();
    MB7_ObjectCreate();
    HuDataDirClose(DATA_w07);
    MBMasuWalkPreHookSet(MB7Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB7Ev_MasuWalkPost);
    MBMasuHatenaHookSet(MB7Ev_MasuHatena);
    mb7_MainObj = MBAddObj(32768, 0, 0, MB7_MainObjUpdate);
}

static void MB7_ObjectCreate(void)
{
    int i;
    int modelId;
    HuVecF pos = { 0, 0, 0 };

    for(i=0; i<MB7_OBJ_MAX; i++) {
        mb7_Work.objMdlId[i] = MB_MODEL_NONE;
    }
    for(i=0; i<MB7_BACK_MAX; i++) {
        mb7_Work.backMdlId[i] = MB_MODEL_NONE;
    }
    for(i=0; i<4; i++) {
        mb7_Work.effMdlId[i] = HU3D_MODELID_NONE;
    }
    for(i=0; i<MB7_OBJ_MAX; i++) {
        if(mb7_ObjFileTbl[i]) {
            modelId = MBModelCreate(mb7_ObjFileTbl[i], NULL, FALSE);
            mb7_Work.objMdlId[i] = modelId;
#ifdef TARGET_PC
            if(i == 0) { /* 16:9: the lava lake (see MB7_Create) */
                MBModelWideExtend(modelId, "yogan_futi", 0, 6400, 2200, 0);
                MBModelWideExtend(modelId, "yogan_futi", 0, -6400, 2200, 0);
                MBModelWideExtend(modelId, "yo_a", 0, 6400, 2200, 0);
                MBModelWideExtend(modelId, "yo_a", 0, -6400, 2200, 0);
            }
#endif
            MBModelPosSet(modelId, 0, 0, 0);
            MBMotionSpeedSet(modelId, 0);
            MBMotionShapeSpeedSet(modelId, 0);
        }
    }
    for(i=0; i<MB7_BACK_MAX; i++) {
        modelId = MBModelCreate(mb7_BackObjFileTbl[i], NULL, TRUE);
        mb7_Work.backMdlId[i] = modelId;
        MBModelPosSetV(modelId, &mb7_BackObjPosTbl[i]);
        MBModelRotSet(modelId, 0, mb7_BackObjRotYTbl[i], 0);
    }
    modelId = mb7_Work.objMdlId[0];
    if(modelId >= 0) {
        MBModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
        MBModelAttrSet(modelId, HU3D_MOTATTR_SHAPE_LOOP);
        MBMotionSpeedSet(modelId, 0.5f);
        MBMotionShapeSpeedSet(modelId, 0.5f);
    }
    modelId = mb7_Work.objMdlId[2];
    if(modelId >= 0) {
        MBModelPosSet(modelId, 0, 1495, -4645);
    }
    for(i=4; i<=10; i++) {
        modelId = mb7_Work.objMdlId[i];
        if(modelId >= 0) {
            MBModelDispSet(modelId, FALSE);
        }
    }
    Hu3DModelLayerSet(MBModelIdGet(mb7_Work.objMdlId[10]), 2);
    for(i=16; i<=24; i++) {
        modelId = mb7_Work.backMdlId[i];
        if(modelId >= 0) {
            MBModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
            MBMotionSpeedSet(modelId, 1);
        }
    }
    mb7_Work.effAnim[0] = HuSprAnimRead(HuDataReadNum(W07_ANM_effA, HU_MEMNUM_OVL));
    mb7_Work.effAnim[1] = HuSprAnimRead(HuDataReadNum(W07_ANM_effB, HU_MEMNUM_OVL));
    mb7_Work.effMdlId[0] = MBEffCreate(mb7_Work.effAnim[0], 1);
    mb7_Work.effMdlId[1] = MBEffCreate(mb7_Work.effAnim[1], 1);
}

void MB7_Kill(void)
{
    int i;
    if(mb7_MainMdlId >= 0) {
        MBModelKill(mb7_MainMdlId);
        mb7_MainMdlId = MB_MODEL_NONE;
    }
    MB7Ev_MasuRedClose();
    MBCameraModelViewSet(-1, NULL, NULL, -1, 45, 0x3F);
    for(i=0; i<MB7_OBJ_MAX; i++) {
        if(mb7_Work.objMdlId[i] >= 0) {
            MBModelKill(mb7_Work.objMdlId[i]);
        }
        mb7_Work.objMdlId[i] = MB_MODEL_NONE;
    }
    for(i=0; i<MB7_BACK_MAX; i++) {
        if(mb7_Work.backMdlId[i] >= 0) {
            MBModelKill(mb7_Work.backMdlId[i]);
        }
        mb7_Work.backMdlId[i] = MB_MODEL_NONE;
    }
    for(i=0; i<4; i++) {
        if(mb7_Work.effMdlId[i] >= 0) {
            MBEffKill(mb7_Work.effMdlId[i]);
        }
        mb7_Work.effMdlId[i] = HU3D_MODELID_NONE;
    }
}

static void MB7_MainObjUpdate(OMOBJ *obj)
{
    MBCAMERA *cameraP;
    if(MBKillCheck()) {
        if(mb7_MainObj != NULL) {
            omDelObjEx(mbObjMan, mb7_MainObj);
        }
        return;
    }
    cameraP = MBCameraGet();
}

void MB7_LightSet(void)
{
    Hu3DShadowCreate(45, 1000, 250000);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DModelLightInfoSet(MBModelIdGet(mb7_MainMdlId), 1);
    MBPreTurnHookSet(MB7Ev_RedResetHook);
}

void MB7_LightReset(void)
{
}

int MB7Ev_MasuHatena(int playerNo)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    u32 flag = masuP->flag & MASU_FLAG_MAP;
    if(flag & MB7EV_KOOPAWALK_FLAG) {
        MB7Ev_KoopaWalk(playerNo);
    } else if(flag & MB7EV_DOKAN_FLAG) {
        MB7Ev_Dokan(playerNo);
    } else if(flag & MB7EV_DOKANIN_FLAG) {
        MB7Ev_DokanIn(playerNo);
    } else if(flag & MB7EV_CUBE_FLAG) {
        MB7Ev_KoopaCube(playerNo);
    } else if(flag & MB7EV_HOU_FLAG) {
        MB7Ev_Hou(playerNo);
    }
}

void MB7_MasuStub(void)
{
}

int MB7Ev_MasuWalkPre(int playerNo)
{
}

int MB7Ev_MasuWalkPost(int playerNo)
{
    s16 masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    int flag = (u16)masuP->flag;
    return 0;
}

int MB7_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, BOOL endF)
{
    int linkNum = 0;
    int i;
    if(flag & MB7EV_DOKANIN_FLAG) {
        int masuNum = MBMasuNumGet(MASU_LAYER_DEFAULT);
        MASU *masuP;
        int dummy = 0;
        for(i=1; i<=masuNum; i++) {
            masuP = MBMasuGet(MASU_LAYER_DEFAULT, i);
            if(masuP->flag & MB7EV_DOKAN_FLAG) {
                linkTbl[linkNum++] = i;
            }
        }
    }
    if(linkNum <= 0) {
        linkNum = -1;
    }
    return linkNum;
}

void MB7Ev_KoopaWalk(int playerNo)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int flag;
    MASU *masuP;
    float zoom;
    int side;
    int seNo;
    int i;

    masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    flag = (u16)masuP->flag;
    zoom = MBCameraZoomGet();
    side = 0;
    if(masuP->pos.x < 0) {
        side = 1;
    }
    MB7Ev_KoopaInit();
    MBPlayerMotIdleSet(playerNo);
    MBMotionTimeSet(mb7_Work.objMdlId[1], 0);
    MBMotionSpeedSet(mb7_Work.objMdlId[1], 1);
    seNo = -1;
    for(i=0; i<130; i++) {
        if(i == 0) {
            seNo = HuAudFXEmiterPlay(0x616, &mb7ev_DoorPosTbl[side]);
        } else if(i == 120) {
            HuAudFXStop(seNo);
            HuAudFXEmiterPlay(0x617, &mb7ev_DoorPosTbl[side]);
        }
        HuPrcVSleep();
    }
    MBMotionSpeedSet(mb7_Work.objMdlId[1], 0);
    MB7Ev_KoopaCreate();
    MB7Ev_KoopaMotionCreate(1);
    MB7Ev_KoopaMotionCreate(3);
    MB7Ev_KoopaMotionCreate(6);
    MB7Ev_KoopaMotionCreate(7);
    MB7Ev_KoopaDataClose();
    koopaP->effMdlId = MBEffCreate(mb7_Work.effAnim[1], 128);
    MBEffHookSet(koopaP->effMdlId, MB7_EffDustHook);
    Hu3DModelLayerSet(koopaP->effMdlId, 2);
    koopaP->masuIdPrev = -1;
    koopaP->masuId = GwPlayer[playerNo].masuId;
    MB7Ev_KoopaWalkUpdate();
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    MB7Ev_KoopaWalkPlayerUpdate();
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_00, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MBCameraPosViewSet(NULL, NULL, NULL, 2800, -1, 30);
    while(koopaP->state < 11) {
        MB7Ev_KoopaWalkUpdate();
        MB7Ev_KoopaWalkPlayerUpdate();
        HuPrcVSleep();
    }
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_01, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MBCameraFocusSet(-1);
    while(koopaP->state != -1) {
        MB7Ev_KoopaWalkUpdate();
        MB7Ev_KoopaWalkPlayerUpdate();
        HuPrcVSleep();
    }
    MBMotionSpeedSet(mb7_Work.objMdlId[1], 1);
    MBMotionTimeSet(mb7_Work.objMdlId[1], 240);
    for(i=0; i<130; i++) {
        if(i == 0) {
            seNo = HuAudFXEmiterPlay(0x616, &mb7ev_DoorPosTbl[1-side]);
        } else if(i == 120) {
            HuAudFXStop(seNo);
            HuAudFXEmiterPlay(0x617, &mb7ev_DoorPosTbl[1-side]);
        }
        MB7Ev_KoopaWalkPlayerUpdate();
        HuPrcVSleep();
    }
    MBMotionTimeSet(mb7_Work.objMdlId[1], 0);
    MBMotionSpeedSet(mb7_Work.objMdlId[1], 0);
    MBEffKill(koopaP->effMdlId);
    koopaP->effMdlId = HU3D_MODELID_NONE;
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_CROSSCOPY, 1);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for(i=0; i<GW_PLAYER_MAX; i++) {
        mb7_Work.evPlayer[i].mode = -1;
    }
    MB7Ev_KoopaWalkPlayerUpdate();
    MB7Ev_KoopaClose();
    MBCameraFocusPlayerSet(playerNo);
    MBCameraSkipSet(FALSE);
    MBCameraZoomSet(zoom);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_CROSSCOPY, 30);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for(i=0; i<30.0f; i++) {
        HuPrcVSleep();
    }
}

// NONMATCHING: register allocation / local layout differs, logic equivalent
static void MB7Ev_KoopaWalkUpdate(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MASU *masuP;
    MASU *masuPrevP;
    MASU *walkP;
    int mdlId;
    int landF;
    int doneF;
    int i;
    int moveNum;
    float angleDiff;
    float absDiff;
    float rate;
    float dist;
    float jumpTime;
    float gravity;

    masuPrevP = masuP = NULL;
    if(koopaP->masuIdPrev > 0) {
        masuPrevP = MBMasuGet(MASU_LAYER_DEFAULT, koopaP->masuIdPrev);
    }
    if(koopaP->masuId > 0) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, koopaP->masuId);
    }
    mdlId = koopaP->mdlId[0];
    MB7Ev_KoopaWalkFxPlay();
    if(koopaP->turnF) {
        if(koopaP->step == 0) {
            koopaP->angleTarget = 180.0 * (atan2(masuP->pos.x - koopaP->pos.x, masuP->pos.z - koopaP->pos.z) / M_PI);
            absDiff = fabsf2(MB7_AngleDiff(koopaP->rot.y, koopaP->angleTarget));
            if(absDiff > 20.0f) {
                koopaP->timeMax = 1.0f / (0.33333334f * absDiff);
                koopaP->time = 0;
                MB7Ev_KoopaMotionShiftSet(1, TRUE);
                MBMotionSpeedSet(mdlId, 2);
                koopaP->step++;
            }
        }
        if(koopaP->step > 0) {
            koopaP->time += 1;
            rate = koopaP->time * koopaP->timeMax;
            if(rate > 1) {
                rate = 1;
            }
            MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f*rate);
            if(fabsf2(MB7_AngleDiff(koopaP->rot.y, koopaP->angleTarget)) < 5.0f) {
                koopaP->turnF = 0;
                koopaP->step = 0;
            }
            MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
            MBModelRotSetV(koopaP->mdlId[0], &koopaP->rot);
            return;
        }
    }
    landF = 0;
    doneF = 0;
    switch(koopaP->state) {
        case -1:
            break;
        case 0:
            i = 0;
            if(masuP->pos.x < 0) {
                i++;
            }
            mb7_SaveWorkP->redF[i] = 2;
            koopaP->pos = mb7ev_KoopaWalkStartPosTbl[i];
            koopaP->state = 1;
            break;
        case 1:
            if(koopaP->step == 0) {
                MBModelDispSet(mdlId, TRUE);
                MB7Ev_KoopaMotionShiftSet(1, TRUE);
                MBMotionSpeedSet(mdlId, 2);
                VECSubtract(&masuP->pos, &koopaP->pos, &koopaP->vel);
                koopaP->angleTarget = koopaP->rot.y = 180.0 * (atan2(koopaP->vel.x, koopaP->vel.z) / M_PI);
                dist = VECMag(&koopaP->vel);
                koopaP->timeMax = 0.120000005f * dist;
                VECScale(&koopaP->vel, &koopaP->vel, 1.0f/koopaP->timeMax);
                koopaP->time = 0;
                koopaP->step++;
            } else {
                koopaP->time += 1;
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->time >= 0.68f * koopaP->timeMax) {
                    koopaP->nextPassF = 1;
                    koopaP->state = 3;
                    koopaP->step = 0;
                }
            }
            break;
        case 2:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(1, TRUE);
                MBMotionSpeedSet(mdlId, 2);
                VECSubtract(&masuP->pos, &koopaP->pos, &koopaP->vel);
                koopaP->angleTarget = 180.0 * (atan2(koopaP->vel.x, koopaP->vel.z) / M_PI);
                dist = VECMag(&koopaP->vel);
                koopaP->timeMax = 0.15f * dist;
                VECScale(&koopaP->vel, &koopaP->vel, 1.0f/koopaP->timeMax);
                koopaP->time = 0;
                koopaP->step++;
            } else {
                koopaP->time += 1;
                rate = 0.06666667f * koopaP->time;
                if(rate > 1) {
                    rate = 1;
                }
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f*rate);
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->timeMax - koopaP->time < 15.0f) {
                    landF = 1;
                }
                if(koopaP->time >= koopaP->timeMax) {
                    doneF = 1;
                }
            }
            break;
        case 3:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(6, FALSE);
                koopaP->landF = 0;
                koopaP->time = 0;
                koopaP->step++;
            } else if(koopaP->step == 1) {
                koopaP->time += 1;
                if(koopaP->time >= 25.0f) {
                    VECSubtract(&masuP->pos, &koopaP->pos, &koopaP->vel);
                    koopaP->angleTarget = 180.0 * (atan2(koopaP->vel.x, koopaP->vel.z) / M_PI);
                    jumpTime = 1.0f;
                    gravity = -4900.0f;
                    koopaP->vel.x = koopaP->vel.x / jumpTime;
                    koopaP->vel.z = koopaP->vel.z / jumpTime;
                    koopaP->vel.y = (koopaP->vel.y / jumpTime) - (0.5f * jumpTime * gravity);
                    VECScale(&koopaP->vel, &koopaP->vel, 0.016666668f);
                    koopaP->timeMax = 60.0f * jumpTime;
                    koopaP->accel = 0.016666668f * (0.016666668f * gravity);
                    koopaP->time = 0;
                    koopaP->step++;
                }
            } else if(koopaP->step == 2) {
                koopaP->time += 1;
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                koopaP->vel.y += koopaP->accel;
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->time > 3.0f) {
                    MBMotionSpeedSet(mdlId, 0.95f * MBMotionSpeedGet(mdlId));
                }
                if(MBMotionTimeGet(mdlId) > 40.0f) {
                    MBMotionSpeedSet(mdlId, 0);
                    koopaP->step++;
                }
            } else if(koopaP->step == 3) {
                koopaP->time += 1;
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                koopaP->vel.y += koopaP->accel;
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->timeMax - koopaP->time < 10.0f) {
                    MBMotionSpeedSet(mdlId, 1);
                    koopaP->landF = 1;
                }
                if(koopaP->vel.y < 0) {
                    if(koopaP->pos.y - masuP->pos.y < 200.0f) {
                        koopaP->landF = 1;
                    }
                    if(koopaP->pos.y <= masuP->pos.y) {
                        koopaP->pos.y = masuP->pos.y;
                        koopaP->step++;
                        MBCameraQuakeSet(12, 50);
                        MBAudFXPlay(0x369);
                        MB7Ev_KoopaWalkDustCreate(0);
                        landF = 1;
                    }
                }
            } else if(koopaP->step == 4) {
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                if(MBMotionEndCheck(mdlId)) {
                    koopaP->landF = 0;
                    doneF = 1;
                }
            }
            break;
        case 4:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(7, FALSE);
                koopaP->time = 0;
                koopaP->step++;
            } else if(koopaP->step == 1) {
                koopaP->time += 1;
                if(koopaP->time >= 10.0f) {
                    VECSubtract(&masuP->pos, &koopaP->pos, &koopaP->vel);
                    koopaP->angleTarget = 180.0 * (atan2(koopaP->vel.x, koopaP->vel.z) / M_PI);
                    jumpTime = 0.6666667f;
                    gravity = -4900.0f;
                    koopaP->vel.x = koopaP->vel.x / jumpTime;
                    koopaP->vel.z = koopaP->vel.z / jumpTime;
                    koopaP->vel.y = (koopaP->vel.y / jumpTime) - (0.5f * jumpTime * gravity);
                    VECScale(&koopaP->vel, &koopaP->vel, 0.016666668f);
                    koopaP->timeMax = 60.0f * jumpTime;
                    koopaP->accel = 0.016666668f * (0.016666668f * gravity);
                    koopaP->time = 0;
                    koopaP->step++;
                }
            } else if(koopaP->step == 2) {
                koopaP->time += 1;
                rate = 0.06666667f * koopaP->time;
                if(rate > 1) {
                    rate = 1;
                }
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f*rate);
                koopaP->vel.y += koopaP->accel;
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->vel.y < 0) {
                    if(koopaP->pos.y <= masuP->pos.y) {
                        koopaP->pos.y = masuP->pos.y;
                        koopaP->step++;
                        MBCameraQuakeSet(12, 30.000002f);
                        MBAudFXPlay(0x369);
                        MB7Ev_KoopaWalkDustCreate(1);
                        landF = 1;
                    }
                }
            } else if(koopaP->step == 3) {
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                if(MB7Ev_KoopaMotionCheck()) {
                    doneF = 1;
                }
            }
            break;
        case 5:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(3, FALSE);
                MBAudFXPlay(0x2C9);
                koopaP->time = 0;
                koopaP->step++;
            } else if(koopaP->step == 1 && koopaP->busyF == 0 && MB7Ev_KoopaMotionCheck()) {
                doneF = 1;
            }
            break;
        case 10:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(1, TRUE);
                MBMotionSpeedSet(mdlId, 2);
                koopaP->angleTarget = 0;
                koopaP->time = 0;
                koopaP->step++;
            } else if(koopaP->step == 1) {
                koopaP->time += 1;
                rate = 0.1f * koopaP->time;
                if(rate > 1) {
                    rate = 1;
                }
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f*rate);
                if(fabsf2(MB7_AngleDiff(koopaP->rot.y, koopaP->angleTarget)) < 5.0f) {
                    MBAudFXPlay(0x2C9);
                    MB7Ev_KoopaMotionShiftSet(3, FALSE);
                    koopaP->step++;
                }
            } else if(koopaP->step == 2 && MB7Ev_KoopaMotionCheck()) {
                MB7Ev_KoopaMotionShiftSet(0, TRUE);
                koopaP->step = 0;
                koopaP->state++;
            }
            break;
        case 11:
            if(koopaP->step == 0) {
                MB7Ev_KoopaMotionShiftSet(1, TRUE);
                MBMotionSpeedSet(mdlId, 2);
                i = 0;
                if(masuP->pos.x < 0) {
                    i++;
                }
                VECSubtract(&mb7ev_KoopaWalkStartPosTbl[i], &koopaP->pos, &koopaP->vel);
                koopaP->angleTarget = 180.0 * (atan2(koopaP->vel.x, koopaP->vel.z) / M_PI);
                dist = VECMag(&koopaP->vel);
                koopaP->timeMax = 0.120000005f * dist;
                VECScale(&koopaP->vel, &koopaP->vel, 1.0f/koopaP->timeMax);
                koopaP->time = 0;
                koopaP->step++;
            } else if(koopaP->step == 1) {
                koopaP->time += 1;
                rate = 0.033333335f * koopaP->time;
                if(rate > 1) {
                    rate = 1;
                }
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f*rate);
                if(fabsf2(MB7_AngleDiff(koopaP->rot.y, koopaP->angleTarget)) < 20.0f) {
                    koopaP->step++;
                }
            } else if(koopaP->step == 2) {
                koopaP->time += 1;
                MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
                VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
                if(koopaP->time >= koopaP->timeMax) {
                    koopaP->state++;
                    koopaP->step = 0;
                }
            }
            break;
        case 12:
            koopaP->state = -1;
            break;
    }
    if(landF && MBMasuTypeGet(MASU_LAYER_DEFAULT, koopaP->masuId) == MASU_TYPE_BLUE) {
        int modelId;
        MBMasuTypeSet(MASU_LAYER_DEFAULT, koopaP->masuId, MASU_TYPE_RED);
        MB7Ev_MasuRedSet(koopaP->masuId);
        MBAudFXPlay(0x34B);
        modelId = mb7_Work.objMdlId[10];
        MBModelPosSetV(modelId, &masuP->pos);
        MBModelDispSet(modelId, TRUE);
        MBMotionTimeSet(modelId, 0);
        MBMotionSpeedSet(modelId, 1);
    }
    MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
    MBModelRotSetV(koopaP->mdlId[0], &koopaP->rot);
    if(doneF && masuP) {
        if(koopaP->passF) {
            koopaP->state = 5;
            koopaP->step = 0;
            koopaP->passF = 0;
            return;
        }
        koopaP->passF = koopaP->nextPassF;
        koopaP->nextPassF = 0;
        if(koopaP->passF == 0) {
            MBCameraFocusMasuSet(-1);
            MBCameraFocusSet(koopaP->mdlId[0]);
        } else {
            MBCameraFocusSet(-1);
            MBCameraFocusMasuSet(koopaP->masuId);
        }
        if(masuPrevP && (masuP->flag & MB7EV_KOOPAWALK_FLAG)) {
            koopaP->state = 10;
            koopaP->step = 0;
            return;
        }
        koopaP->masuIdPrev = koopaP->masuId;
        masuPrevP = masuP;
        moveNum = 0;
        do {
            walkP = masuP;
            moveNum++;
            for(i=0; i<walkP->linkNum; i++) {
                koopaP->masuId = walkP->linkTbl[i];
                masuP = MBMasuGet(MASU_LAYER_DEFAULT, koopaP->masuId);
                if(masuP->flag & MASU_FLAG_BIT(14)) {
                    break;
                }
            }
        } while((masuP->flag & MASU_FLAG_CLIMBFROM) || (masuP->flag & MASU_FLAG_CLIMBTO));
        for(i=0; i<GW_PLAYER_MAX; i++) {
            if(koopaP->masuId == GwPlayer[i].masuId) {
                moveNum = 2;
                koopaP->nextPassF = 1;
            }
        }
        if(moveNum > 1) {
            koopaP->state = 3;
            koopaP->turnF = 1;
        } else if((masuPrevP->flag & MASU_FLAG_JUMPFROM) && (masuP->flag & MASU_FLAG_JUMPTO)) {
            koopaP->state = 4;
            koopaP->turnF = 1;
        } else if((masuPrevP->flag & MASU_FLAG_CLIMBFROM) && (masuP->flag & MASU_FLAG_CLIMBTO)) {
            koopaP->state = 3;
            koopaP->turnF = 1;
        } else {
            koopaP->state = 2;
        }
        koopaP->step = 0;
    }
}

static float mb7ev_DustColTbl[4][3] = {
    { 128.0f, 128.0f, 128.0f },
    { 64.0f, 64.0f, 64.0f },
    { 64.0f, 64.0f, 192.0f },
    { 131.0f, 131.0f, 0.0f },
};

static char lbl_1_data_2A4[] = "kupa_dream_all-guru_pos";

static HuVecF mb7ev_KoopaCubePosTbl[2][2] = {
    { { -3850.0f, 1150.0f, -5780.0f }, { -3635.0f, 1150.0f, -6000.0f } },
    { { 3850.0f, 1150.0f, -5780.0f }, { 3635.0f, 1150.0f, -6000.0f } },
};

static HuVecF mb7ev_KoopaAsibaPosTbl[2] = {
    { -3925.0f, 1350.0f, -6085.0f },
    { 3925.0f, 1350.0f, -6085.0f },
};

static char lbl_1_data_304[] = "hikou_pos";

static HuVecF mb7ev_KoopaCubeDustColTbl[4] = {
    { 192.0f, 64.0f, 64.0f },
    { 0.0f, 131.0f, 131.0f },
    { 64.0f, 64.0f, 192.0f },
    { 131.0f, 131.0f, 0.0f },
};

static char lbl_1_data_340[] = "kupa_dream_all-kupa_pos";
static char lbl_1_data_358[] = "kupa_dream_all-fire_pos";

static unsigned int mb7ev_KoopaMotFileTbl[9] = {
    0x100001, 0x100002, 0x100003, 0x100004, 0x100005, 0x100007, 0x100006, 0x10000D, 0x100010,
};

static void MB7Ev_KoopaWalkPlayerUpdate(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MB7EV_PLAYER *evPlayer = &mb7_Work.evPlayer[0];
    HuVecF dir;
    HUPROCESS *processP;
    int i;

    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        switch(evPlayer->mode) {
            case 0:
                evPlayer->masuId = GwPlayer[i].masuId;
                MBPlayerPosGet(i, &evPlayer->pos);
                MBPlayerRotGet(i, &evPlayer->rot);
                evPlayer->unk4 = -1;
                evPlayer->mode++;
                break;

            case 1:
                if(koopaP->masuId == evPlayer->masuId && koopaP->landF) {
                    evPlayer->step = 0;
                    evPlayer->mode++;
                }
                break;

            case 2:
                if(evPlayer->step == 0) {
                    omVibrate(i, 12, 4, 2);
                    MBPlayerMotionNoSet(i, 10, HU3D_MOTATTR_NONE);
                    evPlayer->step++;
                } else if(evPlayer->step == 1) {
                    if(MBPlayerMotionTimeGet(i) > 30.0f) {
                        MBPlayerMotionSpeedSet(i, 0);
                        evPlayer->mode++;
                        evPlayer->step = 0;
                    }
                }
                break;

            case 3:
                if(evPlayer->step == 0) {
                    VECSubtract(&koopaP->pos, &evPlayer->pos, &dir);
                    dir.y = 0.01f;
                    if(VECMag(&dir) > 150.0f) {
                        MBPlayerMotionSpeedSet(i, 1);
                        processP = HuPrcChildCreate(MB7Ev_KoopaWalkCoinLose, 0x200D, 0x4000, 0, mbMainProcess);
                        processP->property = (void *)i;
                        evPlayer->step++;
                    }
                } else if(evPlayer->step == 1) {
                    if(MBPlayerMotionEndCheck(i)) {
                        evPlayer->mode++;
                        MBPlayerMotionNoShiftSet(i, 6, 0, 8, HU3D_MOTATTR_LOOP);
                    }
                }
                break;

            case 4:
                break;

            case -1:
                MBPlayerMotionNoSet(i, 1, HU3D_MOTATTR_LOOP);
                evPlayer->motId = -1;
                evPlayer->rot.y = 0;
                break;
        }
        MBPlayerPosSetV(i, &evPlayer->pos);
        MBPlayerRotSetV(i, &evPlayer->rot);
    }
}

static void MB7Ev_KoopaWalkCoinLose(void)
{
    MB7EV_KOOPA *koopaP;
    HUPROCESS *processP = HuPrcCurrentGet();
    koopaP = &mb7_Work.koopa;
    koopaP->busyF = TRUE;
    MBCoinAddDispExec((int)processP->property, -10, TRUE);
    processP->property = NULL;
    koopaP->busyF = FALSE;
    HuPrcEnd();
}

static void MB7Ev_KoopaWalkDustCreate(int type)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    s16 *dataP;
    Hu3DModelPosSetV(koopaP->effMdlId, &koopaP->pos);
    dataP = Hu3DData[koopaP->effMdlId].hookData;
    *dataP = type+1;
}

void MB7_EffDustHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    float angle;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->time = 0;
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->parManId = 0;
        }
        effP->mode = 0;
        effP->count = 1;
        return;
    }
    if(effP->mode != 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->parManId = effP->mode-1;
            effDataP->time = (0.4f*MBEffRandF()+0.7f)*60;
            angle = 360*MBEffRandF();
            dir.x = HuSin(angle);
            dir.z = HuCos(angle);
            dir.y = 0;
            if(effDataP->parManId == 0) {
                VECScale(&dir, &effDataP->pos, 100*(0.7f*(0.5f+0.5f*MBEffRandF())));
                effDataP->pos.y = 20+20*MBEffRandF();
                VECScale(&dir, &effDataP->vel, 1.6666666f*(15*(0.7f+0.3f*MBEffRandF())));
                effDataP->vel.y = 1.6666666f*(0.7f*(0.4f+0.6f*MBEffRandF()));
                effDataP->scale = 30+20*MBEffRandF();
                effDataP->color.a = 50+60*MBEffRandF();
            } else if(effDataP->parManId == 1) {
                VECScale(&dir, &effDataP->pos, 100*(0.7f*(0.5f+0.5f*MBEffRandF())));
                effDataP->pos.y = 20+20*MBEffRandF();
                VECScale(&dir, &effDataP->vel, 1.6666666f*(9*(0.7f+0.3f*MBEffRandF())));
                effDataP->vel.y = 1.6666666f*(1.2f*(0.4f+0.6f*MBEffRandF()));
                effDataP->scale = 30+20*MBEffRandF();
                effDataP->color.a = 40+30*MBEffRandF();
            }
            effDataP->rot.z = 360*MBEffRandF();
            angle = 0.3f+0.7f*MBEffRandF();
            effDataP->color.r = mb7ev_DustColTbl[0][0]+(mb7ev_DustColTbl[0][0]*angle);
            effDataP->color.g = mb7ev_DustColTbl[0][1]+(mb7ev_DustColTbl[0][1]*angle);
            effDataP->color.b = mb7ev_DustColTbl[0][2]+(mb7ev_DustColTbl[0][2]*angle);
        }
        effP->mode = 0;
    }
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time != 0) {
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            if(effDataP->parManId == 0) {
                effDataP->vel.x *= 0.84f;
                effDataP->vel.z *= 0.84f;
            } else if(effDataP->parManId == 1) {
                effDataP->vel.x *= 0.88f;
                effDataP->vel.z *= 0.88f;
            }
            effDataP->time--;
            if(effDataP->time <= 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            } else if(effDataP->time < 16 && effDataP->color.a >= 5) {
                effDataP->color.a -= 5;
            }
            if(effDataP->color.a >= 2) {
                effDataP->color.a -= 2;
            }
            effDataP->scale += 3;
        }
    }
}

void MB7Ev_Dokan(int playerNo)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MB7EV_PLAYER *evPlayer;
    int masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    int flag = (u16)masuP->flag;
    int destFlag;
    HuVecF guruPos;
    HuVecF pos;
    int destMasuId;
    int i;

    MBPlayerMotIdleSet(playerNo);
    MB7Ev_KoopaInit();
    destFlag = MASU_FLAG_BIT(12);
    if(flag & MASU_FLAG_BIT(11)) {
        destFlag = MASU_FLAG_BIT(10);
    }
    destMasuId = MBMasuFlagFind(MASU_LAYER_DEFAULT, destFlag, destFlag);
    Hu3DModelObjPosGet(MBModelIdGet(mb7_MainMdlId), lbl_1_data_2A4, &guruPos);
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    evPlayer = &mb7_Work.evPlayer[0];
    MBPlayerPosGet(playerNo, &evPlayer->pos);
    MBPlayerRotGet(playerNo, &evPlayer->rot);
    evPlayer->motId = MBPlayerMotionCreate(playerNo, 0x8C0061);
    MBCameraFocusPlayerSet(-1);
    MB7Ev_DokanSet(playerNo, masuId, TRUE);
    MBPlayerMotionNoShiftSet(playerNo, evPlayer->motId, 0, 8, HU3D_MOTATTR_NONE);
    MB7Ev_DokanPlayerSet(playerNo, masuId, FALSE);
    MBPlayerMotionKill(playerNo, evPlayer->motId);
    MB7Ev_DokanSet(playerNo, masuId, FALSE);
    MB7Ev_KoopaCreate();
    MB7Ev_KoopaMotionCreate(3);
    MB7Ev_KoopaMotionCreate(2);
    MB7Ev_KoopaDataClose();
    koopaP->effMdlId = MBEffCreate(mb7_Work.effAnim[1], 128);
    MBEffHookSet(koopaP->effMdlId, MB7_EffDustHook);
    Hu3DModelLayerSet(koopaP->effMdlId, 2);
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, destMasuId);
    GwPlayer[playerNo].masuId = destMasuId;
    MBPlayerPosFixPlayer(playerNo, destMasuId, TRUE);
    MBPlayerPosReset(playerNo);
    evPlayer->rot.y = 0;
    MBPlayerPosGet(playerNo, &evPlayer->pos);
    MBPlayerRotSetV(playerNo, &evPlayer->rot);
    MBPlayerMotIdleSet(playerNo);
    MBCameraFocusMasuSet(destMasuId);
    MB7Ev_DokanSet(playerNo, destMasuId, TRUE);
    MB7Ev_DokanPlayerSet(playerNo, destMasuId, TRUE);
    MB7Ev_DokanSet(playerNo, destMasuId, FALSE);
    koopaP->pos = guruPos;
    koopaP->rot.y = 180.0 * (atan2(evPlayer->pos.x - koopaP->pos.x, evPlayer->pos.z - koopaP->pos.z) / M_PI);
    MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
    MBModelRotSetV(koopaP->mdlId[0], &koopaP->rot);
    MBModelDispSet(koopaP->mdlId[0], TRUE);
    MB7Ev_KoopaMotionNoSet(2, 0);
    MBMotionTimeSet(koopaP->mdlId[0], 100);
    koopaP->pos.y += 1000;
    koopaP->vel.y = 0;
    while(guruPos.y < koopaP->pos.y) {
        koopaP->vel.y += -0.5444445f;
        VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
        if(guruPos.y > koopaP->pos.y) {
            koopaP->pos.y = guruPos.y;
        }
        MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
        HuPrcVSleep();
    }
    {
        MB7EV_KOOPA *k = &mb7_Work.koopa;
        MBEFFECT *eff;
        Hu3DModelPosSetV(k->effMdlId, &k->pos);
        eff = Hu3DData[k->effMdlId].hookData;
        eff->mode = 1;
    }
    MBPlayerMotionNoSet(playerNo, 9, HU3D_MOTATTR_NONE);
    evPlayer->angleTarget = 180.0 * (atan2(koopaP->pos.x - evPlayer->pos.x, koopaP->pos.z - evPlayer->pos.z) / M_PI);
    MBCameraQuakeSet(18, 200);
    MBAudFXPlay(0x369);
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        MBAngleMoveTo(&evPlayer->rot.y, evPlayer->angleTarget, 0.15f);
        MBPlayerRotSetV(playerNo, &evPlayer->rot);
        HuPrcVSleep();
    }
    MBPlayerMotIdleSet(playerNo);
    MBCameraFocusMasuSet(-1);
    VECSubtract(&koopaP->pos, &evPlayer->pos, &pos);
    VECScale(&pos, &pos, 0.5f);
    VECAdd(&evPlayer->pos, &pos, &pos);
    pos.y += 100;
    MBCameraPosViewSet(&pos, NULL, NULL, 2500, -1, 60);
    MB7Ev_KoopaMotionShiftSet(3, FALSE);
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        HuPrcVSleep();
    }
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_02, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MB7Ev_KoopaMotionShiftSet(2, FALSE);
    koopaP->vel.y = 16.666666f;
    for(i=0; i<100; i++) {
        if(i == 65) {
            MB7EV_KOOPA *k;
            MBEFFECT *eff;
            MBCameraQuakeSet(18, 50);
            k = &mb7_Work.koopa;
            Hu3DModelPosSetV(k->effMdlId, &k->pos);
            eff = Hu3DData[k->effMdlId].hookData;
            eff->mode = 2;
            MBAudFXPlay(0x2CC);
        }
        if(i > 70) {
            koopaP->vel.y += -0.27222225f;
            VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
            MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
        }
        HuPrcVSleep();
    }
    MBMotionSpeedSet(koopaP->mdlId[0], 0);
    MBEffKill(koopaP->effMdlId);
    koopaP->effMdlId = HU3D_MODELID_NONE;
    MB7Ev_KoopaClose();
}

static void MB7Ev_DokanSet(int playerNo, int masuId, BOOL inF)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MB7EV_PLAYER *evPlayer = &mb7_Work.evPlayer[0];
    int i;
    int mdlId = mb7_Work.objMdlId[8];
    HuVecF pos;
    float height = 100;
    float time;
    float speed;
    float scale;

    MBModelDispSet(mdlId, TRUE);
    pos = masuP->pos;
    if(inF) {
        pos.y -= height;
    }
    time = 30;
    if(inF) {
        time = 45;
    }
    if(inF) {
        MBAudFXPlay(0x618);
    }
    for(i=0; i<time; i++) {
        scale = (0.4f*i)/time;
        speed = height/time;
        if(inF) {
            pos.y += speed;
            scale += 0.8f;
        } else {
            pos.y -= speed;
            scale = 1.2f-scale;
        }
        MBModelPosSetV(mdlId, &pos);
        MBModelScaleSet(mdlId, scale, 1, scale);
        evPlayer->pos.y = pos.y+height;
        MBPlayerPosSetV(playerNo, &evPlayer->pos);
        HuPrcVSleep();
    }
    if(!inF) {
        MBModelDispSet(mdlId, FALSE);
        evPlayer->pos = masuP->pos;
        MBPlayerPosSetV(playerNo, &evPlayer->pos);
    }
}

static void MB7Ev_DokanPlayerSet(int playerNo, int masuId, BOOL inF)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MB7EV_PLAYER *evPlayer = &mb7_Work.evPlayer[0];
    float baseY = masuP->pos.y;
    float topY = evPlayer->pos.y;
    float rate;
    float scale;
    float time;
    int i;

    time = 45;
    if(inF) {
        MBModelDispSet(MBPlayerModelGet(playerNo), TRUE);
        time = 30;
    } else {
        MBAudFXPlay(0x619);
    }
    for(i=0; i<=time; i++) {
        rate = i*(1.0f/time);
        if(!inF) {
            rate = 1-rate;
        }
        scale = rate*rate;
        evPlayer->pos.y = baseY+(rate*(topY-baseY));
        MBPlayerPosSetV(playerNo, &evPlayer->pos);
        MBPlayerScaleSet(playerNo, scale, scale, scale);
        HuPrcVSleep();
    }
    if(!inF) {
        MBModelDispSet(MBPlayerModelGet(playerNo), FALSE);
    }
}

// NONMATCHING: register allocation / local layout differs, logic equivalent
void MB7Ev_DokanIn(int playerNo)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MB7EV_PLAYER *evPlayer;
    int masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    int flag = (u16)masuP->flag;
    int destFlag;
    int destMasuId;
    HuVecF guruPos;
    HuVecF pos;
    int i;

    MBPlayerMotIdleSet(playerNo);
    MB7Ev_KoopaInit();
    destFlag = MASU_FLAG_BIT(13);
    if(flag & MASU_FLAG_BIT(10)) {
        destFlag = MASU_FLAG_BIT(11);
    }
    destMasuId = MBMasuFlagFind(MASU_LAYER_DEFAULT, destFlag, destFlag);
    MB7Ev_KoopaCreate();
    MB7Ev_KoopaMotionCreate(5);
    MB7Ev_KoopaMotionCreate(2);
    MB7Ev_KoopaDataClose();
    koopaP->effMdlId = MBEffCreate(mb7_Work.effAnim[1], 128);
    MBEffHookSet(koopaP->effMdlId, MB7_EffDustHook);
    Hu3DModelLayerSet(koopaP->effMdlId, 2);
    Hu3DModelObjPosGet(MBModelIdGet(mb7_MainMdlId), lbl_1_data_2A4, &guruPos);
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    evPlayer = &mb7_Work.evPlayer[0];
    MBPlayerPosGet(playerNo, &evPlayer->pos);
    MBPlayerRotGet(playerNo, &evPlayer->rot);
    evPlayer->motId = MBPlayerMotionCreate(playerNo, 0x8C0061);
    koopaP->pos = guruPos;
    koopaP->rot.y = 180.0 * (atan2(evPlayer->pos.x - koopaP->pos.x, evPlayer->pos.z - koopaP->pos.z) / M_PI);
    MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
    MBModelRotSetV(koopaP->mdlId[0], &koopaP->rot);
    MBModelDispSet(koopaP->mdlId[0], TRUE);
    MB7Ev_KoopaMotionNoSet(2, 0);
    MBMotionTimeSet(koopaP->mdlId[0], 100);
    koopaP->pos.y += 1000;
    koopaP->vel.y = 0;
    while(guruPos.y < koopaP->pos.y) {
        koopaP->vel.y += -0.5444445f;
        VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
        if(guruPos.y > koopaP->pos.y) {
            koopaP->pos.y = guruPos.y;
        }
        MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
        HuPrcVSleep();
    }
    {
        MB7EV_KOOPA *k = &mb7_Work.koopa;
        MBEFFECT *eff;
        Hu3DModelPosSetV(k->effMdlId, &k->pos);
        eff = Hu3DData[k->effMdlId].hookData;
        eff->mode = 1;
    }
    MBPlayerMotionNoSet(playerNo, 9, HU3D_MOTATTR_NONE);
    evPlayer->angleTarget = 180.0 * (atan2(koopaP->pos.x - evPlayer->pos.x, koopaP->pos.z - evPlayer->pos.z) / M_PI);
    MBCameraQuakeSet(18, 200);
    MBAudFXPlay(0x369);
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        MBAngleMoveTo(&evPlayer->rot.y, evPlayer->angleTarget, 0.15f);
        MBPlayerRotSetV(playerNo, &evPlayer->rot);
        HuPrcVSleep();
    }
    MBPlayerMotIdleSet(playerNo);
    MBCameraFocusPlayerSet(-1);
    VECSubtract(&koopaP->pos, &evPlayer->pos, &pos);
    VECScale(&pos, &pos, 0.5f);
    VECAdd(&evPlayer->pos, &pos, &pos);
    pos.y += 100;
    MBCameraPosViewSet(&pos, NULL, NULL, 2500, -1, 30);
    MB7Ev_KoopaMotionNoSet(5, 0);
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        HuPrcVSleep();
    }
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    MBAudFXPlay(0x2CA);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_03, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MB7Ev_KoopaMotionShiftSet(2, FALSE);
    koopaP->vel.y = 16.666666f;
    for(i=0; i<100; i++) {
        if(i == 65) {
            MB7EV_KOOPA *k;
            MBEFFECT *eff;
            MBCameraQuakeSet(18, 50);
            k = &mb7_Work.koopa;
            Hu3DModelPosSetV(k->effMdlId, &k->pos);
            eff = Hu3DData[k->effMdlId].hookData;
            eff->mode = 2;
            MBAudFXPlay(0x2CC);
        }
        if(i > 70) {
            koopaP->vel.y += -0.27222225f;
            VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
            MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
        }
        HuPrcVSleep();
    }
    MBMotionSpeedSet(koopaP->mdlId[0], 0);
    MBCameraFocusPlayerSet(-1);
    MB7Ev_DokanSet(playerNo, masuId, TRUE);
    MBPlayerMotionNoShiftSet(playerNo, evPlayer->motId, 0, 8, HU3D_MOTATTR_NONE);
    {
        MASU *m = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
        MB7EV_PLAYER *ep = &mb7_Work.evPlayer[0];
        float baseY = m->pos.y;
        float topY = ep->pos.y;
        float frames = 45;
        float rate;
        float scale;
        int j;
        MBAudFXPlay(0x619);
        for(j=0; j<=frames; j++) {
            rate = j*(1.0f/frames);
            rate = 1-rate;
            scale = rate*rate;
            ep->pos.y = baseY+(rate*(topY-baseY));
            MBPlayerPosSetV(playerNo, &ep->pos);
            MBPlayerScaleSet(playerNo, scale, scale, scale);
            HuPrcVSleep();
        }
    }
    MBModelDispSet(MBPlayerModelGet(playerNo), FALSE);
    MBPlayerMotionKill(playerNo, evPlayer->motId);
    MB7Ev_DokanSet(playerNo, masuId, FALSE);
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, destMasuId);
    GwPlayer[playerNo].masuId = destMasuId;
    MBPlayerPosFixPlayer(playerNo, destMasuId, TRUE);
    MBPlayerPosReset(playerNo);
    evPlayer->rot.y = 0;
    MBPlayerPosGet(playerNo, &evPlayer->pos);
    MBPlayerRotSetV(playerNo, &evPlayer->rot);
    MBPlayerMotIdleSet(playerNo);
    MBCameraFocusMasuSet(destMasuId);
    MB7Ev_DokanSet(playerNo, destMasuId, TRUE);
    {
        MASU *m = MBMasuGet(MASU_LAYER_DEFAULT, destMasuId);
        MB7EV_PLAYER *ep = &mb7_Work.evPlayer[0];
        float baseY = m->pos.y;
        float topY = ep->pos.y;
        float rate;
        float scale;
        float frames = 45;
        int j;
        MBModelDispSet(MBPlayerModelGet(playerNo), TRUE);
        frames = 30;
        for(j=0; j<=frames; j++) {
            rate = j*(1.0f/frames);
            scale = rate*rate;
            ep->pos.y = baseY+(rate*(topY-baseY));
            MBPlayerPosSetV(playerNo, &ep->pos);
            MBPlayerScaleSet(playerNo, scale, scale, scale);
            HuPrcVSleep();
        }
    }
    MB7Ev_DokanSet(playerNo, destMasuId, FALSE);
    MBEffKill(koopaP->effMdlId);
    koopaP->effMdlId = HU3D_MODELID_NONE;
    MB7Ev_KoopaClose();
}

// NONMATCHING: register allocation / local layout differs, logic equivalent
static void MB7Ev_KoopaCube(int playerNo)
{
    MB7EV_PLAYER *evPlayer;
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    MASU *linkMasuP;
    int linkMasuId = -1;
    int side;
    int choice;
    int dustId;
    int dustId2;
    int mdlId;
    int i, j;
    float sinVal;
    int jumpTime;
    HuVecF camRot;
    HuVecF camPos;
    HuVecF cubePos;
    HuVecF cubeVel;
    int seNo;

    for(i=0; i<masuP->linkNum; i++) {
        linkMasuP = MBMasuGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]);
        if(linkMasuP->flag & (MASU_FLAG_BIT(5)|MASU_FLAG_BIT(6))) {
            linkMasuId = masuP->linkTbl[i];
            break;
        }
    }
    if(linkMasuId < 0) {
        return;
    }
    side = 0;
    if(linkMasuP->pos.x >= 0) {
        side = 1;
    }
    MB7Ev_KoopaInit();
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    evPlayer = &mb7_Work.evPlayer[0];
    MBPlayerPosGet(playerNo, &evPlayer->pos);
    MBPlayerRotGet(playerNo, &evPlayer->rot);
    MBPlayerMotionNoShiftSet(playerNo, 2, 0, 8, HU3D_MOTATTR_LOOP);
    evPlayer->angleTarget = 180.0 * (atan2(linkMasuP->pos.x - evPlayer->pos.x, linkMasuP->pos.z - evPlayer->pos.z) / M_PI);
    for(i=0; i<30.0f; i++) {
        MBAngleMoveTo(&evPlayer->rot.y, evPlayer->angleTarget, 0.15f);
        MBPlayerRotSetV(playerNo, &evPlayer->rot);
        HuPrcVSleep();
    }
    MB7Ev_KoopaCreate();
    MB7Ev_KoopaMotionCreate(3);
    MB7Ev_KoopaDataClose();
    VECSubtract(&linkMasuP->pos, &evPlayer->pos, &evPlayer->vel);
    sinVal = VECMag(&evPlayer->vel);
    evPlayer->timeMax = 0.060000002f * sinVal;
    VECScale(&evPlayer->vel, &evPlayer->vel, 1.0f/evPlayer->timeMax);
    evPlayer->rot.y = evPlayer->angleTarget;
    MBPlayerMotionNoShiftSet(playerNo, 3, 0, 8, HU3D_MOTATTR_LOOP);
    MBPlayerPosFixPlayer(playerNo, linkMasuId, FALSE);
    for(i=0; i<evPlayer->timeMax; i++) {
        VECAdd(&evPlayer->pos, &evPlayer->vel, &evPlayer->pos);
        MBPlayerPosSetV(playerNo, &evPlayer->pos);
        MBPlayerRotSetV(playerNo, &evPlayer->rot);
        HuPrcVSleep();
    }
    MBPlayerMotIdleSet(playerNo);
    mdlId = mb7_Work.objMdlId[7];
    MBMotionSpeedSet(mdlId, 1);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MBModelDispSet(mdlId, TRUE);
    MBModelHookSet(mdlId, lbl_1_data_304, koopaP->mdlId[0]);
    koopaP->pos = mb7ev_KoopaAsibaPosTbl[side];
    koopaP->pos.y += 500;
    koopaP->timeMax = 120;
    koopaP->vel.y = -1000/koopaP->timeMax;
    koopaP->rot.y = koopaP->angleTarget = 180+evPlayer->angleTarget;
    MBModelDispSet(koopaP->mdlId[0], TRUE);
    MBCameraFocusPlayerSet(-1);
    VECSubtract(&mb7ev_KoopaAsibaPosTbl[side], &evPlayer->pos, &camPos);
    VECScale(&camPos, &camPos, 0.75f);
    VECAdd(&evPlayer->pos, &camPos, &camPos);
    camPos.y -= 350;
    MBCameraPosViewSet(&camPos, NULL, NULL, 3000, -1, 120);
    MBCameraRotGet(&camRot);
    for(i=0; i<koopaP->timeMax; i++) {
        if(i > 0.7f*koopaP->timeMax) {
            koopaP->vel.y *= 0.9f;
        }
        MB7Ev_KoopaAsibaUpdate();
        HuPrcVSleep();
    }
    koopaP->vel.y = 0;
    MB7Ev_KoopaMotionShiftSet(3, FALSE);
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_04, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        HuPrcVSleep();
    }
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    HuPrcVSleep();
    HuPrcVSleep();
    for(i=0; i<2; i++) {
        mdlId = mb7_Work.objMdlId[i+4];
        MBModelDispSet(mdlId, TRUE);
        MBModelPosSetV(mdlId, &mb7ev_KoopaCubePosTbl[side][i]);
        MBModelRotSet(mdlId, 0, evPlayer->angleTarget, 0);
    }
    MBAudFXPlay(0x620);
    for(i=0; i<=16; i++) {
        sinVal = 90.0f*(0.0625f*i);
        sinVal = HuSin(sinVal);
        for(j=0; j<2; j++) {
            MBModelScaleSet(mb7_Work.objMdlId[j+4], sinVal, sinVal, sinVal);
        }
        HuPrcVSleep();
    }
    MBWinCreateChoice(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_05, HUWIN_SPEAKER_KOOPA, 0);
    if(GwPlayer[playerNo].comF) {
        if(MBEffSRandF() >= 0) {
            MBComChoiceSetUp();
        } else {
            MBComChoiceSetDown();
        }
    }
    MBTopWinWait();
    choice = MBWinLastChoiceGet() & 1;
    MBTopWinKill();
    cubePos = evPlayer->pos;
    cubePos.y += 275;
    VECSubtract(&cubePos, &mb7ev_KoopaCubePosTbl[side][choice], &cubeVel);
    VECScale(&cubeVel, &cubeVel, 0.033333335f);
    cubePos = mb7ev_KoopaCubePosTbl[side][choice];
    MBModelDispSet(mb7_Work.objMdlId[5-choice], FALSE);
    dustId = MB7Ev_KoopaCubeDustCreate(&mb7ev_KoopaCubePosTbl[side][1-choice], 1-choice);
    MBAudFXPlay(0x621);
    for(i=0; i<30.0f; i++) {
        VECAdd(&cubePos, &cubeVel, &cubePos);
        MBModelPosSetV(mb7_Work.objMdlId[choice+4], &cubePos);
        HuPrcVSleep();
    }
    MBEffKill(dustId);
    MBPlayerMotionNoShiftSet(playerNo, 2, 0, 8, HU3D_MOTATTR_LOOP);
    for(i=0; i<30.0f; i++) {
        MBAngleMoveTo(&evPlayer->rot.y, camRot.y, 0.15f);
        MBPlayerRotSetV(playerNo, &evPlayer->rot);
        MB7Ev_KoopaAsibaUpdate();
        HuPrcVSleep();
    }
    koopaP->angleTarget = koopaP->rot.y;
    MBPlayerMotionNoSet(playerNo, 11, HU3D_MOTATTR_NONE);
    jumpTime = 0;
    for(i=0; i<42; i++) {
        if(i >= 27) {
            if(i == 27) {
                MBAudFXPlay(0x32E);
            }
            jumpTime++;
            sinVal = HuSin(12.0f*jumpTime);
            cubeVel = cubePos;
            cubeVel.y += 100*sinVal;
            MBModelPosSetV(mb7_Work.objMdlId[choice+4], &cubeVel);
            MBModelScaleSet(mb7_Work.objMdlId[choice+4], 1+(0.5f*sinVal), 1-(0.5f*sinVal), 1+(0.5f*sinVal));
        }
        HuPrcVSleep();
    }
    while(!MBPlayerMotionEndCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotIdleSet(playerNo);
    for(i=0; i<2; i++) {
        int hideMdlId = mb7_Work.objMdlId[i+4];
        MBModelDispSet(hideMdlId, FALSE);
    }
    dustId2 = MB7Ev_KoopaCubeDustCreate(&cubePos, choice);
    MBCameraQuakeSet(60, 50);
    seNo = MBAudFXPlay(0x61A);
    for(i=0; i<60; i++) {
        if(i == 30) {
            MBAudFXStop(seNo);
        }
        HuPrcVSleep();
    }
    MBEffKill(dustId2);
    if(MBEffSRandF() >= 0) {
        mdlId = mb7_Work.objMdlId[6];
        MBModelPosSetV(mdlId, &evPlayer->pos);
        MBMotionTimeSet(mdlId, 0);
        MBMotionSpeedSet(mdlId, 1);
        MBModelDispSet(mdlId, TRUE);
        MBAudFXPlay(0x61C);
        MBPlayerMotionNoSet(playerNo, 9, HU3D_MOTATTR_NONE);
        i = 0;
        while(!MBPlayerMotionEndCheck(playerNo)) {
            i++;
            if(i == 10) {
                omVibrate(playerNo, 12, 6, 6);
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 54);
            }
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 6, 0, 8, HU3D_MOTATTR_LOOP);
        while(!MBMotionEndCheck(mdlId)) {
            HuPrcVSleep();
        }
        MBModelDispSet(mdlId, FALSE);
        MBCoinAddDispExec(playerNo, -(MBPlayerCoinGet(playerNo) >> 1), TRUE);
    } else {
        mdlId = mb7_Work.objMdlId[3];
        MBMotionTimeSet(mdlId, 0);
        MBMotionSpeedSet(mdlId, 1);
        evPlayer->motId = MBPlayerMotionCreate(playerNo, 0x8C003F);
        MBPlayerMotionNoSet(playerNo, 9, HU3D_MOTATTR_NONE);
        evPlayer->vel.x = evPlayer->vel.y = evPlayer->vel.z = 0;
        for(i=0; i<10; i++) {
            if((i & 3) == 0) {
                MBAudFXPlay(0x61B);
            }
            HuPrcVSleep();
        }
        for(i=0; i<60.0f; i++) {
            if(((i+10) & 3) == 0 && i < 20) {
                MBAudFXPlay(0x61B);
            }
            if(i == 15) {
                MBPlayerMotionNoShiftSet(playerNo, evPlayer->motId, 0, 8, HU3D_MOTATTR_NONE);
            } else if(i == 30) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
            }
            if((i & 15) == 0) {
                omVibrate(playerNo, 12, 6, 6);
            }
            evPlayer->vel.y -= 0.5444445f;
            VECAdd(&evPlayer->pos, &evPlayer->vel, &evPlayer->pos);
            MBPlayerPosSetV(playerNo, &evPlayer->pos);
            MBCameraPosTargetGet(&camPos);
            camPos.y += evPlayer->vel.y;
            MBCameraPosTargetSetV(&camPos);
            HuPrcVSleep();
        }
        while(WipeCheckEnd()) {
            HuPrcVSleep();
        }
        masuId = MBMasuFlagFind(MASU_LAYER_DEFAULT, MASU_FLAG_START, MASU_FLAG_START);
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
        MBPlayerPosFixPlayer(playerNo, masuId, TRUE);
        GwPlayer[playerNo].masuId = masuId;
        MBPlayerPosReset(playerNo);
        MBPlayerMotionNoSet(playerNo, 6, HU3D_MOTATTR_LOOP);
        MBPlayerRotSet(playerNo, 0, 0, 0);
        MBPlayerPosGet(playerNo, &evPlayer->pos);
        for(i=0; i<GW_PLAYER_MAX; i++) {
            if(i != playerNo) {
                MBModelDispSet(MBPlayerModelGet(i), FALSE);
            }
        }
        MBCameraSkipSet(FALSE);
        MBCameraFocusPlayerSet(-1);
        camPos = evPlayer->pos;
        camPos.y += 150;
        MBCameraPosViewSet(&camPos, NULL, NULL, 2500, -1, 1);
        for(i=0; i<10; i++) {
            HuPrcVSleep();
        }
        WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
        MBMotionTimeSet(mdlId, 0);
        MBMotionSpeedSet(mdlId, 0);
        MBPlayerMotionKill(playerNo, evPlayer->motId);
        evPlayer->motId = -1;
        while(WipeCheckEnd()) {
            HuPrcVSleep();
        }
        koopaP->pos = masuP->pos;
        koopaP->pos.y += 1000;
        koopaP->pos.z -= 400;
        koopaP->timeMax = 120;
        koopaP->vel.y = -1000/koopaP->timeMax;
        koopaP->rot.y = koopaP->angleTarget = 0;
        for(i=0; i<koopaP->timeMax; i++) {
            if(i > 0.7f*koopaP->timeMax) {
                koopaP->vel.y *= 0.9f;
            }
            MB7Ev_KoopaAsibaUpdate();
            HuPrcVSleep();
        }
        koopaP->vel.y = 0;
    }
    MB7Ev_KoopaMotionShiftSet(3, FALSE);
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_06, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        HuPrcVSleep();
    }
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    koopaP->timeMax = 120;
    koopaP->vel.y = 0;
    for(i=0; i<koopaP->timeMax; i++) {
        if(koopaP->vel.y < 11.666666f) {
            koopaP->vel.y += 0.2777778f;
        }
        MB7Ev_KoopaAsibaUpdate();
        HuPrcVSleep();
    }
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_CROSSCOPY, 1);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    MBModelHookReset(mb7_Work.objMdlId[7]);
    MB7Ev_KoopaClose();
    MBModelDispSet(mb7_Work.objMdlId[7], FALSE);
    for(i=0; i<GW_PLAYER_MAX; i++) {
        MBModelDispSet(MBPlayerModelGet(i), TRUE);
    }
    MBPlayerPosFixPlayer(playerNo, masuId, TRUE);
    GwPlayer[playerNo].masuId = masuId;
    MBPlayerPosReset(playerNo);
    MBPlayerMotionNoSet(playerNo, 1, HU3D_MOTATTR_LOOP);
    MBPlayerRotSet(playerNo, 0, 0, 0);
    MBCameraFocusMasuSet(masuId);
    MBCameraSkipSet(FALSE);
    MBCameraZoomSet(2000);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_CROSSCOPY, 30);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for(i=0; i<30.0f; i++) {
        HuPrcVSleep();
    }
}

static void MB7Ev_KoopaAsibaUpdate(void)
{
    int mdlId = mb7_Work.objMdlId[7];
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MBModelDispSet(mdlId, TRUE);
    MBAngleMoveTo(&koopaP->rot.y, koopaP->angleTarget, 0.15f);
    VECAdd(&koopaP->pos, &koopaP->vel, &koopaP->pos);
    MBModelPosSetV(mdlId, &koopaP->pos);
    MBModelRotSetV(mdlId, &koopaP->rot);
    MBModelPosSet(koopaP->mdlId[0], 0, 0, 0);
    MBModelRotSet(koopaP->mdlId[0], 0, 0, 0);
}

static HU3DMODELID MB7Ev_KoopaCubeDustCreate(HuVecF *pos, int type)
{
    int mdlId = MBEffCreate(mb7_Work.effAnim[1], 64);
    s16 *dataP;
    MBEffHookSet(mdlId, MB7Ev_KoopaCubeDustEffHook);
    Hu3DModelLayerSet(mdlId, 2);
    Hu3DModelPosSetV(mdlId, pos);
    dataP = Hu3DData[mdlId].hookData;
    *dataP = type;
    return mdlId;
}

static void MB7Ev_KoopaCubeDustEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    float angle;
    float shade;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->time = 1;
            effDataP->parManId = (0.3f*MBEffRandF()+0.4f)*60;
            angle = 360*MBEffSRandF();
            dir.x = HuSin(angle);
            dir.z = HuCos(angle);
            dir.y = 1+HuSin(360*MBEffRandF());
            if(dir.y > 1) {
                dir.y -= 2;
            }
            shade = 0.5f+0.5f*dir.y;
            shade *= 0.7f;
            VECScale(&dir, &effDataP->pos, 100*(0.5f*(0.5f+0.5f*MBEffRandF())));
            VECScale(&dir, &effDataP->vel, 1.6666666f*(1.5f*(0.7f+0.3f*MBEffRandF())));
            effDataP->rot.z = 360*MBEffRandF();
            effDataP->scale = 60+60*MBEffRandF();
            effDataP->color.a = 50+80*MBEffRandF();
            angle = (0.7f*shade)+0.3f*MBEffRandF();
            effDataP->color.r = mb7ev_KoopaCubeDustColTbl[effP->mode*2].x+(angle*mb7ev_KoopaCubeDustColTbl[effP->mode*2+1].x);
            effDataP->color.g = mb7ev_KoopaCubeDustColTbl[effP->mode*2].y+(angle*mb7ev_KoopaCubeDustColTbl[effP->mode*2+1].y);
            effDataP->color.b = mb7ev_KoopaCubeDustColTbl[effP->mode*2].z+(angle*mb7ev_KoopaCubeDustColTbl[effP->mode*2+1].z);
        }
        effP->count = 1;
    }
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time != 0) {
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.y += 0.27222225f;
            effDataP->parManId--;
            if(effDataP->parManId <= 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            } else if(effDataP->parManId < 10 && effDataP->color.a >= 10) {
                effDataP->color.a -= 10;
            }
            if(effDataP->color.a >= 10) {
                effDataP->color.a -= 2;
            }
            effDataP->scale += 4;
        }
    }
}

void MB7Ev_Hou(int playerNo)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MB7EV_PLAYER *evPlayer;
    HuVecF kupaPos;
    HuVecF emitPos;
    HuVecF camPos;
    HuVecF rot;
    MASU *masuP;
    int masuId;
    int seNo;
    int flag;
    int mdlId;
    int doneF;
    int i;

    seNo = -1;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    flag = (u16)masuP->flag;
    MB7Ev_KoopaInit();
    MBCameraFocusPlayerSet(-1);
    MBCameraPlayerViewSet(playerNo, NULL, NULL, 1500, -1, 30);
    MBPlayerMotionNoShiftSet(playerNo, 2, 0, 8, HU3D_MOTATTR_LOOP);
    for(i=0; i<30.0f; i++) {
        MBPlayerRotGet(playerNo, &rot);
        MBAngleMoveTo(&rot.y, 0, 0.15f);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    evPlayer = &mb7_Work.evPlayer[0];
    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        masuId = GwPlayer[i].masuId;
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
        if(masuP->flag & MB7EV_HOU_FLAG) {
            evPlayer->activeF = TRUE;
            evPlayer->masuId = masuId;
        }
    }
    MB7Ev_HouPlayerUpdate();
    MB7Ev_KoopaCreate();
    MB7Ev_KoopaMotionCreate(3);
    MB7Ev_KoopaMotionCreate(2);
    MB7Ev_KoopaMotionCreate(8);
    MB7Ev_KoopaDataClose();
    MBPlayerMotionNoSet(playerNo, 9, HU3D_MOTATTR_NONE);
    MBCameraQuakeSet(18, 200);
    MBAudFXPlay(0x369);
    for(i=0; i<18.0f; i++) {
        HuPrcVSleep();
    }
    MBPlayerMotIdleSet(playerNo);
    memset(houP, 0, sizeof(MB7EV_HOU));
    mdlId = mb7_Work.objMdlId[2];
    Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_340, &kupaPos);
    Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_358, &houP->firePos);
    houP->kupaPos = kupaPos;
    MBMotionSpeedSet(mb7_Work.objMdlId[9], 1);
    MBModelAttrSet(mb7_Work.objMdlId[9], HU3D_MOTATTR_LOOP);
    koopaP->pos = kupaPos;
    koopaP->pos.z -= 120.00001f;
    MBModelPosSetV(koopaP->mdlId[0], &koopaP->pos);
    MBModelDispSet(koopaP->mdlId[0], TRUE);
    MBCameraFocusPlayerSet(-1);
    camPos = kupaPos;
    camPos.z += 500;
    MBCameraPosViewSet(&camPos, NULL, NULL, 3000, -1, 60);
    MBAudFXPlay(0x2C9);
    MB7Ev_KoopaMotionShiftSet(3, FALSE);
    while(!MBMotionEndCheck(koopaP->mdlId[0])) {
        HuPrcVSleep();
    }
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_07, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MB7Ev_KoopaMotionShiftSet(8, FALSE);
    houP->effMdlId[0] = MBEffCreate(mb7_Work.effAnim[0], 256);
    MBEffHookSet(houP->effMdlId[0], MB7Ev_KoopaFire1Hook);
    Hu3DModelLayerSet(houP->effMdlId[0], 2);
    Hu3DModelPosSet(houP->effMdlId[0], 0, 0, 0);
    houP->effMdlId[1] = MBEffCreate(mb7_Work.effAnim[0], 64);
    MBEffHookSet(houP->effMdlId[1], MB7Ev_KoopaFire2Hook);
    Hu3DModelLayerSet(houP->effMdlId[1], 2);
    Hu3DModelPosSet(houP->effMdlId[1], 0, 0.05f, 0.05f);
    houP->effMdlId[2] = MBEffCreate(mb7_Work.effAnim[0], 64);
    MBEffHookSet(houP->effMdlId[2], MB7Ev_KoopaFire3Hook);
    Hu3DModelLayerSet(houP->effMdlId[2], 2);
    Hu3DModelPosSet(houP->effMdlId[2], 0, -0.05f, -0.05f);
    houP->effMdlId[3] = MBEffCreate(mb7_Work.effAnim[0], 64);
    MBEffHookSet(houP->effMdlId[3], MB7Ev_KoopaFire4Hook);
    Hu3DModelLayerSet(houP->effMdlId[3], 2);
    Hu3DModelPosSet(houP->effMdlId[3], 0, 0, -0.05f);
    doneF = FALSE;
    while(!doneF) {
        switch(houP->step) {
            case 0:
                houP->angle = 0;
                houP->angleVel = 0;
                houP->alpha = 0;
                houP->fireF = FALSE;
                koopaP->timeMax = 1;
                houP->step++;
                seNo = HuAudFXEmiterPlay(0x61D, &kupaPos);
                // fallthrough
            case 1:
                houP->angle += houP->angleVel;
                if(houP->angle > -45.0f) {
                    if(houP->angleVel > -1.0f) {
                        houP->angleVel += -0.02f;
                    }
                } else if(houP->angle < -80.0f && houP->angleVel < -0.33333334f) {
                    houP->angleVel += 0.02f;
                }
                if(!(houP->angle > -100.0f)) {
                    houP->fireF = TRUE;
                    houP->angle = -100;
                    houP->angleVel = 0;
                    houP->step++;
                    HuAudFXStop(seNo);
                    seNo = HuAudFXEmiterPlay(0x61F, &emitPos);
                }
                break;

            case 2:
                HuAudFXEmiterUpDate(seNo, &emitPos);
                houP->alpha += 0.05f*(1-houP->alpha);
                houP->angle += houP->angleVel;
                if(houP->angle < 0) {
                    if(houP->angleVel < 0.5f) {
                        houP->angleVel += 0.01f;
                    }
                } else if(houP->angle > 100.0f && houP->angleVel > 0.33333334f) {
                    houP->angleVel += -0.015000001f;
                }
                if(!(houP->angle < 115.0f)) {
                    houP->angle = 115;
                    houP->angleVel = 0;
                    houP->fireF = FALSE;
                    MBAudFXStop(seNo);
                    houP->step++;
                    seNo = HuAudFXEmiterPlay(0x61D, &kupaPos);
                }
                break;

            case 3:
                houP->alpha *= 0.95f;
                houP->angle += houP->angleVel;
                if(houP->angle > 45.0f) {
                    if(houP->angleVel > -1.0f) {
                        houP->angleVel += -0.02f;
                    }
                } else if(houP->angle < 20.0f && houP->angleVel < -0.33333334f) {
                    houP->angleVel += 0.02f;
                }
                if(houP->angle > 0) {
                    break;
                }
                houP->angle = 0;
                houP->step++;
                HuAudFXStop(seNo);
                MBAudFXPlay(0x61E);
                // fallthrough: the last step ends the sequence at once
            case 4:
                doneF = TRUE;
                break;
        }
        houP->rot.y = houP->angle;
        MBModelRotSetV(mdlId, &houP->rot);
        Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_340, &kupaPos);
        Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_358, &houP->firePos);
        houP->kupaPos = kupaPos;
        koopaP->timeMax *= 0.93f;
        kupaPos.x = kupaPos.x+((-50*koopaP->timeMax)-50)*HuSin(houP->rot.y);
        kupaPos.z = kupaPos.z+((-50*koopaP->timeMax)-50)*HuCos(houP->rot.y);
        MBModelPosSetV(koopaP->mdlId[0], &kupaPos);
        MBModelRotSetV(koopaP->mdlId[0], &houP->rot);
        if(houP->alpha <= 0 || houP->fireF == FALSE) {
            MBModelDispSet(mb7_Work.objMdlId[9], FALSE);
        } else {
            MBModelDispSet(mb7_Work.objMdlId[9], TRUE);
            MBModelPosSet(mb7_Work.objMdlId[9], houP->firePos.x, houP->firePos.y-60.000004f, houP->firePos.z);
            MBModelRotSetV(mb7_Work.objMdlId[9], &houP->rot);
            MBModelScaleSet(mb7_Work.objMdlId[9], houP->alpha, houP->alpha, houP->alpha);
        }
        emitPos.x = 250*(houP->alpha*HuSin(houP->rot.y));
        emitPos.z = 250*(houP->alpha*HuCos(houP->rot.y));
        emitPos.y = houP->firePos.y;
        MB7Ev_HouPlayerUpdate();
        evPlayer = &mb7_Work.evPlayer[0];
        for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
            if(evPlayer->activeF && evPlayer->mode < 3) {
                doneF = FALSE;
            }
        }
        HuPrcVSleep();
    }
    MBEffKill(houP->effMdlId[0]);
    MBEffKill(houP->effMdlId[1]);
    MBEffKill(houP->effMdlId[2]);
    MBEffKill(houP->effMdlId[3]);
    houP->effMdlId[0] = houP->effMdlId[1] = houP->effMdlId[2] = houP->effMdlId[3] = -1;
    MB7Ev_KoopaMotionShiftSet(0, TRUE);
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_08, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MB7Ev_KoopaMotionShiftSet(2, FALSE);
    camPos = kupaPos;
    camPos.z -= 80;
    for(i=0; i<100; i++) {
        kupaPos.z += 0.15f*(camPos.z-kupaPos.z);
        MBModelPosSetV(koopaP->mdlId[0], &kupaPos);
        if(i == 65) {
            MBCameraQuakeSet(18, 50);
            MBAudFXPlay(0x2CC);
        }
        HuPrcVSleep();
    }
    MBMotionSpeedSet(koopaP->mdlId[0], 0);
    WipeColorSet(0, 0, 0);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_CROSSCOPY, 1);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    evPlayer = &mb7_Work.evPlayer[0];
    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        if(evPlayer->activeF) {
            evPlayer->mode = -1;
        }
    }
    MB7Ev_HouPlayerUpdate();
    MB7Ev_KoopaClose();
    MBCameraFocusPlayerSet(playerNo);
    MBCameraSkipSet(FALSE);
    MBCameraZoomSet(2000);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_CROSSCOPY, 30);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for(i=0; i<30.0f; i++) {
        HuPrcVSleep();
    }
}

static void MB7Ev_HouPlayerUpdate(void)
{
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MB7EV_PLAYER *evPlayer = &mb7_Work.evPlayer[0];
    MASU *masuP;
    int capNum;
    int i, j;
    float absTmp;
    float diff;
    float angle;
    float absDiff;

    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        if(evPlayer->activeF) {
            masuP = MBMasuGet(MASU_LAYER_DEFAULT, evPlayer->masuId);
            switch(evPlayer->mode) {
                case 3:
                    break;

                case 0:
                    evPlayer->motId = MBPlayerMotionCreate(i, 0x8C0015);
                    MBPlayerPosGet(i, &evPlayer->pos);
                    MBPlayerRotGet(i, &evPlayer->rot);
                    evPlayer->unk4 = -1;
                    evPlayer->mode++;
                    break;

                case 1:
                    if(houP->alpha < 0.8f) {
                        break;
                    }
                    angle = 180.0 * (atan2(evPlayer->pos.x - houP->kupaPos.x, evPlayer->pos.z - houP->kupaPos.z) / M_PI);
                    diff = MB7_AngleDiff(angle, houP->angle);
                    absTmp = __fabsf(diff);
                    absDiff = absTmp;
                    if(absDiff > 10.0f) {
                        break;
                    }
                    capNum = MBPlayerCapsuleMaxGet();
                    for(j=0; j<capNum; j++) {
                        MBPlayerCapsuleRemove(i, 0);
                    }
                    omVibrate(i, 12, 4, 2);
                    MBPlayerMotionNoShiftSet(i, evPlayer->motId, 0, 8, HU3D_MOTATTR_LOOP);
                    MBPlayerWinLoseVoicePlay(i, 1, 0x1F9);
                    evPlayer->vel.y = 32.666668f;
                    evPlayer->step = 0;
                    evPlayer->mode++;
                    // fallthrough
                case 2:
                    evPlayer->vel.y += -0.8166667f;
                    VECAdd(&evPlayer->pos, &evPlayer->vel, &evPlayer->pos);
                    if(!(evPlayer->pos.y > masuP->pos.y)) {
                        evPlayer->pos.y = masuP->pos.y;
                        evPlayer->vel.y *= -0.7f;
                        evPlayer->step++;
                        omVibrate(i, 12, 4, 2);
                        if(evPlayer->step >= 2) {
                            evPlayer->vel.y = 0;
                            evPlayer->mode++;
                            MBPlayerMotionNoShiftSet(i, 6, 0, 8, HU3D_MOTATTR_LOOP);
                        }
                    }
                    break;

                case -1:
                    MBPlayerMotionNoSet(i, 1, HU3D_MOTATTR_LOOP);
                    MBPlayerMotionKill(i, evPlayer->motId);
                    evPlayer->motId = -1;
                    evPlayer->rot.y = 0;
                    break;
            }
            MBPlayerPosSetV(i, &evPlayer->pos);
            MBPlayerRotSetV(i, &evPlayer->rot);
        }
    }
}

static void MB7Ev_KoopaInit(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int i;

    memset(koopaP, 0, 0x9C);
    koopaP->motNo = -1;
    koopaP->fxStep = 0;
    koopaP->mdlId[0] = koopaP->mdlId[1] = koopaP->mdlId[2] = koopaP->mdlId[3] = -1;
    for(i=0; i<9; i++) {
        koopaP->motId[i] = -1;
    }
    koopaP->dataStatId = MBDataDirReadAsync(0x100000);
}

void MB7Ev_KoopaCreate(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MBDataAsyncWait(koopaP->dataStatId);
    koopaP->mdlId[0] = MBModelCreate(0x100000, NULL, TRUE);
    MBModelDispSet(koopaP->mdlId[0], FALSE);
    HuPrcVSleep();
    MB7Ev_KoopaMotionCreate(0);
    MB7Ev_KoopaMotionNoSet(0, TRUE);
    HuPrcVSleep();
}

void MB7Ev_KoopaMotionCreate(int no)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    if(koopaP->motId[no] < 0) {
        koopaP->motId[no] = MBMotionCreate(koopaP->mdlId[0], mb7ev_KoopaMotFileTbl[no]);
    }
}

void MB7Ev_KoopaDataClose(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    HuDataDirClose(koopaP->dataStatId);
}

void MB7Ev_KoopaMotionNoSet(int no, int loopF)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    u32 attr = 0;
    if(loopF) {
        attr = HU3D_MOTATTR_LOOP;
        if(no == koopaP->motNo) {
            return;
        }
        koopaP->fxStep = 0;
    }
    MBMotionNoSet(koopaP->mdlId[0], koopaP->motId[no], attr);
    koopaP->motNo = no;
}

void MB7Ev_KoopaMotionShiftSet(int no, int loopF)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    u32 attr = 0;
    if(loopF) {
        attr = HU3D_MOTATTR_LOOP;
        if(no == koopaP->motNo) {
            return;
        }
        koopaP->fxStep = 0;
    }
    MBMotionShiftSet(koopaP->mdlId[0], koopaP->motId[no], 0, 8, attr);
    koopaP->motNo = no;
}

BOOL MB7Ev_KoopaMotionCheck(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    if(MBMotionShiftIDGet(koopaP->mdlId[0]) >= 0) {
        return FALSE;
    }
    return MBMotionEndCheck(koopaP->mdlId[0]);
}

void MB7Ev_KoopaWalkFxPlay(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    float time;
    if(koopaP->motNo == 1) {
        time = MBMotionTimeGet(koopaP->mdlId[0]);
        if(koopaP->fxStep == 0) {
            if(time >= 15.0f) {
                if(time < 25.0f) {
                    HuAudFXEmiterPlay(0x2C7, &koopaP->pos);
                }
                koopaP->fxStep = 1;
            }
        } else if(koopaP->fxStep == 1) {
            if(time >= 65.0f) {
                if(time < 75.0f) {
                    HuAudFXEmiterPlay(0x2C7, &koopaP->pos);
                }
                koopaP->fxStep = 2;
            }
        } else if(time < 65.0f) {
            koopaP->fxStep = 0;
        }
    }
}

void MB7Ev_KoopaClose(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int i;
    for(i=0; i<4; i++) {
        if(koopaP->mdlId[i] >= 0) {
            MBModelKill(koopaP->mdlId[i]);
        }
        koopaP->mdlId[i] = -1;
    }
}

void MB7Ev_KoopaFire1Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    HuVecF firePos;
    HuVecF diff;
    float scaleRate;
    float speed;
    float t;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 3);
        }
        effP->count = 1;
    }
    dir.x = HuSin(houP->angle);
    dir.y = -0.15f;
    dir.z = HuCos(houP->angle);
    VECScale(&dir, &firePos, 250*houP->alpha);
    VECAdd(&firePos, &houP->firePos, &firePos);
    scaleRate = 0.3f+0.7f*houP->alpha;
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time < 0) {
            if(houP->fireF) {
                effDataP->time++;
            }
        } else {
            if(effDataP->time == 0) {
                if(!houP->fireF) {
                    continue;
                }
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                t = 360*MBEffRandF();
                effDataP->pos.x = HuSin(t);
                effDataP->pos.z = HuCos(t);
                t = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    t *= -1;
                }
                effDataP->pos.y = t;
                t = 1-t*t;
                if(t <= 0) {
                    t = 0;
                } else {
                    t = sqrtf(1+t*t);
                }
                effDataP->pos.x *= t;
                effDataP->pos.z *= t;
                t = scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF()));
                effDataP->vel.x = effDataP->pos.x*t;
                effDataP->vel.z = effDataP->pos.z*t;
                effDataP->vel.y = effDataP->pos.y*t;
                effDataP->parManId = 20;
                VECScale(&effDataP->pos, &effDataP->pos, 30.000002f*scaleRate);
                if(effDataP->pos.y > 0) {
                    effDataP->pos.y *= 1+3*MBEffRandF();
                }
                VECAdd(&firePos, &effDataP->pos, &effDataP->pos);
                effDataP->accel.x = 100+80*MBEffRandF();
                effDataP->accel.y = scaleRate;
                effDataP->color.a = 0;
                effDataP->scale = scaleRate*(30+30*MBEffRandF());
                effDataP->animBank = (int)(1000*MBEffRandF()) & 3;
                t = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(t);
                effDataP->scaleBase += speed*HuCos(t);
            }
                VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
                effDataP->vel.y += 0.8166668f*effDataP->accel.y;
                effDataP->vel.x *= 0.95f;
                effDataP->vel.z *= 0.95f;
                if(effDataP->pos.y > firePos.y+50*effDataP->accel.y) {
                    VECSubtract(&firePos, &effDataP->pos, &diff);
                    effDataP->vel.x += 0.7f*(0.016666668f*diff.x);
                    effDataP->vel.z += 0.7f*(0.016666668f*diff.z);
                    if(effDataP->pos.y > firePos.y+90*effDataP->accel.y) {
                        effDataP->vel.x += 1.3f*(0.016666668f*effDataP->speedDecay);
                        effDataP->vel.z += 1.3f*(0.016666668f*effDataP->scaleBase);
                    }
                }
                effDataP->parManId--;
                if(effDataP->parManId <= 0) {
                    effDataP->time = 0;
                    effDataP->scale = 0;
                    effDataP->color.a = 0;
                } else if(effDataP->parManId < 8) {
                    if(effDataP->color.a >= 30) {
                        effDataP->color.a -= 30;
                    }
                    effDataP->scale += 5;
                } else {
                    effDataP->color.a = effDataP->color.a+0.3f*(effDataP->accel.x-effDataP->color.a);
                    effDataP->scale += 2;
                }
        }
    }
}

void MB7Ev_KoopaFire2Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    HuVecF firePos;
    HuVecF diff;
    float scaleRate;
    float t;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 2);
        }
        effP->count = 1;
        effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
    }
    dir.x = HuSin(houP->angle);
    dir.y = -0.15f;
    dir.z = HuCos(houP->angle);
    VECScale(&dir, &firePos, 250*houP->alpha);
    VECAdd(&firePos, &houP->firePos, &firePos);
    scaleRate = 0.3f+0.7f*houP->alpha;
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time < 0) {
            if(houP->fireF) {
                effDataP->time++;
            }
        } else {
            if(effDataP->time == 0) {
                if(!houP->fireF) {
                    continue;
                }
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                t = MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 255;
                effDataP->color.r = 128+127*MBEffRandF();
                t = 360*MBEffRandF();
                effDataP->pos.x = HuSin(t);
                effDataP->pos.z = HuCos(t);
                t = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    t *= -1;
                }
                effDataP->pos.y = t;
                t = 1-t*t;
                if(t <= 0) {
                    t = 0;
                } else {
                    t = sqrtf(1+t*t);
                }
                effDataP->pos.x *= t;
                effDataP->pos.z *= t;
                t = scaleRate*(1.3333334f+1.6666666f*(1.2f*MBEffRandF()));
                effDataP->vel.x = effDataP->pos.x*t;
                effDataP->vel.z = effDataP->pos.z*t;
                effDataP->vel.y = effDataP->pos.y*t;
                effDataP->parManId = 16;
                VECScale(&effDataP->pos, &effDataP->pos, 30.000002f*scaleRate);
                if(effDataP->pos.y > 0) {
                    effDataP->pos.y *= 1+2*MBEffRandF();
                }
                VECAdd(&firePos, &effDataP->pos, &effDataP->pos);
                effDataP->accel.x = scaleRate*(50+70*MBEffRandF());
                effDataP->accel.y = scaleRate;
                effDataP->color.a = 0;
                effDataP->scale = scaleRate*(40+60*MBEffRandF());
                effDataP->animBank = (int)(1000*MBEffRandF()) & 3;
            }
                VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
                effDataP->vel.y += 1.088889f*effDataP->accel.y;
                effDataP->vel.x *= 0.95f;
                effDataP->vel.z *= 0.95f;
                if(effDataP->pos.y > firePos.y+50*effDataP->accel.y) {
                    VECSubtract(&firePos, &effDataP->pos, &diff);
                    effDataP->vel.x += 0.7f*(0.016666668f*diff.x);
                    effDataP->vel.z += 0.7f*(0.016666668f*diff.z);
                }
                effDataP->parManId--;
                if(effDataP->parManId <= 0) {
                    effDataP->time = 0;
                    effDataP->scale = 0;
                    effDataP->color.a = 0;
                } else if(effDataP->parManId < 8) {
                    if(effDataP->color.a >= 30) {
                        effDataP->color.a -= 30;
                    }
                    effDataP->scale += 5;
                } else {
                    effDataP->color.a = effDataP->color.a+0.3f*(effDataP->accel.x-effDataP->color.a);
                    effDataP->scale += 2;
                }
        }
    }
}

void MB7Ev_KoopaFire3Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MBEFFECTDATA *effDataP;
    HuVecF tmp;
    HuVecF emitPos;
    HuVecF firePos;
    HuVecF dir;
    HuVecF diff;
    float scaleRate;
    float distRate;
    float speed;
    float t;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 2);
        }
        effP->count = 1;
    }
    dir.x = HuSin(houP->angle);
    dir.y = 0;
    dir.z = HuCos(houP->angle);
    // NOTE: the original scales the (uninitialized) tmp vector here, not dir
    VECScale(&tmp, &emitPos, 250*houP->alpha);
    VECAdd(&emitPos, &houP->firePos, &emitPos);
    firePos = houP->firePos;
    scaleRate = 0.3f+0.7f*houP->alpha;
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time < 0) {
            if(houP->fireF) {
                effDataP->time++;
            }
        } else {
            if(effDataP->time == 0) {
                if(!houP->fireF) {
                    continue;
                }
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                t = 360*MBEffRandF();
                effDataP->pos.x = HuSin(t);
                effDataP->pos.z = HuCos(t);
                t = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    t *= -1;
                }
                effDataP->pos.y = t;
                t = 1-t*t;
                if(t <= 0) {
                    t = 0;
                } else {
                    t = sqrtf(1+t*t);
                }
                effDataP->pos.x *= t;
                effDataP->pos.z *= t;
                distRate = HuSin(90*MBEffRandF());
                t = (0.7f+0.3f*distRate)*(scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF())));
                effDataP->vel.x = effDataP->pos.x*t;
                effDataP->vel.z = effDataP->pos.z*t;
                effDataP->vel.y = effDataP->pos.y*t;
                effDataP->vel.y += scaleRate*(-2.5f-1.6666666f*MBEffRandF());
                t = 1-0.7f*distRate;
                VECScale(&dir, &tmp, 1.6666666f*(7*(t*scaleRate)));
                VECAdd(&tmp, &effDataP->vel, &effDataP->vel);
                effDataP->parManId = 16;
                VECScale(&effDataP->pos, &effDataP->pos, 30.000002f*scaleRate*distRate);
                VECScale(&dir, &tmp, 100*(1.8f*(distRate*houP->alpha)));
                VECAdd(&firePos, &effDataP->pos, &effDataP->pos);
                VECAdd(&tmp, &effDataP->pos, &effDataP->pos);
                effDataP->accel.x = 80+80*MBEffRandF();
                effDataP->accel.y = scaleRate;
                effDataP->color.a = 0;
                effDataP->scale = scaleRate*(30+30*MBEffRandF());
                effDataP->animBank = (int)(1000*MBEffRandF()) & 3;
                t = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(t);
                effDataP->scaleBase += speed*HuCos(t);
            }
                VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
                effDataP->vel.y += 0.8166668f*effDataP->accel.y;
                effDataP->vel.x *= 0.98f;
                effDataP->vel.z *= 0.98f;
                if(effDataP->pos.y > emitPos.y+30.000002f*effDataP->accel.y) {
                    VECSubtract(&emitPos, &effDataP->pos, &diff);
                    effDataP->vel.x += 0.7f*(0.016666668f*diff.x);
                    effDataP->vel.z += 0.7f*(0.016666668f*diff.z);
                    if(effDataP->pos.y > emitPos.y+50*effDataP->accel.y) {
                        effDataP->vel.x += 1.3f*(0.016666668f*effDataP->speedDecay);
                        effDataP->vel.z += 1.3f*(0.016666668f*effDataP->scaleBase);
                    }
                }
                effDataP->parManId--;
                if(effDataP->parManId <= 0) {
                    effDataP->time = 0;
                    effDataP->scale = 0;
                    effDataP->color.a = 0;
                } else if(effDataP->parManId < 8) {
                    if(effDataP->color.a >= 30) {
                        effDataP->color.a -= 30;
                    }
                    effDataP->scale += 5;
                } else {
                    effDataP->color.a = effDataP->color.a+0.3f*(effDataP->accel.x-effDataP->color.a);
                    effDataP->scale += 2;
                }
        }
    }
}

void MB7Ev_KoopaFire4Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.koopa.hou;
    MBEFFECTDATA *effDataP;
    HuVecF tmp;
    HuVecF emitPos;
    HuVecF firePos;
    HuVecF dir;
    HuVecF diff;
    float scaleRate;
    float distRate;
    float speed;
    float t;
    int i;

    if(effP->count == 0) {
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 2);
        }
        effP->count = 1;
        effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
    }
    dir.x = HuSin(houP->angle);
    dir.y = 0;
    dir.z = HuCos(houP->angle);
    // NOTE: the original scales the (uninitialized) tmp vector here, not dir
    VECScale(&tmp, &emitPos, 250*houP->alpha);
    VECAdd(&emitPos, &houP->firePos, &emitPos);
    firePos = houP->firePos;
    scaleRate = 0.3f+0.7f*houP->alpha;
    effDataP = effP->data;
    for(i=0; i<effP->num; i++, effDataP++) {
        if(effDataP->time < 0) {
            if(houP->fireF) {
                effDataP->time++;
            }
        } else {
            if(effDataP->time == 0) {
                if(!houP->fireF) {
                    continue;
                }
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                t = 360*MBEffRandF();
                effDataP->pos.x = HuSin(t);
                effDataP->pos.z = HuCos(t);
                t = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    t *= -1;
                }
                effDataP->pos.y = t;
                t = 1-t*t;
                if(t <= 0) {
                    t = 0;
                } else {
                    t = sqrtf(1+t*t);
                }
                effDataP->pos.x *= t;
                effDataP->pos.z *= t;
                distRate = HuSin(90*MBEffRandF());
                t = (0.7f+0.3f*distRate)*(scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF())));
                effDataP->vel.x = effDataP->pos.x*t;
                effDataP->vel.z = effDataP->pos.z*t;
                effDataP->vel.y = effDataP->pos.y*t;
                effDataP->vel.y += scaleRate*(-2.1666665f-1.6666666f*MBEffRandF());
                t = 1-0.7f*distRate;
                VECScale(&dir, &tmp, 1.6666666f*(7*(t*scaleRate)));
                VECAdd(&tmp, &effDataP->vel, &effDataP->vel);
                effDataP->parManId = 16;
                VECScale(&effDataP->pos, &effDataP->pos, 30.000002f*scaleRate*distRate);
                VECScale(&dir, &tmp, 100*(1.8f*(distRate*houP->alpha)));
                VECAdd(&firePos, &effDataP->pos, &effDataP->pos);
                VECAdd(&tmp, &effDataP->pos, &effDataP->pos);
                effDataP->accel.x = scaleRate*(50+60*MBEffRandF());
                effDataP->accel.y = scaleRate;
                effDataP->color.a = 0;
                effDataP->scale = scaleRate*(40+40*MBEffRandF());
                effDataP->animBank = (int)(1000*MBEffRandF()) & 3;
                t = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(t);
                effDataP->scaleBase += speed*HuCos(t);
            }
                VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
                effDataP->vel.y += 0.8166668f*effDataP->accel.y;
                effDataP->vel.x *= 0.98f;
                effDataP->vel.z *= 0.98f;
                if(effDataP->pos.y > emitPos.y+30.000002f*effDataP->accel.y) {
                    VECSubtract(&emitPos, &effDataP->pos, &diff);
                    effDataP->vel.x += 0.7f*(0.016666668f*diff.x);
                    effDataP->vel.z += 0.7f*(0.016666668f*diff.z);
                    if(effDataP->pos.y > emitPos.y+50*effDataP->accel.y) {
                        effDataP->vel.x += 1.3f*(0.016666668f*effDataP->speedDecay);
                        effDataP->vel.z += 1.3f*(0.016666668f*effDataP->scaleBase);
                    }
                }
                effDataP->parManId--;
                if(effDataP->parManId <= 0) {
                    effDataP->time = 0;
                    effDataP->scale = 0;
                    effDataP->color.a = 0;
                } else if(effDataP->parManId < 8) {
                    if(effDataP->color.a >= 30) {
                        effDataP->color.a -= 30;
                    }
                    effDataP->scale += 5;
                } else {
                    effDataP->color.a = effDataP->color.a+0.3f*(effDataP->accel.x-effDataP->color.a);
                    effDataP->scale += 2;
                }
        }
    }
}

void MB7Ev_MasuRedInit(void)
{
    MASU *masuP;
    MASU *linkMasuP;
    int i;
    int masuNo;
    int linkId;
    int side;
    int masuId;
    int j;
    int turn;

    mb7_Work.masuNum = MBMasuNumGet(MASU_LAYER_DEFAULT)+1;
    mb7_Work.redTbl = HuMemDirectMallocNum(HEAP_HEAP, mb7_Work.masuNum, HU_MEMNUM_OVL);
    memset(mb7_Work.redTbl, 0, mb7_Work.masuNum);
    for(i=0; i<2; i++) {
        if(mb7_SaveWorkP->redF[i] != 0) {
            turn = mb7_SaveWorkP->redF[i];
            for(masuNo=1; masuNo<mb7_Work.masuNum; masuNo++) {
                masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuNo);
                if(masuP->type == MASU_TYPE_HATENA && (masuP->flag & MB7EV_KOOPAWALK_FLAG)) {
                    if(masuP->pos.x >= 0) {
                        side = 0;
                    } else {
                        side = 1;
                    }
                    if(i == side) {
                        break;
                    }
                }
            }
            if(masuNo < mb7_Work.masuNum) {
                masuId = masuNo;
                do {
                    for(j=0; j<masuP->linkNum; j++) {
                        linkId = masuP->linkTbl[j];
                        linkMasuP = MBMasuGet(MASU_LAYER_DEFAULT, linkId);
                        if(linkMasuP->flag & MASU_FLAG_BIT(14)) {
                            break;
                        }
                    }
                    masuId = linkId;
                    masuP = linkMasuP;
                    if(masuP->type == MASU_TYPE_BLUE) {
                        MBMasuTypeSet(MASU_LAYER_DEFAULT, masuId, MASU_TYPE_RED);
                        mb7_Work.redTbl[masuId] = turn;
                    }
                } while(!(masuP->flag & MB7EV_KOOPAWALK_FLAG));
            }
        }
    }
}

void MB7Ev_MasuRedClose(void)
{
    if(mb7_Work.redTbl) {
        HuMemDirectFree(mb7_Work.redTbl);
    }
    mb7_Work.redTbl = NULL;
    mb7_Work.masuNum = 0;
    MBPreTurnHookSet(NULL);
}

void MB7Ev_MasuRedSet(int masuId)
{
    if(mb7_Work.redTbl != NULL) {
        mb7_Work.redTbl[masuId] = 2;
    }
}

static int MB7Ev_RedResetWin(void)
{
    int winId = MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_0B, -1);
    MBWinPlayerDisable(winId, -1);
    MBTopWinWait();
    MBTopWinKill();
    return TRUE;
}

static void MB7Ev_RedResetHook(void)
{
    int resetF;
    int i;

    if(mb7_Work.redTbl != NULL) {
        resetF = FALSE;
        for(i=0; i<2; i++) {
            if(mb7_SaveWorkP->redF[i] != 0) {
                mb7_SaveWorkP->redF[i]--;
                if(mb7_SaveWorkP->redF[i] == 0) {
                    resetF = TRUE;
                }
            }
        }
        if(GwSystem.turnMax-GwSystem.turnNo == 4 && (mb7_SaveWorkP->redF[0]+mb7_SaveWorkP->redF[1]) != 0) {
            mb7_SaveWorkP->redF[0] = mb7_SaveWorkP->redF[1] = 0;
            resetF = TRUE;
            for(i=1; i<mb7_Work.masuNum; i++) {
                if(mb7_Work.redTbl[i] != 0) {
                    mb7_Work.redTbl[i] = 1;
                }
            }
        }
        if(resetF) {
            for(i=1; i<mb7_Work.masuNum; i++) {
                if(mb7_Work.redTbl[i] != 0) {
                    mb7_Work.redTbl[i]--;
                    if(mb7_Work.redTbl[i] == 0 && MBMasuTypeGet(MASU_LAYER_DEFAULT, i) == MASU_TYPE_RED) {
                        MBMasuTypeSet(MASU_LAYER_DEFAULT, i, MASU_TYPE_BLUE);
                    }
                }
            }
            MBPlayerPreTurnHookSet(0, MB7Ev_RedResetWin);
            return;
        }
        for(i=1; i<mb7_Work.masuNum; i++) {
            if(mb7_Work.redTbl[i] != 0) {
                mb7_Work.redTbl[i]--;
            }
        }
    }
}

float MB7_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir)
{
    float mag = VECMag(dir);
    if(mag > 0) {
        mag = (dir->x*(a->x-b->x)+dir->y*(a->y-b->y)+dir->z*(a->z-b->z))/mag;
    }
    return mag;
}

float MB7_AngleDiff(float start, float end)
{
    float angle = fmodf(end-start, 360);
    if(angle < 0) {
        angle += 360;
    }
    if(angle > 180) {
        angle -= 360;
    }
    return angle;
}

unsigned int MB7Ev_BitGet(int outMask, unsigned int inMask)
{
    unsigned int bitIn;
    int i;
    unsigned int result;
    int bitOut;

    outMask &= inMask;
    result = 0;
    bitOut = bitIn = (1 << 0);

    for(i=0; i<32; i++) {
        if(inMask & bitIn) {
            if(outMask & bitIn) {
                result |= bitOut;
            }
            bitOut <<= 1;
        }
        bitIn <<= 1;
    }
    return result;
}

unsigned int MB7Ev_MasuFlagGet(int outMask, unsigned int inMask)
{
    unsigned int bitIn;
    int i;
    int bitOut;
    unsigned int result;
    bitIn = bitOut = (1 << 0);
    result = 0;
    for(i=0; i<32; i++) {
        if(inMask & bitIn) {
            if(outMask & bitOut) {
                result |= bitIn;
            }
            bitOut <<= 1;
        }
        bitIn <<= 1;
    }
    return result;
}

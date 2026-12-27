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

#include "datanum/w07s.h"
#include "messnum/board_w07.h"

#include <math.h>
#include <string.h>

// Masu flags
#define MB7EV_HOU_FLAG MASU_FLAG_BIT(7)

#define MB7_OBJ_MAX 4
#define MB7_BACK_MAX 12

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
    /* 0x00 */ char unk0[0x1C];
    /* 0x1C */ float scale;
    /* 0x20 */ char unk20[8];
    /* 0x28 */ int mdlId[4];
    /* 0x38 */ int motId[9];
    /* 0x5C */ int unk5C;
    /* 0x60 */ int dataStatId;
    /* 0x64 */ int motNo;
    /* 0x68 */ HuVecF pos;
    /* 0x74 */ HuVecF rot;
    /* 0x80 */ HuVecF vel;
} MB7EV_KOOPA; // size 0x8C

typedef struct MB7_Work_s {
    /* 0x000 */ int objMdlId[MB7_OBJ_MAX];
    /* 0x010 */ int backMdlId[MB7_BACK_MAX];
    /* 0x040 */ ANIMDATA *effAnim[2];
    /* 0x048 */ s16 effMdlId[4];
    /* 0x050 */ int unk50;
    /* 0x054 */ MB7EV_KOOPA koopa;
    /* 0x0E0 */ MB7EV_HOU hou;
    /* 0x164 */ MB7EV_PLAYER evPlayer[GW_PLAYER_MAX];
    /* 0x2D4 */ char unk2D4[8];
} MB7_WORK; // size 0x2DC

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

void MB7Ev_Hou(int playerNo);
void MB7Ev_KoopaCreate(void);
void MB7Ev_KoopaMotionCreate(int no);
void MB7Ev_KoopaDataClose(void);
void MB7Ev_KoopaMotionNoSet(int no, int loopF);
void MB7Ev_KoopaMotionShiftSet(int no, int loopF);
BOOL MB7Ev_KoopaMotionCheck(void);
void MB7Ev_KoopaClose(void);
void MB7Ev_KoopaInit(void);
void MB7Ev_KoopaFire1Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire2Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire3Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB7Ev_KoopaFire4Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);

float MB7_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir);
float MB7_AngleDiff(float start, float end);
unsigned int MB7Ev_BitGet(int outMask, unsigned int inMask);
unsigned int MB7Ev_MasuFlagGet(int outMask, unsigned int inMask);

static void MB7_ObjectCreate(void);
static void MB7_MainObjUpdate(OMOBJ *obj);
static void MB7Ev_HouPlayerUpdate(void);

static unsigned int mb7_ObjFileTbl[MB7_OBJ_MAX] = {
    W07S_HSF_obj00, W07S_HSF_obj01, W07S_HSF_obj02, W07S_HSF_obj03,
};

static unsigned int mb7_BackObjFileTbl[MB7_BACK_MAX] = {
    W07S_HSF_back0, W07S_HSF_back0,
    W07S_HSF_back1, W07S_HSF_back1, W07S_HSF_back1, W07S_HSF_back1,
    W07S_HSF_back2, W07S_HSF_back2,
    W07S_HSF_back3, W07S_HSF_back3, W07S_HSF_back3, W07S_HSF_back3,
};

static HuVecF mb7_BackObjPosTbl[MB7_BACK_MAX] = {
    { -615.0f, -315.0f, 645.0f }, { 615.0f, -315.0f, 645.0f },
    { -715.0f, -300.0f, -1600.0f }, { 715.0f, -300.0f, -1600.0f },
    { -715.0f, -300.0f, -2435.0f }, { 715.0f, -300.0f, -2435.0f },
    { -2895.0f, 500.0f, -2030.0f }, { 2895.0f, 500.0f, -2030.0f },
    { -2385.0f, 500.0f, -2545.0f }, { 2385.0f, 500.0f, -2545.0f },
    { -1245.0f, -400.0f, -300.0f }, { 1245.0f, -400.0f, -300.0f },
};

static float mb7_BackObjRotYTbl[MB7_BACK_MAX] = {
    30.0f, -30.0f, 0.0f, 0.0f, 0.0f, 0.0f, -45.0f, 45.0f, -45.0f, 45.0f, 45.0f, -45.0f,
};

static char lbl_1_data_100[] = "kupa_dream_all-kupa_pos";
static char lbl_1_data_118[] = "kupa_dream_all-fire_pos";

static unsigned int mb7ev_KupaMotFileTbl[9] = {
    0x100001, 0x100002, 0x100003, 0x100004, 0x100005, 0x100007, 0x100006, 0x10000D, 0x100010,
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
    GWPartyFSet(FALSE);
    MBObjectSetup(MBNO_WORLD_7, MB7_Create, MB7_Kill);
}

void MB7_Create(void)
{
    int boardNo = MBBoardNoGet();
    memset(&mb7_Work, 0, sizeof(MB7_WORK));
    HuAudSndGrpSetSet(MSM_GRP_BD7);
    mb7_SaveWorkP = MBSaveWorkPGet();
    MBMasuCreate(W07S_BIN_masuData);
    mb7_MainMdlId = MBModelCreate(W07S_HSF_map, NULL, FALSE);
    MBModelPosSet(mb7_MainMdlId, 0, 0, 0);
    MBModelAttrSet(mb7_MainMdlId, HU3D_MOTATTR_LOOP);
    MBScrollInit(W07S_HSF_scrollCol, 10690, -631);
    {
        HuVecF cameraPos = { 0, -380, -1030 };
        HuVecF cameraRot = { -30, 0, 0 };
        HuVecF mapCameraPos = { 0, 0, -631 };
        HuVecF mapCameraRot = { -78, 0, 0 };
        MBOpeningViewSet(&cameraRot, &cameraPos, 9950);
        MBMapViewCameraSet(&mapCameraRot, &mapCameraPos, 10690);
    }
    MBLightHookSet(MB7_LightSet, MB7_LightReset);
    MBCapsuleColCreate(W07S_HSF_capsuleCol);
    MB7_ObjectCreate();
    HuDataDirClose(DATA_w07s);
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
    modelId = mb7_Work.objMdlId[1];
    if(modelId >= 0) {
        MBModelPosSet(modelId, 0, 330, -2030);
    }
    for(i=2; i<=3; i++) {
        modelId = mb7_Work.objMdlId[i];
        if(modelId >= 0) {
            MBModelDispSet(modelId, FALSE);
        }
    }
    Hu3DModelLayerSet(MBModelIdGet(mb7_Work.objMdlId[3]), 2);
#ifdef TARGET_PC
    for(i=8; i<MB7_BACK_MAX; i++) {
#else
    // ORIGINAL BUG: the loop runs to index 12, one past backMdlId (reads effAnim[0] as a model id)
    for(i=8; i<=12; i++) {
#endif
        modelId = mb7_Work.backMdlId[i];
        if(modelId >= 0) {
            MBModelAttrSet(modelId, HU3D_MOTATTR_LOOP);
            MBMotionSpeedSet(modelId, 1);
        }
    }
    mb7_Work.effAnim[0] = HuSprAnimRead(HuDataReadNum(W07S_ANM_effA, HU_MEMNUM_OVL));
    mb7_Work.effAnim[1] = HuSprAnimRead(HuDataReadNum(W07S_ANM_effB, HU_MEMNUM_OVL));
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
}

void MB7_LightReset(void)
{
}

int MB7Ev_MasuHatena(int playerNo)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    u32 flag = masuP->flag & MASU_FLAG_MAP;
    if(flag & MB7EV_HOU_FLAG) {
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

void MB7Ev_Hou(int playerNo)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    MB7EV_HOU *houP = &mb7_Work.hou;
    MB7EV_PLAYER *evPlayer;
    MASU *masuP;
    HuVecF kupaPos;
    HuVecF emitPos;
    HuVecF camPos;
    HuVecF rot;
    int coinTbl[4];
    int flag;
    int seNo;
    int mdlId;
    int doneF;
    int i;
    int coinNum;
    int masuId;
    float diff;

    seNo = -1;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    flag = (u16)masuP->flag;
    MB7Ev_KoopaInit();
    MBCameraFocusPlayerSet(-1);
    MBCameraPlayerViewSet(playerNo, NULL, NULL, 1500, -1, 30);
    MBPlayerRotGet(playerNo, &rot);
    diff = MB7_AngleDiff(0, rot.y);
    // NONMATCHING (harmless): fabsf() adds one frsp that the original (fabs asm inline) does not have; the value is identical
    if(fabsf(diff) > 10.0f) {
        MBPlayerMotionNoShiftSet(playerNo, 2, 0, 8, HU3D_MOTATTR_LOOP);
    } else {
        MBPlayerMotIdleSet(playerNo);
    }
    for(i=0; i<30.0f; i++) {
        MBPlayerRotGet(playerNo, &rot);
        MBAngleMoveTo(&rot.y, 0, 0.15f);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    memset(&mb7_Work.evPlayer[0], 0, sizeof(mb7_Work.evPlayer));
    evPlayer = &mb7_Work.evPlayer[0];
    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        if(MBPlayerAliveCheck(i)) {
            masuId = GwPlayer[i].masuId;
            masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
            if(masuP->flag & MB7EV_HOU_FLAG) {
                evPlayer->activeF = TRUE;
                evPlayer->masuId = masuId;
            }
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
    mdlId = mb7_Work.objMdlId[1];
    Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_100, &kupaPos);
    Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_118, &houP->firePos);
    houP->kupaPos = kupaPos;
    MBMotionSpeedSet(mb7_Work.objMdlId[2], 1);
    MBModelAttrSet(mb7_Work.objMdlId[2], HU3D_MOTATTR_LOOP);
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
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_09, HUWIN_SPEAKER_KOOPA);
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
                koopaP->scale = 1;
                houP->step++;
                seNo = HuAudFXEmiterPlay(0x61D, &kupaPos);
                // fallthrough
            case 1:
                houP->angle += houP->angleVel;
                if(houP->angle > -45) {
                    if(houP->angleVel > -1) {
                        houP->angleVel += -0.02f;
                    }
                } else if(houP->angle < -90 && houP->angleVel < -0.33333334f) {
                    houP->angleVel += 0.02f;
                }
                if(!(houP->angle > -110)) {
                    houP->fireF = TRUE;
                    houP->angle = -110;
                    houP->angleVel = 0;
                    houP->step++;
                    HuAudFXStop(seNo);
                    seNo = HuAudFXEmiterPlay(0x61F, &emitPos);
                }
                break;

            case 2:
                HuAudFXEmiterUpDate(seNo, &emitPos);
                houP->alpha += 0.05f * (1 - houP->alpha);
                houP->angle += houP->angleVel;
                if(houP->angle < 0) {
                    if(houP->angleVel < 0.5f) {
                        houP->angleVel += 0.01f;
                    }
                } else if(houP->angle > 95 && houP->angleVel > 0.33333334f) {
                    houP->angleVel += -0.015000001f;
                }
                if(!(houP->angle < 110)) {
                    houP->angle = 110;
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
                if(houP->angle > 45) {
                    if(houP->angleVel > -1) {
                        houP->angleVel += -0.02f;
                    }
                } else if(houP->angle < 20 && houP->angleVel < -0.33333334f) {
                    houP->angleVel += 0.02f;
                }
                if(!(houP->angle > 0)) {
                    houP->angle = 0;
                    houP->step++;
                    HuAudFXStop(seNo);
                    MBAudFXPlay(0x61E);
                    // fallthrough
            case 4:
                    doneF = TRUE;
                }
                break;
        }
        houP->rot.y = houP->angle;
        MBModelRotSetV(mdlId, &houP->rot);
        Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_100, &kupaPos);
        Hu3DModelObjPosGet(MBModelIdGet(mdlId), lbl_1_data_118, &houP->firePos);
        houP->kupaPos = kupaPos;
        koopaP->scale *= 0.98f;
        kupaPos.x = kupaPos.x + ((-60.000004f * koopaP->scale - 60.000004f) * sin(M_PI * houP->rot.y / 180.0));
        kupaPos.z = kupaPos.z + ((-60.000004f * koopaP->scale - 60.000004f) * cos(M_PI * houP->rot.y / 180.0));
        MBModelPosSetV(koopaP->mdlId[0], &kupaPos);
        MBModelRotSetV(koopaP->mdlId[0], &houP->rot);
        if(houP->alpha <= 0 || !houP->fireF) {
            MBModelDispSet(mb7_Work.objMdlId[2], FALSE);
        } else {
            MBModelDispSet(mb7_Work.objMdlId[2], TRUE);
            MBModelPosSet(mb7_Work.objMdlId[2], houP->firePos.x, houP->firePos.y - 60.000004f, houP->firePos.z);
            MBModelRotSetV(mb7_Work.objMdlId[2], &houP->rot);
            MBModelScaleSet(mb7_Work.objMdlId[2], houP->alpha, houP->alpha, houP->alpha);
        }
        emitPos.x = 250.0 * (houP->alpha * sin(M_PI * houP->rot.y / 180.0));
        emitPos.z = 250.0 * (houP->alpha * cos(M_PI * houP->rot.y / 180.0));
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
    evPlayer = &mb7_Work.evPlayer[0];
    for(i=0; i<GW_PLAYER_MAX; i++, evPlayer++) {
        coinTbl[i] = 0;
        if(evPlayer->activeF) {
            coinNum = MBPlayerCoinGet(i);
            if(coinNum > 1) {
                coinTbl[i] = -(coinNum >> 1);
            }
        }
    }
    MBCoinAddAllDispExec(coinTbl[0], coinTbl[1], coinTbl[2], coinTbl[3], TRUE);
    MBAudFXPlay(0x2C9);
    MBWinCreate(MBWIN_TYPE_TALKEVENT, MESS_BOARD_W07_0A, HUWIN_SPEAKER_KOOPA);
    MBTopWinWait();
    MBTopWinKill();
    MB7Ev_KoopaMotionShiftSet(2, FALSE);
    camPos = kupaPos;
    camPos.z -= 80;
    for(i=0; i<100; i++) {
        kupaPos.z += 0.15f * (camPos.z - kupaPos.z);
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
    MB7EV_HOU *houP = &mb7_Work.hou;
    MB7EV_PLAYER *evPlayer = &mb7_Work.evPlayer[0];
    MASU *masuP;
    float angle;
    float diff;
    int i;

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
                    // NONMATCHING (harmless): fabsf() adds one frsp that the original (fabs asm inline) lacks; same value
                    if(fabsf(diff) > 10.0f) {
                        break;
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

void MB7Ev_KoopaInit(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int i;

    memset(koopaP, 0, sizeof(MB7EV_KOOPA));
    koopaP->motNo = -1;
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
        koopaP->motId[no] = MBMotionCreate(koopaP->mdlId[0], mb7ev_KupaMotFileTbl[no]);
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

void MB7Ev_KoopaClose(void)
{
    MB7EV_KOOPA *koopaP = &mb7_Work.koopa;
    int i;
    for(i=0; i<4; i++) {
        if(koopaP->mdlId[i] >= 0) {
            MBModelKill(koopaP->mdlId[i]);
        }
        koopaP->mdlId[i] = MB_MODEL_NONE;
    }
}

void MB7Ev_KoopaFire1Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.hou;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    HuVecF firePos;
    HuVecF diff;
    float tmp; // one shared float (angle / y / len / speed): the original reuses a single register
    float scaleRate;
    float speed;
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
            continue;
        } else if(effDataP->time == 0) {
            if(!houP->fireF) {
                continue;
            }
            {
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                tmp = 360*MBEffRandF();
                effDataP->pos.x = HuSin(tmp);
                effDataP->pos.z = HuCos(tmp);
                tmp = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    tmp *= -1;
                }
                effDataP->pos.y = tmp;
                tmp = 1-tmp*tmp;
                if(tmp <= 0) {
                    tmp = 0;
                } else {
                    tmp = sqrtf(1+tmp*tmp);
                }
                effDataP->pos.x *= tmp;
                effDataP->pos.z *= tmp;
                tmp = scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF()));
                effDataP->vel.x = effDataP->pos.x*tmp;
                effDataP->vel.z = effDataP->pos.z*tmp;
                effDataP->vel.y = effDataP->pos.y*tmp;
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
                tmp = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(tmp);
                effDataP->scaleBase += speed*HuCos(tmp);
            }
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

void MB7Ev_KoopaFire2Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.hou;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    HuVecF firePos;
    HuVecF diff;
    float ftmp;
    float scaleRate;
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
            continue;
        } else if(effDataP->time == 0) {
            if(!houP->fireF) {
                continue;
            }
            {
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                ftmp = MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 255;
                effDataP->color.r = 128+127*MBEffRandF();
                ftmp = 360*MBEffRandF();
                effDataP->pos.x = HuSin(ftmp);
                effDataP->pos.z = HuCos(ftmp);
                ftmp = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    ftmp *= -1;
                }
                effDataP->pos.y = ftmp;
                ftmp = 1-ftmp*ftmp;
                if(ftmp <= 0) {
                    ftmp = 0;
                } else {
                    ftmp = sqrtf(1+ftmp*ftmp);
                }
                effDataP->pos.x *= ftmp;
                effDataP->pos.z *= ftmp;
                ftmp = scaleRate*(1.3333334f+1.6666666f*(1.2f*MBEffRandF()));
                effDataP->vel.x = effDataP->pos.x*ftmp;
                effDataP->vel.z = effDataP->pos.z*ftmp;
                effDataP->vel.y = effDataP->pos.y*ftmp;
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

void MB7Ev_KoopaFire3Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.hou;
    MBEFFECTDATA *effDataP;
    HuVecF tmp;
    HuVecF emitPos;
    HuVecF firePos;
    HuVecF dir;
    HuVecF diff;
    float ftmp;
    float scaleRate;
    float distRate;
    float speed;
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
    // ORIGINAL BUG: scales the uninitialized tmp vector here, not dir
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
            continue;
        } else if(effDataP->time == 0) {
            if(!houP->fireF) {
                continue;
            }
            {
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                ftmp = 360*MBEffRandF();
                effDataP->pos.x = HuSin(ftmp);
                effDataP->pos.z = HuCos(ftmp);
                ftmp = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    ftmp *= -1;
                }
                effDataP->pos.y = ftmp;
                ftmp = 1-ftmp*ftmp;
                if(ftmp <= 0) {
                    ftmp = 0;
                } else {
                    ftmp = sqrtf(1+ftmp*ftmp);
                }
                effDataP->pos.x *= ftmp;
                effDataP->pos.z *= ftmp;
                distRate = HuSin(90*MBEffRandF());
                ftmp = (0.7f+0.3f*distRate)*(scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF())));
                effDataP->vel.x = effDataP->pos.x*ftmp;
                effDataP->vel.z = effDataP->pos.z*ftmp;
                effDataP->vel.y = effDataP->pos.y*ftmp;
                effDataP->vel.y += scaleRate*(-2.5f-1.6666666f*MBEffRandF());
                ftmp = 1-0.7f*distRate;
                VECScale(&dir, &tmp, 1.6666666f*(7*(ftmp*scaleRate)));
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
                ftmp = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(ftmp);
                effDataP->scaleBase += speed*HuCos(ftmp);
            }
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

void MB7Ev_KoopaFire4Hook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MB7EV_HOU *houP = &mb7_Work.hou;
    MBEFFECTDATA *effDataP;
    HuVecF tmp;
    HuVecF emitPos;
    HuVecF firePos;
    HuVecF dir;
    HuVecF diff;
    float ftmp;
    float scaleRate;
    float distRate;
    float speed;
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
    // ORIGINAL BUG: scales the uninitialized tmp vector here, not dir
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
            continue;
        } else if(effDataP->time == 0) {
            if(!houP->fireF) {
                continue;
            }
            {
                effDataP->time++;
                effDataP->rot.z = 360*MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 160+95*MBEffRandF();
                ftmp = 360*MBEffRandF();
                effDataP->pos.x = HuSin(ftmp);
                effDataP->pos.z = HuCos(ftmp);
                ftmp = 1-HuSin(90*MBEffRandF());
                if(MBEffSRandF() < 0) {
                    ftmp *= -1;
                }
                effDataP->pos.y = ftmp;
                ftmp = 1-ftmp*ftmp;
                if(ftmp <= 0) {
                    ftmp = 0;
                } else {
                    ftmp = sqrtf(1+ftmp*ftmp);
                }
                effDataP->pos.x *= ftmp;
                effDataP->pos.z *= ftmp;
                distRate = HuSin(90*MBEffRandF());
                ftmp = (0.7f+0.3f*distRate)*(scaleRate*(2.5f+1.6666666f*(1.5f*MBEffRandF())));
                effDataP->vel.x = effDataP->pos.x*ftmp;
                effDataP->vel.z = effDataP->pos.z*ftmp;
                effDataP->vel.y = effDataP->pos.y*ftmp;
                effDataP->vel.y += scaleRate*(-2.1666665f-1.6666666f*MBEffRandF());
                ftmp = 1-0.7f*distRate;
                VECScale(&dir, &tmp, 1.6666666f*(7*(ftmp*scaleRate)));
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
                ftmp = 360*MBEffRandF();
                speed = scaleRate*(3.3333333f+1.6666666f*(2*MBEffRandF()));
                effDataP->speedDecay += speed*HuSin(ftmp);
                effDataP->scaleBase += speed*HuCos(ftmp);
            }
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

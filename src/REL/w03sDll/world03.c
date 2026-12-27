#include "REL/w03sDll.h"

#include "game/board/main.h"
#include "game/board/effect.h"
#include "game/board/audio.h"
#include "game/board/scroll.h"
#include "game/board/model.h"
#include "game/board/masu.h"
#include "game/board/opening.h"
#include "game/board/capsule.h"
#include "game/board/branch.h"
#include "game/board/camera.h"
#include "game/board/player.h"
#include "game/board/coin.h"

#include "game/sprite.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/main.h"
#include "game/audio.h"
#include "humath.h"
#include "game/hsfex.h"

#include "datanum/w03s.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

static int mb3ev_TakiEmitterNo[3] = { -1, -1, -1 };

static unsigned int mb3_ObjFileTbl[2] = {
    W03S_HSF_obj6,
    W03S_HSF_obj4,
};

static HuVecF mb3ev_TakiEffPosTbl[3] = {
    { 0, 3345, -1885 },
    { 0, 1285, -775 },
    { 0, -35, -185 },
};

static OMOBJ *mb3_MainObj;
static u8 mb3_BlueMasuNoTbl[256];
static MB3_WORK mb3_Work;
static s16 mb3_MainMdlId;

void MB3_Create(void);
void MB3_Kill(void);
static void MB3_ObjectCreate(void);
static void MB3_MainObjUpdate(OMOBJ *obj);
static void MB3_Splash1EffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB3_Splash2EffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
void MB3_LightSet(void);
void MB3_LightReset(void);
int MB3Ev_MasuHatena(int playerNo);
void MB3_Stub(void);
int MB3Ev_MasuWalkPre(int playerNo);
int MB3Ev_MasuWalkPost(int playerNo);
void MB3Ev_HatenaYYHou(int playerNo);
static void MB3_ImpactEffUpdate(int mdlId, int time);
static void MB3_ImpactEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB3_ImpactEffPosSet(HuVecF *pos, float rotX, float rotY);
float MB3_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir);
int MB3Ev_BitGet(u32 flag, u32 mask);
u32 MB3Ev_MasuFlagGet(int no, u32 mask);

void ObjectSetup(void)
{
    GWPartyFSet(FALSE);
    MBObjectSetup(MBNO_WORLD_3, MB3_Create, MB3_Kill);
}

void MB3_Create(void)
{
    int boardNo = MBBoardNoGet();
    memset(&mb3_Work, 0, sizeof(mb3_Work));
    HuAudSndGrpSetSet(16);
    MBMasuCreate(W03S_BIN_masuData);
    mb3_MainMdlId = MBModelCreate(W03S_HSF_map, NULL, FALSE);
    MBModelPosSet(mb3_MainMdlId, 0, 0, 0);
    MBModelAttrSet(mb3_MainMdlId, HU3D_MOTATTR_LOOP);
    MBScrollInit(W03S_HSF_scrollCol, 11000, 500);
    {
        HuVecF openingPos = { 1070, 1465, 1700 };
        HuVecF openingRot = { -27.5f, 10, 0 };
        HuVecF mapPos = { 900, 0, 600 };
        HuVecF mapRot = { -78, 0, 0 };
        MBOpeningViewSet(&openingRot, &openingPos, 7700);
        MBMapViewCameraSet(&mapRot, &mapPos, 11000);
    }
    MBLightHookSet(MB3_LightSet, MB3_LightReset);
    MBCapsuleColCreate(W03S_HSF_capsuleCol);
    MB3_ObjectCreate();
    HuDataDirClose(W03S_BIN_masuData);
    MBMasuWalkPreHookSet(MB3Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB3Ev_MasuWalkPost);
    MBMasuHatenaHookSet(MB3Ev_MasuHatena);
}

static void MB3_ObjectCreate(void)
{
    int i;
    int mdlId;

    for (i = 0; i < 2; i++) {
        mb3_Work.objMdlId[i] = -1;
        if (mb3_ObjFileTbl[i] != 0) {
            mdlId = MBModelCreate(mb3_ObjFileTbl[i], NULL, FALSE);
            mb3_Work.objMdlId[i] = mdlId;
            MBModelPosSet(mdlId, 0, 0, 0);
            MBMotionSpeedSet(mdlId, 0);
        }
    }
    mdlId = mb3_Work.objMdlId[0];
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MBMotionSpeedSet(mdlId, 1);
    mb3_Work.animId[0] = HuSprAnimRead(HuDataReadNum(W03S_ANM_effTaki, HU_MEMNUM_OVL));
    mb3_Work.animId[1] = HuSprAnimRead(HuDataReadNum(W03S_ANM_effSplash, HU_MEMNUM_OVL));
    mb3_Work.animId[2] = HuSprAnimRead(HuDataReadNum(W03S_ANM_effUnk14, HU_MEMNUM_OVL));
    mb3_Work.animId[3] = HuSprAnimRead(HuDataReadNum(W03S_ANM_effUnk15, HU_MEMNUM_OVL));
    for (i = 0; i < 3; i++) {
        mb3_Work.splash1EffId[i] = MBEffCreate(mb3_Work.animId[1], 192);
        MBEffHookSet(mb3_Work.splash1EffId[i], MB3_Splash1EffHook);
        Hu3DModelLayerSet(mb3_Work.splash1EffId[i], 2);
        Hu3DModelPosSetV(mb3_Work.splash1EffId[i], &mb3ev_TakiEffPosTbl[i]);
        mb3_Work.splash2EffId[i] = MBEffCreate(mb3_Work.animId[1], 48);
        MBEffHookSet(mb3_Work.splash2EffId[i], MB3_Splash2EffHook);
        Hu3DModelLayerSet(mb3_Work.splash2EffId[i], 2);
        Hu3DModelPosSet(mb3_Work.splash2EffId[i], mb3ev_TakiEffPosTbl[i].x, mb3ev_TakiEffPosTbl[i].y, 50 + mb3ev_TakiEffPosTbl[i].z);
        mb3ev_TakiEmitterNo[i] = MBAudFXEmiterSet(1500, &mb3ev_TakiEffPosTbl[i]);
    }
    mb3_Work.eff2C = MBEffCreate(mb3_Work.animId[2], 1);
    mb3_Work.eff2E = MBEffCreate(mb3_Work.animId[3], 1);
}

void MB3_Kill(void)
{
    int i;
    if (mb3_MainMdlId >= 0) {
        MBModelKill(mb3_MainMdlId);
        mb3_MainMdlId = -1;
    }
    MBCameraModelViewSet(-1, NULL, NULL, -1, 45, 63);
    for (i = 0; i < 2; i++) {
        if (mb3_Work.objMdlId[i] >= 0) {
            MBModelKill(mb3_Work.objMdlId[i]);
        }
        mb3_Work.objMdlId[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        if (mb3_Work.splash1EffId[i] >= 0) {
            MBEffKill(mb3_Work.splash1EffId[i]);
        }
        mb3_Work.splash1EffId[i] = -1;
        if (mb3_Work.splash2EffId[i] >= 0) {
            MBEffKill(mb3_Work.splash2EffId[i]);
        }
        mb3_Work.splash2EffId[i] = -1;
    }
    if (mb3_Work.eff2C >= 0) {
        MBEffKill(mb3_Work.eff2C);
    }
    if (mb3_Work.eff2E >= 0) {
        MBEffKill(mb3_Work.eff2E);
    }
    mb3_Work.eff2C = mb3_Work.eff2E = -1;
}

static void MB3_MainObjUpdate(OMOBJ *obj)
{
    MBCAMERA *cameraP;

    if (MBKillCheck()) {
        if (mb3_MainObj != NULL) {
            omDelObjEx(mbObjMan, mb3_MainObj);
        }
        return;
    }
    cameraP = MBCameraGet();
}

static void MB3_Splash1EffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    static float radius[3] = { 250, 250, 250 };
    MBEFFECTDATA *effDataP;
    float rand;
    int i;

    if (effP->count == 0) {
        for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 3);
        }
        effP->count = 1;
    }
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time < 0) {
            effDataP->time++;
        } else {
            if (effDataP->time == 0) {
                effDataP->time++;
                effDataP->rot.z = 360 * MBEffRandF();
                rand = MBEffRandF();
                effDataP->color.r = 160 + 70 * rand;
                effDataP->color.g = 200 + 40 * rand;
                effDataP->color.b = 180 + 55 * rand;
                effDataP->vel.x = 1.6666666f * (0.8f * MBEffSRandF());
                effDataP->vel.z = 1.6666666f + 1.6666666f * (2 * MBEffRandF());
                effDataP->vel.y = 6.6666665f + 1.6666666f * (4 * MBEffRandF());
                effDataP->parManId = effP->num >> 3;
                effDataP->pos.x = radius[0] * MBEffSRandF();
                effDataP->pos.z = 100 * (0.3f * MBEffSRandF());
                effDataP->pos.y = 100 * (0.5f * MBEffRandF());
                effDataP->color.a = 180 + 70 * MBEffRandF();
                effDataP->scale = 60 + 40 * MBEffRandF();
            }
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.y += -0.5444445f;
            effDataP->parManId--;
            if (effDataP->parManId <= 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            } else if (effDataP->parManId < 10) {
                if (effDataP->color.a >= 20) {
                    effDataP->color.a -= 20;
                }
                effDataP->scale += 5;
            }
        }
    }
}

static void MB3_Splash2EffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    static float radius[3] = { 250, 250, 250 };
    MBEFFECTDATA *effDataP;
    float rand;
    int i;

    if (effP->count == 0) {
        for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
            effDataP->time = -(i >> 1);
        }
        effP->count = 1;
        effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
    }
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time < 0) {
            effDataP->time++;
        } else {
            if (effDataP->time == 0) {
                effDataP->time++;
                effDataP->rot.z = 360 * MBEffRandF();
                rand = MBEffRandF();
                effDataP->color.r = effDataP->color.g = effDataP->color.b = 255;
                effDataP->vel.x = 1.6666666f * (0.8f * MBEffSRandF());
                effDataP->vel.z = 1.6666666f + 1.6666666f * (4 * MBEffRandF());
                effDataP->vel.y = 4.1666665f + 1.6666666f * (2.5f * MBEffRandF());
                effDataP->parManId = effP->num >> 1;
                effDataP->pos.x = radius[0] * MBEffSRandF();
                effDataP->pos.z = 100 * (0.3f * MBEffSRandF()) - 50;
                effDataP->pos.y = 50 + 100 * (1.5f * MBEffRandF());
                effDataP->color.a = 20 + 20 * MBEffRandF();
                effDataP->scale = 120 + 50 * MBEffRandF();
            }
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.y += -0.5444445f;
            effDataP->parManId--;
            if (effDataP->parManId <= 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            } else if (effDataP->parManId < 10) {
                if (effDataP->color.a >= 10) {
                    effDataP->color.a -= 10;
                }
                effDataP->scale += 5;
            }
        }
    }
}

void MB3_LightSet(void)
{
    Hu3DShadowCreate(45, 1000, 250000);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DModelLightInfoSet(MBModelIdGet(mb3_MainMdlId), 1);
}

void MB3_LightReset(void)
{
}

int MB3Ev_MasuHatena(int playerNo)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    u32 flag = masuP->flag & MASU_FLAG_MAP;
    if (flag & 0x2000) {
        MB3Ev_HatenaYYHou(playerNo);
    }
}

void MB3_Stub(void)
{
}

int MB3Ev_MasuWalkPre(int playerNo)
{
}

int MB3Ev_MasuWalkPost(int playerNo)
{
    return 0;
}

void MB3Ev_HatenaYYHou(int playerNo)
{
    Mtx rotMtx;
    Mtx rotMtx2;
    int hitNo[4];
    HuVecF pos;
    HuVecF vel;
    HuVecF effPos;
    HuVecF rot;
    int i;
    MASU *masuP;
    int destId;
    int effTime;
    int mdlId;
    int hitCnt;
    int blueNum;
    s16 masuId;
    int yyMdlId;
    int masuNum;
    MASU *destP;
    int execF;
    int flag;
    float scale;
    float accel;
    float angle;
    float t;

    effTime = 0;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(0, masuId);
    MBPlayerMotIdleSet(playerNo);
    flag = masuP->flag & MASU_FLAG_MAP;
    mdlId = MBModelCreate(0x8007B, NULL, FALSE);
    MBModelLayerSet(mdlId, 6);
    MBModelDispSet(mdlId, FALSE);
    hitNo[0] = hitNo[1] = hitNo[2] = hitNo[3] = -1;
    hitCnt = 0;
    execF = 1;
    mb3_Work.eff30 = MBEffCreate(mb3_Work.animId[3], 32);
    MBEffAttrSet(mb3_Work.eff30, MB_EFFECT_ATTR_UPAUSE);
    MBEffHookSet(mb3_Work.eff30, MB3_ImpactEffHook);
    Hu3DModelLayerSet(mb3_Work.eff30, 3);
    if (execF) {
        yyMdlId = mb3_Work.objMdlId[1];
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, 0);
        MBPlayerPosGet(playerNo, &pos);
        Hu3DModelObjPosGet(MBModelIdGet(mb3_Work.objMdlId[1]), "yy_hou2-thook", &vel);
        vel.y += 200;
        VECSubtract(&vel, &pos, &vel);
        t = 0.6f;
        accel = -4900.0f;
        vel.x /= t;
        vel.z /= t;
        vel.y = vel.y / t - 0.5f * t * accel;
        VECScale(&vel, &vel, 0.016666668f);
        t *= 60.0f;
        accel *= 0.0002777778f;
        MBPlayerRotSet(playerNo, 0, HuAtan(vel.x, vel.z), 0);
        for (i = 0; i < 3; i++) {
            HuPrcVSleep();
        }
        for (i = 0; i < (s32)t; i++) {
            vel.y += accel;
            VECAdd(&pos, &vel, &pos);
            MBPlayerPosSetV(playerNo, &pos);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 5, 0, 0, 0);
        t = 30.0f;
        scale = 1;
        for (i = 0; i < (s32)t; i++) {
            pos.y += -200.0f / t;
            scale *= 0.95f;
            MBPlayerPosSetV(playerNo, &pos);
            MBPlayerScaleSet(playerNo, scale, scale, scale);
            HuPrcVSleep();
        }
        destId = -1;
        for (i = 0; i < masuP->linkNum; i++) {
            destId = masuP->linkTbl[i];
            destP = MBMasuGet(0, destId);
            if (destP->linkNum == 0) {
                break;
            }
            destId = -1;
        }
        if (destId < 0) {
            destId = masuId;
        }
        MBCameraFocusSet(-1);
        MBMotionSpeedSet(yyMdlId, 1);
        MBMotionTimeSet(yyMdlId, 0);
        MBAudFXPlay(1503);
        for (i = 0; i < MBMotionMaxTimeGet(yyMdlId) - 10; i++) {
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 0, HU3D_MOTATTR_LOOP | 1);
        MBPlayerPosGet(playerNo, &pos);
        MBPlayerWinLoseVoicePlay(playerNo, 1, 0x1F9);
        angle = 0;
        vel.x = HuSin(210) * HuCos(60);
        vel.y = HuSin(60);
        vel.z = HuCos(210) * HuCos(60);
        VECScale(&vel, &effPos, 200);
        VECAdd(&pos, &effPos, &effPos);
        MB3_ImpactEffPosSet(&effPos, 60, 200);
        MBAudFXPlay(1504);
        omVibrate(playerNo, 12, 4, 2);
        VECScale(&vel, &vel, 33.333332f);
        MBCameraQuakeSet(18, 500);
        for (i = 0; i < 30.0f; i++) {
            angle += 18;
            MTXRotRad(rotMtx, 'Y', 0.017453292f * angle);
            MTXRotRad(rotMtx2, 'X', 0.5235988f);
            MTXConcat(rotMtx2, rotMtx, rotMtx);
            MTXRotRad(rotMtx2, 'Y', 3.6651914f);
            MTXConcat(rotMtx2, rotMtx, rotMtx);
            Hu3DMtxRotGet(rotMtx, &rot);
            MBPlayerRotSetV(playerNo, &rot);
            VECAdd(&pos, &vel, &pos);
            MBPlayerPosSetV(playerNo, &pos);
            scale += 0.3f * (1 - scale);
            MBPlayerScaleSet(playerNo, scale, scale, scale);
            HuPrcVSleep();
        }
        MBPlayerScaleSet(playerNo, 1, 1, 1);
        i = (int)(3 * MBEffRandF()) + 1;
        destId = masuId;
        blueNum = 0;
        masuNum = MBMasuNumGet(0);
        if (masuNum > 255) {
            masuNum = 255;
        }
        for (i = 1; i <= masuNum; i++) {
            if (MBMasuTypeGet(0, i) == MASU_TYPE_BLUE) {
                mb3_BlueMasuNoTbl[blueNum++] = i;
            }
        }
        blueNum = (int)(blueNum * MBEffRandF());
        destId = mb3_BlueMasuNoTbl[blueNum];
        hitCnt = 0;
        for (i = 0; i < 4; i++) {
            if (destId == GwPlayer[i].masuId && MBPlayerAliveCheck(i)) {
                hitNo[i] = i;
                hitCnt++;
            }
        }
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        MBMotionSpeedSet(mb3_Work.objMdlId[1], 0);
        MBMotionTimeSet(mb3_Work.objMdlId[1], 0);
        MBModelDispSet(MBPlayerModelGet(playerNo), FALSE);
        MBEffKill(mb3_Work.eff30);
        mb3_Work.eff30 = mb3_Work.eff32 = -1;
        MBPlayerPosFixWarp(playerNo, destId, TRUE);
        MBCameraFocusMasuSet(destId);
        MBCameraSkipSet(FALSE);
        WipeCreate(1, 0x81, 30);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        MBModelDispSet(MBPlayerModelGet(playerNo), TRUE);
        masuP = MBMasuGet(0, destId);
        pos.x = masuP->pos.x;
        pos.y = masuP->pos.y;
        pos.z = masuP->pos.z;
        pos.y += 1000;
        vel.x = vel.z = 0;
        vel.y = -5;
        MBPlayerRotSet(playerNo, 0, 0, 0);
        MBPlayerScaleSet(playerNo, 1, 1, 1);
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 0, 0);
        while (pos.y > masuP->pos.y) {
            if (pos.y - masuP->pos.y < 200 && MBPlayerMotionNoGet(playerNo) != 5) {
                MBPlayerMotionNoShiftSet(playerNo, 5, 0, 0, 0);
                effTime = 0;
                if (hitCnt != 0) {
                    MBModelDispSet(mdlId, TRUE);
                    MBMotionTimeSet(mdlId, 0);
                }
            }
            MBPlayerPosSetV(playerNo, &pos);
            MB3_ImpactEffUpdate(mdlId, effTime);
            effTime++;
            HuPrcVSleep();
            VECAdd(&pos, &vel, &pos);
            vel.y += accel;
        }
        GwPlayer[playerNo].masuId = destId;
        do {
            MB3_ImpactEffUpdate(mdlId, effTime);
            effTime++;
            HuPrcVSleep();
        } while (MBPlayerMotionEndCheck(playerNo) == 0);
        MBPlayerMotIdleSet(playerNo);
        for (i = 0; i < 30; i++) {
            effTime++;
            MB3_ImpactEffUpdate(mdlId, effTime);
            HuPrcVSleep();
        }
        if (hitCnt != 0) {
            MBModelDispSet(mdlId, FALSE);
            for (i = 0; i < 4; i++) {
                if (hitNo[i] >= 0) {
                    MBPlayerMotionNoSet(i, 6, HU3D_MOTATTR_LOOP | 1);
                }
            }
            for (i = 0; i < 4; i++) {
                if (hitNo[i] >= 0) {
                    MBCoinAddDispExec(i, -5, TRUE);
                }
            }
        }
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            if (hitNo[i] >= 0) {
                MBPlayerMotionNoSet(i, 1, HU3D_MOTATTR_LOOP | 1);
            }
        }
        MBMotionSpeedSet(mb3_Work.objMdlId[1], 0);
        MBMotionTimeSet(mb3_Work.objMdlId[1], 0);
        WipeCreate(1, 0x81, 30);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
    }
    MBModelKill(mdlId);
}

static void MB3_ImpactEffUpdate(int mdlId, int time)
{
    HuVecF pos;
    HuVecF base = { 0, 0, -500 };
    Mtx matrix;
    float t;
    float scale;

    MTXInverse(Hu3DCameraMtx, matrix);
    MTXMultVec(matrix, &base, &pos);
    matrix[0][3] = matrix[1][3] = matrix[2][3] = 0;
    t = (float)time / 30.0f;
    scale = 1 + 5 * t + 0.5 * HuSin(16 * (360 * t));
    scale *= 0.4f;
    MBModelPosSetV(mdlId, &pos);
    MBModelMtxSet(mdlId, &matrix);
    MBModelScaleSet(mdlId, scale, scale, scale);
}

static void MB3_ImpactEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    int i;

    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time != 0) {
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.x *= 0.9f;
            effDataP->vel.y *= 0.9f;
            effDataP->vel.z *= 0.9f;
            effDataP->scale += 6;
            effDataP->color.a *= 0.98f;
            if (effDataP->time < 24.0f) {
                effDataP->color.a = 0.9f * effDataP->color.a;
            }
            if (--effDataP->time == 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            }
        }
    }
}

static void MB3_ImpactEffPosSet(HuVecF *pos, float rotX, float rotY)
{
    Mtx rotMtx;
    Mtx rotMtx2;
    HuVecF dir;
    HuVecF tmp;
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    float angle;
    float speed;
    int i;
    u32 count;

    effP = Hu3DData[mb3_Work.eff30].hookData;
    MTXRotRad(rotMtx, 'X', 0.017453292f * rotX);
    MTXRotRad(rotMtx2, 'Y', 0.017453292f * rotY);
    MTXConcat(rotMtx, rotMtx2, rotMtx);
    MTXTransApply(rotMtx, rotMtx, pos->x, pos->y, pos->z);
    effDataP = effP->data;
    count = 32;
    for (i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time == 0) {
            effDataP->time = 60 * (0.7f + 0.5f * MBEffRandF());
            angle = 360 * MBEffSRandF();
            dir.x = HuCos(angle);
            dir.y = HuSin(angle);
            dir.z = 0.5f;
            VECScale(&dir, &tmp, 20);
            MTXMultVec(rotMtx, &tmp, &effDataP->pos);
            speed = 13.333333f + 1.6666666f * (7 * MBEffRandF());
            VECScale(&dir, &tmp, speed);
            MTXMultVecSR(rotMtx, &tmp, &effDataP->vel);
            effDataP->rot.z = 360 * MBEffRandF();
            effDataP->scale = 20 + 20 * MBEffRandF();
            effDataP->color.a = 100 + 80 * MBEffRandF();
            angle = MBEffRandF();
            effDataP->color.r = 150 + 70 * angle;
            effDataP->color.g = 144 + 70 * angle;
            effDataP->color.b = 140 + 70 * angle;
            count--;
            if (count < 1) {
                break;
            }
        }
    }
}

float MB3_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir)
{
    float ratio = VECMag(dir);
    if (ratio > 0) {
        ratio = (dir->x * (a->x - b->x) + dir->y * (a->y - b->y) + dir->z * (a->z - b->z)) / ratio;
    }
    return ratio;
}

int MB3Ev_BitGet(u32 flag, u32 mask)
{
    u32 bit;
    int i;
    int ret;
    u32 outBit;
    flag &= mask;
    ret = 0;
    bit = 1;
    outBit = bit;
    for (i = 0; i < 32; i++) {
        if (mask & bit) {
            if (flag & bit) {
                ret |= outBit;
            }
            outBit *= 2;
        }
        bit *= 2;
    }
    return ret;
}

u32 MB3Ev_MasuFlagGet(int no, u32 mask)
{
    u32 bit;
    int i;
    int inBit;
    u32 ret;
    bit = inBit = 1;
    ret = 0;
    for (i = 0; i < 32; i++) {
        if (mask & bit) {
            if (no & inBit) {
                ret |= bit;
            }
            inBit *= 2;
        }
        bit *= 2;
    }
    return ret;
}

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
#include "game/board/guide.h"
#include "game/board/window.h"
#include "game/board/coin.h"
#include "game/board/star.h"
#include "game/board/status.h"
#include "game/board/com.h"

#include "game/sprite.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/pad.h"
#include "game/main.h"
#include "game/audio.h"
#include "humath.h"
#include "game/hsfex.h"

// Per-player state (0x64 bytes), starts at MB3_WORK.player
typedef struct MB3_Player_s {
    int active; //0x00
    int stageNo; //0x04
    int moveF; //0x08
    int side; //0x0C
    int state; //0x10
    int masuId; //0x14
    int timer; //0x18
    float jumpTime; //0x1C
    float gravity; //0x20
    float unk24; //0x24
    s16 motId0; //0x28
    s16 motId1; //0x2A
    int unk2C; //0x2C
    int effId; //0x30
    HuVecF pos; //0x34
    HuVecF rot; //0x40
    HuVecF vel; //0x4C
    int unk58[3]; //0x58
} MB3_PLAYER;

typedef struct MB3_CoinMdl_s {
    HuVecF vel; //0x00
    u16 time; //0x0C
    s16 mdlId; //0x0E
    int seId0; //0x10
    int seId1; //0x14
} MB3_COINMDL;

typedef struct MB3_CoinEff_s {
    s16 time; //0x00
    s16 mdlId; //0x02
    HuVecF pos; //0x04
    HuVecF vel; //0x10
    float rotY; //0x1C
    float scale; //0x20
} MB3_COINEFF;

typedef struct MB3_Work_s {
    int objMdlId[9]; //0x00
    int unk24; //0x24
    int unk28; //0x28
    int unk2C; //0x2C
    int unk30; //0x30
    ANIMDATA *animId[4]; //0x34
    s16 takiEffId[4]; //0x44
    s16 splash1EffId[3]; //0x4C
    s16 splash2EffId[3]; //0x52
    s16 eff58; //0x58
    s16 eff5A; //0x5A
    s16 eff5C; //0x5C
    s16 eff5E; //0x5E
    s16 mot60; //0x60
    s16 mot62; //0x62
    HuVecF unk64; //0x64
    int unk70; //0x70
    int unk74; //0x74
    int timer[4]; //0x78
    MB3_COINMDL coinMdl[20]; //0x88
    MB3_PLAYER player[4]; //0x268
    MB3_COINEFF coinEff[8]; //0x3F8
} MB3_WORK;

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

static HuVecF mb3ev_AsibaPosTbl[8] = {
    { 0, 3443.403f, -1884.013f },
    { 0, 3300.175f, -969.244f },
    { 0, 3142.127f, -829.8f },
    { 0, 1363.629f, -754.184f },
    { 0, 1344.007f, -325.654f },
    { 0, 1235.695f, -239.724f },
    { 0, 1, -154.724f },
    { 0, 1, 345.276f },
};

static unsigned int mb3_ObjFileTbl[9] = {
    0xCF000A,
    0xCF0004,
    0xCF000E,
    0xCF0009,
    0,
    0xCF000C,
    0xCF000D,
    0xCF0005,
    0xCF000B,
};

static HuVecF mb3ev_TakiEffPosTbl[3] = {
    { 0, 3345, -1885 },
    { 0, 1285, -775 },
    { 0, -35, -185 },
};

static OMOBJ *mb3_MainObj;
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
static void MB3_TakiEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);

void ObjectSetup(void)
{
    GWPartyFSet(TRUE);
    MBObjectSetup(2, MB3_Create, MB3_Kill);
}

void MB3_Create(void)
{
    int boardNo = MBBoardNoGet();
    HuAudSndGrpSetSet(16);
    memset(&mb3_Work, 0, sizeof(mb3_Work));
    MBMasuCreate(0xCF0000);
    mb3_MainMdlId = MBModelCreate(0xCF0001, NULL, FALSE);
    MBModelPosSet(mb3_MainMdlId, 0, 0, 0);
#ifdef TARGET_PC
    /* 16:9: the cave walls end at the 4:3 frame of the overview: pull their outer edges out over the black */
    MBModelWideExtend(mb3_MainMdlId, "kai1_jimen", 0, 4740, 1600, 0);
    MBModelWideExtend(mb3_MainMdlId, "kai3_jimen", 0, -5400, 1400, 0);
#endif
    MBModelAttrSet(mb3_MainMdlId, HU3D_MOTATTR_LOOP);
    MBScrollInit(0xCF0002, 20000, -1700);
    {
        HuVecF openingPos = { 0, 0, -4500 };
        HuVecF openingRot = { -33, 0, 0 };
        HuVecF mapPos = { -250, 0, -1700 };
        HuVecF mapRot = { -78, 0, 0 };
        MBOpeningViewSet(&openingRot, &openingPos, 20000);
        MBMapViewCameraSet(&mapRot, &mapPos, 20000);
    }
    MBLightHookSet(MB3_LightSet, MB3_LightReset);
    MBCapsuleColCreate(0xCF0003);
    MBBranchFlagSet(MASU_FLAG_BIT(6));
    MBBranchFlagSet(MASU_FLAG_BIT(1));
    MB3_ObjectCreate();
    HuDataDirClose(0xCF0000);
    MBMasuWalkPreHookSet(MB3Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB3Ev_MasuWalkPost);
    MBMasuHatenaHookSet(MB3Ev_MasuHatena);
    mb3_MainObj = MBAddObj(32768, 0, 0, MB3_MainObjUpdate);
}

static void MB3_ObjectCreate(void)
{
    int i;
    int mdlId;
    MASU *masuP;
    MASU *endP;
    int linkId;
    int j;
    MASU *masuP2;
    int endId;
    int masuNum;

    for (i = 0; i < 9; i++) {
        mb3_Work.objMdlId[i] = -1;
        if (mb3_ObjFileTbl[i] != 0) {
            mdlId = MBModelCreate(mb3_ObjFileTbl[i], NULL, FALSE);
            mb3_Work.objMdlId[i] = mdlId;
#ifdef TARGET_PC
            if(i == 0) { /* 16:9: the sea's corners show in the map view */
                MBModelWideExtend(mdlId, "umi", 0, 4000, 0, 1.2f);
                MBModelWideExtend(mdlId, "umi", 0, -4000, 0, 1.2f);
            }
#endif
            MBModelPosSet(mdlId, 0, 0, 0);
            MBMotionSpeedSet(mdlId, 0);
        }
    }
    mdlId = mb3_Work.objMdlId[0];
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MBMotionSpeedSet(mdlId, 1);
    MBModelDispSet(mb3_Work.objMdlId[8], FALSE);
    for (i = 0; i < 20; i++) {
        mb3_Work.coinMdl[i].mdlId = -1;
        mdlId = MBModelCreate(0xCF0006, NULL, TRUE);
        mb3_Work.coinMdl[i].mdlId = mdlId;
        MBModelPosSet(mdlId, 0, 0, 0);
        MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        MBModelDispSet(mdlId, FALSE);
    }
    if (mb3_Work.objMdlId[2] > 0) {
        endId = MBMasuFlagFind(0, 0x800, 0x800);
        masuP = MBMasuGet(0, endId);
        linkId = -1;
        for (i = 0; i < masuP->linkNum; i++) {
            linkId = masuP->linkTbl[i];
            endP = MBMasuGet(0, linkId);
            if (endP->linkNum == 0) {
                break;
            }
            linkId = -1;
        }
        if (linkId < 0) {
            linkId = endId;
        }
        mb3_Work.unk24 = linkId;
        endP = MBMasuGet(0, linkId);
        mdlId = mb3_Work.objMdlId[2];
        MBModelDispSet(mdlId, FALSE);
        MBModelPosSetV(mdlId, &endP->pos);
        MBModelRotSet(mdlId, 0, HuAtan(masuP->pos.x - endP->pos.x, masuP->pos.z - endP->pos.z), 0);
        mb3_Work.mot60 = MBMotionCreate(mdlId, 0xCF000F);
        mb3_Work.mot62 = MBMotionCreate(mdlId, 0xCF0010);
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionSpeedSet(mdlId, 0);
    }
    if (mb3_Work.objMdlId[5] > 0) {
        masuNum = MBMasuNumGet(0);
        for (j = 1; j <= masuNum; j++) {
            masuP2 = MBMasuGet(0, j);
            if (masuP2->flag & MASU_FLAG_BIT(14)) {
                if (masuP2->pos.y > 2000) {
                    mb3_Work.unk2C = j;
                } else {
                    mb3_Work.unk30 = j;
                }
            }
        }
    }
    mb3_Work.animId[0] = HuSprAnimRead(HuDataReadNum(0xCF0011, HU_MEMNUM_OVL));
    mb3_Work.animId[1] = HuSprAnimRead(HuDataReadNum(0xCF0012, HU_MEMNUM_OVL));
    mb3_Work.animId[2] = HuSprAnimRead(HuDataReadNum(0xCF0014, HU_MEMNUM_OVL));
    mb3_Work.animId[3] = HuSprAnimRead(HuDataReadNum(0xCF0015, HU_MEMNUM_OVL));
    for (i = 0; i < 4; i++) {
        mb3_Work.takiEffId[i] = MBEffCreate(mb3_Work.animId[0], 64);
        MBEffHookSet(mb3_Work.takiEffId[i], MB3_TakiEffHook);
        Hu3DModelLayerSet(mb3_Work.takiEffId[i], 3);
    }
    for (i = 0; i < 3; i++) {
        mb3_Work.splash1EffId[i] = MBEffCreate(mb3_Work.animId[1], 192);
        MBEffHookSet(mb3_Work.splash1EffId[i], MB3_Splash1EffHook);
        Hu3DModelLayerSet(mb3_Work.splash1EffId[i], 2);
        Hu3DModelPosSetV(mb3_Work.splash1EffId[i], &mb3ev_TakiEffPosTbl[i]);
        mb3_Work.splash2EffId[i] = MBEffCreate(mb3_Work.animId[1], 48);
        MBEffHookSet(mb3_Work.splash2EffId[i], MB3_Splash2EffHook);
        Hu3DModelLayerSet(mb3_Work.splash2EffId[i], 2);
        Hu3DModelPosSet(mb3_Work.splash2EffId[i], mb3ev_TakiEffPosTbl[i].x, mb3ev_TakiEffPosTbl[i].y, 50 + mb3ev_TakiEffPosTbl[i].z);
        MBAudFXEmiterSet(1500, &mb3ev_TakiEffPosTbl[i]);
    }
    mb3_Work.eff58 = MBEffCreate(mb3_Work.animId[2], 1);
    mb3_Work.eff5A = MBEffCreate(mb3_Work.animId[3], 1);
}

void MB3_Kill(void)
{
    int i;
    if (mb3_MainMdlId >= 0) {
        MBModelKill(mb3_MainMdlId);
        mb3_MainMdlId = -1;
    }
    MBCameraModelViewSet(-1, NULL, NULL, -1, 45, 63);
    for (i = 0; i < 9; i++) {
        if (mb3_Work.objMdlId[i] >= 0) {
            MBModelKill(mb3_Work.objMdlId[i]);
        }
        mb3_Work.objMdlId[i] = -1;
    }
    for (i = 0; i < 20; i++) {
        if (mb3_Work.coinMdl[i].mdlId >= 0) {
            MBModelKill(mb3_Work.coinMdl[i].mdlId);
        }
        mb3_Work.coinMdl[i].mdlId = -1;
    }
    for (i = 0; i < 4; i++) {
        if (mb3_Work.takiEffId[i] >= 0) {
            MBEffKill(mb3_Work.takiEffId[i]);
        }
        mb3_Work.takiEffId[i] = -1;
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
    if (mb3_Work.eff58 >= 0) {
        MBEffKill(mb3_Work.eff58);
    }
    if (mb3_Work.eff5A >= 0) {
        MBEffKill(mb3_Work.eff5A);
    }
    mb3_Work.eff58 = mb3_Work.eff5A = -1;
}

static void MB3_MainObjUpdate(OMOBJ *obj)
{
    MBCAMERA *cameraP;
    HuVecF pos;
    Mtx matrix;
    int i;
    MB3_COINMDL *coinP;
    int mdlId;

    if (MBKillCheck()) {
        if (mb3_MainObj != NULL) {
            omDelObjEx(mbObjMan, mb3_MainObj);
        }
        return;
    }
    cameraP = MBCameraGet();
    for (i = 0; i < 4; i++) {
        if (mb3_Work.timer[i]) {
            mb3_Work.timer[i]--;
        }
    }
    for (coinP = &mb3_Work.coinMdl[0], i = 0; i < 20; i++, coinP++) {
        if (coinP->time) {
            mdlId = coinP->mdlId;
            coinP->time--;
            if (coinP->time == 0) {
                MBModelDispSet(mdlId, FALSE);
                coinP->seId0 = coinP->seId1 = -1;
            } else {
                if (coinP->vel.y < 13.333333f) {
                    coinP->vel.y += 0.1388889f;
                }
                MBModelPosGet(mdlId, &pos);
                VECAdd(&pos, &coinP->vel, &pos);
                MBModelPosSetV(mdlId, &pos);
                if (coinP->seId0 >= 0) {
                    HuAudFXEmiterUpDate(coinP->seId0, &pos);
                }
                if (coinP->seId1 >= 0) {
                    HuAudFXEmiterUpDate(coinP->seId1, &pos);
                }
            }
        }
    }
    if (mb3_Work.unk74) {
        Hu3DModelObjMtxGet(MBModelIdGet(mb3_Work.objMdlId[3]), "yybone3-bnhook", matrix);
        MBMasuMtxSet(MBMasuFlagMatchFind(0, 0x80), matrix);
        if (MBMotionEndCheck(mb3_Work.objMdlId[3])) {
            mb3_Work.unk74 = 0;
        }
    }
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
                effDataP->color.r = 0.98f * (160 + 70 * rand);
                effDataP->color.g = 0.98f * (200 + 40 * rand);
                effDataP->color.b = 0.98f * (180 + 55 * rand);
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

static void MB3Ev_Turuhasi(int playerNo);
static void MB3Ev_RollRock(int playerNo);
static void MB3Ev_YYHou(int playerNo);
static void MB3Ev_Asiba(int playerNo);
static void MB3_RollRockPathUpdate(void);
static void MB3_RollRockEffUpdate(HuVecF *pos);
static void MB3_RollRockEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB3_RollRockDustCreate(HuVecF *pos);
static void MB3_TuruhasiEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB3_TuruhasiEffCreate(MB3_PLAYER *playerP);
static void MB3_ImpactEffUpdate(int mdlId, int time);
static void MB3_ImpactEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix);
static void MB3_ImpactEffPosSet(HuVecF *pos, float rotX, float rotY);
static int MB3Ev_BitGet(u32 flag, u32 mask);
static u32 MB3Ev_MasuFlagGet(int no, u32 mask);
static void MB3_AsibaPlayerUpdate(void);
static float MB3_AsibaMinYGet(int no, HuVecF *pos);
static inline float mb3_fabsf(float f) { return __fabsf(f); }
static void MB3_AsibaPlayerEffCreate(MB3_PLAYER *playerP, int type);
static void MB3Ev_KubiBone(MASU *masuP, int no);
static void MB3_CoinEffInit(void);
static void MB3_CoinEffClose(void);
static void MB3_CoinEffCreate(HuVecF *pos);
static void MB3_CoinEffUpdate(void);
static float MB3_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir);

int MB3Ev_MasuHatena(int playerNo)
{
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, GwPlayer[playerNo].masuId);
    u32 flag = masuP->flag & MASU_FLAG_MAP;
    int no;
    if (flag & 0x800) {
        MB3Ev_Turuhasi(playerNo);
    }
    if (flag & 0x1018) {
        no = MB3Ev_BitGet(flag, 0x1018);
        if (no == 1) {
            MB3Ev_RollRock(playerNo);
        }
    }
    if (flag & 0x2000) {
        MB3Ev_YYHou(playerNo);
    }
    if (flag & 0x4000) {
        MB3Ev_Asiba(playerNo);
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
    s16 masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    u32 flag = masuP->flag & MASU_FLAG_MAP;
    int mdlId;
    int no;
    if ((flag & 0x80) && mb3_Work.unk74 == 0) {
        mdlId = mb3_Work.objMdlId[3];
        if (mdlId >= 0) {
            MBMotionTimeSet(mdlId, 0);
            MBMotionSpeedSet(mdlId, 1);
        }
        mb3_Work.unk74 = 1;
        MBAudFXPlay(1507);
    }
    if (flag & 0x8020) {
        no = MB3Ev_BitGet(flag, 0x8020);
        MB3Ev_KubiBone(masuP, no);
    }
    return 0;
}

// NONMATCHING: local int register numbering swapped (r29/r30)
static void MB3Ev_KubiBone(MASU *masuP, int no)
{
    static float radius[4] = { 0, 10, 60, 0 };
    HuVecF pos;
    HuVecF rot;
    Mtx rotMtx;
    Mtx rotMtx2;
    float baseRot;
    float angle;
    float speed;
    int i;
    int count;
    MB3_COINMDL *coinP;
    int mdlId;

    if (mb3_Work.timer[no] == 0) {
        mb3_Work.timer[no] = 180;
        pos = masuP->pos;
        pos.y += 300;
        baseRot = radius[no];
        count = 10;
        for (coinP = &mb3_Work.coinMdl[0], i = 0; i < 20; i++, coinP++) {
            if (coinP->time == 0) {
                coinP->time = 180;
                angle = baseRot + 20 * MBEffSRandF();
                speed = 6.6666665f + 1.6666666f * (3 * MBEffRandF());
                coinP->vel.x = speed * HuSin(angle);
                coinP->vel.z = speed * HuCos(angle);
                coinP->vel.y = 1.6666666f * (-2 * MBEffRandF()) - 1.6666666f;
                MTXRotRad(rotMtx, 'Y', 0.017453292f * angle);
                MTXRotRad(rotMtx2, 'Z', 0.017453292f * (45 * MBEffSRandF()));
                MTXConcat(rotMtx2, rotMtx, rotMtx);
                Hu3DMtxRotGet(rotMtx, &rot);
                mdlId = coinP->mdlId;
                MBModelDispSet(mdlId, TRUE);
                MBModelPosSet(mdlId, pos.x + 100 * (0.3 * MBEffSRandF()), pos.y - 100 * (0.3 * MBEffRandF()), pos.z + 100 * (0.3 * MBEffSRandF()));
                MBModelRotSetV(mdlId, &rot);
                MBMotionTimeSet(mdlId, 6 * MBEffRandF());
                coinP->seId0 = coinP->seId1 = -1;
                if (i == 0) {
                    coinP->seId0 = HuAudFXEmiterPlay(1502, &pos);
                    coinP->seId1 = HuAudFXEmiterPlay(1508, &pos);
                }
                count--;
                if (count <= 0) {
                    break;
                }
            }
        }
    }
}

//@@MID@@
// NONMATCHING: register allocation / float local reuse differs
static void MB3Ev_YYHou(int playerNo)
{
    Mtx rotMtx;
    Mtx rotMtx2;
    int hitNo[4];
    HuVecF pos;
    HuVecF vel;
    HuVecF effPos;
    HuVecF rot;
    int flag;
    int effTime;
    MASU *masuP;
    MASU *destP;
    s16 masuId;
    int mdlId;
    int yyMdlId;
    int destId;
    int hitCnt;
    int execF;
    int i;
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
    mb3_Work.eff5C = MBEffCreate(mb3_Work.animId[3], 32);
    MBEffAttrSet(mb3_Work.eff5C, MB_EFFECT_ATTR_UPAUSE);
    MBEffHookSet(mb3_Work.eff5C, MB3_ImpactEffHook);
    Hu3DModelLayerSet(mb3_Work.eff5C, 3);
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
        i = (s32)(3 * MBEffRandF()) + 1;
        destId = MBMasuFlagFind(0, MB3Ev_MasuFlagGet(i, 0x300), 0x300);
        hitCnt = 0;
        for (i = 0; i < 4; i++) {
            if (destId == GwPlayer[i].masuId) {
                hitNo[i] = i;
                hitCnt++;
            }
        }
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        MBEffKill(mb3_Work.eff5C);
        mb3_Work.eff5C = mb3_Work.eff5E = -1;
        MBPlayerPosFixWarp(playerNo, destId, TRUE);
        MBCameraFocusMasuSet(destId);
        MBCameraSkipSet(FALSE);
        WipeCreate(1, 0x81, 30);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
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

    effP = Hu3DData[mb3_Work.eff5C].hookData;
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

// NONMATCHING: register allocation of locals differs
static void MB3Ev_RollRock(int playerNo)
{
    HuVecF rockPos;
    HuVecF camPos;
    int flag;
    int masuNum;
    int i;
    MASU *masuP2;
    int j;
    int rockMdlId;
    MASU *linkP;
    int state;
    int seNo;
    s16 masuId;
    s16 startId;
    int len;
    int timer;
    int doneF;
    int maxLen;
    s16 linkId;
    MASU *masuP;
    float zoom;

    state = 0;
    seNo = -1;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(0, masuId);
    MBPlayerMotIdleSet(playerNo);
    flag = masuP->flag & MASU_FLAG_MAP;
    memset(&mb3_Work.player[0], 0, sizeof(mb3_Work.player));
    for (i = 0; i < 4; i++) {
        startId = GwPlayer[i].masuId;
        masuP2 = MBMasuGet(0, startId);
        for (j = 0; j < masuP2->linkNum; j++) {
            linkId = masuP2->linkTbl[j];
            linkP = MBMasuGet(0, linkId);
            if (linkP->flag & 0x40) {
                mb3_Work.player[i].moveF = 1;
                mb3_Work.player[i].masuId = linkId;
                break;
            }
        }
    }
    mb3_Work.unk70 = 0;
    masuNum = MBMasuNumGet(0);
    maxLen = 0;
    startId = 0;
    for (i = 1; i <= masuNum; i++) {
        len = 0;
        masuP2 = MBMasuGet(0, i);
        while ((masuP2->flag & 0x40) && masuP2->linkNum != 0) {
            linkP = NULL;
            for (j = 0; j < masuP2->linkNum; j++) {
                linkP = MBMasuGet(0, masuP2->linkTbl[j]);
                if (linkP->flag & 0x40) {
                    break;
                }
                linkP = NULL;
            }
            if (linkP == NULL) {
                break;
            }
            masuP2 = linkP;
            len++;
        }
        if (maxLen < len) {
            startId = i;
            maxLen = len;
        }
    }
    mb3_Work.unk28 = startId;
    MB3_RollRockPathUpdate();
    rockMdlId = mb3_Work.objMdlId[7];
    MBMotionSpeedSet(rockMdlId, 0);
    MBMotionTimeSet(rockMdlId, 0);
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0x81, 1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    zoom = MBCameraZoomGet();
    mb3_Work.eff5C = MBEffCreate(mb3_Work.animId[2], 32);
    MBEffAttrSet(mb3_Work.eff5C, MB_EFFECT_ATTR_UPAUSE);
    MBEffHookSet(mb3_Work.eff5C, MB3_TuruhasiEffHook);
    Hu3DModelLayerSet(mb3_Work.eff5C, 3);
    mb3_Work.eff5E = MBEffCreate(mb3_Work.animId[3], 64);
    MBEffAttrSet(mb3_Work.eff5E, MB_EFFECT_ATTR_UPAUSE);
    MBEffHookSet(mb3_Work.eff5E, MB3_RollRockEffHook);
    Hu3DModelLayerSet(mb3_Work.eff5E, 3);
    MBCameraFocusSet(-1);
    Hu3DModelObjPosGet(MBModelIdGet(rockMdlId), "trap-iwa1", &camPos);
    MBCameraPosTargetSetV(&camPos);
    MBCameraZoomSet(3000);
    MBCameraSkipSet(FALSE);
    MBStarDispSetAll(FALSE);
    WipeCreate(1, 0x81, 30);
    MBCameraQuakeSet(60, 50);
    while (WipeCheckEnd() != 0) {
        MBCameraPosTargetSetV(&camPos);
        HuPrcVSleep();
    }
    MBMotionSpeedSet(rockMdlId, 1.2f);
    do {
        masuP2 = MBMasuGet(0, mb3_Work.unk28);
        switch (state) {
            case 0:
                if (MB3Ev_BitGet(masuP2->flag, 0x1018) == 2) {
                    state++;
                }
                break;
            case 1:
                WipeColorSet(0, 0, 0);
                WipeCreate(2, 0, 30);
                state++;
                break;
            case 2:
                if (WipeCheckEnd() == 0) {
                    MBAudFXPlay(1509);
                    MBMotionSpeedSet(rockMdlId, 6);
                    timer = 25;
                    state++;
                }
                break;
            case 3:
                timer--;
                if (timer < 0) {
                    MBMotionSpeedSet(rockMdlId, 1.2f);
                    WipeCreate(1, 0, 30);
                    i = MBMasuFlagFind(0, MB3Ev_MasuFlagGet(2, 0x8020), 0x8020);
                    MB3Ev_KubiBone(MBMasuGet(0, i), 2);
                    state++;
                }
                break;
        }
        Hu3DModelObjPosGet(MBModelIdGet(rockMdlId), "trap-iwa1", &rockPos);
        mb3_Work.unk64 = rockPos;
        camPos = mb3_Work.unk64;
        MBCameraPosTargetSetV(&camPos);
        VECSubtract(&rockPos, &masuP2->pos, &rockPos);
        rockPos.y = 0.1f;
        if (VECMag(&rockPos) < 240.00002f) {
            for (j = 0; j < masuP2->linkNum; j++) {
                linkP = MBMasuGet(0, masuP2->linkTbl[j]);
                if (linkP->flag & 0x40) {
                    mb3_Work.unk28 = masuP2->linkTbl[j];
                    break;
                }
            }
        }
        if (MBMotionTimeGet(rockMdlId) > 10 && MBMotionTimeGet(rockMdlId) < 800) {
            MB3_RollRockEffUpdate(&mb3_Work.unk64);
            MB3_RollRockDustCreate(&mb3_Work.unk64);
        }
        if (MBMotionTimeGet(rockMdlId) > 10) {
            if (MBMotionTimeGet(rockMdlId) < 820) {
                if (seNo < 0) {
                    seNo = HuAudFXPlay(1506);
                }
            } else if (seNo >= 0) {
                HuAudFXStop(seNo);
                seNo = -1;
                OSReport("GOROGORO Stop!\n");
            }
        }
        MB3_RollRockPathUpdate();
        HuPrcVSleep();
        doneF = TRUE;
        for (i = 0; i < 4; i++) {
            if (mb3_Work.player[i].moveF == 1) {
                doneF = FALSE;
            }
        }
    } while (doneF == FALSE);
    for (i = 0; i < 60; i++) {
        MB3_RollRockPathUpdate();
        HuPrcVSleep();
    }
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0x81, 1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    MBStarDispSetAll(TRUE);
    MBEffKill(mb3_Work.eff5C);
    MBEffKill(mb3_Work.eff5E);
    mb3_Work.eff5C = mb3_Work.eff5E = -1;
    for (i = 0; i < 4; i++) {
        mb3_Work.player[i].state = -1;
    }
    MB3_RollRockPathUpdate();
    masuId = GwPlayer[playerNo].masuId;
    MBPlayerPosFixCurr(masuId, TRUE);
    MBMotionSpeedSet(rockMdlId, 0);
    MBMotionTimeSet(rockMdlId, 0);
    MBCameraFocusSet(-1);
    MBCameraZoomSet(zoom);
    MBCameraFocusMasuSet(masuId);
    MBCameraSkipSet(FALSE);
    WipeCreate(1, 0x81, 30);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
}

// lbl_1_data_108: unreferenced table in the original data
float mb3_UnusedTbl[4] = { 0, 100, 200, 300 };

// NONMATCHING: minor register allocation differences
static void MB3_RollRockPathUpdate(void)
{
    static float radius[4] = { 180, 90, 270, 0 };
    HuVecF diff;
    HuVecF pos;
    HuVecF ofs;
    HuVecF dir;
    MASU *masuP;
    MASU *playerMasuP;
    MB3_PLAYER *playerP;
    float len;
    float dist;
    float angle;
    int nodeId;
    int i;
    int jumpF;

    {
        dist = 450;
        nodeId = mb3_Work.unk28;
        pos = mb3_Work.unk64;
        while (1) {
            masuP = MBMasuGet(0, nodeId);
            VECSubtract(&masuP->pos, &pos, &diff);
            diff.y = 0.0001f;
            len = VECMag(&diff);
            dist -= len;
            if (dist <= 0) {
                break;
            }
            pos = masuP->pos;
            nodeId = masuP->linkTbl[0];
        }
        dist += len;
        angle = HuAtan(diff.x, diff.z);
        VECSubtract(&masuP->pos, &pos, &dir);
        VECScale(&dir, &diff, dist / len);
        VECAdd(&pos, &diff, &pos);
    }
    VECNormalize(&dir, &dir);
    jumpF = 0;
    if ((masuP->flag & 0x40) == 0) {
        jumpF = 1;
    }
    playerP = &mb3_Work.player[0];
    for (i = 0; i < 4; i++, playerP++) {
        if (playerP->moveF == 0) {
            continue;
        }
        playerMasuP = MBMasuGet(0, playerP->masuId);
        switch (playerP->state) {
            case 0:
                MBPlayerPosGet(i, &playerP->pos);
                MBPlayerRotGet(i, &playerP->rot);
                playerP->side = -1;
                playerP->state++;
                break;
            case 1:
                MBAngleMoveTo(&playerP->rot.y, 0, 0.1f);
                VECSubtract(&pos, &playerMasuP->pos, &diff);
                diff.y = 0.01f;
                if (VECMag(&diff) > 600) {
                    break;
                }
                playerP->side = mb3_Work.unk70++;
                MBPlayerMotionNoShiftSet(i, 9, 0, 0, 0);
                playerP->jumpTime = 36;
                playerP->state++;
                // fallthrough
            case 2:
                len = HuAtan(mb3_Work.unk64.x - playerP->pos.x, mb3_Work.unk64.z - playerP->pos.z);
                MBAngleMoveTo(&playerP->rot.y, len, 0.1f);
                playerP->jumpTime -= 1;
                if (playerP->jumpTime > 0) {
                    break;
                }
                MBPlayerMotionNoShiftSet(i, 3, 0, 8, HU3D_MOTATTR_LOOP | 1);
                playerP->state++;
                // fallthrough
            case 3:
                VECScale(&dir, &diff, 14.166666f);
                VECAdd(&playerP->pos, &diff, &playerP->pos);
                ofs.x = 100 * (1.2f * HuSin(angle + radius[playerP->side]));
                ofs.y = 0;
                ofs.z = 100 * (1.2f * HuCos(angle + radius[playerP->side]));
                VECAdd(&pos, &ofs, &diff);
                VECSubtract(&diff, &playerP->pos, &diff);
                VECScale(&diff, &diff, 0.08f);
                VECAdd(&diff, &playerP->pos, &playerP->pos);
                MBAngleMoveTo(&playerP->rot.y, angle, 0.15f);
                if (jumpF != 0) {
                    VECAdd(&masuP->pos, &ofs, &diff);
                    VECSubtract(&diff, &playerP->pos, &diff);
                    len = 0.8f;
                    dist = -2450.0f;
                    diff.x /= len;
                    diff.z /= len;
                    diff.y = diff.y / len - 0.5f * len * dist;
                    VECScale(&diff, &playerP->vel, 0.016666668f);
                    playerP->jumpTime = 60 * len;
                    playerP->gravity = 0.016666668f * (0.016666668f * dist);
                    playerP->unk24 = angle;
                    MBPlayerMotionNoShiftSet(i, 4, 0, 8, 0);
                    playerP->timer = 0;
                    playerP->masuId = masuP->linkTbl[0];
                    playerP->state++;
                }
                break;
            case 4:
                playerP->vel.y += playerP->gravity;
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                if (playerP->timer == 0) {
                    if (playerP->jumpTime <= 5) {
                        MBPlayerMotionNoShiftSet(i, 5, 0, 0, 0);
                        playerP->timer++;
                    }
                }
                MBAngleMoveTo(&playerP->rot.y, playerP->unk24, 0.15f);
                playerP->jumpTime -= 1;
                if (playerP->jumpTime > 0) {
                    break;
                }
                playerP->moveF = 2;
                playerP->jumpTime = 12;
                playerP->state++;
                break;
            case 5:
                playerP->jumpTime -= 1;
                if (playerP->jumpTime > 0) {
                    break;
                }
                MBPlayerMotionNoShiftSet(i, 1, 0, 8, HU3D_MOTATTR_LOOP | 1);
                playerP->state++;
                break;
            case 6:
                MBAngleMoveTo(&playerP->rot.y, 0, 0.15f);
                playerP->moveF = 2;
                break;
            case -1:
                GwPlayer[i].masuId = playerP->masuId;
                MBPlayerPosReset(i);
                playerP->rot.x = playerP->rot.y = playerP->rot.z = 0;
                MBPlayerMotionNoShiftSet(i, 1, 0, 0, HU3D_MOTATTR_LOOP | 1);
                break;
        }
        if (playerP->state >= 0) {
            MBPlayerPosSetV(i, &playerP->pos);
        }
        MBPlayerRotSetV(i, &playerP->rot);
    }
}

static void MB3_RollRockEffUpdate(HuVecF *pos)
{
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    float angle;
    float speed;
    int i;
    int count;

    effP = Hu3DData[mb3_Work.eff5C].hookData;
    count = 1;
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time == 0) {
            effDataP->time++;
            effDataP->rot.z = 360 * MBEffRandF();
            angle = MBEffRandF();
            effDataP->color.r = 230;
            effDataP->color.g = 255;
            effDataP->color.b = 255;
            effDataP->pos.x = pos->x + 100 * (0.2f * MBEffSRandF());
            effDataP->pos.y = pos->y - 150;
            effDataP->pos.z = pos->z + 100 * (0.2f * MBEffSRandF());
            angle = 360 * MBEffRandF();
            dir.x = HuSin(angle);
            dir.z = HuCos(angle);
            speed = 13.333333f + 1.6666666f * (5 * MBEffRandF());
            effDataP->vel.x = dir.x * speed + 1.6666666f * MBEffSRandF();
            effDataP->vel.z = dir.z * speed + 1.6666666f * MBEffSRandF();
            effDataP->vel.y = 3.3333333f + 1.6666666f * (2 * MBEffRandF());
            effDataP->parManId = 18 + 0.2f * (60 * MBEffRandF());
            effDataP->color.a = 150 + 100 * MBEffRandF();
            effDataP->scale = 20 + 40 * MBEffRandF();
            effDataP->animBank = 3 * MBEffRandF();
            count--;
            if (count <= 0) {
                break;
            }
        }
    }
}

static void MB3_RollRockEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    int i;

    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time != 0) {
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.x *= 0.94f;
            effDataP->vel.z *= 0.94f;
            effDataP->scale += 6;
            effDataP->color.a *= 0.99f;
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

static void MB3_RollRockDustCreate(HuVecF *pos)
{
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    HuVecF dir;
    float angle;
    float speed;
    int i;
    u32 count;

    effP = Hu3DData[mb3_Work.eff5E].hookData;
    effDataP = effP->data;
    count = 1;
    for (i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time == 0) {
            effDataP->time = 60 * (0.7f + 0.5f * MBEffRandF());
            angle = 360 * MBEffSRandF();
            dir.x = HuSin(angle);
            dir.y = 0;
            dir.z = HuCos(angle);
            effDataP->pos.x = pos->x + 100 * MBEffSRandF();
            effDataP->pos.y = pos->y - 120.00001f;
            effDataP->pos.z = pos->z + 100 * MBEffSRandF();
            speed = 1.6666666f * (10 * MBEffRandF());
            effDataP->vel.x = dir.x * speed;
            effDataP->vel.z = dir.z * speed;
            effDataP->vel.y = speed * (0.1f + 0.2f * MBEffRandF());
            effDataP->rot.z = 360 * MBEffRandF();
            effDataP->scale = 90 + 100 * MBEffRandF();
            effDataP->color.a = 100 + 80 * MBEffRandF();
            angle = MBEffRandF();
            effDataP->color.r = 70 + 70 * angle;
            effDataP->color.g = 64 + 68 * angle;
            effDataP->color.b = 54 + 60 * angle;
            count--;
            if (count < 1) {
                break;
            }
        }
    }
}

// NONMATCHING: register allocation / local ordering differs
static void MB3Ev_Turuhasi(int playerNo)
{
    HuVecF pos;
    HuVecF camRot;
    HuVecF coinPos;
    int flag;
    int remain;
    MB3_PLAYER *playerP;
    MASU *curP;
    MASU *destP;
    int mdlId;
    int i;
    s16 mesId;
    int idleF;
    u16 btn;
    int yesF = 0;
    int coinNum;
    int pressF;
    int hitF;
    int coinF;
    s16 masuId;
    char *hookName;
    float t;
    float zoom;

    masuId = GwPlayer[playerNo].masuId;
    curP = MBMasuGet(0, masuId);
    MBPlayerMotIdleSet(playerNo);
    flag = curP->flag & MASU_FLAG_MAP;
    destP = MBMasuGet(0, mb3_Work.unk24);
    mdlId = mb3_Work.objMdlId[2];
    if (MBPlayerCoinGet(playerNo) < 5) {
        pos = destP->pos;
        pos.y -= 100;
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionTimeSet(mdlId, 0);
        MBMotionSpeedSet(mdlId, 1);
        MBModelPosSetV(mdlId, &pos);
        MBModelDispSet(mdlId, TRUE);
        MBAudFXPlay(1511);
        HuPrcVSleep();
        for (i = 0; i < 20; i++) {
            t = 1 - 0.05263158f * i;
            t = 1 - t * t;
            MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
            HuPrcVSleep();
        }
        MBMotionNoSet(mdlId, mb3_Work.mot62, HU3D_MOTATTR_LOOP | 1);
        MBWinCreate(2, 0x2F0002, 19);
        MBTopWinWait();
        MBTopWinKill();
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionTimeSet(mdlId, MBMotionMaxTimeGet(mdlId));
        MBMotionSpeedSet(mdlId, -2);
        for (i = 0; i < 10; i++) {
            t = 0.11111111f * i;
            t = 1 - t * t;
            MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
            HuPrcVSleep();
        }
        MBModelDispSet(mdlId, FALSE);
        return;
    }
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0x81, 1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        if (i != playerNo) {
            MBModelDispSet(MBPlayerModelGet(i), FALSE);
        }
    }
    MBPlayerRotSet(playerNo, 0, HuAtan(destP->pos.x - curP->pos.x, destP->pos.z - curP->pos.z), 0);
    MBCameraFocusMasuSet(mb3_Work.unk24);
    zoom = MBCameraZoomGet();
    MBCameraZoomSet(2000);
    MBCameraSkipSet(FALSE);
    WipeCreate(1, 0x81, 30);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    mdlId = mb3_Work.objMdlId[2];
    pos = destP->pos;
    pos.y -= 100;
    MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
    MBMotionTimeSet(mdlId, 0);
    MBMotionSpeedSet(mdlId, 1);
    MBModelPosSetV(mdlId, &pos);
    MBModelDispSet(mdlId, TRUE);
    MBAudFXPlay(1511);
    HuPrcVSleep();
    for (i = 0; i < 20; i++) {
        t = 1 - 0.05263158f * i;
            t = 1 - t * t;
        MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
        HuPrcVSleep();
    }
    MBMotionNoSet(mdlId, mb3_Work.mot62, HU3D_MOTATTR_LOOP | 1);
    MBWinCreateChoice(0, 0x2F0000, 19, 0);
    if (GwPlayer[playerNo].comF) {
        MBComChoiceSetUp();
    }
    MBTopWinWait();
    yesF = 0;
    if (MBWinLastChoiceGet() == 0) {
        yesF = 1;
    }
    MBTopWinKill();
    if (yesF != 0) {
        memset(&mb3_Work.player[0], 0, sizeof(mb3_Work.player));
        playerP = &mb3_Work.player[0];
        MBCoinAddDispExec(playerNo, -5, TRUE);
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            if (i != playerNo) {
                MBModelDispSet(MBPlayerModelGet(i), FALSE);
            }
        }
        MBPlayerRotSet(playerNo, 0, HuAtan(destP->pos.x - curP->pos.x, destP->pos.z - curP->pos.z), 0);
        pos.x = -826;
        pos.y = 4162;
        pos.z = -2260;
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionTimeSet(mdlId, 0);
        MBMotionSpeedSet(mdlId, 0);
        MBModelPosSetV(mdlId, &pos);
        MBPlayerPosSet(playerNo, 200 + curP->pos.x, curP->pos.y, 600 + curP->pos.z);
        MBPlayerRotSet(playerNo, 0, 0, 0);
        MBPlayerPosGet(playerNo, &playerP->pos);
        MBPlayerRotGet(playerNo, &playerP->rot);
        playerP->motId0 = MBPlayerMotionCreate(playerNo, 0x8C0044);
        playerP->motId1 = MBPlayerMotionCreate(playerNo, 0x8C0045);
        MBPlayerMotionNoShiftSet(playerNo, playerP->motId0, 0, 0, HU3D_MOTATTR_LOOP | 1);
        MBModelRotSet(mb3_Work.objMdlId[8], 90, 0, 0);
        MBModelPosSet(mb3_Work.objMdlId[8], 0, 0, 10);
        MBModelDispSet(mb3_Work.objMdlId[8], TRUE);
        hookName = CharModelItemHookGet(GwPlayer[playerNo].charNo, 2, 0);
        MBModelHookSet(MBPlayerModelGet(playerNo), hookName, mb3_Work.objMdlId[8]);
        playerP->effId = MBEffCreate(mb3_Work.animId[2], 64);
        MBEffAttrSet(playerP->effId, MB_EFFECT_ATTR_UPAUSE);
        MBEffHookSet(playerP->effId, MB3_TuruhasiEffHook);
        Hu3DModelLayerSet(playerP->effId, 3);
        Hu3DModelPosSetV(playerP->effId, &playerP->pos);
        MB3_CoinEffInit();
        MBCameraFocusSet(-1);
        MBCameraPosTargetSet(150 + curP->pos.x, curP->pos.y, 500 + curP->pos.z);
        MBCameraZoomSet(2500);
        MBCameraRotGet(&camRot);
        MBCameraRotSet(camRot.x, -20, camRot.z);
        MBCameraSkipSet(FALSE);
        WipeCreate(1, 0x81, 30);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        MBMotionSpeedSet(mdlId, 1);
        MBAudFXPlay(1511);
        for (i = 0; i < 20; i++) {
            t = 1 - 0.05263158f * i;
            t = 1 - t * t;
            MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
            HuPrcVSleep();
        }
        MBMotionNoSet(mdlId, mb3_Work.mot62, HU3D_MOTATTR_LOOP | 1);
        mesId = GameMesTimerCreate(5);
        GameMesTimerValueSet(mesId, 5);
        MBWinCreate(2, 0x2F0001, 19);
        MBTopWinWait();
        MBTopWinKill();
        MBPlayerMotionNoSet(playerNo, playerP->motId1, 0);
        MBPlayerMotionTimeSet(playerNo, 0);
        MBPlayerMotionSpeedSet(playerNo, 0);
        coinNum = 0;
        idleF = 1;
        pressF = 0;
        hitF = 0;
        coinF = 0;
        for (i = 0; i < 360; i++) {
            btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
            if (GwPlayer[playerNo].comF && (i & 3) == 0 && MBEffRandF() < 0.6f) {
                btn |= PAD_BUTTON_A;
            }
            if (i >= 300) {
                btn = 0;
            }
            if (btn & PAD_BUTTON_A) {
                pressF = 1;
                playerP->timer++;
            }
            if (playerP->timer >= 3) {
                playerP->timer = 0;
                coinNum++;
                coinF = 1;
            }
            if (pressF != 0) {
                if (idleF == 0) {
                    MBPlayerMotionTimeSet(playerNo, 0);
                    MBPlayerMotionSpeedSet(playerNo, 2);
                    idleF = 1;
                } else {
                    MBPlayerMotionTimeSet(playerNo, 5);
                    MBPlayerMotionSpeedSet(playerNo, 1);
                    pressF = 0;
                    idleF = 0;
                }
            }
            if (MBPlayerMotionEndCheck(playerNo) != 0) {
                MBPlayerMotionTimeSet(playerNo, 0);
                MBPlayerMotionSpeedSet(playerNo, 0);
                idleF = 1;
            }
            if (hitF == 0) {
                if (MBPlayerMotionTimeGet(playerNo) >= 5) {
                    hitF = 1;
                    MBAudFXPlay(1505);
                    MB3_TuruhasiEffCreate(playerP);
                    if (coinF != 0) {
                        coinPos = playerP->pos;
                        coinPos.z += 100;
                        MB3_CoinEffCreate(&coinPos);
                        coinF = 0;
                    }
                }
            } else if (idleF != 0) {
                hitF = 0;
            }
            MB3_CoinEffUpdate();
            if (mesId >= 0) {
                remain = 299 - i;
                if (remain >= 0) {
                    GameMesTimerValueSet(mesId, remain / 60);
                } else {
                    GameMesTimerEnd(mesId);
                    mesId = -1;
                }
            }
            HuPrcVSleep();
        }
        MBCoinAddDispExec(playerNo, coinNum, TRUE);
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionTimeSet(mdlId, MBMotionMaxTimeGet(mdlId));
        MBMotionSpeedSet(mdlId, -2);
        for (i = 0; i < 10; i++) {
            t = 0.11111111f * i;
            t = 1 - t * t;
            MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
            HuPrcVSleep();
        }
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        MBCameraRotSetV(&camRot);
        MBModelHookReset(MBPlayerModelGet(playerNo));
        MBModelDispSet(mb3_Work.objMdlId[8], FALSE);
        MBPlayerMotionKill(playerNo, playerP->motId0);
        MBPlayerMotionKill(playerNo, playerP->motId1);
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 0, HU3D_MOTATTR_LOOP | 1);
        MB3_CoinEffClose();
        MBEffKill(playerP->effId);
    } else {
        MBMotionNoSet(mdlId, mb3_Work.mot60, 0);
        MBMotionTimeSet(mdlId, MBMotionMaxTimeGet(mdlId));
        MBMotionSpeedSet(mdlId, -2);
        for (i = 0; i < 10; i++) {
            t = 0.11111111f * i;
            t = 1 - t * t;
            MBModelPosSet(mdlId, pos.x, pos.y + 100 * t, pos.z);
            HuPrcVSleep();
        }
        WipeColorSet(0, 0, 0);
        WipeCreate(2, 0x81, 1);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
    }
    MBModelDispSet(mdlId, FALSE);
    for (i = 0; i < 4; i++) {
        MBModelDispSet(MBPlayerModelGet(i), TRUE);
    }
    MBPlayerPosReset(playerNo);
    MBPlayerRotSet(playerNo, 0, 0, 0);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 0, HU3D_MOTATTR_LOOP | 1);
    MBModelPosSetV(mb3_Work.objMdlId[2], &destP->pos);
    MBCameraFocusMasuSet(masuId);
    MBCameraZoomSet(zoom);
    MBCameraSkipSet(FALSE);
    WipeCreate(1, 0x81, 30);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

static void MB3_TuruhasiEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    int i;

    if (effP->count == 0) {
        for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
        }
        effP->count = 1;
    }
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time != 0) {
            VECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
            effDataP->vel.y += -0.5444445f;
            effDataP->parManId--;
            if (effDataP->parManId <= 0) {
                effDataP->time = 0;
                effDataP->scale = 0;
                effDataP->color.a = 0;
            } else if (effDataP->parManId < 10 && effDataP->color.a >= 20) {
                effDataP->color.a -= 20;
            }
        }
    }
}

static void MB3_TuruhasiEffCreate(MB3_PLAYER *playerP)
{
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    float angle;
    float speed;
    int i;
    int count;

    effP = Hu3DData[playerP->effId].hookData;
    count = 3;
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time == 0) {
            effDataP->time++;
            effDataP->rot.z = 360 * MBEffRandF();
            angle = MBEffRandF();
            effDataP->color.r = 215;
            effDataP->color.g = 255;
            effDataP->color.b = 205;
            angle = playerP->rot.y;
            effDataP->pos.x = 100 * HuSin(angle);
            effDataP->pos.y = 0;
            effDataP->pos.z = 100 * HuCos(angle);
            angle = 360 * MBEffRandF();
            speed = 2.5f + 1.6666666f * (1.5f * MBEffRandF());
            effDataP->vel.x = speed * HuSin(angle);
            effDataP->vel.z = speed * HuCos(angle);
            effDataP->vel.y = 6.6666665f + 1.6666666f * (5 * MBEffRandF());
            effDataP->parManId = 30 + 0.3f * (60 * MBEffRandF());
            effDataP->color.a = 128 + 100 * MBEffRandF();
            effDataP->scale = 5 + 40 * MBEffRandF();
            effDataP->animBank = 3 * MBEffRandF();
            count--;
            if (count <= 0) {
                break;
            }
        }
    }
}

static void MB3Ev_Asiba(int playerNo)
{
    int flag;
    Mtx matrix;
    int i;
    int highF;
    int hitCnt;
    int doneF = 0;
    int mdlId;
    MASU *masuP;
    s16 masuId;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(0, masuId);
    flag = masuP->flag & MASU_FLAG_MAP;
    highF = 0;
    mdlId = mb3_Work.objMdlId[6];
    if (masuP->pos.y > 2000) {
        highF = 1;
        mdlId = mb3_Work.objMdlId[5];
    }
    MBMotionSpeedSet(mdlId, 0);
    MBMotionTimeSet(mdlId, 0);
    memset(&mb3_Work.player[0], 0, sizeof(mb3_Work.player));
    hitCnt = 0;
    for (i = 0; i < 4; i++) {
        if (masuId == GwPlayer[i].masuId) {
            mb3_Work.player[i].active = 1;
            mb3_Work.player[i].masuId = masuId;
            if (highF == 0) {
                mb3_Work.player[i].stageNo = 3;
            }
            MBPlayerMotionNoShiftSet(i, 9, 0, 0, 0);
            hitCnt++;
        } else if (mb3_Work.unk2C == GwPlayer[i].masuId || mb3_Work.unk30 == GwPlayer[i].masuId) {
            MBModelDispSet(MBPlayerModelGet(i), FALSE);
        }
    }
    MB3_AsibaPlayerUpdate();
    HuPrcVSleep();
    MBPlayerPosFixFlagSet(FALSE);
    MBMotionSpeedSet(mb3_Work.objMdlId[5], 1);
    MBMotionSpeedSet(mb3_Work.objMdlId[6], 1);
    MBAudFXPlay(1510);
    do {
        Hu3DModelObjMtxGet(MBModelIdGet(mb3_Work.objMdlId[5]), "takispl-tkhook", matrix);
        MBMasuMtxSet(mb3_Work.unk2C, matrix);
        Hu3DModelObjMtxGet(MBModelIdGet(mb3_Work.objMdlId[6]), "takispl-tkhook", matrix);
        MBMasuMtxSet(mb3_Work.unk30, matrix);
        MB3_AsibaPlayerUpdate();
        HuPrcVSleep();
        doneF = TRUE;
        for (i = 0; i < 4; i++) {
            if (mb3_Work.player[i].active == 1) {
                doneF = FALSE;
            }
        }
    } while (doneF == FALSE);
    MBPlayerRotSet(playerNo, 0, 0, 0);
    MBMotionSpeedSet(mb3_Work.objMdlId[5], 0);
    MBMotionTimeSet(mb3_Work.objMdlId[5], 0);
    MBMotionSpeedSet(mb3_Work.objMdlId[6], 0);
    MBMotionTimeSet(mb3_Work.objMdlId[6], 0);
    for (i = 0; i < 60; i++) {
        MB3_AsibaPlayerUpdate();
        HuPrcVSleep();
    }
    WipeColorSet(0, 0, 0);
    WipeCreate(2, 0x81, 1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    Hu3DModelObjMtxGet(MBModelIdGet(mb3_Work.objMdlId[5]), "takispl-tkhook", matrix);
    MBMasuMtxSet(mb3_Work.unk2C, matrix);
    Hu3DModelObjMtxGet(MBModelIdGet(mb3_Work.objMdlId[6]), "takispl-tkhook", matrix);
    MBMasuMtxSet(mb3_Work.unk30, matrix);
    masuId = MBMasuFlagFind(0, 4, 4);
    for (i = 0; i < 4; i++) {
        MBModelDispSet(MBPlayerModelGet(i), TRUE);
        mb3_Work.player[i].state = -1;
        if (mb3_Work.player[i].active != 0) {
            GwPlayer[i].masuId = masuId;
            MBPlayerPosReset(i);
        }
    }
    MB3_AsibaPlayerUpdate();
    MBPlayerPosFixFlagSet(TRUE);
    MBPlayerPosFixCurr(masuId, TRUE);
    MBCameraSkipSet(FALSE);
    MBCameraFocusMasuSet(masuId);
    WipeCreate(1, 0x81, 30);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    for (i = 0; i < 60; i++) {
        HuPrcVSleep();
    }
}

static HuVecF mb3ev_AsibaOfsTbl[4] = {
    { 40, 0, 60.0000038f },
    { -120.0000076f, 0, 0 },
    { 120.0000076f, 0, -60.0000038f },
    { -40, 0, -120.0000076f },
};

static int mb3ev_AsibaYureTimeTbl[4] = { 0x30, 0x33, 0x36, 0x39 };

// NONMATCHING: minor register allocation difference
static void MB3_AsibaPlayerUpdate(void)
{
    HuVecF vec;
    Mtx rotMtx;
    Mtx rotMtx2;
    MASU *masuP;
    MB3_PLAYER *playerP;
    int i;
    float t;
    float g;

    playerP = &mb3_Work.player[0];
    for (i = 0; i < 4; i++, playerP++) {
        if (playerP->active == 0) {
            continue;
        }
        switch (playerP->state) {
            case 0:
                MBPlayerPosGet(i, &playerP->pos);
                MBPlayerRotGet(i, &playerP->rot);
                playerP->motId0 = MBPlayerMotionCreate(i, 0x8C003F);
                playerP->motId1 = MBPlayerMotionCreate(i, 0x8C001D);
                playerP->effId = mb3_Work.takiEffId[i];
                masuP = MBMasuGet(0, playerP->masuId);
                VECSubtract(&playerP->pos, &masuP->pos, &vec);
                vec.y = 0.1f;
                if (VECMag(&vec) < 30.000002f) {
                    playerP->side = 1;
                } else if (vec.z >= 0) {
                    playerP->side = 0;
                    if (vec.x < 0) {
                        playerP->side = 1;
                    }
                } else {
                    playerP->side = 2;
                    if (vec.x < 0) {
                        playerP->side = 3;
                    }
                }
                masuP = MBMasuGet(0, playerP->masuId);
                VECSubtract(&playerP->pos, &masuP->pos, &playerP->vel);
                playerP->timer = mb3ev_AsibaYureTimeTbl[playerP->side];
                playerP->state++;
                break;
            case 1:
                masuP = MBMasuGet(0, playerP->masuId);
                MTXMultVec(masuP->matrix, &playerP->vel, &playerP->pos);
                playerP->timer--;
                if (playerP->timer != 0) {
                    break;
                }
                VECAdd(&masuP->pos, &mb3ev_AsibaOfsTbl[playerP->side], &vec);
                vec.y = MB3_AsibaMinYGet(playerP->stageNo, &vec);
                VECSubtract(&vec, &playerP->pos, &vec);
                t = 0.6f;
                g = -1960.0f;
                vec.x /= t;
                vec.z /= t;
                vec.y = vec.y / t - 0.5f * t * g;
                VECScale(&vec, &playerP->vel, 0.016666668f);
                playerP->jumpTime = 60 * t;
                playerP->gravity = 0.016666668f * (0.016666668f * g);
                MBPlayerMotionNoShiftSet(i, playerP->motId0, 0, 8, 0);
                playerP->state++;
                // fallthrough
            case 2:
                playerP->vel.y += playerP->gravity;
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                if (70 + playerP->pos.y > MB3_AsibaMinYGet(playerP->stageNo, &playerP->pos)) {
                    break;
                }
                MBPlayerMotionNoShiftSet(i, playerP->motId1, 0, 8, HU3D_MOTATTR_LOOP | 1);
                MB3_AsibaPlayerEffCreate(playerP, 0);
                MBAudFXPlay(1501);
                playerP->state++;
                break;
            case 3:
                playerP->vel.x *= 0.5f;
                playerP->vel.z *= 0.5f;
                playerP->vel.y += -2 * playerP->gravity;
                if (playerP->vel.y < 0) {
                    playerP->vel.y *= 0.6f;
                }
                playerP->rot.x *= 0.95f;
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                if (playerP->vel.y < 0 || playerP->pos.y < MB3_AsibaMinYGet(playerP->stageNo, &playerP->pos)) {
                    break;
                }
                playerP->vel.x = 0;
                playerP->vel.y = 0;
                if (playerP->stageNo >= 6) {
                    playerP->state = 7;
                } else {
                    playerP->state++;
                }
                break;
            case 4:
                playerP->vel.z += 0.2f * (6.6666665f - playerP->vel.z);
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                playerP->pos.y = MB3_AsibaMinYGet(playerP->stageNo, &playerP->pos);
                playerP->rot.y += 3.0000002f;
                playerP->rot.x *= 0.95f;
                MB3_AsibaPlayerEffCreate(playerP, 1);
                if (playerP->pos.z < mb3ev_AsibaPosTbl[playerP->stageNo + 1].z) {
                    break;
                }
                MBPlayerMotionNoShiftSet(i, playerP->motId0, 0, 16, 0);
                playerP->state++;
                break;
            case 5:
                playerP->vel.z *= 0.95f;
                playerP->vel.y += playerP->gravity;
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                playerP->rot.y += 3.0000002f;
                playerP->rot.x -= 1;
                if (playerP->pos.y > mb3ev_AsibaPosTbl[playerP->stageNo + 2].y) {
                    break;
                }
                playerP->state++;
                break;
            case 6:
                playerP->vel.z *= 0.95f;
                playerP->vel.y += playerP->gravity;
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                playerP->rot.y += 3.0000002f;
                playerP->rot.x += 1.5000001f;
                if (70 + playerP->pos.y > MB3_AsibaMinYGet(playerP->stageNo + 3, &playerP->pos)) {
                    break;
                }
                MBPlayerMotionNoShiftSet(i, playerP->motId1, 0, 8, HU3D_MOTATTR_LOOP | 1);
                playerP->state = 2;
                playerP->stageNo += 3;
                MB3_AsibaPlayerEffCreate(playerP, 0);
                MBAudFXPlay(1501);
                break;
            case 7:
                playerP->vel.z += 0.2f * (1.6666666f - playerP->vel.z);
                VECAdd(&playerP->pos, &playerP->vel, &playerP->pos);
                playerP->pos.y = MB3_AsibaMinYGet(playerP->stageNo, &playerP->pos);
                playerP->rot.x *= 0.95f;
                playerP->active = 2;
                break;
            case -1:
                MBPlayerMotionNoShiftSet(i, 1, 0, 0, HU3D_MOTATTR_LOOP | 1);
                MBPlayerMotionKill(i, playerP->motId0);
                MBPlayerMotionKill(i, playerP->motId1);
                playerP->rot.x = playerP->rot.y = playerP->rot.z = 0;
                break;
        }
        if (playerP->state >= 0) {
            MBPlayerPosSetV(i, &playerP->pos);
        }
        MTXRotRad(rotMtx, 'Y', 0.017453292f * playerP->rot.y);
        MTXRotRad(rotMtx2, 'X', 0.017453292f * playerP->rot.x);
        MTXConcat(rotMtx2, rotMtx, rotMtx);
        Hu3DMtxRotGet(rotMtx, &vec);
        MBPlayerRotSetV(i, &vec);
    }
}

// NONMATCHING: inline fabs temp float register order differs
static float MB3_AsibaMinYGet(int no, HuVecF *pos)
{
    HuVecF diff;
    VECSubtract(&mb3ev_AsibaPosTbl[no + 1], &mb3ev_AsibaPosTbl[no], &diff);
    if (mb3_fabsf(diff.z) < 0.1f) {
        return mb3ev_AsibaPosTbl[no].y;
    } else {
        float ratio = (pos->z - mb3ev_AsibaPosTbl[no].z) / diff.z;
        float ret = diff.y * ratio + mb3ev_AsibaPosTbl[no].y;
        return ret;
    }
}

static void MB3_TakiEffHook(HU3DMODEL *modelP, MBEFFECT *effP, Mtx matrix)
{
    MBEFFECTDATA *effDataP;
    int i;

    if (effP->count == 0) {
        for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
            effDataP->scale = 0;
            effDataP->color.a = 0;
        }
        effP->count = 1;
    }
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time != 0) {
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

// NONMATCHING: inlined MinYGet float register order and stack offsets differ
static void MB3_AsibaPlayerEffCreate(MB3_PLAYER *playerP, int type)
{
    int count;
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    int i;
    float rand;
    float angle;
    float radius;

    effP = Hu3DData[playerP->effId].hookData;
    count = 2;
    if (type == 0) {
        count = 60;
    }
    for (effDataP = effP->data, i = 0; i < effP->num; i++, effDataP++) {
        if (effDataP->time == 0) {
            effDataP->time++;
            effDataP->rot.z = 360 * MBEffRandF();
            rand = MBEffRandF();
            effDataP->color.r = 190 + 60 * rand;
            effDataP->color.g = 220 + 35 * rand;
            effDataP->color.b = 205 + 43 * rand;
            switch (type) {
                case 0:
                    effDataP->vel.x = effDataP->vel.z = 0;
                    effDataP->vel.y = 6.6666665f + 1.6666666f * (4 * MBEffRandF());
                    effDataP->parManId = 36 + 0.3f * (60 * MBEffRandF());
                    angle = 360 * MBEffRandF();
                    radius = 50 + 100 * (0.3f * MBEffRandF());
                    effDataP->pos.x = playerP->pos.x + radius * HuSin(angle);
                    effDataP->pos.z = playerP->pos.z + radius * HuCos(angle);
                    effDataP->pos.y = playerP->pos.y;
                    effDataP->pos.y = MB3_AsibaMinYGet(playerP->stageNo, &effDataP->pos);
                    effDataP->pos.y -= 100 * MBEffRandF();
                    effDataP->color.a = 180 + 70 * MBEffRandF();
                    effDataP->scale = 40 + 50 * MBEffRandF();
                    break;
                case 1:
                    effDataP->vel.x = 1.6666666f * (0.3f * MBEffSRandF());
                    effDataP->vel.z = 1.6666666f * (2 * MBEffRandF());
                    effDataP->vel.y = 3.3333333f + 1.6666666f * (2 * MBEffRandF());
                    effDataP->parManId = 18;
                    angle = 180 + 45 * MBEffSRandF();
                    effDataP->pos.x = playerP->pos.x + 100 * (0.8f * HuSin(angle));
                    effDataP->pos.z = 30.000002f + (playerP->pos.z + 100 * (0.3f * HuCos(angle)));
                    effDataP->pos.y = playerP->pos.y;
                    effDataP->pos.y = MB3_AsibaMinYGet(playerP->stageNo, &effDataP->pos);
                    effDataP->color.a = 180 + 70 * MBEffRandF();
                    effDataP->scale = 20 + 40 * MBEffRandF();
                    break;
            }
            count--;
            if (count <= 0) {
                break;
            }
        }
    }
}


//@@MID_END@@
static void MB3_CoinEffInit(void)
{
    MB3_COINEFF *effP = &mb3_Work.coinEff[0];
    int i;
    memset(effP, 0, sizeof(mb3_Work.coinEff));
    for (i = 0; i < 8; i++, effP++) {
        effP->mdlId = MBModelCreate(0x80002, NULL, TRUE);
        MBModelDispSet(effP->mdlId, FALSE);
        effP->scale = 1;
    }
}

static void MB3_CoinEffClose(void)
{
    MB3_COINEFF *effP = &mb3_Work.coinEff[0];
    int i;
    for (i = 0; i < 8; i++, effP++) {
        if (effP->mdlId != 0) {
            MBModelKill(effP->mdlId);
        }
        effP->mdlId = 0;
    }
}

static void MB3_CoinEffCreate(HuVecF *pos)
{
    MB3_COINEFF *effP = &mb3_Work.coinEff[0];
    float angle;
    float speed;
    int i;
    for (i = 0; i < 8; i++, effP++) {
        if (effP->time == 0) {
            effP->time = 60;
            MBModelDispSet(effP->mdlId, TRUE);
            effP->pos = *pos;
            angle = 360 * MBEffRandF();
            speed = 2.1666665f + 1.6666666f * (1.3f * MBEffRandF());
            effP->vel.x = speed * HuSin(angle);
            effP->vel.z = speed * HuCos(angle);
            effP->vel.y = 21.666666f;
            effP->rotY = 360 * MBEffRandF();
            effP->scale = 0.2f;
            return;
        }
    }
}

static void MB3_CoinEffUpdate(void)
{
    MB3_COINEFF *effP = &mb3_Work.coinEff[0];
    int i;
    for (i = 0; i < 8; i++, effP++) {
        if (effP->time != 0) {
            VECAdd(&effP->pos, &effP->vel, &effP->pos);
            effP->vel.y += -0.5444445f;
            effP->rotY += 6.0000005f;
            effP->scale += 0.1f * (1 - effP->scale);
            MBModelPosSetV(effP->mdlId, &effP->pos);
            MBModelRotSet(effP->mdlId, 0, effP->rotY, 0);
            MBModelScaleSet(effP->mdlId, effP->scale, effP->scale, effP->scale);
            effP->time--;
            if (effP->time == 0) {
                MBModelDispSet(effP->mdlId, FALSE);
            }
        }
    }
}

static float MB3_DistRatioGet(HuVecF *a, HuVecF *b, HuVecF *dir)
{
    float ratio = VECMag(dir);
    if (ratio > 0) {
        ratio = (dir->x * (a->x - b->x) + dir->y * (a->y - b->y) + dir->z * (a->z - b->z)) / ratio;
    }
    return ratio;
}

static int MB3Ev_BitGet(u32 flag, u32 mask)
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

// NONMATCHING: integer local register order differs
static u32 MB3Ev_MasuFlagGet(int no, u32 mask)
{
    u32 bit;
    int i;
    int inBit;
    u32 ret;
    inBit = 1;
    bit = inBit;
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

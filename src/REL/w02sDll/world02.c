#ifdef TARGET_PC
#include "game/EnvelopeExec.h" /* Hu3DSettle, the paired buffers */
#endif
#include "game/board/main.h"
#include "game/board/model.h"
#include "game/board/scroll.h"
#include "game/board/opening.h"
#include "game/board/masu.h"
#include "game/board/branch.h"
#include "game/board/player.h"
#include "game/board/window.h"
#include "game/board/com.h"
#include "game/board/status.h"
#include "game/board/camera.h"
#include "game/board/pad.h"
#include "game/board/star.h"
#include "game/board/guide.h"
#include "game/board/coin.h"
#include "game/board/capsule.h"

#include "game/wipe.h"
#include "game/mg/timer.h"

#include "datanum/effect.h"
#include "datanum/capsule.h"
#include "datanum/board.h"
#include "game/board/effect.h"
#include "game/sprite.h"
#include "game/gamemes.h"
#include "game/pad.h"
#include "game/main.h"


typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

typedef struct MB2_Work_s {
    int mdlId[0x1B]; //0x00
    ANIMDATA *anim; //0x6C
    void *dataP; //0x70
    int lightId; //0x74
    float lightPos[3]; //0x78
    float lightRot[3]; //0x84
    u8 lightCol[4]; //0x90
    float lightAlpha; //0x94
    int lightEnableF; //0x98
    int unk9C; //0x9C
    int unkA0; //0xA0
    int unkA4; //0xA4
    int cloudRot[5]; //0xA8
} MB2_WORK; //0xBC

static f32 mb2ev_Rainbow1VtxTbl[30] = {
    1200.0f, 1318.0f, 4600.0f,
    1139.544f, 1360.827f, 4500.42f,
    1077.953f, 1400.103f, 4400.1f,
    1014.084f, 1431.451f, 4298.46f,
    946.996f, 1448.85f, 4195.67f,
    876.736f, 1444.483f, 4093.81f,
    805.464f, 1414.57f, 3996.99f,
    735.514f, 1365.811f, 3906.94f,
    667.239f, 1306.381f, 3822.08f,
    600.0f, 1242.0f, 3740.0f,
};

static f32 mb2ev_TaiyoRainbow1VtxTbl[60] = {
    -200.0f, 2490.238f, 2385.0f,
    -279.208f, 2511.439f, 2455.77f,
    -358.642f, 2531.498f, 2526.62f,
    -438.518f, 2549.188f, 2597.6f,
    -519.031f, 2562.946f, 2668.73f,
    -600.27f, 2570.944f, 2739.88f,
    -682.121f, 2570.855f, 2810.73f,
    -764.052f, 2559.85f, 2880.51f,
    -844.829f, 2534.805f, 2947.83f,
    -922.261f, 2492.98f, 3010.52f,
    -993.386f, 2433.291f, 3065.88f,
    -1056.136f, 2358.414f, 3112.42f,
    -1112.065f, 2274.707f, 3152.14f,
    -1162.336f, 2185.147f, 3186.35f,
    -1208.15f, 2091.725f, 3216.3f,
    -1250.569f, 1995.741f, 3243.04f,
    -1290.479f, 1898.058f, 3267.44f,
    -1328.616f, 1799.269f, 3290.18f,
    -1365.605f, 1699.803f, 3311.86f,
    -1402.0f, 1600.0f, 3333.0f,
};

static f32 mb2ev_TaiyoRainbow2VtxTbl[60] = {
    -0.0f, 2490.238f, 2385.0f,
    -0.0f, 2519.46f, 2516.85f,
    -0.0f, 2547.391f, 2648.99f,
    -0.0f, 2572.73f, 2781.65f,
    -0.0f, 2593.918f, 2915.02f,
    -0.0f, 2608.955f, 3049.22f,
    -0.0f, 2615.173f, 3184.09f,
    -0.0f, 2608.247f, 3318.89f,
    -0.0f, 2581.503f, 3451.02f,
    -0.0f, 2530.428f, 3575.49f,
    -0.0f, 2452.475f, 3685.08f,
    -0.0f, 2351.598f, 3774.38f,
    -0.0f, 2236.587f, 3844.93f,
    -0.0f, 2114.448f, 3902.34f,
    -0.0f, 1988.123f, 3949.95f,
    -0.0f, 1859.307f, 3990.43f,
    -0.0f, 1728.986f, 4025.84f,
    -0.0f, 1597.758f, 4057.75f,
    -0.0f, 1466.005f, 4087.44f,
    0.0f, 1334.0f, 4116.0f,
};

static f32 mb2ev_TaiyoRainbow3VtxTbl[60] = {
    200.0f, 2490.238f, 2385.0f,
    277.376f, 2510.953f, 2454.15f,
    354.923f, 2530.593f, 2523.42f,
    432.792f, 2548.035f, 2592.91f,
    511.1f, 2561.975f, 2662.7f,
    589.892f, 2570.772f, 2732.78f,
    669.044f, 2571.663f, 2802.96f,
    747.955f, 2561.974f, 2872.64f,
    825.298f, 2538.336f, 2940.55f,
    898.678f, 2497.609f, 3004.48f,
    964.953f, 2438.594f, 3061.61f,
    1021.661f, 2363.587f, 3109.82f,
    1070.119f, 2278.852f, 3150.46f,
    1112.203f, 2188.295f, 3185.28f,
    1149.35f, 2094.015f, 3215.63f,
    1182.792f, 1997.34f, 3242.63f,
    1213.53f, 1899.116f, 3267.19f,
    1242.374f, 1799.904f, 3290.04f,
    1270.0f, 1700.098f, 3311.8f,
    1297.0f, 1600.0f, 3333.0f,
};

static HuVecF openingRot = { -33.0f, 0.0f, 0.0f };
static HuVecF openingOfs = { 266.0f, 2095.0f, 4317.0f };
static float openingZoom = 7500.0f;
static HuVecF mapViewRot = { -78.0f, 0.0f, 0.0f };
static HuVecF mapViewPos = { 0.0f, -664.0f, 2625.0f };
static char lbl_1_data_37C[] = "s_cloud00";
static s32 mb2ev_RainbowNoTbl[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
static s32 mb2ev_RainbowDirTbl[11] = { 0, 1, -1, 1, -1, 1, -1, 1, -1, 1, -1 };
static HuVecF *mb2ev_RainbowVtxTbl[5] = {
    (HuVecF *)mb2ev_Rainbow1VtxTbl, (HuVecF *)mb2ev_Rainbow1VtxTbl, (HuVecF *)mb2ev_Rainbow1VtxTbl, (HuVecF *)mb2ev_Rainbow1VtxTbl, (HuVecF *)mb2ev_Rainbow1VtxTbl,
};
static s32 mb2ev_RainbowVtxNumTbl[5] = { 10, 10, 10, 10, 10 };
static s32 mb2ev_RainbowRevF[5] = { 0, 0, 0, 0, 1 };
typedef struct MB2TaiyoRainbowVtxTbl_s {
    f32 *vtx[3];
} MB2_TAIYO_RAINBOW_VTX_TBL; //0xC

typedef struct MB2TaiyoRainbowNumTbl_s {
    s32 num[3];
} MB2_TAIYO_RAINBOW_NUM_TBL; //0xC

static MB2_TAIYO_RAINBOW_VTX_TBL mb2ev_TaiyoRainbowVtxTbl[3] = {
    { { mb2ev_TaiyoRainbow1VtxTbl, mb2ev_TaiyoRainbow2VtxTbl, mb2ev_TaiyoRainbow3VtxTbl } },
    { { mb2ev_TaiyoRainbow1VtxTbl, mb2ev_TaiyoRainbow2VtxTbl, mb2ev_TaiyoRainbow3VtxTbl } },
    { { mb2ev_TaiyoRainbow1VtxTbl, mb2ev_TaiyoRainbow2VtxTbl, mb2ev_TaiyoRainbow3VtxTbl } },
};
static MB2_TAIYO_RAINBOW_NUM_TBL mb2ev_TaiyoRainbowVtxNumTbl[3] = {
    { { 20, 20, 20 } },
    { { 20, 20, 20 } },
    { { 20, 20, 20 } },
};
static MB2_TAIYO_RAINBOW_NUM_TBL mb2ev_TaiyoDestTbl[3] = {
    { { 0, 1, 2 } },
    { { 0, 1, 2 } },
    { { 0, 1, 2 } },
};
static HuVecF mb2ev_TaiyoCoinBasePos = { 0.0f, 2940.0f, -860.0f };
static GXColor mb2ev_CoinEffColTbl[7] = {
    { 0xFF, 0x7F, 0x7F, 0xFF }, { 0xFF, 0x7F, 0x40, 0xFF }, { 0xFF, 0xFF, 0x7F, 0xFF }, { 0x7F, 0xFF, 0x7F, 0xFF },
    { 0x7F, 0x7F, 0xFF, 0xFF }, { 0x40, 0x40, 0xFF, 0xFF }, { 0xFF, 0x7F, 0xFF, 0xFF },
};


static OMOBJ *mb2_MainObj;
static OMOBJ *mb2_CoinObj;
static OMOBJ *mb2_CoinEffObj;
static OMOBJ *mb2_SplashEffObj;
static OMOBJ *mb2_YajiObj;
static OMOBJ *mb2_RainbowObj;
static f32 mb2_CoinMaxDist[3];
static s32 mb2_TimerValue;
static s32 mb2_TimerObj;
static u32 *mb2_SaveWorkP;
static MB2_WORK mb2_Work;


typedef struct MB2Coin_s {
    int mdlId; //0x00
    int validF; //0x04
    int mode; //0x08
    float height; //0x0C
    int maxTime; //0x10
    int time; //0x14
    HuVecF pos; //0x18
    HuVecF rot; //0x24
    HuVecF scale; //0x30
    HuVecF srcPos; //0x3C
    HuVecF dstPos; //0x48
    HuVecF playerPos[4]; //0x54
} MB2_COIN; //0x84

static int MB2_CoinEffCreate(HuVecF pos, HuVecF vel, float scale, float speed, float gravity, GXColor color);

typedef struct MB2SplashEffWork_s {
    int mdlId[2]; //0x00
    int num[2]; //0x08
    ANIMDATA *animP; //0x10
} MB2_SPLASH_EFF_WORK;
static void MB2_SplashEffUpdate(OMOBJ *obj);
static void MB2_YajiUpdate(OMOBJ *obj);
static void MB2_RainbowObjUpdate(OMOBJ *obj);
static void RainbowObjDraw(HU3DMODEL *modelP, Mtx *mtx);

typedef struct MB2RainbowObj_s {
    int validF; //0x00
    int vtxNum; //0x04
    HuVecF *pos; //0x08
    HuVecF *rot; //0x0C
    HuVecF *vtx; //0x10
    HuVec2f *st; //0x14
    GXColor *col; //0x18
    GXColor color; //0x1C
    void *dl; //0x20
    u32 dlSize; //0x24
} MB2_RAINBOW_OBJ; //0x28

typedef struct MB2RainbowObjWork_s {
    int mdlId; //0x00
    ANIMDATA *animP; //0x04
    MB2_RAINBOW_OBJ *rainbow; //0x08
} MB2_RAINBOW_OBJ_WORK;
static void MB2Ev_Thunder(int playerNo);

typedef struct MB2HsfObjHead_s {
    char *name; //0x00
    u32 type; //0x04
    void *constData; //0x08
    u32 flags; //0x0C
    HSFOBJECT *parent; //0x10
    u32 childNum; //0x14
    HSFOBJECT **child; //0x18
    HSFTRANSFORM base; //0x1C
    HSFTRANSFORM curr; //0x40
} MB2_HSFOBJ_HEAD; //0x64

#define MB2_PARTICLE_ATTR_NONE 0
#define MB2_PARTICLE_ATTR_COUNTER_RESET (1 << 0)
#define MB2_PARTICLE_ATTR_COUNTER_UPDATE (1 << 1)

#define MB2_PARTICLE_DISPATTR_NONE 0
#define MB2_PARTICLE_DISPATTR_ZBUF_OFF (1 << 0)
#define MB2_PARTICLE_DISPATTR_NOANIM (1 << 1)
#define MB2_PARTICLE_DISPATTR_CAMERA_ROT (1 << 2)
#define MB2_PARTICLE_DISPATTR_ROT3D (1 << 3)
#define MB2_PARTICLE_DISPATTR_ALL 15

typedef struct MB2Particle_s MB2_PARTICLE;
typedef void (*MB2_PARTICLE_HOOK)(HU3DMODEL *modelP, MB2_PARTICLE *particleP, Mtx *matrix);

typedef struct MB2ParticleData_s {
    s16 time; //0x00
    s16 work; //0x02
    s16 mode; //0x04
    s16 cameraBit; //0x06
    HuVecF vel; //0x08
    float baseScale; //0x14
    float scaleFactor; //0x18
    float speed; //0x1C
    float unk20; //0x20
    float gravity; //0x24
    float unk28; //0x28
    float animTime; //0x2C
    float animSpeed; //0x30
    float scale; //0x34
    HuVecF rot; //0x38
    HuVecF pos; //0x44
    GXColor color; //0x50
    int animNo; //0x54
} MB2_PARTICLE_DATA;

struct MB2Particle_s {
    s16 mode; //0x00
    s16 time; //0x02
    HuVecF vel; //0x04
    s16 work[8]; //0x10
    u8 blendMode; //0x20
    u8 attr; //0x21
    u8 dispAttr; //0x22
    u8 unk23;
    HU3DMODELID modelId; //0x24
    s16 num; //0x26
    u32 count; //0x28
    u32 prevCounter; //0x2C
    u32 prevCount; //0x30
    u32 dlSize; //0x34
    ANIMDATA *anim; //0x38
    MB2_PARTICLE_DATA *data; //0x3C
    HuVecF *vertex; //0x40
    HuVec2f *st; //0x44
    void *dl; //0x48
    MB2_PARTICLE_HOOK hook; //0x4C
    HU3DMODEL *hookMdlP; //0x50
#ifdef TARGET_PC
    void *pair; /* MP5_PART_DOUBLE: second vertex and st buffers, two colour arrays */
#endif
};

HU3DMODELID MB2_ParticleCreate(ANIMDATA *animP, s16 num);

void MB2_ExplodeEffUpdate(OMOBJ *obj);

typedef struct MB2TaiyoSeg_s {
    float len; //0x00
    float lenSum; //0x04
    HuVecF startPos; //0x08
    HuVecF endPos; //0x14
    HuVecF rot; //0x20
    HuVecF prevRot; //0x2C
} MB2_TAIYO_SEG; //0x38

typedef struct MB2CoinEffWork_s {
    int mdlId;
    int num;
    ANIMDATA *animP;
} MB2_COIN_EFF_WORK;




extern void ObjectSetup(void);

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

static void MB2_Create(void);
static void MB2_Kill(void);
static void MB2_MainObjUpdate(OMOBJ *obj);
static void MB2_LightSet(void);
static void MB2_LightReset(void);
static BOOL MB2Ev_MasuHatena(int playerNo);
static void MB2_Stub(void);
static BOOL MB2Ev_MasuWalkPre(int playerNo);
static BOOL MB2Ev_MasuWalkPost(int playerNo);
static BOOL MB2_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, BOOL endF);
static int MB2Ev_Rainbow(int no, int playerNo);
static void MB2Ev_HatenaTaiyo(int playerNo);
static int MB2_RainbowMasuNoEndGet(int id);
static void MB2_CoinDispUpdate(int playerNo, int coinNum, int maxNum);
static float MB2_AngleDiff(float a, float b);
static float MB2_AngleLerp(float a, float b, float step);
static float fn_1_42FC(float t, float a, float b);
static int MB2_MasuLinkGet(s16 id, s16 *linkTbl, BOOL linkF, BOOL tblF);
static HSFOBJECT *MB2_ModelObjPtrGet(HU3DMODEL *modelP, char *name);
static HSFOBJECT *objCall(HU3DMODEL *modelP, char *name, HSFOBJECT *obj);
static float MB2_BezierCalc(float t, float a, float b, float c);
static void MB2_BezierCalcV(float t, float *a, float *b, float *c, float *out);
static void MB2_HermiteCalc(float t, float *p0Coef, float *p1Coef, float *m0Coef, float *m1Coef);
static float fn_1_5260(float t, float p0, float p1, float p2, float p3, float d);
static void MB2_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out);
static void MB2_CoinInit(void);
static void MB2_CoinExec(OMOBJ *obj);
static void MB2_CoinClose(void);
static int MB2_CoinNumGet(void);
static int MB2_CoinCreate(HuVecF *src, HuVecF *dst, float height, int maxTime);
static void MB2_CoinEffInit(void);
static void MB2_CoinEffUpdate(OMOBJ *obj);
static void MB2_CoinEffClose(void);
static int MB2_CoinEffNumGet(void);
static void MB2_CoinEffBlendModeSet(int blendMode);
static int MB2_CoinEffCreate(HuVecF pos, HuVecF vel, float scale, float speed, float gravity, GXColor color);
static int MB2_CoinEffCreateRand(HuVecF *pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir);
static int MB2_CoinEffCreateColRand(HuVecF *pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir);
static void MB2_SplashEffInit(void);
static void MB2_SplashEffUpdate(OMOBJ *obj);
static void MB2_SplashEffClose(void);
static int MB2_SplashEffNumGet(void);
static void MB2_SplashEffCreate(float scale, HuVecF *pos, HuVecF *vel, float rot, float accel, GXColor *color, int time, int layer);
static void MB2_SplashEffCreateRandX(Vec *pos, GXColor *col, float rate, int layer);
#ifndef TARGET_PC
static
#endif
HU3DMODELID MB2_ParticleCreate(ANIMDATA *animP, s16 num); // TARGET_PC: line 307 declares it non-static
static HU3DMODELID MB2_ParticleCopy(HU3DMODELID oldMdlId);
static void ParticleDraw(HU3DMODEL *modelP, Mtx *mtx);
static void MB2_YajiInit(HuVecF *pos);
static void MB2_YajiUpdate(OMOBJ *obj);
static void MB2_YajiClose(void);
static void MB2_YajiHiliteSet(int no);
static void MB2_YajiDispSet(BOOL dispF);
static void MB2_RainbowObjInit(void);
static void MB2_RainbowObjUpdate(OMOBJ *obj);
static void MB2_RainbowObjClose(void);
static int MB2_RainbowObjCreate(HuVecF *pathTbl, int num, int revF);
static void MB2_RainbowObjAlphaSet(int no, u8 alpha);
static int MB2_RainbowObjVtxTopGet(int no, HuVecF **vtxPP);
static void RainbowObjDraw(HU3DMODEL *modelP, Mtx *mtx);

void ObjectSetup(void)
{
    GWPartyFSet(FALSE);
    MBObjectSetup(MBNO_WORLD_2, MB2_Create, MB2_Kill);
}

static void MB2_Create(void)
{
    int boardNo = GwSystem.boardNo;
    int boardNo2 = boardNo;
    int mdlId;
    HuAudSndGrpSetSet(0xF);
    MBMasuCreate(0xCE0000);
    MBScrollInit(0xCE0015, 18000.0f, -500.0f);
    mb2_Work.mdlId[2] = mdlId = MBModelCreate(0xCE0007, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[5] = mdlId = MBModelCreate(0xCE000E, NULL, FALSE);
    mb2_Work.mdlId[6] = mdlId = MBModelCreate(0xCE0006, NULL, FALSE);
    mb2_Work.mdlId[11] = mdlId = MBModelCreate(0xCE0014, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[7] = mdlId = MBModelCreate(0xCE000F, NULL, FALSE);
    mb2_Work.mdlId[8] = mdlId = MBModelCreate(0xCE0010, NULL, FALSE);
    mb2_Work.mdlId[9] = mdlId = MBModelCreate(0xCE0011, NULL, FALSE);
    mb2_Work.mdlId[10] = mdlId = MBModelCreate(0xCE0012, NULL, FALSE);
    MBModelDispSet(mb2_Work.mdlId[7], FALSE);
    MBModelDispSet(mb2_Work.mdlId[8], FALSE);
    MBModelDispSet(mb2_Work.mdlId[10], FALSE);
    mb2_Work.mdlId[22] = mdlId = MBModelCreate(0xCE0008, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mb2_Work.mdlId[23] = mdlId = MBModelCreate(0xCE0009, NULL, FALSE);
    mb2_Work.mdlId[26] = mdlId = MBModelCreate(0xCE0013, NULL, FALSE);
    mdlId = MBCapsuleColCreate(0xCE0016);
    mb2_Work.anim = HuSprAnimRead(HuDataReadNum(0xCE0017, 0x10000000));
    mb2_Work.dataP = NULL;
    mb2_Work.lightId = -1;
    mb2_Work.lightAlpha = 1.0f;
    mb2_Work.lightEnableF = TRUE;
    mb2_Work.unk9C = TRUE;
    mb2_Work.unkA0 = TRUE;
    mb2_Work.unkA4 = 0;
    mb2_Work.cloudRot[0] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[1] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[2] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[3] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[4] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_SaveWorkP = MBSaveWorkPGet();
    if (!_CheckFlag(0x10001)) {
        *mb2_SaveWorkP = (frand() & 0x7FFF) % 3;
    }
    if ((s32)*mb2_SaveWorkP == 0) {
        *mb2_SaveWorkP = (frand() & 0x7FFF) % 3;
    }
    if ((s32)*mb2_SaveWorkP < 1) {
        *mb2_SaveWorkP = 1;
    } else if ((s32)*mb2_SaveWorkP > 3) {
        *mb2_SaveWorkP = 3;
    }
    MB2_SplashEffInit();
    HuDataDirClose(0xCE0000);
    MBBranchFlagSet(0x40);
    MBLightHookSet(MB2_LightSet, MB2_LightReset);
    MBMasuWalkPreHookSet(MB2Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB2Ev_MasuWalkPost);
    MBMasuHatenaHookSet(MB2Ev_MasuHatena);
    MBMasuPathCheckHookSet(MB2_MasuPathCheck);
    HuDataDirRead(0xB0000);
    mb2_MainObj = omAddObjEx(mbObjMan, -0x8000, 0, 0, -1, MB2_MainObjUpdate);
    MBOpeningViewSet(&openingRot, &openingOfs, openingZoom);
    MBMapViewCameraSet(&mapViewRot, &mapViewPos, 12202.0f);
}

static void MB2_Kill(void)
{
    mb2_MainObj = NULL;
    if (mb2_Work.anim) {
        HuSprAnimKill(mb2_Work.anim);
    }
    mb2_Work.anim = NULL;
    if (mb2_Work.dataP) {
        HuMemDirectFree(mb2_Work.dataP);
    }
    mb2_Work.dataP = NULL;
    MB2_CoinClose();
    MB2_CoinEffClose();
    MB2_YajiClose();
    MB2_RainbowObjClose();
    MB2_SplashEffClose();
}

static void MB2_MainObjUpdate(OMOBJ *obj)
{
    MBCAMERA *camera;
    float scaleX, scaleY, scaleZ;
    HSFOBJECT *cloudObj;
    HU3DMODEL *modelP;
    int i;
    int mdlId;
    if (MBKillCheck() || mb2_MainObj == NULL) {
        omDelObjEx(mbObjMan, mb2_MainObj);
        mb2_MainObj = NULL;
        return;
    }
    camera = MBCameraGet();
    for (i = 0; i < 4; i++) {
        mb2_Work.cloudRot[i] += ((frand() & 0x7FFF) % 3) + 1;
        scaleX = 1.0 + (0.01f * sin(M_PI * mb2_Work.cloudRot[i] / 180.0));
        scaleY = 1.0 + (0.0025f * sin(M_PI * mb2_Work.cloudRot[i] / 180.0));
        scaleZ = 1.0 + (0.01f * sin(M_PI * mb2_Work.cloudRot[i] / 180.0));
        MBModelScaleSet((&mb2_Work.mdlId[7])[i], scaleX, scaleY, scaleZ);
    }
    mb2_Work.cloudRot[4] += ((frand() & 0x7FFF) % 3) + 1;
    scaleX = 1.0 + (0.01f * sin(M_PI * mb2_Work.cloudRot[4] / 180.0));
    scaleY = 1.0 + (0.0025f * sin(M_PI * mb2_Work.cloudRot[4] / 180.0));
    scaleZ = 1.0 + (0.01f * sin(M_PI * mb2_Work.cloudRot[4] / 180.0));
    mdlId = MBModelIdGet(mb2_Work.mdlId[26]);
    modelP = &Hu3DData[mdlId];
    cloudObj = MB2_ModelObjPtrGet(modelP, lbl_1_data_37C);
    if (cloudObj) {
        cloudObj->mesh.base.scale.x = scaleX;
        cloudObj->mesh.base.scale.y = scaleY;
        cloudObj->mesh.base.scale.z = scaleZ;
    }
    if (mb2_Work.lightId != -1) {
        if (mb2_Work.lightEnableF) {
            if (mb2_Work.lightAlpha < 1.0f) {
                if ((mb2_Work.lightAlpha += 0.03f) > 1.0f) {
                    mb2_Work.lightAlpha = 1.0f;
                }
            }
        } else if (mb2_Work.lightAlpha > 0.0f) {
            if ((mb2_Work.lightAlpha -= 0.03f) < 0.0f) {
                mb2_Work.lightAlpha = 0.0f;
            }
        }
        mb2_Work.lightCol[0] = mb2_Work.lightCol[1] = mb2_Work.lightCol[2] = mb2_Work.lightCol[3] = 255.0f * mb2_Work.lightAlpha;
        Hu3DGLightColorSet(mb2_Work.lightId, mb2_Work.lightCol[0], mb2_Work.lightCol[1], mb2_Work.lightCol[2], mb2_Work.lightCol[3]);
    }
}

static void MB2_LightSet(void)
{
    Hu3DShadowCreate(45, 1000, 250000);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DBGColorSet(255, 255, 255);
    mb2_Work.lightPos[0] = -3700;
    mb2_Work.lightPos[1] = 18100;
    mb2_Work.lightPos[2] = 21300;
    mb2_Work.lightRot[0] = 3700;
    mb2_Work.lightRot[1] = -18100;
    mb2_Work.lightRot[2] = -21300;
    mb2_Work.lightCol[0] = 255;
    mb2_Work.lightCol[1] = 255;
    mb2_Work.lightCol[2] = 255;
    mb2_Work.lightId = Hu3DGLightCreate(mb2_Work.lightPos[0], mb2_Work.lightPos[1], mb2_Work.lightPos[2],
        mb2_Work.lightRot[0], mb2_Work.lightRot[1], mb2_Work.lightRot[2],
        mb2_Work.lightCol[0], mb2_Work.lightCol[1], mb2_Work.lightCol[2]);
    Hu3DGLightInfinitytSet(mb2_Work.lightId);
}

static void MB2_LightReset(void)
{
}

static BOOL MB2Ev_MasuHatena(int playerNo)
{
    s16 masuId;
    MASU *masuP;
    u32 flag;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    flag = masuP->flag & 0xFFFF;
    if (flag & 1) {
        MB2Ev_HatenaTaiyo(playerNo);
    }
}

static void MB2_Stub(void)
{
}

static BOOL MB2Ev_MasuWalkPre(int playerNo)
{
}

static BOOL MB2Ev_MasuWalkPost(int playerNo)
{
    s16 masuId;
    MASU *masuP;
    u32 flag;
    int rainbowNo;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    flag = masuP->flag & 0xFFFF;
    if (flag & 2) {
        rainbowNo = 9;
        MB2Ev_Rainbow(rainbowNo, playerNo);
    }
    return 0;
}

static BOOL MB2_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, BOOL endF)
{
    return -1;
}

// NONMATCHING: only scratch-register choices differ (r0 vs r3 for int-to-float conversions and table address math); logic is identical (96.4%)
static int MB2Ev_Rainbow(int no, int playerNo)
{
    HuVecF playerPos;
    HuVecF targetPos;
    HuVecF dir;
    HuVecF rot;
    HuVecF effPos;
    HuVecF effPos2;
    int idx;
    HuVecF *effPosP;
    MASU *masuP;
    int moveNum;
    HuVecF *effPosP2;
    HuVecF *vtxTbl;
    float dist;
    float t;
    float angle;
    float totalDist;
    float rotY;
    int next;
    int i;
    int j;
    int rainbowNo;
    int rainbowId;
    int choice;
    int num;
    int endId;
    s16 startId;
    int doneF = 0;
    if (no <= 0 || no > 10) {
        return 0;
    }
    if (no == 10) {
        return 0;
    }
    startId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, startId);
    rainbowNo = mb2ev_RainbowNoTbl[no];
    endId = MB2_RainbowMasuNoEndGet(startId);
    if (endId == -1) {
        return 0;
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MB2_RainbowObjInit();
    rainbowId = MB2_RainbowObjCreate(mb2ev_RainbowVtxTbl[rainbowNo], mb2ev_RainbowVtxNumTbl[rainbowNo], mb2ev_RainbowRevF[rainbowNo]);
    MB2_RainbowObjAlphaSet(rainbowId, 0);
    MB2_CoinEffInit();
    MBWalkNumDispSet(playerNo, FALSE);
    MBCameraFocusPlayerSet(playerNo);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    while (1) {
        if (no == 9) {
            choice = 0;
        } else {
            MBWinCreateChoice(1, 0x2E0000, 0, 0);
            MBTopWinAttrSet(0x10);
            if (MBPlayerCoinGet(playerNo) < 10) {
                MBTopWinChoiceDisable(0);
            }
            if (GwPlayer[playerNo].comF) {
                MBComChoiceSetUp();
            }
            MBTopWinWait();
            choice = MBWinLastChoiceGet();
            MBTopWinKill();
            switch (choice) {
                case 0:
                    break;
                case 1:
                    break;
                case 2:
                    MBScrollExec(playerNo);
                    MBStatusDispSetAll(TRUE);
                    break;
            }
            if (choice == 2) {
                continue;
            }
        }
        break;
    }
    if (choice == 0) {
        if (no != 9) {
            MBCoinAddExec(playerNo, -10);
        }
        HuAudFXPlay(0x5C8);
        for (i = 0; i < 30.0f; i++) {
            t = i / 30.0f;
            MB2_RainbowObjAlphaSet(rainbowId, 255 * t);
            HuPrcVSleep();
        }
        MB2_RainbowObjAlphaSet(rainbowId, 255);
        MBPlayerPosFixEvent(playerNo, endId, FALSE);
        vtxTbl = mb2ev_RainbowVtxTbl[rainbowNo];
        for (i = 1, totalDist = 0; i < mb2ev_RainbowVtxNumTbl[rainbowNo]; i++) {
            PSVECSubtract(&vtxTbl[i - 1], &vtxTbl[i], &dir);
            dist = PSVECMag(&dir);
            totalDist += dist;
        }
        moveNum = totalDist / 20;
        MBPlayerMotionNoShiftSet(playerNo, 3, 0, 8, HU3D_MOTATTR_LOOP);
        if (mb2ev_RainbowDirTbl[no] > 0) {
            MBPlayerPosGet(playerNo, &playerPos);
            targetPos = vtxTbl[0];
            PSVECSubtract(&targetPos, &playerPos, &dir);
            dist = PSVECMag(&dir);
            num = dist / 20;
            for (i = 0; i < num; i++) {
                t = (float)i / (float)num;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                PSVECScale(&dir, &dir, t);
                PSVECAdd(&playerPos, &dir, &dir);
                MBPlayerPosSetV(playerNo, &dir);
                PSVECSubtract(&targetPos, &playerPos, &dir);
                MBPlayerRotGet(playerNo, &rot);
                rot.y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                MBPlayerRotSetV(playerNo, &rot);
                HuPrcVSleep();
            }
            MBPlayerPosSetV(playerNo, &targetPos);
            for (i = 0; i < mb2ev_RainbowVtxNumTbl[rainbowNo] - 1; i++) {
                idx = i;
                next = i + 1;
                MBPlayerPosGet(playerNo, &playerPos);
                targetPos = vtxTbl[next];
                PSVECSubtract(&targetPos, &playerPos, &dir);
                dist = PSVECMag(&dir);
            num = dist / 20;
                MBPlayerRotGet(playerNo, &rot);
                rotY = rot.y;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                for (j = 0; j < num; j++) {
                    t = (float)j / (float)num;
                    PSVECSubtract(&targetPos, &playerPos, &dir);
                    PSVECScale(&dir, &dir, t);
                    PSVECAdd(&playerPos, &dir, &dir);
                    MBPlayerPosSetV(playerNo, &dir);
                    rot.y = fn_1_42FC(t, rotY, angle);
                    MBPlayerRotSet(playerNo, 0, rot.y, 0);
                    MBPlayerPosGet(playerNo, &dir);
                    effPos = dir;
                    effPosP = &effPos;
                    MB2_CoinEffCreateColRand(effPosP, 100 * (0.2f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 100, 0, 2);
                    HuPrcVSleep();
                }
                MBPlayerPosSetV(playerNo, &targetPos);
                MBPlayerRotSet(playerNo, 0, angle, 0);
            }
        } else {
            MBPlayerPosGet(playerNo, &playerPos);
            targetPos = vtxTbl[mb2ev_RainbowVtxNumTbl[rainbowNo] - 1];
            PSVECSubtract(&targetPos, &playerPos, &dir);
            dist = PSVECMag(&dir);
            num = dist / 20;
            for (i = 0; i < num; i++) {
                t = (float)i / (float)num;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                PSVECScale(&dir, &dir, t);
                PSVECAdd(&playerPos, &dir, &dir);
                MBPlayerPosSetV(playerNo, &dir);
                PSVECSubtract(&targetPos, &playerPos, &dir);
                MBPlayerRotGet(playerNo, &rot);
                rot.y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                MBPlayerRotSetV(playerNo, &rot);
                HuPrcVSleep();
            }
            MBPlayerPosSetV(playerNo, &targetPos);
            for (i = mb2ev_RainbowVtxNumTbl[rainbowNo] - 1; i > 0; i--) {
                idx = i;
                next = i - 1;
                MBPlayerPosGet(playerNo, &playerPos);
                targetPos = vtxTbl[next];
                PSVECSubtract(&targetPos, &playerPos, &dir);
                dist = PSVECMag(&dir);
            num = dist / 20;
                MBPlayerRotGet(playerNo, &rot);
                rotY = rot.y;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
                for (j = 0; j < num; j++) {
                    t = (float)j / (float)num;
                    PSVECSubtract(&targetPos, &playerPos, &dir);
                    PSVECScale(&dir, &dir, t);
                    PSVECAdd(&playerPos, &dir, &dir);
                    MBPlayerPosSetV(playerNo, &dir);
                    rot.y = fn_1_42FC(t, rotY, angle);
                    MBPlayerRotSet(playerNo, 0, rot.y, 0);
                    MBPlayerPosGet(playerNo, &dir);
                    effPos2 = dir;
                    effPosP2 = &effPos2;
                    MB2_CoinEffCreateColRand(effPosP2, 100 * (0.2f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 100, 0, 2);
                    HuPrcVSleep();
                }
                MBPlayerPosSetV(playerNo, &targetPos);
                MBPlayerRotSet(playerNo, 0, angle, 0);
            }
        }
        MBPlayerPosGet(playerNo, &playerPos);
        MBMasuPosGet(MASU_LAYER_DEFAULT, endId, &targetPos);
        PSVECSubtract(&targetPos, &playerPos, &dir);
        dist = PSVECMag(&dir);
            num = dist / 20;
        for (i = 0; i < num; i++) {
            t = (float)i / (float)num;
            PSVECSubtract(&targetPos, &playerPos, &dir);
            PSVECScale(&dir, &dir, t);
            PSVECAdd(&playerPos, &dir, &dir);
            MBPlayerPosSetV(playerNo, &dir);
            PSVECSubtract(&targetPos, &playerPos, &dir);
            MBPlayerRotGet(playerNo, &rot);
            rot.y = 180.0 * (atan2(dir.x, dir.z) / M_PI);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBPlayerPosSetV(playerNo, &targetPos);
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
        GwPlayer[playerNo].masuId = endId;
        for (i = 0; i < 60.0f; i++) {
            t = i / 60.0f;
            MB2_RainbowObjAlphaSet(rainbowId, 255 * (1 - t));
            HuPrcVSleep();
        }
        MB2_RainbowObjAlphaSet(rainbowId, 0);
        doneF = 1;
    }
    MB2_RainbowObjClose();
    MB2_CoinEffClose();
    MBWalkNumDispSet(playerNo, TRUE);
    return doneF;
}

// NONMATCHING: the compiler-spilled effect position pointers sit one stack slot lower than the sqrtf inline temp in the original; everything else matches (99.1%)
static void MB2Ev_HatenaTaiyo(int playerNo)
{
    MASU *masuP2;
    HuVecF playerPos;
    HuVecF rot;
    HuVecF targetPos;
    HuVecF pos;
    HuVecF segRot;
    int rainbowId[3];
    int endMasu[3];
    HuVecF coinPos;
    HuVecF effPos2;
    HuVecF effPos3;
    HuVecF effPos4;
    int masuFlag;
    HuVecF *vtxP;
    int unused28;
    int btn;
    int coinNum;
    float posDist;
    float frames;
    HuVecF *effPosP1;
    HuVecF *effPosP2;
    HuVecF *effPosP3;
    HuVecF *effPosP4;
    s16 helpWinId;
    float t;
    float len;
    float lenTotal;
    float speed;
    MB2_TAIYO_SEG *segP;
    MASU *masuP;
    int i;
    int set;
    int sel;
    int vtxNum;
    int endId;
    int seNo;
    int motNo;
    s16 masuId;
    int stkX;
    int stkY;
    int prevSel;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    masuFlag = (u16)masuP->flag;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MB2_CoinInit();
    mb2_CoinMaxDist[0] = 100;
    mb2_CoinMaxDist[1] = 200;
    mb2_CoinMaxDist[2] = -1;
    MB2_CoinEffInit();
    set = (frand() & 0x7FFF) % 3;
    coinNum = MBPlayerCoinGet(playerNo);
    motNo = MBPlayerMotionCreate(playerNo, 0x8C0008);
    for (i = 1; i < MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP2 = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if (masuP2->flag & 0x10) {
            break;
        }
    }
    if (i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[0] = masuId;
    } else {
        endMasu[0] = i;
    }
    for (i = 1; i < MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP2 = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if (masuP2->flag & 8) {
            break;
        }
    }
    if (i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[1] = masuId;
    } else {
        endMasu[1] = i;
    }
    for (i = 1; i < MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP2 = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if (masuP2->flag & 0x20) {
            break;
        }
    }
    if (i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[2] = masuId;
    } else {
        endMasu[2] = i;
    }
    MBPlayerPosGet(playerNo, &playerPos);
    targetPos.x = playerPos.x;
    targetPos.y = 150 + playerPos.y;
    targetPos.z = playerPos.z - 300;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, NULL, 3000, -1, 10);
    MBCameraMotionWait();
    MBPlayerRotateStart(playerNo, 180, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for (i = 0; i < 27.0f; i++) {
        t = i / 24.0f;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 200 * HuSin(180 * t);
        MBPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    MB2_YajiInit(&targetPos);
    seNo = HuAudFXPlay(0x5D8);
    MBMotionSpeedSet(mb2_Work.mdlId[22], 0.25f);
    MBMotionTimeSet(mb2_Work.mdlId[22], 0);
    while (MBMotionTimeGet(mb2_Work.mdlId[22]) <= 15.0f) {
        HuPrcVSleep();
    }
    if (seNo != -1) {
        HuAudFXStop(seNo);
        seNo = -1;
    }
    HuAudFXPlay(0x5D7);
    while (MBMotionTimeGet(mb2_Work.mdlId[22]) <= 25.0f) {
        HuPrcVSleep();
    }
    WipeColorSet(255, 255, 255);
    WipeCreate(2, 0, 30);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    while (!MBMotionEndCheck(mb2_Work.mdlId[22])) {
        HuPrcVSleep();
    }
    MB2_RainbowObjInit();
    rainbowId[0] = MB2_RainbowObjCreate((HuVecF *)mb2ev_TaiyoRainbowVtxTbl[set].vtx[0], mb2ev_TaiyoRainbowVtxNumTbl[set].num[0], 0);
    rainbowId[1] = MB2_RainbowObjCreate((HuVecF *)mb2ev_TaiyoRainbowVtxTbl[set].vtx[1], mb2ev_TaiyoRainbowVtxNumTbl[set].num[1], 0);
    rainbowId[2] = MB2_RainbowObjCreate((HuVecF *)mb2ev_TaiyoRainbowVtxTbl[set].vtx[2], mb2ev_TaiyoRainbowVtxNumTbl[set].num[2], 0);
    for (i = 0; i < 16; i++) {
        pos = mb2ev_TaiyoCoinBasePos;
        pos.y += 100;
        coinPos = pos;
        effPosP1 = &coinPos;
        MB2_CoinEffCreateColRand(effPosP1, 100 * (0.2f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 100, 0, 2);
    }
    MBMasuPlayerLightSet(playerNo, FALSE);
    HuAudFXPlay(0x5C8);
    WipeColorSet(255, 255, 255);
    WipeCreate(1, 0, 90);
    do {
        if ((frand() & 1) == 0) {
            effPos2 = mb2ev_TaiyoCoinBasePos;
            effPosP2 = &effPos2;
            MB2_CoinEffCreateColRand(effPosP2, 100 * (0.2f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 50, 0, 2);
        }
        for (i = 0; i < 6; i++) {
            if (MB2_RainbowObjVtxTopGet(rainbowId[(frand() & 0x7FFF) % 3], &vtxP) != 0) {
                effPos3 = vtxP[(frand() & 0x7FFF) % 18];
                effPosP3 = &effPos3;
                MB2_CoinEffCreateColRand(effPosP3, 100 * (0.1f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 50, 0, 2);
            }
        }
        HuPrcVSleep();
    } while (WipeCheckEnd());
    MBPlayerRotateStart(playerNo, 0, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 9, 0, 8, HU3D_MOTATTR_NONE);
    while (MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1) {
        HuPrcVSleep();
    }
    while (!MBMotionEndCheck(MBPlayerModelGet(playerNo))) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    MBWinCreate(2, 0x2E000C, -1);
    MBTopWinWait();
    MBTopWinKill();
    helpWinId = MBWinCreateHelp(0x2E000D);
    MBWinPosSet(helpWinId, 201, 288);
    MB2_YajiDispSet(TRUE);
    sel = 1;
    prevSel = sel;
    if (!GwPlayer[playerNo].comF) {
        do {
            HuPrcVSleep();
            stkX = MBPadStkXGet(GwPlayer[playerNo].padNo);
            stkY = MBPadStkYGet(GwPlayer[playerNo].padNo);
            btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
            if (fabs(stkX) > 8 || fabs(stkY) > 8) {
                t = 180 * (atan2(stkX, -stkY) / M_PI);
                if (fabs(t) < 45) {
                    sel = 1;
                } else if (t >= 45) {
                    sel = 2;
                } else if (t <= -45) {
                    sel = 0;
                }
                if (sel != prevSel) {
                    MB2_YajiHiliteSet(sel);
                }
                prevSel = sel;
            }
        } while (!(btn & PAD_BUTTON_A));
    } else {
        HuPrcSleep(60 * (0.007874016f * (frand() & 0x7F)));
        sel = (frand() & 0x7FFF) % 3;
        MB2_YajiHiliteSet(sel);
        HuPrcSleep(60 * (0.007874016f * (frand() & 0x7F)));
    }
    MB2_YajiDispSet(FALSE);
    MBTopWinKill();
    vtxNum = MB2_RainbowObjVtxTopGet(rainbowId[sel], &vtxP);
    endId = endMasu[mb2ev_TaiyoDestTbl[set].num[sel]];
    MBPlayerPosFixEvent(playerNo, endId, TRUE);
    segP = mb2_Work.dataP = HuMemDirectMallocNum(HEAP_HEAP, vtxNum * sizeof(MB2_TAIYO_SEG), HU_MEMNUM_OVL);
    memset(segP, 0, vtxNum * sizeof(MB2_TAIYO_SEG));
    for (i = 0, lenTotal = 0; i < vtxNum - 1; i++, segP++) {
        PSVECSubtract(&vtxP[i + 1], &vtxP[i], &pos);
        segP->len = PSVECMag(&pos);
        segP->lenSum = lenTotal;
        segP->startPos = vtxP[i];
        segP->endPos = vtxP[i + 1];
        posDist = sqrtf(pos.x * pos.x + pos.z * pos.z);
        segP->rot.x = -(180.0 * (atan2(pos.y, posDist) / M_PI));
        segP->rot.y = 180.0 * (atan2(pos.x, pos.z) / M_PI);
        segP->rot.z = 0;
        if (i == 0) {
            segP->prevRot = segP->rot;
        } else {
            segP->prevRot = segRot;
        }
        segRot = segP->rot;
        lenTotal += segP->len;
    }
    MBPlayerMotionNoShiftSet(playerNo, motNo, 0, 8, HU3D_MOTATTR_NONE);
    MBPlayerPosGet(playerNo, &playerPos);
    targetPos = vtxP[0];
    PSVECSubtract(&targetPos, &playerPos, &pos);
    posDist = PSVECMag(&pos);
    frames = 27;
    for (i = 0; i < frames; i++) {
        t = i / frames;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 2 * (100 * HuSin(180 * t));
        MBPlayerPosSetV(playerNo, &pos);
        PSVECSubtract(&targetPos, &playerPos, &pos);
        MBPlayerRotGet(playerNo, &rot);
        rot.y = 180.0 * (atan2(pos.x, pos.z) / M_PI);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    MBPlayerPosSetV(playerNo, &targetPos);
    seNo = HuAudFXPlay(0x5D9);
    len = 0;
    speed = 10;
    unused28 = 0;
    do {
        if (speed < 30.000002f) {
            speed += 0.1f;
        }
        len += speed;
        segP = mb2_Work.dataP;
        for (i = 0; i < vtxNum - 1; i++, segP++) {
            if (len < segP->len + segP->lenSum) {
                break;
            }
        }
        if (i < vtxNum - 1) {
            t = (len - segP->lenSum) / segP->len;
            PSVECSubtract(&segP->endPos, &segP->startPos, &pos);
            PSVECScale(&pos, &pos, t);
            PSVECAdd(&segP->startPos, &pos, &pos);
            MBPlayerRotGet(playerNo, &rot);
            rot.x = fn_1_42FC(t, segP->prevRot.x, segP->rot.x);
            rot.y = fn_1_42FC(t, segP->prevRot.y, segP->rot.y);
            rot.z = 0;
            MBPlayerPosSetV(playerNo, &pos);
            MBPlayerRotSetV(playerNo, &rot);
            effPos4 = pos;
            effPosP4 = &effPos4;
            MB2_CoinEffCreateColRand(effPosP4, 100 * (0.2f + (0.1f * (0.007874016f * (frand() & 0x7F)))), 0.016666668f * (0.5f + (0.3f * (0.007874016f * (frand() & 0x7F)))), 150, 100, 0, 2);
            HuPrcVSleep();
        } else {
            break;
        }
    } while (len < lenTotal);
    MBPlayerRotSet(playerNo, 0, 0, 0);
    if (seNo != -1) {
        HuAudFXStop(seNo);
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    MBPlayerPosGet(playerNo, &playerPos);
    MBMasuPosGet(MASU_LAYER_DEFAULT, endId, &targetPos);
    PSVECSubtract(&targetPos, &playerPos, &pos);
    posDist = PSVECMag(&pos);
    frames = 27;
    for (i = 0; i < frames; i++) {
        t = i / frames;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 2 * (100 * HuSin(180 * t));
        MBPlayerPosSetV(playerNo, &pos);
        PSVECSubtract(&targetPos, &playerPos, &pos);
        MBPlayerRotGet(playerNo, &rot);
        rot.y = 180.0 * (atan2(pos.x, pos.z) / M_PI);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    MBPlayerPosSetV(playerNo, &targetPos);
    GwPlayer[playerNo].masuId = endId;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    MBMasuPlayerLightSet(playerNo, TRUE);
    for (i = 0; i < 60.0f; i++) {
        t = 1 - (i / 60.0f);
        MB2_RainbowObjAlphaSet(rainbowId[0], 255 * t);
        MB2_RainbowObjAlphaSet(rainbowId[1], 255 * t);
        MB2_RainbowObjAlphaSet(rainbowId[2], 255 * t);
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    MBMotionSpeedSet(mb2_Work.mdlId[22], 0);
    MBMotionTimeSet(mb2_Work.mdlId[22], 0);
    if (motNo != -1) {
        MBPlayerMotionKill(playerNo, motNo);
    }
    if (mb2_Work.dataP != NULL) {
        HuMemDirectFree(mb2_Work.dataP);
    }
    mb2_Work.dataP = NULL;
    MB2_RainbowObjClose();
    MB2_YajiClose();
    MB2_CoinClose();
    MB2_CoinEffClose();
}

static int MB2_RainbowMasuNoEndGet(int id)
{
    int i;
    MASU *masuP;
    int flag;
    int num;
    u16 linkId;
    s16 linkTbl[16];
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
    flag = 9;
    if(flag == 2 || flag == 4 || flag == 6 || flag == 8) {
        return -1;
    }
    if(masuP->flag & 0x3E) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
        for(i=0; i<masuP->linkNum; i++) {
            if(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & 0x40) {
                break;
            }
        }
        if(i < masuP->linkNum) {
            linkId = masuP->linkTbl[i];
            num = MB2_MasuLinkGet(linkId, linkTbl, TRUE, TRUE);
            for(i=0; i<num; i++) {
                if(id != linkTbl[i]) {
                    break;
                }
            }
            if(i < num) {
                return linkTbl[i];
            }
        }
    }
    return -1;
}

static void MB2_CoinDispUpdate(int playerNo, int coinNum, int maxNum)
{
    HuVecF pos;
    int coinDispId;
    int motNo = -1;
    MBPlayerRotateStart(playerNo, 0, 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    if(coinNum > 0) {
        MBPlayerPosGet(playerNo, &pos);
        pos.y += 250;
        coinDispId = MBCoinDispCreateSe(&pos, coinNum);
    } else {
        coinDispId = -1;
    }
    if(coinNum <= 0) {
        MBPlayerWinLoseVoicePlay(playerNo, 13, 0x200);
        MBPlayerMotionNoShiftSet(playerNo, 13, 0, 8, HU3D_MOTATTR_NONE);
    } else if(coinNum < maxNum) {
        MBPlayerWinLoseVoicePlay(playerNo, 12, 0x1FB);
        MBPlayerMotionNoShiftSet(playerNo, 12, 0, 8, HU3D_MOTATTR_NONE);
    } else {
        MBPlayerWinLoseVoicePlay(playerNo, 12, 0x1FB);
        motNo = MBPlayerMotionCreate(playerNo, 0x8C002D);
        MBPlayerMotionNoShiftSet(playerNo, motNo, 0, 8, HU3D_MOTATTR_NONE);
    }
    do {
        do {
            HuPrcVSleep();
        } while(!MBPlayerMotionEndCheck(playerNo));
    } while(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    do {
        HuPrcVSleep();
    } while(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    if(coinDispId != -1) {
        while(!MBCoinDispKillCheck(coinDispId)) {
            HuPrcVSleep();
        }
    }
    if(motNo != -1) {
        MBPlayerMotionKill(playerNo, motNo);
    }
}

static float MB2_AngleDiff(float a, float b)
{
    float delta;
    if(a >= 360.0f) {
        a -= 360.0f;
    } else if(a < 0.0f) {
        a += 360.0f;
    }
    if(b >= 360.0f) {
        b -= 360.0f;
    } else if(b < 0.0f) {
        b += 360.0f;
    }
    delta = a-b;
    if(delta <= -180.0f) {
        delta += 360.0f;
    } else if(delta >= 180.0f) {
        delta -= 360.0f;
    }
    return delta;
}

static float MB2_AngleLerp(float a, float b, float step)
{
    float ret;
    float delta;
    
    if(a >= 360.0) {
        a -= 360.0;
    } else if(a < 0.0) {
        a += 360.0;
    }
    if(b >= 360.0) {
        b -= 360.0;
    } else if(b < 0.0) {
        b += 360.0;
    }
    delta = 360.0+(a-b);
    if(fabs(delta) >= 360.0) {
        delta = fmod(delta, 360);
    }
    if(delta < 180.0) {
        if(delta <= step) {
            ret = delta;
        } else {
            ret = step;
        }
    } else if(360.0-delta <= step) {
        ret = -(360.0-delta);
    } else {
        ret = -step;
    }
    ret += b;
    if(ret >= 360.0) {
        ret -= 360.0;
    } else if(ret < 0.0) {
        ret += 360.0;
    }
    return ret;
}

static float fn_1_42FC(float t, float a, float b)
{
    float delta = MB2_AngleDiff(b, a);
    return MB2_AngleLerp(b, a, fabs(delta*t));
}

static int MB2_MasuLinkGet(s16 id, s16 *linkTbl, BOOL linkF, BOOL tblF)
{
    int num = 0;
    if(linkF) {
        MASU *masuP = MBMasuGet(0, id);
        int i;
        num = masuP->linkNum;
        for(i=0; i<num; i++) {
            linkTbl[i] = masuP->linkTbl[i];
        }
    }
    if(tblF) {
        num += MBMasuLinkTblGet(0, id, &linkTbl[num]);
    }
    return num;
}

static HSFOBJECT *objCall(HU3DMODEL *modelP, char *name, HSFOBJECT *obj);

static HSFOBJECT *MB2_ModelObjPtrGet(HU3DMODEL *modelP, char *name)
{
    HSFDATA *hsf =  modelP->hsf;
    return objCall(modelP, name, hsf->root);
}

static HSFOBJECT *objCall(HU3DMODEL *modelP, char *name, HSFOBJECT *obj)
{
    int i;
    HSFOBJECT *meshObj;
    HSFOBJECT *replicaObj;
    HSFOBJECT *ret;
    
    switch(obj->type) {
        case HSF_OBJ_NULL1:
        case HSF_OBJ_MESH:
        case HSF_OBJ_ROOT:
        case HSF_OBJ_JOINT:
        case HSF_OBJ_NULL2:
        case HSF_OBJ_NULL3:
        case HSF_OBJ_MAP:
        {
            meshObj = obj;
            if(!strcmp(name, meshObj->name)) {
                return meshObj;
            }
            for(i=0; i<meshObj->mesh.childNum; i++) {
                ret = objCall(modelP, name, meshObj->mesh.child[i]);
                if(ret) {
                    return ret;
                }
            }
        }
            break;
        
        case HSF_OBJ_REPLICA:
        {
            replicaObj = obj;
            if(!strcmp(name, replicaObj->name)) {
                return replicaObj;
            }
            for(i=0; i<replicaObj->mesh.childNum; i++) {
                ret = objCall(modelP, name, replicaObj->mesh.child[i]);
                if(ret) {
                    return ret;
                }
            }
        }
        break;
    }
    return NULL;
}

static s16 PathStarCheck(s16 masuId, s16 len);
static float MB2_BezierCalc(float t, float a, float b, float c)
{
    float invT = 1.0-t;
    float ret = (a*(invT*invT))+(2.0*(b*(invT*t)))+(c*(t*t));
    return ret;
}

static void MB2_BezierCalcV(float t, float *a, float *b, float *c, float *out)
{
    int i;
    for(i=0; i<3;i++) {
        *out++ = MB2_BezierCalc(t, *a++, *b++, *c++);
    }
}

static void MB2_HermiteCalc(float t, float *p0Coef, float *p1Coef, float *m0Coef, float *m1Coef)
{
    float t2 = t*t;
    float t3 = t*t2;
    float coef = ((3.0*t2)-t3)-t3;
    *p0Coef = 1.0-coef;
    *p1Coef = coef;
    *m0Coef = t+((t3-t2)-t2);
    *m1Coef = t3-t2;
}

static float fn_1_5260(float t, float p0, float p1, float p2, float p3, float d)
{
    float pDelta;
    
    float p0Coef;
    float p1Coef;
    float m0Coef;
    float m1Coef;
    float ret;
    float d1;
    float d2;
    float m0;
    float m1;
    int pDeltai;
        
    pDelta = p2-p1;
    pDeltai = p2-p1;
    if(p1 == p2) {
        m0 = pDelta;
    } else {
        d1 = d;
        m0 = d1*(pDelta+(p1-p0));
    }
    if(p1 == p3) {
        m1 = pDelta;
    } else {
        d2 = d;
        m1 = d2*(pDelta+(p3-p2));
    }
    MB2_HermiteCalc(t, &p0Coef, &p1Coef, &m0Coef, &m1Coef);
    return ret = (p0Coef*p1)+(p1Coef*p2)+(m0Coef*m0)+(m1Coef*m1);
}

static void MB2_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out)
{
    float d = 0.5f;
    out->x = fn_1_5260(t, p0->x, p1->x, p2->x, p3->x, d);
    out->y = fn_1_5260(t, p0->y, p1->y, p2->y, p3->y, d);
    out->z = fn_1_5260(t, p0->z, p1->z, p2->z, p3->z, d);
}

static void MB2_CoinInit(void)
{
    MB2_COIN *coin;
    OMOBJ *obj;
    int i;
    int j;
    obj = mb2_CoinObj = MBAddObj(32768, 0, 0, MB2_CoinExec);
    coin = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB2_COIN)*32, HU_MEMNUM_OVL);
    memset(coin, 0, sizeof(MB2_COIN)*32);
    mb2_CoinMaxDist[0] = 100;
    mb2_CoinMaxDist[1] = 170;
    mb2_CoinMaxDist[2] = 0;
    for(i=0; i<32; i++, coin++) {
        coin->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(BOARD_HSF_coin, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(coin->mdlId, HU3D_CAM0);
        Hu3DModelAttrSet(coin->mdlId, HU3D_ATTR_DISPOFF);
        coin->validF = 0;
        coin->mode = 0;
        coin->height = 0;
        coin->maxTime = coin->time = 0;
        for(j=0; j<4; j++) {
            MBPlayerPosGet(j, &coin->playerPos[j]);
        }
    }
}

static void MB2_CoinExec(OMOBJ *obj)
{
    MB2_COIN *coin;
    int i;
    int j;
    int killF;
    int getF;
    int nearF;
    float t;
    float angle;
    float rnd;
    float elev;
    HuVecF effPos;
    HuVecF src;
    HuVecF dst;
    HuVecF tmp;
    HuVecF playerPos;
    HuVecF oldPos;
    HuVecF effVel;
    GXColor color;

    coin = obj->data;
    if(MBKillCheck() || mb2_CoinObj == NULL) {
        for(i=0; i<32; i++, coin++) {
            Hu3DModelKill(coin->mdlId);
            coin->mdlId = -1;
        }
        omDelObjEx(mbObjMan, obj);
        mb2_CoinObj = NULL;
        return;
    }
    for(i=0; i<32; i++, coin++) {
        if(!coin->validF) {
            continue;
        }
        killF = 0;
        getF = 0;
        switch(coin->mode) {
            case 0:
                t = (float)(++coin->time)/(float)coin->maxTime;
                src = coin->srcPos;
                dst = coin->dstPos;
                PSVECSubtract(&dst, &src, &tmp);
                PSVECScale(&tmp, &tmp, t);
                PSVECAdd(&tmp, &src, &tmp);
                tmp.y += coin->height*HuSin(180*t);
                coin->pos = tmp;
                coin->rot.y += 10;
                if(t >= 1) {
                    coin->mode++;
                    coin->time = 0;
                }
                break;
            
            case 1:
                coin->pos = coin->dstPos;
                coin->rot.y += 10;
                break;
        }
        if(coin->mode <= 2) {
            for(j=0; j<4; j++) {
                MBPlayerPosGet(j, &playerPos);
                oldPos = coin->playerPos[j];
                PSVECSubtract(&coin->pos, &playerPos, &tmp);
                nearF = 0;
                if(playerPos.y >= oldPos.y) {
                    if(coin->pos.y >= oldPos.y && coin->pos.y <= playerPos.y+mb2_CoinMaxDist[1]) {
                        nearF = 1;
                    } else if(coin->pos.y <= oldPos.y+mb2_CoinMaxDist[1] && coin->pos.y >= playerPos.y) {
                        nearF = 1;
                    }
                }
                if(mb2_CoinMaxDist[2] < 0) {
                    nearF = 1;
                }
                if(nearF) {
                    if(sqrtf(tmp.x*tmp.x+tmp.z*tmp.z) < mb2_CoinMaxDist[0]) {
                        MBPlayerCoinAdd(j, 1);
                        MBAudFXPlay(7);
                        getF = 1;
                    }
                }
                coin->playerPos[j] = playerPos;
            }
        }
        Hu3DModelPosSet(coin->mdlId, coin->pos.x, coin->pos.y, coin->pos.z);
        Hu3DModelRotSet(coin->mdlId, coin->rot.x, coin->rot.y, coin->rot.z);
        Hu3DModelScaleSet(coin->mdlId, coin->scale.x, coin->scale.y, coin->scale.z);
        if(getF || killF) {
            coin->validF = 0;
            Hu3DModelAttrSet(coin->mdlId, HU3D_ATTR_DISPOFF);
            if(getF) {
                for(j=0, angle=0; j<32; j++) {
                    angle += 22.5f*(1+MBCapsuleEffRandF());
                    effPos = coin->pos;
                    t = 2.5f*(1+MBCapsuleEffRandF());
                    elev = 45-(90*MBCapsuleEffRandF());
                    effVel.x = t*(HuSin(angle)*HuCos(elev));
                    effVel.y = t*(HuCos(angle)*HuCos(elev));
                    effVel.z = t*HuSin(elev);
                    rnd = MBCapsuleEffRandF();
                    color.r = 192+(63*rnd);
                    color.g = 192+(63*rnd);
                    color.b = 64+(63*rnd);
                    color.a = 192+(63*MBCapsuleEffRandF());
                    MB2_CoinEffCreate(effPos, effVel, 100*(0.3f+(0.1f*MBCapsuleEffRandF())), (1.0f/60.0f)*(1+(0.5f*MBCapsuleEffRandF())), 0, color);
                }
                return;
            }
        }
    }
}

static void MB2_CoinClose(void)
{
    mb2_CoinObj = NULL;
}

static int MB2_CoinNumGet(void)
{
    MB2_COIN *coin;
    int i;
    int num;
    OMOBJ *obj;
    obj = mb2_CoinObj;
    num = 0;
    if(mb2_CoinObj == NULL) {
        return 0;
    }
    coin = obj->data;
    for(i=0; i<32; i++, coin++) {
        if(coin->validF) {
            num++;
        }
    }
    return num;
}

static int MB2_CoinCreate(HuVecF *src, HuVecF *dst, float height, int maxTime)
{
    MB2_COIN *coin;
    int i;
    OMOBJ *obj = mb2_CoinObj;
    int ret = 0;
    if(mb2_CoinObj == NULL) {
        return -1;
    }
    coin = obj->data;
    for(i=0; i<32; i++, coin++) {
        if(!coin->validF) {
            break;
        }
    }
    if(i >= 32) {
        return -1;
    }
    coin->validF = 1;
    coin->mode = 0;
    coin->height = height;
    coin->maxTime = maxTime;
    coin->time = 0;
    if(src != NULL) {
        coin->srcPos = *src;
    }
    if(dst != NULL) {
        coin->dstPos = *dst;
    }
    coin->pos = coin->srcPos;
    coin->rot.x = coin->rot.y = coin->rot.z = 0;
    coin->scale.x = coin->scale.y = coin->scale.z = 1;
    coin->rot.y = 360*MBCapsuleEffRandF();
    Hu3DModelPosSet(coin->mdlId, coin->pos.x, coin->pos.y, coin->pos.z);
    Hu3DModelRotSet(coin->mdlId, coin->rot.x, coin->rot.y, coin->rot.z);
    Hu3DModelScaleSet(coin->mdlId, coin->scale.x, coin->scale.y, coin->scale.z);
    Hu3DModelTPLvlSet(coin->mdlId, 1);
    Hu3DModelAttrReset(coin->mdlId, HU3D_ATTR_DISPOFF);
    return i;
}

static void MB2_CoinEffInit(void)
{
    MB2_COIN_EFF_WORK *work; //r31
    OMOBJ *obj; //r30
    MB2_PARTICLE *particleP; //r29
    HU3DMODEL *modelP; //r28
    ANIMDATA *animP; //r27
    int mdlId;
    
    obj = mb2_CoinEffObj = MBAddObj(32768, 0, 0, MB2_CoinEffUpdate);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB2_COIN_EFF_WORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(MB2_COIN_EFF_WORK));
    work->animP = animP = HuSprAnimRead(HuDataReadNum(CAPSULE_ANM_effCoin, HU_MEMNUM_OVL));
    work->mdlId = mdlId = MB2_ParticleCreate(animP, 256);
    Hu3DModelLayerSet(work->mdlId, 3);
    work->num = 0;
    modelP = &Hu3DData[work->mdlId];
    particleP = modelP->hookData;
    particleP->blendMode = HU3D_PARTICLE_BLEND_ADDCOL;
    particleP->dispAttr = MB2_PARTICLE_DISPATTR_NOANIM;
}

static void MB2_CoinEffUpdate(OMOBJ *obj)
{
    MB2_PARTICLE_DATA *particleDataP; //r31
    MB2_COIN_EFF_WORK *work; //r30
    MB2_PARTICLE *particleP; //r29
    int i; //r28
    HU3DMODEL *modelP; //r27
    work = obj->data;
    
    if(MBKillCheck() || mb2_CoinEffObj == NULL) {
        Hu3DModelKill(work->mdlId);
        work->mdlId = HU3D_MODELID_NONE;
        HuSprAnimKill(work->animP);
        work->animP = NULL;
        omDelObj(mbObjMan, obj);
        mb2_CoinEffObj = NULL;
        return;
    }
    if(work->num <= 0) {
        Hu3DModelDispOff(work->mdlId);
        return;
    }
    Hu3DModelDispOn(work->mdlId);
    modelP = &Hu3DData[work->mdlId];
    particleP = modelP->hookData;
    particleDataP = particleP->data;
    particleP->unk23 = 0;
    for(i=0; i<particleP->num; i++, particleDataP++) {
        if(particleDataP->scale <= 0.0f) {
            continue;
        }
        particleDataP->pos.x += particleDataP->vel.x;
        particleDataP->pos.y += particleDataP->vel.y;
        particleDataP->pos.z += particleDataP->vel.z;
        if(particleDataP->gravity) {
            particleDataP->vel.y -= particleDataP->gravity;
        }
        particleDataP->scale = particleDataP->baseScale*particleDataP->scaleFactor;
        particleDataP->scaleFactor -= particleDataP->speed;
        if(particleDataP->scaleFactor <= 0.0f) {
            particleDataP->animNo = 0;
            particleDataP->time = 0;
            particleDataP->scale = 0;
            work->num--;
        }
    }
}

static void MB2_CoinEffClose(void)
{
    mb2_CoinEffObj = NULL;
}

static int MB2_CoinEffNumGet(void)
{
    OMOBJ *obj;
    MB2_COIN_EFF_WORK *work;
    obj = mb2_CoinEffObj;
    if(mb2_CoinEffObj == NULL) {
        return 0;
    } else {
        work = obj->data;
        return work->num;
    }
}

static void MB2_CoinEffBlendModeSet(int blendMode)
{
    OMOBJ *obj;
    MB2_COIN_EFF_WORK *work;
    MB2_PARTICLE *particleP;
    HU3DMODEL *modelP;
    obj = mb2_CoinEffObj;
    if(mb2_CoinEffObj == NULL) {
        return;
    } else {
        work = obj->data;
        modelP = &Hu3DData[work->mdlId];
        particleP = modelP->hookData;
        particleP->blendMode = blendMode;
    }
}

static int MB2_CoinEffCreate(HuVecF pos, HuVecF vel, float scale, float speed, float gravity, GXColor color)
{
    MB2_PARTICLE_DATA *particleDataP; //r31
    MB2_PARTICLE *particleP; //r30
    int i; //r29
    MB2_COIN_EFF_WORK *work; //r26
    OMOBJ *obj; //r25
    HU3DMODEL *modelP; //r24
    if(mb2_CoinEffObj == NULL){
        return -1;
    }
    obj = mb2_CoinEffObj;
    work = obj->data;
    modelP = &Hu3DData[work->mdlId];
    particleP = modelP->hookData;
    for(particleDataP=particleP->data, i=0; i<particleP->num; i++, particleDataP++) {
        if(particleDataP->scale <= 0.0f) {
            break;
        }
    }
    if(i >= particleP->num) {
        return -1;
    }
    particleDataP->time = particleDataP->work = 0;
    particleDataP->pos.x = pos.x;
    particleDataP->pos.y = pos.y;
    particleDataP->pos.z = pos.z;
    particleDataP->vel.x = vel.x;
    particleDataP->vel.y = vel.y;
    particleDataP->vel.z = vel.z;
    
    particleDataP->baseScale = scale;
    particleDataP->scaleFactor = 1;
    particleDataP->speed = speed;
    particleDataP->gravity = gravity;
    particleDataP->scale = scale;
    particleDataP->color = color;
    particleDataP->rot.z = MBCapsuleEffRandF()*360;
    particleDataP->animNo = 0;
    particleDataP->time = 0;
    
    work->num++;
    return i;
}

static int MB2_CoinEffCreateRand(HuVecF *pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir)
{
    HuVecF newPos;
    HuVecF vel;
    GXColor color;
    float rnd;
    float unused;
    if(mb2_CoinEffObj == NULL) {
        return -1;
    }
    newPos.x = pos->x+(xRange*(-0.5f + (0.007874016f * (frand() & 0x7F))));
    newPos.y = pos->y+(yRange*(-0.5f + (0.007874016f * (frand() & 0x7F))));
    newPos.z = pos->z+zOfs;
    vel.x = 0;
    vel.z = 0;
    switch(dir) {
        case 1:
            vel.y = -1*(1+(0.2f*MBCapsuleEffRandF()));
            unused = 0;
            break;
        
        case 2:
            vel.y = 1+(0.2f*MBCapsuleEffRandF());
            unused = 0.1f;
            break;
        
        default:
            vel.y = 0;
            unused = 0;
            break;
    }
    rnd = MBCapsuleEffRandF();
    color.r = 192+(63*rnd);
    color.g = 192+(63*rnd);
    color.b = 192+(63*rnd);
    color.a = 192+(63*MBCapsuleEffRandF());
    return MB2_CoinEffCreate(newPos, vel, scale, speed, 0, color);
}

static int MB2_CoinEffCreateColRand(HuVecF *pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir)
{
    HuVecF newPos;
    HuVecF vel;
    float unused;
    if(mb2_CoinEffObj == NULL) {
        return -1;
    }
    newPos.x = pos->x+(xRange*(-0.5f + (0.007874016f * (frand() & 0x7F))));
    newPos.y = pos->y+(yRange*(-0.5f + (0.007874016f * (frand() & 0x7F))));
    newPos.z = pos->z+zOfs;
    vel.x = 0;
    vel.z = 0;
    switch(dir) {
        case 1:
            vel.y = -1*(1+(0.2f*MBCapsuleEffRandF()));
            unused = 0;
            break;
        
        case 2:
            vel.y = 1+(0.2f*MBCapsuleEffRandF());
            unused = 0.1f;
            break;
        
        default:
            vel.y = 0;
            unused = 0;
            break;
    }
    return MB2_CoinEffCreate(newPos, vel, scale, speed, 0, mb2ev_CoinEffColTbl[(frand() & 0x7FFF) % 7]);
}

static void MB2_SplashEffInit(void)
{
    MB2_SPLASH_EFF_WORK *work;
    OMOBJ *obj;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    MBEFFECTDATA *effDataP;
    ANIMDATA *animP;
    int i;
    int j;
    int mdlId;
    obj = mb2_SplashEffObj = MBAddObj(32768, 0, 0, MB2_SplashEffUpdate);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB2_SPLASH_EFF_WORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(MB2_SPLASH_EFF_WORK));
    work->animP = animP = HuSprAnimRead(HuDataReadNum(0xCE0018, HU_MEMNUM_OVL));
    for(i=0; i<2; i++) {
        work->mdlId[i] = mdlId = MBEffCreate(animP, 256);
        modelP = &Hu3DData[work->mdlId[i]];
        effP = modelP->hookData;
        effDataP = effP->data;
        for(j=0; j<effP->num; j++, effDataP++) {
            effDataP->dispF = 0;
        }
        if(j == 0) {
            Hu3DModelLayerSet(work->mdlId[i], 1);
            effP->blendMode = MB_EFFECT_BLEND_NORMAL;
        } else {
            Hu3DModelLayerSet(work->mdlId[i], 2);
            effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
        }
        MBEffAttrSet(work->mdlId[i], MB_EFFECT_ATTR_STOPCNT);
        work->num[i] = 0;
    }
}

static void MB2_SplashEffUpdate(OMOBJ *obj)
{
    MB2_SPLASH_EFF_WORK *work;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    MBEFFECTDATA *effDataP;
    int i;
    int j;
    float t;
    work = obj->data;
    if(MBKillCheck() || mb2_SplashEffObj == NULL) {
        for(i=0; i<2; i++) {
            if(work->mdlId[i] != -1) {
                MBEffKill(work->mdlId[i]);
            }
            work->mdlId[i] = -1;
        }
        omDelObjEx(mbObjMan, obj);
        mb2_SplashEffObj = NULL;
        return;
    }
    for(i=0; i<2; i++) {
        modelP = &Hu3DData[work->mdlId[i]];
        effP = modelP->hookData;
        effDataP = effP->data;
        for(j=0; j<effP->num; j++, effDataP++) {
            if(effDataP->dispF) {
                PSVECAdd(&effDataP->pos, &effDataP->vel, &effDataP->pos);
                effDataP->vel.y -= effDataP->accel.y;
                t = (float)effDataP->time/(float)effDataP->parManId;
                effDataP->time--;
                effDataP->color.a = effDataP->accel.z*t;
                if(t <= 0) {
                    effDataP->dispF = 0;
                    work->num[i]--;
                }
            }
        }
    }
}

static void MB2_SplashEffClose(void)
{
    mb2_SplashEffObj = NULL;
}

static int MB2_SplashEffNumGet(void)
{
    MB2_SPLASH_EFF_WORK *work;
    OMOBJ *obj;
    obj = mb2_SplashEffObj;
    if(mb2_SplashEffObj == NULL) {
        return 0;
    }
    work = obj->data;
    return work->num[0]+work->num[1];
}

static void MB2_SplashEffCreate(float scale, HuVecF *pos, HuVecF *vel, float rot, float accel, GXColor *color, int time, int layer)
{
    MB2_SPLASH_EFF_WORK *work;
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    HU3DMODEL *modelP;
    int i;
    OMOBJ *obj = mb2_SplashEffObj;
    work = obj->data;
    if(mb2_SplashEffObj != NULL) {
        if(layer == 0) {
            modelP = &Hu3DData[work->mdlId[0]];
        } else {
            modelP = &Hu3DData[work->mdlId[1]];
        }
        effP = modelP->hookData;
        effDataP = effP->data;
        for(i=0; i<effP->num; i++, effDataP++) {
            if(!effDataP->dispF) {
                break;
            }
        }
        if(i < effP->num) {
            effDataP->time = effDataP->parManId = time;
            effDataP->pos = *pos;
            effDataP->scale = scale;
            effDataP->color.r = color->r;
            effDataP->color.g = color->g;
            effDataP->color.b = color->b;
            effDataP->color.a = color->a;
            effDataP->rot.z = rot;
            effDataP->animBank = 0;
            effDataP->animNo = 0;
            effDataP->animSpeed = 0;
            effDataP->animTime = 0;
            effDataP->dispF = 1;
            if(vel == NULL) {
                effDataP->vel.x = effDataP->vel.y = effDataP->vel.z = 0;
            } else {
                effDataP->vel = *vel;
            }
            effDataP->accel.y = accel;
            effDataP->accel.z = color->a;
            work->num[layer == 0 ? 0 : 1]++;
        }
    }
}

// NONMATCHING: only the register numbers of col and time are swapped (orig col=r30, time=r29); could not coax the allocator (95.3%)
static void MB2_SplashEffCreateRandX(Vec *pos, GXColor *col, float rate, int layer)
{
    HuVecF vel;
    GXColor color;
    float rot;
    GXColor *colorP;
    int time;
    vel.x = 0;
    vel.z = 0;
    vel.y = 5*(0.8f+(0.1f*MBCapsuleEffRandF()));
    color = *col;
    colorP = &color;
    time = 60*(0.25f+(0.05f*MBCapsuleEffRandF()));
    rot = 360*MBCapsuleEffRandF();
    MB2_SplashEffCreate(rate*(100*(0.75f+(0.5f*MBCapsuleEffRandF()))), pos, &vel, rot, 0.8166667f, colorP, time, layer);
}

static void ParticleDraw(HU3DMODEL *modelP, Mtx *mtx);

#ifndef TARGET_PC
static
#endif
HU3DMODELID MB2_ParticleCreate(ANIMDATA *animP, s16 num)
{
    MB2_PARTICLE *effP;
    MB2_PARTICLE_DATA *effDataP;
    s16 i;
    HuVec2f *st;
    HU3DMODEL *modelP;
    HuVecF *vtx;
    HU3DMODELID modelId;
    void *dlBuf;
    void *dlBegin;
    modelId = Hu3DHookFuncCreate(ParticleDraw);
    Hu3DModelCameraSet(modelId, HU3D_CAM0);
    modelP = &Hu3DData[modelId];
    modelP->hookData = effP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MB2_PARTICLE), modelP->mallocNo);
    effP->anim = animP;
    effP->num = num;
    effP->blendMode = HU3D_PARTICLE_BLEND_NORMAL;
    effP->dispAttr = MB2_PARTICLE_DISPATTR_NONE;
    effP->hook = NULL;
    effP->hookMdlP = NULL;
    effP->count = 0;
    effP->attr = MB2_PARTICLE_ATTR_NONE;
    effP->unk23 = 0;
    effP->prevCount = 0;
    effP->mode = effP->time = 0;
    effP->data = effDataP = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(MB2_PARTICLE_DATA), modelP->mallocNo);
    memset(effDataP, 0, num*sizeof(MB2_PARTICLE_DATA));
    for(i=0; i<num; i++, effDataP++) {
        effDataP->scale = 0;
        effDataP->rot.x = effDataP->rot.y = effDataP->rot.z = 0;
        effDataP->animTime = 0;
        effDataP->animSpeed = 1;
        effDataP->pos.x = ((frand() & 0x7F)-64)*20;
        effDataP->pos.y = ((frand() & 0x7F)-64)*30;
        effDataP->pos.z = ((frand() & 0x7F)-64)*20;
        effDataP->color.r = effDataP->color.g = effDataP->color.b = effDataP->color.a = 255;
        effDataP->animNo = 0;
    }
    effP->vertex = vtx = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVecF)*4, modelP->mallocNo);
    for(i=0; i<num*4; i++, vtx++) {
        vtx->x = vtx->y = vtx->z = 0;
    }
    effP->st = st = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVec2f)*4, modelP->mallocNo);
#ifdef TARGET_PC
    effP->pair = Hu3DPartPairAlloc(effP->num, modelP, (const void *)ParticleDraw);
#endif
    for(i=0; i<num; i++) {
        st->x = 0;
        st->y = 0;
        st++;
        
        st->x = 1;
        st->y = 0;
        st++;
        
        st->x = 1;
        st->y = 1;
        st++;
        
        st->x = 0;
        st->y = 1;
        st++;
    }
    dlBegin = dlBuf = HuMemDirectMallocNum(HEAP_MODEL, 0x10000, modelP->mallocNo);
    DCFlushRange(dlBuf, 0x10000);
    GXBeginDisplayList(dlBegin, 0x10000);
    GXBegin(GX_QUADS, GX_VTXFMT0, num*4);
    for(i=0; i<num; i++) {
        GXPosition1x16(i*4);
        GXColor1x16(i);
        GXTexCoord1x16(i*4);
        
        GXPosition1x16((i*4)+1);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+1);
        
        GXPosition1x16((i*4)+2);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+2);
        
        GXPosition1x16((i*4)+3);
        GXColor1x16(i);
        GXTexCoord1x16((i*4)+3);
    }
    GXEnd();
    effP->dlSize = GXEndDisplayList();
    effP->dl = HuMemDirectMallocNum(HEAP_MODEL, effP->dlSize, modelP->mallocNo);
    memcpy(effP->dl, dlBuf, effP->dlSize);
    DCFlushRange(effP->dl, effP->dlSize);
    HuMemDirectFree(dlBuf);
    return modelId;
}

static HU3DMODELID MB2_ParticleCopy(HU3DMODELID oldMdlId)
{
    MB2_PARTICLE *newParticleP; //r31
    MB2_PARTICLE_DATA *particleDataP; //r30
    HuVec2f *st; //r29
    s16 i; //r28
    HU3DMODEL *newModelP; //r27
    MB2_PARTICLE *oldParticleP; //r26
    HuVecF *pos; //r25
    int num; //r24
    HU3DMODEL *oldModelP; //r23
    HU3DMODELID newMdlId; //r22
    
    oldModelP = &Hu3DData[oldMdlId];
    oldParticleP = oldModelP->hookData;
    newMdlId = Hu3DHookFuncCreate(oldModelP->hookFunc);
    Hu3DModelCameraSet(newMdlId, HU3D_CAM0);
    newModelP = &Hu3DData[newMdlId];
    newModelP->hookData = newParticleP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MB2_PARTICLE), newModelP->mallocNo);
    newParticleP->anim = oldParticleP->anim;
    newParticleP->num = oldParticleP->num;
    num = newParticleP->num;
    newParticleP->blendMode = HU3D_PARTICLE_BLEND_NORMAL;
    newParticleP->dispAttr = oldParticleP->dispAttr;
    newParticleP->hook = NULL;
    newParticleP->hookMdlP = NULL;
    newParticleP->count = 0;
    newParticleP->attr = MB2_PARTICLE_ATTR_NONE;
    newParticleP->prevCount = 0;
    newParticleP->mode = newParticleP->time = 0;
    newParticleP->data = particleDataP = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MB2_PARTICLE_DATA)*num, newModelP->mallocNo);
    for(i=0; i<num; i++, particleDataP++) {
        particleDataP->scale = 0;
        particleDataP->rot.x = particleDataP->rot.y = particleDataP->rot.z = 0;
        particleDataP->animTime = 0;
        particleDataP->animSpeed = 1;
        particleDataP->pos.x = ((frand()&0x7F)-64)*20;
        particleDataP->pos.y = ((frand()&0x7F)-64)*30;
        particleDataP->pos.z = ((frand()&0x7F)-64)*20;
        particleDataP->color.r = particleDataP->color.g = particleDataP->color.b = particleDataP->color.a = 255;
        particleDataP->animNo = 0;
    }
    newParticleP->vertex = pos = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HuVecF)*num*4, newModelP->mallocNo);
    for(i=0; i<num*4; i++, pos++) {
        pos->x = pos->y = pos->z = 0;
    }
    newParticleP->st = st = HuMemDirectMallocNum(HEAP_MODEL, sizeof(HuVec2f)*num*4, newModelP->mallocNo);
#ifdef TARGET_PC
    newParticleP->pair = Hu3DPartPairAlloc(newParticleP->num, newModelP, (const void *)ParticleDraw);
#endif
    for(i=0; i<num; i++) {
        st->x = 0;
        st->y = 0;
        st++;
        st->x = 1;
        st->y = 0;
        st++;
        st->x = 1;
        st->y = 1;
        st++;
        st->x = 0;
        st->y = 1;
        st++;
    }
    newParticleP->dlSize = oldParticleP->dlSize;
    newParticleP->dl = oldParticleP->dl;
    return newMdlId;
}

static void ParticleDraw(HU3DMODEL *modelP, Mtx *mtx)
{
#ifdef TARGET_PC
    HuVecF *vtxStart;
    HuVec2f *stStart;
    GXColor *pairCol;
#endif
    static HuVecF vtxTbl[] = {
        { -0.5f,  0.5f, 0.0f },
        {  0.5f,  0.5f, 0.0f },
        {  0.5f, -0.5f, 0.0f },
        { -0.5f, -0.5f, 0.0f }
    };
    static HuVec2f uvTbl[] = {
        { 0.0f, 0.0f },
        { 0.25f, 0.0f },
        { 0.25f, 0.25f },
        { 0.0f, 0.25f },
    };
    MB2_PARTICLE *effP;
    MB2_PARTICLE_DATA *effDataP;
    HuVecF *vtx;
    HuVec2f *st;
    HuVecF *scaleVtxP;
    s16 i;
    s16 j;
    HuVecF *initVtxP;
    s16 bmpFmt;
    s16 row;
    s16 col;
    MB2_PARTICLE_HOOK hook;
    
    Mtx mtxInv;
    Mtx mtxPos;
    Mtx mtxRotZ;
    HuVecF scaleVtx[4];
    HuVecF finalVtx[4];
    HuVecF initVtx[4];
    ROMtx basePosMtx;
    
    effP = modelP->hookData;
    if(!shadowModelDrawF) {
        if(effP->hookMdlP && effP->hookMdlP != modelP){
            ParticleDraw(effP->hookMdlP, mtx);
        }
        GXLoadPosMtxImm(*mtx, GX_PNMTX0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        if(shadowModelDrawF) {
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ONE, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
            GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
        } else {
            bmpFmt = (effP->anim->bmp->dataFmt & 0xF);
            if(bmpFmt == ANIM_BMP_I8 || bmpFmt == ANIM_BMP_I4) {
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ONE, GX_CC_RASC, GX_CC_ZERO);
            } else {
                GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
            }
            if(effP->dispAttr & MB2_PARTICLE_DISPATTR_ZBUF_OFF) {
                GXSetZMode(GX_FALSE, GX_LEQUAL, GX_FALSE);
            } else if(modelP->attr & HU3D_ATTR_ZWRITE_OFF) {
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            } else {
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            }
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
        HuSprTexLoad(effP->anim, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetZCompLoc(GX_FALSE);
        switch (effP->blendMode) {
            case HU3D_PARTICLE_BLEND_NORMAL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
                break;
            case HU3D_PARTICLE_BLEND_ADDCOL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
                break;
            case HU3D_PARTICLE_BLEND_INVCOL:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVSRCALPHA, GX_LO_NOOP);
                break;
        }
        if(HmfInverseMtxF3X3(*mtx, mtxInv) == FALSE) {
            PSMTXIdentity(mtxInv);
        }
        PSMTXReorder(mtxInv, basePosMtx);
        if(effP->hook) {
            hook = effP->hook;
#ifdef TARGET_PC
            if(!Hu3DQuietHook((const void *)hook)) {
                Hu3DSettleHookPtr = (const void *)hook;
                Hu3DSettle(HU3D_SETTLE_PARTHOOK);
                Hu3DSkinJoin();
            }
#endif
            hook(modelP, effP, mtx);
        }
        effDataP = effP->data;
#ifdef TARGET_PC
        vtxStart = effP->vertex;
        stStart = effP->st;
        Hu3DPartPairPick(effP->pair, effP->num, &vtxStart, &stStart, &pairCol);
        vtx = vtxStart;
        st = stStart;
#else
        vtx = effP->vertex;
        st = effP->st;
#endif
        if(effP->dispAttr & MB2_PARTICLE_DISPATTR_CAMERA_ROT) {
            MTXIdentity(mtxInv);
            MTXIdentity(*(Mtx *)(&basePosMtx));
            initVtx[0] = vtxTbl[0];
            initVtx[1] = vtxTbl[1];
            initVtx[2] = vtxTbl[2];
            initVtx[3] = vtxTbl[3];
        } else {
            PSMTXROMultVecArray(basePosMtx, &vtxTbl[0], initVtx, 4);
        }
        for(i=0; i<effP->num; i++, effDataP++) {
            if(!effDataP->scale) {
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0;
                vtx++;
            } else if(effP->dispAttr & MB2_PARTICLE_DISPATTR_ROT3D) {
                VECScale(&vtxTbl[0], &scaleVtx[0], effDataP->scale);
                VECScale(&vtxTbl[1], &scaleVtx[1], effDataP->scale);
                VECScale(&vtxTbl[2], &scaleVtx[2], effDataP->scale);
                VECScale(&vtxTbl[3], &scaleVtx[3], effDataP->scale);
                mtxRot(mtxPos, effDataP->rot.x, effDataP->rot.y, effDataP->rot.z);
                PSMTXMultVecArray(mtxPos, scaleVtx, finalVtx, 4);
                VECAdd(&finalVtx[0], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[1], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[2], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[3], &effDataP->pos, vtx++);
            } else if(!effDataP->rot.z) {
                scaleVtxP = scaleVtx;
                initVtxP = initVtx;
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
                VECScale(initVtxP++, scaleVtxP, effDataP->scale);
                VECAdd(scaleVtxP++, &effDataP->pos, vtx++);
            } else {
                VECScale(&vtxTbl[0], &scaleVtx[0], effDataP->scale);
                VECScale(&vtxTbl[1], &scaleVtx[1], effDataP->scale);
                VECScale(&vtxTbl[2], &scaleVtx[2], effDataP->scale);
                VECScale(&vtxTbl[3], &scaleVtx[3], effDataP->scale);
                MTXRotRad(mtxRotZ, 'Z', effDataP->rot.z);
                PSMTXConcat(mtxInv, mtxRotZ, mtxPos);
                PSMTXMultVecArray(mtxPos, scaleVtx, finalVtx, 4);
                VECAdd(&finalVtx[0], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[1], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[2], &effDataP->pos, vtx++);
                VECAdd(&finalVtx[3], &effDataP->pos, vtx++);

            }
        }
        effDataP = effP->data;
#ifdef TARGET_PC
        st = stStart;
#else
        st = effP->st;
#endif
        if(!(effP->dispAttr & MB2_PARTICLE_DISPATTR_NOANIM)) {
            for(i=0; i<effP->num; i++, effDataP++) {
                row = effDataP->animNo & 0x3;
                col = (effDataP->animNo >> 2) & 0x3;
                for(j=0; j<4; j++, st++) {
                    st->x = (0.25f*row)+uvTbl[j].x;
                    st->y = (0.25f*col)+uvTbl[j].y;
                }
            }
        } else {
            for(i=0; i<effP->num; i++, effDataP++) {
                for(j=0; j<4; j++, st++) {
                    st->x = 4*uvTbl[j].x;
                    st->y = 4*uvTbl[j].y;
                }
            }
        }
#ifdef TARGET_PC
        DCFlushRangeNoSync(vtxStart, effP->num*sizeof(HuVecF)*4);
        DCFlushRangeNoSync(stStart, effP->num*sizeof(HuVec2f)*4);
        if(pairCol) {
            for(i=0; i<effP->num; i++) {
                pairCol[i] = effP->data[i].color;
            }
            DCFlushRangeNoSync(pairCol, effP->num*sizeof(GXColor));
        }
#else
        DCFlushRangeNoSync(effP->vertex, effP->num*sizeof(HuVecF)*4);
        DCFlushRangeNoSync(effP->st, effP->num*sizeof(HuVec2f)*4);
#endif
        DCFlushRangeNoSync(effP->data, effP->num*sizeof(MB2_PARTICLE_DATA));
        PPCSync();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
#ifdef TARGET_PC
        GXSetArray(GX_VA_POS, vtxStart, sizeof(HuVecF));
#else
        GXSetArray(GX_VA_POS, effP->vertex, sizeof(HuVecF));
#endif
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
#ifdef TARGET_PC
        if(pairCol) {
            GXSetArray(GX_VA_CLR0, pairCol, sizeof(GXColor));
        } else
#endif
        GXSetArray(GX_VA_CLR0, &effP->data->color, sizeof(MB2_PARTICLE_DATA));
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
#ifdef TARGET_PC
        GXSetArray(GX_VA_TEX0, stStart, sizeof(HuVec2f));
#else
        GXSetArray(GX_VA_TEX0, effP->st, sizeof(HuVec2f));
#endif
        GXCallDisplayList(effP->dl, effP->dlSize);
        if(shadowModelDrawF == FALSE) {
            if(!(effP->attr & MB2_PARTICLE_ATTR_COUNTER_UPDATE)) {
                effP->count++;
            }
            if(effP->prevCount != 0 && effP->prevCount <= effP->count) {
                if(effP->attr & MB2_PARTICLE_ATTR_COUNTER_RESET) {
                    effP->count = 0;
                }
                effP->count = effP->prevCount;
            }
        }
    }
}

static f32 yajiAngleTbl[3] = { -45.0f, 0.0f, 45.0f };
static void MB2_YajiInit(HuVecF *pos)
{
    OMOBJ *obj;
    int i;
    float angle;
    int *work;
    obj = mb2_YajiObj = omAddObjEx(mbObjMan, 32768, 3, 0, -1, MB2_YajiUpdate);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(int), HU_MEMNUM_OVL);
    *work = 0;
    for(i=0; i<3; i++) {
        angle = yajiAngleTbl[i];
        obj->mdlId[i] = Hu3DModelCreate(HuDataSelHeapReadNum(BOARD_HSF_yaji, HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(obj->mdlId[i], HU3D_CAM0);
        Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
        Hu3DModelLayerSet(obj->mdlId[i], 3);
        Hu3DModelPosSet(obj->mdlId[i], pos->x+(3*(100*HuSin(angle))), pos->y+100, pos->z+(3*(100*HuCos(angle))));
        Hu3DModelRotSet(obj->mdlId[i], 0, angle, 0);
    }
    obj->work[0] = 1;
    obj->stat |= OM_STAT_MODELPAUSE;
}

static void MB2_YajiUpdate(OMOBJ *obj)
{
    HU3DMODEL *modelP;
    int *work;
    int i;
    float scale;
    work = obj->data;
    if(MBKillCheck() || mb2_YajiObj == NULL) {
        omDelObjEx(mbObjMan, obj);
        mb2_YajiObj = NULL;
        return;
    }
    for(i=0; i<3; i++) {
        modelP = &Hu3DData[obj->mdlId[i]];
        scale = modelP->scale.z;
        if(!(modelP->attr & HU3D_ATTR_DISPOFF)) {
            if(obj->work[0] == i) {
                *work += 3;
                scale = 2+fabs(HuSin(*work % 360));
            } else {
                if(scale > 2) {
                    scale -= 0.1f;
                }
                if(scale < 2) {
                    scale += 0.1f;
                }
            }
            Hu3DModelScaleSet(obj->mdlId[i], scale, scale, scale);
        }
    }
}

static void MB2_YajiClose(void)
{
    mb2_YajiObj = NULL;
}

static void MB2_YajiHiliteSet(int no)
{
    OMOBJ *obj;
    int *work;
    obj = mb2_YajiObj;
    work = obj->data;
    if(mb2_YajiObj != NULL) {
        obj->work[0] = no;
        *work = 0;
    }
}

static void MB2_YajiDispSet(BOOL dispF)
{
    OMOBJ *obj;
    int *work;
    int i;
    obj = mb2_YajiObj;
    work = obj->data;
    if(mb2_YajiObj != NULL) {
        for(i=0; i<3; i++) {
            if(dispF) {
                Hu3DModelAttrReset(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            } else {
                Hu3DModelAttrSet(obj->mdlId[i], HU3D_ATTR_DISPOFF);
            }
        }
        *work = 0;
    }
}

static void MB2_RainbowObjInit(void)
{
    MB2_RAINBOW_OBJ_WORK *work;
    OMOBJ *obj;
    HU3DMODEL *modelP;
    MB2_RAINBOW_OBJ *rainbow;
    int i;
    obj = mb2_RainbowObj = MBAddObj(32768, 0, 0, MB2_RainbowObjUpdate);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB2_RAINBOW_OBJ_WORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(MB2_RAINBOW_OBJ_WORK));
    work->mdlId = Hu3DHookFuncCreate(RainbowObjDraw);
    Hu3DModelCameraSet(work->mdlId, HU3D_CAM0);
    Hu3DModelLayerSet(work->mdlId, 3);
    modelP = &Hu3DData[work->mdlId];
    modelP->pos.y = -100000;
    modelP->pos.z = -100000;
    modelP->hookData = work;
    work->animP = mb2_Work.anim;
    rainbow = work->rainbow = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MB2_RAINBOW_OBJ)*8, modelP->mallocNo);
    memset(rainbow, 0, sizeof(MB2_RAINBOW_OBJ)*8);
    for(i=0; i<8; i++, rainbow++) {
        rainbow->validF = 0;
    }
}

static void MB2_RainbowObjUpdate(OMOBJ *obj)
{
    MB2_RAINBOW_OBJ_WORK *work;
    MB2_RAINBOW_OBJ *rainbow;
    int i;
    work = obj->data;
    if(MBKillCheck() || mb2_RainbowObj == NULL) {
        Hu3DModelKill(work->mdlId);
        omDelObjEx(mbObjMan, obj);
        mb2_RainbowObj = NULL;
        return;
    }
    for(rainbow=work->rainbow, i=0; i<8; i++, rainbow++) {
    }
}

static void MB2_RainbowObjClose(void)
{
    mb2_RainbowObj = NULL;
}

static int MB2_RainbowObjCreate(HuVecF *pathTbl, int num, int revF)
{
    OMOBJ *obj;
    MB2_RAINBOW_OBJ_WORK *work;
    MB2_RAINBOW_OBJ *rainbow;
    HU3DMODEL *modelP;
    HuVecF *vtx;
    HuVec2f *st;
    GXColor *col;
    void *dlBuf;
    int idx;
    int j;
    int segNum;
    HuVecF diff;
    HuVecF p0;
    HuVecF p1;
    HuVecF p2;
    HuVecF p3;
    float dist;
    float t;
    void *dlP;
    obj = mb2_RainbowObj;
    if(mb2_RainbowObj == NULL) {
        return -1;
    }
    work = obj->data;
    rainbow = work->rainbow;
    modelP = &Hu3DData[work->mdlId];
    for(j=0; j<8; j++, rainbow++) {
        if(!rainbow->validF) {
            break;
        }
    }
    if(j >= 8) {
        return -1;
    }
    idx = j;
    rainbow->validF = 1;
    vtx = rainbow->pos = HuMemDirectMallocNum(HEAP_MODEL, num*3*sizeof(HuVecF), modelP->mallocNo);
    memset(rainbow->pos, 0, num*3*sizeof(HuVecF));
    for(j=0; j<num-1; j++) {
        if(j > 0) {
            p0 = pathTbl[j-1];
        } else {
            p0 = pathTbl[j];
        }
        p1 = pathTbl[j];
        p2 = pathTbl[j+1];
        if(j < num-2) {
            p3 = pathTbl[j+2];
        } else {
            p3 = pathTbl[j+1];
        }
        for(segNum=0; segNum<3; segNum++) {
            t = segNum/3.0f;
            MB2_HermiteCalcV(t, &p0, &p1, &p2, &p3, vtx);
            vtx++;
        }
    }
    num = (num-1)*3;
    rainbow->vtxNum = num;
    rainbow->rot = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVecF), modelP->mallocNo);
    memset(rainbow->rot, 0, num*sizeof(HuVecF));
    for(j=0; j<num; j++) {
        // ORIGINAL BUG: the last point keeps the previous point's diff (nothing follows it)
        if(j < num-1) {
            PSVECSubtract(&rainbow->pos[j+1], &rainbow->pos[j], &diff);
        }
        dist = (diff.x*diff.x)+(diff.z*diff.z);
        rainbow->rot[j].x = 180.0*(atan2(sqrtf(dist), diff.y)/M_PI);
        rainbow->rot[j].y = 180.0*(atan2(diff.x, diff.z)/M_PI);
        rainbow->rot[j].z = 0;
    }
    rainbow->color.r = rainbow->color.g = rainbow->color.b = rainbow->color.a = 255;
    vtx = rainbow->vtx = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVecF)*2, modelP->mallocNo);
    // ORIGINAL BUG: only half of the 2*num vertex buffer is cleared; the loop below writes every entry so it is harmless
    memset(rainbow->vtx, 0, num*sizeof(HuVecF));
    st = rainbow->st = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(HuVec2f)*2, modelP->mallocNo);
    memset(rainbow->st, 0, num*sizeof(HuVec2f));
    col = rainbow->col = HuMemDirectMallocNum(HEAP_MODEL, num*sizeof(GXColor)*2, modelP->mallocNo);
    memset(rainbow->col, 0, num*sizeof(GXColor));
    for(j=0; j<num; j++) {
        vtx->x = rainbow->pos[j].x+(75*HuSin(90+rainbow->rot[j].y));
        vtx->z = rainbow->pos[j].z+(75*HuCos(90+rainbow->rot[j].y));
        vtx->y = rainbow->pos[j].y;
        st->x = 0;
        st->y = (1.0f/num)*j;
        col->r = col->g = col->b = 192;
        if(j < 5) {
            col->a = 192*(j/5.0f);
        } else if(j > num-5) {
            col->a = 192*((5-(j-(num-5)))/5.0f);
        } else {
            col->a = 192;
        }
        vtx++;
        st++;
        col++;
        vtx->x = rainbow->pos[j].x+(75*HuSin(rainbow->rot[j].y-90));
        vtx->z = rainbow->pos[j].z+(75*HuCos(rainbow->rot[j].y-90));
        vtx->y = rainbow->pos[j].y;
        st->x = 1;
        st->y = (1.0f/num)*j;
        col->r = col->g = col->b = 255;
        if(j < 5) {
            col->a = 192*(j/5.0f);
        } else if(j > num-5) {
            col->a = 192*((5-(j-(num-5)))/5.0f);
        } else {
            col->a = 192;
        }
        vtx++;
        st++;
        col++;
    }
    DCFlushRange(rainbow->vtx, num*sizeof(HuVecF)*2);
    DCFlushRange(rainbow->st, num*sizeof(HuVec2f)*2);
    DCFlushRange(rainbow->col, num*sizeof(GXColor)*2);
    dlP = dlBuf = HuMemDirectMallocNum(HEAP_MODEL, 0x10000, modelP->mallocNo);
    DCFlushRange(dlBuf, 0x10000);
    GXBeginDisplayList(dlP, 0x10000);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, num*2);
    if(revF == 0) {
        for(j=0; j<num; j++) {
            GXPosition1x16(j*2);
            GXColor1x16(j*2);
            GXTexCoord1x16(j*2);
            GXPosition1x16((j*2)+1);
            GXColor1x16((j*2)+1);
            GXTexCoord1x16((j*2)+1);
        }
    } else {
        for(j=num-1; j>=0; j--) {
            GXPosition1x16((j*2)+1);
            GXColor1x16(j*2);
            GXTexCoord1x16((j*2)+1);
            GXPosition1x16(j*2);
            GXColor1x16((j*2)+1);
            GXTexCoord1x16(j*2);
        }
    }
    GXEnd();
    rainbow->dlSize = GXEndDisplayList();
    rainbow->dl = HuMemDirectMallocNum(HEAP_MODEL, rainbow->dlSize, modelP->mallocNo);
    memcpy(rainbow->dl, dlBuf, rainbow->dlSize);
    DCFlushRange(rainbow->dl, rainbow->dlSize);
    HuMemDirectFree(dlBuf);
    return idx;
}

static void MB2_RainbowObjAlphaSet(int no, u8 alpha)
{
    MB2_RAINBOW_OBJ_WORK *work;
    MB2_RAINBOW_OBJ *rainbow;
    OMOBJ *obj;
    obj = mb2_RainbowObj;
    if(mb2_RainbowObj != NULL) {
        work = obj->data;
        rainbow = &work->rainbow[no];
        rainbow->color.a = alpha;
    }
}

static int MB2_RainbowObjVtxTopGet(int no, HuVecF **vtxPP)
{
    MB2_RAINBOW_OBJ *rainbow;
    MB2_RAINBOW_OBJ_WORK *work;
    OMOBJ *obj;
    obj = mb2_RainbowObj;
    if(mb2_RainbowObj != NULL) {
        work = obj->data;
        rainbow = &work->rainbow[no];
        *vtxPP = rainbow->pos;
        no = rainbow->vtxNum;
    }
    return no;
}

static void RainbowObjDraw(HU3DMODEL *modelP, Mtx *mtx)
{
    MB2_RAINBOW_OBJ_WORK *work;
    MB2_RAINBOW_OBJ *rainbow;
    int i;
    if(mb2_RainbowObj != NULL) {
        work = modelP->hookData;
        rainbow = work->rainbow;
        if(!shadowModelDrawF) {
            PSMTXCopy(Hu3DCameraMtx, *mtx);
            GXLoadPosMtxImm(*mtx, GX_PNMTX0);
            GXSetNumTevStages(1);
            GXSetNumTexGens(1);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A2, GX_CA_RASA, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetNumChans(1);
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
            HuSprTexLoad(work->animP, 0, GX_TEXMAP0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
            GXSetZCompLoc(GX_FALSE);
            GXSetCullMode(GX_CULL_NONE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
            for(i=0, rainbow=work->rainbow; i<8; i++, rainbow++) {
                if(rainbow->validF) {
                    GXClearVtxDesc();
                    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                    GXSetArray(GX_VA_POS, rainbow->vtx, sizeof(HuVecF));
                    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                    GXSetArray(GX_VA_CLR0, rainbow->col, sizeof(GXColor));
                    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
                    GXSetArray(GX_VA_TEX0, rainbow->st, sizeof(HuVec2f));
                    GXSetTevColor(GX_TEVREG2, rainbow->color);
                    GXCallDisplayList(rainbow->dl, rainbow->dlSize);
                }
            }
        }
    }
}


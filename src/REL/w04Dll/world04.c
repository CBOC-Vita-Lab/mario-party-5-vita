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
#include "game/board/roulette.h"
#include "game/board/star.h"
#include "game/board/status.h"
#include "game/board/com.h"

#include "game/sprite.h"
#include "game/wipe.h"
#include "game/gamemes.h"
#include "game/pad.h"
#include "game/main.h"
#include "datanum/board.h"

#include "datanum/capsule.h"
#include "datanum/charmot.h"
#include "datanum/capsulechar0.h"

#include "REL/w04Dll.h"

// TODO(shared header): include/datanum/w04.h does not exist; data numbers are local.
#define W04_DATA(n) DATANUM(DATA_w04, (n))

// Masu event flags
#define MB4EV_MASU_KIHON MASU_FLAG_BIT(0)
#define MB4EV_MASU_IRUKA MASU_FLAG_BIT(4)
#define MB4EV_MASU_BLOW MASU_FLAG_BIT(6)
#define MB4EV_MASU_IRUKA_GOAL MASU_FLAG_BIT(5)
#define MB4EV_MASU_KAISOO MASU_FLAG_BIT(8)
#define MB4EV_MASU_PUKU2 MASU_FLAG_BIT(9)

#define MB4_COIN_MAX 32
#define MB4_SAKANA_GROUP_MAX 14
#define MB4_SAKANA_MAX 16
#define MB4_BUBBLE_POINT_MAX 13

typedef struct MB4SakanaInfo_s {
    HuVecF center; //0x00
    HuVecF range; //0x0C
    int num; //0x18
    int bodyF; //0x1C
    int moveMode; //0x20
} MB4_SAKANA_INFO;

typedef struct MB4Sakana_s {
    int mdlId; //0x00
    int sakanaId; //0x04
    int rand0; //0x08
    int rand1; //0x0C
    int unk10; //0x10
    int unk14; //0x14
    int unk18; //0x18
    int unk1C; //0x1C
    int unk20; //0x20
    int unk24; //0x24
    int dirF; //0x28
    int unk2C; //0x2C
    HuVecF center; //0x30
    HuVecF range; //0x3C
    HuVecF target; //0x48
    HuVecF pos; //0x54
    HuVecF dir; //0x60
    HuVecF rot; //0x6C
    HuVecF rotTarget; //0x78
    float speed; //0x84
    float scale; //0x88
    float unk8C; //0x8C
} MB4_SAKANA;

typedef struct MB4BubbleTimer_s {
    int wait; //0x00
    int num; //0x04
    int count; //0x08
} MB4_BUBBLE_TIMER;

typedef struct MB4CapBubble_s {
    MB4_BUBBLE_TIMER timer;
    int capNo;
    int mdlId;
    int loopF;
    int flag;
} MB4_CAPBUBBLE;

typedef struct MB4CapBubble2_s {
    MB4_BUBBLE_TIMER timer;
    int capNo;
    int mdlId;
    int flag;
} MB4_CAPBUBBLE2;

typedef struct MB4Work_s {
    int mapMdlId; //0x00
    int mdlId1; //0x04
    int mdlId2; //0x08
    int mdlId3; //0x0C
    int mdlId4; //0x10
    int mdlId5; //0x14
    int puku1MdlId; //0x18
    int puku2MdlId; //0x1C
    int mdlId8; //0x20
    int kaiMdlId[3]; //0x24
    int irukaMdlId[3]; //0x30
    int mdlIdF; //0x3C
    int puku2CapMdlId; //0x40
    int mdlId11; //0x44
    int mdlId12; //0x48
    int itemHookMdlId; //0x4C
    int mdlId14; //0x50
    int coinMdlId; //0x54
    int mapViewMdlId; //0x58
    MB4_BUBBLE_TIMER playerBubble[GW_PLAYER_MAX]; //0x5C
    MB4_CAPBUBBLE capBubble; //0x8C
    MB4_CAPBUBBLE2 capBubble2; //0xA8
    MB4_BUBBLE_TIMER pointBubble[MB4_BUBBLE_POINT_MAX]; //0xC0
    MB4_BUBBLE_TIMER puku2Bubble; //0x15C
    MB4_BUBBLE_TIMER irukaBubble; //0x168
    MB4_SAKANA sakana[MB4_SAKANA_GROUP_MAX][MB4_SAKANA_MAX]; //0x174
    int sakanaEffMdlId; //0x7F74
    int sakanaHookMdlId; //0x7F78
} MB4_WORK;

#define MSM_SE_BD4_07 1519 // TODO(shared header): include/msm_se.h lacks BD4 sounds
#define MSM_SE_BD4_08 1520


struct MB4Coin_s {
    int mdlId; //0x00
    int shadowMdlId; //0x04
    BOOL enableF; //0x08
    int mode; //0x0C
    float gravity; //0x10
    int maxTime; //0x14
    int time; //0x18
    HuVecF pos; //0x1C
    HuVecF rot; //0x28
    HuVecF scale; //0x34
    HuVecF srcPos; //0x40
    HuVecF dstPos; //0x4C
    HuVecF playerPos[GW_PLAYER_MAX]; //0x58
};

typedef struct MB4EffWork_s {
    int mdlId; //0x00
    int num; //0x04
    ANIMDATA *animP; //0x08
} MB4_EFF_WORK;

typedef struct MB4Coin_s MB4_COIN;

void MB4_Create(void);
void MB4_Kill(void);
static void MB4_MainObjUpdate(OMOBJ *obj);
void MB4_LightSet(void);
void MB4_LightReset(void);
void MB4Ev_MasuHatena(int playerNo);
int MB4_MasuStub(void);
int MB4Ev_MasuWalkPre(int playerNo);
int MB4Ev_MasuWalkPost(int playerNo);
void MB4Ev_Kihon(int playerNo);
void MB4Ev_Iruka(int playerNo);
void MB4Ev_Blow(int playerNo);
void MB4Ev_Kaisoo(int playerNo);
int MB4_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, int endF);
void MB4_CoinDispUpdate(int playerNo, int coinNum, int dispF);
void MB4Ev_IrukaBubbleCreate(int playerNo, HuVecF *pos);
void MB4Ev_PlayerBubbleCreate(int playerNo);
void MB4_CapsuleEffHook(int capsuleNo, int type, int mdlId, int flag1, int flag2, int flag3);
void MB4_CapsuleBubbleUpdate(void);
void MB4_MapViewHook(int enterF);
float MB4_AngleDiff(float a, float b);
float MB4_AngleLerp(float a, float b, float step);
float fn_1_C6D0(float t, float a, float b);
void MB4_ModelMtxSet(MBMODELID mdlId, Mtx *mtx);
void MB4_PlayerMtxSet(s16 playerNo, Mtx *mtx);
void MB4_ModelStub(HU3DMODEL *modelP);
s16 MB4_PathLenGet(s16 masuId, s16 len);
static s16 PathCheck(s16 masuId, s16 len);
float MB4_BezierCalc(float t, float a, float b, float c);
void MB4_BezierCalcV(float t, float *a, float *b, float *c, float *out);
void MB4_HermiteCalc(float t, float *p0Coef, float *p1Coef, float *m0Coef, float *m1Coef);
float fn_1_D3D8(float t, float p0, float p1, float p2, float p3, float d);
void MB4_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out);
float MB4_HermiteSlopeCalc(float t, float p0, float p1, float p2, float p3);
float MB4_PathNextTimeGet(float t, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d);
float fn_1_DB68(float t, float p0, float p1, float p2, float p3);
float fn_1_DC9C(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
float MB4_PathTimeGet(float time, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
void MB4_CoinInit(void);
static void MB4_CoinUpdate(OMOBJ *obj);
void MB4_CoinClose(void);
int MB4_CoinNumGet(void);
int MB4_CoinCreate(HuVecF *srcPos, HuVecF *dstPos, float gravity, int maxTime);
int MB4_CoinNearGet(HuVecF *pos, float maxDist, HuVecF *out);
void MB4_CoinEffInit(void);
static void MB4_CoinEffUpdate(OMOBJ *obj);
void MB4_CoinEffClose(void);
int MB4_CoinEffNumGet(void);
void MB4_CoinEffBlendModeSet(int blendMode);
int MB4_CoinEffCreate(HuVecF pos, HuVecF vel, GXColor color, float scale, float speed, float gravity);
void MB4_BubbleEffInit(void);
static void MB4_BubbleEffUpdate(OMOBJ *obj);
void MB4_BubbleEffClose(void);
int MB4_BubbleEffCreate(HuVecF *pos, float scale, int life);
void MB4_SakanaInit(void);
static void MB4_SakanaDraw(HU3DMODEL *modelP, Mtx *mtx);
void MB4_SakanaClose(void);
void MB4_SakanaOffsetInit(void);
void MB4_SakanaPosInit(void);
int MB4_SakanaCreate(int type);
void MB4_SakanaPosSet(int no, float x, float y, float z);
void MB4_SakanaOffsetSet(int no, float x, float y, float z);
void MB4_SakanaLenSet(int no, float len);

static HuVecF mb4ev_IrukaPath[150] = {
    { -3260.0f, 1270.0f, -1300.0f },
    { -3314.356f, 1271.492f, -1062.65f },
    { -3361.814f, 1273.071f, -823.85f },
    { -3388.625f, 1274.898f, -581.99f },
    { -3371.477f, 1277.198f, -340.12f },
    { -3256.059f, 1280.269f, -130.79f },
    { -3033.134f, 1283.817f, -40.72f },
    { -2790.326f, 1290.23f, -31.25f },
    { -2548.234f, 1301.832f, -53.07f },
    { -2308.458f, 1320.273f, -90.99f },
    { -2070.666f, 1346.434f, -136.22f },
    { -1834.738f, 1382.24f, -184.49f },
    { -1600.934f, 1430.722f, -231.97f },
    { -1370.96f, 1498.833f, -273.18f },
    { -1147.314f, 1589.2f, -304.78f },
    { -934.89f, 1705.718f, -325.48f },
    { -741.696f, 1853.108f, -334.65f },
    { -581.809f, 2035.764f, -332.87f },
    { -480.824f, 2255.409f, -322.57f },
    { -486.804f, 2495.498f, -311.0f },
    { -598.449f, 2709.599f, -304.23f },
    { -775.073f, 2875.732f, -301.08f },
    { -992.903f, 2982.424f, -300.1f },
    { -1232.546f, 3014.454f, -300.0f },
    { -1465.683f, 2951.704f, -300.0f },
    { -1656.033f, 2802.635f, -300.0f },
    { -1778.269f, 2594.038f, -300.0f },
    { -1815.438f, 2354.926f, -299.86f },
    { -1782.32f, 2114.521f, -294.42f },
    { -1709.822f, 1883.671f, -270.84f },
    { -1618.333f, 1665.055f, -216.88f },
    { -1523.15f, 1464.393f, -118.87f },
    { -1441.909f, 1295.122f, 34.65f },
    { -1388.584f, 1172.842f, 237.66f },
    { -1349.713f, 1087.342f, 461.95f },
    { -1312.542f, 1025.772f, 694.48f },
    { -1265.66f, 982.637f, 929.4f },
    { -1201.722f, 950.476f, 1162.0f },
    { -1105.723f, 927.183f, 1384.12f },
    { -972.711f, 908.887f, 1586.6f },
    { -796.223f, 896.968f, 1753.2f },
    { -590.112f, 893.179f, 1881.23f },
    { -360.732f, 900.923f, 1960.69f },
    { -120.085f, 924.624f, 1978.21f },
    { 113.211f, 965.832f, 1929.49f },
    { 319.148f, 1023.986f, 1815.44f },
    { 484.826f, 1093.805f, 1652.25f },
    { 616.838f, 1169.116f, 1462.55f },
    { 711.024f, 1247.893f, 1252.81f },
    { 766.756f, 1328.137f, 1030.28f },
    { 769.365f, 1407.251f, 801.17f },
    { 701.752f, 1479.537f, 580.68f },
    { 544.818f, 1532.557f, 404.41f },
    { 332.466f, 1562.619f, 292.21f },
    { 96.365f, 1574.154f, 238.68f },
    { -146.315f, 1569.212f, 243.78f },
    { -378.574f, 1549.254f, 309.72f },
    { -584.056f, 1516.481f, 434.1f },
    { -736.108f, 1473.498f, 618.22f },
    { -844.663f, 1430.159f, 831.18f },
    { -908.087f, 1394.138f, 1063.15f },
    { -939.29f, 1369.422f, 1303.01f },
    { -935.546f, 1363.927f, 1545.9f },
    { -895.226f, 1386.526f, 1784.3f },
    { -813.158f, 1451.029f, 2002.51f },
    { -690.757f, 1561.891f, 2180.0f },
    { -538.993f, 1703.302f, 2306.2f },
    { -371.262f, 1855.287f, 2395.01f },
    { -189.231f, 2007.481f, 2448.86f },
    { 4.733f, 2151.217f, 2478.55f },
    { 214.811f, 2273.612f, 2483.52f },
    { 443.549f, 2351.796f, 2462.75f },
    { 680.212f, 2366.325f, 2412.15f },
    { 903.84f, 2314.089f, 2333.46f },
    { 1104.036f, 2215.993f, 2236.62f },
    { 1282.182f, 2090.711f, 2128.18f },
    { 1442.264f, 1950.79f, 2009.74f },
    { 1586.667f, 1804.876f, 1878.97f },
    { 1717.743f, 1659.518f, 1734.23f },
    { 1836.777f, 1520.328f, 1573.87f },
    { 1946.517f, 1390.419f, 1399.75f },
    { 2047.897f, 1271.842f, 1212.9f },
    { 2138.134f, 1164.87f, 1013.8f },
    { 2210.653f, 1069.689f, 801.96f },
    { 2259.025f, 987.097f, 578.4f },
    { 2265.702f, 924.285f, 343.84f },
    { 2226.329f, 883.431f, 107.87f },
    { 2123.892f, 874.979f, -111.65f },
    { 1976.253f, 892.501f, -303.21f },
    { 1799.48f, 928.96f, -465.93f },
    { 1606.772f, 977.256f, -606.39f },
    { 1405.264f, 1032.899f, -731.05f },
    { 1198.579f, 1093.289f, -844.6f },
    { 988.631f, 1156.891f, -950.17f },
    { 776.504f, 1222.762f, -1049.89f },
    { 562.849f, 1290.297f, -1145.19f },
    { 347.854f, 1359.367f, -1236.29f },
    { 132.24f, 1429.172f, -1325.34f },
    { -83.754f, 1499.433f, -1413.1f },
    { -300.0f, 1570.0f, -1500.0f },
    { -3100.0f, 0.0f, 3100.0f },
    { -2979.593f, 0.0f, 3150.94f },
    { -2857.969f, 0.0f, 3198.87f },
    { -2734.079f, 0.0f, 3240.51f },
    { -2607.099f, 0.0f, 3271.3f },
    { -2477.208f, 0.0f, 3284.82f },
    { -2347.127f, 0.0f, 3273.99f },
    { -2220.47f, 0.0f, 3241.87f },
    { -2096.553f, 0.0f, 3200.2f },
    { -1972.032f, 0.0f, 3160.45f },
    { -1843.824f, 0.0f, 3136.07f },
    { -1713.658f, 0.0f, 3141.51f },
    { -1586.711f, 0.0f, 3172.19f },
    { -1462.312f, 0.0f, 3212.39f },
    { -1336.747f, 0.0f, 3248.63f },
    { -1207.468f, 0.0f, 3266.2f },
    { -1077.776f, 0.0f, 3252.24f },
    { -951.905f, 0.0f, 3217.07f },
    { -827.614f, 0.0f, 3176.52f },
    { -701.099f, 0.0f, 3144.0f },
    { -571.112f, 0.0f, 3135.13f },
    { -442.428f, 0.0f, 3156.55f },
    { -317.302f, 0.0f, 3194.31f },
    { -192.745f, 0.0f, 3234.01f },
    { -65.181f, 0.0f, 3262.05f },
    { 65.181f, 0.0f, 3262.05f },
    { 192.745f, 0.0f, 3234.01f },
    { 317.301f, 0.0f, 3194.31f },
    { 442.427f, 0.0f, 3156.55f },
    { 571.112f, 0.0f, 3135.13f },
    { 701.099f, 0.0f, 3144.0f },
    { 827.614f, 0.0f, 3176.52f },
    { 951.904f, 0.0f, 3217.07f },
    { 1077.776f, 0.0f, 3252.24f },
    { 1207.468f, 0.0f, 3266.2f },
    { 1336.746f, 0.0f, 3248.63f },
    { 1462.312f, 0.0f, 3212.39f },
    { 1586.711f, 0.0f, 3172.19f },
    { 1713.657f, 0.0f, 3141.51f },
    { 1843.823f, 0.0f, 3136.07f },
    { 1972.032f, 0.0f, 3160.45f },
    { 2096.553f, 0.0f, 3200.2f },
    { 2220.47f, 0.0f, 3241.87f },
    { 2347.126f, 0.0f, 3273.99f },
    { 2477.207f, 0.0f, 3284.82f },
    { 2607.099f, 0.0f, 3271.3f },
    { 2734.079f, 0.0f, 3240.51f },
    { 2857.969f, 0.0f, 3198.87f },
    { 2979.593f, 0.0f, 3150.94f },
    { 3100.0f, 0.0f, 3100.0f },
};
static HuVecF mb4ev_KaiPosTbl[3] = {
    { 1784.0f, 190.0f, 1017.0f },
    { 1883.0f, 190.0f, 1116.0f },
    { 1983.0f, 190.0f, 1215.0f },
};
static HuVecF mb4ev_Puku2Pos = { 2041.0f, 230.0f, 958.0f };
static MB4_SAKANA_INFO mb4ev_SakanaTbl[14] = {
    { 31.0f, 321.0f, -171.0f, 1100.0f, 100.0f, 700.0f, 3, 1, 1 },
    { -1655.0f, 721.0f, 2080.0f, 2600.0f, 500.0f, 1000.0f, 3, 0, 0 },
    { 1125.0f, 621.0f, 2080.0f, 2300.0f, 500.0f, 1000.0f, 2, 0, 0 },
    { -4540.0f, 221.0f, 591.0f, 1000.0f, 300.0f, 800.0f, 2, 1, 1 },
    { -4540.0f, 221.0f, -1091.0f, 1000.0f, 300.0f, 1000.0f, 3, 1, 1 },
    { -1523.0f, 996.0f, -1799.0f, 1500.0f, 250.0f, 600.0f, 4, 1, 1 },
    { 0.0f, 496.0f, -2027.0f, 1700.0f, 500.0f, 900.0f, 6, 1, 1 },
    { 1300.0f, 896.0f, -3027.0f, 1500.0f, 500.0f, 900.0f, 3, 1, 1 },
    { 4386.0f, 271.0f, -1000.0f, 1000.0f, 300.0f, 800.0f, 3, 1, 1 },
    { 4386.0f, 271.0f, 0.0f, 1000.0f, 300.0f, 800.0f, 2, 1, 1 },
    { -2502.0f, 996.0f, 654.0f, 2000.0f, 200.0f, 700.0f, 2, 0, 0 },
    { 2516.0f, 1200.0f, 465.0f, 1900.0f, 200.0f, 700.0f, 2, 0, 0 },
    { 202.0f, 1296.0f, -354.0f, 2000.0f, 200.0f, 700.0f, 2, 0, 0 },
    { 2502.0f, 696.0f, 1254.0f, 1000.0f, 200.0f, 700.0f, 1, 0, 0 },
};
static HuVecF mb4ev_AkariPosTbl[2] = {
    { 2537.0f, 600.0f, -423.0f },
    { 1983.0f, 600.0f, -652.0f },
};
static f32 mb4ev_AkariRotYTbl[2] = { -92.5f, 47.5f };
static HuVecF mb4ev_SKaiPosTbl[2] = {
    { 3427.0f, 1450.0f, -1786.0f },
    { 2318.0f, 1450.0f, -2245.0f },
};
static f32 mb4ev_SKaiRotYTbl[2] = { -22.5f, 157.5f };
static HuVecF mb4ev_RBokPosTbl[2] = {
    { 3100.0f, -150.0f, 2450.0f },
    { -3100.0f, -150.0f, 2450.0f },
};
static f32 mb4ev_RBokRotYTbl[2] = { 0.0f, 0.0f };
static HuVecF mb4ev_SangoOPosTbl[3] = {
    { 835.0f, -20.0f, -490.0f },
    { 3980.0f, -50.0f, 280.0f },
    { 1112.0f, 715.0f, -2113.0f },
};
static HuVecF mb4ev_SangoORotTbl[3] = {
    { 0.0f, 36.0f, 0.0f },
    { -17.0f, -160.0f, 15.0f },
    { -91.0f, -115.0f, 87.0f },
};
static HuVecF mb4ev_YaziPosTbl[7] = {
    { -735.0f, 455.0f, -1111.0f },
    { -2240.0f, 1167.0f, -972.0f },
    { -3724.0f, 1010.0f, -1010.0f },
    { -2511.0f, 515.0f, -78.0f },
    { 2810.0f, 505.0f, -75.0f },
    { 1567.0f, 555.0f, -668.0f },
    { 1340.0f, 855.0f, -1855.0f },
};
static f32 mb4ev_YaziRotTbl[7] = { 0.0f, 8.0f, -12.0f, 18.0f, -22.5f, -18.0f, -35.0f };
static HuVecF mb4ev_YaziExtPosTbl[3] = {
    { -1303.0f, 7.0f, 545.0f },
    { -3212.0f, 387.0f, 406.0f },
    { 2900.0f, 105.0f, 1153.0f },
};
static f32 mb4ev_YaziExtRotYTbl[3] = { 35.0f, -30.0f, 0.0f };
static HuVecF mb4ev_UeYaziPosTbl[1] = { { 1120.0f, 455.0f, -1100.0f } };
static f32 mb4ev_UeYaziUpRotYTbl[1] = { 10.0f };
static HuVecF mb4ev_HasigoPosTbl[4] = {
    { -3856.0f, 480.0f, -32.0f },
    { -2610.0f, 0.0f, 560.0f },
    { 2990.0f, 660.0f, -650.0f },
    { 3300.0f, 60.0f, 700.0f },
};
static HuVecF mb4ev_HasigoRotTbl[4] = {
    { -10.0f, -5.0f, 0.0f },
    { -5.0f, 30.0f, 0.0f },
    { -5.0f, 10.0f, 0.0f },
    { -5.0f, 15.0f, 0.0f },
};
static HuVecF mb4ev_Sango1PosTbl[3] = {
    { -3900.0f, 85.0f, 1190.0f },
    { -2580.0f, 953.0f, -2095.0f },
    { -904.0f, 367.0f, -1707.0f },
};
static HuVecF mb4ev_Sango1RotTbl[3] = {
    { 0.0f, 0.0f, 0.0f },
    { -60.0f, -135.0f, 54.0f },
    { -75.0f, -150.0f, 78.0f },
};
static f32 mb4ev_Sango1ScaleTbl[3] = { 1.0f, 1.0f, 0.95f };
static HuVecF mb4ev_Sango2PosTbl[2] = {
    { -609.0f, -84.0f, 174.0f },
    { -3963.0f, 397.0f, -123.0f },
};
static HuVecF mb4ev_Sango2RotTbl[2] = {
    { -16.0f, 180.0f, 0.0f },
    { 34.0f, 9.0f, -14.0f },
};
static f32 mb4ev_Sango2ScaleTbl[2] = { 1.0f, 0.7f };
static HuVecF mb4ev_Sango3PosTbl[6] = {
    { -2614.0f, -71.0f, 1954.0f },
    { -3877.0f, -56.0f, 1192.0f },
    { -2702.0f, 1002.0f, -1719.0f },
    { -1320.0f, 692.0f, -1024.0f },
    { 1570.0f, 450.0f, -1000.0f },
    { 3650.0f, 100.0f, 700.0f },
};
static HuVecF mb4ev_Sango3RotTbl[6] = {
    { 56.0f, -7.0f, -14.0f },
    { 59.0f, -47.0f, 12.0f },
    { 0.0f, 0.0f, 0.0f },
    { 87.0f, 0.0f, -158.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static HuVecF mb4ev_Sango3ScaleTbl[6] = {
    { 1.2f, 1.2f, 1.2f },
    { 1.22f, 1.34f, 1.22f },
    { 1.3f, 1.3f, 1.3f },
    { 1.15f, 1.15f, 1.15f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
};
static HuVecF mb4ev_Sango4PosTbl[4] = {
    { -2660.0f, 83.0f, 1906.0f },
    { -2600.0f, 985.0f, -1485.0f },
    { 1800.0f, 440.0f, -980.0f },
    { 3770.0f, 90.0f, 880.0f },
};
static HuVecF mb4ev_Sango4RotTbl[4] = {
    { 31.0f, -12.0f, -8.0f },
    { 9.0f, 23.0f, 0.0f },
    { 0.0f, 25.0f, 0.0f },
    { 0.0f, 36.0f, 0.0f },
};
static f32 mb4ev_Sango4ScaleTbl[4] = { 1.0f, 1.35f, 1.3f, 1.3f };
static HuVecF mb4ev_Sango5PosTbl[2] = {
    { -1407.0f, 828.0f, -1003.0f },
    { -2140.0f, 1146.0f, -1255.0f },
};
static HuVecF mb4ev_Sango5RotTbl[2] = {
    { 50.0f, -7.0f, 0.0f },
    { -76.0f, 246.0f, 67.0f },
};
static f32 mb4ev_Sango5ScaleTbl[2] = { 1.23f, 1.37f };
static HuVecF mb4ev_LeftSango5PosTbl[5] = {
    { -3900.0f, 985.0f, -1068.0f },
    { -2380.0f, -109.0f, 2013.0f },
    { 3215.0f, 80.0f, 1195.0f },
    { 3095.0f, 480.0f, 0.0f },
    { 3433.0f, 1140.0f, -1015.0f },
};
static HuVecF mb4ev_LeftSango5RotTbl[5] = {
    { 16.0f, -6.0f, 0.0f },
    { 42.0f, 9.0f, -2.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 28.0f, 0.0f },
    { 0.0f, 30.0f, 0.0f },
};
static f32 mb4ev_LeftSango5ScaleTbl[5] = { 1.17f, 1.51f, 1.5f, 1.2f, 1.3f };
static HuVecF mb4ev_Hitode1PosTbl[4] = {
    { -1452.0f, -201.0f, 2038.0f },
    { -2525.0f, 287.0f, 356.0f },
    { -2327.0f, 298.0f, 252.0f },
    { 1540.0f, -48.0f, 1900.0f },
};
static HuVecF mb4ev_Hitode1RotTbl[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 90.0f, 24.0f, 0.0f },
    { 90.0f, 31.0f, 0.0f },
    { 22.5f, -42.0f, 0.0f },
};
static f32 mb4ev_Hitode1ScaleTbl[4] = { 1.0f, 0.57f, 0.34f, 0.6f };
static HuVecF mb4ev_Hitode2PosTbl[4] = {
    { -3313.0f, 1497.0f, -929.0f },
    { -3429.0f, 1445.0f, -950.0f },
    { -3188.0f, 1445.0f, -906.0f },
    { 1760.0f, -85.0f, 2080.0f },
};
static HuVecF mb4ev_Hitode2RotTbl[4] = {
    { 90.0f, -10.0f, 0.0f },
    { 85.0f, -9.0f, 29.0f },
    { 85.0f, 9.0f, 151.0f },
    { 27.0f, 11.0f, 6.0f },
};
static f32 mb4ev_Hitode2ScaleTbl[4] = { 1.0f, 0.65f, 0.65f, 1.0f };
static HuVecF mb4ev_KaisooPosTbl[3] = {
    { -1570.0f, 455.0f, 57.0f },
    { -3071.0f, 550.0f, 44.0f },
    { -1075.0f, 1089.0f, -1404.0f },
};
static HuVecF mb4ev_KaisooRotTbl[3] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static f32 mb4ev_KaisooScaleTbl[3] = { 1.0f, 1.0f, 1.0f };
static HuVecF openingRot = { -33.0f, 0.0f, 0.0f };
static HuVecF openingOfs = { 0.0f, 500.0f, 0.0f };
static f32 openingZoom = 16000.0f;
static HuVecF mapViewRot = { -78.0f, 0.0f, 0.0f };
static HuVecF mapViewPos = { -181.0f, -123.0f, 80.0f };
static f32 mapViewZoom = 16171.0f;
static HuVecF mb4ev_BubbleEmitPosTbl[13] = {
    { 3710.0f, 240.0f, 790.0f },
    { 2870.0f, 740.0f, -160.0f },
    { 1620.0f, 700.0f, -930.0f },
    { 2500.0f, 160.0f, 900.0f },
    { 3170.0f, 300.0f, 1170.0f },
    { 1940.0f, 120.0f, 550.0f },
    { 2860.0f, 330.0f, 760.0f },
    { 1120.0f, 320.0f, 60.0f },
    { -1470.0f, 680.0f, -900.0f },
    { -2700.0f, 100.0f, 2000.0f },
    { -2780.0f, 660.0f, 1200.0f },
    { -3950.0f, 190.0f, 780.0f },
    { -2000.0f, 370.0f, 260.0f },
};
static HuVecF mb4ev_Puku2BubblePos = { -2800.0f, 300.0f, 1340.0f };
static HuVecF mb4ev_IrukaStartBubblePos = { -3320.0f, 1250.0f, -840.0f };
static HuVecF mb4ev_Puku2EmiterPos = { -2800.0f, 300.0f, 1340.0f };
static HuVecF mb4ev_MasuKihonPosTbl[2] = {
    { 3100.0f, -100.0f, 3100.0f },
    { -3100.0f, -100.0f, 3100.0f },
};
static s32 mb4ev_Puku2CapsuleTbl[9] = {1, 11, 12, 13, 15, 17, 6, 25, 36};
static HuVecF mb4ev_IrukaBubbleOfsTbl[13] = {
    { 0.0f, -10.0f, 40.0f },
    { 0.0f, -15.000001f, 35.0f },
    { 0.0f, 20.0f, 10.0f },
    { 0.0f, 50.0f, 30.000002f },
    { 0.0f, 45.0f, 20.0f },
    { 0.0f, 15.000001f, 10.0f },
    { 0.0f, 30.000002f, 30.000002f },
    { 0.0f, -10.0f, 25.0f },
    { 0.0f, 0.0f, 50.0f },
    { 0.0f, -20.0f, 65.0f },
    { 0.0f, -20.0f, 65.0f },
    { 0.0f, -20.0f, 65.0f },
    { 0.0f, -20.0f, 65.0f },
};
static f32 mb4ev_IrukaTPLvlScaleTbl[13] = { 1.1f, 1.0f, 0.8f, 1.1f, 1.2f, 0.7f, 0.9f, 0.8f, 0.7f, 1.2f, 1.1f, 1.1f, 1.3f };
static HuVecF lbl_1_data_10CC = { 0.0f, 0.0f, 0.0f };
static HuVecF lbl_1_data_10E4 = { 0.0f, 350.0f, 350.0f };
static HuVecF lbl_1_data_10F0 = { 0.0f, 10.0f, 30.000002f };
static HuVecF lbl_1_data_10FC = { 0.0f, 0.0f, 30.000002f };
static HuVecF lbl_1_data_1108 = { 0.0f, 20.0f, 40.0f };
static HuVecF lbl_1_data_1114 = { 0.0f, 20.0f, 40.0f };
static HuVecF lbl_1_data_1120 = { 0.0f, 20.0f, 40.0f };
static HuVecF lbl_1_data_112C = { 0.0f, 20.0f, 50.0f };
static HuVecF lbl_1_data_1138 = { 0.0f, 10.0f, 60.000004f };
static HuVecF lbl_1_data_1144 = { 0.0f, 20.0f, 50.0f };
static HuVecF lbl_1_data_1150 = { 0.0f, 20.0f, 50.0f };
static HuVecF lbl_1_data_115C = { 0.0f, 10.0f, 50.0f };
static HuVecF lbl_1_data_1168 = { 70.0f, 40.0f, 0.0f };
static HuVecF lbl_1_data_1174[2][2] = {
    { { -9.0f, 30.000002f, 65.0f }, { 9.0f, 30.000002f, 65.0f } },
    { { -9.0f, 30.000002f, 65.0f }, { 9.0f, 30.000002f, 65.0f } },
};

static OMOBJ *mb4_MainObj;
static OMOBJ *mb4_CoinObj;
static OMOBJ *mb4_CoinEffObj;
static OMOBJ *mb4_BubbleEffObj;
static OMOBJ *mb4_SakanaObj;
static float mb4_CoinMaxDist[3];
static s16 mb4_PathValidF;
static s16 mb4_PathLen;
static s16 mb4_PathMasuNo;
static MB4_WORK mb4_Work;


typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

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

void ObjectSetup(void)
{
    GWPartyFSet(TRUE);
    MBObjectSetup(MBNO_WORLD_4, MB4_Create, MB4_Kill);
}

#define MB4_STUB(mdlId) MB4_ModelStub(&Hu3DData[MBModelIdGet(mdlId)])

// NONMATCHING: register temp noise (mr r0 vs r4 around MBModelCreate results)
void MB4_Create(void)
{
    int mdlId;
    int i;
    int motTbl[17]; // original frame reserves 0x44 bytes here
    MB4_BUBBLE_TIMER *timerP;
    int hu3dId;
    int boardNo = MBBoardNoGet();
    HuAudSndGrpSetSet(MSM_GRP_BD4);
    MBMasuCreate(W04_DATA(0));
    mdlId = MBModelCreate(W04_DATA(0x01), NULL, FALSE);
    mb4_Work.mapMdlId = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x13), NULL, FALSE);
    mb4_Work.mdlId1 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x02), NULL, FALSE);
    mb4_Work.mdlId2 = mdlId;
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x10), NULL, FALSE);
    mb4_Work.mdlId4 = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x14), NULL, FALSE);
    mb4_Work.mdlId5 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x15), NULL, FALSE);
    mb4_Work.puku1MdlId = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x16), NULL, FALSE);
    mb4_Work.puku2MdlId = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x17), NULL, FALSE);
    mb4_Work.mdlId8 = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04_DATA(0x03), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_AkariPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_AkariRotYTbl[i], 0.0f);
        MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04_DATA(0x06), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_SKaiPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_SKaiRotYTbl[i], 0.0f);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04_DATA(0x07), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_RBokPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_RBokRotYTbl[i], 0.0f);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04_DATA(0x08), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_SangoOPosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_SangoORotTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 7; i++) {
        mdlId = MBModelCreate(W04_DATA(0x18), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_YaziPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_YaziRotTbl[i], 0.0f);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04_DATA(0x18), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_YaziExtPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, 180.0f + mb4ev_YaziExtRotYTbl[i], 0.0f);
    }
    for (i = 0; i < 1; i++) {
        mdlId = MBModelCreate(W04_DATA(0x19), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_UeYaziPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_UeYaziUpRotYTbl[i], 0.0f);
    }
    for (i = 0; i < 4; i++) {
        mdlId = MBModelCreate(W04_DATA(0x04), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_HasigoPosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_HasigoRotTbl[i]);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04_DATA(0x1E), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango1PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango1RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango1ScaleTbl[i], mb4ev_Sango1ScaleTbl[i], mb4ev_Sango1ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04_DATA(0x1F), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango2PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango2RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango2ScaleTbl[i], mb4ev_Sango2ScaleTbl[i], mb4ev_Sango2ScaleTbl[i]);
        if (i != 0) {
            MBModelLayerSet(mdlId, 1);
        }
        if (i == 0) {
            MBModelDispSet(mdlId, FALSE);
        }
    }
    for (i = 0; i < 6; i++) {
        mdlId = MBModelCreate(W04_DATA(0x20), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango3PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango3RotTbl[i]);
        MBModelScaleSetV(mdlId, &mb4ev_Sango3ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 4; i++) {
        mdlId = MBModelCreate(W04_DATA(0x21), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango4PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango4RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango4ScaleTbl[i], mb4ev_Sango4ScaleTbl[i], mb4ev_Sango4ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04_DATA(0x22), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango5PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango5RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango5ScaleTbl[i], mb4ev_Sango5ScaleTbl[i], mb4ev_Sango5ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 5; i++) {
        mdlId = MBModelCreate(W04_DATA(0x22), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_LeftSango5PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_LeftSango5RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_LeftSango5ScaleTbl[i], mb4ev_LeftSango5ScaleTbl[i], mb4ev_LeftSango5ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 4; i++) {
        mdlId = MBModelCreate(W04_DATA(0x23), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Hitode1PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Hitode1RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Hitode1ScaleTbl[i], mb4ev_Hitode1ScaleTbl[i], mb4ev_Hitode1ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 4; i++) {
        mdlId = MBModelCreate(W04_DATA(0x24), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Hitode2PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Hitode2RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Hitode2ScaleTbl[i], mb4ev_Hitode2ScaleTbl[i], mb4ev_Hitode2ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04_DATA(0x25), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_KaisooPosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_KaisooRotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_KaisooScaleTbl[i], mb4ev_KaisooScaleTbl[i], mb4ev_KaisooScaleTbl[i]);
        MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        MBModelLayerSet(mdlId, 1);
    }
    mdlId = MBModelCreate(W04_DATA(0x09), NULL, FALSE);
    mb4_Work.kaiMdlId[0] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[0]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04_DATA(0x0A), NULL, FALSE);
    mb4_Work.kaiMdlId[1] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[1]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04_DATA(0x0B), NULL, FALSE);
    mb4_Work.kaiMdlId[2] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[2]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04_DATA(0x0C), NULL, FALSE);
    mb4_Work.irukaMdlId[0] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x0D), NULL, FALSE);
    mb4_Work.irukaMdlId[1] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x0E), NULL, FALSE);
    mb4_Work.irukaMdlId[2] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x12), NULL, FALSE);
    mb4_Work.mdlIdF = mdlId;
    MBModelLayerSet(mdlId, 1);
    motTbl[0] = W04_DATA(0x29);
    motTbl[1] = W04_DATA(0x2A);
    motTbl[2] = -1;
    mdlId = MBModelCreate(W04_DATA(0x28), motTbl, FALSE);
    mb4_Work.puku2CapMdlId = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_Puku2Pos);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBModelScaleSet(mdlId, 2.0f, 2.0f, 2.0f);
    MBMotionNoSet(mdlId, 1, HU3D_MOTATTR_LOOP);
    motTbl[0] = W04_DATA(0x2C);
    motTbl[1] = W04_DATA(0x2D);
    motTbl[2] = W04_DATA(0x2E);
    motTbl[3] = -1;
    mdlId = MBModelCreate(W04_DATA(0x2B), motTbl, FALSE);
    mb4_Work.mdlId11 = mdlId;
    MBMotionNoSet(mdlId, 1, HU3D_MOTATTR_LOOP);
    hu3dId = MBModelIdGet(mdlId);
    Hu3DModelClusterAttrSet(hu3dId, 0, -0x3FFFFFFF);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mdlId, FALSE);
    motTbl[0] = W04_DATA(0x30);
    motTbl[1] = -1;
    mdlId = MBModelCreate(W04_DATA(0x2F), motTbl, FALSE);
    mb4_Work.mdlId12 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04_DATA(0x0F), NULL, FALSE);
    mb4_Work.itemHookMdlId = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 2);
    mdlId = MBModelCreate(W04_DATA(0x26), NULL, FALSE);
    mb4_Work.mdlId14 = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 1);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04_DATA(0x11), NULL, FALSE);
    mb4_Work.coinMdlId = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 1);
    mdlId = MBModelCreate(W04_DATA(0x27), NULL, FALSE);
    mb4_Work.mapViewMdlId = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MBModelLayerSet(mdlId, 1);
    MB4_BubbleEffInit();
    timerP = mb4_Work.playerBubble;
    for (i = 0; i < GW_PLAYER_MAX; i++, timerP++) {
        timerP->wait = 10.0f * (60.0f * MBCapsuleEffRandF());
        timerP->num = 5.0f + (10.0f * MBCapsuleEffRandF());
        timerP->count = frand();
    }
    timerP = &mb4_Work.capBubble.timer;
    timerP->num = 0;
    timerP->count = frand();
    mb4_Work.capBubble.capNo = -1;
    mb4_Work.capBubble.mdlId = -1;
    mb4_Work.capBubble.loopF = 0;
    mb4_Work.capBubble.flag = 0;
    timerP = &mb4_Work.capBubble2.timer;
    timerP->num = 0;
    timerP->count = frand();
    mb4_Work.capBubble2.capNo = -1;
    mb4_Work.capBubble2.mdlId = -1;
    mb4_Work.capBubble2.flag = 0;
    timerP = mb4_Work.pointBubble;
    for (i = 0; i < MB4_BUBBLE_POINT_MAX; i++, timerP++) {
        timerP->wait = 12.0f * (60.0f * MBCapsuleEffRandF());
        timerP->num = 5.0f + (10.0f * MBCapsuleEffRandF());
        timerP->count = frand();
    }
    timerP = &mb4_Work.puku2Bubble;
    timerP->wait = 12.0f * (60.0f * MBCapsuleEffRandF());
    timerP->num = 0;
    timerP->count = 0;
    timerP = &mb4_Work.irukaBubble;
    timerP->wait = 12.0f * (60.0f * MBCapsuleEffRandF());
    timerP->num = 0;
    timerP->count = 0;
    MB4_SakanaInit();
    MBCapsuleEffHookSet(MB4_CapsuleEffHook);
    MBScrollInit(W04_DATA(0x31), 20000.0f, 0.0f);
    MBLightHookSet(MB4_LightSet, MB4_LightReset);
    MBCapsuleColCreate(W04_DATA(0x32));
    MBBranchFlagSet(0xA2);
    MBMasuPathCheckHookSet(MB4_MasuPathCheck);
    HuDataDirClose(W04_DATA(0));
    MBMasuWalkPreHookSet(MB4Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB4Ev_MasuWalkPost);
    MBMasuHatenaHookSet((MASUPLAYERHOOK)MB4Ev_MasuHatena);
    mb4_MainObj = MBAddObj(32768, 0, 0, MB4_MainObjUpdate);
    MBOpeningViewSet(&openingRot, &openingOfs, openingZoom);
    MBMapViewCameraSet(&mapViewRot, &mapViewPos, mapViewZoom);
    MBMapViewHookSet(MB4_MapViewHook);
}

void MB4_Kill(void)
{
    if (mb4_MainObj != NULL) {
        mb4_MainObj = NULL;
    }
    MB4_CoinClose();
    MB4_CoinEffClose();
    MB4_BubbleEffClose();
    MB4_SakanaClose();
}

static void MB4_MainObjUpdate(OMOBJ *obj)
{
    int i;
    MB4_BUBBLE_TIMER *timerP;
    HuVecF pos;
    HuVecF scale;
    HuVecF emitPos;

    if (MBKillCheck() || mb4_MainObj == NULL) {
        omDelObj(mbObjMan, obj);
        mb4_MainObj = NULL;
        return;
    }
    timerP = &mb4_Work.playerBubble[0];
    for (i = 0; i < GW_PLAYER_MAX; i++, timerP++) {
        // ORIGINAL BUG: pos/scale are read before MBPlayerPosGet fills them (stale value from the previous
        // iteration, uninitialized on the first); the original also tests pos.y twice.
        if (pos.x == 0.0f && pos.y == 0.0f && pos.y == 0.0f) {
            continue;
        }
        if (MBPlayerMotionNoGet(i) != 10 && MBPlayerMotionNoGet(i) != 6 && MBModelDispGet(MBPlayerModelGet(i))) {
            timerP->count++;
            if (--timerP->wait <= 0 && MBPlayerAliveCheck(i)) {
                MBPlayerPosGet(i, &pos);
                MBPlayerScaleGet(i, &scale);
                if ((timerP->count & 3) == 0) {
                    if (--timerP->num > 0) {
                        MB4Ev_PlayerBubbleCreate(i);
                    } else {
                        timerP->wait = 300.0f + (5.0f * (60.0f * MBCapsuleEffRandF()));
                        timerP->num = 5.0f + (10.0f * MBCapsuleEffRandF());
                    }
                }
            }
        }
    }
    MB4_CapsuleBubbleUpdate();
    timerP = &mb4_Work.pointBubble[0];
    for (i = 0; i < MB4_BUBBLE_POINT_MAX; i++, timerP++) {
        timerP->count++;
        if (--timerP->wait <= 0 && (timerP->count & 7) == 0) {
            if (--timerP->num > 0) {
                MB4_BubbleEffCreate(&mb4ev_BubbleEmitPosTbl[i], 1.5f * (0.5f + MBCapsuleEffRandF()), (int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))));
            } else {
                timerP->wait = 300.0f + (5.0f * (60.0f * MBCapsuleEffRandF()));
                timerP->num = 5.0f + (10.0f * MBCapsuleEffRandF());
            }
        }
    }
    timerP = &mb4_Work.puku2Bubble;
    if (timerP->num > 0) {
        timerP->count++;
        if (--timerP->wait <= 0 && (timerP->count & 1) == 0) {
            if (--timerP->num > 0) {
                emitPos = mb4ev_Puku2BubblePos;
                emitPos.x -= 0.5f * (100.0f * MBCapsuleEffRandF());
                emitPos.y += 0.5f * (100.0f * MBCapsuleEffRandF());
                emitPos.z -= 0.25f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                MB4_BubbleEffCreate(&emitPos, 1.5f * (0.5f + MBCapsuleEffRandF()), (int)(120.0f * (1.0f + (0.5f * MBCapsuleEffRandF()))));
            }
        }
    }
    timerP = &mb4_Work.irukaBubble;
    if (timerP->num > 0) {
        timerP->count++;
        if (--timerP->wait <= 0 && (timerP->count & 1) == 0) {
            if (--timerP->num > 0) {
                emitPos = mb4ev_IrukaStartBubblePos;
                emitPos.x -= 100.0f * (MBCapsuleEffRandF() - 0.5f);
                emitPos.y += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                emitPos.z -= 0.2f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                MB4_BubbleEffCreate(&emitPos, 1.5f * (0.5f + MBCapsuleEffRandF()), (int)(120.0f * (1.0f + (0.5f * MBCapsuleEffRandF()))));
            }
        }
    }
    if (MBModelDispGet(mb4_Work.puku2MdlId) && MBMotionEndCheck(mb4_Work.puku2MdlId)) {
        HuAudFXEmiterPlay(MSM_SE_BD4_08, &mb4ev_Puku2BubblePos);
        MBModelAttrSet(mb4_Work.puku1MdlId, HU3D_MOTATTR_PAUSE);
        MBModelAttrSet(mb4_Work.puku2MdlId, HU3D_MOTATTR_PAUSE);
        MBModelDispSet(mb4_Work.puku2MdlId, FALSE);
    }
}

void MB4_LightSet(void)
{
    HuVecF pos;
    HuVecF dir;
    GXColor color;
    int lightNo;
    Hu3DShadowCreate(45.0f, 1000.0f, 250000.0f);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DBGColorSet(255, 255, 255);
    pos.x = -3700.0f;
    pos.y = 12000.0f;
    pos.z = 22000.0f;
    dir.x = 3700.0f;
    dir.y = -12000.0f;
    dir.z = -22000.0f;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    lightNo = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, color.r, color.g, color.b);
    Hu3DGLightInfinitytSet(lightNo);
}

void MB4_LightReset(void)
{
}

void MB4Ev_MasuHatena(int playerNo)
{
    s16 masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    if (masuP->flag & MB4EV_MASU_KIHON) {
        MB4Ev_Kihon(playerNo);
        return;
    }
    if (masuP->flag & MB4EV_MASU_IRUKA) {
        MB4Ev_Iruka(playerNo);
        return;
    }
    if (masuP->flag & MB4EV_MASU_BLOW) {
        MB4Ev_Blow(playerNo);
        return;
    }
    if (masuP->flag & MB4EV_MASU_KAISOO) {
        MB4Ev_Kaisoo(playerNo);
    }
}

int MB4_MasuStub(void)
{
    return 0;
}

int MB4Ev_MasuWalkPre(int playerNo)
{
    return 0;
}

int MB4Ev_MasuWalkPost(int playerNo)
{
    s16 masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MB4_BUBBLE_TIMER *timerP;
    if (masuP->flag & MB4EV_MASU_PUKU2) {
        MBModelAttrReset(mb4_Work.puku1MdlId, HU3D_MOTATTR_PAUSE);
        MBMotionTimeSet(mb4_Work.puku1MdlId, 0.0f);
        MBMotionSpeedSet(mb4_Work.puku1MdlId, 1.0f);
        MBModelAttrReset(mb4_Work.puku2MdlId, HU3D_MOTATTR_PAUSE);
        MBMotionTimeSet(mb4_Work.puku2MdlId, 0.0f);
        MBMotionSpeedSet(mb4_Work.puku2MdlId, 1.0f);
        MBModelDispSet(mb4_Work.puku2MdlId, TRUE);
        HuAudFXEmiterPlay(MSM_SE_BD4_07, &mb4ev_Puku2EmiterPos);
        timerP = &mb4_Work.puku2Bubble;
        timerP->wait = 3;
        timerP->num = 18;
        timerP->count = -1;
    }
    return 0;
}

// NONMATCHING: event script, stack layout not verified
void MB4Ev_Kihon(int playerNo)
{
    s16 linkTbl[10];
    HuVecF playerPos;
    HuVecF posSave;
    HuVecF tmpPos;
    HuVecF dstPos;
    HuVecF startPos;
    HuVecF endPos;
    HuVecF camPos;
    HuVecF camRot;
    HuVecF rot;
    HuVecF rotBase;
    HuVecF rotAdd;
    HuVecF guidePos;
    HuVecF surfPos;
    HuVecF scrPos;
    MASU *masuP;
    MASU *masuP2;
    s16 masuId;
    s16 nextMasuId;
    s16 masuIdNext2;
    s16 guideId;
    s16 temp;
    int coinStart;
    int motNo;
    int sideF;
    int choice;
    int i;
    int j;
    int linkNum;
    int step;
    int seNo;
    int comMasuId;
    int comLen;
    int comMasuLen;
    int levelLen;
    int stepMax;
    int sinAngle;
    float t;
    float stickY;
    float stickX;
    float rotZ;
    float posZ;
    float vel;
    float yaw;
    float val;
    float rotY;
    float len;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    coinStart = MBPlayerCoinGet(playerNo);
    MB4_CoinInit();
    MB4_CoinEffInit();
    camPos.x = 0.0f;
    camPos.y = 200.0f;
    camPos.z = 0.0f;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, &camPos, 2000.0f, -1.0f, 42);
    MBCameraMotionWait();
    motNo = MBPlayerMotionCreate(playerNo, 0x8C0062);
    MBPlayerRotateStart(playerNo, 0, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    for (i = 0; i < masuP->linkNum; i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & MASU_FLAG_BIT(1)) {
            break;
        }
    }
    if (i < masuP->linkNum) {
        nextMasuId = masuP->linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, nextMasuId, &dstPos);
    } else {
        nextMasuId = masuId;
        dstPos.x = playerPos.x;
        dstPos.y = playerPos.y;
        dstPos.z = 200.0f + playerPos.z;
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        camPos.x = playerPos.x + (t * (dstPos.x - playerPos.x));
        camPos.y = playerPos.y + (t * (dstPos.y - playerPos.y));
        camPos.z = playerPos.z + (t * (dstPos.z - playerPos.z));
        camPos.y = camPos.y + (200.0 * HuSin(180.0f * t));
        MBPlayerPosSetV(playerNo, &camPos);
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = nextMasuId;
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    masuP2 = MBMasuGet(MASU_LAYER_DEFAULT, nextMasuId);
    for (i = 0; i < masuP2->linkNum; i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP2->linkTbl[i]) & MASU_FLAG_BIT(2)) {
            sideF = 0;
            break;
        } else if (MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP2->linkTbl[i]) & MASU_FLAG_BIT(3)) {
            sideF = 1;
            break;
        }
    }
    if (i < masuP2->linkNum) {
        masuIdNext2 = masuP2->linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, masuIdNext2, &dstPos);
    } else {
        masuIdNext2 = masuId;
        dstPos.x = playerPos.x;
        dstPos.y = playerPos.y;
        dstPos.z = 200.0f + playerPos.z;
    }
    MBPlayerMotionNoShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        camPos.x = playerPos.x + (t * (dstPos.x - playerPos.x));
        camPos.y = playerPos.y + (t * (dstPos.y - playerPos.y));
        camPos.z = playerPos.z + (t * (dstPos.z - playerPos.z));
        MBPlayerPosSetV(playerNo, &camPos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    GwPlayer[playerNo].masuId = masuIdNext2;
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    MBDataAsyncWait(MBDataDirReadAsync(DATA_guide));
    guidePos = playerPos;
    if (sideF == 0) {
        guidePos.x -= 200.0f;
    } else {
        guidePos.x += 200.0f;
    }
    guidePos.y += 100.0f;
    guideId = MBGuideCreateFlag(2, &guidePos, FALSE, TRUE, TRUE, FALSE);
    MBModelLayerSet(guideId, 2);
    HuDataDirClose(DATA_guide);
    MBAudFXPlay(0x2F5);
    do {
        MBWinCreateChoice(1, 0x300000, 2, 0);
        MBTopWinAttrSet(0x10);
        if (GwPlayer[playerNo].comF) {
            for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
                if (i == masuId || !(MBMasuFlagGet(MASU_LAYER_DEFAULT, i) & MB4EV_MASU_KIHON)) {
                    continue;
                }
                break;
            }
            if (i <= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
                comMasuId = i;
            } else {
                comMasuId = masuId;
            }
            levelLen = (GwPlayer[playerNo].dif + 1) * 10;
            comLen = MB4_PathLenGet(masuId, levelLen);
            comMasuLen = MB4_PathLenGet(comMasuId, levelLen);
            if (comLen == -1 && comMasuLen == -1) {
                if (frand() & 3) {
                    MBComChoiceSetUp();
                } else {
                    MBComChoiceSetDown();
                }
            } else if (comLen != -1 && comMasuLen != -1) {
                if (comMasuLen < comLen) {
                    MBComChoiceSetUp();
                } else {
                    MBComChoiceSetDown();
                }
            } else if (comMasuLen != -1) {
                MBComChoiceSetUp();
            } else {
                MBComChoiceSetDown();
            }
        }
        MBTopWinWait();
        choice = MBWinLastChoiceGet();
        MBTopWinKill();
        if (choice == 2) {
            temp = GwPlayer[playerNo].masuId;
            GwPlayer[playerNo].masuId = masuId;
            MBScrollExec(playerNo);
            MBStatusDispSetAll(TRUE);
            GwPlayer[playerNo].masuId = temp;
        }
    } while (choice >= 2);
    if (choice == 0) {
        MB4_SakanaOffsetInit();
        MBModelDispSet(mb4_Work.mdlId14, TRUE);
        MBModelDispSet(mb4_Work.mdlId4, TRUE);
        VECSubtract(&mb4ev_MasuKihonPosTbl[1], &mb4ev_MasuKihonPosTbl[0], &startPos);
        for (i = 0; i < 20; i++) {
            VECScale(&startPos, &camPos, 0.1f + (0.8f * (i / 20.0f)));
            VECAdd(&mb4ev_MasuKihonPosTbl[0], &camPos, &camPos);
            camPos.y += 100.0f;
            camPos.z += 400.0f * (MBCapsuleEffRandF() - 0.5f);
            MB4_CoinCreate(&camPos, &camPos, 0.0f, -1);
        }
        MBWinCreate(2, 0x300001, 2);
        MBTopWinWait();
        MBTopWinKill();
        if (guideId != -1) {
            MBGuideEnd(guideId);
            guideId = -1;
        }
        if (sideF == 0) {
            startPos = mb4ev_MasuKihonPosTbl[1];
            endPos = mb4ev_MasuKihonPosTbl[0];
        } else {
            startPos = mb4ev_MasuKihonPosTbl[0];
            endPos = mb4ev_MasuKihonPosTbl[1];
        }
        MBModelPosSetV(mb4_Work.mdlId11, &startPos);
        VECSubtract(&endPos, &startPos, &camPos);
        rot.x = rot.z = 0.0f;
        rot.y = HuAtan(camPos.x, camPos.z);
        MBModelAttrReset(mb4_Work.mdlId11, HU3D_MOTATTR_PAUSE);
        MBModelRotSetV(mb4_Work.mdlId11, &rot);
        MBModelDispSet(mb4_Work.mdlId11, TRUE);
        MBModelPosSet(mb4_Work.coinMdlId, startPos.x, -200.0f, startPos.z);
        MBModelRotSetV(mb4_Work.coinMdlId, &rot);
        MBModelScaleSet(mb4_Work.coinMdlId, 2.0f, 2.0f, 2.0f);
        MBModelDispSet(mb4_Work.coinMdlId, TRUE);
        MBModelLayerSet(mb4_Work.coinMdlId, 1);
        VECSubtract(&startPos, &playerPos, &camPos);
        MBPlayerRotSet(playerNo, 0.0f, HuAtan(camPos.x, camPos.z), 0.0f);
        camPos.x = 0.0f;
        camPos.y = 200.0f;
        camPos.z = 200.0f;
        rot.x = -45.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        MBCameraModelViewSet(MBPlayerModelGet(playerNo), &rot, &camPos, 2500.0f, -1.0f, 21);
        MBCameraMotionWait();
        MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        startPos.y += 30.000002f;
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            camPos.x = playerPos.x + (t * (startPos.x - playerPos.x));
            camPos.y = playerPos.y + (t * (startPos.y - playerPos.y));
            camPos.z = playerPos.z + (t * (startPos.z - playerPos.z));
            camPos.y = camPos.y + (200.0 * HuSin(180.0f * t));
            MBPlayerPosSetV(playerNo, &camPos);
            HuPrcVSleep();
        }
        if (motNo != -1) {
            MBPlayerMotionNoShiftSet(playerNo, motNo, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        }
        for (i = 0; i <= 8; i++) {
            t = i * 0.125f;
            if (sideF == 0) {
                MBPlayerRotSet(playerNo, 0.0f, 90.0f * t, 0.0f);
            } else {
                MBPlayerRotSet(playerNo, 0.0f, 90.0f * -t, 0.0f);
            }
            HuPrcVSleep();
        }
        posZ = 0.0f;
        vel = 0.0f;
        MBWinCreateHelp(0x300002);
        seNo = HuAudFXPlay(0x5E9);
        VECSubtract(&endPos, &startPos, &camPos);
        rot.x = rot.z = 0.0f;
        rot.y = HuAtan(camPos.x, camPos.z);
        rotBase = rot;
        rotAdd.x = rotAdd.y = rotAdd.z = 0.0f;
        len = VECMag(&camPos);
        stepMax = len / 5.0f;
        sinAngle = 0;
        for (step = 0; step <= stepMax; step++) {
            t = (float)step / (float)stepMax;
            stickX = MBPadStkXGet(GwPlayer[playerNo].padNo);
            stickY = MBPadStkYGet(GwPlayer[playerNo].padNo);
            vel *= 0.98f;
            if (t <= 0.9f) {
                if (!GwPlayer[playerNo].comF) {
                    if (stickY > 8.0f) {
                        vel += 0.00015f * stickY;
                    } else if (stickY < 8.0f) {
                        vel += 0.00015f * stickY;
                    }
                } else if (MB4_CoinNearGet(&surfPos, 200.0f * (GwPlayer[playerNo].dif + 2), &camPos) && fabs(camPos.z - surfPos.z) > (20.0f * (5 - GwPlayer[playerNo].dif))) {
                    if (camPos.z < surfPos.z) {
                        vel += 0.0018000001f;
                    } else if (camPos.z > surfPos.z) {
                        vel -= 0.0018000001f;
                    }
                }
                if (vel > 0.02f) {
                    vel = 0.02f;
                } else if (vel < -0.02f) {
                    vel = -0.02f;
                }
                posZ += 0.75f * vel;
                if (posZ > 1.0f) {
                    posZ = 1.0f;
                } else if (posZ < -1.0f) {
                    posZ = -1.0f;
                }
            } else {
                posZ *= 0.98f;
                vel *= 0.98f;
            }
            VECSubtract(&endPos, &startPos, &camPos);
            VECScale(&camPos, &camPos, t);
            VECAdd(&startPos, &camPos, &surfPos);
            surfPos.z -= 200.0f * posZ;
            surfPos.y = surfPos.y + (0.15f * (100.0 * HuSin(sinAngle)));
            sinAngle += 3;
            if (t < 0.9f) {
                if (sideF == 0) {
                    rotAdd.y = MB4_AngleLerp(1000.0f * vel, rotAdd.y, 0.5f);
                } else {
                    rotAdd.y = MB4_AngleLerp(-(1000.0f * vel), rotAdd.y, 0.5f);
                }
            } else {
                rotAdd.y = MB4_AngleLerp(0.0f, rotAdd.y, 0.5f);
            }
            rot.x = rotBase.x + rotAdd.x;
            rot.y = rotBase.y + rotAdd.y;
            rot.z = rotBase.z + rotAdd.z;
            MBModelPosSetV(mb4_Work.mdlId11, &surfPos);
            MBModelRotSetV(mb4_Work.mdlId11, &rot);
            MBModelPosSet(mb4_Work.coinMdlId, surfPos.x, -200.0f, surfPos.z);
            MBModelRotSetV(mb4_Work.coinMdlId, &rot);
            camPos.x = surfPos.x;
            camPos.y = surfPos.y;
            camPos.z = surfPos.z;
            camPos.y += 30.000002f;
            MBPlayerPosSetV(playerNo, &camPos);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBTopWinKill();
        if (seNo != -1) {
            HuAudFXStop(seNo);
        }
        seNo = -1;
        MB4_SakanaPosInit();
        rot.x = -33.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        camPos.x = 0.0f;
        camPos.y = 200.0f;
        camPos.z = 0.0f;
        MBCameraModelViewSet(MBPlayerModelGet(playerNo), &rot, &camPos, 2000.0f, -1.0f, 21);
        if (sideF == 0) {
            for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
                if (MBMasuFlagGet(MASU_LAYER_DEFAULT, i) & MASU_FLAG_BIT(3)) {
                    break;
                }
            }
        } else {
            for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
                if (MBMasuFlagGet(MASU_LAYER_DEFAULT, i) & MASU_FLAG_BIT(2)) {
                    break;
                }
            }
        }
        if (i > MBMasuNumGet(MASU_LAYER_DEFAULT)) {
            i = masuId;
        }
        MBMasuPosGet(MASU_LAYER_DEFAULT, i, &dstPos);
        MBPlayerPosGet(playerNo, &playerPos);
        VECSubtract(&dstPos, &playerPos, &camPos);
        MBPlayerRotSet(playerNo, 0.0f, HuAtan(camPos.x, camPos.z), 0.0f);
        MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        for (j = 0; j <= 8; j++) {
            t = j * 0.125f;
            if (sideF == 0) {
                MBPlayerRotSet(playerNo, 0.0f, 90.0f + (90.0f * t), 0.0f);
            } else {
                MBPlayerRotSet(playerNo, 0.0f, -90.0f - (90.0f * t), 0.0f);
            }
            HuPrcVSleep();
        }
        for (j = 0; j <= 30.0f; j++) {
            t = j / 30.0f;
            camPos.x = playerPos.x + (t * (dstPos.x - playerPos.x));
            camPos.y = playerPos.y + (t * (dstPos.y - playerPos.y));
            camPos.z = playerPos.z + (t * (dstPos.z - playerPos.z));
            camPos.y = camPos.y + (200.0 * HuSin(180.0f * t));
            MBPlayerPosSetV(playerNo, &camPos);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        GwPlayer[playerNo].masuId = i;
        MBPlayerPosGet(playerNo, &playerPos);
        posSave = playerPos;
        MBCameraMotionWait();
        HuPrcSleep(30);
        MBModelDispSet(mb4_Work.mdlId11, FALSE);
        MBModelDispSet(mb4_Work.coinMdlId, FALSE);
        MBModelAttrSet(mb4_Work.mdlId11, HU3D_MOTATTR_PAUSE);
    }
    if (guideId != -1) {
        MBGuideEnd(guideId);
        guideId = -1;
    }
    MBModelDispSet(mb4_Work.mdlId14, FALSE);
    MBModelDispSet(mb4_Work.mdlId4, FALSE);
    masuId = GwPlayer[playerNo].masuId;
    MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    MBPlayerRotateStart(playerNo, 180, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    linkNum = MBMasuLinkTblGet(MASU_LAYER_DEFAULT, masuId, linkTbl);
    for (i = 0; i < linkNum; i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, linkTbl[i]) & MASU_FLAG_BIT(1)) {
            break;
        }
    }
    if (i < linkNum) {
        nextMasuId = linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, nextMasuId, &dstPos);
    } else {
        nextMasuId = masuId;
        dstPos.x = playerPos.x;
        dstPos.y = playerPos.y;
        dstPos.z = playerPos.z - 200.0f;
    }
    MBPlayerMotionNoShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        camPos.x = playerPos.x + (t * (dstPos.x - playerPos.x));
        camPos.y = playerPos.y + (t * (dstPos.y - playerPos.y));
        camPos.z = playerPos.z + (t * (dstPos.z - playerPos.z));
        MBPlayerPosSetV(playerNo, &camPos);
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = nextMasuId;
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    linkNum = MBMasuLinkTblGet(MASU_LAYER_DEFAULT, nextMasuId, linkTbl);
    for (i = 0; i < linkNum; i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, linkTbl[i]) & MB4EV_MASU_KIHON) {
            break;
        }
    }
    if (i < linkNum) {
        masuIdNext2 = linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, masuIdNext2, &dstPos);
    } else {
        masuIdNext2 = masuId;
        dstPos.x = playerPos.x;
        dstPos.y = playerPos.y;
        dstPos.z = playerPos.z - 200.0f;
    }
    MBPlayerPosFixEvent(playerNo, masuIdNext2, FALSE);
    MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        camPos.x = playerPos.x + (t * (dstPos.x - playerPos.x));
        camPos.y = playerPos.y + (t * (dstPos.y - playerPos.y));
        camPos.z = playerPos.z + (t * (dstPos.z - playerPos.z));
        camPos.y = camPos.y + (200.0 * HuSin(180.0f * t));
        MBPlayerPosSetV(playerNo, &camPos);
        HuPrcVSleep();
    }
    GwPlayer[playerNo].masuId = masuIdNext2;
    MBPlayerPosGet(playerNo, &playerPos);
    posSave = playerPos;
    if (choice == 0) {
        MB4_CoinDispUpdate(playerNo, MBPlayerCoinGet(playerNo) - coinStart, 20);
    }
    if (motNo != -1) {
        MBPlayerMotionKill(playerNo, motNo);
    }
    MB4_CoinClose();
    MB4_CoinEffClose();
}

// NONMATCHING: event script, stack layout not verified
void MB4Ev_Iruka(int playerNo)
{
    Mtx mtx;
    HuVecF playerPos;
    HuVecF startPos;
    HuVecF goalPos;
    HuVecF tmp;
    HuVecF splinePos;
    HuVecF rideOfs;
    HuVecF rot;
    HuVecF rotTarget;
    HuVecF rotPrev;
    HuVecF rotSeg;
    HuVecF rotStart;
    HuVecF segA;
    HuVecF segB;
    MASU *masuP;
    volatile int motLand;
    volatile int motRide;
    volatile int motJump;
    s16 masuId;
    int goalMasuId;
    int i;
    int j;
    int k;
    int phase;
    int phaseTime;
    int flipF;
    int seNo;
    int p0;
    volatile int p1;
    int p2;
    int p3;
    int stepNum;
    float t;
    float len;
    double diffYaw;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    motJump = MBPlayerMotionCreate(playerNo, 0x8C003F);
    motRide = MBPlayerMotionCreate(playerNo, 0x8C0062);
    motLand = MBPlayerMotionCreate(playerNo, 0x8C002B);
    for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, i) & MB4EV_MASU_IRUKA_GOAL) {
            break;
        }
    }
    if (i > MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        i = masuId;
    }
    goalMasuId = i;
    MBMasuPosGet(MASU_LAYER_DEFAULT, goalMasuId, &goalPos);
    MBModelAttrReset(mb4_Work.mdlId12, HU3D_MOTATTR_PAUSE);
    MBModelPosSetV(mb4_Work.mdlId12, &mb4ev_IrukaPath[0]);
    MBMotionNoSet(mb4_Work.mdlId12, 1, HU3D_MOTATTR_LOOP);
    MBModelDispSet(mb4_Work.mdlId12, TRUE);
    MBCameraModelViewSet(mb4_Work.mdlId12, NULL, NULL, 2000.0f, -1.0f, 63);
    HuPrcSleep(48);
    MBModelAttrReset(mb4_Work.mdlId8, HU3D_MOTATTR_PAUSE);
    MBMotionTimeSet(mb4_Work.mdlId8, 0.0f);
    MBMotionSpeedSet(mb4_Work.mdlId8, 1.0f);
    mb4_Work.irukaBubble.wait = 0;
    mb4_Work.irukaBubble.num = 30;
    mb4_Work.irukaBubble.count = -1;
    MBCameraMotionWait();
    VECSubtract(&mb4ev_IrukaPath[1], &mb4ev_IrukaPath[0], &tmp);
    len = HuMagXZVecF(&tmp);
    rot.x = HuAtan(len, tmp.y) - 90.0f;
    rot.y = HuAtan(tmp.x, tmp.z);
    rot.z = 0.0f;
    rotTarget = rot;
    rotPrev = rotTarget;
    flipF = 0;
    phase = 0;
    for (i = 0; i < 99; i++) {
        segA = mb4ev_IrukaPath[i];
        segB = mb4ev_IrukaPath[i + 1];
        p0 = i - 1;
        p1 = i;
        p2 = i + 1;
        p3 = i + 2;
        if (p0 < 0) {
            p0 = i;
        }
        if (p2 > 99) {
            p2 = 99;
        }
        if (p3 > 99) {
            p3 = 99;
        }
        if (i != 0) {
            rotStart = rotSeg;
        } else {
            rotStart = rot;
        }
        VECSubtract(&segB, &segA, &tmp);
        rotSeg.y = HuAtan(tmp.x, tmp.z);
        len = HuMagXZVecF(&tmp);
        rotSeg.x = HuAtan(len, tmp.y) - 90.0f;
        rotSeg.z = 0.0f;
        if (flipF) {
            rotSeg.y += 180.0f;
            if (rotSeg.y > 180.0f) {
                rotSeg.y -= 360.0f;
            }
            if (rotSeg.x == 0.0f) {
                rotSeg.x = 180.0f;
            } else if (rotSeg.x > 0.0f) {
                rotSeg.x = 180.0f - rotSeg.x;
            } else {
                rotSeg.x = -180.0f - rotSeg.x;
            }
        }
        diffYaw = fabs(MB4_AngleDiff(rotPrev.y, rotSeg.y));
        if (diffYaw > 90.0) {
            flipF ^= 1;
            if (flipF) {
                rotSeg.y += 180.0f;
                if (rotSeg.y > 180.0f) {
                    rotSeg.y -= 360.0f;
                }
                if (rotSeg.x == 0.0f) {
                    rotSeg.x = 180.0f;
                } else if (rotSeg.x > 0.0f) {
                    rotSeg.x = 180.0f - rotSeg.x;
                } else {
                    rotSeg.x = -180.0f - rotSeg.x;
                }
            } else {
                VECSubtract(&segB, &segA, &tmp);
                rotSeg.y = HuAtan(tmp.x, tmp.z);
                len = HuMagXZVecF(&tmp);
                rotSeg.x = HuAtan(len, tmp.y) - 90.0f;
                rotSeg.z = 0.0f;
            }
        }
        VECSubtract(&segB, &segA, &tmp);
        stepNum = MB4_PathNextTimeGet(1.0f, &mb4ev_IrukaPath[p0], &mb4ev_IrukaPath[p1], &mb4ev_IrukaPath[p2], &mb4ev_IrukaPath[p3]) / 30.000002f;
        for (j = 1; j <= stepNum; j++) {
            t = (float)j / (float)stepNum;
            MB4_HermiteCalcV(t, &mb4ev_IrukaPath[p0], &mb4ev_IrukaPath[p1], &mb4ev_IrukaPath[p2], &mb4ev_IrukaPath[p3], &splinePos);
            rotTarget.x = fn_1_C6D0(t, rotStart.x, rotSeg.x);
            rotTarget.y = fn_1_C6D0(t, rotStart.y, rotSeg.y);
            rotTarget.z = 0.0f;
            rot.x = MB4_AngleLerp(rotTarget.x, rot.x, 2.5f);
            rot.y = MB4_AngleLerp(rotTarget.y, rot.y, 2.5f);
            rot.z = MB4_AngleLerp(rotTarget.z, rot.z, 2.5f);
            MBModelPosSetV(mb4_Work.mdlId12, &splinePos);
            MBModelRotSetV(mb4_Work.mdlId12, &rot);
            MTXIdentity(mtx);
            mtxRotCat(mtx, rot.x, rot.y, rot.z);
            rideOfs.x = 0.0f;
            rideOfs.y = 30.000002f;
            rideOfs.z = 10.0f;
            MTXMultVec(mtx, &rideOfs, &rideOfs);
            VECAdd(&rideOfs, &splinePos, &rideOfs);
            switch (phase) {
                case 4:
                    break;
                case 0:
                    if (i >= 1) {
                        HuAudFXPlay(0x5F1);
                        MBPlayerMotionNoShiftSet(playerNo, motJump, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                        MBPlayerPosGet(playerNo, &playerPos);
                        startPos = playerPos;
                        phase++;
                        phaseTime = 0;
                    }
                    break;
                case 1:
                    phaseTime++;
                    t = phaseTime / 24.0f;
                    VECSubtract(&rideOfs, &startPos, &tmp);
                    VECScale(&tmp, &tmp, t);
                    tmp.y = tmp.y + (200.0 * HuSin(180.0f * t));
                    VECAdd(&startPos, &tmp, &tmp);
                    MBPlayerPosSetV(playerNo, &tmp);
                    MBPlayerRotSet(playerNo, 0.0f, 360.0f * -t, 0.0f);
                    if (t >= 1.0f) {
                        seNo = HuAudFXPlay(0x5EA);
                        MBPlayerPosFixEvent(playerNo, goalMasuId, FALSE);
                        MBPlayerMotionNoShiftSet(playerNo, motRide, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        MBPlayerPosSetV(playerNo, &rideOfs);
                        phase++;
                        phaseTime = 0;
                    }
                    break;
                case 2:
                    MBPlayerPosSetV(playerNo, &rideOfs);
                    MBPlayerRotSetV(playerNo, &rot);
                    if (i >= 84) {
                        MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, NULL, 2000.0f, -1.0f, 21);
                        MBPlayerMotionNoShiftSet(playerNo, motLand, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                        MBPlayerPosGet(playerNo, &playerPos);
                        startPos = playerPos;
                        phase++;
                        phaseTime = 0;
                    }
                    break;
                case 3:
                    phaseTime++;
                    t = phaseTime / 30.0f;
                    VECSubtract(&goalPos, &startPos, &tmp);
                    VECScale(&tmp, &tmp, t);
                    tmp.y = tmp.y + (200.0 * HuSin(180.0f * t));
                    VECAdd(&startPos, &tmp, &tmp);
                    MBPlayerPosSetV(playerNo, &tmp);
                    MBPlayerRotSet(playerNo, 360.0f * t, 0.0f, 0.0f);
                    if (t >= 1.0f) {
                        if (seNo != -1) {
                            HuAudFXStop(seNo);
                        }
                        seNo = -1;
                        MBPlayerMotionNoShiftSet(playerNo, 6, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        MBPlayerPosSetV(playerNo, &goalPos);
                        phase++;
                        phaseTime = 0;
                    }
                    break;
            }
            if (phase >= 1 && phase <= 3) {
                for (k = 0; k < 3; k++) {
                    tmp.x = 50.0f * (MBCapsuleEffRandF() - 0.5f);
                    tmp.y = 50.0f * (MBCapsuleEffRandF() - 0.5f);
                    tmp.z = 50.0f * (MBCapsuleEffRandF() - 0.5f);
                    MB4Ev_IrukaBubbleCreate(playerNo, &tmp);
                }
            }
            HuPrcVSleep();
        }
        rotPrev = rotSeg;
    }
    MBPlayerPosSetV(playerNo, &goalPos);
    MBPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    GwPlayer[playerNo].masuId = goalMasuId;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    MBModelAttrSet(mb4_Work.mdlId12, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mb4_Work.mdlId12, FALSE);
    HuPrcSleep(60);
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, goalMasuId);
    for (i = 0; i < masuP->linkNum; i++) {
        if (!(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & MBBranchFlagGet())) {
            break;
        }
    }
    if (i < masuP->linkNum) {
        goalMasuId = masuP->linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, goalMasuId, &playerPos);
        MBPlayerPosGet(playerNo, &startPos);
    } else {
        MBPlayerPosGet(playerNo, &startPos);
        playerPos.x = startPos.x;
        playerPos.y = startPos.y;
        playerPos.z = startPos.z;
    }
    VECSubtract(&playerPos, &startPos, &tmp);
    MBPlayerRotateStart(playerNo, HuAtan(tmp.x, tmp.z), 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerPosFixPlayer(playerNo, goalMasuId, FALSE);
    MBPlayerMotionNoShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    for (i = 0; i <= 30.0f; i++) {
        t = i / 30.0f;
        tmp.x = startPos.x + (t * (playerPos.x - startPos.x));
        tmp.y = startPos.y + (t * (playerPos.y - startPos.y));
        tmp.z = startPos.z + (t * (playerPos.z - startPos.z));
        MBPlayerPosSetV(playerNo, &tmp);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    GwPlayer[playerNo].masuId = goalMasuId;
    MBModelAttrSet(mb4_Work.mdlId8, HU3D_MOTATTR_PAUSE);
    MBMotionTimeSet(mb4_Work.mdlId8, 0.0f);
    MBMotionSpeedSet(mb4_Work.mdlId8, 0.0f);
    if (motJump != -1) {
        MBPlayerMotionKill(playerNo, motJump);
    }
    if (motRide != -1) {
        MBPlayerMotionKill(playerNo, motRide);
    }
    if (motLand != -1) {
        MBPlayerMotionKill(playerNo, motLand);
    }
}

// NONMATCHING: event script, stack layout not verified
void MB4Ev_Blow(int playerNo)
{
    Mtx mtx;
    s16 linkTbl[MASU_LINK_MAX];
    HuVecF playerPos;
    HuVecF startPos;
    HuVecF masuPos;
    HuVecF camPos;
    HuVecF midPos;
    HuVecF goalPos;
    HuVecF rot;
    MASU *masuP;
    s16 masuId;
    int nextMasuId;
    s16 targetMasuId;
    int choice;
    int i;
    s16 linkNum;
    int seNo;
    int randF;
    u32 branchFlag;
    float t;
    float speed;
    // ORIGINAL: these three live on the stack in the original build (kept volatile to match the frame)
    volatile int motLand;
    volatile int motBlow;
    volatile s16 tmpMasuId;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    motBlow = MBPlayerMotionCreate(playerNo, 0x8C003E);
    motLand = MBPlayerMotionCreate(playerNo, 0x8C002B);
    camPos.x = 0.0f;
    camPos.y = 200.0f;
    camPos.z = 0.0f;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, &camPos, 2000.0f, -1.0f, 42);
    MBCameraMotionWait();
    for (i = 0; i < masuP->linkNum; i++) {
        if (MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & MASU_FLAG_BIT(7)) {
            break;
        }
    }
    if (i < masuP->linkNum) {
        nextMasuId = masuP->linkTbl[i];
        MBMasuPosGet(MASU_LAYER_DEFAULT, nextMasuId, &masuPos);
    } else {
        nextMasuId = masuId;
        masuPos.x = playerPos.x - 200.0f;
        masuPos.y = playerPos.y;
        masuPos.z = 200.0f + playerPos.z;
    }
    VECSubtract(&masuPos, &playerPos, &camPos);
    MBPlayerRotateStart(playerNo, HuAtan(camPos.x, camPos.z), 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBAudFXPlay(0x2F5);
    MBWinCreateChoice(2, 0x300003, 2, 0);
    MBTopWinAttrReset(0x10);
    if (GwPlayer[playerNo].comF) {
        if (MBMasuPathTypeLenGet(masuId, 5) > 10) {
            MBComChoiceSetLeft();
        } else {
            MBComChoiceSetRight();
        }
    }
    MBTopWinWait();
    choice = MBWinLastChoiceGet();
    MBTopWinKill();
    if (choice == 0) {
        MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            camPos.x = playerPos.x + (t * (masuPos.x - playerPos.x));
            camPos.y = playerPos.y + (t * (masuPos.y - playerPos.y));
            camPos.z = playerPos.z + (t * (masuPos.z - playerPos.z));
            camPos.y = camPos.y + (200.0 * HuSin(180.0f * t));
            MBPlayerPosSetV(playerNo, &camPos);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        MBPlayerPosGet(playerNo, &playerPos);
        startPos = playerPos;
        camPos.x = 0.0f;
        camPos.y = 200.0f;
        camPos.z = 0.0f;
        MBCameraMasuViewSet(nextMasuId, NULL, &camPos, 3000.0f, -1.0f, 21);
        HuPrcSleep(60);
        MBPlayerMotionNoShiftSet(playerNo, motBlow, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        do {
            do {
                HuPrcVSleep();
            } while (!MBPlayerMotionEndCheck(playerNo));
        } while (Hu3DMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
        MBCameraQuakeSet(60, 50.0f);
        seNo = HuAudFXPlay(0x5EB);
        HuPrcSleep(60);
        if (seNo != -1) {
            HuAudFXStop(seNo);
            seNo = -1;
        }
        seNo = HuAudFXPlay(0x5EC);
        MBPlayerMotionNoShiftSet(playerNo, motLand, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
            if (MBMasuTypeGet(MASU_LAYER_DEFAULT, i) == MASU_TYPE_STAR) {
                break;
            }
        }
        if (i > MBMasuNumGet(MASU_LAYER_DEFAULT)) {
            i = masuId;
        }
        masuId = i;
        if (MBCapsuleEffRandF() < 0.65f) {
            randF = 1;
        } else {
            randF = 0;
        }
        while (1) {
            if (randF) {
                linkNum = MBMasuLinkTblGet(MASU_LAYER_DEFAULT, masuId, linkTbl);
            } else {
                masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
                linkNum = masuP->linkNum;
                for (i = 0; i < linkNum; i++) {
                    linkTbl[i] = masuP->linkTbl[i];
                }
            }
            if (linkNum > 0) {
                for (i = 0; i < linkNum; i++) {
                    branchFlag = MBBranchFlagGet();
                    if (!(MBMasuFlagGet(MASU_LAYER_DEFAULT, linkTbl[i]) & branchFlag)) {
                        break;
                    }
                }
                if (i < linkNum) {
                    targetMasuId = linkTbl[i];
                } else {
                    targetMasuId = masuId;
                }
            } else {
                targetMasuId = masuId;
            }
            if (masuId != targetMasuId && MBMasuTypeGet(MASU_LAYER_DEFAULT, targetMasuId) == MASU_TYPE_NONE) {
                masuId = targetMasuId;
                continue;
            }
            break;
        }
        MBPlayerPosFixEvent(playerNo, targetMasuId, FALSE);
        MBMasuPosGet(MASU_LAYER_DEFAULT, targetMasuId, &goalPos);
        VECSubtract(&goalPos, &playerPos, &camPos);
        VECScale(&camPos, &camPos, 0.5f);
        VECAdd(&playerPos, &camPos, &midPos);
        if (playerPos.y > goalPos.y) {
            midPos.y = 5000.0f + playerPos.y + VECMag(&camPos);
        } else {
            midPos.y = 5000.0f + goalPos.y + VECMag(&camPos);
        }
        MBPlayerPosGet(playerNo, &camPos);
        MBModelPosSetV(mb4_Work.itemHookMdlId, &camPos);
        MBModelDispSet(mb4_Work.itemHookMdlId, TRUE);
        MBMotionTimeSet(mb4_Work.itemHookMdlId, 0.0f);
        MBModelAttrSet(mb4_Work.itemHookMdlId, HU3D_MOTATTR_LOOP);
        MBModelAlphaSet(mb4_Work.itemHookMdlId, 0);
        MBModelScaleSet(mb4_Work.itemHookMdlId, 0.0f, 0.0f, 0.0f);
        HuPrcVSleep();
        tmpMasuId = 0;
        MBPlayerPosGet(playerNo, &playerPos);
        playerPos = camPos;
        MBPlayerRotGet(playerNo, &rot);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            MBModelAlphaSet(mb4_Work.itemHookMdlId, (u8)(int)(255.0f * t));
            MBModelScaleSet(mb4_Work.itemHookMdlId, t, 0.5f * t, t);
            Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.itemHookMdlId), "i_hook", mtx);
            playerPos.x = mtx[0][3];
            playerPos.y = mtx[1][3];
            playerPos.z = mtx[2][3];
            rot.y += 10.0f;
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, rot.y, 0.0f);
            HuPrcVSleep();
        }
        for (i = 0; i <= 60.0f; i++) {
            speed = 0.5 + (0.05f * HuSin(720.0f * (i / 60.0f)));
            MBModelAlphaSet(mb4_Work.itemHookMdlId, 255);
            MBModelScaleSet(mb4_Work.itemHookMdlId, 1.0f, speed, 1.0f);
            Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.itemHookMdlId), "i_hook", mtx);
            playerPos.x = mtx[0][3];
            playerPos.y = mtx[1][3];
            playerPos.z = mtx[2][3];
            rot.y += 10.0f;
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, rot.y, 0.0f);
            HuPrcVSleep();
        }
        omVibrate(playerNo, 12, 4, 2);
        if (seNo != -1) {
            HuAudFXFadeOut(seNo, 1000);
            seNo = -1;
        }
        seNo = HuAudFXPlay(0x5ED);
        camPos = playerPos;
        for (i = 0; i <= 21.0f; i++) {
            MBModelScaleSet(mb4_Work.itemHookMdlId, 1.0f, 0.5f + (i / 21.0f), 1.0f);
            Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.itemHookMdlId), "i_hook", mtx);
            playerPos.x = mtx[0][3];
            playerPos.y = mtx[1][3];
            playerPos.z = mtx[2][3];
            rot.y += 10.0f;
            speed = playerPos.y - camPos.y; // dead store in the original (speed is reset to 35.0f later)
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, rot.y, 0.0f);
            camPos = playerPos;
            HuPrcVSleep();
        }
        if (seNo != -1) {
            HuAudFXFadeOut(seNo, 1000);
            seNo = -1;
        }
        WipeColorSet(255, 255, 255);
        WipeCreate(2, 0x81, 1);
        WipeWait();
        MBModelDispSet(mb4_Work.itemHookMdlId, FALSE);
        GwPlayer[playerNo].masuId = targetMasuId;
        MBPlayerPosFixEvent(playerNo, targetMasuId, TRUE);
        MBPlayerMotionSpeedSet(playerNo, 0.0f);
        MBCameraSkipSet(FALSE);
        camPos.x = 0.0f;
        camPos.y = 200.0f;
        camPos.z = 0.0f;
        MBCameraMasuViewSet(targetMasuId, NULL, &camPos, -1.0f, -1.0f, 1);
        MBCameraMotionWait();
        MBCameraSkipSet(TRUE);
        WipeCreate(1, 0x81, 30);
        startPos.x = goalPos.x;
        startPos.y = goalPos.y;
        startPos.z = goalPos.z;
        startPos.y += 3000.0f;
        midPos.x = goalPos.x;
        midPos.y = goalPos.y;
        midPos.z = goalPos.z;
        midPos.y += 1500.0f;
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            MB4_BezierCalcV(0.5f + (0.5f * t), &startPos.x, &midPos.x, &goalPos.x, &playerPos.x);
            MB4_BezierCalcV((0.5f + (0.5f * t)) - 0.01f, &startPos.x, &midPos.x, &goalPos.x, &camPos.x);
            VECSubtract(&camPos, &playerPos, &camPos);
            rot.x = rot.y = rot.z = 0.0f;
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 6, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        MTXIdentity(mtx);
        MB4_PlayerMtxSet(playerNo, &mtx);
        playerPos = goalPos;
        rot.x = rot.y = rot.z = 0.0f;
        speed = 35.0f;
        do {
            do {
                HuPrcVSleep();
                playerPos.y += speed;
                speed -= 1.6333334f;
                MBPlayerPosSetV(playerNo, &playerPos);
                MBPlayerRotSetV(playerNo, &rot);
            } while (playerPos.y > goalPos.y);
        } while (speed >= 0.0f);
        MBPlayerPosSetV(playerNo, &goalPos);
        MBPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
        HuPrcSleep(60);
        MBPlayerMotionSpeedSet(playerNo, 1.0f);
        MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        camPos.x = 0.0f;
        camPos.y = 200.0f;
        camPos.z = 0.0f;
        MBCameraMasuViewSet(targetMasuId, NULL, &camPos, 1500.0f, -1.0f, 42);
        MBCameraMotionWait();
    }
    if (motBlow != -1) {
        MBPlayerMotionKill(playerNo, motBlow);
    }
    if (motLand != -1) {
        MBPlayerMotionKill(playerNo, motLand);
    }
}

// NONMATCHING: event script, stack layout not verified
void MB4Ev_Kaisoo(int playerNo)
{
    HuVecF playerPos;
    HuVecF startPos;
    HuVecF camRot;
    HuVecF camOfs;
    HuVecF pos;
    HuVecF pos2;
    HuVecF scrPos;
    MBCAMERA *cameraP;
    MBMODELID viewMdlId;
    MBMODELID resultMdlId;
    MBMODELID capMdlId;
    GAMEMESID timerId;
    s16 espId;
    MASU *volatile masuP;
    volatile s16 masuId;
    int capsuleNo;
    int choice;
    int i;
    int moveWait;
    int comMoveF;
    int comWait;
    int comRand;
    int missF;
    int coinDispId;
    int btnDown;
    int stickX;
    int stickY;
    volatile float camZoom;
    float t;
    float t2;
    float dist;
    float yaw;
    float rise;
    int rnd;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    cameraP = MBCameraGet();
    camRot = cameraP->rot;
    camZoom = cameraP->zoom;
    viewMdlId = MBModelCreate(BOARD_HSF_coin, NULL, FALSE);
    MBModelDispSet(viewMdlId, FALSE);
    MBPlayerPosGet(playerNo, &pos);
    pos.x = pos.x + 500.0f;
    pos.z -= 500.0f;
    MBModelPosSetV(viewMdlId, &pos);
    pos2.x = camRot.x;
    pos2.y = camRot.y - 45.0f;
    pos2.z = camRot.z;
    MBCameraModelViewSet(viewMdlId, &pos2, NULL, 2000.0f, -1.0f, 42);
    MBCameraMotionWait();
    MBPlayerRotateStart(playerNo, 135, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    for (i = 0; i < GW_PLAYER_MAX; i++) {
        if (i == playerNo || masuId != GwPlayer[i].masuId) {
            continue;
        }
        break;
    }
    if (i >= GW_PLAYER_MAX) {
        MBPlayerMotionNoShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            playerPos.x = startPos.x + (200.0 * HuSin(90.0f * t));
            playerPos.z = startPos.z - (200.0 * HuSin(90.0f * t));
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, 135.0f, 0.0f);
            HuPrcVSleep();
        }
    } else {
        MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        for (i = 0; i <= 27.0f; i++) {
            t = i / 27.0f;
            playerPos.x = startPos.x + (200.0f * t);
            playerPos.z = startPos.z - (200.0f * t);
            playerPos.y = startPos.y + (250.0 * HuSin(180.0f * t));
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, 135.0f, 0.0f);
            HuPrcVSleep();
        }
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    MBWinCreate(2, 0x300004, 21);
    MBTopWinWait();
    MBTopWinKill();
    espId = espEntry(0x8002A, 2000, 0);
    espDispOn(espId);
    espDrawNoSet(espId, 0);
    espAttrSet(espId, 1);
    espBankSet(espId, 0);
    Hu3D3Dto2D(&mb4ev_KaiPosTbl[1], HU3D_CAM0, &scrPos);
    espPosSet(espId, scrPos.x, scrPos.y);
    choice = 1;
    moveWait = 0;
    capMdlId = -1;
    missF = 0;
    MBWinCreateHelp(0x300005);
    timerId = GameMesTimerCreate(5);
    if (!GwPlayer[playerNo].comF) {
        for (i = 300; i >= 0; i--) {
            HuPrcVSleep();
            GameMesDispSet(timerId, 1, (i + 58) / 60);
            if (moveWait <= 0) {
                stickX = MBPadStkXGet(GwPlayer[playerNo].padNo);
                stickY = MBPadStkYGet(GwPlayer[playerNo].padNo);
                btnDown = HuPadBtnDown[GwPlayer[playerNo].padNo];
            } else {
                stickX = stickY = btnDown = 0;
                moveWait--;
            }
            if (stickX < -8) {
                choice--;
                moveWait = 19;
            } else if (stickX > 8) {
                choice++;
                moveWait = 19;
            }
            if (choice < 0) {
                choice = 0;
            } else if (choice > 2) {
                choice = 2;
            }
            Hu3D3Dto2D(&mb4ev_KaiPosTbl[choice], HU3D_CAM0, &pos);
            scrPos.x = scrPos.x + (0.1f * (pos.x - scrPos.x));
            scrPos.y += 0.1f * (pos.y - scrPos.y);
            espPosSet(espId, scrPos.x, scrPos.y);
            if (btnDown & PAD_BUTTON_A) {
                break;
            }
        }
    } else {
        comMoveF = 0;
        comWait = 30.0f + (0.5f * (60.0f * MBCapsuleEffRandF()));
        for (i = 300; i >= 0; i--) {
            HuPrcVSleep();
            GameMesDispSet(timerId, 1, (i + 58) / 60);
            stickX = stickY = btnDown = 0;
            if (comMoveF != 0) {
                comWait--;
                if (comWait <= 0) {
                    btnDown = PAD_BUTTON_A;
                }
            } else {
                comWait--;
                if (comWait <= 0) {
                    if (MBCapsuleEffRandF() < 0.33f) {
                        stickX = 0;
                    } else if (MBCapsuleEffRandF() < 0.5f) {
                        stickX = -16;
                    } else {
                        stickX = 16;
                    }
                    comMoveF++;
                    comWait = 60.0f + (0.5f * (60.0f * MBCapsuleEffRandF()));
                }
            }
            if (stickX < -8) {
                choice--;
                comWait = 19;
            } else if (stickX > 8) {
                choice++;
                comWait = 19;
            }
            if (choice < 0) {
                choice = 0;
            } else if (choice > 2) {
                choice = 2;
            }
            Hu3D3Dto2D(&mb4ev_KaiPosTbl[choice], HU3D_CAM0, &pos);
            scrPos.x = scrPos.x + (0.1f * (pos.x - scrPos.x));
            scrPos.y += 0.1f * (pos.y - scrPos.y);
            espPosSet(espId, scrPos.x, scrPos.y);
            if (btnDown & PAD_BUTTON_A) {
                break;
            }
        }
    }
    GameMesDispSet(timerId, 2, -1);
    timerId = -1;
    espKill(espId);
    MBTopWinKill();
    rnd = (frand() & 0x7FFF) % 5;
    if (rnd < 3) {
        capsuleNo = mb4ev_Puku2CapsuleTbl[(frand() & 0x7FFF) % 9];
        if (GwSystem.teamF && capsuleNo == 36) {
            capsuleNo = 1;
        }
        capMdlId = MBModelCreate(MBCapsuleMdlGet(capsuleNo), NULL, FALSE);
        MBModelAttrSet(capMdlId, HU3D_MOTATTR_LOOP);
        resultMdlId = capMdlId;
    } else {
        if (frand() & 1) {
            resultMdlId = mb4_Work.irukaMdlId[1];
        } else {
            resultMdlId = mb4_Work.irukaMdlId[2];
        }
    }
    MBModelPosSetV(resultMdlId, &mb4ev_KaiPosTbl[choice]);
    MBModelRotSet(resultMdlId, 0.0f, -45.0f, 0.0f);
    MBModelScaleSet(resultMdlId, 0.5f, 0.5f, 0.5f);
    MBModelDispSet(resultMdlId, TRUE);
    MBModelLayerSet(resultMdlId, 2);
    MBMotionSpeedSet(mb4_Work.kaiMdlId[choice], 1.0f);
    MBMotionTimeSet(mb4_Work.kaiMdlId[choice], 0.0f);
    HuAudFXPlay(0x5EE);
    i = 0;
    do {
        if (i++ < 30) {
            yaw = -45.0f + (60.0f * (MBCapsuleEffRandF() - 0.5f));
            pos.x = mb4ev_KaiPosTbl[choice].x + (75.0 * HuSin(yaw));
            pos.y = mb4ev_KaiPosTbl[choice].y;
            pos.z = mb4ev_KaiPosTbl[choice].z + (75.0 * HuCos(yaw));
            MB4_BubbleEffCreate(&pos, 0.5f + (0.5f * MBCapsuleEffRandF()), 180);
        }
        HuPrcVSleep();
    } while (!MBMotionEndCheck(mb4_Work.kaiMdlId[choice]));
    HuAudFXPlay(0x364);
    for (i = 0; i <= 60.0f; i++) {
        t = i / 60.0f;
        pos2 = mb4ev_KaiPosTbl[choice];
        pos2.y = pos2.y + (150.0 * HuSin(90.0f * t));
        t2 = 0.5f + (0.5f * t);
        MBModelPosSetV(resultMdlId, &pos2);
        MBModelRotSet(resultMdlId, 0.0f, -45.0f, 0.0f);
        MBModelScaleSet(resultMdlId, t2, t2, t2);
        HuPrcVSleep();
    }
    if (MBPlayerCapsuleNumGet(playerNo) >= MBPlayerCapsuleMaxGet() && resultMdlId == capMdlId) {
        MBWinCreate(2, 0x300006, 21);
        rise = 0.0f;
        do {
            do {
                if (rise >= 1.0f) {
                    rise -= 1.0f;
                }
                rise += 0.011111111f;
                if (rise > 1.0f) {
                    rise = 1.0f;
                }
                pos2 = mb4ev_KaiPosTbl[choice];
                pos2.y = pos2.y + (150.0 + (0.2f * (100.0 * HuSin(360.0f * rise))));
                MBModelPosSetV(resultMdlId, &pos2);
                HuPrcVSleep();
            } while (!MBTopWinDoneCheck());
        } while (rise < 1.0f);
        MBTopWinKill();
        for (i = 0; i <= 60.0f; i++) {
            t = i / 60.0f;
            pos2 = mb4ev_KaiPosTbl[choice];
            pos2.y = pos2.y + (150.0 * HuCos(90.0f * t));
            t2 = 1.0f - (0.5f * t);
            MBModelPosSetV(resultMdlId, &pos2);
            MBModelRotSet(resultMdlId, 0.0f, -45.0f, 0.0f);
            MBModelScaleSet(resultMdlId, t2, t2, t2);
            HuPrcVSleep();
        }
        MBMotionSpeedSet(mb4_Work.kaiMdlId[choice], -1.0f);
        do {
            HuPrcVSleep();
        } while (MBMotionTimeGet(mb4_Work.kaiMdlId[choice]) > 0.0f);
        missF = 1;
    } else {
        for (i = 0; i <= 90.0f; i++) {
            pos2 = mb4ev_KaiPosTbl[choice];
            pos2.y = pos2.y + (150.0 + (0.2f * (100.0 * HuSin(360.0f * (i / 90.0f)))));
            MBModelPosSetV(resultMdlId, &pos2);
            HuPrcVSleep();
        }
        VECSubtract(&pos2, &playerPos, &pos);
        pos.y = 0.0f;
        dist = VECMag(&pos);
        yaw = HuAtan(pos.x, pos.z);
        HuAudFXPlay(0x31C);
        for (i = 0; i <= 120.0f; i++) {
            t = i / 120.0f;
            pos2.x = playerPos.x + ((dist * (1.0f - t)) * HuSin((720.0f * t) + yaw));
            pos2.z = playerPos.z + ((dist * (1.0f - t)) * HuCos((720.0f * t) + yaw));
            pos2.y = ((150.0f * (1.0f - t)) + mb4ev_KaiPosTbl[choice].y) - (50.0f * t);
            t2 = 1.0f - t;
            MBModelPosSetV(resultMdlId, &pos2);
            MBModelScaleSet(resultMdlId, t2, t2, t2);
            HuPrcVSleep();
        }
        MBModelDispSet(resultMdlId, FALSE);
    }
    MBPlayerRotateStart(playerNo, 0, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    pos2 = camRot;
    camOfs.x = 0.0f;
    camOfs.z = 0.0f;
    camOfs.y = 200.0f;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), &pos2, &camOfs, 2000.0f, -1.0f, 42);
    MBCameraMotionWait();
    if (resultMdlId == mb4_Work.irukaMdlId[0]) {
        MBCoinAddExec(playerNo, 10);
        MBPlayerPosGet(playerNo, &pos);
        pos.y += 250.0f;
        coinDispId = MBCoinDispCreateSe(&pos, 10);
        MBAudFXPlay(15);
        MBPlayerWinLoseVoicePlay(playerNo, 12, 504);
        MBPlayerMotionNoShiftSet(playerNo, 12, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    } else if (resultMdlId == capMdlId && missF == 0) {
        MBPlayerCapsuleAdd(playerNo, capsuleNo);
        MBPlayerWinLoseVoicePlay(playerNo, 12, 504);
        MBPlayerMotionNoShiftSet(playerNo, 12, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    } else {
        MBPlayerWinLoseVoicePlay(playerNo, 13, 512);
        MBPlayerMotionNoShiftSet(playerNo, 13, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
    do {
        do {
            HuPrcVSleep();
        } while (!MBPlayerMotionEndCheck(playerNo));
    } while (MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    if (resultMdlId == mb4_Work.irukaMdlId[0]) {
        MBWinCreate(2, 0x300007, -1);
    } else if (resultMdlId == capMdlId) {
        if (missF == 0) {
            MBWinCreate(2, 0x300008, -1);
            MBTopWinInsertMesSet(MBCapsuleMesGet(capsuleNo), 0);
        }
    } else {
        MBWinCreate(2, 0x300009, -1);
    }
    MBTopWinWait();
    MBTopWinKill();
    if (resultMdlId == capMdlId && capsuleNo == 36) {
        MB3MiracleGetExec(playerNo);
    }
    MBMotionSpeedSet(mb4_Work.kaiMdlId[choice], -3.0f);
    MBPlayerRotateStart(playerNo, -45, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    for (i = 0; i < GW_PLAYER_MAX; i++) {
        if (i == playerNo || masuId != GwPlayer[i].masuId) {
            continue;
        }
        break;
    }
    if (i >= GW_PLAYER_MAX) {
        MBPlayerMotionNoShiftSet(playerNo, 3, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
        for (i = 0; i <= 30.0f; i++) {
            t = i / 30.0f;
            playerPos.x = startPos.x + (200.0 * HuCos(90.0f * t));
            playerPos.z = startPos.z - (200.0 * HuCos(90.0f * t));
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, -45.0f, 0.0f);
            HuPrcVSleep();
        }
    } else {
        MBPlayerMotionNoShiftSet(playerNo, 4, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
        for (i = 0; i <= 27.0f; i++) {
            t = i / 27.0f;
            playerPos.x = startPos.x + (200.0f * (1.0f - t));
            playerPos.z = startPos.z - (200.0f * (1.0f - t));
            playerPos.y = startPos.y + (250.0 * HuSin(180.0f * t));
            MBPlayerPosSetV(playerNo, &playerPos);
            MBPlayerRotSet(playerNo, 0.0f, -45.0f, 0.0f);
            HuPrcVSleep();
        }
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    MBPlayerRotateStart(playerNo, 0, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    do {
        HuPrcVSleep();
    } while (MBMotionTimeGet(mb4_Work.kaiMdlId[choice]) > 0.0f);
    MBMotionSpeedSet(mb4_Work.kaiMdlId[choice], 0.0f);
    MBMotionTimeSet(mb4_Work.kaiMdlId[choice], 0.0f);
    if (viewMdlId != -1) {
        MBModelKill(viewMdlId);
    }
    if (capMdlId != -1) {
        MBModelKill(capMdlId);
    }
}

int MB4_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, int endF)
{
    return -1;
}

void MB4_CoinDispUpdate(int playerNo, int coinNum, int coinMax)
{
    HuVecF pos;
    int coinDispNo;
    int motNo = -1;
    MBPlayerRotateStart(playerNo, 0, 15);
    while (!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    if (coinNum > 0) {
        MBPlayerPosGet(playerNo, &pos);
        pos.y += 250.0f;
        coinDispNo = MBCoinDispCreateSe(&pos, coinNum);
    } else {
        coinDispNo = -1;
    }
    if (coinNum <= 0) {
        MBPlayerWinLoseVoicePlay(playerNo, 13, 512);
        MBPlayerMotionNoShiftSet(playerNo, 13, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    } else if (coinNum < coinMax) {
        MBPlayerWinLoseVoicePlay(playerNo, 12, 507);
        MBPlayerMotionNoShiftSet(playerNo, 12, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    } else {
        MBPlayerWinLoseVoicePlay(playerNo, 12, 507);
        motNo = MBPlayerMotionCreate(playerNo, 0x8C002D);
        MBPlayerMotionNoShiftSet(playerNo, motNo, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    }
    do {
        do {
            HuPrcVSleep();
        } while (!MBPlayerMotionEndCheck(playerNo));
    } while (MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_NONE);
    do {
        HuPrcVSleep();
    } while (MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    if (coinDispNo != -1) {
        while (!MBCoinDispKillCheck(coinDispNo)) {
            HuPrcVSleep();
        }
    }
    if (motNo != -1) {
        MBPlayerMotionKill(playerNo, motNo);
    }
}

void MB4Ev_IrukaBubbleCreate(int playerNo, HuVecF *pos)
{
    Mtx mtx;
    HuVecF ofs;
    int charNo;
    charNo = GwPlayer[playerNo].charNo;
    Hu3DModelObjMtxGet(MBModelIdGet(MBPlayerModelGet(playerNo)), "ske_head", mtx);
    ofs.x = mb4ev_IrukaBubbleOfsTbl[charNo].z;
    ofs.y = mb4ev_IrukaBubbleOfsTbl[charNo].y;
    ofs.z = mb4ev_IrukaBubbleOfsTbl[charNo].x;
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&ofs, pos, &ofs);
    MB4_BubbleEffCreate(&ofs, mb4ev_IrukaTPLvlScaleTbl[charNo] * (0.3f + (0.7f * MBCapsuleEffRandF())), (int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))));
}

void MB4Ev_PlayerBubbleCreate(int playerNo)
{
    Mtx mtx;
    HuVecF ofs;
    int charNo;
    charNo = GwPlayer[playerNo].charNo;
    Hu3DModelObjMtxGet(MBModelIdGet(MBPlayerModelGet(playerNo)), "ske_head", mtx);
    ofs.x = mb4ev_IrukaBubbleOfsTbl[charNo].z;
    ofs.y = mb4ev_IrukaBubbleOfsTbl[charNo].y;
    ofs.z = mb4ev_IrukaBubbleOfsTbl[charNo].x;
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&ofs, &lbl_1_data_10CC, &ofs);
    MB4_BubbleEffCreate(&ofs, mb4ev_IrukaTPLvlScaleTbl[charNo] * (0.3f + (0.7f * MBCapsuleEffRandF())), (int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))));
}

#define MB4_BUBBLE_LIFE() ((int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))))

// NONMATCHING: a few temp register differences
void MB4_CapsuleEffHook(int capsuleNo, int type, int mdlId, int flag1, int flag2, int flag3)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF ofs;
    Mtx mtx;
    float angle;
    int i;

    switch (capsuleNo) {
        case 38:
        case 34:
            mb4_Work.capBubble.loopF = 0;
            switch (type) {
                case 3:
                case 4:
                    mb4_Work.capBubble.timer.num = 8.0f + (5.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble.timer.count = frand();
                    mb4_Work.capBubble.timer.wait = 0;
                    mb4_Work.capBubble.capNo = 34;
                    mb4_Work.capBubble.mdlId = mdlId;
                    mb4_Work.capBubble.flag = flag1;
                    break;
                case 1:
                case 2:
                    mb4_Work.capBubble.capNo = -1;
                    mb4_Work.capBubble.mdlId = -1;
                    break;
            }
            if (type == 4) {
                mb4_Work.capBubble.loopF = 1;
                return;
            }
        case -99:
            mb4_Work.capBubble2.flag = 0;
            switch (type) {
                case 3:
                case 4:
                    mb4_Work.capBubble2.timer.num = 8.0f + (5.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble2.timer.count = frand();
                    mb4_Work.capBubble2.timer.wait = 0;
                    mb4_Work.capBubble2.capNo = -99;
                    mb4_Work.capBubble2.mdlId = mdlId;
                    break;
                case 1:
                case 2:
                    mb4_Work.capBubble2.capNo = -1;
                    mb4_Work.capBubble2.mdlId = -1;
                    break;
            }
            if (type == 4) {
                mb4_Work.capBubble2.flag = 1;
                return;
            }
            break;
        case 14:
            switch (type) {
                case 5:
                    for (i = 0; i < 2; i++) {
                        MBModelPosGet(mdlId, &pos);
                        MBModelRotGet(mdlId, &rot);
                        mtxRot(mtx, -rot.x, rot.y, rot.z);
                        ofs.x = 0.0f;
                        ofs.y = 0.0f;
                        ofs.z = -100.0f;
                        MTXMultVec(mtx, &ofs, &ofs);
                        VECAdd(&pos, &ofs, &pos);
                        pos.x += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        pos.y += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        pos.z += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
                case 6:
                    for (i = 0; i < 32; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 1.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.y += 1.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.z += 0.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
            }
            break;
        case 22:
            switch (type) {
                case 7:
                    for (i = 0; i < 16; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        pos.z += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
                case 6:
                    Hu3DModelObjMtxGet(MBModelIdGet(mdlId), "itemhook_C", mtx);
                    ofs.x = mtx[0][3];
                    ofs.y = mtx[1][3];
                    ofs.z = mtx[2][3];
                    for (i = 0; i < 32; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x = ofs.x + (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.y = ofs.y + (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.z = ofs.z + (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
            }
            break;
        case 16:
            switch (type) {
                case 8:
                    for (i = 0; i < 2; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        pos.z += 100.0f * (MBCapsuleEffRandF() - 0.5f);
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
                case 6:
                    for (i = 0; i < 64; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 2.0f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.y += 2.0f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.z += 0.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    return;
            }
            break;
        default:
            switch (type) {
                case 3:
                    mb4_Work.capBubble.timer.num = 12.0f + (4.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble.timer.count = frand();
                    mb4_Work.capBubble.capNo = capsuleNo;
                    mb4_Work.capBubble.mdlId = mdlId;
                    mb4_Work.capBubble.flag = flag1;
                    return;
                case 8:
                    if (capsuleNo == 25) {
                        MBModelPosGet(mdlId, &pos);
                        angle = 360.0f * MBCapsuleEffRandF();
                        pos.x += 0.4f * (100.0 * HuSin(angle));
                        pos.z += 0.4f * (100.0 * HuCos(angle));
                        pos.y += 0.2f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                        return;
                    }
                    MBModelPosGet(mdlId, &pos);
                    angle = 360.0f * MBCapsuleEffRandF();
                    pos.x += 0.6f * (100.0 * HuSin(angle));
                    pos.z += 0.6f * (100.0 * HuCos(angle));
                    pos.y -= 0.2f * (100.0f * MBCapsuleEffRandF());
                    MB4_BubbleEffCreate(&pos, 0.75f * (0.8f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    return;
                case 1:
                case 2:
                    mb4_Work.capBubble.capNo = -1;
                    mb4_Work.capBubble.mdlId = -1;
                    break;
            }
            break;
    }
}

// Emits bubbles at a model hook point (offset ofsV) every 4th frame, while the timer runs
#define MB4_CAPBUBBLE_CASE(capNo, hookName, ofsV, scaleBase) \
    case capNo: \
        if (timerP->num > 0) { \
            timerP->count++; \
            if ((timerP->count & 3) == 0) { \
                Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubble.mdlId), hookName, mtx); \
                MTXMultVec(mtx, &ofsV, &pos); \
                MB4_BubbleEffCreate(&pos, 0.75f * (scaleBase + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE()); \
                if (--timerP->num <= 0) { \
                    mb4_Work.capBubble.mdlId = -1; \
                } \
            } \
        } \
        break;

void MB4_CapsuleBubbleUpdate(void)
{
    HuVecF pos;
    Mtx mtx;
    MB4_BUBBLE_TIMER *timerP;
    int j;
    int tblNo;

    if (mb4_Work.capBubble2.capNo != -1 && mb4_Work.capBubble2.mdlId != -1) {
        timerP = &mb4_Work.capBubble2.timer;
        if (MBModelDispGet(mb4_Work.capBubble2.mdlId) == 0) {
            mb4_Work.capBubble2.capNo = -1;
            mb4_Work.capBubble2.mdlId = -1;
            timerP->num = 0;
        }
        if (--timerP->wait <= 0 && timerP->num > 0) {
            timerP->count++;
            if ((timerP->count & 3) == 0) {
                HuVecF ofs = { 65.0f, -20.0f, 0.0f };
                Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubble2.mdlId), "ske_head", mtx);
                MTXMultVec(mtx, &ofs, &pos);
                MB4_BubbleEffCreate(&pos, 1.2f * (0.3f + (0.7f * MBCapsuleEffRandF())), MB4_BUBBLE_LIFE());
                if (--timerP->num <= 0) {
                    if (mb4_Work.capBubble2.flag != 0) {
                        timerP->num = 8.0f + (5.0f * MBCapsuleEffRandF());
                        timerP->count = frand();
                        timerP->wait = 180.0f + (3.0f * (60.0f * MBCapsuleEffRandF()));
                    } else {
                        mb4_Work.capBubble2.mdlId = -1;
                    }
                }
            }
        }
    }
    if (mb4_Work.capBubble.capNo == -1 || mb4_Work.capBubble.mdlId == -1) {
        return;
    }
    timerP = &mb4_Work.capBubble.timer;
    switch (mb4_Work.capBubble.capNo) {
        MB4_CAPBUBBLE_CASE(4, "jyan", lbl_1_data_10E4, 0.5f)
        MB4_CAPBUBBLE_CASE(6, "nose", lbl_1_data_10F0, 0.5f)
        MB4_CAPBUBBLE_CASE(10, "head", lbl_1_data_10FC, 0.5f)
        MB4_CAPBUBBLE_CASE(13, "noko_head", lbl_1_data_1108, 0.5f)
        MB4_CAPBUBBLE_CASE(15, "body", lbl_1_data_1114, 0.5f)
        MB4_CAPBUBBLE_CASE(17, "noko_head", lbl_1_data_1120, 0.5f)
        MB4_CAPBUBBLE_CASE(20, "neck", lbl_1_data_112C, 0.5f)
        MB4_CAPBUBBLE_CASE(23, "neck", lbl_1_data_1138, 0.5f)
        MB4_CAPBUBBLE_CASE(24, "neck", lbl_1_data_1144, 0.5f)
        MB4_CAPBUBBLE_CASE(25, "j_uekuti", lbl_1_data_1150, 0.5f)
        MB4_CAPBUBBLE_CASE(31, "head", lbl_1_data_115C, 0.5f)
        MB4_CAPBUBBLE_CASE(37, "ske_head", lbl_1_data_1168, 0.5f)
        case 34:
            if (timerP->num > 0) {
                timerP->count++;
                if (--timerP->wait <= 0 && (timerP->count & 3) == 0) {
                    if (mb4_Work.capBubble.flag == 0) {
                        Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubble.mdlId), "ns_hed", mtx);
                    } else {
                        Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubble.mdlId), "ns_hed", mtx);
                    }
                    if (mb4_Work.capBubble.flag == 0) {
                        tblNo = 0;
                    } else {
                        tblNo = 1;
                    }
                    for (j = 0; j < 2; j++) {
                                pos.x = lbl_1_data_1174[tblNo][j].z;
                        pos.y = lbl_1_data_1174[tblNo][j].y;
                        pos.z = lbl_1_data_1174[tblNo][j].x;
                        MTXMultVec(mtx, &pos, &pos);
                                MB4_BubbleEffCreate(&pos, 0.75f * (0.5f + MBCapsuleEffRandF()), MB4_BUBBLE_LIFE());
                    }
                    if (--timerP->num <= 0) {
                        if (mb4_Work.capBubble.loopF != 0) {
                            timerP->num = 8.0f + (5.0f * MBCapsuleEffRandF());
                            timerP->count = frand();
                            timerP->wait = 180.0f + (3.0f * (60.0f * MBCapsuleEffRandF()));
                        } else {
                            mb4_Work.capBubble.mdlId = -1;
                        }
                    }
                }
            }
            break;
    }
}

void MB4_MapViewHook(int enterF)
{
    if (enterF) {
        MBModelDispSet(mb4_Work.mapViewMdlId, FALSE);
        return;
    }
    MBModelDispSet(mb4_Work.mapViewMdlId, TRUE);
}
float MB4_AngleDiff(float a, float b)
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

float MB4_AngleLerp(float a, float b, float step)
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

float fn_1_C6D0(float t, float a, float b)
{
    float delta = MB4_AngleDiff(b, a);
    return MB4_AngleLerp(b, a, fabs(delta*t));
}

void MB4_ModelMtxSet(MBMODELID mdlId, Mtx *mtx)
{
    HU3DMODEL *modelP;
    int id;
    id = MBModelIdGet(mdlId);
    modelP = &Hu3DData[id];
    MTXCopy(*mtx, modelP->mtx);
    
}

void MB4_PlayerMtxSet(s16 playerNo, Mtx *mtx)
{
    MB4_ModelMtxSet(MBPlayerModelGet(playerNo), mtx);
}

void MB4_ModelStub(HU3DMODEL *modelP)
{
}

s16 MB4_PathLenGet(s16 masuId, s16 len)
{
    mb4_PathMasuNo = len;
    mb4_PathLen = len;
    mb4_PathValidF = FALSE;
    PathCheck(masuId, len);
    if (mb4_PathValidF) {
        return mb4_PathLen;
    } else {
        return -1;
    }
}

static s16 PathCheck(s16 masuId, s16 len)
{
    s16 newLen;
    s16 result = FALSE;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    s16 i;
    if (MBMasuTypeGet(MASU_LAYER_DEFAULT, masuId) == MASU_TYPE_STAR) {
        newLen = mb4_PathMasuNo - len;
        if (newLen < mb4_PathLen) {
            mb4_PathLen = newLen;
        }
        mb4_PathValidF = TRUE;
        return TRUE;
    } else {
        if (MBMasuTypeGet(MASU_LAYER_DEFAULT, masuId) != MASU_TYPE_NONE && MBMasuTypeGet(MASU_LAYER_DEFAULT, masuId) != MASU_TYPE_STAR) {
            len--;
        }
        if (len >= 0) {
            for (i = 0; i < masuP->linkNum; i++) {
                if (!(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & (MBBranchFlagGet() | (MASU_FLAG_BLOCKL | MASU_FLAG_BLOCKR)))) {
                    if (PathCheck(masuP->linkTbl[i], len)) {
                        result = TRUE;
                    }
                }
            }
        }
        if (result) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

float MB4_BezierCalc(float t, float a, float b, float c)
{
    float invT = 1.0-t;
    float ret = (a*(invT*invT))+(2.0*(b*(invT*t)))+(c*(t*t));
    return ret;
}

void MB4_BezierCalcV(float t, float *a, float *b, float *c, float *out)
{
    int i;
    for(i=0; i<3;i++) {
        *out++ = MB4_BezierCalc(t, *a++, *b++, *c++);
    }
}

void MB4_HermiteCalc(float t, float *p0Coef, float *p1Coef, float *m0Coef, float *m1Coef)
{
    float t2 = t*t;
    float t3 = t*t2;
    float coef = ((3.0*t2)-t3)-t3;
    *p0Coef = 1.0-coef;
    *p1Coef = coef;
    *m0Coef = t+((t3-t2)-t2);
    *m1Coef = t3-t2;
}

float fn_1_D3D8(float t, float p0, float p1, float p2, float p3, float d)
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
    MB4_HermiteCalc(t, &p0Coef, &p1Coef, &m0Coef, &m1Coef);
    return ret = (p0Coef*p1)+(p1Coef*p2)+(m0Coef*m0)+(m1Coef*m1);
}

void MB4_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out)
{
    float d = 0.5f;
    out->x = fn_1_D3D8(t, p0->x, p1->x, p2->x, p3->x, d);
    out->y = fn_1_D3D8(t, p0->y, p1->y, p2->y, p3->y, d);
    out->z = fn_1_D3D8(t, p0->z, p1->z, p2->z, p3->z, d);
}

float MB4_HermiteSlopeCalc(float t, float p0, float p1, float p2, float p3)
{
    float t2 = t*t;
    float p0Coef = (6.0f*t2)-(6.0f*t);
    float p1Coef = (-6.0f*t2)-(6.0f*t);
    float m0Coef = 1+((3.0f*t2)-(4.0f*t));
    float m1Coef = (3.0f*t2)-(2.0f*t);
    return (p0Coef*p0)+(p1Coef*p1)+(m0Coef*p2)+(m1Coef*p3);
}

float MB4_PathNextTimeGet(float t, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d)
{
    return MB4_PathTimeGet(1, a, b, c, d);
}

float fn_1_DB68(float t, float p0, float p1, float p2, float p3)
{
    float mid1 = 0.5f*((p2+(p1-p0))-p1);
    float mid2 = 0.5f*((p2+(p1-p0))-p1);
    float a = mid1+((2.0f*p1)-(2.0f*p2))+mid2;
    float b = (((-3.0f*p1)+(3.0f*p2))-(2.0f*mid1))-mid2;
    float c = mid1;
    return (t*((3.0f*a)*t))+(2.0f*b*t)+c;
}

float fn_1_DC9C(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
{
    float x = fn_1_DB68(t, p0->x, p1->x, p2->x, p3->x);
    float y = fn_1_DB68(t, p0->y, p1->y, p2->y, p3->y);
    float z = fn_1_DB68(t, p0->z, p1->z, p2->z, p3->z);
    return sqrtf((x*x)+(y*y)+(z*z));
}

float MB4_PathTimeGet(float time, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
{
    float min = 0;
    float max = time;
    int numStep = 16;
    float stepHalfW = (max-min)/numStep;
    float stepSize = stepHalfW+stepHalfW;
    float totalLen = fn_1_DC9C(min, p0, p1, p2, p3)+fn_1_DC9C(max, p0, p1, p2, p3);
    int i;
    float t;
    for(i=1, t=min+stepHalfW; i<numStep; i += 2, t += stepSize) {
        totalLen += fn_1_DC9C(t, p0, p1, p2, p3)*4;
    }
    for(i=2, t=min+stepSize; i<numStep; i += 2, t += stepSize) {
        totalLen += fn_1_DC9C(t, p0, p1, p2, p3)*2;
    }
    return (stepHalfW/3)*totalLen;
}


// NONMATCHING: obj/base register swap (r27/r28)
void MB4_CoinInit(void)
{
    int j;
    int i;
    MB4_COIN *coin;
    MB4_COIN *base;
    OMOBJ *obj;
    obj = mb4_CoinObj = MBAddObj(32768, 0, 0, MB4_CoinUpdate);
    base = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB4_COIN) * MB4_COIN_MAX, HU_MEMNUM_OVL);
    coin = base;
    memset(coin, 0, sizeof(MB4_COIN) * MB4_COIN_MAX);
    mb4_CoinMaxDist[0] = 100.0f;
    mb4_CoinMaxDist[1] = 170.0f;
    mb4_CoinMaxDist[2] = 0.0f;
    for (i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (i == 0) {
            coin->mdlId = Hu3DModelCreateData(BOARD_HSF_coin);
        } else {
            coin->mdlId = Hu3DModelLink(base->mdlId);
        }
        Hu3DModelCameraSet(coin->mdlId, HU3D_CAM0);
        Hu3DModelAttrSet(coin->mdlId, HU3D_ATTR_DISPOFF);
        coin->shadowMdlId = Hu3DModelLink(MBModelIdGet(mb4_Work.coinMdlId));
        Hu3DModelAttrSet(coin->shadowMdlId, HU3D_ATTR_DISPOFF);
        coin->enableF = FALSE;
        coin->mode = 0;
        coin->gravity = 0;
        coin->maxTime = coin->time = 0;
        for (j = 0; j < GW_PLAYER_MAX; j++) {
            MBPlayerPosGet(j, &coin->playerPos[j]);
        }
    }
}

// NONMATCHING: a few float temp register differences
static void MB4_CoinUpdate(OMOBJ *obj)
{
    MB4_COIN *coin;
    int j;
    int i;
    BOOL coinGrabF;
    BOOL coinDisableF;
    float angle;
    float t;
    float intensity;
    float angleX;
    HuVecF effectPos;
    HuVecF srcPos;
    HuVecF dstPos;
    HuVecF pos;
    HuVecF playerPos;
    HuVecF prevPos;
    HuVecF effectVel;
    GXColor color;
    int spare;

    coin = obj->data;
    if (MBKillCheck() || mb4_CoinObj == NULL) {
        for (i = 0; i < MB4_COIN_MAX; i++, coin++) {
            Hu3DModelKill(coin->mdlId);
            coin->mdlId = HU3D_MODELID_NONE;
            Hu3DModelKill(coin->shadowMdlId);
            coin->shadowMdlId = HU3D_MODELID_NONE;
        }
        omDelObj(mbObjMan, obj);
        mb4_CoinObj = NULL;
        return;
    }
    for (i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (!coin->enableF) {
            continue;
        }
        coinDisableF = FALSE;
        coinGrabF = FALSE;
        switch (coin->mode) {
            case 0:
                t = (++coin->time / (float)coin->maxTime);
                srcPos = coin->srcPos;
                dstPos = coin->dstPos;
                VECSubtract(&dstPos, &srcPos, &pos);
                VECScale(&pos, &pos, t);
                VECAdd(&pos, &srcPos, &pos);
                pos.y += coin->gravity * HuSin(t * 180);
                coin->pos = pos;
                coin->rot.y += 10;
                if (t >= 1) {
                    coin->mode++;
                    coin->time = 0;
                }
                break;

            case 1:
                coin->pos = coin->dstPos;
                coin->rot.y += 10;
                break;
        }
        if (coin->mode <= 2) {
            for (j = 0; j < GW_PLAYER_MAX; j++) {
                MBPlayerPosGet(j, &playerPos);
                prevPos = coin->playerPos[j];
                VECSubtract(&coin->pos, &playerPos, &pos);
                spare = 0;
                if (HuMagXZVecF(&pos) < mb4_CoinMaxDist[0]) {
                    MBPlayerCoinAdd(j, 1);
                    MBAudFXPlay(MSM_SE_CMN_08);
                    coinGrabF = TRUE;
                }
                coin->playerPos[j] = playerPos;
            }
        }
        Hu3DModelPosSet(coin->mdlId, coin->pos.x, coin->pos.y, coin->pos.z);
        Hu3DModelRotSet(coin->mdlId, coin->rot.x, coin->rot.y, coin->rot.z);
        Hu3DModelScaleSet(coin->mdlId, coin->scale.x, coin->scale.y, coin->scale.z);
        Hu3DModelPosSet(coin->shadowMdlId, coin->pos.x, -200, coin->pos.z);
        Hu3DModelRotSet(coin->shadowMdlId, coin->rot.x, coin->rot.y, coin->rot.z);
        Hu3DModelScaleSet(coin->shadowMdlId, coin->scale.x, coin->scale.y, coin->scale.z);
        if (coinGrabF || coinDisableF) {
            coin->enableF = FALSE;
            Hu3DModelAttrSet(coin->mdlId, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrSet(coin->shadowMdlId, HU3D_ATTR_DISPOFF);
            if (coinGrabF) {
                for (j = 0, angle = 0; j < 32; j++) {
                    angle += (MBCapsuleEffRandF() + 1) * 22.5f;
                    effectPos = coin->pos;
                    t = (MBCapsuleEffRandF() + 1) * 2.5f;
                    angleX = 45 - (MBCapsuleEffRandF() * 90);
                    effectVel.x = HuSin(angle) * HuCos(angleX) * t;
                    effectVel.y = HuCos(angle) * HuCos(angleX) * t;
                    effectVel.z = t * HuSin(angleX);
                    intensity = MBCapsuleEffRandF();
                    color.r = 192 + (intensity * 63);
                    color.g = 192 + (intensity * 63);
                    color.b = 64 + (intensity * 63);
                    color.a = 192 + (MBCapsuleEffRandF() * 63);
                    MB4_CoinEffCreate(effectPos, effectVel, color,
                        ((MBCapsuleEffRandF() * 0.1f) + 0.3f) * 100,
                        ((MBCapsuleEffRandF() * 0.5f) + 1.0f) * (1.0f / 60.0f),
                        0);
                }
                return;
            }
        }
    }
}

void MB4_CoinClose(void)
{
    mb4_CoinObj = NULL;
}

int MB4_CoinNumGet(void)
{
    MB4_COIN *coin;
    int i;
    int num;
    OMOBJ *obj;
    obj = mb4_CoinObj;
    num = 0;
    if (mb4_CoinObj == NULL) {
        return 0;
    }
    for (coin = obj->data, i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (coin->enableF) {
            num++;
        }
    }
    return num;
}

int MB4_CoinCreate(HuVecF *srcPos, HuVecF *dstPos, float gravity, int maxTime)
{
    MB4_COIN *coin;
    int i;
    OMOBJ *obj;
    int temp;
    obj = mb4_CoinObj;
    temp = 0;
    if (mb4_CoinObj == NULL) {
        return -1;
    }
    for (coin = obj->data, i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (!coin->enableF) {
            break;
        }
    }
    if (i >= MB4_COIN_MAX) {
        return -1;
    }
    coin->enableF = TRUE;
    coin->mode = 0;
    coin->gravity = gravity;
    coin->maxTime = maxTime;
    coin->time = 0;
    if (srcPos != NULL) {
        coin->srcPos = *srcPos;
    }
    if (dstPos != NULL) {
        coin->dstPos = *dstPos;
    }
    coin->pos = coin->srcPos;
    coin->rot.x = coin->rot.y = coin->rot.z = 0;
    coin->scale.x = coin->scale.y = coin->scale.z = 1;
    coin->rot.y = 360 * MBCapsuleEffRandF();
    Hu3DModelPosSet(coin->mdlId, coin->pos.x, coin->pos.y, coin->pos.z);
    Hu3DModelRotSet(coin->mdlId, coin->rot.x, coin->rot.y, coin->rot.z);
    Hu3DModelScaleSet(coin->mdlId, coin->scale.x, coin->scale.y, coin->scale.z);
    Hu3DModelTPLvlSet(coin->mdlId, 1);
    Hu3DModelAttrReset(coin->mdlId, HU3D_ATTR_DISPOFF);
    Hu3DModelPosSet(coin->shadowMdlId, coin->pos.x, -200, coin->pos.z);
    Hu3DModelRotSet(coin->shadowMdlId, coin->rot.x, coin->rot.y, coin->rot.z);
    Hu3DModelScaleSet(coin->shadowMdlId, coin->scale.x, coin->scale.y, coin->scale.z);
    Hu3DModelTPLvlSet(coin->shadowMdlId, 1);
    Hu3DModelAttrReset(coin->shadowMdlId, HU3D_ATTR_DISPOFF);
    return i;
}

int MB4_CoinNearGet(HuVecF *pos, float maxDist, HuVecF *out)
{
    MB4_COIN *coin;
    OMOBJ *obj;
    int i;
    int bestCoin;
    float dist;
    float bestDist;
    HuVecF dir;

    obj = mb4_CoinObj;
    if (mb4_CoinObj == NULL) {
        return -1;
    }
    for (coin = obj->data, bestCoin = -1, bestDist = 10000, i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (!coin->enableF) {
            continue;
        }
        VECSubtract(&coin->pos, pos, &dir);
        dist = VECMag(&dir);
        if (dist > maxDist) {
            continue;
        }
        if (dist < bestDist) {
            bestCoin = i;
            bestDist = dist;
        }
    }
    coin = obj->data;
    if (bestCoin >= 0) {
        *out = coin[bestCoin].pos;
    }
    return bestCoin;
}

void MB4_CoinEffInit(void)
{
    MB4_EFF_WORK *work;
    OMOBJ *obj;
    ANIMDATA *animP;
    int mdlId;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    obj = mb4_CoinEffObj = MBAddObj(32768, 0, 0, MB4_CoinEffUpdate);
    work = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB4_EFF_WORK), HU_MEMNUM_OVL);
    memset(work, 0, sizeof(MB4_EFF_WORK));
    work->animP = animP = HuSprAnimRead(HuDataReadNum(CAPSULE_ANM_effCoin, HU_MEMNUM_OVL));
    work->mdlId = mdlId = MBEffCreate(animP, 256);
    Hu3DModelLayerSet(work->mdlId, 3);
    MBEffAttrReset(work->mdlId, MB_EFFECT_ATTR_UPAUSE);
    work->num = 0;
    modelP = &Hu3DData[work->mdlId];
    effP = modelP->hookData;
    effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
}

static void MB4_CoinEffUpdate(OMOBJ *obj)
{
    MBEFFECTDATA *dataP;
    MB4_EFF_WORK *work;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    int i;
    work = obj->data;
    if (MBKillCheck() || mb4_CoinEffObj == NULL) {
        MBEffKill(work->mdlId);
        work->mdlId = HU3D_MODELID_NONE;
        work->animP = NULL;
        omDelObj(mbObjMan, obj);
        mb4_CoinEffObj = NULL;
        return;
    }
    if (work->num <= 0) {
        Hu3DModelAttrSet(work->mdlId, HU3D_ATTR_DISPOFF);
        return;
    }
    Hu3DModelAttrReset(work->mdlId, HU3D_ATTR_DISPOFF);
    modelP = &Hu3DData[work->mdlId];
    effP = modelP->hookData;
    dataP = effP->data;
    for (i = 0; i < effP->num; i++, dataP++) {
        if (dataP->scale <= 0.0f) {
            continue;
        }
        dataP->pos.x += dataP->vel.x;
        dataP->pos.y += dataP->vel.y;
        dataP->pos.z += dataP->vel.z;
        if (dataP->colorIdx) {
            dataP->vel.y -= dataP->colorIdx;
        }
        dataP->scale = dataP->accel.x * dataP->accel.y;
        dataP->accel.y -= dataP->accel.z;
        if (dataP->accel.y <= 0.0f) {
            dataP->time = 0;
            dataP->scale = 0.0f;
            work->num--;
        }
    }
}

void MB4_CoinEffClose(void)
{
    mb4_CoinEffObj = NULL;
}

int MB4_CoinEffNumGet(void)
{
    OMOBJ *obj = mb4_CoinEffObj;
    MB4_EFF_WORK *work;
    if (mb4_CoinEffObj == NULL) {
        return 0;
    }
    work = obj->data;
    return work->num;
}

void MB4_CoinEffBlendModeSet(int blendMode)
{
    OMOBJ *obj = mb4_CoinEffObj;
    MB4_EFF_WORK *work;
    MBEFFECT *effP;
    HU3DMODEL *model;
    if (mb4_CoinEffObj != NULL) {
        work = obj->data;
        model = &Hu3DData[work->mdlId];
        effP = model->hookData;
        effP->blendMode = blendMode;
    }
}

// NONMATCHING: label names only
int MB4_CoinEffCreate(HuVecF pos, HuVecF vel, GXColor color, float scale, float speed, float gravity)
{
    MBEFFECTDATA *dataP;
    MBEFFECT *effP;
    MB4_EFF_WORK *work;
    OMOBJ *obj;
    HU3DMODEL *modelP;
    int i;
    if (mb4_CoinEffObj == NULL) {
        return -1;
    }
    obj = mb4_CoinEffObj;
    work = obj->data;
    modelP = &Hu3DData[work->mdlId];
    effP = modelP->hookData;
    for (dataP = effP->data, i = 0; i < effP->num; i++, dataP++) {
        if (dataP->scale <= 0.0f) {
            break;
        }
    }
    if (i >= effP->num) {
        return -1;
    }
    dataP->time = dataP->parManId = 0;
    dataP->pos.x = pos.x;
    dataP->pos.y = pos.y;
    dataP->pos.z = pos.z;
    dataP->vel.x = vel.x;
    dataP->vel.y = vel.y;
    dataP->vel.z = vel.z;
    dataP->accel.x = scale;
    dataP->accel.y = 1.0f;
    dataP->accel.z = speed;
    dataP->colorIdx = gravity;
    dataP->scale = scale;
    dataP->color = color;
    dataP->rot.z = 360.0f * MBCapsuleEffRandF();
    dataP->time = 0;
    work->num++;
    return i;
}

void MB4_BubbleEffInit(void)
{
    MBEFFECTDATA *dataP;
    MBEFFECT *effP;
    OMOBJ *obj;
    int i;
    ANIMDATA *animP;
    HU3DMODEL *modelP;
    obj = MBAddObj(32768, 1, 0, MB4_BubbleEffUpdate);
    mb4_BubbleEffObj = obj;
    obj->data = animP = HuSprAnimRead(HuDataReadNum(W04_DATA(0x33), HU_MEMNUM_OVL));
    obj->mdlId[0] = MBEffCreate(animP, 1024);
    Hu3DModelLayerSet(obj->mdlId[0], 3);
    modelP = &Hu3DData[obj->mdlId[0]];
    effP = modelP->hookData;
    dataP = effP->data;
    effP->blendMode = MB_EFFECT_BLEND_ADDCOL;
    for (i = 0; i < effP->num; i++, dataP++) {
        dataP->scale = 0.0f;
    }
}

static void MB4_BubbleEffUpdate(OMOBJ *obj)
{
    MBEFFECTDATA *dataP;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    int i;
    modelP = &Hu3DData[obj->mdlId[0]];
    effP = modelP->hookData;
    dataP = effP->data;
    if (MBKillCheck() || mb4_BubbleEffObj == NULL) {
        MBEffKill(obj->mdlId[0]);
        obj->mdlId[0] = HU3D_MODELID_NONE;
        obj->data = NULL;
        omDelObj(mbObjMan, obj);
        mb4_BubbleEffObj = NULL;
        return;
    }
    for (i = 0; i < effP->num; i++, dataP++) {
        if (dataP->scale <= 0.0f) {
            continue;
        }
        if (++dataP->time > 360) {
            dataP->time -= 360;
        }
        dataP->pos.x += dataP->vel.x * HuSin(2.0f * dataP->time);
        dataP->pos.y += dataP->vel.y;
        dataP->accel.x -= dataP->accel.y;
        dataP->color.a = 255.0f * dataP->accel.x;
        if (dataP->accel.x < 0.0f) {
            dataP->scale = 0.0f;
        }
    }
}

void MB4_BubbleEffClose(void)
{
    mb4_BubbleEffObj = NULL;
}

int MB4_BubbleEffCreate(HuVecF *pos, float scale, int life)
{
    MBEFFECTDATA *dataP;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    int i;
    if (mb4_BubbleEffObj == NULL) {
        return -1;
    }
    modelP = &Hu3DData[mb4_BubbleEffObj->mdlId[0]];
    effP = modelP->hookData;
    for (dataP = effP->data, i = 0; i < effP->num; i++, dataP++) {
        if (dataP->scale <= 0.0f) {
            break;
        }
    }
    if (i >= effP->num) {
        return -1;
    }
    if (scale <= 0.0f) {
        scale = 1.0f;
    }
    dataP->pos = *pos;
    dataP->vel.x = 0.5f * (1.5f + (0.2f * MBCapsuleEffRandF()));
    dataP->vel.z = 1.5f + (0.2f * MBCapsuleEffRandF());
    dataP->vel.y = 2.0f * (1.5f + (0.2f * MBCapsuleEffRandF()));
    dataP->accel.x = 1.0f;
    dataP->accel.y = 1.0f / life;
    dataP->time = frand() % 360;
    dataP->scale = 20.0f * scale;
    dataP->color.r = dataP->color.g = dataP->color.b = dataP->color.a = 255;
    return i;
}

void MB4_SakanaInit(void)
{
    ANIMDATA *animId;
    HU3DMODEL *modelP;
    MBEFFECT *effP;
    MBEFFECTDATA *dataP;
    MB4_SAKANA *sakanaP;
    int i;
    int j;
    HuVecF dir;

    animId = HuSprAnimRead(HuDataReadNum(W04_DATA(0x35), HU_MEMNUM_OVL));
    mb4_Work.sakanaEffMdlId = MBEffCreate(animId, 128);
    Hu3DModelLayerSet(mb4_Work.sakanaEffMdlId, 1);
    modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
    effP = modelP->hookData;
    dataP = effP->data;
    for (i = 0; i < effP->num; i++, dataP++) {
        dataP->dispF = FALSE;
    }
    MBEffAttrSet(mb4_Work.sakanaEffMdlId, MB_EFFECT_ATTR_3D);
    memset(mb4_Work.sakana, 0, sizeof(mb4_Work.sakana));
    for (j = 0; j < MB4_SAKANA_GROUP_MAX; j++) {
        for (i = 0; i < MB4_SAKANA_MAX; i++) {
            mb4_Work.sakana[j][i].mdlId = -1;
        }
    }
    for (j = 0; j < MB4_SAKANA_GROUP_MAX; j++) {
        sakanaP = &mb4_Work.sakana[j][0];
        for (i = 0; i < mb4ev_SakanaTbl[j].num; i++, sakanaP++) {
            if (mb4ev_SakanaTbl[j].bodyF) {
                sakanaP->sakanaId = MB4_SakanaCreate(frand() & 0x7FFF & 3);
                sakanaP->mdlId = -1;
            } else {
                switch (frand() & 0x7FFF & 3) {
                    case 0:
                        sakanaP->mdlId = MBModelCreate(W04_DATA(0x1A), NULL, TRUE);
                        break;
                    case 1:
                        sakanaP->mdlId = MBModelCreate(W04_DATA(0x1B), NULL, TRUE);
                        break;
                    case 2:
                        sakanaP->mdlId = MBModelCreate(W04_DATA(0x1C), NULL, TRUE);
                        break;
                    default:
                        sakanaP->mdlId = MBModelCreate(W04_DATA(0x1D), NULL, TRUE);
                        break;
                }
                MBModelLayerSet(sakanaP->mdlId, 2);
                sakanaP->sakanaId = -1;
            }
            sakanaP->rand0 = frand();
            sakanaP->rand1 = frand();
            sakanaP->unk10 = 0;
            sakanaP->unk14 = 0;
            sakanaP->unk18 = 60.0f + (2.0f * (60.0f * MBCapsuleEffRandF()));
            sakanaP->unk1C = 10.0f + (10.0f * MBCapsuleEffRandF());
            sakanaP->unk20 = 10.0f * (60.0f * MBCapsuleEffRandF());
            sakanaP->unk24 = 120.0f + (2.0f * (60.0f * MBCapsuleEffRandF()));
            switch (mb4ev_SakanaTbl[j].moveMode) {
                case 0:
                    sakanaP->dirF = 0;
                    break;
                case 1:
                    sakanaP->dirF = i & 1;
                    break;
                default:
                    sakanaP->dirF = 1;
                    break;
            }
            sakanaP->unk2C = 1;
            sakanaP->center = mb4ev_SakanaTbl[j].center;
            sakanaP->range = mb4ev_SakanaTbl[j].range;
            sakanaP->target.x = sakanaP->center.x + (sakanaP->range.x * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->target.y = sakanaP->center.y + (sakanaP->range.y * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->target.z = sakanaP->center.z + (sakanaP->range.z * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->pos.x = sakanaP->center.x + (sakanaP->range.x * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->pos.y = sakanaP->center.y + (sakanaP->range.y * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->pos.z = sakanaP->center.z + (sakanaP->range.z * (MBCapsuleEffRandF() - 0.5f));
            sakanaP->dir.x = MBCapsuleEffRandF() - 0.5f;
            sakanaP->dir.y = MBCapsuleEffRandF() - 0.5f;
            sakanaP->dir.z = MBCapsuleEffRandF() - 0.5f;
            VECNormalize(&sakanaP->dir, &sakanaP->dir);
            sakanaP->rot.x = HuAtan(HuMagXZVecF(&sakanaP->dir), sakanaP->dir.y);
            sakanaP->rot.y = HuAtan(sakanaP->dir.x, sakanaP->dir.z);
            sakanaP->rot.z = 0.0f;
            sakanaP->rotTarget = sakanaP->rot;
            sakanaP->speed = 2.5f * (1.0f + MBCapsuleEffRandF());
            sakanaP->scale = 0.25f + (0.5f * MBCapsuleEffRandF());
            sakanaP->unk8C = 0.25f + (0.25f * MBCapsuleEffRandF());
            if (sakanaP->mdlId != -1) {
                MBModelPosSetV(sakanaP->mdlId, &sakanaP->pos);
                MBModelRotSetV(sakanaP->mdlId, &sakanaP->rot);
                MBModelScaleSet(sakanaP->mdlId, sakanaP->scale, sakanaP->scale, sakanaP->scale);
                MBModelLayerSet(sakanaP->mdlId, 2);
            } else {
                MB4_SakanaPosSet(sakanaP->sakanaId, sakanaP->pos.x, sakanaP->pos.y, sakanaP->pos.z);
                MB4_SakanaOffsetSet(sakanaP->sakanaId, sakanaP->rot.x, sakanaP->rot.y, sakanaP->rot.z);
                MB4_SakanaLenSet(sakanaP->sakanaId, sakanaP->scale);
            }
        }
    }
    mb4_Work.sakanaHookMdlId = Hu3DHookFuncCreate(MB4_SakanaDraw);
    Hu3DModelCameraSet(mb4_Work.sakanaHookMdlId, HU3D_CAM0);
    Hu3DModelLayerSet(mb4_Work.sakanaHookMdlId, 7);
}

// NONMATCHING: float register numbering (dist f27 vs f19)
static void MB4_SakanaDraw(HU3DMODEL *modelP, Mtx *mtx)
{
    MB4_SAKANA *sakanaP;
    MBEFFECT *effP;
    MBEFFECTDATA *effDataP;
    int j;
    int k;
    float dist;
    float speed;
    float angle;
    float rotZ;
    HuVecF scr;
    HuVecF diff;

    if (!MBPauseProcCheck()) {
        for (j = 0; j < MB4_SAKANA_GROUP_MAX; j++) {
            sakanaP = &mb4_Work.sakana[j][0];
            for (k = 0; k < mb4ev_SakanaTbl[j].num; k++, sakanaP++) {
                sakanaP->rand0++;
                dist = 0.0f;
                speed = sakanaP->speed;
                if ((sakanaP->rand0 & 3) == 0) {
                    Hu3D3Dto2D(&sakanaP->pos, HU3D_CAM0, &scr);
                    if ((scr.x < 0.0f || scr.x > 640.0f) && (scr.y < 0.0f || scr.y > 480.0f)) {
                        sakanaP->unk2C = 0;
                    } else {
                        sakanaP->unk2C = 1;
                    }
                }
                if (sakanaP->unk2C == 0 && sakanaP->mdlId == -1) {
                    modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
                    effP = modelP->hookData;
                    effDataP = &effP->data[sakanaP->sakanaId];
                    effDataP->dispF = FALSE;
                } else {
                    if (sakanaP->dirF == 0) {
                        VECSubtract(&sakanaP->target, &sakanaP->pos, &diff);
                        if (--sakanaP->unk10 <= 0) {
                            dist = VECMag(&diff);
                            VECSubtract(&sakanaP->center, &sakanaP->pos, &scr);
                            if (dist <= sakanaP->speed || --sakanaP->unk24 <= 0 || fabs(scr.x) > sakanaP->range.x || fabs(scr.y) > sakanaP->range.y || fabs(scr.z) > sakanaP->range.z) {
                                sakanaP->target.x = sakanaP->center.x + (sakanaP->range.x * (MBCapsuleEffRandF() - 0.5f));
                                sakanaP->target.y = sakanaP->center.y + (sakanaP->range.y * (MBCapsuleEffRandF() - 0.5f));
                                sakanaP->target.z = sakanaP->center.z + (sakanaP->range.z * (MBCapsuleEffRandF() - 0.5f));
                                sakanaP->unk10 = 60;
                                sakanaP->unk24 = 120.0f + (2.0f * (60.0f * MBCapsuleEffRandF()));
                            }
                        }
                        if (--sakanaP->unk18 <= 0) {
                            rotZ = 15.0 * HuSin(sakanaP->unk14);
                            if ((sakanaP->unk14 += 5) >= 720) {
                                sakanaP->unk14 = 0;
                                sakanaP->unk18 = 60.0f + (2.0f * (60.0f * MBCapsuleEffRandF()));
                            }
                        } else {
                            rotZ = 0.0f;
                        }
                        if (--sakanaP->unk20 <= 0) {
                            if ((sakanaP->unk1C & 3) == 0) {
                                VECScale(&sakanaP->dir, &scr, 50.0f * sakanaP->scale);
                                VECAdd(&sakanaP->pos, &scr, &scr);
                                MB4_BubbleEffCreate(&scr, sakanaP->scale * (0.5f + MBCapsuleEffRandF()), (int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))));
                            }
                            if (--sakanaP->unk1C <= 0) {
                                sakanaP->unk1C = 10.0f + (10.0f * MBCapsuleEffRandF());
                                sakanaP->unk20 = 300.0f + (5.0f * (60.0f * MBCapsuleEffRandF()));
                            }
                        }
                        sakanaP->rotTarget.x = HuAtan(diff.y, HuMagXZVecF(&diff));
                        sakanaP->rotTarget.y = HuAtan(diff.x, diff.z);
                    } else {
                        VECSubtract(&sakanaP->target, &sakanaP->pos, &diff);
                        if ((sakanaP->rand0 & 1) == 0) {
                            if (--sakanaP->unk10 <= 0) {
                                dist = VECMag(&diff);
                                if (dist <= sakanaP->speed || --sakanaP->unk24 <= 0) {
                                    sakanaP->target.x = sakanaP->center.x + (sakanaP->range.x * (MBCapsuleEffRandF() - 0.5f));
                                    sakanaP->target.y = sakanaP->center.y + (sakanaP->range.y * (MBCapsuleEffRandF() - 0.5f));
                                    sakanaP->target.z = sakanaP->center.z + (sakanaP->range.z * (MBCapsuleEffRandF() - 0.5f));
                                    sakanaP->unk10 = 60;
                                    sakanaP->unk24 = 120.0f + (2.0f * (60.0f * MBCapsuleEffRandF()));
                                }
                            }
                        }
                        if ((sakanaP->rand0 & 3) == 0) {
                            sakanaP->rotTarget.x = HuAtan(diff.y, HuMagXZVecF(&diff));
                            sakanaP->rotTarget.y = HuAtan(diff.x, diff.z);
                        }
                    }
                    sakanaP->rot.x = MB4_AngleLerp(sakanaP->rotTarget.x, sakanaP->rot.x, 2.5f);
                    sakanaP->rot.y = MB4_AngleLerp(sakanaP->rotTarget.y, sakanaP->rot.y, 2.5f);
                    sakanaP->rot.z = 0.0f;
                    angle = HuCos(sakanaP->rot.x);
                    sakanaP->dir.y = HuSin(sakanaP->rot.x);
                    sakanaP->dir.x = angle * HuSin(sakanaP->rot.y);
                    sakanaP->dir.z = angle * HuCos(sakanaP->rot.y);
                    if (dist > 1000.0f) {
                        speed *= 2.0f;
                    }
                    sakanaP->rand1 = (float)sakanaP->rand1 + (1.0f + (3.0f * MBCapsuleEffRandF()));
                    if (sakanaP->rand1 > 360) {
                        sakanaP->rand1 -= 360;
                    }
                    VECScale(&sakanaP->dir, &scr, speed * (0.5 + fabs(0.5 * HuSin(sakanaP->rand1))));
                    VECAdd(&sakanaP->pos, &scr, &sakanaP->pos);
                    if (sakanaP->mdlId != -1) {
                        if (sakanaP->unk2C == 0) {
                            MBModelDispSet(sakanaP->mdlId, FALSE);
                        } else {
                            MBModelDispSet(sakanaP->mdlId, TRUE);
                            MBModelPosSetV(sakanaP->mdlId, &sakanaP->pos);
                            MBModelRotSet(sakanaP->mdlId, -sakanaP->rot.x, sakanaP->rot.y + rotZ, sakanaP->rot.z);
                        }
                    } else {
                        modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
                        effP = modelP->hookData;
                        effDataP = &effP->data[sakanaP->sakanaId];
                        if (sakanaP->unk2C == 0) {
                            effDataP->dispF = FALSE;
                        } else {
                            effDataP->dispF = TRUE;
                            effDataP->pos.x = sakanaP->pos.x;
                            effDataP->pos.y = sakanaP->pos.y;
                            effDataP->pos.z = sakanaP->pos.z;
                            effDataP->rot.x = sakanaP->rot.x;
                            effDataP->rot.y = sakanaP->rot.y;
                            effDataP->rot.z = sakanaP->rot.z;
                            effDataP->rot.y -= 90.0f;
                        }
                    }
                }
            }
        }
    }
}

void MB4_SakanaClose(void)
{
    if (mb4_Work.sakanaEffMdlId != -1) {
        MBEffKill(mb4_Work.sakanaEffMdlId);
    }
    mb4_Work.sakanaEffMdlId = -1;
    if (mb4_Work.sakanaHookMdlId != -1) {
        Hu3DModelKill(mb4_Work.sakanaHookMdlId);
    }
    mb4_Work.sakanaHookMdlId = -1;
}

void MB4_SakanaOffsetInit(void)
{
    MB4_SAKANA *sakanaP;
    int i;
    int j;
    for (i = 0; i < MB4_SAKANA_GROUP_MAX; i++) {
        sakanaP = &mb4_Work.sakana[i][0];
        if (mb4ev_SakanaTbl[i].bodyF == 0) {
            for (j = 0; j < mb4ev_SakanaTbl[i].num; j++, sakanaP++) {
                sakanaP->center.y = 500.0f;
                sakanaP->center.z = 3600.0f;
            }
        }
    }
}

void MB4_SakanaPosInit(void)
{
    MB4_SAKANA *sakanaP;
    int i;
    int j;
    for (i = 0; i < MB4_SAKANA_GROUP_MAX; i++) {
        sakanaP = &mb4_Work.sakana[i][0];
        if (mb4ev_SakanaTbl[i].bodyF == 0) {
            for (j = 0; j < mb4ev_SakanaTbl[i].num; j++, sakanaP++) {
                sakanaP->center = mb4ev_SakanaTbl[i].center;
            }
        }
    }
}

int MB4_SakanaCreate(int type)
{
    MBEFFECTDATA *dataP;
    MBEFFECT *effP;
    HU3DMODEL *modelP;
    int i;
    if (mb4_Work.sakanaEffMdlId == -1) {
        return -1;
    }
    modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
    effP = modelP->hookData;
    for (dataP = effP->data, i = 0; i < effP->num; i++, dataP++) {
        if (!dataP->dispF) {
            break;
        }
    }
    if (i >= effP->num) {
        return -1;
    }
    dataP->dispF = TRUE;
    dataP->pos.x = dataP->pos.y = dataP->pos.z = 0.0f;
    dataP->rot.x = dataP->rot.y = dataP->rot.z = 0.0f;
    dataP->scale = 100.0f;
    dataP->animBank = type;
    dataP->color.r = dataP->color.g = dataP->color.b = dataP->color.a = 255;
    return i;
}

void MB4_SakanaPosSet(int no, float x, float y, float z)
{
    HU3DMODEL *modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
    MBEFFECT *effP = modelP->hookData;
    MBEFFECTDATA *dataP = &effP->data[no];
    dataP->pos.x = x;
    dataP->pos.y = y;
    dataP->pos.z = z;
}

void MB4_SakanaOffsetSet(int no, float x, float y, float z)
{
    HU3DMODEL *modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
    MBEFFECT *effP = modelP->hookData;
    MBEFFECTDATA *dataP = &effP->data[no];
    dataP->rot.x = x;
    dataP->rot.y = y - 90.0f;
    dataP->rot.z = z;
}

void MB4_SakanaLenSet(int no, float len)
{
    HU3DMODEL *modelP = &Hu3DData[mb4_Work.sakanaEffMdlId];
    MBEFFECT *effP = modelP->hookData;
    MBEFFECTDATA *dataP = &effP->data[no];
    dataP->scale = 100.0f * len;
}

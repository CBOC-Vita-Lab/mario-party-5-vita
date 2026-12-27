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

#include "REL/w04sDll.h"


// Masu event flags
#define MB4EV_MASU_IRUKA MASU_FLAG_BIT(0)
#define MB4EV_MASU_IRUKA_GOAL MASU_FLAG_BIT(1)
#define MB4EV_MASU_IRUKA2_GOAL MASU_FLAG_BIT(3)
#define MB4EV_MASU_PUKU2 MASU_FLAG_BIT(4)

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

typedef struct MB4Work_s {
    int mapMdlId; //0x00
    int mdlId1; //0x04
    int unk8; //0x08 (unused in story)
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
    MB4_BUBBLE_TIMER playerBubble[GW_PLAYER_MAX]; //0x58
    MB4_BUBBLE_TIMER capBubble; //0x88 (wait = counter, num = timer, count = rand)
    int capBubbleCapNo; //0x94
    int capBubbleMdlId; //0x98
    int capBubbleLoopF; //0x9C
    int capBubbleFlag; //0xA0
    MB4_BUBBLE_TIMER capBubble2; //0xA4
    int capBubble2CapNo; //0xB0
    int capBubble2MdlId; //0xB4
    int capBubble2Flag; //0xB8
    MB4_BUBBLE_TIMER pointBubble[MB4_BUBBLE_POINT_MAX]; //0xBC
    MB4_BUBBLE_TIMER puku2Bubble; //0x158
    MB4_BUBBLE_TIMER irukaBubble; //0x164
    MB4_SAKANA sakana[MB4_SAKANA_GROUP_MAX][MB4_SAKANA_MAX]; //0x170
    int sakanaEffMdlId; //0x7F70
    int sakanaHookMdlId; //0x7F74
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
void MB4Ev_Iruka(int playerNo);
int MB4_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, int endF);
void MB4_CoinDispUpdate(int playerNo, int coinNum, int dispF);
void MB4Ev_IrukaBubbleCreate(int playerNo, HuVecF *pos);
void MB4Ev_PlayerBubbleCreate(int playerNo);
void MB4_CapsuleEffHook(int capsuleNo, int type, int mdlId, int flag1, int flag2, int flag3);
void MB4_CapsuleBubbleUpdate(void);
float MB4_AngleDiff(float a, float b);
float MB4_AngleLerp(float a, float b, float step);
float fn_1_6E74(float t, float a, float b);
void MB4_ModelMtxSet(MBMODELID mdlId, Mtx *mtx);
void MB4_PlayerMtxSet(s16 playerNo, Mtx *mtx);
void MB4_ModelStub(HU3DMODEL *modelP);
float MB4_BezierCalc(float t, float a, float b, float c);
void MB4_BezierCalcV(float t, float *a, float *b, float *c, float *out);
void MB4_HermiteCalc(float t, float *p0Coef, float *p1Coef, float *m0Coef, float *m1Coef);
float fn_1_7564(float t, float p0, float p1, float p2, float p3, float d);
void MB4_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out);
float MB4_HermiteSlopeCalc(float t, float p0, float p1, float p2, float p3);
float MB4_PathNextTimeGet(float t, HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d);
float fn_1_7CF4(float t, float p0, float p1, float p2, float p3);
float fn_1_7E28(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
float MB4_PathTimeGet(float time, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3);
void MB4_CoinInit(void);
static void MB4_CoinUpdate(OMOBJ *obj);
void MB4_CoinClose(void);
int MB4_CoinNumGet(void);
int MB4_CoinCreate(HuVecF *srcPos, HuVecF *dstPos, float gravity, int maxTime);
void MB4_CoinEffInit(void);
static void MB4_CoinEffUpdate(OMOBJ *obj);
void MB4_CoinEffClose(void);
int MB4_CoinEffNumGet(void);
void MB4_CoinEffBlendModeSet(int blendMode);
int MB4_CoinEffCreate(HuVecF pos, HuVecF vel, GXColor color, float scale, float speed, float gravity);
void MB4_BubbleEffInit(void);
static void MB4_BubbleEffUpdate(OMOBJ *obj);
void MB4_BubbleEffClose(void);
int MB4_BubbleEffCreate(HuVecF *pos, int life, float scale);
void MB4_SakanaInit(void);
static void MB4_SakanaDraw(HU3DMODEL *modelP, Mtx *mtx);
void MB4_SakanaClose(void);
void MB4_SakanaOffsetInit(void);
void MB4_SakanaPosInit(void);
int MB4_SakanaCreate(int type);
void MB4_SakanaPosSet(int no, float x, float y, float z);
void MB4_SakanaOffsetSet(int no, float x, float y, float z);
void MB4_SakanaLenSet(int no, float len);

static HuVecF mb4ev_Iruka1Path[100] = {
    { -4600.0f, 1300.0f, -900.0f },
    { -4573.034f, 1215.942f, -794.85f },
    { -4544.73f, 1132.205f, -689.8f },
    { -4513.416f, 1049.226f, -585.01f },
    { -4477.566f, 967.475f, -480.72f },
    { -4435.419f, 887.62f, -377.35f },
    { -4384.58f, 810.739f, -275.66f },
    { -4323.074f, 738.184f, -176.79f },
    { -4249.07f, 672.183f, -81.97f },
    { -4160.644f, 617.657f, 7.49f },
    { -4058.945f, 578.597f, 90.56f },
    { -3944.98f, 561.026f, 164.61f },
    { -3823.432f, 568.291f, 227.2f },
    { -3699.797f, 597.694f, 278.49f },
    { -3578.163f, 647.115f, 318.11f },
    { -3459.058f, 707.638f, 349.44f },
    { -3341.585f, 773.989f, 374.69f },
    { -3224.757f, 843.131f, 395.06f },
    { -3107.58f, 912.766f, 411.43f },
    { -2989.013f, 980.773f, 424.23f },
    { -2867.965f, 1044.797f, 433.81f },
    { -2743.589f, 1102.422f, 440.47f },
    { -2615.203f, 1150.621f, 444.48f },
    { -2483.086f, 1187.473f, 447.73f },
    { -2348.475f, 1213.249f, 454.57f },
    { -2213.311f, 1227.102f, 473.29f },
    { -2081.168f, 1232.415f, 509.11f },
    { -1957.498f, 1231.019f, 567.86f },
    { -1851.292f, 1225.498f, 654.06f },
    { -1763.937f, 1219.431f, 759.23f },
    { -1694.664f, 1214.386f, 877.27f },
    { -1640.016f, 1210.498f, 1002.92f },
    { -1596.901f, 1207.319f, 1133.08f },
    { -1563.512f, 1204.522f, 1266.16f },
    { -1540.919f, 1201.896f, 1401.55f },
    { -1528.823f, 1199.182f, 1538.2f },
    { -1526.122f, 1196.246f, 1675.26f },
    { -1533.445f, 1192.971f, 1812.16f },
    { -1552.651f, 1189.182f, 1948.05f },
    { -1589.148f, 1184.45f, 2080.26f },
    { -1641.263f, 1178.752f, 2206.74f },
    { -1710.92f, 1171.903f, 2324.09f },
    { -1798.882f, 1163.809f, 2428.28f },
    { -1903.649f, 1154.56f, 2516.1f },
    { -2022.11f, 1144.44f, 2584.75f },
    { -2149.236f, 1133.875f, 2635.01f },
    { -2280.944f, 1123.16f, 2670.97f },
    { -2415.632f, 1112.423f, 2693.74f },
    { -2552.093f, 1101.768f, 2703.95f },
    { -2688.82f, 1091.436f, 2697.05f },
    { -2824.026f, 1081.525f, 2676.92f },
    { -2956.389f, 1072.172f, 2643.12f },
    { -3083.968f, 1063.592f, 2594.07f },
    { -3203.715f, 1056.114f, 2527.62f },
    { -3309.018f, 1050.414f, 2439.71f },
    { -3393.361f, 1047.014f, 2331.75f },
    { -3455.068f, 1045.914f, 2209.62f },
    { -3494.793f, 1046.942f, 2078.71f },
    { -3514.608f, 1049.839f, 1943.33f },
    { -3516.697f, 1054.371f, 1806.49f },
    { -3502.782f, 1060.369f, 1670.29f },
    { -3473.965f, 1067.733f, 1536.37f },
    { -3429.652f, 1076.524f, 1406.73f },
    { -3369.243f, 1086.809f, 1283.95f },
    { -3293.864f, 1098.483f, 1170.1f },
    { -3202.549f, 1111.615f, 1069.02f },
    { -3095.122f, 1126.004f, 985.74f },
    { -2974.3f, 1140.465f, 923.35f },
    { -2844.74f, 1153.207f, 880.98f },
    { -2710.435f, 1162.641f, 855.45f },
    { -2573.958f, 1167.527f, 843.04f },
    { -2436.802f, 1166.807f, 840.4f },
    { -2299.857f, 1159.412f, 844.67f },
    { -2163.769f, 1144.101f, 853.37f },
    { -2029.225f, 1119.318f, 864.15f },
    { -1897.25f, 1083.095f, 874.53f },
    { -1769.587f, 1033.109f, 881.67f },
    { -1648.902f, 967.666f, 882.65f },
    { -1535.579f, 890.392f, 877.24f },
    { -1428.51f, 805.261f, 865.81f },
    { -1325.802f, 715.8f, 848.75f },
    { -1225.205f, 625.121f, 826.32f },
    { -1124.34f, 536.198f, 798.69f },
    { -1020.825f, 452.239f, 765.9f },
    { -912.448f, 377.062f, 728.06f },
    { -797.591f, 315.291f, 685.56f },
    { -675.965f, 271.969f, 639.4f },
    { -549.439f, 250.277f, 591.32f },
    { -421.237f, 247.636f, 542.77f },
    { -293.426f, 259.594f, 494.53f },
    { -166.838f, 282.362f, 446.87f },
    { -41.67f, 313.172f, 399.83f },
    { 82.119f, 350.086f, 353.37f },
    { 204.255f, 392.945f, 307.6f },
    { 325.221f, 439.427f, 262.32f },
    { 445.375f, 488.293f, 217.37f },
    { 564.767f, 539.297f, 172.73f },
    { 683.414f, 592.263f, 128.39f },
    { 801.814f, 645.861f, 84.15f },
    { 920.001f, 700.0f, 40.0f },
};
static HuVecF mb4ev_Iruka2Path[100] = {
    { 30.0f, 1300.0f, -1720.0f },
    { -47.566f, 1238.304f, -1649.92f },
    { -125.145f, 1176.869f, -1579.63f },
    { -202.737f, 1115.75f, -1509.08f },
    { -280.367f, 1055.518f, -1437.81f },
    { -358.027f, 996.322f, -1365.71f },
    { -435.711f, 938.232f, -1292.75f },
    { -513.417f, 881.719f, -1218.58f },
    { -591.103f, 827.912f, -1142.41f },
    { -668.706f, 776.704f, -1064.41f },
    { -746.137f, 728.8f, -984.19f },
    { -823.236f, 685.211f, -901.23f },
    { -899.702f, 647.404f, -814.89f },
    { -974.847f, 618.029f, -724.2f },
    { -1047.915f, 598.881f, -629.22f },
    { -1118.603f, 591.128f, -530.88f },
    { -1186.982f, 595.538f, -430.72f },
    { -1253.854f, 610.659f, -330.6f },
    { -1320.317f, 634.523f, -231.91f },
    { -1387.563f, 664.981f, -135.59f },
    { -1456.694f, 699.925f, -42.16f },
    { -1528.565f, 737.493f, 48.12f },
    { -1603.721f, 776.158f, 135.23f },
    { -1682.624f, 814.692f, 219.03f },
    { -1765.479f, 852.021f, 299.49f },
    { -1850.618f, 888.18f, 378.07f },
    { -1937.204f, 923.24f, 455.57f },
    { -2024.679f, 957.266f, 532.54f },
    { -2112.543f, 989.893f, 609.67f },
    { -2200.01f, 1021.283f, 687.75f },
    { -2286.826f, 1051.634f, 766.95f },
    { -2372.656f, 1080.806f, 847.67f },
    { -2456.146f, 1108.152f, 931.42f },
    { -2537.599f, 1134.236f, 1017.5f },
    { -2616.829f, 1159.014f, 1106.04f },
    { -2691.322f, 1181.394f, 1199.22f },
    { -2761.465f, 1201.833f, 1296.05f },
    { -2827.299f, 1220.443f, 1396.22f },
    { -2886.777f, 1236.524f, 1500.8f },
    { -2938.752f, 1250.159f, 1609.57f },
    { -2984.883f, 1262.201f, 1721.06f },
    { -3024.678f, 1272.698f, 1835.21f },
    { -3054.541f, 1281.331f, 1952.54f },
    { -3075.056f, 1288.738f, 2071.83f },
    { -3085.615f, 1295.173f, 2192.37f },
    { -3084.213f, 1300.79f, 2313.38f },
    { -3068.217f, 1305.828f, 2433.4f },
    { -3034.502f, 1310.627f, 2549.82f },
    { -2979.893f, 1315.628f, 2658.11f },
    { -2903.412f, 1321.292f, 2752.13f },
    { -2808.775f, 1327.729f, 2827.56f },
    { -2702.295f, 1334.355f, 2884.86f },
    { -2588.762f, 1340.644f, 2926.45f },
    { -2471.083f, 1346.236f, 2954.49f },
    { -2351.045f, 1350.864f, 2970.46f },
    { -2229.864f, 1354.278f, 2975.18f },
    { -2108.797f, 1355.756f, 2966.56f },
    { -1989.408f, 1354.891f, 2945.38f },
    { -1873.189f, 1351.241f, 2911.53f },
    { -1762.601f, 1343.93f, 2863.08f },
    { -1661.895f, 1331.746f, 2797.57f },
    { -1577.712f, 1313.429f, 2713.26f },
    { -1516.148f, 1288.789f, 2612.46f },
    { -1477.864f, 1259.183f, 2501.71f },
    { -1459.951f, 1226.047f, 2386.67f },
    { -1458.94f, 1190.313f, 2270.88f },
    { -1472.018f, 1152.467f, 2156.41f },
    { -1497.278f, 1112.674f, 2044.6f },
    { -1534.048f, 1070.77f, 1936.77f },
    { -1581.927f, 1026.417f, 1834.46f },
    { -1640.686f, 979.221f, 1739.39f },
    { -1711.573f, 928.4f, 1655.1f },
    { -1797.968f, 872.935f, 1590.9f },
    { -1896.463f, 815.329f, 1550.87f },
    { -2002.128f, 758.524f, 1534.83f },
    { -2110.603f, 704.582f, 1539.08f },
    { -2219.414f, 654.16f, 1557.54f },
    { -2328.029f, 606.422f, 1583.09f },
    { -2436.758f, 560.742f, 1611.79f },
    { -2546.105f, 516.521f, 1640.44f },
    { -2656.529f, 473.412f, 1666.5f },
    { -2768.341f, 431.944f, 1689.06f },
    { -2881.765f, 393.235f, 1708.2f },
    { -2996.979f, 358.541f, 1724.05f },
    { -3114.077f, 329.244f, 1736.66f },
    { -3233.005f, 306.908f, 1745.99f },
    { -3353.539f, 294.068f, 1751.71f },
    { -3474.806f, 292.229f, 1753.9f },
    { -3595.535f, 303.276f, 1752.5f },
    { -3713.979f, 328.487f, 1747.56f },
    { -3828.605f, 367.124f, 1739.47f },
    { -3938.836f, 416.572f, 1728.86f },
    { -4044.712f, 474.442f, 1716.29f },
    { -4146.529f, 538.916f, 1702.17f },
    { -4244.685f, 608.609f, 1686.83f },
    { -4339.625f, 682.438f, 1670.51f },
    { -4431.524f, 759.848f, 1653.35f },
    { -4521.49f, 839.392f, 1635.69f },
    { -4610.758f, 919.682f, 1617.84f },
    { -4700.0f, 1000.0f, 1600.0f },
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
static HuVecF mb4ev_RBokPosTbl[1] = { { -3100.0f, -150.0f, 2450.0f } };
static f32 mb4ev_RBokRotYTbl[1] = { 0.0f };
static HuVecF mb4ev_YaziPosTbl[3] = {
    { -2240.0f, 1167.0f, -972.0f },
    { -3724.0f, 1010.0f, -1010.0f },
    { -2511.0f, 515.0f, -78.0f },
};
static f32 mb4ev_YaziRotTbl[3] = { 8.0f, -12.0f, 18.0f };
static HuVecF mb4ev_YaziExtPosTbl[1] = { { -1303.0f, 7.0f, 545.0f } };
static f32 mb4ev_YaziExtRotTbl[1] = { 35.0f };
static HuVecF mb4ev_HasigoPosTbl[2] = {
    { -3856.0f, 480.0f, -32.0f },
    { -2610.0f, 0.0f, 560.0f },
};
static HuVecF mb4ev_HasigoRotTbl[2] = {
    { -10.0f, -5.0f, 0.0f },
    { -5.0f, 30.0f, 0.0f },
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
static HuVecF mb4ev_Sango3PosTbl[4] = {
    { -2614.0f, -71.0f, 1954.0f },
    { -3877.0f, -56.0f, 1192.0f },
    { -2702.0f, 1002.0f, -1719.0f },
    { -1320.0f, 692.0f, -1024.0f },
};
static HuVecF mb4ev_Sango3RotTbl[4] = {
    { 56.0f, -7.0f, -14.0f },
    { 59.0f, -47.0f, 12.0f },
    { 0.0f, 0.0f, 0.0f },
    { 87.0f, 0.0f, -158.0f },
};
static HuVecF mb4ev_Sango3ScaleTbl[4] = {
    { 1.2f, 1.2f, 1.2f },
    { 1.22f, 1.34f, 1.22f },
    { 1.3f, 1.3f, 1.3f },
    { 1.15f, 1.15f, 1.15f },
};
static HuVecF mb4ev_Sango4PosTbl[2] = {
    { -2660.0f, 83.0f, 1906.0f },
    { -2600.0f, 985.0f, -1485.0f },
};
static HuVecF mb4ev_Sango4RotTbl[2] = {
    { 31.0f, -12.0f, -8.0f },
    { 9.0f, 23.0f, 0.0f },
};
static f32 mb4ev_Sango4ScaleTbl[2] = { 1.0f, 1.35f };
static HuVecF mb4ev_Sango5PosTbl[2] = {
    { -1407.0f, 828.0f, -1003.0f },
    { -2140.0f, 1146.0f, -1255.0f },
};
static HuVecF mb4ev_Sango5RotTbl[2] = {
    { 50.0f, -7.0f, 0.0f },
    { -76.0f, 246.0f, 67.0f },
};
static f32 mb4ev_Sango5ScaleTbl[2] = { 1.23f, 1.37f };
static HuVecF mb4ev_LeftSango5PosTbl[2] = {
    { -3823.0f, 985.0f, -1068.0f },
    { -2380.0f, -109.0f, 2013.0f },
};
static HuVecF mb4ev_LeftSango5RotTbl[2] = {
    { 16.0f, -6.0f, 0.0f },
    { 42.0f, 9.0f, -2.0f },
};
static f32 mb4ev_LeftSango5ScaleTbl[2] = { 1.17f, 1.51f };
static HuVecF mb4ev_Hitode1PosTbl[3] = {
    { -1452.0f, -201.0f, 2038.0f },
    { -2525.0f, 287.0f, 356.0f },
    { -2327.0f, 298.0f, 252.0f },
};
static HuVecF mb4ev_Hitode1RotTbl[3] = {
    { 0.0f, 0.0f, 0.0f },
    { 90.0f, 24.0f, 0.0f },
    { 90.0f, 31.0f, 0.0f },
};
static f32 mb4ev_Hitode1ScaleTbl[3] = { 1.0f, 0.57f, 0.34f };
static HuVecF mb4ev_Hitode2PosTbl[3] = {
    { -3313.0f, 1497.0f, -929.0f },
    { -3429.0f, 1445.0f, -950.0f },
    { -3188.0f, 1445.0f, -906.0f },
};
static HuVecF mb4ev_Hitode2RotTbl[3] = {
    { 90.0f, -10.0f, 0.0f },
    { 85.0f, -9.0f, 29.0f },
    { 85.0f, 9.0f, 151.0f },
};
static f32 mb4ev_Hitode2ScaleTbl[3] = { 1.0f, 0.65f, 0.65f };
static HuVecF mb4ev_KaisooPosTbl[2] = {
    { -1570.0f, 455.0f, 57.0f },
    { -1075.0f, 1089.0f, -1404.0f },
};
static HuVecF mb4ev_KaisooRotTbl[2] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f },
};
static f32 mb4ev_KaisooScaleTbl[2] = { 1.0f, 1.0f };
static HuVecF openingRot = { -33.0f, 0.0f, 0.0f };
static HuVecF openingOfs = { -2172.0f, 240.0f, 1423.0f };
static f32 openingZoom = 7314.0f;
static HuVecF mapViewRot = { -78.0f, 20.0f, 0.0f };
static HuVecF mapViewPos = { -2189.0f, 95.0f, 812.0f };
static f32 mapViewZoom = 7511.0f;
static HuVecF lbl_1_data_EE4[4] = {
    { -9.0f, 30.000002f, 65.0f },
    { 9.0f, 30.000002f, 65.0f },
    { -9.0f, 30.000002f, 65.0f },
    { 9.0f, 30.000002f, 65.0f },
};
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
static s32 mb4ev_IrukaRotYPathNo[2] = { 11, 12 };
static s32 mb4ev_IrukaRotXPathNo[2] = { 19, 16 };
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
static OMOBJ *mb4_MainObj;
static OMOBJ *mb4_CoinObj;
static OMOBJ *mb4_CoinEffObj;
static OMOBJ *mb4_BubbleEffObj;
static OMOBJ *mb4_SakanaObj;
static float mb4_CoinMaxDist[3];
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
    GWPartyFSet(FALSE);
    MBObjectSetup(MBNO_WORLD_4, MB4_Create, MB4_Kill);
}

#define MB4_STUB(mdlId) MB4_ModelStub(&Hu3DData[MBModelIdGet(mdlId)])

void MB4_Create(void)
{
    int mdlId;
    int i;
    int motTbl[16];
    int boardNo = MBBoardNoGet();
    MB4_BUBBLE_TIMER *timerP;
    int hu3dId;
    HuAudSndGrpSetSet(MSM_GRP_BD4);
    MBMasuCreate(W04S_DATA(0));
    mdlId = MBModelCreate(W04S_DATA(0x01), NULL, FALSE);
    mb4_Work.mapMdlId = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04S_DATA(0x13), NULL, FALSE);
    mb4_Work.mdlId1 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04S_DATA(0x10), NULL, FALSE);
    mb4_Work.mdlId4 = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x14), NULL, FALSE);
    mb4_Work.mdlId5 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04S_DATA(0x15), NULL, FALSE);
    mb4_Work.puku1MdlId = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04S_DATA(0x16), NULL, FALSE);
    mb4_Work.puku2MdlId = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x17), NULL, FALSE);
    mb4_Work.mdlId8 = mdlId;
    MBMotionTimeSet(mdlId, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MB4_STUB(mdlId);
    for (i = 0; i < 1; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x07), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_RBokPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_RBokRotYTbl[i], 0.0f);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x18), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_YaziPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, mb4ev_YaziRotTbl[i], 0.0f);
    }
    for (i = 0; i < 1; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x18), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_YaziExtPosTbl[i]);
        MBModelRotSet(mdlId, 0.0f, 180.0f + mb4ev_YaziExtRotTbl[i], 0.0f);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x04), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_HasigoPosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_HasigoRotTbl[i]);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x1E), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango1PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango1RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango1ScaleTbl[i], mb4ev_Sango1ScaleTbl[i], mb4ev_Sango1ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x1F), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango2PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango2RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango2ScaleTbl[i], mb4ev_Sango2ScaleTbl[i], mb4ev_Sango2ScaleTbl[i]);
        if (i != 0) {
            MBModelLayerSet(mdlId, 1);
        }
    }
    for (i = 0; i < 4; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x20), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango3PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango3RotTbl[i]);
        MBModelScaleSetV(mdlId, &mb4ev_Sango3ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x21), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango4PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango4RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango4ScaleTbl[i], mb4ev_Sango4ScaleTbl[i], mb4ev_Sango4ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x22), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Sango5PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Sango5RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Sango5ScaleTbl[i], mb4ev_Sango5ScaleTbl[i], mb4ev_Sango5ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x22), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_LeftSango5PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_LeftSango5RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_LeftSango5ScaleTbl[i], mb4ev_LeftSango5ScaleTbl[i], mb4ev_LeftSango5ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x23), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Hitode1PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Hitode1RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Hitode1ScaleTbl[i], mb4ev_Hitode1ScaleTbl[i], mb4ev_Hitode1ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 3; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x24), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_Hitode2PosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_Hitode2RotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_Hitode2ScaleTbl[i], mb4ev_Hitode2ScaleTbl[i], mb4ev_Hitode2ScaleTbl[i]);
        MBModelLayerSet(mdlId, 1);
    }
    for (i = 0; i < 2; i++) {
        mdlId = MBModelCreate(W04S_DATA(0x25), NULL, TRUE);
        MBModelPosSetV(mdlId, &mb4ev_KaisooPosTbl[i]);
        MBModelRotSetV(mdlId, &mb4ev_KaisooRotTbl[i]);
        MBModelScaleSet(mdlId, mb4ev_KaisooScaleTbl[i], mb4ev_KaisooScaleTbl[i], mb4ev_KaisooScaleTbl[i]);
        MBModelAttrSet(mdlId, HU3D_MOTATTR_LOOP);
        MBModelLayerSet(mdlId, 1);
    }
    mdlId = MBModelCreate(W04S_DATA(0x09), NULL, FALSE);
    mb4_Work.kaiMdlId[0] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[0]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04S_DATA(0x0A), NULL, FALSE);
    mb4_Work.kaiMdlId[1] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[1]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04S_DATA(0x0B), NULL, FALSE);
    mb4_Work.kaiMdlId[2] = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_KaiPosTbl[2]);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mdlId = MBModelCreate(W04S_DATA(0x0C), NULL, FALSE);
    mb4_Work.irukaMdlId[0] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x0D), NULL, FALSE);
    mb4_Work.irukaMdlId[1] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x0E), NULL, FALSE);
    mb4_Work.irukaMdlId[2] = mdlId;
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x12), NULL, FALSE);
    mb4_Work.mdlIdF = mdlId;
    MBModelLayerSet(mdlId, 1);
    motTbl[0] = W04S_DATA(0x28);
    motTbl[1] = W04S_DATA(0x29);
    motTbl[2] = -1;
    mdlId = MBModelCreate(W04S_DATA(0x27), motTbl, FALSE);
    mb4_Work.puku2CapMdlId = mdlId;
    MBModelPosSetV(mdlId, &mb4ev_Puku2Pos);
    MBModelRotSet(mdlId, 0.0f, -45.0f, 0.0f);
    MBModelScaleSet(mdlId, 2.0f, 2.0f, 2.0f);
    MBMotionNoSet(mdlId, 1, HU3D_MOTATTR_LOOP);
    motTbl[0] = W04S_DATA(0x2B);
    motTbl[1] = W04S_DATA(0x2C);
    motTbl[2] = W04S_DATA(0x2D);
    motTbl[3] = -1;
    mdlId = MBModelCreate(W04S_DATA(0x2A), motTbl, FALSE);
    mb4_Work.mdlId11 = mdlId;
    MBMotionNoSet(mdlId, 1, HU3D_MOTATTR_LOOP);
    hu3dId = MBModelIdGet(mdlId);
    Hu3DModelClusterAttrSet(hu3dId, 0, -0x3FFFFFFF);
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mdlId, FALSE);
    motTbl[0] = W04S_DATA(0x2F);
    motTbl[1] = -1;
    mdlId = MBModelCreate(W04S_DATA(0x2E), motTbl, FALSE);
    mb4_Work.mdlId12 = mdlId;
    MBModelAttrSet(mdlId, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mdlId, FALSE);
    mdlId = MBModelCreate(W04S_DATA(0x0F), motTbl, FALSE);
    mb4_Work.itemHookMdlId = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 2);
    mdlId = MBModelCreate(W04S_DATA(0x26), motTbl, FALSE);
    mb4_Work.mdlId14 = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 1);
    MB4_STUB(mdlId);
    mdlId = MBModelCreate(W04S_DATA(0x11), motTbl, FALSE);
    mb4_Work.coinMdlId = mdlId;
    MBModelDispSet(mdlId, FALSE);
    MBModelLayerSet(mdlId, 1);
    MB4_BubbleEffInit();
    timerP = &mb4_Work.playerBubble[0];
    for (i = 0; i < GW_PLAYER_MAX; i++, timerP++) {
        timerP->wait = 10.0f * (60.0f * MBCapsuleEffRandF());
        timerP->num = 5.0f + (10.0f * MBCapsuleEffRandF());
        timerP->count = frand();
    }
    timerP = &mb4_Work.capBubble;
    timerP->num = 0;
    timerP->count = frand();
    mb4_Work.capBubbleCapNo = -1;
    mb4_Work.capBubbleMdlId = -1;
    mb4_Work.capBubbleFlag = 0;
    mb4_Work.capBubbleLoopF = 0;
    timerP = &mb4_Work.capBubble2;
    timerP->num = 0;
    timerP->count = frand();
    mb4_Work.capBubble2CapNo = -1;
    mb4_Work.capBubble2MdlId = -1;
    mb4_Work.capBubble2Flag = 0;
    timerP = &mb4_Work.pointBubble[0];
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
    MBScrollInit(W04S_DATA(0x30), 20000.0f, 0.0f);
    MBLightHookSet(MB4_LightSet, MB4_LightReset);
    MBCapsuleColCreate(W04S_DATA(0x31));
    MBBranchFlagSet(0);
    MBMasuPathCheckHookSet(MB4_MasuPathCheck);
    HuDataDirClose(W04S_DATA(0));
    MBMasuWalkPreHookSet(MB4Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB4Ev_MasuWalkPost);
    MBMasuHatenaHookSet((MASUPLAYERHOOK)MB4Ev_MasuHatena);
    mb4_MainObj = MBAddObj(32768, 0, 0, MB4_MainObjUpdate);
    MBOpeningViewSet(&openingRot, &openingOfs, openingZoom);
    MBMapViewCameraSet(&mapViewRot, &mapViewPos, mapViewZoom);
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

// NONMATCHING: temp register (r0/r3) assignment differs
static void MB4_MainObjUpdate(OMOBJ *obj)
{
    int i;
    MB4_BUBBLE_TIMER *timerP;
    HuVecF pos;
    HuVecF scale;
    HuVecF emitPos;
    int life;

    if (MBKillCheck() || mb4_MainObj == NULL) {
        omDelObj(mbObjMan, obj);
        mb4_MainObj = NULL;
        return;
    }
    timerP = &mb4_Work.playerBubble[0];
    for (i = 0; i < GW_PLAYER_MAX; i++, timerP++) {
        // ORIGINAL BUG: pos is read before MBPlayerPosGet fills it (uninitialized stack), and y is tested twice instead of z
        if ((pos.x != 0.0f || pos.y != 0.0f || pos.y != 0.0f) && MBPlayerMotionNoGet(i) != 10 && MBPlayerMotionNoGet(i) != 6 && MBModelDispGet(MBPlayerModelGet(i))) {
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
                life = 120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()));
                MB4_BubbleEffCreate(&mb4ev_BubbleEmitPosTbl[i], life, 1.5f * (0.5f + MBCapsuleEffRandF()));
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
                life = 120.0f * (1.0f + (0.5f * MBCapsuleEffRandF()));
                MB4_BubbleEffCreate(&emitPos, life, 1.5f * (0.5f + MBCapsuleEffRandF()));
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
                life = 120.0f * (1.0f + (0.5f * MBCapsuleEffRandF()));
                MB4_BubbleEffCreate(&emitPos, life, 1.5f * (0.5f + MBCapsuleEffRandF()));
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
    int lightId;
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
    lightId = Hu3DGLightCreate(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, color.r, color.g, color.b);
    Hu3DGLightInfinitytSet(lightId);
}

void MB4_LightReset(void)
{
}

void MB4Ev_MasuHatena(int playerNo)
{
    s16 masuId = GwPlayer[playerNo].masuId;
    MASU *masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    // ORIGINAL BUG: (flag & 1) | 4 is always nonzero, so every Hatena space runs the dolphin ride
    if ((masuP->flag & MB4EV_MASU_IRUKA) | MASU_FLAG_BIT(2)) {
        MB4Ev_Iruka(playerNo);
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

// NONMATCHING: FPR assignment differs
void MB4Ev_Iruka(int playerNo)
{
    Mtx mtx;
    HuVecF playerPos;
    HuVecF startPos;
    HuVecF goalPos;
    HuVecF rideOfs;
    HuVecF splinePos;
    HuVecF tmp;
    HuVecF rot;
    HuVecF segA;
    HuVecF segB;
    HuVecF rotStart;
    HuVecF rotSeg;
    HuVecF rotTarget;
    HuVecF rotPrev;
    int motNo[3];
    double diffYaw;
    int stepNum;
    int p1;
    int goalFlag;
    MASU *masuP;
    float t;
    float len;
    int i;
    HuVecF *path;
    int phase;
    int phaseTime;
    int pathNum;
    int j;
    int flipF;
    int p0;
    int p2;
    int p3;
    int k;
    int goalMasuId;
    int seNo;
    int pathIdx;
    s16 masuId;

    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    if (MBMasuFlagGet(MASU_LAYER_DEFAULT, masuId) & MB4EV_MASU_IRUKA) {
        path = mb4ev_Iruka1Path;
        pathNum = 100;
        goalFlag = MB4EV_MASU_IRUKA_GOAL;
        pathIdx = 0;
    } else {
        path = mb4ev_Iruka2Path;
        pathNum = 100;
        goalFlag = MB4EV_MASU_IRUKA2_GOAL;
        pathIdx = 1;
    }
    motNo[0] = MBPlayerMotionCreate(playerNo, CHARMOT_HSF_c000m1_376);
    motNo[1] = MBPlayerMotionCreate(playerNo, CHARMOT_HSF_c000m1_435);
    motNo[2] = MBPlayerMotionCreate(playerNo, CHARMOT_HSF_c000m1_354);
    for (i = 1; i <= MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        if (goalFlag & MBMasuFlagGet(MASU_LAYER_DEFAULT, i)) {
            break;
        }
    }
    if (i > MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        i = masuId;
    }
    goalMasuId = i;
    MBMasuPosGet(MASU_LAYER_DEFAULT, goalMasuId, &goalPos);
    MBModelAttrReset(mb4_Work.mdlId12, HU3D_MOTATTR_PAUSE);
    MBModelPosSetV(mb4_Work.mdlId12, &path[0]);
    MBMotionNoSet(mb4_Work.mdlId12, 1, HU3D_MOTATTR_LOOP);
    MBModelDispSet(mb4_Work.mdlId12, TRUE);
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, NULL, 2000.0f, -1.0f, 63);
    MBCameraMotionWait();
    VECSubtract(&path[1], &path[0], &tmp);
    len = HuMagXZVecF(&tmp);
    rot.x = HuAtan(len, tmp.y) - 90.0f;
    rot.y = HuAtan(tmp.x, tmp.z);
    rot.z = 0.0f;
    rotTarget = rot;
    rotPrev = rotTarget;
    flipF = 0;
    phase = 0;
    for (i = 0; i < pathNum - 1; i++) {
        segA = path[i];
        segB = path[i + 1];
        p0 = i - 1;
        p1 = i;
        p2 = i + 1;
        p3 = i + 2;
        if (p0 < 0) {
            p0 = i;
        }
        if (p2 > pathNum - 1) {
            p2 = pathNum - 1;
        }
        if (p3 > pathNum - 1) {
            p3 = pathNum - 1;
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
        if (diffYaw > 90.0f) {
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
        stepNum = MB4_PathNextTimeGet(1.0f, &path[p0], &path[p1], &path[p2], &path[p3]) / 30.000002f;
        for (j = 1; j <= stepNum; j++) {
            t = (float)j / (float)stepNum;
            MB4_HermiteCalcV(t, &path[p0], &path[p1], &path[p2], &path[p3], &splinePos);
            rotTarget.x = fn_1_6E74(t, rotStart.x, rotSeg.x);
            rotTarget.y = fn_1_6E74(t, rotStart.y, rotSeg.y);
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
                    if (i >= mb4ev_IrukaRotYPathNo[pathIdx]) {
                        HuAudFXPlay(0x5F1);
                        MBPlayerMotionNoShiftSet(playerNo, motNo[0], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
                        MBPlayerPosFixEvent(playerNo, goalMasuId, FALSE);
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
                        MBPlayerMotionNoShiftSet(playerNo, motNo[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
                        MBPlayerPosSetV(playerNo, &rideOfs);
                        phase++;
                        phaseTime = 0;
                    }
                    break;
                case 2:
                    MBPlayerPosSetV(playerNo, &rideOfs);
                    MBPlayerRotSetV(playerNo, &rot);
                    if (i >= pathNum - mb4ev_IrukaRotXPathNo[pathIdx]) {
                        MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, NULL, 2000.0f, -1.0f, 10);
                        MBPlayerMotionNoShiftSet(playerNo, motNo[2], 0.0f, 8.0f, HU3D_MOTATTR_NONE);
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
    MBCameraMotionWait();
    MBPlayerPosSetV(playerNo, &goalPos);
    MBPlayerRotSet(playerNo, 0.0f, 0.0f, 0.0f);
    GwPlayer[playerNo].masuId = goalMasuId;
    HuPrcSleep(60);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    MBModelAttrSet(mb4_Work.mdlId12, HU3D_MOTATTR_PAUSE);
    MBModelDispSet(mb4_Work.mdlId12, FALSE);
    HuPrcSleep(60);
    if (motNo[0] != -1) {
        MBPlayerMotionKill(playerNo, motNo[0]);
    }
    if (motNo[1] != -1) {
        MBPlayerMotionKill(playerNo, motNo[1]);
    }
    if (motNo[2] != -1) {
        MBPlayerMotionKill(playerNo, motNo[2]);
    }
}

// NONMATCHING: event script, stack layout not verified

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
        motNo = MBPlayerMotionCreate(playerNo, CHARMOT_HSF_c000m1_356);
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

// NONMATCHING: playerNo/life register swap
void MB4Ev_IrukaBubbleCreate(int playerNo, HuVecF *pos)
{
    Mtx mtx;
    HuVecF ofs;
    int life;
    int charNo;
    charNo = GwPlayer[playerNo].charNo;
    Hu3DModelObjMtxGet(MBModelIdGet(MBPlayerModelGet(playerNo)), "ske_head", mtx);
    ofs.x = mb4ev_IrukaBubbleOfsTbl[charNo].z;
    ofs.y = mb4ev_IrukaBubbleOfsTbl[charNo].y;
    ofs.z = mb4ev_IrukaBubbleOfsTbl[charNo].x;
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&ofs, pos, &ofs);
    life = 120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()));
    MB4_BubbleEffCreate(&ofs, life, mb4ev_IrukaTPLvlScaleTbl[charNo] * (0.3f + (0.7f * MBCapsuleEffRandF())));
}

// NONMATCHING: playerNo/life register swap
void MB4Ev_PlayerBubbleCreate(int playerNo)
{
    static HuVecF lbl_1_data_10C0 = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    HuVecF ofs;
    int life;
    int charNo;
    charNo = GwPlayer[playerNo].charNo;
    Hu3DModelObjMtxGet(MBModelIdGet(MBPlayerModelGet(playerNo)), "ske_head", mtx);
    ofs.x = mb4ev_IrukaBubbleOfsTbl[charNo].z;
    ofs.y = mb4ev_IrukaBubbleOfsTbl[charNo].y;
    ofs.z = mb4ev_IrukaBubbleOfsTbl[charNo].x;
    MTXMultVec(mtx, &ofs, &ofs);
    VECAdd(&ofs, &lbl_1_data_10C0, &ofs);
    life = 120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()));
    MB4_BubbleEffCreate(&ofs, life, mb4ev_IrukaTPLvlScaleTbl[charNo] * (0.3f + (0.7f * MBCapsuleEffRandF())));
}

#define MB4_BUBBLE_LIFE() ((int)(120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()))))

// NONMATCHING: life local lands in a higher callee-saved register than original
void MB4_CapsuleEffHook(int capsuleNo, int type, int mdlId, int flag1, int flag2, int flag3)
{
    HuVecF pos;
    HuVecF rot;
    HuVecF ofs;
    Mtx mtx;
    float angle;
    int i;
    int life;

    switch (capsuleNo) {
        case 38:
        case 34:
            mb4_Work.capBubbleLoopF = 0;
            switch (type) {
                case 3:
                case 4:
                    mb4_Work.capBubble.num = 8.0f + (5.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble.count = frand();
                    mb4_Work.capBubble.wait = 0;
                    mb4_Work.capBubbleCapNo = 34;
                    mb4_Work.capBubbleMdlId = mdlId;
                    mb4_Work.capBubbleFlag = flag1;
                    break;
                case 1:
                case 2:
                    mb4_Work.capBubbleCapNo = -1;
                    mb4_Work.capBubbleMdlId = -1;
                    break;
            }
            if (type == 4) {
                mb4_Work.capBubbleLoopF = 1;
                return;
            }
            break;
        case -99:
            mb4_Work.capBubble2Flag = 0;
            switch (type) {
                case 3:
                case 4:
                    mb4_Work.capBubble2.num = 8.0f + (5.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble2.count = frand();
                    mb4_Work.capBubble2.wait = 0;
                    mb4_Work.capBubble2CapNo = -99;
                    mb4_Work.capBubble2MdlId = mdlId;
                    break;
                case 1:
                case 2:
                    mb4_Work.capBubble2CapNo = -1;
                    mb4_Work.capBubble2MdlId = -1;
                    break;
            }
            if (type == 4) {
                mb4_Work.capBubble2Flag = 1;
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
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
                    }
                    return;
                case 6:
                    for (i = 0; i < 32; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 1.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.y += 1.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.z += 0.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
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
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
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
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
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
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
                    }
                    return;
                case 6:
                    for (i = 0; i < 64; i++) {
                        MBModelPosGet(mdlId, &pos);
                        pos.x += 2.0f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.y += 2.0f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        pos.z += 0.5f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
                    }
                    return;
            }
            break;
        default:
            switch (type) {
                case 3:
                    mb4_Work.capBubble.num = 12.0f + (4.0f * MBCapsuleEffRandF());
                    mb4_Work.capBubble.count = frand();
                    mb4_Work.capBubbleCapNo = capsuleNo;
                    mb4_Work.capBubbleMdlId = mdlId;
                    mb4_Work.capBubbleFlag = flag1;
                    return;
                case 8:
                    if (capsuleNo == 25) {
                        MBModelPosGet(mdlId, &pos);
                        angle = 360.0f * MBCapsuleEffRandF();
                        pos.x += 0.4f * (100.0 * HuSin(angle));
                        pos.z += 0.4f * (100.0 * HuCos(angle));
                        pos.y += 0.2f * (100.0f * (MBCapsuleEffRandF() - 0.5f));
                        life = MB4_BUBBLE_LIFE();
                        MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
                        return;
                    }
                    MBModelPosGet(mdlId, &pos);
                    angle = 360.0f * MBCapsuleEffRandF();
                    pos.x += 0.6f * (100.0 * HuSin(angle));
                    pos.z += 0.6f * (100.0 * HuCos(angle));
                    pos.y -= 0.2f * (100.0f * MBCapsuleEffRandF());
                    life = MB4_BUBBLE_LIFE();
                    MB4_BubbleEffCreate(&pos, life, 0.75f * (0.8f + MBCapsuleEffRandF()));
                    return;
                case 1:
                case 2:
                    mb4_Work.capBubbleCapNo = -1;
                    mb4_Work.capBubbleMdlId = -1;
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
                Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubbleMdlId), hookName, mtx); \
                MTXMultVec(mtx, &ofsV, &pos); \
                life = MB4_BUBBLE_LIFE(); \
                MB4_BubbleEffCreate(&pos, life, 0.75f * (scaleBase + MBCapsuleEffRandF())); \
                if (--timerP->num <= 0) { \
                    mb4_Work.capBubbleMdlId = -1; \
                    return; \
                } \
            } \
        } \
        break;

// NONMATCHING: life local lands in a higher callee-saved register than original
void MB4_CapsuleBubbleUpdate(void)
{
    static HuVecF lbl_1_data_10D8 = { 0.0f, 350.0f, 350.0f };
    static HuVecF lbl_1_data_10E4 = { 0.0f, 10.0f, 30.000002f };
    static HuVecF lbl_1_data_10F0 = { 0.0f, 0.0f, 30.000002f };
    static HuVecF lbl_1_data_10FC = { 0.0f, 20.0f, 40.0f };
    static HuVecF lbl_1_data_1108 = { 0.0f, 20.0f, 40.0f };
    static HuVecF lbl_1_data_1114 = { 0.0f, 20.0f, 40.0f };
    static HuVecF lbl_1_data_1120 = { 0.0f, 20.0f, 50.0f };
    static HuVecF lbl_1_data_112C = { 0.0f, 10.0f, 60.000004f };
    static HuVecF lbl_1_data_1138 = { 0.0f, 20.0f, 50.0f };
    static HuVecF lbl_1_data_1144 = { 0.0f, 20.0f, 50.0f };
    static HuVecF lbl_1_data_1150 = { 0.0f, 10.0f, 50.0f };
    static HuVecF lbl_1_data_115C = { 70.0f, 40.0f, 0.0f };
    static HuVecF lbl_1_data_1168[2][2] = {
        { { -9.0f, 30.000002f, 65.0f }, { 9.0f, 30.000002f, 65.0f } },
        { { -9.0f, 30.000002f, 65.0f }, { 9.0f, 30.000002f, 65.0f } },
    };
    HuVecF pos;
    Mtx mtx;
    int life;
    int i;
    int j;
    int tblNo;
    MB4_BUBBLE_TIMER *timerP;

    if (mb4_Work.capBubble2CapNo != -1 && mb4_Work.capBubble2MdlId != -1) {
        timerP = &mb4_Work.capBubble2;
        if (MBModelDispGet(mb4_Work.capBubble2MdlId) == 0) {
            mb4_Work.capBubble2CapNo = -1;
            mb4_Work.capBubble2MdlId = -1;
            timerP->num = 0;
        }
        if (timerP->num > 0) {
            timerP->count++;
            if (--timerP->wait <= 0 && (timerP->count & 3) == 0) {
                HuVecF ofs = { 65.0f, -20.0f, 0.0f };
                Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubble2MdlId), "ske_head", mtx);
                MTXMultVec(mtx, &ofs, &pos);
                life = MB4_BUBBLE_LIFE();
                MB4_BubbleEffCreate(&pos, life, 1.2f * (0.3f + (0.7f * MBCapsuleEffRandF())));
                if (--timerP->num <= 0) {
                    if (mb4_Work.capBubble2Flag != 0) {
                        timerP->num = 8.0f + (5.0f * MBCapsuleEffRandF());
                        timerP->count = frand();
                        timerP->wait = 180.0f + (3.0f * (60.0f * MBCapsuleEffRandF()));
                    } else {
                        mb4_Work.capBubble2MdlId = -1;
                    }
                }
            }
        }
    }
    if (mb4_Work.capBubbleCapNo == -1 || mb4_Work.capBubbleMdlId == -1) {
        return;
    }
    timerP = &mb4_Work.capBubble;
    switch (mb4_Work.capBubbleCapNo) {
        MB4_CAPBUBBLE_CASE(4, "jyan", lbl_1_data_10D8, 0.5f)
        MB4_CAPBUBBLE_CASE(6, "nose", lbl_1_data_10E4, 0.5f)
        MB4_CAPBUBBLE_CASE(10, "head", lbl_1_data_10F0, 0.5f)
        MB4_CAPBUBBLE_CASE(13, "noko_head", lbl_1_data_10FC, 0.5f)
        MB4_CAPBUBBLE_CASE(15, "body", lbl_1_data_1108, 0.5f)
        MB4_CAPBUBBLE_CASE(17, "noko_head", lbl_1_data_1114, 0.5f)
        MB4_CAPBUBBLE_CASE(20, "neck", lbl_1_data_1120, 0.5f)
        MB4_CAPBUBBLE_CASE(23, "neck", lbl_1_data_112C, 0.5f)
        MB4_CAPBUBBLE_CASE(24, "neck", lbl_1_data_1138, 0.5f)
        MB4_CAPBUBBLE_CASE(25, "j_uekuti", lbl_1_data_1144, 0.5f)
        MB4_CAPBUBBLE_CASE(31, "head", lbl_1_data_1150, 0.5f)
        MB4_CAPBUBBLE_CASE(37, "ske_head", lbl_1_data_115C, 0.5f)
        case 34:
            if (timerP->num > 0 && (timerP->count++, --timerP->wait <= 0) && (timerP->count & 3) == 0) {
                if (mb4_Work.capBubbleFlag == 0) {
                    Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubbleMdlId), "ns_hed", mtx);
                } else {
                    Hu3DModelObjMtxGet(MBModelIdGet(mb4_Work.capBubbleMdlId), "ns_hed", mtx);
                }
                if (mb4_Work.capBubbleFlag == 0) {
                    tblNo = 0;
                } else {
                    tblNo = 1;
                }
                for (j = 0; j < 2; j++) {
                    // ORIGINAL BUG?: table components are copied reversed (x<-z, z<-x)
                    pos.x = lbl_1_data_1168[tblNo][j].z;
                    pos.y = lbl_1_data_1168[tblNo][j].y;
                    pos.z = lbl_1_data_1168[tblNo][j].x;
                    MTXMultVec(mtx, &pos, &pos);
                    life = MB4_BUBBLE_LIFE();
                    MB4_BubbleEffCreate(&pos, life, 0.75f * (0.5f + MBCapsuleEffRandF()));
                }
                if (--timerP->num <= 0) {
                    if (mb4_Work.capBubbleLoopF != 0) {
                        timerP->num = 8.0f + (5.0f * MBCapsuleEffRandF());
                        timerP->count = frand();
                        timerP->wait = 180.0f + (3.0f * (60.0f * MBCapsuleEffRandF()));
                        return;
                    }
                    mb4_Work.capBubbleMdlId = -1;
                }
            }
            break;
    }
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

float fn_1_6E74(float t, float a, float b)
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

float fn_1_7564(float t, float p0, float p1, float p2, float p3, float d)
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
    out->x = fn_1_7564(t, p0->x, p1->x, p2->x, p3->x, d);
    out->y = fn_1_7564(t, p0->y, p1->y, p2->y, p3->y, d);
    out->z = fn_1_7564(t, p0->z, p1->z, p2->z, p3->z, d);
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

float fn_1_7CF4(float t, float p0, float p1, float p2, float p3)
{
    float mid1 = 0.5f*((p2+(p1-p0))-p1);
    float mid2 = 0.5f*((p2+(p1-p0))-p1);
    float a = mid1+((2.0f*p1)-(2.0f*p2))+mid2;
    float b = (((-3.0f*p1)+(3.0f*p2))-(2.0f*mid1))-mid2;
    float c = mid1;
    return (t*((3.0f*a)*t))+(2.0f*b*t)+c;
}

float fn_1_7E28(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
{
    float x = fn_1_7CF4(t, p0->x, p1->x, p2->x, p3->x);
    float y = fn_1_7CF4(t, p0->y, p1->y, p2->y, p3->y);
    float z = fn_1_7CF4(t, p0->z, p1->z, p2->z, p3->z);
    return sqrtf((x*x)+(y*y)+(z*z));
}

float MB4_PathTimeGet(float time, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3)
{
    float min = 0;
    float max = time;
    int numStep = 16;
    float stepHalfW = (max-min)/numStep;
    float stepSize = stepHalfW+stepHalfW;
    float totalLen = fn_1_7E28(min, p0, p1, p2, p3)+fn_1_7E28(max, p0, p1, p2, p3);
    int i;
    float t;
    for(i=1, t=min+stepHalfW; i<numStep; i += 2, t += stepSize) {
        totalLen += fn_1_7E28(t, p0, p1, p2, p3)*4;
    }
    for(i=2, t=min+stepSize; i<numStep; i += 2, t += stepSize) {
        totalLen += fn_1_7E28(t, p0, p1, p2, p3)*2;
    }
    return (stepHalfW/3)*totalLen;
}


void MB4_CoinInit(void)
{
    OMOBJ *obj;
    void *coinHead;
    MB4_COIN *coin;
    int i;
    int j;
    obj = mb4_CoinObj = MBAddObj(32768, 0, 0, MB4_CoinUpdate);
    coinHead = obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MB4_COIN) * MB4_COIN_MAX, HU_MEMNUM_OVL);
    coin = coinHead;
    memset(coin, 0, sizeof(MB4_COIN) * MB4_COIN_MAX);
    mb4_CoinMaxDist[0] = 100.0f;
    mb4_CoinMaxDist[1] = 170.0f;
    mb4_CoinMaxDist[2] = 0.0f;
    for (i = 0; i < MB4_COIN_MAX; i++, coin++) {
        if (i == 0) {
            coin->mdlId = Hu3DModelCreateData(BOARD_HSF_coin);
        } else {
            coin->mdlId = Hu3DModelLink(*(int *)coinHead);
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

// NONMATCHING: minor register difference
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
                        0.0f);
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

// NONMATCHING: minor register difference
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
    HU3DMODEL *modelP;
    ANIMDATA *animP;
    int i;
    obj = MBAddObj(32768, 1, 0, MB4_BubbleEffUpdate);
    mb4_BubbleEffObj = obj;
    animP = HuSprAnimRead(HuDataReadNum(W04S_DATA(0x32), HU_MEMNUM_OVL));
    obj->data = animP;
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

// NONMATCHING: minor register difference
int MB4_BubbleEffCreate(HuVecF *pos, int life, float scale)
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
    ANIMDATA *animP;
    HU3DMODEL *modelP;
    MBEFFECT *effP;
    MBEFFECTDATA *dataP;
    MB4_SAKANA *sakanaP;
    int i;
    int j;

    animP = HuSprAnimRead(HuDataReadNum(W04S_DATA(0x34), HU_MEMNUM_OVL));
    mb4_Work.sakanaEffMdlId = MBEffCreate(animP, 128);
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
                        sakanaP->mdlId = MBModelCreate(W04S_DATA(0x1A), NULL, TRUE);
                        break;
                    case 1:
                        sakanaP->mdlId = MBModelCreate(W04S_DATA(0x1B), NULL, TRUE);
                        break;
                    case 2:
                        sakanaP->mdlId = MBModelCreate(W04S_DATA(0x1C), NULL, TRUE);
                        break;
                    default:
                        sakanaP->mdlId = MBModelCreate(W04S_DATA(0x1D), NULL, TRUE);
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

static void MB4_SakanaDraw(HU3DMODEL *modelP, Mtx *mtx)
{
    MB4_SAKANA *sakanaP;
    MBEFFECTDATA *effDataP;
    MBEFFECT *effP;
    int j;
    int k;
    float dist;
    float speed;
    float angle;
    float rotZ;
    int life;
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
                                life = 120.0f * (1.0f + (0.2f * MBCapsuleEffRandF()));
                                MB4_BubbleEffCreate(&scr, life, sakanaP->scale * (0.5f + MBCapsuleEffRandF()));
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
                            effDataP->pos = sakanaP->pos;
                            effDataP->rot = sakanaP->rot;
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

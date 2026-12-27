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
#include <string.h>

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
    int sisof2F; //0x9C
    int rainbowF; //0xA0
    int unkA4; //0xA4
    int unkA8; //0xA8
    float motTime; //0xAC
    int cloudRot[5]; //0xB0
} MB2_WORK;

static f32 mb2ev_Rainbow1VtxTbl[30] = {
    1250.0f, 300.0f, 3100.0f,
    1199.568f, 326.661f, 3026.67f,
    1148.407f, 349.08f, 2952.47f,
    1096.113f, 362.72f, 2876.98f,
    1043.026f, 361.417f, 2800.94f,
    990.766f, 342.337f, 2726.77f,
    940.614f, 308.92f, 2656.17f,
    892.531f, 266.645f, 2588.89f,
    845.905f, 219.419f, 2523.88f,
    800.0f, 170.0f, 2460.0f,
};

static f32 mb2ev_Rainbow2VtxTbl[60] = {
    -1200.0f, 700.0f, 1300.0f,
    -1291.964f, 743.942f, 1346.68f,
    -1382.014f, 788.448f, 1396.43f,
    -1466.921f, 834.131f, 1453.48f,
    -1539.02f, 881.278f, 1524.7f,
    -1580.467f, 928.213f, 1616.64f,
    -1563.531f, 969.423f, 1716.98f,
    -1474.897f, 992.177f, 1776.6f,
    -1364.581f, 1002.961f, 1777.13f,
    -1270.675f, 1015.835f, 1720.79f,
    -1224.387f, 1036.946f, 1622.16f,
    -1216.906f, 1066.805f, 1514.74f,
    -1235.444f, 1106.81f, 1412.06f,
    -1276.334f, 1159.136f, 1322.23f,
    -1335.749f, 1221.672f, 1251.04f,
    -1407.514f, 1287.394f, 1195.65f,
    -1489.253f, 1350.859f, 1152.84f,
    -1582.244f, 1404.255f, 1121.02f,
    -1688.228f, 1434.387f, 1103.3f,
    -1799.999f, 1440.0f, 1100.0f,
};

static f32 mb2ev_Rainbow3VtxTbl[60] = {
    -1800.0f, 1540.0f, -500.0f,
    -1880.726f, 1563.051f, -541.46f,
    -1955.005f, 1599.109f, -585.33f,
    -2018.179f, 1650.931f, -630.78f,
    -2068.714f, 1715.038f, -676.44f,
    -2105.92f, 1788.005f, -721.6f,
    -2127.28f, 1867.937f, -765.21f,
    -2132.73f, 1951.81f, -806.18f,
    -2123.829f, 2036.928f, -844.0f,
    -2104.256f, 2121.417f, -879.28f,
    -2075.773f, 2204.186f, -912.54f,
    -2039.813f, 2284.551f, -944.38f,
    -1996.263f, 2361.491f, -975.14f,
    -1943.885f, 2433.059f, -1004.99f,
    -1881.315f, 2496.491f, -1033.5f,
    -1807.314f, 2547.403f, -1059.36f,
    -1722.491f, 2580.059f, -1080.52f,
    -1630.5f, 2587.105f, -1094.0f,
    -1538.823f, 2569.648f, -1099.21f,
    -1450.001f, 2540.0f, -1100.0f,
};

static f32 mb2ev_Rainbow4VtxTbl[60] = {
    1500.0f, 2550.0f, -1190.0f,
    1571.996f, 2561.101f, -1206.56f,
    1645.197f, 2559.717f, -1220.61f,
    1716.815f, 2541.587f, -1230.65f,
    1784.242f, 2510.155f, -1236.86f,
    1847.66f, 2470.814f, -1239.96f,
    1907.417f, 2425.963f, -1239.98f,
    1962.907f, 2376.073f, -1236.23f,
    2013.627f, 2321.839f, -1228.31f,
    2058.137f, 2263.345f, -1215.23f,
    2094.266f, 2200.936f, -1195.83f,
    2121.515f, 2136.194f, -1170.47f,
    2140.562f, 2070.692f, -1140.09f,
    2151.713f, 2005.668f, -1105.09f,
    2154.992f, 1942.429f, -1065.5f,
    2148.906f, 1883.279f, -1020.37f,
    2132.147f, 1831.016f, -969.85f,
    2104.564f, 1788.458f, -915.12f,
    2069.679f, 1755.229f, -858.07f,
    2030.0f, 1730.0f, -800.0f,
};

static f32 mb2ev_Rainbow5VtxTbl[60] = {
    1800.0f, 1420.0f, 1100.0f,
    1679.699f, 1414.27f, 1100.79f,
    1559.871f, 1403.632f, 1105.85f,
    1442.407f, 1382.131f, 1120.38f,
    1331.805f, 1344.757f, 1148.88f,
    1235.107f, 1289.613f, 1194.16f,
    1153.509f, 1224.39f, 1253.72f,
    1088.862f, 1155.699f, 1328.21f,
    1045.925f, 1091.566f, 1420.06f,
    1037.059f, 1044.713f, 1529.83f,
    1068.308f, 1018.265f, 1642.27f,
    1140.777f, 1006.366f, 1736.29f,
    1250.25f, 999.706f, 1782.19f,
    1366.816f, 987.142f, 1763.94f,
    1449.734f, 957.98f, 1684.69f,
    1480.7f, 914.25f, 1578.05f,
    1460.046f, 859.905f, 1473.98f,
    1389.962f, 800.882f, 1397.07f,
    1298.235f, 744.402f, 1343.53f,
    1200.001f, 690.001f, 1300.0f,
};

static f32 mb2ev_Zen2Rainbow1VtxTbl[60] = {
    -200.0f, 3900.0f, -1850.0f,
    -383.691f, 3957.388f, -1632.8f,
    -569.943f, 3999.349f, -1414.37f,
    -759.893f, 4006.413f, -1195.55f,
    -950.2f, 3960.654f, -982.16f,
    -1133.776f, 3852.119f, -786.17f,
    -1313.344f, 3704.046f, -613.26f,
    -1496.564f, 3535.799f, -464.05f,
    -1692.226f, 3361.214f, -340.09f,
    -1907.234f, 3192.807f, -242.57f,
    -2136.775f, 3033.594f, -164.17f,
    -2369.884f, 2878.006f, -88.92f,
    -2591.051f, 2717.305f, 7.43f,
    -2759.3f, 2543.466f, 164.07f,
    -2814.604f, 2361.217f, 379.6f,
    -2747.107f, 2177.241f, 590.41f,
    -2581.491f, 1995.222f, 741.25f,
    -2367.963f, 1822.911f, 834.65f,
    -2136.937f, 1659.382f, 898.31f,
    -1900.002f, 1500.002f, 949.99f,
};

static f32 mb2ev_Zen2Rainbow4VtxTbl[60] = {
    -200.0f, 3900.0f, -1850.0f,
    -429.937f, 3970.303f, -1578.29f,
    -664.641f, 4008.682f, -1304.64f,
    -903.124f, 3977.542f, -1034.33f,
    -1131.647f, 3852.676f, -783.26f,
    -1334.946f, 3668.717f, -546.05f,
    -1504.575f, 3467.395f, -296.84f,
    -1619.343f, 3292.86f, -2.01f,
    -1641.059f, 3162.092f, 334.31f,
    -1575.688f, 3022.238f, 661.69f,
    -1456.392f, 2836.731f, 949.09f,
    -1311.891f, 2613.394f, 1195.39f,
    -1155.236f, 2365.526f, 1408.74f,
    -992.286f, 2098.527f, 1592.37f,
    -826.821f, 1815.883f, 1748.34f,
    -660.925f, 1521.952f, 1881.41f,
    -495.239f, 1221.115f, 1998.37f,
    -329.903f, 916.088f, 2104.52f,
    -164.866f, 608.628f, 2203.94f,
    -0.002f, 300.004f, 2299.99f,
};

static f32 mb2ev_Zen2Rainbow7VtxTbl[60] = {
    -200.0f, 3900.0f, -1850.0f,
    -428.171f, 3969.886f, -1580.36f,
    -661.023f, 4008.65f, -1308.8f,
    -897.74f, 3979.474f, -1040.3f,
    -1124.033f, 3855.993f, -790.68f,
    -1314.348f, 3658.507f, -558.57f,
    -1441.333f, 3413.334f, -329.06f,
    -1464.622f, 3145.97f, -92.28f,
    -1351.601f, 2892.572f, 132.4f,
    -1103.064f, 2695.024f, 293.85f,
    -766.264f, 2590.652f, 349.17f,
    -409.103f, 2555.593f, 327.45f,
    -52.105f, 2540.375f, 282.93f,
    305.089f, 2513.975f, 247.59f,
    658.514f, 2449.893f, 248.89f,
    987.826f, 2324.067f, 314.62f,
    1275.066f, 2146.722f, 438.12f,
    1525.683f, 1941.645f, 595.15f,
    1753.355f, 1723.518f, 768.97f,
    1969.997f, 1500.003f, 949.99f,
};

static f32 mb2ev_Zen2Rainbow8VtxTbl[60] = {
    -0.0f, 3900.0f, -1850.0f,
    1.724f, 3958.553f, -1556.67f,
    13.029f, 4004.358f, -1261.4f,
    43.935f, 4023.525f, -964.78f,
    106.254f, 3998.353f, -673.98f,
    202.648f, 3920.42f, -402.53f,
    313.205f, 3799.751f, -152.51f,
    410.826f, 3645.382f, 84.0f,
    453.021f, 3458.88f, 312.27f,
    362.978f, 3263.239f, 511.81f,
    149.855f, 3102.214f, 642.03f,
    -106.456f, 2968.213f, 716.78f,
    -374.053f, 2841.098f, 756.98f,
    -639.687f, 2704.464f, 769.05f,
    -894.626f, 2548.588f, 758.76f,
    -1135.125f, 2372.01f, 739.07f,
    -1358.734f, 2173.846f, 732.35f,
    -1560.624f, 1956.744f, 768.15f,
    -1737.879f, 1729.674f, 847.89f,
    -1899.999f, 1500.002f, 949.99f,
};

static f32 mb2ev_Zen2Rainbow2VtxTbl[60] = {
    -0.0f, 3900.0f, -1850.0f,
    2.515f, 3963.649f, -1516.32f,
    19.071f, 3996.487f, -1179.0f,
    64.98f, 3962.608f, -845.2f,
    148.358f, 3837.864f, -542.24f,
    253.175f, 3643.807f, -284.68f,
    352.856f, 3413.188f, -56.35f,
    428.063f, 3160.465f, 157.45f,
    455.205f, 2894.713f, 366.28f,
    396.277f, 2633.664f, 572.97f,
    237.762f, 2403.402f, 764.54f,
    31.742f, 2195.484f, 936.66f,
    -183.519f, 1987.069f, 1096.75f,
    -369.07f, 1750.183f, 1253.09f,
    -489.389f, 1474.039f, 1408.27f,
    -540.721f, 1176.348f, 1562.24f,
    -527.638f, 876.381f, 1719.97f,
    -437.547f, 601.854f, 1895.82f,
    -249.679f, 407.549f, 2097.09f,
    -0.001f, 300.0f, 2299.99f,
};

static f32 mb2ev_Zen2Rainbow5VtxTbl[60] = {
    -0.0f, 3900.0f, -1850.0f,
    1.133f, 3952.1f, -1586.88f,
    9.213f, 3989.066f, -1321.44f,
    31.846f, 3993.611f, -1054.57f,
    75.903f, 3948.549f, -794.66f,
    143.143f, 3846.868f, -556.73f,
    228.091f, 3701.37f, -348.41f,
    325.933f, 3531.735f, -165.27f,
    433.899f, 3352.204f, 2.07f,
    553.506f, 3169.027f, 157.19f,
    691.426f, 2990.496f, 302.1f,
    863.059f, 2836.395f, 437.37f,
    1092.497f, 2755.268f, 543.01f,
    1356.83f, 2764.895f, 576.34f,
    1609.945f, 2700.367f, 558.61f,
    1759.182f, 2483.774f, 585.69f,
    1836.328f, 2238.497f, 660.58f,
    1888.745f, 1991.948f, 752.14f,
    1931.346f, 1745.822f, 849.86f,
    1970.0f, 1500.003f, 949.99f,
};

static f32 mb2ev_Zen2Rainbow6VtxTbl[60] = {
    200.0f, 3900.0f, -1850.0f,
    312.828f, 4037.487f, -1588.2f,
    436.923f, 4114.095f, -1308.74f,
    568.465f, 4077.719f, -1025.38f,
    682.508f, 3949.339f, -760.19f,
    756.823f, 3779.562f, -504.03f,
    780.306f, 3592.37f, -250.36f,
    748.015f, 3403.604f, 1.07f,
    663.736f, 3220.931f, 245.03f,
    535.257f, 3044.243f, 473.66f,
    363.229f, 2873.831f, 676.78f,
    143.024f, 2713.271f, 835.92f,
    -127.677f, 2574.293f, 916.45f,
    -424.691f, 2467.968f, 903.02f,
    -721.353f, 2379.62f, 837.35f,
    -1013.081f, 2288.386f, 754.83f,
    -1296.628f, 2161.15f, 699.83f,
    -1545.663f, 1970.648f, 725.01f,
    -1739.84f, 1740.978f, 821.54f,
    -1899.999f, 1500.002f, 949.99f,
};

static f32 mb2ev_Zen2Rainbow9VtxTbl[60] = {
    200.0f, 3900.0f, -1850.0f,
    321.057f, 4046.076f, -1569.27f,
    455.367f, 4117.304f, -1268.14f,
    595.575f, 4055.788f, -968.14f,
    721.198f, 3910.239f, -689.48f,
    824.595f, 3735.333f, -418.27f,
    900.756f, 3554.676f, -141.88f,
    944.238f, 3381.77f, 146.19f,
    952.703f, 3212.513f, 439.6f,
    927.023f, 3036.135f, 727.71f,
    867.757f, 2842.836f, 999.47f,
    778.95f, 2626.907f, 1244.83f,
    670.253f, 2388.708f, 1459.85f,
    553.617f, 2131.415f, 1646.93f,
    438.208f, 1855.854f, 1806.85f,
    332.712f, 1562.432f, 1939.51f,
    238.995f, 1255.835f, 2049.38f,
    154.32f, 941.033f, 2142.22f,
    75.653f, 621.574f, 2223.89f,
    0.001f, 300.004f, 2299.99f,
};

static f32 mb2ev_Zen2Rainbow3VtxTbl[60] = {
    200.0f, 3900.0f, -1850.0f,
    293.586f, 4017.404f, -1632.47f,
    394.429f, 4099.883f, -1403.07f,
    503.464f, 4110.866f, -1163.93f,
    613.226f, 4042.236f, -934.32f,
    725.561f, 3929.754f, -723.32f,
    849.838f, 3801.236f, -528.74f,
    1000.256f, 3674.096f, -353.0f,
    1200.559f, 3576.967f, -212.99f,
    1440.852f, 3519.787f, -119.88f,
    1683.247f, 3457.704f, -35.65f,
    1882.63f, 3337.981f, 86.4f,
    2018.671f, 3164.915f, 230.82f,
    2098.837f, 2957.397f, 372.46f,
    2130.558f, 2727.509f, 498.17f,
    2127.353f, 2486.419f, 606.01f,
    2102.257f, 2241.094f, 701.02f,
    2064.211f, 1994.374f, 787.94f,
    2018.829f, 1747.238f, 870.11f,
    1970.001f, 1500.003f, 949.99f,
};


static Point3d mb2ev_Emiter1Pos = { 0.0f, 200.0f, 2150.0f };
static Point3d mb2ev_Emiter2Pos = { -2925.0f, 1210.0f, -25.0f };
static Point3d openingRot = { -33.0f, 0.0f, 0.0f };
static Point3d openingOfs = { 0.0f, 1400.0f, 0.0f };
static f32 openingZoom = 20000.0f;
static Point3d mapViewRot = { -78.0f, 0.0f, 0.0f };
static Point3d mapViewPos = { 19.0f, -3.0f, 187.0f };
static f32 mapViewZoom = 19866.0f;
static Point3d lbl_1_data_CF8 = { 2675.0f, 1430.0f, 551.0f };
static char lbl_1_data_D04[] = "s_cloud00";
static char lbl_1_data_D0E[] = "sisof2";
static s32 mb2ev_RainbowNoTbl[11] = { 0, 1, 1, 2, 2, 3, 3, 4, 4, 0, 0 };
static s32 mb2ev_RainbowDirTbl[11] = { 0, 1, -1, 1, -1, 1, -1, 1, -1, 1, -1 };
static f32 *mb2ev_RainbowVtxTbl[5] = {
    mb2ev_Rainbow1VtxTbl,
    mb2ev_Rainbow2VtxTbl,
    mb2ev_Rainbow3VtxTbl,
    mb2ev_Rainbow4VtxTbl,
    mb2ev_Rainbow5VtxTbl,
};
static s32 mb2ev_RainbowVtxNumTbl[5] = { 10, 20, 20, 20, 20 };
static s32 mb2ev_RainbowRevF[5] = { 0, 0, 0, 0, 1 };
static f32 mb2ev_WindGuru2RotTbl[5] = { 0.0f, 180.0f, 90.0f, 0.0f, -90.0f };
static char lbl_1_data_DC0[] = "hazure";
static char lbl_1_data_DC7[] = "k_f3";
static char lbl_1_data_DCC[] = "k_f2";
static char lbl_1_data_DD1[] = "k_f1";
static char lbl_1_data_DD6[] = "k_f4";
static char *mb2ev_WindGuru2HookTbl[5] = { lbl_1_data_DC0, lbl_1_data_DC7, lbl_1_data_DCC, lbl_1_data_DD1, lbl_1_data_DD6 };
static Point3d mb2ev_DynamoPos = { 0.0f, 300.0f, 2150.0f };
static Point3d mb2ev_BiriQCapsulePos = { 0.0f, 250.0f, 1650.0f };
static char lbl_1_data_E08[] = "dynamo";
static char lbl_1_data_E0F[] = "suimon";
static char lbl_1_data_E16[] = "hs_a";
static char lbl_1_data_E1B[] = "hs_b";
static char lbl_1_data_E20[] = "hs_c";
static char lbl_1_data_E25[] = "hs_d";
static char lbl_1_data_E2A[] = "hs_e";
static char lbl_1_data_E2F[] = "hs_f";
static char lbl_1_data_E34[] = "hs_g";
static char lbl_1_data_E39[] = "hs_h";
#ifdef TARGET_PC
static char lbl_1_data_E3E[] = "hs_i"; /* the original has no end mark here, only two bytes of padding that happen to be 0: elsewhere the raft was not found */
#else
static char lbl_1_data_E3E[] = { 'h', 's', '_', 'i' };
#endif
static char *mb2ev_RainObjTbl[10] = {
    lbl_1_data_E0F, lbl_1_data_E16, lbl_1_data_E1B, lbl_1_data_E20, lbl_1_data_E25,
    lbl_1_data_E2A, lbl_1_data_E2F, lbl_1_data_E34, lbl_1_data_E39, lbl_1_data_E3E,
};
static s8 mb2ev_RainNoTbl[10] = { -1, 1, 2, 3, -1, -1, -1, -1, -1, -1 };
static s32 mb2ev_RainSwimLenTbl[10] = { 0, 240, 60, 180, 0, 90, 0, 0, 0, 0 };
static Point3d mb2ev_RainSwimMidPos = { -3570.0f, 1190.0f, -625.0f };
static Point3d mb2ev_RainSwimRightPos = { -2450.0f, 1210.0f, 500.0f };
static f32 mb2ev_RainSwimLeftPos[3] = { -3200.0f, 1620.0f, -250.0f };
static f32 mb2ev_RainSwimDefPos[3] = { 0.0f, 0.0f, 0.0f };
static f32 *mb2ev_Zen2RainbowVtxTbl[3][3] = {
    mb2ev_Zen2Rainbow1VtxTbl, mb2ev_Zen2Rainbow2VtxTbl, mb2ev_Zen2Rainbow3VtxTbl,
    mb2ev_Zen2Rainbow4VtxTbl, mb2ev_Zen2Rainbow5VtxTbl, mb2ev_Zen2Rainbow6VtxTbl,
    mb2ev_Zen2Rainbow7VtxTbl, mb2ev_Zen2Rainbow8VtxTbl, mb2ev_Zen2Rainbow9VtxTbl,
};
static s32 mb2ev_Zen2RainbowVtxNumTbl[3][3] = { 20, 20, 20, 20, 20, 20, 20, 20, 20 };
static s32 mb2ev_Zen2DestTbl[3][3] = { 0, 1, 2, 1, 2, 0, 2, 0, 1 };
static Point3d mb2ev_Zen2CoinBasePos = { 0.0f, 3917.0f, -2497.0f };
static char lbl_1_data_F48[] = "sisof1";
static s32 mb2ev_TimerGameMesId = -1;
static GXColor mb2ev_CoinEffColTbl[7] = {
    { 0xFF, 0x7F, 0x7F, 0xFF }, { 0xFF, 0x7F, 0x40, 0xFF }, { 0xFF, 0xFF, 0x7F, 0xFF }, { 0x7F, 0xFF, 0x7F, 0xFF },
    { 0x7F, 0x7F, 0xFF, 0xFF }, { 0x40, 0x40, 0xFF, 0xFF }, { 0xFF, 0x7F, 0xFF, 0xFF },
};
static f32 yajiAngleTbl[3] = { -45.0f, 0.0f, 45.0f };

static OMOBJ *mb2_MainObj;
static OMOBJ *mb2_CoinObj;
static OMOBJ *mb2_CoinEffObj;
static OMOBJ *mb2_SplashEffObj;
static OMOBJ *mb2_YajiObj;
static OMOBJ *mb2_RainbowObj;
static f32 mb2_CoinMaxDist[3];
static s32 mb2ev_TimerValue;
static s32 mb2ev_TimerObj;
static s16 mb2_PathValidF;
static s16 mb2_PathAllF;
static s16 mb2_PathLen;
static s16 mb2_PathMasuNo;
static u32 *mb2_SaveWorkP;
static MB2_WORK mb2_Work;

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
static HSFOBJECT *MB2_ModelObjPtrGet(HU3DMODEL *modelP, char *name);
static void MB2_SplashEffCreateRandX(Vec *pos, GXColor col, float rate, int layer);
static void MB2_CoinClose(void);
static void MB2_CoinEffClose(void);
static void MB2_SplashEffInit(void);
static void MB2_SplashEffClose(void);
static void MB2_YajiClose(void);
static void MB2_RainbowObjClose(void);

static void MB2_CoinEffUpdate(OMOBJ *obj);
static HU3DMODELID MB2_ParticleCreate(ANIMDATA *animP, s16 num);
static void ParticleDraw(HU3DMODEL *modelP, Mtx *mtx);
static void MB2_CoinUpdate(OMOBJ *obj);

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
static void MB2Ev_Rain(int playerNo);
static void MB2Ev_Zen2(int playerNo);
static void MB2Ev_Zen4(int playerNo);
static void MB2Ev_WindGuru2(int no, int playerNo);
static int MB2_WindGuru2MasuNoGet(int id, int base);
static int MB2Ev_Rainbow(int no, int playerNo);
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter); // TODO(shared header): include/game/sprite.h (declaration commented out)

static int MB2_RainbowMasuNoEndGet(int id);
static void MB2_TimerObjUpdate(OMOBJ *obj);
static void MB2_DentyuObjFlash(OMOBJ *obj);
static void MB2_WaterSplashUpdate(OMOBJ *obj);
static int MB2_WindGuru2MasuNoGet(int id, int base);
static BOOL MB2_PathCheck(int id);
static s16 MB2_PathLenGet(s16 id, s16 len, s16 allF);
static s16 PathCheck(s16 id, s16 len);
static void MB2_CoinDispUpdate(int playerNo, int coinNum, int maxNum);
static int MB2_MasuLinkGet(s16 id, s16 *linkTbl, BOOL linkF, BOOL tblF);
static float fn_1_BF54(float t, float a, float b);
static int MB2_CoinEffCreateColRand(HuVecF pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir);
static int MB2_CoinEffCreateRand(HuVecF pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir);
static void MB2_CoinEffInit(void);
static int MB2_RainbowObjCreate(HuVecF *pathTbl, int num, int revF);
static void MB2_RainbowObjInit(void);
static void MB2_RainbowObjAlphaSet(int no, u8 alpha);
static int MB2_RainbowObjVtxTopGet(int no, HuVecF **vtxPP);
static void MB2_YajiInit(HuVecF *pos);
static void MB2_YajiHiliteSet(int no);
static void MB2_YajiDispSet(BOOL dispF);
static void MB2_SplashEffInit(void);
static void MB2_SplashEffCreate(float scale, HuVecF *pos, HuVecF *vel, float rot, float accel, GXColor *color, int time, int layer);
static int MB2_CoinCreate(HuVecF *src, HuVecF *dst, float height, int maxTime);
static void MB2_CoinInit(void);
static int MB2_CoinNumGet(void);
static int MB2_CoinEffNumGet(void);
static int MB2_SplashEffNumGet(void);
static void MB2_CoinEffBlendModeSet(int blendMode);
static HU3DMODELID MB2_ParticleCopy(HU3DMODELID oldMdlId);
static void MB2_BezierCalcV(float t, float *a, float *b, float *c, float *out);
static void MB2_HermiteCalcV(float t, HuVecF *p0, HuVecF *p1, HuVecF *p2, HuVecF *p3, HuVecF *out);
static float MB2_AngleDiff(float a, float b);
static float MB2_AngleLerp(float a, float b, float step);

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

typedef struct MB2RainObj_s {
    HSFOBJECT *obj; //0x00
    MB2_HSFOBJ_HEAD backup; //0x04
    int mdlId; //0x68
    float dist; //0x6C
    float speed; //0x70
    float yOfs; //0x74
    int masuNo; //0x78
    int time; //0x7C
    int moveTime; //0x80
    int delay; //0x84
    int bezierF; //0x88
    HuVecF basePos; //0x8C
    HuVecF midOfs; //0x98
    HuVecF rightOfs; //0xA4
    HuVecF rot; //0xB0
    HuVecF masuPos; //0xBC
    HuVecF masuOfs; //0xC8
    int playerNum; //0xD4
    int playerNo[4]; //0xD8
    HuVecF playerOfs[4]; //0xE8
} MB2_RAIN_OBJ; //0x118

typedef struct MB2RainPlayer_s {
    int playerNo; //0x00
    int motNo; //0x04
    int time; //0x08
    int maxTime; //0x0C
    float dist; //0x10
    int bezierF; //0x14
    int doneF; //0x18
    HuVecF pos; //0x1C
    HuVecF rot; //0x28
    HuVecF vel; //0x34
    HuVecF startPos; //0x40
    HuVecF landPos; //0x4C
} MB2_RAIN_PLAYER; //0x58

typedef struct MB2RainMasu_s {
    int masuNo; //0x00
    HuVecF pos; //0x04
} MB2_RAIN_MASU; //0x10

typedef struct MB2Zen2Seg_s {
    float len; //0x00
    float lenSum; //0x04
    HuVecF startPos; //0x08
    HuVecF endPos; //0x14
    HuVecF rot; //0x20
    HuVecF prevRot; //0x2C
} MB2_ZEN2_SEG; //0x38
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

typedef struct MB2CoinEffWork_s {
    int mdlId;
    int num;
    ANIMDATA *animP;
} MB2_COIN_EFF_WORK;


void ObjectSetup(void)
{
    GWPartyFSet(TRUE);
    MBObjectSetup(MBNO_WORLD_2, MB2_Create, MB2_Kill);
}

static void MB2_Create(void)
{
    int boardNo = GwSystem.boardNo;
    int boardNo2 = boardNo;
    int mdlId;
    HuAudSndGrpSetSet(0xF);
    MBMasuCreate(0xCD0000);
    MBScrollInit(0xCD001B, 18000.0f, -500.0f);
    mb2_Work.mdlId[0] = mdlId = MBModelCreate(0xCD0001, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[1] = mdlId = MBModelCreate(0xCD0007, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    MBMotionSpeedSet(mdlId, 0.5f);
    mb2_Work.mdlId[2] = mdlId = MBModelCreate(0xCD000D, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[3] = mdlId = MBModelCreate(0xCD0010, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[4] = mdlId = MBModelCreate(0xCD0013, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.05f);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[5] = mdlId = MBModelCreate(0xCD0014, NULL, FALSE);
    mb2_Work.mdlId[6] = mdlId = MBModelCreate(0xCD000C, NULL, FALSE);
    mb2_Work.mdlId[11] = mdlId = MBModelCreate(0xCD001A, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[7] = mdlId = MBModelCreate(0xCD0015, NULL, FALSE);
    mb2_Work.mdlId[8] = mdlId = MBModelCreate(0xCD0016, NULL, FALSE);
    mb2_Work.mdlId[9] = mdlId = MBModelCreate(0xCD0017, NULL, FALSE);
    mb2_Work.mdlId[10] = mdlId = MBModelCreate(0xCD0018, NULL, FALSE);
    mb2_Work.mdlId[12] = mdlId = MBModelCreate(0xCD0002, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    mb2_Work.mdlId[13] = mdlId = MBModelCreate(0xCD0003, NULL, FALSE);
    mb2_Work.mdlId[14] = mdlId = MBModelCreate(0xCD0004, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    mb2_Work.mdlId[15] = mdlId = MBModelCreate(0xCD0005, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    MBMotionSpeedSet(mdlId, 0.5f);
    mb2_Work.mdlId[16] = mdlId = MBModelCreate(0xCD0006, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[17] = mdlId = MBModelCreate(0xCD0008, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelPosSet(mdlId, -2640.0f, 1250.0f, 900.0f);
    MBModelLayerSet(mdlId, 2);
    mb2_Work.mdlId[18] = mdlId = MBModelCreate(0xCD0008, NULL, TRUE);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBModelPosSet(mdlId, -2950.0f, 1300.0f, 800.0f);
    MBModelLayerSet(mdlId, 2);
    mb2_Work.mdlId[19] = mdlId = MBModelCreate(0xCD0009, NULL, FALSE);
    MBModelAttrSet(mdlId, 0x40000001);
    MBMotionSpeedSet(mdlId, 0.33f);
    mb2_Work.mdlId[20] = mdlId = MBModelCreate(0xCD000A, NULL, FALSE);
    MBModelPosSet(mdlId, -2930.0f, 1210.0f, 20.0f);
    MBModelRotSet(mdlId, 0.0f, 45.0f, 0.0f);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[21] = mdlId = MBModelCreate(0xCD000B, NULL, FALSE);
    MBModelPosSet(mdlId, -2930.0f, 1215.0f, 20.0f);
    MBModelAttrSet(mdlId, 0x40000001);
    mb2_Work.mdlId[22] = mdlId = MBModelCreate(0xCD000E, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    MBMotionTimeSet(mdlId, 0.0f);
    mb2_Work.mdlId[23] = mdlId = MBModelCreate(0xCD000F, NULL, FALSE);
    mb2_Work.mdlId[24] = mdlId = MBModelCreate(0xCD0011, NULL, FALSE);
    MBModelRotSet(mdlId, 0.0f, -50.0f, 0.0f);
    mb2_Work.mdlId[25] = mdlId = MBModelCreate(0xCD0012, NULL, FALSE);
    MBMotionSpeedSet(mdlId, 0.0f);
    mb2_Work.mdlId[26] = mdlId = MBModelCreate(0xCD0019, NULL, FALSE);
    mdlId = MBCapsuleColCreate(0xCD001C);
    mb2_Work.anim = HuSprAnimRead(HuDataReadNum(0xCD001D, 0x10000000));
    mb2_Work.dataP = NULL;
    mb2_Work.lightId = -1;
    mb2_Work.lightAlpha = 1.0f;
    mb2_Work.lightEnableF = TRUE;
    mb2_Work.sisof2F = TRUE;
    mb2_Work.rainbowF = TRUE;
    mb2_Work.unkA4 = 0;
    mb2_Work.cloudRot[0] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[1] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[2] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[3] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.cloudRot[4] = (s32)(360.0f * (0.007874016f * (f32)(frand() & 0x7F)));
    mb2_Work.motTime = 0.0f;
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
    HuDataDirClose(0xCD0000);
    MBBranchFlagSet(0x4000);
    MBLightHookSet(MB2_LightSet, MB2_LightReset);
    MBMasuWalkPreHookSet(MB2Ev_MasuWalkPre);
    MBMasuWalkPostHookSet(MB2Ev_MasuWalkPost);
    MBMasuHatenaHookSet(MB2Ev_MasuHatena);
    MBMasuPathCheckHookSet(MB2_MasuPathCheck);
    HuDataDirRead(0xB0000);
    mb2_MainObj = omAddObjEx(mbObjMan, -0x8000, 0, 0, -1, MB2_MainObjUpdate);
    MBAudFXEmiterCreate(0x5D0, &mb2ev_Emiter1Pos, FALSE);
    MBAudFXEmiterCreate(0x5DA, &mb2ev_Emiter2Pos, FALSE);
    MBOpeningViewSet(&openingRot, &openingOfs, openingZoom);
    MBMapViewCameraSet(&mapViewRot, &mapViewPos, mapViewZoom);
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
    Mtx mtx;
    HuVecF pos;
    HuVecF vel;
    MBCAMERA *camera;
    GXColor sprayCol;
    float splashRot;
    float scaleX, scaleY, scaleZ;
    HSFOBJECT *cloudObj;
    HU3DMODEL *modelP;
    float rate;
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
    cloudObj = MB2_ModelObjPtrGet(modelP, lbl_1_data_D04);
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
    if (mb2_Work.sisof2F) {
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
        MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
    }
    if (mb2_Work.rainbowF) {
        for (i = 0; i < 3; i++) {
            rate = 0.5f - (0.007874016f * (frand() & 0x7F));
            pos.x = -2925.0 + (1.5 * (100.0 * (rate * sin(-0.7853981633974483))));
            pos.y = 1210.0f + (0.25f * (100.0f * (0.5f - (0.007874016f * (frand() & 0x7F)))));
            pos.z = -25.0 + (1.5 * (100.0 * (rate * cos(-0.7853981633974483))));
            vel.x = vel.y = vel.z = 0.0f;
            rate = 64.0f * (0.007874016f * (frand() & 0x7F));
            sprayCol.r = 170.0f + rate;
            sprayCol.g = 170.0f + rate;
            sprayCol.b = 190.0f + rate;
            sprayCol.a = 64.0f + (63.0f * (0.007874016f * (frand() & 0x7F)));
            splashRot = (frand() & 1) ? 0.1f : -0.1f;
            if (i < 2 || ((++mb2_Work.unkA4) & 1) != 0) {
                int sizeF;
                if (i < 2) {
                    sizeF = 0;
                } else {
                    sizeF = 1;
                }
                MB2_SplashEffCreateRandX(&pos, sprayCol, 1.0f, sizeF);
            }
        }
    }
    if (mb2_Work.mdlId[3] != -1) {
        if (mb2_Work.motTime > 10.0f) {
            MBMotionTimeGet(mb2_Work.mdlId[3]) < 10.0f;
        }
        mb2_Work.motTime = MBMotionTimeGet(mb2_Work.mdlId[3]);
    }
    if (MBMotionSpeedGet(mb2_Work.mdlId[17]) > 0.0f && MBMotionEndCheck(mb2_Work.mdlId[17])) {
        MBMotionSpeedSet(mb2_Work.mdlId[17], 0.0f);
        MBMotionTimeSet(mb2_Work.mdlId[17], 0.0f);
    }
    if (MBMotionSpeedGet(mb2_Work.mdlId[18]) > 0.0f && MBMotionEndCheck(mb2_Work.mdlId[18])) {
        MBMotionSpeedSet(mb2_Work.mdlId[18], 0.0f);
        MBMotionTimeSet(mb2_Work.mdlId[18], 0.0f);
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
    u32 flag;
    u32 evNo;
    MASU *masuP;
    s16 masuId;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    flag = masuP->flag & 0xFFFF;
    if(flag & 0x70) {
        evNo = (flag & 0x70) >> 4;
        switch(evNo) {
            case 1:
                MB2Ev_Thunder(playerNo);
                break;
            
            case 2:
                MB2Ev_Rain(playerNo);
                break;
            
            case 3:
                MB2Ev_Zen2(playerNo);
                break;
            
            case 4:
                MB2Ev_Zen4(playerNo);
                break;
        }
    }
    if(flag & 0x380) {
        evNo = (flag & 0x380) >> 7;
        MB2Ev_WindGuru2(evNo, playerNo);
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
    u32 flag;
    MASU *masuP;
    s16 masuId;
    int rainbowNo;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    flag = masuP->flag & 0xFFFF;
    if(flag & 0x1000) {
        HuAudFXPlay(0x5CF);
        MBMotionTimeSet(mb2_Work.mdlId[17], 0);
        MBMotionSpeedSet(mb2_Work.mdlId[17], 1);
    }
    if(flag & 0x2000) {
        HuAudFXPlay(0x5CF);
        MBMotionTimeSet(mb2_Work.mdlId[18], 0);
        MBMotionSpeedSet(mb2_Work.mdlId[18], 1);
    }
    if(flag & 0xF) {
        rainbowNo = flag & 0xF;
        MB2Ev_Rainbow(rainbowNo, playerNo);
    }
    return 0;
}

static BOOL MB2_MasuPathCheck(s16 id, u32 flag, s16 *linkTbl, BOOL endF)
{
    int num;
    MASU *masuP;
    int i;
    int playerNo;
    int endId;
    if(flag & 0xF) {
        endId = MB2_RainbowMasuNoEndGet(id);
        if(endId == -1) {
            return -1;
        }
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
        for(i=0, num=0; i<masuP->linkNum; i++) {
            if(!(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & (MBBranchFlagGet()|0x06000000))) {
                linkTbl[num] = masuP->linkTbl[i];
                num++;
            }
        }
        playerNo = GwSystem.turnPlayerNo;
        if(playerNo < 0) {
            playerNo = 0;
        }
        if(MBPlayerCoinGet(playerNo) <= 5 || endF) {
            linkTbl[num] = endId;
            num++;
        }
        return num;
    }
    return -1;
}

// NONMATCHING: ~97%, only temp-register choice (r0/r3/r5) differs in int->float casts
static int MB2Ev_Rainbow(int no, int playerNo)
{
    HuVecF playerPos;
    HuVecF targetPos;
    HuVecF dir;
    HuVecF rot;
    float t;
    float len;
    float angle;
    float totalDist;
    float rotY;
    int i;
    int choice;
    int num;
    HuVecF *vtxTbl;
    int j;
    int rainbowNo;
    int endId;
    int rainbowId;
    s16 startId;
    int pathLenB;
    int next;
    int pathLenA;
    int maxLen;
    MASU *masuP;
    int idx;
    int moveNum;
    int doneF = 0;
    if(no <= 0 || no > 10) {
        return 0;
    }
    if(no == 10) {
        return 0;
    }
    startId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, startId);
    rainbowNo = mb2ev_RainbowNoTbl[no];
    endId = MB2_RainbowMasuNoEndGet(startId);
    if(endId == -1) {
        return 0;
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MB2_RainbowObjInit();
    rainbowId = MB2_RainbowObjCreate((HuVecF *)mb2ev_RainbowVtxTbl[rainbowNo], mb2ev_RainbowVtxNumTbl[rainbowNo], mb2ev_RainbowRevF[rainbowNo]);
    MB2_RainbowObjAlphaSet(rainbowId, 0);
    MB2_CoinEffInit();
    MBWalkNumDispSet(playerNo, FALSE);
    MBCameraFocusPlayerSet(playerNo);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    while(1) {
        if(no == 9) {
            choice = 0;
        } else {
            MBAudFXPlay(0x2F5);
            MBWinCreateChoice(1, 0x2E0000, 2, 0);
            MBTopWinAttrSet(0x10);
            if(MBPlayerCoinGet(playerNo) < 5) {
                MBTopWinChoiceDisable(0);
            }
            if(GwPlayer[playerNo].comF) {
                maxLen = (GwPlayer[playerNo].dif+1)*10;
                pathLenA = MB2_PathLenGet(startId, maxLen, 1);
                pathLenB = MB2_PathLenGet(endId, maxLen, 1);
                if(MBPlayerCoinGet(playerNo) < 5) {
                    choice = 1;
                } else if(pathLenA == -1 && pathLenB == -1) {
                    if(MB2_PathCheck(startId)) {
                        choice = 1;
                    } else if(MB2_PathCheck(endId)) {
                        choice = 0;
                    } else {
                        t = 0.6f+(0.4f*(GwPlayer[playerNo].dif/3.0f));
                        if(MBCapsuleEffRandF() <= t) {
                            choice = 0;
                        } else {
                            choice = 1;
                        }
                    }
                } else if(pathLenA != -1 && pathLenB != -1) {
                    if(pathLenB < pathLenA) {
                        choice = 0;
                    } else {
                        choice = 1;
                    }
                } else if(pathLenB != -1) {
                    choice = 0;
                } else {
                    choice = 1;
                }
                if(MBPlayerCoinGet(playerNo) >= 10) {
                    if(choice == 0) {
                        MBComChoiceSetUp();
                    } else {
                        MBComChoiceSetDown();
                    }
                } else {
                    MBComChoiceSetUp();
                }
            }
            MBTopWinWait();
            choice = MBWinLastChoiceGet();
            MBTopWinKill();
            switch(choice) {
                case 0:
                case 1:
                    break;
                case 2:
                    MBScrollExec(playerNo);
                    MBStatusDispSetAll(TRUE);
                    break;
            }
            if(choice == 2) {
                continue;
            }
        }
        break;
    }
    if(choice == 0) {
        if(no != 9) {
            MBCoinAddExec(playerNo, -5);
        }
        HuAudFXPlay(0x5C8);
        for(i=0; i<30.0f; i++) {
            t = i/30.0f;
            MB2_RainbowObjAlphaSet(rainbowId, 255*t);
            HuPrcVSleep();
        }
        MB2_RainbowObjAlphaSet(rainbowId, 255);
        MBPlayerPosFixEvent(playerNo, endId, FALSE);
        vtxTbl = (HuVecF *)mb2ev_RainbowVtxTbl[rainbowNo];
        for(i=1, totalDist=0; i<mb2ev_RainbowVtxNumTbl[rainbowNo]; i++) {
            PSVECSubtract(&vtxTbl[i-1], &vtxTbl[i], &dir);
            len = PSVECMag(&dir);
            totalDist += len;
        }
        moveNum = totalDist/20;
        MBPlayerMotionNoShiftSet(playerNo, 3, 0, 8, HU3D_MOTATTR_LOOP);
        if(mb2ev_RainbowDirTbl[no] > 0) {
            MBPlayerPosGet(playerNo, &playerPos);
            targetPos = vtxTbl[0];
            PSVECSubtract(&targetPos, &playerPos, &dir);
            len = PSVECMag(&dir);
            num = len/20;
            for(i=0; i<num; i++) {
                t = (float)i/(float)num;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                PSVECScale(&dir, &dir, t);
                PSVECAdd(&playerPos, &dir, &dir);
                MBPlayerPosSetV(playerNo, &dir);
                PSVECSubtract(&targetPos, &playerPos, &dir);
                MBPlayerRotGet(playerNo, &rot);
                rot.y = HuAtan(dir.x, dir.z);
                MBPlayerRotSetV(playerNo, &rot);
                HuPrcVSleep();
            }
            MBPlayerPosSetV(playerNo, &targetPos);
            for(i=0; i<mb2ev_RainbowVtxNumTbl[rainbowNo]-1; i++) {
                idx = i;
                next = i+1;
                MBPlayerPosGet(playerNo, &playerPos);
                targetPos = vtxTbl[next];
                PSVECSubtract(&targetPos, &playerPos, &dir);
                len = PSVECMag(&dir);
                num = len/20;
                MBPlayerRotGet(playerNo, &rot);
                rotY = rot.y;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                angle = HuAtan(dir.x, dir.z);
                for(j=0; j<num; j++) {
                    t = (float)j/(float)num;
                    PSVECSubtract(&targetPos, &playerPos, &dir);
                    PSVECScale(&dir, &dir, t);
                    PSVECAdd(&playerPos, &dir, &dir);
                    MBPlayerPosSetV(playerNo, &dir);
                    rot.y = fn_1_BF54(t, rotY, angle);
                    MBPlayerRotSet(playerNo, 0, rot.y, 0);
                    MBPlayerPosGet(playerNo, &dir);
                    MB2_CoinEffCreateColRand(dir, 100*(0.2f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 100, 0, 2);
                    HuPrcVSleep();
                }
                MBPlayerPosSetV(playerNo, &targetPos);
                MBPlayerRotSet(playerNo, 0, angle, 0);
            }
        } else {
            MBPlayerPosGet(playerNo, &playerPos);
            targetPos = vtxTbl[mb2ev_RainbowVtxNumTbl[rainbowNo]-1];
            PSVECSubtract(&targetPos, &playerPos, &dir);
            len = PSVECMag(&dir);
            num = len/20;
            for(i=0; i<num; i++) {
                t = (float)i/(float)num;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                PSVECScale(&dir, &dir, t);
                PSVECAdd(&playerPos, &dir, &dir);
                MBPlayerPosSetV(playerNo, &dir);
                PSVECSubtract(&targetPos, &playerPos, &dir);
                MBPlayerRotGet(playerNo, &rot);
                rot.y = HuAtan(dir.x, dir.z);
                MBPlayerRotSetV(playerNo, &rot);
                HuPrcVSleep();
            }
            MBPlayerPosSetV(playerNo, &targetPos);
            for(i=mb2ev_RainbowVtxNumTbl[rainbowNo]-1; i>0; i--) {
                idx = i;
                next = i-1;
                MBPlayerPosGet(playerNo, &playerPos);
                targetPos = vtxTbl[next];
                PSVECSubtract(&targetPos, &playerPos, &dir);
                len = PSVECMag(&dir);
                num = len/20;
                MBPlayerRotGet(playerNo, &rot);
                rotY = rot.y;
                PSVECSubtract(&targetPos, &playerPos, &dir);
                angle = HuAtan(dir.x, dir.z);
                for(j=0; j<num; j++) {
                    t = (float)j/(float)num;
                    PSVECSubtract(&targetPos, &playerPos, &dir);
                    PSVECScale(&dir, &dir, t);
                    PSVECAdd(&playerPos, &dir, &dir);
                    MBPlayerPosSetV(playerNo, &dir);
                    rot.y = fn_1_BF54(t, rotY, angle);
                    MBPlayerRotSet(playerNo, 0, rot.y, 0);
                    MBPlayerPosGet(playerNo, &dir);
                    MB2_CoinEffCreateColRand(dir, 100*(0.3f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 100, 0, 2);
                    HuPrcVSleep();
                }
                MBPlayerPosSetV(playerNo, &targetPos);
                MBPlayerRotSet(playerNo, 0, angle, 0);
            }
        }
        MBPlayerPosGet(playerNo, &playerPos);
        MBMasuPosGet(MASU_LAYER_DEFAULT, endId, &targetPos);
        PSVECSubtract(&targetPos, &playerPos, &dir);
        len = PSVECMag(&dir);
        num = len/20;
        for(i=0; i<num; i++) {
            t = (float)i/(float)num;
            PSVECSubtract(&targetPos, &playerPos, &dir);
            PSVECScale(&dir, &dir, t);
            PSVECAdd(&playerPos, &dir, &dir);
            MBPlayerPosSetV(playerNo, &dir);
            PSVECSubtract(&targetPos, &playerPos, &dir);
            MBPlayerRotGet(playerNo, &rot);
            rot.y = HuAtan(dir.x, dir.z);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBPlayerPosSetV(playerNo, &targetPos);
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
        GwPlayer[playerNo].masuId = endId;
        for(i=0; i<60.0f; i++) {
            t = i/60.0f;
            MB2_RainbowObjAlphaSet(rainbowId, 255*(1-t));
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
static void MB2Ev_WindGuru2(int no, int playerNo)
{
    HuVecF playerPos;
    HuVecF targetPos;
    HuVecF dir;
    HuVecF rot;
    Mtx mtx;
    float targetTime;
    float t;
    float quarterTime;
    float time;
    float curTime;
    float speed;
    float endTime;
    MASU *masuP;
    int i;
    int quarter;
    int nextId;
    s16 masuId;
    int choice;
    int pathLenB;
    int validNum;
    int pathLenA;
    int prevNo;
    int maxLen;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    if(no <= 0 || no > 4) {
        return;
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MBWalkNumDispSet(playerNo, FALSE);
    MBCameraFocusPlayerSet(playerNo);
    MBPlayerRotateStart(playerNo, mb2ev_WindGuru2RotTbl[no], 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    while(1) {
        for(i=0, validNum=0; i<masuP->linkNum; i++) {
            if(!(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & (MBBranchFlagGet()|0x06000000))) {
                validNum++;
            }
        }
        if(validNum <= 0) {
            choice = 0;
        } else {
            MBAudFXPlay(0x2F5);
            MBWinCreateChoice(1, 0x2E0001, 2, 0);
            MBTopWinAttrSet(0x10);
            if(GwPlayer[playerNo].comF) {
                nextId = MB2_WindGuru2MasuNoGet(masuId, -1);
                maxLen = (GwPlayer[playerNo].dif+1)*10;
                pathLenA = MB2_PathLenGet(masuId, maxLen, 1);
                pathLenB = MB2_PathLenGet(nextId, maxLen, 1);
                if(pathLenA == -1 && pathLenB == -1) {
                    if(MB2_PathCheck(masuId)) {
                        MBComChoiceSetDown();
                    } else if(MB2_PathCheck(nextId)) {
                        MBComChoiceSetUp();
                    } else if(frand() & 1) {
                        MBComChoiceSetUp();
                    } else {
                        MBComChoiceSetDown();
                    }
                } else if(pathLenA != -1 && pathLenB != -1) {
                    if(pathLenB < pathLenA) {
                        MBComChoiceSetUp();
                    } else {
                        MBComChoiceSetDown();
                    }
                } else if(pathLenB != -1) {
                    MBComChoiceSetUp();
                } else {
                    MBComChoiceSetDown();
                }
            }
            MBTopWinWait();
            choice = MBWinLastChoiceGet();
            MBTopWinKill();
            switch(choice) {
                case 0:
                case 1:
                    break;
                case 2:
                    MBScrollExec(playerNo);
                    MBStatusDispSetAll(TRUE);
                    break;
            }
            if(choice == 2) {
                continue;
            }
        }
        break;
    }
    if(choice == 0) {
        prevNo = *mb2_SaveWorkP;
        *mb2_SaveWorkP = ((frand() & 0x7FFF) % 3)+1;
        time = MBMotionTimeGet(mb2_Work.mdlId[4]);
        curTime = time;
        quarterTime = 0.25f*MBMotionMaxTimeGet(mb2_Work.mdlId[4]);
        for(quarter=0; quarter<4; quarter++) {
            if(time < quarter*quarterTime) {
                break;
            }
        }
        if(quarter >= 4) {
            quarter = 0;
            targetTime = 4*quarterTime;
        } else {
            targetTime = quarter*quarterTime;
        }
        do {
            HuPrcVSleep();
            time = MBMotionTimeGet(mb2_Work.mdlId[4]);
        } while(time < targetTime && time >= curTime);
        quarter = no-quarter;
        if(quarter < 1) {
            quarter += 4;
        }
        MBPlayerPosGet(playerNo, &playerPos);
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
        for(i=0; i<24.0f; i++) {
            t = i/24.0f;
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[4]), mb2ev_WindGuru2HookTbl[quarter], mtx);
            targetPos.x = mtx[0][3];
            targetPos.y = mtx[1][3];
            targetPos.z = mtx[2][3];
            PSVECSubtract(&targetPos, &playerPos, &dir);
            PSVECScale(&dir, &dir, t);
            PSVECAdd(&playerPos, &dir, &dir);
            dir.y += 300*HuSin(180*t);
            MBPlayerPosSetV(playerNo, &dir);
            MBPlayerRotGet(playerNo, &rot);
            PSVECSubtract(&targetPos, &playerPos, &dir);
            rot.y = HuAtan(dir.x, dir.z);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
        curTime = MBMotionTimeGet(mb2_Work.mdlId[4]);
        quarterTime = 0.25f*MBMotionMaxTimeGet(mb2_Work.mdlId[4]);
        endTime = quarterTime*prevNo;
        speed = MBMotionSpeedGet(mb2_Work.mdlId[4]);
        for(targetTime=24*speed; targetTime<endTime; targetTime+=speed) {
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[4]), mb2ev_WindGuru2HookTbl[quarter], mtx);
            targetPos.x = mtx[0][3];
            targetPos.y = mtx[1][3];
            targetPos.z = mtx[2][3];
            MBPlayerPosSetV(playerNo, &targetPos);
            HuPrcVSleep();
        }
        nextId = MB2_WindGuru2MasuNoGet(masuId, prevNo);
        MBPlayerPosFixEvent(playerNo, nextId, FALSE);
        MBPlayerPosGet(playerNo, &playerPos);
        MBMasuPosGet(MASU_LAYER_DEFAULT, nextId, &targetPos);
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
        for(i=0; i<24.0f; i++) {
            t = i/24.0f;
            PSVECSubtract(&targetPos, &playerPos, &dir);
            PSVECScale(&dir, &dir, t);
            PSVECAdd(&playerPos, &dir, &dir);
            dir.y += 300*HuSin(180*t);
            MBPlayerPosSetV(playerNo, &dir);
            MBPlayerRotGet(playerNo, &rot);
            PSVECSubtract(&targetPos, &playerPos, &dir);
            rot.y = HuAtan(dir.x, dir.z);
            MBPlayerRotSetV(playerNo, &rot);
            HuPrcVSleep();
        }
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
        GwPlayer[playerNo].masuId = nextId;
    }
    MBWalkNumDispSet(playerNo, TRUE);
}

// NONMATCHING: logic verified instruction-by-instruction against the asm; the original uses 16 callee GPRs (r16-r31) vs 15 here, so register/stack allocation differs (~85%)
// VARS NOTE: the original keeps the free-capsule count (max - held) in its own local, separate from capsuleNo; here
// capsuleNo is reused for it. Harmless (the count is dead before capsuleNo is reassigned), and splitting it into a new
// local pushes capsuleMax out of its register (85% -> 68%), so it is left merged.
static void MB2Ev_Thunder(int playerNo)
{
    HuVecF playerPos;
    HuVecF dynamoPos;
    HuVecF pos;
    HuVecF cameraRot;
    HuVecF guidePos;
    HuVecF capsulePos;
    HuVecF startPos;
    HuVecF endPos;
    HuVecF curPos;
    HuVecF viewRot;
    MBCAMERA *cameraP;
    HU3DMODEL *modelP;
    MASU *masuP;
    HSFOBJECT *dynamoObj;
    s16 masuId;
    OMOBJ *flashObj;
    float cameraZoom;
    int dynamoMdlId;
    float power;
    float t;
    s16 choice;
    float scaleT;
    int i;
    int j;
    int seNo;
    int clickWait;
    int motNo;
    s16 giveNum;
    int capsuleMax;
    int masuFlag;
    int mdlSub;
    s16 guideId;
    s16 capsuleNo;
    s16 capsuleMdlId;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    masuFlag = (u16)masuP->flag;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MB2_CoinInit();
    MB2_CoinEffInit();
    cameraP = MBCameraGet();
    cameraRot = cameraP->rot;
    cameraZoom = cameraP->zoom;
    MBPlayerRotateStart(playerNo, 180, 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBDataAsyncWait(MBDataDirReadAsync(0x240000));
    MBPlayerPosGet(playerNo, &playerPos);
    guidePos = playerPos;
    guidePos.z -= 400;
    guidePos.y += 200;
    guideId = MBGuideCreateFlag(2, &guidePos, FALSE, TRUE, TRUE, FALSE);
    MBModelLayerSet(guideId, 2);
    HuDataDirClose(0x240000);
    capsuleMax = MBPlayerCapsuleMaxGet();
    if(MBPlayerCapsuleNumGet(playerNo) < capsuleMax) {
        MBAudFXPlay(0x2F5);
        MBWinCreateChoice(1, 0x2E0004, 2, 0);
        MBTopWinAttrSet(0x10);
        if(GwPlayer[playerNo].comF) {
            MBComChoiceSetUp();
        }
        MBTopWinWait();
        choice = MBWinLastChoiceGet();
        MBTopWinKill();
    } else {
        MBWinCreate(2, 0x2E0005, 2);
        MBTopWinWait();
        MBTopWinKill();
        choice = 1;
    }
    if(choice == 1) {
        MB2_CoinClose();
        MB2_CoinEffClose();
        MBGuideEnd(guideId);
        guideId = -1;
        return;
    }
    MBPlayerPosGet(playerNo, &playerPos);
    dynamoPos = mb2ev_DynamoPos;
    mb2_Work.lightEnableF = 0;
    viewRot.x = cameraRot.x;
    viewRot.y = cameraRot.y-30;
    viewRot.z = cameraRot.z;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), &viewRot, NULL, 3000, -1, 42);
    MBCameraMotionWait();
    for(i=0; i<60.0f; i++) {
        t = i/60.0f;
        guidePos.y = (200+playerPos.y)+(3*(100*HuSin(90*t)));
        MBGuideMdlPosSetV(guideId, &guidePos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for(i=0; i<=24.0f; i++) {
        t = i/24.0f;
        PSVECSubtract(&dynamoPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 200*HuSin(180*t);
        MBPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    motNo = 1;
    MBWinCreate(2, 0x2E0002, 2);
    MBTopWinWait();
    MBTopWinKill();
    MBWinCreateHelp(0x2E0003);
    dynamoMdlId = MBModelIdGet(mb2_Work.mdlId[13]);
    modelP = &Hu3DData[dynamoMdlId];
    dynamoObj = MB2_ModelObjPtrGet(modelP, lbl_1_data_E08);
    seNo = -1;
    clickWait = 0;
    omAddObjEx(mbObjMan, 32768, 0, 0, -1, MB2_TimerObjUpdate);
    mb2ev_TimerObj = 600;
    mb2ev_TimerValue = 600;
    i = 0;
    mdlSub = 0;
    // ORIGINAL BUG: power is never initialised (the original reads whatever f30 held)
    while(mb2ev_TimerObj > 0) {
        if(GwPlayer[playerNo].comF) {
            mdlSub--;
            if(mdlSub <= 0) {
                mdlSub = (8-(GwPlayer[playerNo].dif*2))+(0.01f*(60*MBCapsuleEffRandF()));
                if(mdlSub < 2) {
                    mdlSub = 2;
                }
                power += 0.02f;
            }
        } else if(HuPadBtnDown[GwPlayer[playerNo].padNo] & PAD_BUTTON_A) {
            power += 0.02f;
        }
        if(power > 0) {
            power -= 0.0015f;
            if(power < 0) {
                power = 0;
            }
        }
        if(power > 1) {
            power = 1;
        }
        if(seNo == -1 && power > 0) {
            seNo = HuAudFXPlay(0x5CB);
        } else if(seNo != -1 && power <= 0) {
            HuAudFXStop(seNo);
            seNo = -1;
        } else if(seNo != -1) {
            HuAudFXPitchSet(seNo, 8191*power);
        }
        MBMotionSpeedSet(mb2_Work.mdlId[15], 0.5f+power);
        if(power > 0) {
            clickWait--;
            if(clickWait <= 0) {
                clickWait = (int)(20*(1-power))+3;
                HuAudFXPlay(0x5CA);
            }
        }
        if(power > 0.5f) {
            t = 1;
        } else {
            t = 2*power;
        }
        if(dynamoObj != NULL) {
            if((dynamoObj->mesh.base.rot.x += 10*t) > 360) {
                dynamoObj->mesh.base.rot.x -= 360;
            }
        }
        if(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) == -1) {
            if(t <= 0) {
                if(motNo != 1) {
                    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 24, HU3D_MOTATTR_LOOP);
                    motNo = 1;
                }
            } else if(t < 0.3f) {
                if(motNo != 2) {
                    MBPlayerMotionNoShiftSet(playerNo, 2, 0, 40, HU3D_MOTATTR_LOOP);
                    motNo = 2;
                }
                t = 5*power;
                if(t < 0.5f) {
                    t = 0.5f;
                } else if(t > 1) {
                    t = 1;
                }
                MBPlayerMotionSpeedSet(playerNo, t);
            } else {
                if(motNo != 3) {
                    MBPlayerMotionNoShiftSet(playerNo, 3, 0, 40, HU3D_MOTATTR_LOOP);
                    motNo = 3;
                }
                t = 5*(power-0.3f);
                if(t < 0.75f) {
                    t = 0.75f;
                } else if(t > 1) {
                    t = 1;
                }
                MBPlayerMotionSpeedSet(playerNo, t);
            }
        }
        MBMotionTimeSet(mb2_Work.mdlId[14], power*MBMotionMaxTimeGet(mb2_Work.mdlId[14]));
        HuPrcVSleep();
        if(power >= 1) {
            break;
        }
        i++;
    }
    MBTopWinKill();
    mb2ev_TimerObj = 0;
    if(seNo != -1) {
        HuAudFXStop(seNo);
    }
    if(power > 0.85) {
        power = 1;
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    capsuleMax = MBPlayerCapsuleMaxGet();
    capsuleNo = capsuleMax-MBPlayerCapsuleNumGet(playerNo);
    giveNum = (int)(power*capsuleNo);
    if(power > 0.9f) {
        giveNum = capsuleNo;
    }
    if(giveNum > capsuleNo) {
        giveNum = capsuleNo;
    }
    if(giveNum > 0) {
        MBWinCreate(2, 0x2E0006, 2);
        MBTopWinWait();
        MBTopWinKill();
        mb2_Work.lightEnableF = 1;
        HuAudFXPlay(0x5D1);
        MBMotionSpeedSet(mb2_Work.mdlId[12], 1);
        do {
            HuPrcVSleep();
        } while(!MBMotionEndCheck(mb2_Work.mdlId[12]));
        HuPrcSleep(30);
        for(i=0; i<giveNum; i++) {
            MBPlayerPosGet(playerNo, &endPos);
            endPos.y += 250;
            startPos = mb2ev_BiriQCapsulePos;
            PSVECSubtract(&endPos, &startPos, &capsulePos);
            PSVECScale(&capsulePos, &capsulePos, 1.2f);
            PSVECAdd(&capsulePos, &startPos, &capsulePos);
            if(frand() & 1) {
                capsulePos.x += 200;
            } else {
                capsulePos.x -= 200;
            }
            capsulePos.y += 100*(1+MBCapsuleEffRandF());
            do {
                capsuleNo = MBCapsuleNextGet(-1);
            } while(capsuleNo == 34 || capsuleNo == 36);
            capsuleMdlId = MBModelCreate(MBCapsuleMdlGet(capsuleNo), NULL, FALSE);
            MBModelAttrSet(capsuleMdlId, HU3D_MOTATTR_LOOP);
            MBModelLayerSet(capsuleMdlId, 2);
            HuAudFXPlay(0x364);
            for(j=0; j<=60.0f; j++) {
                t = j/60.0f;
                scaleT = HuSin(90*t);
                MB2_BezierCalcV(t, &startPos.x, &capsulePos.x, &endPos.x, &curPos.x);
                MBModelPosSetV(capsuleMdlId, &curPos);
                MBModelScaleSet(capsuleMdlId, scaleT, scaleT, scaleT);
                HuPrcVSleep();
            }
            for(j=0; j<=120.0f; j++) {
                t = j/120.0f;
                curPos.y = endPos.y+(0.2f*(100*HuSin(720*t)));
                MBModelPosSetV(capsuleMdlId, &curPos);
                HuPrcVSleep();
            }
            startPos = endPos;
            endPos.y -= 150;
            HuAudFXPlay(0x31C);
            for(j=0; j<=60.0f; j++) {
                t = j/60.0f;
                scaleT = HuCos(90*t);
                PSVECSubtract(&endPos, &startPos, &curPos);
                PSVECScale(&curPos, &curPos, t);
                PSVECAdd(&curPos, &startPos, &curPos);
                curPos.x += 200*(HuSin(720*t)*HuSin(180*t));
                curPos.z += 200*(HuCos(720*t)*HuSin(180*t));
                MBModelPosSetV(capsuleMdlId, &curPos);
                MBModelScaleSet(capsuleMdlId, scaleT, scaleT, scaleT);
                HuPrcVSleep();
            }
            MBModelDispSet(capsuleMdlId, FALSE);
            MBPlayerCapsuleAdd(playerNo, capsuleNo);
            MBWinCreate(2, 0x2E0008, -1);
            MBTopWinInsertMesSet(MBCapsuleMesGet(capsuleNo), 0);
            MBTopWinWait();
            MBTopWinKill();
            MBModelKill(capsuleMdlId);
        }
        MBMotionSpeedSet(mb2_Work.mdlId[12], -1);
        j = 0;
        do {
            HuPrcVSleep();
        } while(MBMotionTimeGet(mb2_Work.mdlId[12]) > 0);
        HuAudFXPlay(0x5D6);
        MBPlayerRotateStart(playerNo, 0, 15);
        while(!MBPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        MBPlayerWinLoseVoicePlay(playerNo, 12, 0x1F8);
        MBPlayerMotionNoShiftSet(playerNo, 12, 0, 8, HU3D_MOTATTR_NONE);
    } else {
        MBWinCreate(2, 0x2E0007, 2);
        MBTopWinWait();
        MBTopWinKill();
        MBPlayerRotateStart(playerNo, 0, 15);
        while(!MBPlayerRotateCheck(playerNo)) {
            HuPrcVSleep();
        }
        MBPlayerWinLoseVoicePlay(playerNo, 13, 0x200);
        MBPlayerMotionNoShiftSet(playerNo, 13, 0, 8, HU3D_MOTATTR_NONE);
    }
    flashObj = omAddObjEx(mbObjMan, 32768, 0, 0, -1, MB2_DentyuObjFlash);
    flashObj->work[0] = 1;
    flashObj->work[1] = 0;
    flashObj->work[2] = 0;
    flashObj->trans.x = power;
    do {
        do {
            HuPrcVSleep();
        } while(!MBPlayerMotionEndCheck(playerNo));
    } while(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    for(i=0; i<30.0f; i++) {
        HuPrcVSleep();
    }
    MBMotionTimeSet(mb2_Work.mdlId[14], power*MBMotionMaxTimeGet(mb2_Work.mdlId[14]));
    flashObj->work[0] = 0;
    MBMotionSpeedSet(mb2_Work.mdlId[15], 0.5f);
    MBMotionSpeedSet(mb2_Work.mdlId[12], 0);
    MBMotionSpeedSet(mb2_Work.mdlId[14], 0);
    MBMotionTimeSet(mb2_Work.mdlId[14], 0);
    for(i=0; i<30.0f; i++) {
        t = i/30.0f;
        MBMotionTimeSet(mb2_Work.mdlId[12], (1-t)*MBMotionMaxTimeGet(mb2_Work.mdlId[12]));
    }
    MBMotionTimeSet(mb2_Work.mdlId[12], 0);
    MBGuideEnd(guideId);
    guideId = -1;
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for(i=0; i<=24.0f; i++) {
        t = i/24.0f;
        PSVECSubtract(&playerPos, &dynamoPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&dynamoPos, &pos, &pos);
        pos.y += 200*HuSin(180*t);
        MBPlayerPosSetV(playerNo, &pos);
        MBPlayerRotSet(playerNo, 0, 0, 0);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    mb2_Work.lightEnableF = 1;
    viewRot.x = cameraRot.x;
    viewRot.y = cameraRot.y;
    viewRot.z = cameraRot.z;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), &viewRot, NULL, 3000, -1, 42);
    MBCameraMotionWait();
    MB2_CoinClose();
    MB2_CoinEffClose();
    MB3MiracleGetExec(playerNo);
}

// NONMATCHING: logic verified against the asm; stack slot order and callee register assignment of locals differs (~80%)
static void MB2Ev_Rain(int playerNo)
{
    MB2_RAIN_OBJ rainObjs[10];
    MB2_RAIN_PLAYER players[4];
    MB2_RAIN_PLAYER landPlayers[4];
    MB2_RAIN_MASU masuTbl[3];
    Mtx mtx;
    HuVecF playerPos;
    HuVecF endPos;
    HuVecF startPos;
    HuVecF pos;
    HuVecF tmpPos;
    int allSwimF;
    MASU *masuP;
    GXColor color;
    float t;
    HU3DMODEL *modelP;
    int no;
    int modelId;
    MB2_RAIN_OBJ *rainP;
    MB2_RAIN_PLAYER *playerP;
    MB2_RAIN_PLAYER *landP;
    OMOBJ *splashObj;
    s16 viewMdlId;
    int playerMotNo;
    s16 masuId;
    float waterY;
    float parity;
    float y;
    float dist;
    int i;
    int j;
    int k;
    int seNo;
    int rainDoneF;
    int swimNum;
    int masuNum;
    int landNum;
    int rainNum;
    int landMasuId;
    int masuType;
    waterY = 1190;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    rainP = &rainObjs[0];
    rainNum = 0;
    for(i=0; i<10; i++, rainP++) {
        rainP->mdlId = mb2_Work.mdlId[1];
        modelId = MBModelIdGet(rainP->mdlId);
        modelP = &Hu3DData[modelId];
        rainP->obj = MB2_ModelObjPtrGet(modelP, mb2ev_RainObjTbl[i]);
#ifdef TARGET_PC
        /* an object the model does not have: the loops below ask for these all the same (garbage player numbers, a wait without end) */
        rainP->masuNo = -1;
        rainP->playerNum = 0;
        rainP->time = rainP->delay = rainP->moveTime = 0;
#endif
        if(rainP->obj != NULL) {
            rainP->backup = *(MB2_HSFOBJ_HEAD *)rainP->obj;
            rainP->masuNo = -1;
            if(mb2ev_RainNoTbl[i] > 0) {
                for(j=0; j<=MBMasuNumGet(MASU_LAYER_DEFAULT); j++) {
                    if(MBMasuFlagGet(MASU_LAYER_DEFAULT, j) & 0xC00) {
                        no = (MBMasuFlagGet(MASU_LAYER_DEFAULT, j) & 0xC00) >> 10;
                        if(no == mb2ev_RainNoTbl[i]) {
                            rainP->masuNo = j;
                        }
                    }
                }
            }
            rainP->time = 0;
            rainP->moveTime = 0;
            Hu3DModelObjMtxGet(MBModelIdGet(rainP->mdlId), mb2ev_RainObjTbl[i], mtx);
            rainP->basePos.x = mtx[0][3];
            rainP->basePos.y = mtx[1][3];
            rainP->basePos.z = mtx[2][3];
            rainP->rot.x = rainP->rot.y = rainP->rot.z = 0;
            PSVECSubtract(&mb2ev_RainSwimMidPos, &rainP->basePos, &rainP->midOfs);
            PSVECSubtract(&mb2ev_RainSwimRightPos, &rainP->basePos, &rainP->rightOfs);
            rainP->yOfs = rainP->basePos.y-waterY;
            rainP->speed = 0;
            PSVECSubtract(&mb2ev_RainSwimMidPos, &rainP->basePos, &pos);
            dist = sqrtf(pos.x*pos.x+pos.z*pos.z);
            rainP->dist = dist;
            rainP->time = 0;
            rainP->moveTime = dist/5;
            rainP->delay = mb2ev_RainSwimLenTbl[i];
            if(i >= 1 && i <= 3) {
                rainP->bezierF = 1;
            } else {
                rainP->bezierF = 0;
            }
            if(rainP->masuNo != -1) {
                MBMasuPosGet(MASU_LAYER_DEFAULT, rainP->masuNo, &rainP->masuPos);
                PSVECSubtract(&rainP->masuPos, &rainP->basePos, &rainP->masuOfs);
                for(j=0, rainP->playerNum=0; j<4; j++) {
                    if(rainP->masuNo == GwPlayer[j].masuId) {
                        rainP->playerNo[rainP->playerNum] = j;
                        MBPlayerPosGet(j, &pos);
                        PSVECSubtract(&pos, &rainP->basePos, &rainP->playerOfs[rainP->playerNum]);
                        rainP->playerNum++;
                    }
                }
                rainNum += rainP->playerNum;
            }
        }
    }
    playerP = &players[0];
    swimNum = 0;
    for(i=0; i<4; i++) {
        if(MBMasuFlagGet(MASU_LAYER_DEFAULT, GwPlayer[i].masuId) & 0x8000) {
            playerP->playerNo = i;
            playerP->motNo = MBPlayerMotionCreate(i, 0x8C002B);
            if(masuId == GwPlayer[i].masuId) {
                playerP->bezierF = 0;
            } else {
                playerP->bezierF = 1;
            }
            MBPlayerPosGet(i, &playerP->pos);
            MBPlayerRotGet(i, &playerP->rot);
            playerP->startPos = playerP->pos;
            PSVECSubtract(&mb2ev_RainSwimMidPos, &playerP->pos, &pos);
            dist = sqrtf(pos.x*pos.x+pos.z*pos.z);
            playerP->dist = dist;
            playerP->time = 0;
            playerP->maxTime = dist/5;
            playerP++;
            swimNum++;
        }
    }
    for(i=1, masuNum=0; i<=MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        if((MBMasuFlagGet(MASU_LAYER_DEFAULT, i) & 0x8000) && masuNum < 3) {
            masuTbl[masuNum].masuNo = i;
            MBMasuPosGet(MASU_LAYER_DEFAULT, i, &masuTbl[masuNum].pos);
            masuNum++;
        }
    }
    playerMotNo = MBPlayerMotionCreate(playerNo, 0x8C0019);
    viewMdlId = MBModelCreate(0x80002, NULL, FALSE);
    MBModelDispSet(viewMdlId, FALSE);
    MBPlayerPosGet(playerNo, &pos);
    MBModelPosSetV(viewMdlId, &pos);
    MBCameraModelViewSet(viewMdlId, NULL, NULL, 3000, -1, 10);
    MBCameraMotionWait();
    mb2_Work.rainbowF = 0;
    for(i=0; i<60.0f; i++) {
        t = 1-(i/60.0f);
        MBModelScaleSet(mb2_Work.mdlId[20], t, 1, 1);
        MBModelScaleSet(mb2_Work.mdlId[21], t, 1, t);
        HuPrcVSleep();
    }
    MBModelDispSet(mb2_Work.mdlId[20], FALSE);
    MBModelDispSet(mb2_Work.mdlId[21], FALSE);
    PSVECSubtract(&endPos, &startPos, &pos);
    MBPlayerRotateStart(playerNo, 45, 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, playerMotNo, 0, 8, HU3D_MOTATTR_NONE);
    HuPrcSleep(60);
    HuAudFXPlay(0x5D2);
    for(i=0; i<swimNum; i++) {
        MBPlayerMotionNoSet(players[i].playerNo, 9, HU3D_MOTATTR_NONE);
        omVibrate(players[i].playerNo, 12, 6, 6);
    }
    seNo = HuAudFXPlay(0x5CC);
    for(i=0; i<60.0f; i++) {
        t = i/60.0f;
        rainObjs[0].obj->mesh.base.pos.y = rainObjs[0].backup.base.pos.y-(600*t);
        playerP = &players[0];
        for(j=0; j<swimNum; j++, playerP++) {
            y = playerP->pos.y-(600*t);
            if(y <= waterY-50) {
                if(playerP->startPos.y > waterY-50) {
                    MBPlayerMotionNoShiftSet(playerP->playerNo, playerP->motNo, 0, 8, HU3D_MOTATTR_LOOP);
                    for(k=0; k<16; k++) {
                        tmpPos.x = playerP->pos.x+(1.5f*(100*(0.5f-MBCapsuleEffRandF())));
                        tmpPos.z = playerP->pos.z+(1.5f*(100*(0.5f*MBCapsuleEffRandF())));
                        tmpPos.y = waterY-50;
                        parity = k & 1;
                        color.r = 230+parity;
                        color.g = 230+parity;
                        color.b = 240+parity;
                        color.a = 32+(32*MBCapsuleEffRandF());
                        MB2_SplashEffCreateRandX(&tmpPos, color, 1, parity);
                    }
                    splashObj = omAddObjEx(mbObjMan, 32768, 0, 0, -1, MB2_WaterSplashUpdate);
                    splashObj->work[0] = 18;
                    splashObj->trans.x = playerP->pos.x;
                    splashObj->trans.y = waterY-50;
                    splashObj->trans.z = playerP->pos.z;
                }
                y = waterY-50;
            }
            MBPlayerPosSet(playerP->playerNo, playerP->pos.x, y, playerP->pos.z);
            playerP->startPos.y = y;
        }
        for(j=0; j<masuNum; j++) {
            y = masuTbl[j].pos.y-(600*t);
            PSMTXIdentity(mtx);
            mtx[0][3] = masuTbl[j].pos.x;
            mtx[1][3] = y;
            mtx[2][3] = masuTbl[j].pos.z;
            MBMasuMtxSet(masuTbl[j].masuNo, mtx);
        }
        HuPrcVSleep();
    }
    if(seNo != -1) {
        HuAudFXStop(seNo);
    }
    MBMasuPlayerLightSet(playerNo, FALSE);
    HuAudFXPlay(0x5D4);
    HuAudFXPlay(0x5D3);
    allSwimF = rainDoneF = 0;
    do {
        do {
            if(waterY > 1040) {
                waterY -= 0.5f;
            } else {
                waterY = 1040;
            }
            MBModelPosSet(mb2_Work.mdlId[19], 0, waterY-1190, 0);
            for(i=0, playerP=&players[0]; i<swimNum; i++, playerP++) {
                t = (float)(++playerP->time)/(float)playerP->maxTime;
                if(t > 1) {
                    t = 1;
                }
                t = HuSin(90*t);
                if(playerP->bezierF == 0) {
                    PSVECSubtract(&mb2ev_RainSwimMidPos, &playerP->pos, &pos);
                    PSVECScale(&pos, &pos, t);
                    PSVECAdd(&playerP->pos, &pos, &pos);
                } else {
                    MB2_BezierCalcV(t, &playerP->pos.x, mb2ev_RainSwimLeftPos, &mb2ev_RainSwimMidPos.x, &pos.x);
                }
                pos.y = waterY-50;
                if(i == 0) {
                    playerP->rot.y += 2;
                } else {
                    playerP->rot.y -= 2;
                }
                MBPlayerPosSetV(playerP->playerNo, &pos);
                MBPlayerRotSetV(playerP->playerNo, &playerP->rot);
            }
            for(i=0, playerP=&players[0]; i<swimNum; i++, playerP++) {
                if(playerP->time < playerP->maxTime) {
                    break;
                }
            }
            if(i >= swimNum) {
                allSwimF = 1;
            }
            for(i=1, rainP=&rainObjs[1]; i<10; i++, rainP++) {
                if(rainP->obj != NULL) {
                    if(++rainP->time < rainP->delay) {
                        t = 0;
                    } else {
                        t = (float)(rainP->time-rainP->delay)/(float)rainP->moveTime;
                    }
                    if(t > 1) {
                        t = 1;
                    }
                    t = HuSin(90*t);
                    if(rainP->bezierF == 0) {
                        PSVECScale(&rainP->midOfs, &pos, t);
                    } else {
                        MB2_BezierCalcV(t, mb2ev_RainSwimDefPos, &rainP->rightOfs.x, &rainP->midOfs.x, &pos.x);
                    }
                    pos.y = waterY-1190;
                    rainP->obj->mesh.base.pos.x = rainP->backup.base.pos.x+pos.x;
                    rainP->obj->mesh.base.pos.y = rainP->backup.base.pos.y+pos.y;
                    rainP->obj->mesh.base.pos.z = rainP->backup.base.pos.z+pos.z;
                    if(rainP->speed < 2) {
                        rainP->speed += 0.01f;
                    }
                    if(i == 0) {
                        rainP->rot.y += rainP->speed;
                    } else {
                        rainP->rot.y -= rainP->speed;
                    }
                    rainP->obj->mesh.base.rot.y = rainP->backup.base.rot.y+rainP->rot.y;
                    if(rainP->masuNo != -1) {
                        Hu3DModelObjMtxGet(MBModelIdGet(rainP->mdlId), mb2ev_RainObjTbl[i], mtx);
                        pos.x = mtx[0][3];
                        pos.y = waterY+rainP->yOfs;
                        pos.z = mtx[2][3];
                        PSVECAdd(&pos, &rainP->masuOfs, &pos);
                        PSMTXIdentity(mtx);
                        mtx[0][3] = pos.x;
                        mtx[1][3] = pos.y;
                        mtx[2][3] = pos.z;
                        MBMasuMtxSet(rainP->masuNo, mtx);
                        for(j=0; j<rainP->playerNum; j++) {
                            Hu3DModelObjMtxGet(MBModelIdGet(rainP->mdlId), mb2ev_RainObjTbl[i], mtx);
                            pos.x = mtx[0][3];
                            pos.y = waterY+rainP->yOfs;
                            pos.z = mtx[2][3];
                            mtxRot(mtx, rainP->rot.x, rainP->rot.y, rainP->rot.z);
                            PSMTXMultVec(mtx, &rainP->playerOfs[j], &tmpPos);
                            PSVECAdd(&pos, &tmpPos, &pos);
                            MBPlayerPosSetV(rainP->playerNo[j], &pos);
                            MBPlayerRotSetV(rainP->playerNo[j], &rainP->rot);
                        }
                    }
                }
            }
            for(i=1, rainP=&rainObjs[1]; i<10; i++, rainP++) {
                if((float)(rainP->time-rainP->delay) < (float)rainP->moveTime) {
                    break;
                }
            }
            if(i >= 10) {
                rainDoneF = 1;
            }
            if(rainNum <= 0) {
                rainDoneF = 1;
            }
            HuPrcVSleep();
        } while(allSwimF == 0);
    } while(rainDoneF == 0);
    WipeColorSet(255, 255, 255);
    WipeCreate(2, 0x81, 1);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    MBMasuPlayerLightSet(playerNo, TRUE);
    landNum = 0;
    for(i=0, playerP=&players[0]; i<swimNum; i++, playerP++) {
        if(landNum < 4) {
            landPlayers[landNum].playerNo = playerP->playerNo;
            landNum++;
        }
    }
    for(i=1, rainP=&rainObjs[1]; i<10; i++, rainP++) {
        if(rainP->masuNo != -1) {
            for(j=0; j<rainP->playerNum; j++) {
                if(landNum < 4) {
                    landPlayers[landNum].playerNo = rainP->playerNo[j];
                    landNum++;
                }
            }
        }
    }
    landMasuId = MBMasuFlagPosGet(MASU_LAYER_DEFAULT, 0x80000000, NULL);
    for(i=0, landP=&landPlayers[0]; i<landNum; i++, landP++) {
        GwPlayer[landP->playerNo].masuId = landMasuId;
    }
    MBPlayerPosFixEvent(playerNo, landMasuId, TRUE);
    MBMasuPosGet(MASU_LAYER_DEFAULT, landMasuId, &pos);
    MBPlayerPosSetV(playerNo, &pos);
    for(i=0, landP=&landPlayers[0]; i<landNum; i++, landP++) {
        MBPlayerPosGet(landP->playerNo, &landP->landPos);
        landP->pos.x = landP->landPos.x;
        landP->pos.y = 2000+landP->landPos.y+(500.0f*i);
        landP->pos.z = landP->landPos.z;
        landP->vel.x = landP->vel.y = landP->vel.z = 0;
        MBPlayerRotSet(landP->playerNo, 0, 0, 0);
        landP->doneF = 0;
    }
    MBCameraSkipSet(FALSE);
    MBCameraFocusMasuSet(landMasuId);
    MBCameraMotionWait();
    MBCameraSkipSet(TRUE);
    WipeCreate(1, 0x81, 30);
    do {
        for(i=0, landP=&landPlayers[0]; i<landNum; i++, landP++) {
            if(landP->doneF == 0) {
                PSVECAdd(&landP->pos, &landP->vel, &landP->pos);
                landP->vel.y -= 3.266667f;
                if(landP->pos.y <= landP->landPos.y) {
                    MBPlayerMotionNoShiftSet(landP->playerNo, 6, 0, 8, HU3D_MOTATTR_LOOP);
                    landP->pos = landP->landPos;
                    landP->doneF = 1;
                }
                MBPlayerPosSetV(landP->playerNo, &landP->pos);
            }
        }
        for(i=0, landP=&landPlayers[0]; i<landNum; i++, landP++) {
            if(landP->doneF == 0) {
                break;
            }
        }
        HuPrcVSleep();
    } while(i < landNum);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    for(i=0; i<60.0f; i++) {
        HuPrcVSleep();
    }
    for(i=0, landP=&landPlayers[0]; i<landNum; i++, landP++) {
        MBPlayerMotionNoShiftSet(landP->playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    }
    for(i=0; i<60.0f; i++) {
        HuPrcVSleep();
    }
    mb2_Work.rainbowF = 1;
    MBModelPosSet(mb2_Work.mdlId[19], 0, 0, 0);
    MBModelScaleSet(mb2_Work.mdlId[20], 1, 1, 1);
    MBModelDispSet(mb2_Work.mdlId[20], TRUE);
    MBModelScaleSet(mb2_Work.mdlId[21], 1, 1, 1);
    MBModelDispSet(mb2_Work.mdlId[21], TRUE);
    for(i=0, rainP=&rainObjs[0]; i<10; i++, rainP++) {
#ifdef TARGET_PC
        if(rainP->obj == NULL) { /* address 0 can be written on the GameCube, not here */
            continue;
        }
#endif
        *(MB2_HSFOBJ_HEAD *)rainP->obj = rainP->backup;
    }
    for(i=0; i<masuNum; i++) {
        MBMasuMtxSet(masuTbl[i].masuNo, NULL);
    }
    for(i=1, rainP=&rainObjs[1]; i<10; i++, rainP++) {
        if(rainP->masuNo != -1) {
            MBMasuMtxSet(rainP->masuNo, NULL);
        }
    }
    for(i=0, playerP=&players[0]; i<swimNum; i++, playerP++) {
        if(playerP->motNo != -1) {
            MBPlayerMotionKill(playerP->playerNo, playerP->motNo);
        }
    }
    if(playerMotNo != -1) {
        MBPlayerMotionKill(playerNo, playerMotNo);
    }
    if(viewMdlId != -1) {
        MBModelKill(viewMdlId);
    }
}

// NONMATCHING: logic verified against the asm; callee register assignment of locals differs (coinNum/flag/masuId) (~63%); 19 Dec re-verify: the only structdiff item is prevSel (spilled to stack in the original, kept in a register here), same value/behaviour
static void MB2Ev_Zen2(int playerNo)
{
    HuVecF playerPos;
    HuVecF targetPos;
    HuVecF pos;
    HuVecF rot;
    HuVecF effPos;
    HuVecF coinPos;
    HuVecF segRot;
    HuVecF *vtxP;
    MASU *masuP;
    float t;
    float len;
    float lenTotal;
    float speed;
    float posDist;
    float angle;
    int i;
    int rainbowId[3];
    int endMasu[3];
    int j;
    int set;
    int sel;
    int prevSel;
    int vtxNum;
    int endId;
    int seNo;
    int seNo2;
    int motNo;
    int coinNum;
    MB2_ZEN2_SEG *segP;
    int helpWinId;
    int masuFlag;
    int flag;
    s16 masuId;
    int stkX;
    int stkY;
    int btn;
    masuId = GwPlayer[playerNo].masuId;
    masuFlag = (u16)MBMasuGet(MASU_LAYER_DEFAULT, masuId)->flag;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
    MB2_CoinInit();
    mb2_CoinMaxDist[0] = 100;
    mb2_CoinMaxDist[1] = 200;
    mb2_CoinMaxDist[2] = -1;
    MB2_CoinEffInit();
    set = (frand() & 0x7FFF) % 3;
    coinNum = MBPlayerCoinGet(playerNo);
    motNo = MBPlayerMotionCreate(playerNo, 0x8C0008);
    for(i=1; i<MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if((masuP->flag & 0xF) && (flag = (u16)masuP->flag) == 2) {
            break;
        }
    }
    if(i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[0] = masuId;
    } else {
        endMasu[0] = i;
    }
    for(i=1; i<MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if((masuP->flag & 0x70) && (flag = (u32)(u16)masuP->flag >> 4) == 1) {
            break;
        }
    }
    if(i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[1] = masuId;
    } else {
        endMasu[1] = i;
    }
    for(i=1; i<MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if((masuP->flag & 0xF) && (flag = (u16)masuP->flag) == 7) {
            break;
        }
    }
    if(i >= MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        endMasu[2] = masuId;
    } else {
        endMasu[2] = i;
    }
    MBPlayerPosGet(playerNo, &playerPos);
    targetPos.x = playerPos.x;
    targetPos.y = 150+playerPos.y;
    targetPos.z = playerPos.z-300;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, NULL, 3000, -1, 10);
    MBCameraMotionWait();
    MBPlayerRotateStart(playerNo, 180, 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for(i=0; i<27.0f; i++) {
        t = i/24.0f;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 200*HuSin(180*t);
        MBPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    MB2_YajiInit(&targetPos);
    seNo = HuAudFXPlay(0x5D8);
    MBMotionSpeedSet(mb2_Work.mdlId[22], 0.25f);
    MBMotionTimeSet(mb2_Work.mdlId[22], 0);
    while(MBMotionTimeGet(mb2_Work.mdlId[22]) <= 15.0f) {
        HuPrcVSleep();
    }
    if(seNo != -1) {
        HuAudFXStop(seNo);
        seNo = -1;
    }
    HuAudFXPlay(0x5D7);
    while(MBMotionTimeGet(mb2_Work.mdlId[22]) <= 25.0f) {
        HuPrcVSleep();
    }
    WipeColorSet(255, 255, 255);
    WipeCreate(2, 0, 30);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    while(!MBMotionEndCheck(mb2_Work.mdlId[22])) {
        HuPrcVSleep();
    }
    MB2_RainbowObjInit();
    rainbowId[0] = MB2_RainbowObjCreate((HuVecF *)mb2ev_Zen2RainbowVtxTbl[set][0], mb2ev_Zen2RainbowVtxNumTbl[set][0], 0);
    rainbowId[1] = MB2_RainbowObjCreate((HuVecF *)mb2ev_Zen2RainbowVtxTbl[set][1], mb2ev_Zen2RainbowVtxNumTbl[set][1], 0);
    rainbowId[2] = MB2_RainbowObjCreate((HuVecF *)mb2ev_Zen2RainbowVtxTbl[set][2], mb2ev_Zen2RainbowVtxNumTbl[set][2], 0);
    for(i=0; i<16; i++) {
        effPos = mb2ev_Zen2CoinBasePos;
        effPos.y += 100;
        MB2_CoinEffCreateColRand(effPos, 100*(0.2f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 100, 0, 2);
    }
    MBMasuPlayerLightSet(playerNo, FALSE);
    HuAudFXPlay(0x5C8);
    WipeColorSet(255, 255, 255);
    WipeCreate(1, 0, 90);
    do {
        if((frand() & 1) == 0) {
            MB2_CoinEffCreateColRand(*(HuVecF *)&mb2ev_Zen2CoinBasePos, 100*(0.2f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 50, 0, 2);
        }
        for(i=0; i<6; i++) {
            if(MB2_RainbowObjVtxTopGet(rainbowId[(frand() & 0x7FFF) % 3], &vtxP) != 0) {
                MB2_CoinEffCreateColRand(vtxP[(frand() & 0x7FFF) % 15], 100*(0.1f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 50, 0, 2);
            }
        }
        HuPrcVSleep();
    } while(WipeCheckEnd());
    MBPlayerRotateStart(playerNo, 0, 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 9, 0, 8, HU3D_MOTATTR_NONE);
    while(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1) {
        HuPrcVSleep();
    }
    while(!MBMotionEndCheck(MBPlayerModelGet(playerNo))) {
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
    prevSel = 1;
    if(!GwPlayer[playerNo].comF) {
        do {
            HuPrcVSleep();
            stkX = MBPadStkXGet(GwPlayer[playerNo].padNo);
            stkY = MBPadStkYGet(GwPlayer[playerNo].padNo);
            btn = HuPadBtnDown[GwPlayer[playerNo].padNo];
            if(fabs(stkX) > 8 || fabs(stkY) > 8) {
                angle = HuAtan(stkX, -stkY);
                if(fabs(angle) < 45) {
                    sel = 1;
                } else if(angle >= 45) {
                    sel = 2;
                } else if(angle <= -45) {
                    sel = 0;
                }
                if(sel != prevSel) {
                    MB2_YajiHiliteSet(sel);
                }
                prevSel = sel;
            }
        } while(!(btn & PAD_BUTTON_A));
    } else {
        HuPrcSleep(60*MBCapsuleEffRandF());
        sel = (frand() & 0x7FFF) % 3;
        MB2_YajiHiliteSet(sel);
        HuPrcSleep(60*MBCapsuleEffRandF());
    }
    MB2_YajiDispSet(FALSE);
    MBTopWinKill();
    vtxNum = MB2_RainbowObjVtxTopGet(rainbowId[sel], &vtxP);
    endId = endMasu[mb2ev_Zen2DestTbl[set][sel]];
    MBPlayerPosFixEvent(playerNo, endId, TRUE);
    segP = HuMemDirectMallocNum(HEAP_HEAP, vtxNum*sizeof(MB2_ZEN2_SEG), HU_MEMNUM_OVL);
    mb2_Work.dataP = segP;
    memset(segP, 0, vtxNum*sizeof(MB2_ZEN2_SEG));
    lenTotal = 0;
    for(i=0; i<vtxNum-1; i++, segP++) {
        PSVECSubtract(&vtxP[i+1], &vtxP[i], &pos);
        segP->len = PSVECMag(&pos);
        segP->lenSum = lenTotal;
        segP->startPos = vtxP[i];
        segP->endPos = vtxP[i+1];
        posDist = sqrtf(pos.x*pos.x+pos.z*pos.z);
        segP->rot.x = -(HuAtan(pos.y, posDist));
        segP->rot.y = HuAtan(pos.x, pos.z);
        segP->rot.z = 0;
        if(i == 0) {
            segP->prevRot = segP->rot;
        } else {
            segP->prevRot = segRot;
        }
        segRot = segP->rot;
        lenTotal += segP->len;
    }
    for(i=4; i<mb2ev_Zen2RainbowVtxNumTbl[set][sel]; i++) {
        if(frand() & 0xF) {
            coinPos = ((HuVecF *)mb2ev_Zen2RainbowVtxTbl[set][sel])[i];
            coinPos.y += 50;
            MB2_CoinCreate(&coinPos, &coinPos, 0, 1);
        }
    }
    MBPlayerMotionNoShiftSet(playerNo, motNo, 0, 8, HU3D_MOTATTR_NONE);
    MBPlayerPosGet(playerNo, &playerPos);
    targetPos = vtxP[0];
    PSVECSubtract(&targetPos, &playerPos, &pos);
    PSVECMag(&pos);
    angle = 27;
    for(i=0; i<angle; i++) {
        t = i/angle;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 2*(100*HuSin(180*t));
        MBPlayerPosSetV(playerNo, &pos);
        PSVECSubtract(&targetPos, &playerPos, &pos);
        MBPlayerRotGet(playerNo, &rot);
        rot.y = HuAtan(pos.x, pos.z);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    MBPlayerPosSetV(playerNo, &targetPos);
    seNo2 = HuAudFXPlay(0x5D9);
    len = 0;
    speed = 10;
    j = 0;
    do {
        if(speed < 30.000002f) {
            speed += 0.1f;
        }
        len += speed;
        segP = mb2_Work.dataP;
        for(i=0; i<vtxNum-1; i++, segP++) {
            if(len < segP->len+segP->lenSum) {
                break;
            }
        }
        if(i < vtxNum-1) {
            t = (len-segP->lenSum)/segP->len;
            PSVECSubtract(&segP->endPos, &segP->startPos, &pos);
            PSVECScale(&pos, &pos, t);
            PSVECAdd(&segP->startPos, &pos, &pos);
            MBPlayerRotGet(playerNo, &rot);
            rot.x = fn_1_BF54(t, segP->prevRot.x, segP->rot.x);
            rot.y = fn_1_BF54(t, segP->prevRot.y, segP->rot.y);
            rot.z = 0;
            MBPlayerPosSetV(playerNo, &pos);
            MBPlayerRotSetV(playerNo, &rot);
            MB2_CoinEffCreateColRand(pos, 100*(0.2f+(0.1f*MBCapsuleEffRandF())), 0.016666668f*(0.5f+(0.3f*MBCapsuleEffRandF())), 150, 100, 0, 2);
            HuPrcVSleep();
        } else {
            break;
        }
    } while(len < lenTotal);
    MBPlayerRotSet(playerNo, 0, 0, 0);
    if(seNo2 != -1) {
        HuAudFXStop(seNo2);
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    MBPlayerPosGet(playerNo, &playerPos);
    MBMasuPosGet(MASU_LAYER_DEFAULT, endId, &targetPos);
    PSVECSubtract(&targetPos, &playerPos, &pos);
    PSVECMag(&pos);
    angle = 27;
    for(i=0; i<angle; i++) {
        t = i/angle;
        PSVECSubtract(&targetPos, &playerPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&playerPos, &pos, &pos);
        pos.y += 2*(100*HuSin(180*t));
        MBPlayerPosSetV(playerNo, &pos);
        PSVECSubtract(&targetPos, &playerPos, &pos);
        MBPlayerRotGet(playerNo, &rot);
        rot.y = HuAtan(pos.x, pos.z);
        MBPlayerRotSetV(playerNo, &rot);
        HuPrcVSleep();
    }
    MBPlayerPosSetV(playerNo, &targetPos);
    GwPlayer[playerNo].masuId = endId;
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    MBMasuPlayerLightSet(playerNo, TRUE);
    for(i=0; i<60.0f; i++) {
        t = 1-(i/60.0f);
        MB2_RainbowObjAlphaSet(rainbowId[0], 255*t);
        MB2_RainbowObjAlphaSet(rainbowId[1], 255*t);
        MB2_RainbowObjAlphaSet(rainbowId[2], 255*t);
        HuPrcVSleep();
    }
    HuPrcSleep(30);
    MB2_CoinDispUpdate(playerNo, MBPlayerCoinGet(playerNo)-coinNum, 100);
    HuPrcSleep(30);
    MBMotionSpeedSet(mb2_Work.mdlId[22], 0);
    MBMotionTimeSet(mb2_Work.mdlId[22], 0);
    if(motNo != -1) {
        MBPlayerMotionKill(playerNo, motNo);
    }
    if(mb2_Work.dataP != NULL) {
        HuMemDirectFree(mb2_Work.dataP);
    }
    mb2_Work.dataP = NULL;
    MB2_RainbowObjClose();
    MB2_YajiClose();
    MB2_CoinClose();
    MB2_CoinEffClose();
}

static inline float MB2_JumpTopGet(float height, float accel)
{
    if(accel != 0) {
        return accel+(accel*(0.5f*(-1+sqrtf(1+(8*(height/accel))))));
    }
    return 0;
}

// NONMATCHING: logic verified against the asm (jump-height inline, loops); register allocation of locals and float temp registers differs (~52%).
// 19 Dec re-verify: fixed the button wait loop, the jump loop exit (break after doneF), fallSpeed/accel and the atan2 degree form.
// Remaining structdiff items are harmless: the inline MB2_JumpTopGet return temp is spilled to the stack in this build, and the original
// accumulates `vy += speedAcc/100; maxHeight += vy; vy = 0` which equals `maxHeight += 0+(speedAcc/100)` exactly.
static void MB2Ev_Zen4(int playerNo)
{
    Mtx mtx;
    HuVecF playerPos;
    HuVecF startPos;
    HuVecF sisofPos;
    HuVecF vel;
    HuVecF pos;
    MASU *masuP;
    OMOBJ *timerObj;
    int stopF;
    float t;
    float speed;
    float speedAcc;
    float maxHeight;
    float power;
    float fallSpeed;
    float groundY;
    float accel;
    float ratio;
    int i;
    int motNo[2];
    int frame;
    int coinNum;
    int chargeNum;
    int chargeFrame;
    int doneF;
    int releaseF;
    int landFrame;
    int stepNum;
    int unusedF;
    s16 masuId;
    doneF = 0;
    masuId = GwPlayer[playerNo].masuId;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, masuId);
    MB2_CoinInit();
    MB2_CoinEffInit();
    MBPlayerPosGet(playerNo, &playerPos);
    startPos = playerPos;
    Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
    sisofPos.x = mtx[0][3];
    sisofPos.y = mtx[1][3];
    sisofPos.z = mtx[2][3];
    motNo[0] = MBPlayerMotionCreate(playerNo, 0x8C0008);
    motNo[1] = MBPlayerMotionCreate(playerNo, 0x8C0009);
    PSVECSubtract(&sisofPos, &startPos, &pos);
    MBPlayerRotateStart(playerNo, HuAtan(pos.x, pos.z), 15);
    while(!MBPlayerRotateCheck(playerNo)) {
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for(i=0; i<=24.0f; i++) {
        t = i/24.0f;
        PSVECSubtract(&sisofPos, &startPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&startPos, &pos, &pos);
        pos.y += 200*HuSin(180*t);
        MBPlayerPosSetV(playerNo, &pos);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    for(i=0; i<12.0f; i++) {
        t = i/12.0f;
        MBMotionTimeSet(mb2_Work.mdlId[25], 0.33f*HuSin(180*t)*MBMotionMaxTimeGet(mb2_Work.mdlId[25]));
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
        MBPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
        MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
        HuPrcVSleep();
    }
    pos.x = 0;
    pos.y = 100;
    pos.z = 0;
    MBCameraModelViewSet(MBPlayerModelGet(playerNo), NULL, &pos, 3000, -1, 21);
    MBCameraMotionWait();
    for(i=0; i<20; i++) {
        pos.x = sisofPos.x;
        pos.y = (800+sisofPos.y)+(1.5f*(100.0f*i));
        pos.z = sisofPos.z;
        MB2_CoinCreate(&pos, &pos, 0, 1);
    }
    coinNum = MBPlayerCoinGet(playerNo);
    MBWinCreate(2, 0x2E000E, -1);
    MBTopWinWait();
    MBTopWinKill();
    MBWinCreateHelp(0x2E000F);
    maxHeight = 0;
    speedAcc = 0;
    accel = 150;
    speedAcc = MB2_JumpTopGet(25000, accel);
    stepNum = 0;
    do {
        if(stepNum < 10) {
            speedAcc = MB2_JumpTopGet(25000, accel)-(stepNum*accel);
        }
        speedAcc -= accel;
        maxHeight += 0+(speedAcc/100);
        stepNum++;
    } while(speedAcc >= 0);
    timerObj = omAddObjEx(mbObjMan, 32768, 0, 0, -1, MB2_TimerObjUpdate);
    mb2ev_TimerObj = 3600;
    mb2ev_TimerValue = 300;
    while(1) {
        if(GwPlayer[playerNo].comF) {
            HuPrcSleep(60*MBCapsuleEffRandF());
        } else {
            while(!(HuPadBtnDown[GwPlayer[playerNo].padNo] & PAD_BUTTON_A)) {
                if(mb2ev_TimerObj <= 0) {
                    break;
                }
                HuPrcVSleep();
            }
            if(mb2ev_TimerObj <= 0) {
                power = 0;
                break;
            }
        }
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
        MBPlayerPosGet(playerNo, &playerPos);
        vel.x = 0;
        vel.y = 0;
        vel.z = 0;
        frame = 0;
        releaseF = 0;
        unusedF = 0;
        speed = MB2_JumpTopGet(25000, accel);
        chargeFrame = stepNum*((0.15f*GwPlayer[playerNo].dif)+(0.35f+(0.2f*MBCapsuleEffRandF())));
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
        do {
            HuPrcVSleep();
            stopF = 0;
            if(frame < 10 && mb2ev_TimerObj > 0 && releaseF == 0) {
                speed = MB2_JumpTopGet(25000, accel)-(frame*accel);
                if(!GwPlayer[playerNo].comF && !(HuPadBtn[GwPlayer[playerNo].padNo] & PAD_BUTTON_A)) {
                    speed = MB2_JumpTopGet(4000, accel);
                    releaseF = 1;
                }
            }
            speed -= accel;
            vel.y += speed/100;
            PSVECAdd(&playerPos, &vel, &playerPos);
            MBPlayerPosSetV(playerNo, &playerPos);
            frame++;
            if(GwPlayer[playerNo].comF) {
                chargeFrame--;
                if(chargeFrame <= 0) {
                    stopF = 1;
                }
            } else if((HuPadBtnDown[GwPlayer[playerNo].padNo] & 0x140) && mb2ev_TimerObj > 0) {
                stopF = 1;
            }
            if(playerPos.y > mtx[1][3] && stopF) {
                MBPlayerMotionNoShiftSet(playerNo, motNo[0], 0, 8, HU3D_MOTATTR_NONE);
                MBTopWinKill();
                power = (playerPos.y-mtx[1][3])/maxHeight;
                if(power > 1) {
                    power = 1;
                } else if(power < 0) {
                    power = 0;
                }
                doneF = 1;
                frame = 20;
                break;
            } else {
                vel.x = vel.y = vel.z = 0;
            }
        } while(playerPos.y > mtx[1][3]);
        if(doneF == 0) {
            MBPlayerMotionNoShiftSet(playerNo, 5, 0, 8, HU3D_MOTATTR_NONE);
            for(i=0; i<12.0f; i++) {
                t = i/12.0f;
        MBMotionTimeSet(mb2_Work.mdlId[25], 0.33f*HuSin(180*t)*MBMotionMaxTimeGet(mb2_Work.mdlId[25]));
                Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
                MBPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
                Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
                MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
                HuPrcVSleep();
            }
            do {
                do {
                    HuPrcVSleep();
                } while(!MBPlayerMotionEndCheck(playerNo));
            } while(MBMotionShiftIDGet(MBPlayerModelGet(playerNo)) != -1);
            MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
        }
        if(doneF) {
            break;
        }
    }
    mb2ev_TimerObj = 0;
    MBTopWinKill();
    if(!(power <= 0.01f)) {
        do {
            HuPrcVSleep();
            frame--;
        } while(frame > 0);
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
        fallSpeed = accel;
        vel.x = vel.y = vel.z = 0;
        do {
            HuPrcVSleep();
            fallSpeed -= accel;
            t = fallSpeed/100;
            vel.y += t;
            PSVECAdd(&playerPos, &vel, &playerPos);
            MBPlayerPosSetV(playerNo, &playerPos);
            vel.x = vel.y = vel.z = 0;
        } while(playerPos.y > mtx[1][3]);
        playerPos.y = mtx[1][3];
        MBPlayerPosSetV(playerNo, &playerPos);
        MBPlayerMotionNoShiftSet(playerNo, motNo[0], 0, 8, HU3D_MOTATTR_NONE);
        landFrame = 30*(0.6f-(0.5f*power));
        if(landFrame < 5) {
            landFrame = 5;
        }
        for(i=0; i<=landFrame; i++) {
            ratio = (float)i/(float)landFrame;
            MBMotionTimeSet(mb2_Work.mdlId[25], ratio*MBMotionMaxTimeGet(mb2_Work.mdlId[25]));
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
            MBPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
            MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
            HuPrcVSleep();
        }
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
        vel.x = 0;
        vel.y = -t;
        vel.z = 0;
        MBModelPosGet(mb2_Work.mdlId[24], &pos);
        mb2_Work.sisof2F = 0;
        do {
            HuPrcVSleep();
            PSVECAdd(&pos, &vel, &pos);
            MBModelPosSetV(mb2_Work.mdlId[24], &pos);
            vel.y -= 3.266667f;
        } while(pos.y > mtx[1][3]);
        MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
        mb2_Work.sisof2F = 1;
        HuAudFXPlay(0x5D5);
        for(i=0; i<=landFrame; i++) {
            ratio = (float)i/(float)landFrame;
            MBMotionTimeSet(mb2_Work.mdlId[25], (1-ratio)*MBMotionMaxTimeGet(mb2_Work.mdlId[25]));
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
            MBPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
            MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
            HuPrcVSleep();
        }
        HuAudFXPlay(0x5CE);
        Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
        vel.x = 0;
        vel.y = 160*(0.3f+(0.7f*power));
        vel.z = 0;
        MBPlayerPosGet(playerNo, &playerPos);
        MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
        do {
            HuPrcVSleep();
            PSVECAdd(&playerPos, &vel, &playerPos);
            MBPlayerPosSetV(playerNo, &playerPos);
            vel.y -= 3.266667f;
        } while(playerPos.y > mtx[1][3]);
        playerPos.y = mtx[1][3];
        MBPlayerPosSetV(playerNo, &playerPos);
        MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_NONE);
        for(i=0; i<12.0f; i++) {
            t = i/12.0f;
        MBMotionTimeSet(mb2_Work.mdlId[25], 0.33f*HuSin(180*t)*MBMotionMaxTimeGet(mb2_Work.mdlId[25]));
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_F48, mtx);
            MBPlayerPosSet(playerNo, mtx[0][3], mtx[1][3], mtx[2][3]);
            Hu3DModelObjMtxGet(MBModelIdGet(mb2_Work.mdlId[25]), lbl_1_data_D0E, mtx);
            MBModelPosSet(mb2_Work.mdlId[24], mtx[0][3], mtx[1][3], mtx[2][3]);
            HuPrcVSleep();
        }
    }
    HuPrcSleep(60);
    MBPlayerMotionNoShiftSet(playerNo, 4, 0, 8, HU3D_MOTATTR_NONE);
    for(i=0; i<=24.0f; i++) {
        t = i/24.0f;
        PSVECSubtract(&startPos, &sisofPos, &pos);
        PSVECScale(&pos, &pos, t);
        PSVECAdd(&sisofPos, &pos, &pos);
        pos.y += 200*HuSin(180*t);
        MBPlayerPosSetV(playerNo, &pos);
        PSVECSubtract(&startPos, &sisofPos, &pos);
        MBPlayerRotSet(playerNo, 0, 180.0*(atan2(pos.x, pos.z)/M_PI), 0);
        HuPrcVSleep();
    }
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
    HuPrcSleep(30);
    MB2_CoinDispUpdate(playerNo, MBPlayerCoinGet(playerNo)-coinNum, 20);
    HuPrcSleep(30);
    if(motNo[0] != -1) {
        MBPlayerMotionKill(playerNo, motNo[0]);
    }
    if(motNo[1] != -1) {
        MBPlayerMotionKill(playerNo, motNo[1]);
    }
    MB2_CoinClose();
    MB2_CoinEffClose();
}

static void MB2_TimerObjUpdate(OMOBJ *obj)
{
    if(MBKillCheck()) {
        mb2ev_TimerObj = 0;
    }
    if(mb2ev_TimerObj > mb2ev_TimerValue) {
        mb2ev_TimerGameMesId = -1;
    } else if(mb2ev_TimerObj == mb2ev_TimerValue) {
        mb2ev_TimerGameMesId = GameMesTimerCreate((mb2ev_TimerObj+58)/60);
    } else if(mb2ev_TimerObj < mb2ev_TimerValue) {
        if(mb2ev_TimerGameMesId != -1) {
            GameMesTimerValueSet(mb2ev_TimerGameMesId, (mb2ev_TimerObj+58)/60);
        }
        if(mb2ev_TimerObj <= 0) {
            if(mb2ev_TimerGameMesId != -1) {
                GameMesTimerEnd(mb2ev_TimerGameMesId);
            }
            mb2ev_TimerGameMesId = -1;
            omDelObjEx(mbObjMan, obj);
            return;
        }
    }
    mb2ev_TimerObj--;
}

static void MB2_DentyuObjFlash(OMOBJ *obj)
{
    if(MBKillCheck()) {
        obj->work[0] = 0;
    }
    if(obj->work[0] == 0) {
        omDelObjEx(mbObjMan, obj);
        return;
    }
    obj->work[1]++;
    if((obj->work[1] & 3) == 0) {
        obj->work[2] ^= 1;
    }
    if(obj->work[2] & 1) {
        MBMotionTimeSet(mb2_Work.mdlId[14], obj->trans.x*MBMotionMaxTimeGet(mb2_Work.mdlId[14]));
        return;
    }
    MBMotionTimeSet(mb2_Work.mdlId[14], 0);
}

static void MB2_WaterSplashUpdate(OMOBJ *obj)
{
    HuVecF pos;
    GXColor color;
    float rnd;
    int layer;
    if(--obj->work[0] == 0 || MBKillCheck()) {
        omDelObjEx(mbObjMan, obj);
    }
    pos.x = obj->trans.x+(1.5f*(100*(0.5f-MBCapsuleEffRandF())));
    pos.z = obj->trans.z+(1.5f*(100*(0.5f-MBCapsuleEffRandF())));
    pos.y = obj->trans.y+(0.5f*(100*(0.5f-MBCapsuleEffRandF())));
    rnd = 32*MBCapsuleEffRandF();
    color.r = 200+rnd;
    color.g = 200+rnd;
    color.b = 220+rnd;
    color.a = 32+(32*MBCapsuleEffRandF());
    if((obj->work[0] & 7) == 0) {
        layer = 1;
    } else {
        layer = 0;
    }
    MB2_SplashEffCreateRandX(&pos, color, 1, layer);
}

static int MB2_WindGuru2MasuNoGet(int id, int base)
{
    MASU *masuP;
    int i;
    int no;
    int wind2;
    int wind1;
    if(base == -1) {
        no = *mb2_SaveWorkP;
    } else {
        no = base;
    }
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
    wind1 = (masuP->flag & 0x380) >> 7;
    no = wind1 + no;
    if(no >= 5) {
        no -= 4;
    }
    for(i=1; i<=MBMasuNumGet(MASU_LAYER_DEFAULT); i++) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, i);
        if(masuP->flag & 0x380) {
            wind2 = (masuP->flag & 0x380) >> 7;
            if(wind2 == no) {
                break;
            }
        }
    }
    if(i > MBMasuNumGet(MASU_LAYER_DEFAULT)) {
        i = id;
    }
    return i;
}

static int MB2_RainbowMasuNoEndGet(int id)
{
    MASU *masuP;
    int i;
    int flag;
    int num;
    u16 linkId;
    s16 linkTbl[16];
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
    flag = masuP->flag & 0xF;
    if(flag == 2 || flag == 4 || flag == 6 || flag == 8) {
        return -1;
    }
    if(masuP->flag & 0xF) {
        masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
        for(i=0; i<masuP->linkNum; i++) {
            if(MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i]) & 0x4000) {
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

static BOOL MB2_PathCheck(int id)
{
    if(MB2_PathLenGet(id, 25, 0) != -1) {
        return TRUE;
    }
    return FALSE;
}

static s16 MB2_PathLenGet(s16 id, s16 len, s16 allF)
{
    mb2_PathMasuNo = len;
    mb2_PathLen = len;
    mb2_PathAllF = allF;
    mb2_PathValidF = 0;
    PathCheck(id, len);
    if(mb2_PathValidF) {
        return mb2_PathLen;
    }
    return -1;
}

// NONMATCHING: control flow matches (shared endId=-1 tail via goto); callee register assignment of locals differs (~86%)
static s16 PathCheck(s16 id, s16 len)
{
    s16 validF;
    s16 pathLen;
    s16 i;
    int j;
    u16 linkId;
    int num;
    int flag;
    MASU *masuP;
    int mask;
    MASU *linkMasuP;
    int endId;
    s16 linkTbl[8];
    validF = 0;
    masuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
    if(MBMasuTypeGet(MASU_LAYER_DEFAULT, id) == MASU_TYPE_STAR) {
        pathLen = mb2_PathMasuNo-len;
        if(pathLen < mb2_PathLen) {
            mb2_PathLen = pathLen;
        }
        mb2_PathValidF = 1;
        return TRUE;
    }
    if(MBMasuTypeGet(MASU_LAYER_DEFAULT, id) != 0 && MBMasuTypeGet(MASU_LAYER_DEFAULT, id) != MASU_TYPE_STAR) {
        len--;
    }
    if(len >= 0) {
        for(i=0; i<masuP->linkNum; i++) {
            mask = MBBranchFlagGet()|0x06000000;
            if(!(mask & MBMasuFlagGet(MASU_LAYER_DEFAULT, masuP->linkTbl[i])) && PathCheck(masuP->linkTbl[i], len)) {
                validF = 1;
            }
        }
    }
    if(mb2_PathAllF && len < mb2_PathMasuNo-1 && (masuP->flag & 0xF)) {
        linkMasuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
        flag = linkMasuP->flag & 0xF;
        if(flag == 2 || flag == 4 || flag == 6 || flag == 8) {
            endId = -1;
        } else {
            if(linkMasuP->flag & 0xF) {
                linkMasuP = MBMasuGet(MASU_LAYER_DEFAULT, id);
                for(j=0; j<linkMasuP->linkNum; j++) {
                    if(MBMasuFlagGet(MASU_LAYER_DEFAULT, linkMasuP->linkTbl[j]) & 0x4000) {
                        break;
                    }
                }
                if(j < linkMasuP->linkNum) {
                    linkId = linkMasuP->linkTbl[j];
                    num = MB2_MasuLinkGet(linkId, linkTbl, TRUE, TRUE);
                    for(j=0; j<num; j++) {
                        if(id != linkTbl[j]) {
                            break;
                        }
                    }
                    if(j < num) {
                        endId = linkTbl[j];
                        goto found;
                    }
                }
            }
            endId = -1;
        }
found:
        id = endId;
        if(id != -1 && PathCheck(id, len)) {
            validF = 1;
        }
    }
    if(validF) {
        return TRUE;
    }
    return FALSE;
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
    MBPlayerMotionNoShiftSet(playerNo, 1, 0, 8, HU3D_MOTATTR_LOOP);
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

static float fn_1_BF54(float t, float a, float b)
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

static float fn_1_CEB8(float t, float p0, float p1, float p2, float p3, float d)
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
    out->x = fn_1_CEB8(t, p0->x, p1->x, p2->x, p3->x, d);
    out->y = fn_1_CEB8(t, p0->y, p1->y, p2->y, p3->y, d);
    out->z = fn_1_CEB8(t, p0->z, p1->z, p2->z, p3->z, d);
}

static void MB2_CoinInit(void)
{
    MB2_COIN *coin;
    OMOBJ *obj;
    int i;
    int j;
    obj = mb2_CoinObj = MBAddObj(32768, 0, 0, MB2_CoinUpdate);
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

static void MB2_CoinUpdate(OMOBJ *obj)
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

static int MB2_CoinEffCreateRand(HuVecF pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir)
{
    HuVecF newPos;
    HuVecF vel;
    GXColor color;
    float rnd;
    float unused;
    if(mb2_CoinEffObj == NULL) {
        return -1;
    }
    newPos.x = pos.x+(xRange*(-0.5f+MBCapsuleEffRandF()));
    newPos.y = pos.y+(yRange*(-0.5f+MBCapsuleEffRandF()));
    newPos.z = pos.z+zOfs;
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

static int MB2_CoinEffCreateColRand(HuVecF pos, float scale, float speed, float xRange, float yRange, float zOfs, int dir)
{
    HuVecF newPos;
    HuVecF vel;
    float unused;
    if(mb2_CoinEffObj == NULL) {
        return -1;
    }
    newPos.x = pos.x+(xRange*(-0.5f+MBCapsuleEffRandF()));
    newPos.y = pos.y+(yRange*(-0.5f+MBCapsuleEffRandF()));
    newPos.z = pos.z+zOfs;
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
    work->animP = animP = HuSprAnimRead(HuDataReadNum(0xCD001E, HU_MEMNUM_OVL));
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
// NONMATCHING: register choice only (col/time swapped r29/r30) (~95%)
static void MB2_SplashEffCreateRandX(Vec *pos, GXColor col, float rate, int layer)
{
    HuVecF vel;
    GXColor color;
    float rot;
    GXColor *colorP;
    int time;
    vel.x = 0;
    vel.z = 0;
    vel.y = 5*(0.8f+(0.1f*MBCapsuleEffRandF()));
    color = col;
    colorP = &color;
    time = 60*(0.25f+(0.05f*MBCapsuleEffRandF()));
    rot = 360*MBCapsuleEffRandF();
    MB2_SplashEffCreate(rate*(100*(0.75f+(0.5f*MBCapsuleEffRandF()))), pos, &vel, rot, 0.8166667f, colorP, time, layer);
}

static void ParticleDraw(HU3DMODEL *modelP, Mtx *mtx);

static HU3DMODELID MB2_ParticleCreate(ANIMDATA *animP, s16 num)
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
                *work += 6;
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


#include "REL/mgtourDll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#include "port/ws_overrides.h"
#endif

#include <math.h>
#include <string.h>

typedef struct TourScorePt_s {
    HuVec2f pos;
    float w;
} TOURSCOREPT;

typedef struct TourScorePath_s {
    int num;
    TOURSCOREPT pt[3];
} TOURSCOREPATH;

typedef struct TourScoreWork_s {
    /* 0x00 */ HUSPRGRPID grpId;
    /* 0x02 */ s16 unk2[5];
    /* 0x0C */ s16 mode;
    /* 0x0E */ s16 unkE[1];
    /* 0x10 */ HUSPRGRPID grpFrame;
    /* 0x12 */ HUSPRGRPID grpFrameBG;
    /* 0x14 */ int order[4];
    /* 0x24 */ HUSPRGRPID grpTitle;
    /* 0x26 */ HUSPRGRPID grpGlow;
    /* 0x28 */ s16 *mdlId;
    /* 0x2C */ s16 playerOrder[4];
    /* 0x34 */ ANIMDATA *fbAnim[4];
    /* 0x44 */ TOURPLAYER *player;
} TOURSCOREWORK;

void fn_1_D658(void);
void fn_1_DEFC(void);
void fn_1_F708(void);
void fn_1_F9D0(void);

static HuVec2f lbl_1_data_3F0[2] = {
    { 288.0f, 800.0f },
    { 288.0f, 240.0f },
};

static HuVec2f lbl_1_data_400[2] = {
    { 288.0f, 800.0f },
    { 288.0f, 150.0f },
};

static HuVec2f lbl_1_data_410[2] = {
    { 288.0f, 800.0f },
    { 288.0f, 240.0f },
};

static int lbl_1_data_420[12] = {
    0x9A0012, 0x9A0013, 0x9A0014, 0x9A0015, 0x9A0016, 0x9A0017,
    0x9A0018, 0x9A0019, 0x9A001A, 0x9A001B, 0x9A001C, 0x9A001D,
};

static HuVec2f lbl_1_data_450 = { 0.0f, -20.0f };

static HuVec2f lbl_1_data_458[12] = {
    { -128.0f, -45.0f },
    { -63.0f, -45.0f },
    { -128.0f, 75.0f },
    { -63.0f, 75.0f },
    { 126.0f, -45.0f },
    { 189.0f, -45.0f },
    { 126.0f, 75.0f },
    { 189.0f, 75.0f },
    { -61.0f, 109.0f },
    { 65.0f, 109.0f },
    { -61.0f, -76.0f },
    { 62.0f, -76.0f },
};

static u8 lbl_1_data_4B8[12][4] = {
    { 0x2A, 0x94, 0x00, 0x00 },
    { 0xAA, 0x0C, 0x20, 0x00 },
};

static int lbl_1_data_4E8[12] = { 1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1 };

static char lbl_1_data_518[] = "root_head";
static char lbl_1_data_522[] = "ske_head";

static char *lbl_1_data_52C[15] = {
    lbl_1_data_518, lbl_1_data_518, lbl_1_data_522, lbl_1_data_522, lbl_1_data_522,
    lbl_1_data_522, lbl_1_data_522, lbl_1_data_522, lbl_1_data_522, lbl_1_data_522,
    lbl_1_data_522, lbl_1_data_522, lbl_1_data_522, lbl_1_data_522, lbl_1_data_522,
};

static HuVecF lbl_1_data_568[13] = {
    { 0.0f, 110.0f, 0.0f },
    { 0.0f, 125.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f },
    { 0.0f, 120.0f, 0.0f },
    { 0.0f, 100.0f, 0.0f },
    { 0.0f, 140.0f, 0.0f },
    { 0.0f, 160.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
};

static HuVecF lbl_1_data_604[13] = {
    { -15.0f, 80.0f, 0.0f },
    { 0.0f, 75.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f },
    { 7.0f, 72.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 90.0f, 0.0f },
    { -25.0f, 170.0f, 0.0f },
    { 4.0f, 70.0f, 0.0f },
    { 0.0f, 55.0f, 0.0f },
    { 60.0f, 45.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
};

static HuVecF lbl_1_data_6A0[13] = {
    { 22.0f, 97.0f, 0.0f },
    { -15.0f, 120.0f, 0.0f },
    { 5.0f, 145.0f, 0.0f },
    { 8.0f, 120.0f, 0.0f },
    { 3.0f, 105.0f, 0.0f },
    { -4.0f, 140.0f, 0.0f },
    { 7.0f, 160.0f, 0.0f },
    { 12.0f, 75.0f, 0.0f },
    { 0.0f, 77.0f, 0.0f },
    { 8.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
    { 0.0f, 80.0f, 0.0f },
};

// The original symbol lbl_1_data_6A0 spans 0x208 bytes; the rest is not referenced by this unit
static float lbl_1_data_73C[91] = {
    -10.0f, 5.0f, 0.0f, 10.0f, 0.0f, -10.0f, 5.0f, -15.0f, 0.0f, -20.0f, 0.0f, 10.0f, -5.0f, -25.0f, 5.0f, -15.0f, -5.0f, 0.0f, 15.0f, 10.0f, 0.0f, -5.0f, 0.0f, -5.0f, 0.0f, -5.0f,
    15.0f, 25.0f, 15.0f, 30.0f, 30.0f, 10.0f, 20.0f, 10.0f, 0.0f, 10.0f, 10.0f, 10.0f, 10.0f, 0.0f, -5.0f, 0.0f, -20.0f, 0.0f, -10.0f, -10.0f, -25.0f, 0.0f, -20.0f, 0.0f, 0.0f, 0.0f,
    -20.0f, 5.0f, -20.0f, 0.0f, 0.0f, 0.0f, -15.0f, 0.0f, 10.0f, 0.0f, 10.0f, 0.0f, 10.0f, -10.0f, 5.0f, 0.0f, 10.0f, 0.0f, -10.0f, 5.0f, -15.0f, 0.0f, -20.0f, 0.0f, 10.0f, -5.0f, -25.0f, 5.0f, -15.0f, -5.0f, 0.0f, 15.0f, 10.0f, 0.0f, -5.0f, 0.0f, -5.0f, 0.0f, -5.0f,
};

static HuVec2f lbl_1_data_8A8[14] = {
    { 99.0f, 259.0f },
    { 226.0f, 259.0f },
    { 352.0f, 259.0f },
    { 479.0f, 259.0f },
    { 163.0f, 163.0f },
    { 163.0f, 348.0f },
    { 415.0f, 163.0f },
    { 415.0f, 348.0f },
    { 289.0f, 600.0f },
    { 289.0f, 132.0f },
    { 188.0f, 140.0f },
    { 388.0f, 140.0f },
#ifdef TARGET_PC
    { -330.0f, 640.0f },   /* the two who wait: farther out, their rims stood in the lower corners of a 16:9 picture */
    { 906.0f, 640.0f },
#else
    { -200.0f, 550.0f },
    { 776.0f, 550.0f },
#endif
};

static HuVec2f lbl_1_data_918 = { 288.0f, 125.0f };

static TOURSCOREPATH lbl_1_data_920[14] = {
    { 1, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 3, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f } } },
    { 3, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f } } },
    { 3, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f } } },
    { 3, { { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, 20.0f } } },
    { 3, { { { 0.0f, 0.0f }, 40.0f }, { { 0.0f, 0.0f }, 40.0f }, { { 0.0f, 0.0f }, 15.0f } } },
    { 2, { { { 0.0f, 0.0f }, 40.0f }, { { 0.0f, 0.0f }, 20.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 60.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 60.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 120.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
    { 1, { { { 0.0f, 0.0f }, 120.0f }, { { 0.0f, 0.0f }, -1.0f }, { { 0.0f, 0.0f }, -1.0f } } },
};

static HuVec2f lbl_1_data_B50 = { 0.0f, -160.0f };

static HuVec2f lbl_1_data_B58[4] = {
    { -178.0f, 0.0f },
    { -59.333332f, 0.0f },
    { 59.333332f, 0.0f },
    { 178.0f, 0.0f },
};

static HuVec2f lbl_1_data_B78[4] = {
    { -178.0f, 45.0f },
    { -59.333332f, 45.0f },
    { 59.333332f, 45.0f },
    { 178.0f, 45.0f },
};

static HuVec2f lbl_1_data_B98[4] = {
    { -178.0f, -30.0f },
    { -59.333332f, -30.0f },
    { 59.333332f, -30.0f },
    { 178.0f, -30.0f },
};

static HuVec2f lbl_1_data_BB8 = { -178.0f, -90.0f };

static HuVecF lbl_1_bss_176E0[4];
static HuVecF lbl_1_bss_17710[4];
static HuVecF lbl_1_bss_17740[4];
static HuVecF lbl_1_bss_17770[4];
static TOURSCOREWORK lbl_1_bss_177A0;

void fn_1_B8C4(s16 layerNo)
{
    int i;
    if(Hu3DCameraBit == 2 && lbl_1_bss_177A0.player != 0) {
        for(i=0; i<4; i++) {
            Hu3DFbCopyExec((s16)(s32)(lbl_1_bss_176E0[i].x-40.0f), (s16)(s32)(lbl_1_bss_176E0[i].y-40.0f), 80, 80, GX_TF_RGB5A3, 0, lbl_1_bss_177A0.fbAnim[i]->bmp->data);
        }
        Hu3DZClear();
    }
}

void fn_1_B9C0(void)
{
    HuVecF pos;
    TOURPLAYER *player;
    int i;
    int t;
    int len = 120;
    float ratio;
    for(t=0; t<=len; t++) {
        ratio = (float)t/(float)len;
        for(i=0; i<4; i++) {
            player = &lbl_1_bss_177A0.player[lbl_1_bss_177A0.playerOrder[i]];
            PSVECSubtract(&lbl_1_bss_17710[i], &lbl_1_bss_17740[i], &pos);
            PSVECScale(&pos, &pos, ratio);
            PSVECSubtract(&lbl_1_bss_17770[i], &pos, &pos);
            Hu3DModelPosSetV(player->mdlId, &pos);
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

static void fn_1_BB14(s8 *arr, int num)
{
    s8 tmp[4];
    int i;
    for(i=num; i--; ) {
        tmp[i] = arr[i];
    }
    for(i=1; i<num; i++) {
        arr[i-1] = tmp[i];
    }
    arr[num-1] = tmp[0];
}

static void fn_1_BB78(int *order)
{
    int sp[4];
    switch(fn_1_9D4(0)) {
        case 0:
            order[0] = 4;
            order[1] = 5;
            sp[2] = 0;
            sp[0] = 1;
            break;
        case 1:
            order[0] = 5;
            order[1] = 4;
            sp[2] = 1;
            sp[0] = 0;
            break;
        case -1:
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
            order[3] = 3;
            break;
    }
    switch(fn_1_9D4(1)) {
        case 0:
            order[2] = 6;
            order[3] = 7;
            sp[3] = 2;
            sp[1] = 3;
            break;
        case 1:
            order[2] = 7;
            order[3] = 6;
            sp[3] = 3;
            sp[1] = 2;
            break;
        case -1:
            order[2] = 2;
            order[3] = 3;
            break;
    }
    switch(fn_1_9D4(2)) {
        case 0:
            order[sp[1]] = 8;
            break;
        case 1:
            order[sp[0]] = 8;
            break;
    }
    switch(fn_1_9D4(3)) {
        case 0:
            order[sp[2]] = 9;
            break;
        case 1:
            order[sp[3]] = 9;
            break;
    }
}

static void fn_1_BD40(void)
{
    int i;
    TOURSCOREPATH *path;
    int j;
    for(i=14; i--; ) {
        path = &lbl_1_data_920[i];
        for(j=3; j--; ) {
            path->pt[j].pos.x += lbl_1_data_450.x;
            path->pt[j].pos.y += lbl_1_data_450.y;
        }
    }
    for(i=14; i--; ) {
        lbl_1_data_8A8[i].x += lbl_1_data_450.x;
        lbl_1_data_8A8[i].y += lbl_1_data_450.y;
    }
    for(i=12; i--; ) {
        lbl_1_data_458[i].x += lbl_1_data_450.x;
        lbl_1_data_458[i].y += lbl_1_data_450.y;
    }
    lbl_1_data_918.x += lbl_1_data_450.x;
    lbl_1_data_918.y += lbl_1_data_450.y;
    lbl_1_data_400[1].x += lbl_1_data_450.x;
    lbl_1_data_400[1].y += lbl_1_data_450.y;
}

static void fn_1_BF2C(void)
{
    TOURSCOREPATH *p;
    p = &lbl_1_data_920[0];
    p->pt[0].pos.x = lbl_1_data_8A8[0].x;
    p->pt[0].pos.y = 196.0f;
    p = &lbl_1_data_920[1];
    p->pt[0].pos.x = lbl_1_data_8A8[1].x;
    p->pt[0].pos.y = 196.0f;
    p = &lbl_1_data_920[2];
    p->pt[0].pos.x = lbl_1_data_8A8[2].x;
    p->pt[0].pos.y = 196.0f;
    p = &lbl_1_data_920[3];
    p->pt[0].pos.x = lbl_1_data_8A8[3].x;
    p->pt[0].pos.y = 196.0f;
    p = &lbl_1_data_920[4];
    p->pt[0].pos.x = lbl_1_data_8A8[0].x;
    p->pt[0].pos.y = 196.0f;
    p->pt[1].pos.x = lbl_1_data_8A8[4].x;
    p->pt[1].pos.y = 196.0f;
    p->pt[2].pos.x = lbl_1_data_8A8[4].x;
    p->pt[2].pos.y = lbl_1_data_8A8[4].y;
    p = &lbl_1_data_920[5];
    p->pt[0].pos.x = lbl_1_data_8A8[0].x;
    p->pt[0].pos.y = 315.0f;
    p->pt[1].pos.x = lbl_1_data_8A8[5].x;
    p->pt[1].pos.y = 315.0f;
    p->pt[2].pos.x = lbl_1_data_8A8[5].x;
    p->pt[2].pos.y = lbl_1_data_8A8[5].y;
    p = &lbl_1_data_920[6];
    p->pt[0].pos.x = lbl_1_data_8A8[2].x;
    p->pt[0].pos.y = 196.0f;
    p->pt[1].pos.x = lbl_1_data_8A8[6].x;
    p->pt[1].pos.y = 196.0f;
    p->pt[2].pos.x = lbl_1_data_8A8[6].x;
    p->pt[2].pos.y = lbl_1_data_8A8[6].y;
    p = &lbl_1_data_920[7];
    p->pt[0].pos.x = lbl_1_data_8A8[2].x;
    p->pt[0].pos.y = 315.0f;
    p->pt[1].pos.x = lbl_1_data_8A8[7].x;
    p->pt[1].pos.y = 315.0f;
    p->pt[2].pos.x = lbl_1_data_8A8[7].x;
    p->pt[2].pos.y = lbl_1_data_8A8[7].y;
    p = &lbl_1_data_920[8];
    p->pt[0].pos.x = lbl_1_data_8A8[8].x;
    p->pt[0].pos.y = lbl_1_data_8A8[7].y;
    p->pt[1].pos.x = lbl_1_data_8A8[8].x;
    p->pt[1].pos.y = lbl_1_data_8A8[7].y;
    p->pt[2].pos.x = lbl_1_data_8A8[8].x;
    p->pt[2].pos.y = lbl_1_data_8A8[8].y;
    p = &lbl_1_data_920[9];
    p->pt[0].pos.x = lbl_1_data_8A8[9].x;
    p->pt[0].pos.y = lbl_1_data_8A8[4].y;
    p->pt[1].pos.x = lbl_1_data_8A8[9].x;
    p->pt[1].pos.y = lbl_1_data_8A8[9].y;
    p = &lbl_1_data_920[10];
    p->pt[0].pos = lbl_1_data_8A8[10];
    p = &lbl_1_data_920[11];
    p->pt[0].pos = lbl_1_data_8A8[11];
    p = &lbl_1_data_920[12];
    p->pt[0].pos = lbl_1_data_8A8[12];
    p = &lbl_1_data_920[13];
    p->pt[0].pos = lbl_1_data_8A8[13];
}

static const HuVecF lbl_1_rodata_1B0 = { 0.0f, 0.0f, -1.0f };

static void fn_1_C2E4(void)
{
    HuVecF src;
    HuVecF pos;
    int order[4];
    int mdlId;
    int i;
    HuVecF dir;
    fn_1_BB78(order);
    for(i=4; i--; ) {
        mdlId = lbl_1_bss_177A0.mdlId[i+12];
        src.x = lbl_1_data_8A8[order[i]].x;
        src.y = lbl_1_data_8A8[order[i]].y;
        src.z = 1000.0f;
        Hu3D2Dto3D(&src, 4, &pos);
        Hu3DModelPosSetV(mdlId, &pos);
    }
    dir = lbl_1_rodata_1B0;
    mdlId = lbl_1_bss_177A0.mdlId[4];
    src.x = lbl_1_data_918.x;
    src.y = lbl_1_data_918.y;
    src.z = 1200.0f;
    Hu3D2Dto3D(&src, 4, &pos);
    Hu3DModelPosSetV(mdlId, &pos);
}

void fn_1_C434(s16 *mdlIds, TOURPLAYER *player)
{
    int i;
    lbl_1_bss_177A0.mdlId = mdlIds;
    lbl_1_bss_177A0.grpId = -1;
    lbl_1_bss_177A0.mode = 0;
    lbl_1_bss_177A0.grpFrame = -1;
    lbl_1_bss_177A0.grpFrameBG = -1;
    lbl_1_bss_177A0.grpGlow = -1;
    for(i=4; i--; ) {
        lbl_1_bss_177A0.fbAnim[i] = HuSprAnimMake(80, 80, ANIM_BMP_RGB5A3);
        lbl_1_bss_177A0.fbAnim[i]->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_177A0.fbAnim[i]->bmp->dataSize, HU_MEMNUM_OVL);
        memset(lbl_1_bss_177A0.fbAnim[i]->bmp->data, 0, lbl_1_bss_177A0.fbAnim[i]->bmp->dataSize);
    }
    Hu3DLayerHookSet(1, fn_1_B8C4);
    fn_1_BD40();
    fn_1_BF2C();
}

void fn_1_C76C(void)
{
    int i;
    for(i=4; i--; ) {
        HuSprAnimKill(lbl_1_bss_177A0.fbAnim[i]);
    }
}

void fn_1_C7BC(int *order, int *charNo)
{
    int i;
    for(i=4; i--; ) {
        lbl_1_bss_177A0.playerOrder[i] = order[i];
    }
}

void fn_1_C804(void)
{
    HUSPRGRPID grp;
    ANIMDATA *anim;
    int i;
    int member;
    HuVec2f pos;
    if(lbl_1_bss_177A0.grpId < 0) {
        grp = HuSprGrpCreate(14);
        lbl_1_bss_177A0.grpId = grp;
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A000E, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
        HuSprScaleSet(grp, 0, 72.0f, 60.0f);
#ifdef TARGET_PC
        HuSprScaleSet(grp, 0, 96.0f, 60.0f);              /* 16:9: the dark plate covers the wide picture by itself, */
        HuSprGrpWsSet(grp, PORT_WSA_CENTRE);              /* what stands on it was stretched with it */
#endif
        HuSprTPLvlSet(grp, 0, 0.5f);
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0011, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(grp, 1, HuSprCreate(anim, 70, 0));
        HuSprPosSet(grp, 1, lbl_1_data_450.x, lbl_1_data_450.y);
        for(i=12; i--; ) {
            pos = lbl_1_data_450;
            member = i+2;
            anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_420[i], HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 50, 0));
            HuSprPosSet(grp, member, pos.x, pos.y);
            HuSprColorSet(grp, member, lbl_1_data_4B8[lbl_1_data_4E8[i]][0], lbl_1_data_4B8[lbl_1_data_4E8[i]][1], lbl_1_data_4B8[lbl_1_data_4E8[i]][2]);
        }
        HuSprGrpDrawNoSet(grp, 0x40);
        HuSprGrpPosSet(grp, lbl_1_data_3F0[0].x, lbl_1_data_3F0[0].y);
        grp = HuSprGrpCreate(1);
        lbl_1_bss_177A0.grpTitle = grp;
        switch(GwCommon.languageNo) {
            case 0:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0010, HU_MEMNUM_OVL, HEAP_MODEL));
                break;
            case 1:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0024, HU_MEMNUM_OVL, HEAP_MODEL));
                break;
        }
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
        HuSprGrpDrawNoSet(grp, 0x40);
        HuSprGrpPosSet(grp, lbl_1_data_400[0].x, lbl_1_data_400[0].y);
        HuSprExecLayerSet(0x40, 3);
    }
    fn_1_D658();
    if(fn_1_7E4(0x80000000) == 0) {
        fn_1_7AC(0x80000000);
        HuPrcChildCreate(fn_1_DEFC, 100, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_CB8C(int *order)
{
    HuVecF pos;
    HUSPRGRPID grp;
    int member;
    ANIMDATA *anim;
    int mdl;
    int i;
    if(lbl_1_bss_177A0.grpFrame < 0) {
        grp = HuSprGrpCreate(11);
        lbl_1_bss_177A0.grpFrameBG = grp;
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A000E, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 100, 0));
        HuSprScaleSet(grp, 0, 72.0f, 60.0f);
#ifdef TARGET_PC
        HuSprScaleSet(grp, 0, 96.0f, 60.0f);              /* 16:9: the dark plate covers the wide picture by itself, */
        HuSprGrpWsSet(grp, PORT_WSA_CENTRE);              /* what stands on it was stretched with it */
#endif
        HuSprTPLvlSet(grp, 0, 0.7f);
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0020, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(grp, 1, HuSprCreate(anim, 40, 0));
        HuSprPosSet(grp, 1, lbl_1_data_B50.x, lbl_1_data_B50.y);
        HuSprGrpDrawNoSet(grp, 0x40);
        HuSprGrpPosSet(grp, lbl_1_data_410[0].x, lbl_1_data_410[0].y);
        grp = HuSprGrpCreate(11);
        lbl_1_bss_177A0.grpFrame = grp;
        for(i=4; i--; ) {
            member = i+2;
            anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0021, HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 70, 0));
            HuSprPosSet(grp, member, lbl_1_data_B58[i].x, lbl_1_data_B58[i].y);
        }
        for(i=4; i--; ) {
            member = i+6;
            anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A001E, HU_MEMNUM_OVL, HEAP_MODEL));
            HuSprGrpMemberSet(grp, member, HuSprCreate(anim, 50, i));
            HuSprPosSet(grp, member, lbl_1_data_B78[i].x, lbl_1_data_B78[i].y);
        }
        anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A001F, HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprGrpMemberSet(grp, 10, HuSprCreate(anim, 40, 0));
        HuSprPosSet(grp, 10, lbl_1_data_BB8.x, lbl_1_data_BB8.y);
        HuSprGrpDrawNoSet(grp, 0x40);
        HuSprGrpPosSet(grp, lbl_1_data_410[0].x, lbl_1_data_410[0].y);
        HuSprExecLayerSet(0x40, 3);
    }
    for(i=4; i--; ) {
        lbl_1_bss_177A0.order[i] = order[i];
        lbl_1_data_B98[i].x += lbl_1_data_410[1].x;
        lbl_1_data_B98[i].y += lbl_1_data_410[1].y;
        pos.x = lbl_1_data_B98[i].x;
        pos.y = lbl_1_data_B98[i].y;
        pos.z = 1000.0f;
        Hu3D2Dto3D(&pos, 16, &pos);
        mdl = lbl_1_bss_177A0.mdlId[lbl_1_bss_177A0.order[i]+12];
        Hu3DModelPosSetV(mdl, &pos);
    }
    if(fn_1_7E4(0x40000000) == 0) {
        fn_1_7AC(0x40000000);
        HuPrcChildCreate(fn_1_F708, 100, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_CFEC(int mode)
{
    HuVecF dir;
    int order[4];
    HuVecF pos;
    HuVecF src;
    int mdlId;
    int mdlId2;
    int i;
    int j;
    if(mode != 0) {
        fn_1_BB78(order);
        for(i=4; i--; ) {
            mdlId = lbl_1_bss_177A0.mdlId[i+12];
            src.x = lbl_1_data_8A8[order[i]].x;
            src.y = lbl_1_data_8A8[order[i]].y;
            src.z = 1000.0f;
            Hu3D2Dto3D(&src, 4, &pos);
            Hu3DModelPosSetV(mdlId, &pos);
        }
        dir = lbl_1_rodata_1B0;
        mdlId = lbl_1_bss_177A0.mdlId[4];
        src.x = lbl_1_data_918.x;
        src.y = lbl_1_data_918.y;
        src.z = 1200.0f;
        Hu3D2Dto3D(&src, 4, &pos);
        Hu3DModelPosSetV(mdlId, &pos);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpId, lbl_1_data_3F0[1].x, lbl_1_data_3F0[1].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpTitle, lbl_1_data_400[0].x, lbl_1_data_400[0].y);
        for(j=4; j--; ) {
            mdlId2 = lbl_1_bss_177A0.mdlId[j+12];
            Hu3DModelAttrReset(mdlId2, 1);
            Hu3DModelScaleSet(mdlId2, 0.35f, 0.35f, 0.1f);
        }
    } else {
        HuSprGrpPosSet(lbl_1_bss_177A0.grpId, lbl_1_data_3F0[0].x, lbl_1_data_3F0[0].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpTitle, lbl_1_data_400[0].x, lbl_1_data_400[0].y);
        for(j=4; j--; ) {
            mdlId2 = lbl_1_bss_177A0.mdlId[j+12];
            Hu3DModelAttrSet(mdlId2, 1);
        }
    }
}

void fn_1_D29C(int mode)
{
    int mdlId;
    int i;
    if(mode != 0) {
        HuSprGrpPosSet(lbl_1_bss_177A0.grpFrame, lbl_1_data_410[1].x, lbl_1_data_410[1].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpFrameBG, lbl_1_data_410[1].x, lbl_1_data_410[1].y);
        for(i=4; i--; ) {
            mdlId = lbl_1_bss_177A0.mdlId[i+12];
            Hu3DModelAttrReset(mdlId, 1);
            Hu3DModelScaleSet(mdlId, 0.42f, 0.42f, 0.1f);
        }
    } else {
        HuSprGrpPosSet(lbl_1_bss_177A0.grpFrame, lbl_1_data_410[0].x, lbl_1_data_410[0].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpFrameBG, lbl_1_data_410[0].x, lbl_1_data_410[0].y);
        for(i=4; i--; ) {
            mdlId = lbl_1_bss_177A0.mdlId[i+12];
            Hu3DModelAttrSet(mdlId, 1);
        }
    }
}

void fn_1_D418(int mode)
{
    HuVecF dir;
    int order[4];
    HuVecF pos;
    HuVecF src;
    int mdlId;
    int i;
    if(mode != 0) {
        fn_1_BB78(order);
        for(i=4; i--; ) {
            mdlId = lbl_1_bss_177A0.mdlId[i+12];
            src.x = lbl_1_data_8A8[order[i]].x;
            src.y = lbl_1_data_8A8[order[i]].y;
            src.z = 1000.0f;
            Hu3D2Dto3D(&src, 4, &pos);
            Hu3DModelPosSetV(mdlId, &pos);
        }
        dir = lbl_1_rodata_1B0;
        mdlId = lbl_1_bss_177A0.mdlId[4];
        src.x = lbl_1_data_918.x;
        src.y = lbl_1_data_918.y;
        src.z = 1200.0f;
        Hu3D2Dto3D(&src, 4, &pos);
        Hu3DModelPosSetV(mdlId, &pos);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpId, lbl_1_data_3F0[1].x, lbl_1_data_3F0[1].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpTitle, lbl_1_data_400[0].x, lbl_1_data_400[0].y);
    } else {
        HuSprGrpPosSet(lbl_1_bss_177A0.grpId, lbl_1_data_3F0[0].x, lbl_1_data_3F0[0].y);
        HuSprGrpPosSet(lbl_1_bss_177A0.grpTitle, lbl_1_data_400[1].x, lbl_1_data_400[1].y);
    }
}

void fn_1_D61C(int mode)
{
    lbl_1_bss_177A0.mode = mode;
}

int fn_1_D630(void)
{
    return lbl_1_bss_177A0.mode == 1;
}

void fn_1_D658(void)
{
    int grp = lbl_1_bss_177A0.grpId;
    int i;
    TOURSCOREWORK *work;
    for(i=12; i--; ) {
        HuSprAttrSet(grp, i+2, 4);
    }
    switch(fn_1_9D4(0)) {
        case 0:
            HuSprAttrReset(grp, 2, 4);
            HuSprAttrReset(grp, 5, 4);
            break;
        case 1:
            HuSprAttrReset(grp, 3, 4);
            HuSprAttrReset(grp, 4, 4);
            break;
    }
    switch(fn_1_9D4(1)) {
        case 0:
            HuSprAttrReset(grp, 6, 4);
            HuSprAttrReset(grp, 9, 4);
            break;
        case 1:
            HuSprAttrReset(grp, 7, 4);
            HuSprAttrReset(grp, 8, 4);
            break;
    }
    switch(fn_1_9D4(2)) {
        case 0:
            HuSprAttrReset(grp, 11, 4);
            break;
        case 1:
            HuSprAttrReset(grp, 10, 4);
            break;
    }
    switch(fn_1_9D4(3)) {
        case 0:
            HuSprAttrReset(grp, 12, 4);
            break;
        case 1:
            HuSprAttrReset(grp, 13, 4);
            break;
    }
    work = &lbl_1_bss_177A0;
    work->mode = 0;
}

void fn_1_D820(int mode, TOURPLAYER *player)
{
    HuVecF pos3D;
    HuVecF pos2D;
    HuVecF dir;
    int order[4];
    HuVecF pos;
    HuVecF src;
    TOURPLAYER *p;
    s16 x;
    s16 y;
    int mdlId;
    int i;
    HuPrcVSleep();
    lbl_1_bss_177A0.player = player;
    for(i=0; i<4; i++) {
        p = &player[lbl_1_bss_177A0.playerOrder[i]];
        switch(p->mot) {
            case 0:
                OSReport("stand\n");
                Hu3DModelObjPosGet(p->mdlId, "root", &pos3D);
                PSVECAdd(&lbl_1_data_568[p->charNo], &pos3D, &pos3D);
                Hu3D3Dto2D(&pos3D, 2, &pos2D);
#ifdef TARGET_PC
                x = PortWsEfbX(pos2D.x);
#else
                x = 1.1111111111111112 * pos2D.x;
#endif
                y = pos2D.y;
                break;
            case 3:
                OSReport("lose\n");
                Hu3DModelObjPosGet(p->mdlId, "root", &pos3D);
                PSVECAdd(&lbl_1_data_604[p->charNo], &pos3D, &pos3D);
                Hu3D3Dto2D(&pos3D, 2, &pos2D);
#ifdef TARGET_PC
                x = PortWsEfbX(pos2D.x);
#else
                x = 1.1111111111111112 * pos2D.x;
#endif
                y = pos2D.y;
                break;
            case 2:
                OSReport("win\n");
                Hu3DModelObjPosGet(p->mdlId, "root", &pos3D);
                PSVECAdd(&lbl_1_data_6A0[p->charNo], &pos3D, &pos3D);
                Hu3D3Dto2D(&pos3D, 2, &pos2D);
#ifdef TARGET_PC
                x = PortWsEfbX(pos2D.x);
#else
                x = 1.1111111111111112 * pos2D.x;
#endif
                y = pos2D.y;
                break;
        }
        x &= 0xFFFE;
        y &= 0xFFFE;
        lbl_1_bss_176E0[i].x = x;
        lbl_1_bss_176E0[i].y = y;
    }
    HuPrcVSleep();
    for(i=4; i--; ) {
        mdlId = lbl_1_bss_177A0.mdlId[i+12];
        Hu3DAnimCreate(lbl_1_bss_177A0.fbAnim[i], mdlId, "S3TC_touei");
    }
    if(mode != 0) {
        fn_1_BB78(order);
        for(i=4; i--; ) {
            mdlId = lbl_1_bss_177A0.mdlId[i+12];
            src.x = lbl_1_data_8A8[order[i]].x;
            src.y = lbl_1_data_8A8[order[i]].y;
            src.z = 1000.0f;
            Hu3D2Dto3D(&src, 4, &pos);
            Hu3DModelPosSetV(mdlId, &pos);
        }
        dir = lbl_1_rodata_1B0;
        mdlId = lbl_1_bss_177A0.mdlId[4];
        src.x = lbl_1_data_918.x;
        src.y = lbl_1_data_918.y;
        src.z = 1200.0f;
        Hu3D2Dto3D(&src, 4, &pos);
        Hu3DModelPosSetV(mdlId, &pos);
        return;
    }
    for(i=0; i<4; i++) {
        p = &player[lbl_1_bss_177A0.playerOrder[i]];
        Hu3DModelObjPosGet(p->mdlId, "root", &pos3D);
        lbl_1_bss_17770[i] = pos3D;
        PSVECAdd(&lbl_1_data_568[p->charNo], &pos3D, &pos3D);
        Hu3D3Dto2D(&pos3D, 2, &pos2D);
#ifdef TARGET_PC
        lbl_1_bss_176E0[i].x = (s16)((s32)(PortWsEfbX(pos2D.x)) & 0xFFFE);
#else
        lbl_1_bss_176E0[i].x = (s16)((s32)(1.1111111111111112 * pos2D.x) & 0xFFFE);
#endif
        lbl_1_bss_176E0[i].y = (s16)((s32)pos2D.y & 0xFFFE);
        lbl_1_bss_17740[i] = lbl_1_data_568[p->charNo];
        switch(p->mot) {
            case 0:
                lbl_1_bss_17710[i] = lbl_1_data_568[p->charNo];
                break;
            case 3:
                lbl_1_bss_17710[i] = lbl_1_data_604[p->charNo];
                break;
            case 2:
                lbl_1_bss_17710[i] = lbl_1_data_6A0[p->charNo];
                break;
        }
    }
    HuPrcChildCreate(fn_1_B9C0, 200, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: stack layout / register allocation differ (about 30% match); logic follows the original.
// 19 Dec structdiff: remaining DIFFs are harmless: (a) original hoists `4 - cnt` into a temp before `timer2 = 1`
// in case 3 (same values), (b) `tgt[j] < 8 && tgt[j] >= 4` range test reloads tgt[j] instead of reusing a register.
void fn_1_DEFC(void)
{
    TOURSCOREWORK *work = &lbl_1_bss_177A0;
    int sndId = -1;
    int timer;
    int cnt;
    int timer2;
    int cnt2;
    int cnt3;
    int numAttr;
    int attrNo[2];
    s8 order[4];
    HuVec2f from[4];
    int tgt[4];
    int ord[4];
    int tim[4];
    int seg[4];
    HuVecF src;
    HuVecF p0;
    HuVecF p1;
    HuVecF pos;
    HuVec2f center;
    HuVecF dir;
    TOURSCOREPATH *path;
    TOURSCOREPT *pt;
    float ease;
    float ratio;
    float fade;
    float scale;
    float radius;
    float ang;
    float angStep;
    ANIMDATA *anim;
    HUSPRGRPID grp;
    int mdlId;
    int j;
    int k;
    while(fn_1_7E4(0x80000000) != 0) {
        {
            switch(work->mode) {
                case 0:
                    work->mode = 1;
                    break;
                case 2:
                    for(j=4; j--; ) {
                        order[j] = j;
                    }
                    fn_1_BB14(order, 4);
                    cnt = 4;
                    timer = 120;
                    timer2 = 6;
                    work->mode = 3;
                    break;
                case 3:
                    cnt2 = 4-cnt;
                    timer2--;
                    if(timer2 == 0) {
                        fn_1_BB14(order, cnt);
                        timer2 = 6;
                        for(j=cnt; j--; ) {
                            mdlId = work->mdlId[order[j]+12];
                            src.x = lbl_1_data_8A8[cnt2+j].x;
                            src.y = lbl_1_data_8A8[cnt2+j].y;
                            src.z = 1000.0f;
                            Hu3D2Dto3D(&src, 4, &pos);
                            Hu3DModelPosSetV(mdlId, &pos);
                        }
                    }
                    timer--;
                    if(timer == 0) {
                        timer = 60;
                        mdlId = work->mdlId[cnt2+12];
                        src.x = lbl_1_data_8A8[cnt2].x;
                        src.y = lbl_1_data_8A8[cnt2].y;
                        src.z = 1000.0f;
                        Hu3D2Dto3D(&src, 4, &pos);
                        Hu3DModelPosSetV(mdlId, &pos);
                        switch(cnt) {
                            case 4:
                                HuAudFXPlayPan(0x4A5, 52);
                                break;
                            case 3:
                                HuAudFXPlayPan(0x4A5, 70);
                                break;
                            case 2:
                                HuAudFXPlayPan(0x4A5, 82);
                                break;
                        }
                        cnt--;
                        if(cnt == 1) {
                            mdlId = work->mdlId[15];
                            src.x = lbl_1_data_8A8[3].x;
                            src.y = lbl_1_data_8A8[3].y;
                            src.z = 1000.0f;
                            Hu3D2Dto3D(&src, 4, &pos);
                            Hu3DModelPosSetV(mdlId, &pos);
                            work->mode = 1;
                        }
                        timer2 = 1;
                        for(j=cnt; j--; ) {
                            order[j] = (4-cnt)+j;
                        }
                    }
                    break;
                case 4:
                    for(j=4; j--; ) {
                        tgt[j] = -1;
                    }
                    fn_1_BB78(ord);
                    switch(fn_1_99C()) {
                        case 0:
                            tgt[0] = 10;
                            tgt[1] = 11;
                            tgt[2] = 12;
                            tgt[3] = 13;
                            break;
                        case 1:
                            tgt[0] = 12;
                            tgt[1] = 13;
                            tgt[2] = 10;
                            tgt[3] = 11;
                            break;
                        case 2:
                            if(ord[0] == 4) {
                                tgt[0] = 12;
                                tgt[1] = 10;
                            } else {
                                tgt[0] = 10;
                                tgt[1] = 12;
                            }
                            if(ord[2] == 6) {
                                tgt[2] = 13;
                                tgt[3] = 11;
                            } else {
                                tgt[2] = 11;
                                tgt[3] = 13;
                            }
                            break;
                        case 3:
                            if(ord[0] == 4) {
                                tgt[0] = 10;
                                tgt[1] = 12;
                            } else {
                                tgt[0] = 12;
                                tgt[1] = 10;
                            }
                            if(ord[2] == 6) {
                                tgt[2] = 11;
                                tgt[3] = 13;
                            } else {
                                tgt[2] = 13;
                                tgt[3] = 11;
                            }
                            break;
                    }
                    for(j=4; j--; ) {
                        tim[j] = 0;
                        seg[j] = 0;
                    }
                    work->mode = 5;
                    break;
                case 5:
                    cnt2 = 0;
                    for(j=4; j--; ) {
                        if(tgt[j] >= 0) {
                            mdlId = work->mdlId[j+12];
                            path = &lbl_1_data_920[tgt[j]];
                            pt = &path->pt[seg[j]];
                            ease = sin(M_PI*(float)sin(M_PI*((float)tim[j]/pt->w)*0.5)*0.5);
                            if(seg[j] == 0) {
                                src.x = from[j].x;
                                src.y = from[j].y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            } else {
                                src.x = path->pt[seg[j]-1].pos.x;
                                src.y = path->pt[seg[j]-1].pos.y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            }
                            src.x = pt->pos.x;
                            src.y = pt->pos.y;
                            src.z = 1000.0f;
                            Hu3D2Dto3D(&src, 4, &p1);
                            PSVECSubtract(&p1, &p0, &p1);
                            PSVECScale(&p1, &p1, ease);
                            PSVECAdd(&p1, &p0, &src);
                            Hu3DModelPosSetV(mdlId, &src);
                            tim[j]++;
                            if(pt->w <= (float)tim[j]) {
                                tim[j] = 0;
                                seg[j]++;
                                if(path->num == seg[j]) {
                                    tgt[j] = -1;
                                }
                            }
                        } else {
                            cnt2++;
                        }
                    }
                    if(cnt2 == 4) {
                        work->mode = 1;
                    }
                    break;
                case 6:
                    for(j=4; j--; ) {
                        tgt[j] = -1;
                    }
                    fn_1_BB78(ord);
                    switch(fn_1_99C()) {
                        case 0:
                            if(fn_1_7E4(8) == 0) {
                                sndId = HuAudFXPlay(0x4AB);
                            }
                            tgt[0] = 0;
                            tgt[1] = 1;
                            break;
                        case 1:
                            if(fn_1_7E4(8) == 0) {
                                sndId = HuAudFXPlay(0x4AB);
                            }
                            tgt[2] = 2;
                            tgt[3] = 3;
                            break;
                    }
                    for(j=4; j--; ) {
                        from[j] = lbl_1_data_8A8[ord[j]];
                        tim[j] = 0;
                        seg[j] = 0;
                    }
                    work->mode = 7;
                    break;
                case 7:
                    cnt3 = 0;
                    for(j=4; j--; ) {
                        if(tgt[j] >= 0) {
                            mdlId = work->mdlId[j+12];
                            path = &lbl_1_data_920[tgt[j]];
                            pt = &path->pt[seg[j]];
                            ratio = (float)tim[j]/pt->w;
                            if(seg[j] == 0) {
                                src.x = from[j].x;
                                src.y = from[j].y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            } else {
                                src.x = path->pt[seg[j]-1].pos.x;
                                src.y = path->pt[seg[j]-1].pos.y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            }
                            src.x = pt->pos.x;
                            src.y = pt->pos.y;
                            src.z = 1000.0f;
                            Hu3D2Dto3D(&src, 4, &p1);
                            PSVECSubtract(&p1, &p0, &p1);
                            PSVECScale(&p1, &p1, ratio);
                            PSVECAdd(&p1, &p0, &src);
                            Hu3DModelPosSetV(mdlId, &src);
                            tim[j]++;
                            if(pt->w <= (float)tim[j]) {
                                tim[j] = 0;
                                seg[j]++;
                                if(path->num == seg[j]) {
                                    from[j] = path->pt[seg[j]-1].pos;
                                    tgt[j] = -1;
                                }
                            }
                        } else {
                            cnt3++;
                        }
                    }
                    if(cnt3 == 4) {
                        if(sndId >= 0) {
                            HuAudFXStop(sndId);
                            sndId = -1;
                        }
                        work->mode = 1;
                    }
                    break;
                case 8:
                    center = lbl_1_data_918;
                    center.y -= 20.0f;
                    if(work->grpGlow < 0) {
                        grp = HuSprGrpCreate(12);
                        work->grpGlow = grp;
                        center = lbl_1_data_918;
                        center.y -= 20.0f;
                        radius = 30.0f;
                        angStep = 0.5235988f;
                        ang = 0.0f;
                        for(j=12; j--; ) {
                            anim = HuSprAnimRead(HuDataSelHeapReadNum(0x9A0023, HU_MEMNUM_OVL, HEAP_MODEL));
                            HuSprGrpMemberSet(grp, j, HuSprCreate(anim, 40, 0));
                            // ORIGINAL BUG: the angle is never advanced here, so all glow sprites start at the same spot
                            HuSprPosSet(work->grpGlow, j, center.x+radius*cos(ang), center.y+radius*sin(ang));
                        }
                    }
                    timer = 120;
                    HuPrcChildCreate(fn_1_F9D0, 100, 0x1000, 0, HuPrcCurrentGet());
                    HuAudFXPlay(0x4AA);
                    omVibrate(GwPlayerConf[fn_1_938(fn_1_96C())].padNo, 20, 4, 2);
                    work->mode = 9;
                    break;
                case 9:
                    center = lbl_1_data_918;
                    center.y -= 20.0f;
                    ratio = (float)timer/120.0f;
                    scale = 0.10000000149011612+0.9*ratio;
                    radius = 30.0f+50.0f*(1.0f-ratio);
                    angStep = 0.5235988f;
                    ang = 0.0f;
                    for(j=12; j--; ) {
                        HuSprPosSet(work->grpGlow, j, center.x+radius*cos(ang), center.y+radius*sin(ang));
                        HuSprTPLvlSet(work->grpGlow, j, 0.5f*ratio);
                        HuSprScaleSet(work->grpGlow, j, scale, scale);
                        ang = ang + angStep;
                    }
                    timer--;
                    if(timer == 0) {
                        work->mode = 1;
                    }
                    break;
                case 10:
                    for(j=4; j--; ) {
                        tgt[j] = -1;
                    }
                    fn_1_BB78(ord);
                    cnt = 4;
                    switch(fn_1_99C()) {
                        case 0:
                            numAttr = 2;
                            if(fn_1_96C() == 0) {
                                attrNo[0] = 2;
                                attrNo[1] = 5;
                                tgt[0] = 4;
                                tgt[1] = 5;
                            } else {
                                attrNo[0] = 3;
                                attrNo[1] = 4;
                                tgt[0] = 5;
                                tgt[1] = 4;
                            }
                            break;
                        case 1:
                            numAttr = 2;
                            if(fn_1_96C() == 0) {
                                attrNo[0] = 6;
                                attrNo[1] = 9;
                                tgt[2] = 6;
                                tgt[3] = 7;
                            } else {
                                attrNo[0] = 7;
                                attrNo[1] = 8;
                                tgt[2] = 7;
                                tgt[3] = 6;
                            }
                            break;
                        case 2:
                            numAttr = 1;
                            if(fn_1_96C() == 0) {
                                attrNo[0] = 11;
                                if(ord[2] == 6) {
                                    tgt[3] = 8;
                                } else {
                                    tgt[2] = 8;
                                }
                            } else {
                                attrNo[0] = 10;
                                if(ord[0] == 4) {
                                    tgt[1] = 8;
                                } else {
                                    tgt[0] = 8;
                                }
                            }
                            break;
                        case 3:
                            numAttr = 1;
                            if(fn_1_96C() == 0) {
                                attrNo[0] = 12;
                                if(ord[0] == 4) {
                                    tgt[0] = 9;
                                } else {
                                    tgt[1] = 9;
                                }
                            } else {
                                attrNo[0] = 13;
                                if(ord[2] == 6) {
                                    tgt[2] = 9;
                                } else {
                                    tgt[3] = 9;
                                }
                            }
                            cnt = 2;
                            break;
                    }
                    for(j=numAttr; j--; ) {
                        HuSprAttrReset(work->grpId, attrNo[j], 4);
                        HuSprTPLvlSet(work->grpId, attrNo[j], 0.0f);
                    }
                    for(j=4; j--; ) {
                        if(tgt[j] < 8) {
                            if(tgt[j] < 4) {
                            } else {
                                lbl_1_data_920[tgt[j]].pt[0].pos.x = lbl_1_data_8A8[ord[j]].x;
                            }
                        }
                    }
                    for(j=4; j--; ) {
                        from[j] = lbl_1_data_8A8[ord[j]];
                        tim[j] = 0;
                        seg[j] = 0;
                    }
                    timer = 0;
                    sndId = HuAudFXPlay(0x4AB);
                    work->mode = 11;
                    break;
                case 11:
                    ratio = (float)timer/60.0f;
                    if(cnt != 0) {
                        fade = sin(M_PI*ratio);
                    } else {
                        fade = sin(M_PI*ratio*0.5);
                        timer++;
                    }
                    for(j=4; j--; ) {
                        if(tgt[j] >= 0 && ord[j] != tgt[j]) {
                            mdlId = work->mdlId[j+12];
                            path = &lbl_1_data_920[tgt[j]];
                            pt = &path->pt[seg[j]];
                            ease = (float)tim[j]/pt->w;
                            if(seg[j] == 0) {
                                src.x = from[j].x;
                                src.y = from[j].y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            } else {
                                src.x = path->pt[seg[j]-1].pos.x;
                                src.y = path->pt[seg[j]-1].pos.y;
                                src.z = 1000.0f;
                                Hu3D2Dto3D(&src, 4, &p0);
                            }
                            src.x = pt->pos.x;
                            src.y = pt->pos.y;
                            src.z = 1000.0f;
                            Hu3D2Dto3D(&src, 4, &p1);
                            PSVECSubtract(&p1, &p0, &p1);
                            PSVECScale(&p1, &p1, ease);
                            PSVECAdd(&p1, &p0, &src);
                            Hu3DModelPosSetV(mdlId, &src);
                            tim[j]++;
                            if(pt->w <= (float)tim[j]) {
                                if(tgt[j] == 8 && seg[j] == 1) {
                                    if(sndId >= 0) {
                                        HuAudFXStop(sndId);
                                        sndId = -1;
                                    }
                                    omVibrate(GwPlayerConf[fn_1_938(fn_1_96C() == 0)].padNo, 20, 4, 2);
                                    HuAudFXPlay(0x4AC);
                                }
                                tim[j] = 0;
                                seg[j]++;
                                if(path->num == seg[j]) {
                                    from[j] = path->pt[seg[j]-1].pos;
                                    tgt[j] = -1;
                                }
                            }
                        }
                    }
                    for(j=numAttr; j--; ) {
                        HuSprTPLvlSet(work->grpId, attrNo[j], fade);
                    }
                    timer++;
                    if(timer%60 == 0) {
                        if(cnt == 0) {
                            work->mode = 1;
                        }
                        if(sndId >= 0) {
                            HuAudFXStop(sndId);
                            sndId = -1;
                        }
                        cnt--;
                        timer = 0;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_F708(void)
{
    HuVecF pos;
    float angle[4];
    HuVec2f tmp;
    float wave;
    float s;
    int mdlId;
    int i;
    for(i=4; i--; ) {
        angle[i] = (u32)frandmod(360);
    }
    while(fn_1_7E4(0x40000000) != 0) {
        for(i=4; i--; ) {
            s = sin(M_PI*angle[i]/180.0);
            wave = 10.0f*s;
            tmp.x = lbl_1_data_B98[i].x;
            tmp.y = wave+lbl_1_data_B98[i].y;
            pos.x = tmp.x;
            pos.y = tmp.y;
            pos.z = 1000.0f;
            Hu3D2Dto3D(&pos, 16, &pos);
            mdlId = lbl_1_bss_177A0.mdlId[lbl_1_bss_177A0.order[i]+12];
            Hu3DModelPosSetV(mdlId, &pos);
            HuSprPosSet(lbl_1_bss_177A0.grpFrame, i+2, lbl_1_data_B58[i].x, wave+lbl_1_data_B58[i].y);
            HuSprPosSet(lbl_1_bss_177A0.grpFrame, i+6, lbl_1_data_B78[i].x, wave+lbl_1_data_B78[i].y);
            if(i == 0) {
                HuSprPosSet(lbl_1_bss_177A0.grpFrame, 10, lbl_1_data_BB8.x, lbl_1_data_BB8.y+wave);
            }
            angle[i] += 2.0f;
            if(angle[i] >= 360.0f) {
                angle[i] -= 360.0f;
            }
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_F9D0(void)
{
    float scale;
    int timer;
    int active = 1;
    int mode = 0;
    while(active != 0) {
        switch(mode) {
            case 0:
                timer = 10;
                mode = 1;
                break;
            case 1:
                scale = 1.0f-(float)timer/10.0f;
                scale = (float)sin(M_PI*scale*0.5)*0.2f+1.0f;
                Hu3DModelScaleSet(lbl_1_bss_177A0.mdlId[4], scale, scale, scale);
                timer--;
                if(timer == 0) {
                    mode = 2;
                    timer = 30;
                }
                break;
            case 2:
                scale = (float)timer/30.0f;
                scale = (float)sin(M_PI*scale*0.5)*0.2f+1.0f;
                Hu3DModelScaleSet(lbl_1_bss_177A0.mdlId[4], scale, scale, scale);
                timer--;
                if(timer == 0) {
                    active = 0;
                }
                break;
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

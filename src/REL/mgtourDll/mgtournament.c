#include "REL/mgtourDll.h"

#include "game/thpmain.h"
#include <string.h>
#include <math.h>

// TODO(shared header): include/game/sprite.h (declaration is commented out there)
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);

static void fn_1_48B4(void);
static void fn_1_5540(void);
static void fn_1_56C0(void);
static void fn_1_6538(void);
static void fn_1_7450(void);
static void fn_1_7CB8(void);
static void fn_1_9094(void);
static void fn_1_A5D8(void);
static void fn_1_C30(void);
static void fn_1_A6BC(HuVecF *pos);
static void fn_1_B318(void);
static void fn_1_B678(HU3DMODEL *modelP, Mtx *mtx);
static void fn_1_A94C(void);
static float fn_1_A644(void);
static void fn_1_A910(void);

static unsigned int lbl_1_data_0[10] = {
    0x8C0000,
    0x8C0001,
    0x8C0032,
    0x8C0031,
    0x8C0052,
    0x8C0036,
    0x870099,
    0x8C001A,
    0x8C002E,
    0,
};

static HuVecF lbl_1_data_28[6] = {
    { -160.0f, 0.0f, 160.0f },
    { 0.0f, 0.0f, 160.0f },
    { 160.0f, 0.0f, 160.0f },
    { 320.0f, 0.0f, 160.0f },
    { -180.0f, 31.0f, 420.0f },
    { 167.0f, 31.0f, 420.0f },
};

static HuVecF lbl_1_data_70 = { 0.0f, -300.0f, -7000.0f };

static HuVecF lbl_1_data_7C[5] = {
    { 0.0f, 100.0f, 0.0f },
    { -320.0f, 100.0f, 140.0f },
    { -420.0f, 100.0f, 140.0f },
    { -380.0f, 100.0f, 140.0f },
    { 20.0f, 100.0f, 140.0f },
};

static TOURMG lbl_1_data_B8[TOUR_MG_MAX] = {
    { 0x37, 0x21D, 0 },
    { 0x38, 0x21E, 0 },
    { 0x39, 0x21F, 0 },
    { 0x3A, 0x220, 0 },
    { 0x3B, 0x221, 0 },
    { 0x3C, 0x222, 0 },
    { 0x3D, 0x223, 0 },
    { 0x3E, 0x224, 0 },
    { 0x41, 0x227, 0 },
    { 0x42, 0x228, 0 },
    { 0x3F, 0x225, 0 },
    { 0x40, 0x226, 0 },
    { 0x43, 0x229, 0 },
    { 0x44, 0x22A, 0 },
    { 0x45, 0x22B, 0 },
};

static HuVecF lbl_1_data_114 = { 0.0f, -100.0f, -2000.0f };

static u8 lbl_1_data_120[16] = {
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xA0, 0xA0, 0xFF, 0x00, 0x80, 0xC0, 0xFF, 0x00,
};

static HU3DPARMANPARAM lbl_1_data_130 = {
    0x3C,
    0,
    1.0f,
    10.0f,
    5.0f,
    { 0.0f, -0.4f, 0.0f },
    15.0f,
    1.0f,
    70.0f,
    0.95f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

static float lbl_1_data_180[13] = {
    -35.0f, -35.0f, -35.0f, -45.0f, -50.0f, -35.0f, -40.0f, -35.0f, -60.0f, -80.0f, -80.0f, -80.0f, -80.0f,
};

static float lbl_1_data_1B4[13] = {
    0.0f, 0.0f, 1000.0f, 0.0f, -3000.0f, 1000.0f, 0.0f, 0.0f, -8000.0f, -3000.0f, -3000.0f, -3000.0f, -3000.0f,
};

static u8 lbl_1_data_1E8[16] = {
    0x80, 0x80, 0x80, 0xFF, 0x40, 0x40, 0x40, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0x40, 0x80,
};

static HU3DPARMANPARAM lbl_1_data_1F8 = {
    0x28,
    0,
    0.3f,
    30.0f,
    10.0f,
    { 0.0f, -0.2f, 0.0f },
    2.0f,
    1.0f,
    40.0f,
    0.98f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0xFF, 0xFF, 0xFF, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};

// Character voice SE table: [charNo][4]
static int lbl_1_data_248[10][4] = {
    { 504, 512, 506, 511 },
    { 484, 492, 486, 491 },
    { 604, 612, 606, 611 },
    { 684, 692, 686, 691 },
    { 644, 652, 646, 651 },
    { 444, 452, 446, 451 },
    { 664, 672, 666, 671 },
    { 464, 472, 466, 471 },
    { 624, 632, 626, 631 },
    { 564, 572, 566, 571 },
};


static char lbl_1_data_2E8[] = "Load Time:%d\n";
static char lbl_1_data_2F6[] = "Finished!\n";
static char lbl_1_data_301[] = "ukiwa_naka";
static char lbl_1_data_30C[] = "mgtournament.c : \x82\x63\x82\x6B\x82\x6B\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x81\x49\x81\x49\n";
static char lbl_1_data_339[] = "\t[Player %d : No %d] = Coin %d\n";

static HuVecF lbl_1_data_35C[4] = {
    { 255.0f, 191.25f, 204.0f },
    { 255.0f, 255.0f, 153.0f },
    { 178.5f, 255.0f, 255.0f },
    { 153.0f, 255.0f, 191.25f },
};

static HuVecF lbl_1_data_38C[4] = {
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
    { 1.0f, 1.0f, 1.0f },
};

static char lbl_1_data_3BC[] = "%s";
static char lbl_1_data_3BF[] = "m546-kami01";
static char lbl_1_data_3CB[] = "m546-kami02";
static char lbl_1_data_3D7[] = "m546-kami03";
static char lbl_1_data_3E3[] = "m546-kami04";

typedef struct TourConfettiPiece_s {
    /* 0x00 */ s16 active;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ s16 life;
    /* 0x06 */ s16 type;
    /* 0x08 */ s16 moving;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ HuVecF pos;
    /* 0x18 */ HuVecF vel;
    /* 0x24 */ HuVecF rot;
    /* 0x30 */ HuVecF rotSpd;
    /* 0x3C */ float scale;
    /* 0x40 */ float tpLvl;
    /* 0x44 */ HuVecF col1;
    /* 0x50 */ HuVecF col2;
} TOURCONFETTIPIECE;

typedef struct TourConfetti_s {
    /* 0x00 */ s16 active;
    /* 0x02 */ s16 spawning;
    /* 0x04 */ s16 side;
    /* 0x06 */ u8 pad6[2];
    /* 0x08 */ HuVecF spawnPos[2];
    /* 0x20 */ float scale;
    /* 0x24 */ s16 timer;
    /* 0x26 */ s16 spawnMax;
    /* 0x28 */ s16 spawnCnt;
    /* 0x2A */ s16 aliveNum;
    /* 0x2C */ u8 pad2C[2];
    /* 0x2E */ HU3DMODELID mdlId[4];
    /* 0x36 */ char objName[4][0x20];
    /* 0xB6 */ HU3DMODELID hookId;
} TOURCONFETTI;

static TOURCONFETTIPIECE lbl_1_bss_0[1000];
static TOURCONFETTI lbl_1_bss_16760;

static TOURWORK *lbl_1_bss_16818;
static TOURMODEWORK *lbl_1_bss_1681C;
static TOURWORK lbl_1_bss_16820;

s32 _prolog(void)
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

void fn_1_A0(s8 *a, s8 *b, s8 n)
{
    int i;
    int j;
    s8 t;
    s8 t2;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (a[i] > a[j]) {
                t = a[i];
                a[i] = a[j];
                a[j] = t;
                if (b) {
                    t2 = b[i];
                    b[i] = b[j];
                    b[j] = t2;
                }
            }
        }
    }
}

void fn_1_140(s8 *arr, int n)
{
    s8 tmp[0x100];
    int i;
    int j;
    int r;

    for (i = n; i--;) {
        tmp[i] = arr[i];
    }
    for (i = n; i--;) {
        if (i != 0) {
            r = frandmod(i + 1);
        } else {
            r = 0;
        }
        arr[i] = tmp[r];
        for (j = 0; j <= i; j++) {
            if (j != r && j > r) {
                tmp[j - 1] = tmp[j];
            }
        }
    }
}

// The compiler inlined this routine in several callers; kept as an inline copy so those functions match.
static inline int AngleApproach(float *ang, float target, float step)
{
    float diff = *ang - target;
    float change = fmodf(diff, 180);
    float wrap = fmodf(diff, 360);
    if (fabsf(wrap) > 180.0f) {
        if (change > 0) {
            change = -(180.0f - fabsf(change));
        } else {
            change = 180.0f - fabsf(change);
        }
    }
    if (fabsf(change) < step) {
        *ang = target;
        return 1;
    }
    if (change > 0) {
        change -= step;
    } else {
        change += step;
    }
    *ang = target + change;
    return 0;
}

int fn_1_204(float *ang, float target, float step)
{
    float diff = *ang - target;
    float change = fmodf(diff, 180);
    float wrap = fmodf(diff, 360);
    if (fabsf(wrap) > 180.0f) {
        if (change > 0) {
            change = -(180.0f - fabsf(change));
        } else {
            change = 180.0f - fabsf(change);
        }
    }
    if (fabsf(change) < step) {
        *ang = target;
        return 1;
    }
    if (change > 0) {
        change -= step;
    } else {
        change += step;
    }
    *ang = target + change;
    return 0;
}

void fn_1_40C(int n)
{
    while (n--) {
        HuPrcVSleep();
    }
}

void fn_1_448(int a, int b)
{
    WipeCreate(1, a, b);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
}

void fn_1_49C(int a, int b)
{
    WipeCreate(2, a, b);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
}

void fn_1_4F0(void)
{
    u32 tick;
    int dataNo;

    lbl_1_bss_16818->loadDone = 0;
    tick = OSGetTick();
    dataNo = HuDataDirReadAsync(mgDataTbl[lbl_1_bss_16818->mgIdx].dataDir);
    while (HuDataGetAsyncStat(dataNo) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_16818->loadDone = 1;
    OSReport(lbl_1_data_2E8, OSTicksToMilliseconds(OSGetTick() - tick));
    OSReport(lbl_1_data_2F6);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_5CC(int mgIdx)
{
    lbl_1_bss_16818->mgIdx = mgIdx;
    HuDataDirClose(DATA_mgtour);
    HuDataDirClose(DATA_instpic);
    CharModelDataClose(-1);
    if (fn_1_7E4(4) == 0) {
        HuPrcChildCreate(fn_1_4F0, 200, 0x3000, 0, HuPrcCurrentGet());
        return;
    }
    lbl_1_bss_16818->loadDone = 1;
}

HUWINID fn_1_660(void)
{
    return lbl_1_bss_16818->winId;
}

void fn_1_674(TOURPLAYER *player, int no)
{
    int pan = (s32)(32.0f * (player->pos.x / 200.0f)) + 64;
    HuAudFXPlayPan(lbl_1_data_248[player->charNo][no], pan);
}

void fn_1_708(void)
{
    if (fn_1_7E4(0x20) == 0) {
        fn_1_7AC(0x20);
        HuWinExOpen(lbl_1_bss_16818->winId);
    }
}

void fn_1_750(void)
{
    if (fn_1_7E4(0x20) != 0) {
        fn_1_7C8(0x20);
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
}

void fn_1_7AC(u32 flag)
{
    lbl_1_bss_16818->flag |= flag;
}

void fn_1_7C8(u32 flag)
{
    lbl_1_bss_16818->flag &= ~flag;
}

u32 fn_1_7E4(u32 flag)
{
    return lbl_1_bss_16818->flag & flag;
}

void fn_1_7FC(int flag)
{
    lbl_1_bss_1681C->flag |= flag;
}

void fn_1_81C(int flag)
{
    lbl_1_bss_1681C->flag &= ~flag;
}

int fn_1_83C(int flag)
{
    return lbl_1_bss_1681C->flag & flag;
}

void fn_1_854(u32 flag)
{
    lbl_1_bss_16818->mesFlag |= flag;
}

void fn_1_870(u32 flag)
{
    lbl_1_bss_16818->mesFlag &= ~flag;
}

u32 fn_1_88C(u32 flag)
{
    return lbl_1_bss_16818->mesFlag & flag;
}

u32 fn_1_8A4(void)
{
    return mgDataTbl[lbl_1_bss_16818->mg[lbl_1_bss_1681C->list[lbl_1_bss_1681C->cur]].mgIdx].nameMes;
}

int fn_1_904(int no)
{
    return lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[no]].charNo;
}

int fn_1_938(int no)
{
    return lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[no]].no;
}

int fn_1_96C(void)
{
    return lbl_1_bss_16818->sortNo[2];
}

int fn_1_984(void)
{
    return lbl_1_bss_16818->sortNo[3];
}

int fn_1_99C(void)
{
    return lbl_1_bss_1681C->num;
}

s8 fn_1_9B4(int no)
{
    return lbl_1_bss_16818->player[no].no;
}

int fn_1_9D4(int no)
{
    if (lbl_1_bss_1681C->num <= no) {
        return -1;
    }
    return lbl_1_bss_1681C->order[no];
}

void fn_1_A14(int mdlId, float start, float end)
{
    Hu3DMotionStartEndSet(mdlId, start, end);
    Hu3DMotionTimeSet(mdlId, start);
    Hu3DMotionShapeTimeSet(mdlId, start);
}

// NONMATCHING: inlined fn_1_88C uses extra registers in this build (87.3%)
void fn_1_A7C(void)
{
    int i;
    int j;
    s32 padNo[4];

    HuWinDisablePlayerSet(lbl_1_bss_16818->winId, 0xF);
    while (fn_1_88C(lbl_1_bss_16818->mesWaitFlag) == 0) {
        for (i = 4; i--;) {
            padNo[i] = -1;
            if (GwPlayerConf[i].type != 0) {
                padNo[i] = 0x100;
            }
        }
        HuWinComKeyWait(padNo[0], padNo[1], padNo[2], padNo[3], 10);
        for (j = 30; j--;) {
            HuPrcVSleep();
        }
    }
    HuWinDisablePlayerReset(lbl_1_bss_16818->winId, 0xF);
    HuWinComKeyReset();
    HuPrcEnd();
}

void fn_1_B98(int flag)
{
    lbl_1_bss_16818->mesWaitFlag = flag;
    HuPrcChildCreate(fn_1_A7C, 200, 0x3000, 0, HuPrcCurrentGet());
}

void ObjectSetup(void)
{
    _SetFlag(0xB);
    HuPrcChildCreate(fn_1_C30, 200, 0x3000, 0, HuPrcCurrentGet());
}

void fn_1_C30(void)
{
    OMOVLHIS *his;
    int run;
    int next;

    his = omOvlHisGet(0);
    fn_1_48B4();
    run = 1;
    while (run) {
        next = 1;
        switch (his->evtno) {
            case 0:
                fn_1_56C0();
                run = 1;
                break;
            case 1:
                fn_1_6538();
                if ((lbl_1_bss_16818->flag & 8) == 0) {
                    fn_1_7450();
                }
                if (lbl_1_bss_1681C->flag & 1U) {
                    next = 0;
                }
                break;
            case 2:
                fn_1_9094();
                next = 0;
                break;
            case 3:
                if (lbl_1_bss_16818->flag & 2) {
                    fn_1_A5D8();
                }
                next = 0;
                run = 0;
                break;
        }
        if (next) {
            fn_1_7CB8();
        }
    }
    fn_1_5540();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_D5C(int evtno)
{
    OMOVLHIS *his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, evtno, his->stat);
}

void fn_1_DA4(void (*func)(void))
{
    HuPrcChildCreate(func, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_DE4(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;
    GXColor color = { 255, 255, 255, 255 };

    if (Hu3DCameraBit == 4) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 10.0f);
        GXSetProjection(proj, GX_ORTHOGRAPHIC);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(0);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 480);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
        GXSetAlphaUpdate(GX_FALSE);
        GXSetColorUpdate(GX_TRUE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_SPEC);
        GXSetCullMode(GX_CULL_NONE);
        HuSprTexLoad(lbl_1_bss_16818->scrollAnim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_U16, 0);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition2u16(0, 0);
        GXTexCoord2f32(lbl_1_bss_16818->scrollU, lbl_1_bss_16818->scrollV);
        GXPosition2u16(640, 0);
        GXTexCoord2f32(5.0f + lbl_1_bss_16818->scrollU, lbl_1_bss_16818->scrollV);
        GXPosition2u16(640, 480);
        GXTexCoord2f32(5.0f + lbl_1_bss_16818->scrollU, 5.0f + lbl_1_bss_16818->scrollV);
        GXPosition2u16(0, 480);
        GXTexCoord2f32(lbl_1_bss_16818->scrollU, 5.0f + lbl_1_bss_16818->scrollV);
        lbl_1_bss_16818->scrollU += 0.005;
        if (lbl_1_bss_16818->scrollU >= 1.0) {
            lbl_1_bss_16818->scrollU = 0.0f;
        }
        lbl_1_bss_16818->scrollV += 0.005;
        if (lbl_1_bss_16818->scrollV >= 1.0) {
            lbl_1_bss_16818->scrollV = 0.0f;
        }
    }
}

void fn_1_13D4(void)
{
    int mdlId;
    int i;

    lbl_1_bss_16818->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 2, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 4, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 5, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 3, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[5] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 6, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[6] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 6, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[0], 2);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[2], 2);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[3], 2);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[1], 2);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[5], 2);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[6], 2);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[0], 0x40000082);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[2], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[3], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[1], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[6], 1);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[0], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[2], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[3], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[1], 0x10);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[5], 4);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[6], 4);
    Hu3DMotionSpeedSet(lbl_1_bss_16818->mdlId[1], Hu3DMotionMotionMaxTimeGet(lbl_1_bss_16818->mdlId[1]) / 6000.0f);
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 7, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->unkE8 = mdlId;
    lbl_1_bss_16818->mdlId[4] = mdlId;
    Hu3DModelLayerSet(mdlId, 3);
    Hu3DModelAttrSet(mdlId, 1);
    Hu3DModelAttrSet(mdlId, 0x40000003);
    Hu3DReflectNoSet(1);
    Hu3DModelReflectTypeSet(mdlId, -1);
    Hu3DModelCameraSet(mdlId, 4);
    for (i = 4; i--;) {
        mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 8, HU_MEMNUM_OVL, HEAP_MODEL));
        lbl_1_bss_16818->mdlId[i + 12] = mdlId;
        Hu3DModelAttrSet(mdlId, 1);
        Hu3DModelAttrSet(mdlId, 0x40000003);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelCameraSet(mdlId, 4);
    }
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 9, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->mdlId[11] = mdlId;
    Hu3DModelAttrSet(mdlId, 0x40000003);
    Hu3DModelLayerSet(mdlId, 0);
    Hu3DModelCameraSet(mdlId, 2);
    Hu3DModelPosSetV(mdlId, &lbl_1_data_70);
    Hu3DModelScaleSet(mdlId, 10.0f, 10.0f, 10.0f);
}

void fn_1_1880(void)
{
    CamMotionExPath(0x10, lbl_1_bss_16818->camMot, lbl_1_bss_16818->camMotNum);
    lbl_1_bss_16818->flag |= 0x40;
    HuPrcEnd();
}

void fn_1_18E0(void)
{
    lbl_1_bss_16818->flag &= ~0x40;
    HuPrcChildCreate(fn_1_1880, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_1938(void)
{
    s8 order[15];
    int i;
    int cnt;
    int target;
    int pick;

    // ORIGINAL BUG: pick is used without being initialized (it is first cleared when target is set)
    target = -1;
    for (i = lbl_1_bss_16818->mgNum; i--;) {
        order[i] = i;
    }
    fn_1_140(order, lbl_1_bss_16818->mgNum);
    while (lbl_1_bss_16818->flag & 0x200) {
        if (lbl_1_bss_16818->flag & 0x80) {
            lbl_1_bss_16818->flag &= ~0x80;
            if (lbl_1_bss_16818->mgNum >= 10) {
                target = frandmod(lbl_1_bss_16818->mgNum) + 30;
            } else if (lbl_1_bss_16818->mgNum >= 7) {
                target = frandmod(lbl_1_bss_16818->mgNum) + 20;
            } else if (lbl_1_bss_16818->mgNum >= 4) {
                target = frandmod(lbl_1_bss_16818->mgNum) + 15;
            } else {
                target = frandmod(lbl_1_bss_16818->mgNum) + 10;
            }
            pick = 0;
        }
        if (target >= 0) {
            pick++;
            if (pick >= 3) {
                if (target == 0) {
                    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[5], 1);
                    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[6], 1);
                    HuAudFXPlay(0x4A7);
                    lbl_1_bss_16818->flag |= 0x100;
                } else {
                    HuAudFXPlay(0x4A6);
                    if (lbl_1_bss_16818->unk228 >= 0) {
                        Hu3DAnimKill(lbl_1_bss_16818->unk228);
                    }
                    lbl_1_bss_16818->unk228 = Hu3DAnimCreate(lbl_1_bss_16818->mgPic[order[target % lbl_1_bss_16818->mgNum]], lbl_1_bss_16818->mdlId[6], lbl_1_data_301);
                    pick = 0;
                }
                target--;
            }
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_1C68(void)
{
    if ((lbl_1_bss_16818->flag & 0x200) == 0) {
        Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[5], 1);
        Hu3DModelScaleSet(lbl_1_bss_16818->mdlId[5], 3.8f, 3.8f, 1.0f);
        Hu3DModelPosSet(lbl_1_bss_16818->mdlId[5], lbl_1_data_114.x, lbl_1_data_114.y, lbl_1_data_114.z);
        Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[6], 1);
        Hu3DModelScaleSet(lbl_1_bss_16818->mdlId[6], 3.8f, 3.8f, 1.0f);
        Hu3DModelPosSet(lbl_1_bss_16818->mdlId[6], lbl_1_data_114.x, lbl_1_data_114.y, lbl_1_data_114.z);
        lbl_1_bss_16818->flag |= 0x200;
        HuPrcChildCreate(fn_1_1938, 100, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_1DE8(void)
{
    lbl_1_bss_16818->flag |= 0x80;
    lbl_1_bss_16818->flag &= ~0x100;
}

void fn_1_1E1C(void)
{
    char *movie = mgDataTbl[lbl_1_bss_16818->mg[lbl_1_bss_1681C->list[lbl_1_bss_1681C->cur]].mgIdx].movie[0];
    HuTHPSprCreateVol(movie, 1, 0, 0.0f);
    Hu3DModelMatHookSet(lbl_1_bss_16818->mdlId[5], HuTHPMatHook);
}

// NONMATCHING: first-element load uses lbzx instead of add/lbz (98.1%)
void fn_1_1ED4(void)
{
    s8 first;

    first = ((s8 *)lbl_1_bss_1681C)[lbl_1_bss_16818->mgNum];
    lbl_1_bss_1681C->cur = 0;
    fn_1_140(lbl_1_bss_1681C->list, lbl_1_bss_16818->mgNum);
    if (lbl_1_bss_1681C->list[0] == first) {
        lbl_1_bss_1681C->list[0] = lbl_1_bss_1681C->list[lbl_1_bss_16818->mgNum / 2];
        lbl_1_bss_1681C->list[lbl_1_bss_16818->mgNum / 2] = first;
    }
}

// NOTE: the original inlines this into fn_1_9094 (verified: with `inline` fn_1_9094 is struct-equal); kept out of line so the symbol exists.
// NONMATCHING: register assignment of the s8 loop counter (92.0%)
static inline void TourModeReset(void)
{
    OMOVLHIS *his;
    int mdlId;
    s8 i;

    lbl_1_bss_1681C->flag = 0;
    lbl_1_bss_1681C->cur = 0;
    if (lbl_1_bss_16818->flag & 0x20) {
        lbl_1_bss_16818->flag &= ~0x20;
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    lbl_1_bss_1681C->camPos.z += 2000.0f;
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_1681C->camPos, &lbl_1_bss_1681C->camUp, &lbl_1_bss_1681C->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_1681C->camFov, 20.0f, 60000.0f, 1.2f);
    Hu3DCameraKill(2);
    fn_1_D29C(0);
    lbl_1_bss_16818->flag &= ~0x40000000;
    for (i = 4; i--;) {
        lbl_1_bss_1681C->unk12[i] = i;
    }
    fn_1_140(lbl_1_bss_1681C->unk12, 4);
    Hu3DModelLayerSet(lbl_1_bss_16818->mdlId[4], 3);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[4], 1);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[4], 4);
    mdlId = lbl_1_bss_16818->mdlId[2];
    Hu3DMotionStartEndSet(mdlId, 0.0f, 28.0f);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    Hu3DMotionShapeTimeSet(mdlId, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[2], 0x40000002);
    lbl_1_bss_16818->flag &= ~0x4000;
    HuTHPClose();
    HuPrcVSleep();
    while (HuTHPProcCheck() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_2078(void)
{
    TourModeReset();
}

// NONMATCHING: register assignment of the model id local (93.6%)
void fn_1_242C(void)
{
    int mdlId;

    mdlId = lbl_1_bss_16818->mdlId[0];
    Hu3DMotionStartEndSet(mdlId, 0.0f, 179.0f);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    Hu3DMotionShapeTimeSet(mdlId, 0.0f);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[0], 0x40000082);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[0], 0x40000041);
    Hu3DCameraMotionOn(lbl_1_bss_16818->mdlId[0], 0x10);
    while (Hu3DMotionEndCheck(lbl_1_bss_16818->mdlId[0]) == 0) {
        HuPrcVSleep();
    }
    Hu3DCameraMotionOff(lbl_1_bss_16818->mdlId[0]);
    mdlId = lbl_1_bss_16818->mdlId[0];
    Hu3DMotionStartEndSet(mdlId, 180.0f, 359.0f);
    Hu3DMotionTimeSet(mdlId, 180.0f);
    Hu3DMotionShapeTimeSet(mdlId, 180.0f);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[0], 0x40000082);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[0], 0x40000041);
    lbl_1_bss_16818->flag |= 0x40;
    HuPrcEnd();
}

void fn_1_25E4(void)
{
    lbl_1_bss_16818->flag &= ~0x40;
    HuPrcChildCreate(fn_1_242C, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_263C(int camBit)
{
    int mdlId;
    int i;
    float spacing = 200.0f;

    for (i = 4; i--;) {
        mdlId = lbl_1_bss_16818->mdlId[i + 7];
        Hu3DModelPosSet(mdlId, -(1.5f * spacing) + ((float)i * spacing), 0.0f, lbl_1_data_1B4[lbl_1_bss_16818->player[i].charNo]);
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelCameraSet(mdlId, 2);
        Hu3DModelLayerSet(mdlId, 0);
        mdlId = lbl_1_bss_16818->mdlId[i + 12];
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelCameraSet(mdlId, camBit);
    }
    Hu3DCameraCreate(2);
    Hu3DCameraPerspectiveSet(2, 1.2f, 15000.0f, 40000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    Hu3DCameraPosSet(2, 0.0f, 100.0f, 30000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 100.0f, 0.0f);
}

// NONMATCHING: float constant 200.0f is held in f31 in the original (92.8%)
// The original inlines this body into fn_1_56C0/6538/7450 and also emits it standalone as fn_1_28C0.
static inline void TourCamInit(void)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    int mdlId;
    int i;
    float spacing;

    lbl_1_bss_16818->flag |= 0x400;
    Hu3DCameraKill(0x10);
    pos.x = pos.y = 0.0f;
    pos.z = lbl_1_bss_1681C->camPos.z;
    up.x = up.z = 0.0f;
    up.y = 1.0f;
    target.x = target.y = target.z = 0.0f;
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(4, 0, 0, 640, 480);
    Hu3DCameraPosSetV(4, &pos, &up, &target);
    Hu3DCameraPerspectiveSet(4, lbl_1_bss_1681C->camFov, 20.0f, 13000.0f, 1.2f);
    spacing = 200.0f;
    for (i = 4; i--;) {
        mdlId = lbl_1_bss_16818->mdlId[i + 7];
        Hu3DModelPosSet(mdlId, -(1.5f * spacing) + ((float)i * spacing), 0.0f, lbl_1_data_1B4[lbl_1_bss_16818->player[i].charNo]);
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelCameraSet(mdlId, 2);
        Hu3DModelLayerSet(mdlId, 0);
        mdlId = lbl_1_bss_16818->mdlId[i + 12];
        Hu3DModelAttrReset(mdlId, 1);
        Hu3DModelLayerSet(mdlId, 4);
        Hu3DModelCameraSet(mdlId, 4);
    }
    Hu3DCameraCreate(2);
    Hu3DCameraPerspectiveSet(2, 1.2f, 15000.0f, 40000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 640, 480);
    Hu3DCameraPosSet(2, 0.0f, 100.0f, 30000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 100.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[6], 1);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[4], 1);
    fn_1_C804();
    fn_1_D820(1, lbl_1_bss_16818->player);
    fn_1_CFEC(1);
}

void fn_1_28C0(void)
{
    TourCamInit();
}

void fn_1_2CE8(void)
{
    int mdlId;
    int i;

    lbl_1_bss_16818->flag &= ~0x400;
    for (i = 4; i--;) {
        mdlId = lbl_1_bss_16818->mdlId[i + 7];
        Hu3DModelCameraSet(mdlId, 0x10);
        Hu3DModelLayerSet(mdlId, 4);
    }
    Hu3DCameraCreate(0x10);
    Hu3DCameraKill(6);
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_1681C->camPos, &lbl_1_bss_1681C->camUp, &lbl_1_bss_1681C->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_1681C->camFov, 20.0f, 60000.0f, 1.2f);
    fn_1_CFEC(0);
}

// NONMATCHING: register/stack layout (original keeps more locals live across the switch) (55.9%)
void fn_1_2E68(void)
{
    TOURPLAYER *player;
    int timer;
    int state;
    int k;
    int k2;
    int i0;
    int i1;
    int i3;
    int run;
    float s;
    float ang;
    float spd;
    float ang3;
    float ang2;
    HuVecF out;
    HuVecF vec;
    HuVecF pos;
    HuVecF dist;
    int done;
    int mdlId;
    HU3DPARMANID parManId;
    ANIMDATA *anim;

    state = 0;
    run = 1;
    player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[lbl_1_bss_16818->sortNo[2] == 0]];
    while (run) {
        switch (state) {
            case 0:
                if (player->mot != 5) {
                    CharMotionShiftSet(player->charNo, player->motId[5], 0.0f, 5.0f, 0x40000001);
                    player->mot = 5;
                }
                for (i0 = 120; i0--;) {
                    HuPrcVSleep();
                }
                Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[3], 0x40000002);
                timer = 25;
                ang = 0.0f;
                state = 1000;
                break;
            case 1000:
                s = 1.0f - ((float)timer / 25.0f);
                s = sin(M_PI * s * 0.5);
                s = sin(M_PI * s * 0.5);
                AngleApproach(&ang, 45.0f, 3.0f);
                PSVECSubtract(&lbl_1_data_7C[3], &lbl_1_data_7C[2], &dist);
                PSVECScale(&dist, &dist, s);
                PSVECAdd(&lbl_1_data_7C[2], &dist, &out);
                Hu3DModelPosSetV(lbl_1_bss_16818->guideMdlId, &out);
                Hu3DModelRotSet(lbl_1_bss_16818->guideMdlId, 0.0f, ang, 0.0f);
                timer--;
                if (timer == 0) {
                    state = 1;
                }
                break;
            case 1:
                if (lbl_1_bss_16818->sortNo[2] != 0) {
                    HuAudFXPlayPan(0x4A8, 0x30);
                    omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 15, 4, 2);
                    mdlId = lbl_1_bss_16818->mdlId[2];
                    Hu3DMotionStartEndSet(mdlId, 0.0f, 28.0f);
                    Hu3DMotionTimeSet(mdlId, 0.0f);
                    Hu3DMotionShapeTimeSet(mdlId, 0.0f);
                } else {
                    HuAudFXPlayPan(0x4A8, 0x50);
                    omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 15, 4, 2);
                    mdlId = lbl_1_bss_16818->mdlId[2];
                    Hu3DMotionStartEndSet(mdlId, 29.0f, 58.0f);
                    Hu3DMotionTimeSet(mdlId, 29.0f);
                    Hu3DMotionShapeTimeSet(mdlId, 29.0f);
                }
                Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[2], 0x40000002);
                if (player->mot != 7) {
                    CharMotionShiftSet(player->charNo, player->motId[7], 0.0f, 5.0f, 0);
                    player->mot = 7;
                }
                for (i1 = 25; i1--;) {
                    HuPrcVSleep();
                }
                state = 2;
                break;
            case 2:
                if (player->mot != 4) {
                    CharMotionShiftSet(player->charNo, player->motId[4], 0.0f, 5.0f, 0x40000001);
                    player->mot = 4;
                }
                Hu3DMotionAttrSet(player->motId[4], 1);
                state = 3;
                break;
            case 3:
                for (i3 = 30; i3--;) {
                    HuPrcVSleep();
                }
                timer = 30;
                spd = 750.0f;
                state = 4;
                break;
            case 4:
                spd += 150.0f;
                player->pos.y -= spd / 100.0f;
                Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
                timer--;
                if (timer == 0) {
                    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_mgtour + 0x22, HU_MEMNUM_OVL, HEAP_MODEL));
                    lbl_1_data_130.colorStart[0].r = lbl_1_data_120[0];
                    lbl_1_data_130.colorStart[0].g = lbl_1_data_120[1];
                    lbl_1_data_130.colorStart[0].b = lbl_1_data_120[2];
                    lbl_1_data_130.colorStart[0].a = lbl_1_data_120[3];
                    lbl_1_data_130.colorStart[1].r = lbl_1_data_120[4];
                    lbl_1_data_130.colorStart[1].g = lbl_1_data_120[5];
                    lbl_1_data_130.colorStart[1].b = lbl_1_data_120[6];
                    lbl_1_data_130.colorStart[1].a = lbl_1_data_120[7];
                    lbl_1_data_130.colorEnd[0].r = lbl_1_data_120[8];
                    lbl_1_data_130.colorEnd[0].g = lbl_1_data_120[9];
                    lbl_1_data_130.colorEnd[0].b = lbl_1_data_120[10];
                    lbl_1_data_130.colorEnd[0].a = lbl_1_data_120[11];
                    lbl_1_data_130.colorEnd[1].r = lbl_1_data_120[12];
                    lbl_1_data_130.colorEnd[1].g = lbl_1_data_120[13];
                    lbl_1_data_130.colorEnd[1].b = lbl_1_data_120[14];
                    lbl_1_data_130.colorEnd[1].a = lbl_1_data_120[15];
                    ang2 = 0.0f;
                    for (k = 24; k--;) {
                        ang2 += 15.0f;
                        vec.x = cos(M_PI * ang2 / 180.0);
                        vec.y = 10.0f;
                        vec.z = sin(M_PI * ang2 / 180.0);
                        pos = player->pos;
                        pos.x += 30.0f * vec.x;
                        pos.z += 30.0f * vec.z;
                        pos.y = -150.0f;
                        PSVECNormalize(&vec, &vec);
                        parManId = Hu3DParManCreate(anim, 30, &lbl_1_data_130);
                        lbl_1_bss_16818->parMan[k] = parManId;
                        Hu3DParManAttrSet(parManId, 0x864);
                        Hu3DParManLayerSet(parManId, 4);
                        Hu3DParManPosSet(parManId, pos.x, pos.y, pos.z);
                        Hu3DParManVecSet(parManId, vec.x, vec.y, vec.z);
                    }
                    if (lbl_1_bss_16818->sortNo[2] != 0) {
                        HuAudFXPlayPan(0x4A9, 0x30);
                        omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 20, 4, 2);
                    } else {
                        HuAudFXPlayPan(0x4A9, 0x50);
                        omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 20, 4, 2);
                    }
                    timer = 10;
                    state = 5;
                }
                break;
            case 5:
                timer--;
                if (timer == 0) {
                    state = 6;
                }
                ang3 = 0.0f;
                for (k2 = 24; k2--;) {
                    ang3 += 15.0f;
                    vec.x = cos(M_PI * ang3 / 180.0);
                    vec.y = timer;
                    vec.z = sin(M_PI * ang3 / 180.0);
                    pos = player->pos;
                    pos.x += 30.0f * vec.x * (1.0f + ((10.0f / (float)timer) * 0.25f));
                    pos.z += 30.0f * vec.z * (1.0f + ((10.0f / (float)timer) * 0.25f));
                    pos.y = -150.0f;
                    PSVECNormalize(&vec, &vec);
                    parManId = lbl_1_bss_16818->parMan[k2];
                    Hu3DParManPosSet(parManId, pos.x, pos.y, pos.z);
                    Hu3DParManVecSet(parManId, vec.x, vec.y, vec.z);
                }
                break;
            case 6:
                run = 0;
                break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_16818->flag |= 0x800;
    HuPrcEnd();
}

void fn_1_3B98(void)
{
    lbl_1_bss_16818->flag &= ~0x800;
    HuPrcChildCreate(fn_1_2E68, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: minor float/stack layout (98.7%)
void fn_1_3BF0(void)
{
    HuVecF target;
    float ang = 0.0;

    while (lbl_1_bss_16818->flag & 0x4000) {
        float s = sin(M_PI * ang / 180.0);
        target = lbl_1_bss_16818->camTargetSave;
        target.y += 5.0f * s;
        Hu3DCameraPosSetV(0x10, &lbl_1_bss_16818->camPosSave, &lbl_1_bss_1681C->camUp, &target);
        ang += 2.3f;
        if (ang >= 360.0f) {
            ang -= 360.0f;
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_3D2C(void)
{
    lbl_1_bss_16818->camPosSave = lbl_1_bss_1681C->camPos;
    lbl_1_bss_16818->camTargetSave = lbl_1_bss_1681C->camTarget;
    lbl_1_bss_16818->flag |= 0x4000;
    HuPrcChildCreate(fn_1_3BF0, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: register/stack layout of the inlined angle approach (71.6%)
void fn_1_3DE4(void)
{
    HuVecF dir;
    HuVecF aimPos;
    TOURPLAYER *player;
    int i;
    int doneNum;
    float rotEnd;

    for (player = lbl_1_bss_16818->player, i = 0; i < 4; i++, player++) {
        switch (lbl_1_bss_16818->rotMode) {
            case 0:
                player->rotEnd = 0.0f;
                break;
            case 1:
                aimPos = lbl_1_bss_16818->guidePos;
                aimPos.z += 350.0f;
                PSVECSubtract(&aimPos, &player->pos, &aimPos);
                aimPos.y = 0.0f;
                PSVECNormalize(&aimPos, &dir);
                if (dir.z > 1.0f) {
                    dir.z = 1.0f;
                } else if (dir.z < -1.0f) {
                    dir.z = -1.0f;
                }
                rotEnd = acos(dir.z);
                if (dir.x < 0.0f) {
                    rotEnd = -rotEnd;
                }
                player->rotEnd = (180.0f * rotEnd) / M_PI;
                break;
        }
        if (!AngleApproach(&player->rot, player->rotEnd, 0.01f)) {
            if (player->mot != 1) {
                CharMotionShiftSet(player->charNo, player->motId[1], 0.0f, 5.0f, 0x40000001);
                player->mot = 1;
            }
        }
    }
    while (1) {
        doneNum = 0;
        for (player = lbl_1_bss_16818->player, i = 4; i--; player++) {
            if (AngleApproach(&player->rot, player->rotEnd, lbl_1_bss_16818->rotSpeed)) {
                if (player->mot != 0) {
                    CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, 0x40000001);
                    player->mot = 0;
                }
                doneNum++;
            }
            Hu3DModelRotSet(player->mdlId, 0.0f, player->rot, 0.0f);
        }
        if (doneNum == 4) {
            break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_16818->flag |= 0x1000;
    HuPrcEnd();
}

void fn_1_44E0(int mode, float speed)
{
    lbl_1_bss_16818->flag &= ~0x1000;
    lbl_1_bss_16818->rotMode = mode;
    lbl_1_bss_16818->rotSpeed = speed;
    HuPrcChildCreate(fn_1_3DE4, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: register/stack layout (50.6%)
void fn_1_456C(void)
{
    HuVecF pos;
    HU3DMODELID mdlId;
    HU3DPARMANID parManId;
    ANIMDATA *anim;
    HuVecF base;
    int ang;
    float s;

    mdlId = lbl_1_bss_16818->mdlId[4];
    ang = 0;
    base = lbl_1_data_28[lbl_1_bss_16818->sortNo[2] + 4];
    base.y += 25.0f + (40.0f + CharModelHeightGet(lbl_1_bss_16818->sortNo[3]));
    anim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_mgtour + 0x23, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_data_1F8.colorStart[0].r = lbl_1_data_1E8[0];
    lbl_1_data_1F8.colorStart[0].g = lbl_1_data_1E8[1];
    lbl_1_data_1F8.colorStart[0].b = lbl_1_data_1E8[2];
    lbl_1_data_1F8.colorStart[0].a = lbl_1_data_1E8[3];
    lbl_1_data_1F8.colorStart[1].r = lbl_1_data_1E8[4];
    lbl_1_data_1F8.colorStart[1].g = lbl_1_data_1E8[5];
    lbl_1_data_1F8.colorStart[1].b = lbl_1_data_1E8[6];
    lbl_1_data_1F8.colorStart[1].a = lbl_1_data_1E8[7];
    lbl_1_data_1F8.colorEnd[0].r = lbl_1_data_1E8[8];
    lbl_1_data_1F8.colorEnd[0].g = lbl_1_data_1E8[9];
    lbl_1_data_1F8.colorEnd[0].b = lbl_1_data_1E8[10];
    lbl_1_data_1F8.colorEnd[0].a = lbl_1_data_1E8[11];
    lbl_1_data_1F8.colorEnd[1].r = lbl_1_data_1E8[12];
    lbl_1_data_1F8.colorEnd[1].g = lbl_1_data_1E8[13];
    lbl_1_data_1F8.colorEnd[1].b = lbl_1_data_1E8[14];
    lbl_1_data_1F8.colorEnd[1].a = lbl_1_data_1E8[15];
    parManId = Hu3DParManCreate(anim, 100, &lbl_1_data_1F8);
    Hu3DParManAttrSet(parManId, 0x54);
    Hu3DParManLayerSet(parManId, 4);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    while (lbl_1_bss_16818->flag & 0x2000) {
        s = sin(M_PI * ang / 180.0);
        pos = base;
        pos.y += 25.0f * s;
        Hu3DModelPosSetV(mdlId, &pos);
        Hu3DParManPosSet(parManId, pos.x, pos.y, pos.z);
        ang = (ang + 1) % 360;
        HuPrcVSleep();
    }
    Hu3DParManAttrSet(parManId, 1);
    HuPrcEnd();
}

void fn_1_485C(void)
{
    lbl_1_bss_16818->flag |= 0x2000;
    HuPrcChildCreate(fn_1_456C, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

// NONMATCHING: register/stack layout and inlining (51.5%)
void fn_1_48B4(void)
{
    HuVecF lightPos = { 0.0f, 8000.0f, 0.0f };
    HuVecF lightPosUp = { 0.0f, 0.0f, 1.0f };
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    HuVecF lightDir = { 0.0f, -1.0f, 0.0f };
    HuVecF lightPos2 = { 0.0f, 50.0f, 4000.0f };
    HuVecF lightDir2 = { 0.0f, 0.0f, -1.0f };
    HuVec2f winSize;
    OMOVLHIS *his;
    TOURPLAYER *player;
    int i;
    int j;
    int light;
    int mdlId;
    s8 mgIdx;
    s8 k;
    int sortNo[4];
    int charNo[4];
    float fov;
    float near;
    float far;
    ANIMDATA *anim;
    HuVecF guidePos;
    char *movie;

    his = omOvlHisGet(0);
    lbl_1_bss_1681C = (TOURMODEWORK *)mgModeWork;
    lbl_1_bss_16818 = &lbl_1_bss_16820;
    lbl_1_bss_16818->objman = omInitObjMan(200, 1000);
    HuDataSelHeapReadNum(DATA_instpic, HU_MEMNUM_OVL, HEAP_MODEL);
    Hu3DCameraCreate(0x10);
    Hu3DCameraPerspectiveSet(0x10, 60.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 255, 255, 255);
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &lightPos, &lightDir);
    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -1.0f, 128, 128, 128);
    Hu3DGLightStaticSet(light, 1);
    Hu3DGLightPosSetV(light, &lightPos2, &lightDir2);
    lbl_1_bss_16818->mgNum = 0;
    for (i = 0; i < 15; i++) {
        mgIdx = 0;
        while ((u16)mgDataTbl[mgIdx].ovl != (u16)lbl_1_data_B8[i].ovl) {
            if ((u16)mgDataTbl[mgIdx].ovl == 0xFFFF) {
                OSReport(lbl_1_data_30C);
                abort();
            }
            mgIdx++;
        }
        lbl_1_data_B8[i].mgIdx = mgIdx;
        if (GWMgUnlockGet(mgIdx + 0x1F5)) {
            lbl_1_bss_16818->mg[lbl_1_bss_16818->mgNum] = lbl_1_data_B8[i];
            lbl_1_bss_16818->mgNum++;
        }
    }
    Hu3DParManInit();
    lbl_1_bss_16818->unk120 = -1;
    lbl_1_bss_16818->winId = 0;
    lbl_1_bss_16818->mesFlag = 0;
    lbl_1_bss_16818->flag = 0;
    lbl_1_bss_16818->sortNo[2] = -1;
    lbl_1_bss_16818->sortNo[3] = -1;
    lbl_1_bss_16818->sortNo[0] = -1;
    lbl_1_bss_16818->sortNo[1] = -1;
    lbl_1_bss_16818->streamNo = -1;
    lbl_1_bss_16818->unk228 = -1;
    lbl_1_bss_16818->seNo = -1;
    lbl_1_bss_16818->rotMode = 0;
    lbl_1_bss_16818->rotSpeed = 2.0f;
    HuWinInit(1);
    HuWinMesMaxSizeBetGet(&winSize, MESS_MGMODE_TO(0), MESS_MGMODE_TO(14));
    lbl_1_bss_16818->winId = HuWinExCreateFrame(-10000.0f, 360.0f, winSize.x, winSize.y, -1, 1);
    HuWinMesPalSet(lbl_1_bss_16818->winId, 7, 0, 0, 0);
    fn_1_13D4();
    fn_1_1C68();
    // NONMATCHING: original loads the work pointer once for both args; value is identical (player[] is at offset 0)
    fn_1_C434(lbl_1_bss_16818->mdlId, lbl_1_bss_16818->player);
    lbl_1_bss_16818->scrollAnim = HuSprAnimRead(HuDataSelHeapReadNum(DATA_mgtour + 0xF, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DLayerHookSet(0, fn_1_DE4);
    lbl_1_bss_16818->scrollU = 0.0f;
    lbl_1_bss_16818->scrollV = 0.0f;
    if (his->evtno == 0) {
        _SetFlag(0x30003);
        _SetFlag(0x30001);
        for (k = 4; k--;) {
            lbl_1_bss_1681C->unk12[k] = k;
        }
        fn_1_140(lbl_1_bss_1681C->unk12, 4);
    } else {
        Hu3DCameraPosSetV(0x10, &lbl_1_bss_1681C->camPos, &lbl_1_bss_1681C->camUp, &lbl_1_bss_1681C->camTarget);
        Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_1681C->camFov, 20.0f, 30000.0f, 1.2f);
    }
    player = lbl_1_bss_16818->player;
    for (i = 0; i < 4; i++, player++) {
        player->no = i;
        player->charNo = GwPlayerConf[player->no].charNo;
        player->padNo = GwPlayerConf[player->no].padNo;
        player->mdlId = CharModelMotListCreate(player->charNo, 2, lbl_1_data_0, player->motId);
        player->mot = -1;
        player->pos = lbl_1_data_28[lbl_1_bss_1681C->unk12[i]];
        player->rot = 0.0f;
        player->rotEnd = 0.0f;
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[2], 0);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[3], 0);
        CharMotionVoiceOnSet(player->charNo, lbl_1_data_0[4], 0);
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, 0x40000001);
            player->mot = 0;
        }
        Hu3DModelAttrSet(player->mdlId, 1);
        Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelLayerSet(player->mdlId, 4);
        Hu3DModelCameraSet(player->mdlId, 0x10);
        lbl_1_bss_16818->mdlId[i + 7] = player->mdlId;
    }
    guidePos = lbl_1_data_7C[0];
    mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16818->guideMdlId = mdlId;
    lbl_1_bss_16818->guidePos = guidePos;
    Hu3DMotionSet(mdlId, Hu3DJointMotion(mdlId, HuDataSelHeapReadNum(DATA_mgtour + 1, HU_MEMNUM_OVL, HEAP_MODEL)));
    Hu3DModelAttrSet(mdlId, 0x40000001);
    Hu3DModelLayerSet(mdlId, 5);
    Hu3DModelCameraSet(mdlId, 0x10);
    Hu3DModelPosSet(mdlId, guidePos.x, guidePos.y, guidePos.z);
    for (i = lbl_1_bss_16818->mgNum; i--;) {
        anim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[lbl_1_bss_16818->mg[i].mgIdx].instPic[0], HU_MEMNUM_OVL, HEAP_MODEL));
        HuSprAnimLock(anim);
        lbl_1_bss_16818->mgPic[i] = anim;
    }
    for (i = 18; i--;) {
        Hu3DCameraMotionOff(lbl_1_bss_16818->mdlId[i]);
    }
    lbl_1_bss_16818->seNo = HuAudFXPlay(0x39F);
}

void fn_1_5540(void)
{
    OMOVLHIS *his;

    if (lbl_1_bss_16818->streamNo >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_16818->streamNo, 1000);
        lbl_1_bss_16818->streamNo = -1;
    }
    HuDataDirClose(DATA_mgtour);
    HuDataDirClose(DATA_instpic);
    CharModelDataClose(-1);
    fn_1_C76C();
    HuTHPClose();
    GwSystem.mgInstF = 1;
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    HuWinExClose(lbl_1_bss_16818->winId);
    HuWinExKill(lbl_1_bss_16818->winId);
    if (lbl_1_bss_16818->seNo >= 0) {
        HuAudFXStop(lbl_1_bss_16818->seNo);
        lbl_1_bss_16818->seNo = -1;
    }
    WipeCreate(2, 6, 60);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    _ClearFlag(0x30003);
    _ClearFlag(0x30001);
    memset(lbl_1_bss_1681C, 0, 0x44);
}

// NONMATCHING: inlining and register layout (36.3%)
void fn_1_56C0(void)
{
    OMOVLHIS *his;
    TOURPLAYER *player;
    int i;
    int j;
    int k;
    int seNo;
    int sortNo[4];
    int charNo[4];
    float fov;
    float near;
    float far;

    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, his->stat);
    // original has a no-op `flag &= <all ones>` here (clrrwi r3,r3,0); MWCC folds it away, no effect on logic
    lbl_1_bss_16818->flag &= 0xFFFFFFFF;
    lbl_1_bss_16818->mesFlag = 0;
    lbl_1_bss_16818->flag |= 1;
    for (i = lbl_1_bss_16818->mgNum; i--;) {
        lbl_1_bss_1681C->list[i] = i;
    }
    lbl_1_bss_1681C->cur = lbl_1_bss_16818->mgNum;
    fn_1_1ED4();
    fn_1_1E1C();
    for (player = lbl_1_bss_16818->player, i = 0; i < 4; i++, player++) {
        player->pos = lbl_1_data_28[i];
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, 0x40000001);
            player->mot = 0;
        }
        Hu3DModelAttrReset(player->mdlId, 1);
        Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
        Hu3DModelLayerSet(player->mdlId, 4);
        Hu3DModelCameraSet(player->mdlId, 0x10);
    }
    lbl_1_bss_1681C->num = 0;
    for (k = 4; k--;) {
        sortNo[k] = lbl_1_bss_1681C->unk12[k];
        charNo[k] = lbl_1_bss_16818->player[k].charNo;
    }
    fn_1_C7BC(sortNo, charNo);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 10; j++) {
            GwMgDecaScore[i].mgScore[j] = 0;
        }
        GwMgDecaScore[i].charNo = lbl_1_bss_16818->player[i].charNo;
        GwMgDecaScore[i].finalScore = 0;
    }
    lbl_1_bss_16818->guidePos = lbl_1_data_7C[1];
    Hu3DModelAttrReset(lbl_1_bss_16818->guideMdlId, 1);
    Hu3DModelPosSetV(lbl_1_bss_16818->guideMdlId, &lbl_1_bss_16818->guidePos);
    Hu3DModelRotSet(lbl_1_bss_16818->guideMdlId, 0.0f, 30.0f, 0.0f);
    if (lbl_1_bss_16818->seNo <= 0) {
        lbl_1_bss_16818->seNo = HuAudFXPlay(0x39F);
    }
    lbl_1_bss_16818->streamNo = HuAudBGMPlay(0x23);
    fn_1_25E4();
    fn_1_448(5, 60);
    fn_1_40C(45);
    for (k = 4; k--;) {
        omVibrate(GwPlayerConf[k].padNo, 15, 4, 2);
    }
    HuAudFXPlayPan(0x4A3, 0x28);
    HuAudFXPlayPan(0x4A3, 0x58);
    while ((lbl_1_bss_16818->flag & 0x40) == 0) {
        HuPrcVSleep();
    }
    Hu3DCameraPosGet(0x10, &lbl_1_bss_1681C->camPos, &lbl_1_bss_1681C->camUp, &lbl_1_bss_1681C->camTarget);
    Hu3DCameraPerspectiveGet(0x10, &fov, &near, &far);
    lbl_1_bss_1681C->camFov = fov;
    fn_1_3D2C();
    fn_1_44E0(1, 2.0f);
    while ((lbl_1_bss_16818->flag & 0x1000) == 0) {
        HuPrcVSleep();
    }
    fn_1_DA4(fn_1_FBD0);
    while ((lbl_1_bss_16818->mesFlag & 1) == 0) {
        HuPrcVSleep();
    }
    fn_1_DA4(fn_1_FC34);
    while ((lbl_1_bss_16818->mesFlag & 2) == 0) {
        HuPrcVSleep();
    }
    fn_1_44E0(0, 2.0f);
    while ((lbl_1_bss_16818->flag & 0x1000) == 0) {
        HuPrcVSleep();
    }
    fn_1_40C(30);
    if (lbl_1_bss_16818->flag & 0x20) {
        lbl_1_bss_16818->flag &= ~0x20;
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
    fn_1_49C(6, 60);
    TourCamInit();
    seNo = HuAudFXPlay(0x4A4);
    fn_1_D61C(2);
    fn_1_448(5, 60);
    while (fn_1_D630() == 0) {
        HuPrcVSleep();
    }
    HuAudFXStop(seNo);
    fn_1_40C(30);
}

// NONMATCHING: inlining and register layout (26.7%)
void fn_1_6538(void)
{
    TOURPLAYER *player;
    int sortNo[4];
    int charNo[4];
    int winner;
    int coinNum;
    int count;
    int waitTime;
    int i;
    s8 k;
    s16 coin;
    int seNo;

    switch (lbl_1_bss_1681C->num) {
        case 0:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[0];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[1];
            break;
        case 1:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[2];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[3];
            break;
        case 2:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0] == 0];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[2 + (lbl_1_bss_1681C->order[1] == 0)];
            break;
        case 3:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0]];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[2 + lbl_1_bss_1681C->order[1]];
            break;
    }
    for (i = 0; i < 2; i++) {
        player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[i]];
        player->pos = lbl_1_data_28[i + 4];
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, 0x40000001);
            player->mot = 0;
        }
        Hu3DModelAttrReset(player->mdlId, 1);
        Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
    }
    lbl_1_bss_16818->guidePos = lbl_1_data_7C[2];
    Hu3DModelPosSetV(lbl_1_bss_16818->guideMdlId, &lbl_1_bss_16818->guidePos);
    Hu3DModelRotSet(lbl_1_bss_16818->guideMdlId, 0.0f, 0.0f, 0.0f);
    Hu3DCameraMotionOff(lbl_1_bss_16818->mdlId[0]);
    seNo = lbl_1_bss_16818->mdlId[0];
    Hu3DMotionStartEndSet(seNo, 180.0f, 359.0f);
    Hu3DMotionTimeSet(seNo, 180.0f);
    Hu3DMotionShapeTimeSet(seNo, 180.0f);
    Hu3DModelAttrReset(lbl_1_bss_16818->mdlId[0], 0x40000082);
    Hu3DModelAttrSet(lbl_1_bss_16818->mdlId[0], 0x40000041);
    fn_1_1E1C();
    for (k = 4; k--;) {
        sortNo[k] = lbl_1_bss_1681C->unk12[k];
        charNo[k] = lbl_1_bss_16818->player[k].charNo;
    }
    fn_1_C7BC(sortNo, charNo);
    fn_1_3D2C();
    count = 0;
    for (k = 2; k--;) {
        coinNum = GwPlayer[lbl_1_bss_16818->sortNo[k]].mgCoinBonus;
        OSReport(lbl_1_data_339, k, lbl_1_bss_16818->sortNo[k], coinNum);
        coin = GwPlayer[lbl_1_bss_16818->sortNo[k]].mgCoinBonus;
        if (coin >= 10) {
            winner = k;
            count++;
        }
    }
    if (count != 1) {
        lbl_1_bss_16818->streamNo = HuAudBGMPlay(0x23);
        fn_1_448(5, 60);
        lbl_1_bss_16818->flag |= 8;
        player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[0]];
        fn_1_674(player, 1);
        if (player->mot != 3) {
            CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 5.0f, 0);
            player->mot = 3;
        }
        player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[1]];
        fn_1_674(player, 1);
        if (player->mot != 3) {
            CharMotionShiftSet(player->charNo, player->motId[3], 0.0f, 5.0f, 0);
            player->mot = 3;
        }
        waitTime = 180;
        fn_1_DA4(fn_1_10110);
        if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
            lbl_1_bss_16818->mesWaitFlag = 0x200;
            HuPrcChildCreate(fn_1_A7C, 200, 0x3000, 0, HuPrcCurrentGet());
        }
        while ((lbl_1_bss_16818->mesFlag & 0x200) == 0) {
            HuPrcVSleep();
            waitTime--;
        }
        if (waitTime > 0) {
            fn_1_40C(waitTime);
        }
        if (lbl_1_bss_16818->flag & 0x20) {
            lbl_1_bss_16818->flag &= ~0x20;
            HuWinExClose(lbl_1_bss_16818->winId);
            HuWinHomeClear(lbl_1_bss_16818->winId);
        }
        fn_1_49C(6, 60);
        player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[0]];
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 0.0f, 0x40000001);
            player->mot = 0;
        }
        player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[1]];
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 0.0f, 0x40000001);
            player->mot = 0;
        }
        TourCamInit();
        fn_1_D61C(6);
        while (fn_1_D630() == 0) {
            HuPrcVSleep();
        }
        fn_1_448(5, 60);
        return;
    }
    lbl_1_bss_16818->sortNo[2] = winner;
    fn_1_448(5, 60);
}

// NONMATCHING: inlining and register layout (42.6%)
void fn_1_7450(void)
{
    OMOVLHIS *his;
    TOURPLAYER *player;
    int k;

    HuAudJinglePlay(0x86);
    fn_1_DA4(fn_1_10178);
    if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
        lbl_1_bss_16818->mesWaitFlag = 0x400;
        HuPrcChildCreate(fn_1_A7C, 200, 0x3000, 0, HuPrcCurrentGet());
    }
    while ((lbl_1_bss_16818->mesFlag & 0x400) == 0) {
        HuPrcVSleep();
    }
    player = &lbl_1_bss_16818->player[lbl_1_bss_16818->sortNo[lbl_1_bss_16818->sortNo[2]]];
    fn_1_674(player, 0);
    if (player->mot != 2) {
        CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 5.0f, 0);
        player->mot = 2;
    }
    fn_1_3B98();
    fn_1_40C(120);
    if (lbl_1_bss_16818->flag & 0x20) {
        lbl_1_bss_16818->flag &= ~0x20;
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
    while ((lbl_1_bss_16818->flag & 0x800) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_16818->streamNo = HuAudBGMPlay(0x23);
    for (k = 4; k--;) {
        player = &lbl_1_bss_16818->player[k];
        if (player->mot != 0) {
            CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 5.0f, 0x40000001);
            player->mot = 0;
        }
    }
    fn_1_49C(6, 60);
    TourCamInit();
    fn_1_448(5, 60);
    fn_1_D61C(10);
    while (fn_1_D630() == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_1681C->order[lbl_1_bss_1681C->num] = lbl_1_bss_16818->sortNo[2];
    lbl_1_bss_1681C->num++;
    if (lbl_1_bss_1681C->num == 4) {
        fn_1_D61C(8);
        while (fn_1_D630() == 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_1681C->flag |= 1;
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 2, his->stat);
    }
}

// NONMATCHING: inlining and register layout (36.9%)
void fn_1_7CB8(void)
{
    OMOVLHIS *his;
    s8 first;
    int mgNo;
    s8 mgIdx;

    if (lbl_1_bss_1681C->cur == lbl_1_bss_16818->mgNum) {
        first = ((s8 *)lbl_1_bss_1681C)[lbl_1_bss_16818->mgNum];
        lbl_1_bss_1681C->cur = 0;
        fn_1_140(lbl_1_bss_1681C->list, lbl_1_bss_16818->mgNum);
        if (lbl_1_bss_1681C->list[0] == first) {
            lbl_1_bss_1681C->list[0] = lbl_1_bss_1681C->list[lbl_1_bss_16818->mgNum / 2];
            lbl_1_bss_1681C->list[lbl_1_bss_16818->mgNum / 2] = first;
        }
    }
    mgNo = lbl_1_bss_16818->mg[lbl_1_bss_1681C->list[lbl_1_bss_1681C->cur]].mgNo;
    mgIdx = lbl_1_bss_16818->mg[lbl_1_bss_1681C->list[lbl_1_bss_1681C->cur]].mgIdx;
    switch (lbl_1_bss_1681C->num) {
        case 0:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[0];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[1];
            GwPlayerConf[lbl_1_bss_1681C->unk12[0]].grp = 0;
            GwPlayerConf[lbl_1_bss_1681C->unk12[1]].grp = 1;
            GwPlayerConf[lbl_1_bss_1681C->unk12[2]].grp = 2;
            GwPlayerConf[lbl_1_bss_1681C->unk12[3]].grp = 2;
            if ((lbl_1_bss_16818->flag & 8) == 0) {
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 15, 4, 2);
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 15, 4, 2);
                fn_1_DA4(fn_1_FC90);
                if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
                    fn_1_B98(4);
                }
                while ((lbl_1_bss_16818->mesFlag & 4) == 0) {
                    HuPrcVSleep();
                }
            }
            break;
        case 1:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[2];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[3];
            GwPlayerConf[lbl_1_bss_1681C->unk12[0]].grp = 2;
            GwPlayerConf[lbl_1_bss_1681C->unk12[1]].grp = 2;
            GwPlayerConf[lbl_1_bss_1681C->unk12[2]].grp = 0;
            GwPlayerConf[lbl_1_bss_1681C->unk12[3]].grp = 1;
            if ((lbl_1_bss_16818->flag & 8) == 0) {
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 15, 4, 2);
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 15, 4, 2);
                fn_1_DA4(fn_1_FD3C);
                if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
                    fn_1_B98(8);
                }
                while ((lbl_1_bss_16818->mesFlag & 8) == 0) {
                    HuPrcVSleep();
                }
            }
            break;
        case 2:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0] == 0];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[2 + (lbl_1_bss_1681C->order[1] == 0)];
            GwPlayerConf[lbl_1_bss_16818->sortNo[0]].grp = 0;
            GwPlayerConf[lbl_1_bss_16818->sortNo[1]].grp = 1;
            GwPlayerConf[lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0]]].grp = 2;
            GwPlayerConf[lbl_1_bss_1681C->unk12[2 + lbl_1_bss_1681C->order[1]]].grp = 2;
            if ((lbl_1_bss_16818->flag & 8) == 0) {
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 15, 4, 2);
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 15, 4, 2);
                fn_1_DA4(fn_1_FDE8);
                if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
                    fn_1_B98(0x10);
                }
                while ((lbl_1_bss_16818->mesFlag & 0x10) == 0) {
                    HuPrcVSleep();
                }
            }
            break;
        case 3:
            lbl_1_bss_16818->sortNo[0] = lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0]];
            lbl_1_bss_16818->sortNo[1] = lbl_1_bss_1681C->unk12[2 + lbl_1_bss_1681C->order[1]];
            GwPlayerConf[lbl_1_bss_16818->sortNo[0]].grp = 0;
            GwPlayerConf[lbl_1_bss_16818->sortNo[1]].grp = 1;
            GwPlayerConf[lbl_1_bss_1681C->unk12[lbl_1_bss_1681C->order[0] == 0]].grp = 2;
            GwPlayerConf[lbl_1_bss_1681C->unk12[2 + (lbl_1_bss_1681C->order[1] == 0)]].grp = 2;
            if ((lbl_1_bss_16818->flag & 8) == 0) {
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[0]].padNo, 15, 4, 2);
                omVibrate(GwPlayerConf[lbl_1_bss_16818->sortNo[1]].padNo, 15, 4, 2);
                fn_1_DA4(fn_1_FE94);
                if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
                    fn_1_B98(0x20);
                }
                while ((lbl_1_bss_16818->mesFlag & 0x20) == 0) {
                    HuPrcVSleep();
                }
            }
            break;
    }
    if ((lbl_1_bss_16818->flag & 8) == 0) {
        lbl_1_bss_1681C->cur--;
        fn_1_D61C(6);
        while (fn_1_D630() == 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_1681C->cur++;
        fn_1_40C(60);
    }
    fn_1_DA4(fn_1_FF40);
    if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
        fn_1_B98(0x40);
    }
    while ((lbl_1_bss_16818->mesFlag & 0x40) == 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_16818->flag & 0x20) {
        lbl_1_bss_16818->flag &= ~0x20;
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
    lbl_1_bss_16818->flag |= 0x80;
    lbl_1_bss_16818->flag &= ~0x100;
    fn_1_D418(0);
    fn_1_D61C(4);
    while (fn_1_D630() == 0) {
        HuPrcVSleep();
    }
    while ((lbl_1_bss_16818->flag & 0x100) == 0) {
        HuPrcVSleep();
    }
    fn_1_DA4(fn_1_FF9C);
    if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
        fn_1_B98(0x80);
    }
    while ((lbl_1_bss_16818->mesFlag & 0x80) == 0) {
        HuPrcVSleep();
    }
    fn_1_DA4(fn_1_10018);
    if (GwPlayerConf[lbl_1_bss_16818->sortNo[0]].type != 0 && GwPlayerConf[lbl_1_bss_16818->sortNo[1]].type != 0) {
        fn_1_B98(0x100);
    }
    while ((lbl_1_bss_16818->mesFlag & 0x100) == 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_16818->flag & 2) {
        if (lbl_1_bss_16818->flag & 0x20) {
            lbl_1_bss_16818->flag &= ~0x20;
            HuWinExClose(lbl_1_bss_16818->winId);
            HuWinHomeClear(lbl_1_bss_16818->winId);
        }
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 3, his->stat);
        return;
    }
    fn_1_5CC(mgIdx);
    if (lbl_1_bss_16818->streamNo >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_16818->streamNo, 1000);
        lbl_1_bss_16818->streamNo = -1;
    }
    if (lbl_1_bss_16818->seNo >= 0) {
        HuAudFXStop(lbl_1_bss_16818->seNo);
        lbl_1_bss_16818->seNo = -1;
    }
    fn_1_49C(6, 60);
    lbl_1_bss_1681C->cur++;
    HuTHPClose();
    HuPrcVSleep();
    while (lbl_1_bss_16818->loadDone == 0) {
        HuPrcVSleep();
    }
    while (HuTHPProcCheck() != 0) {
        HuPrcVSleep();
    }
    GwSystem.mgNo = mgNo - 0x1F5;
    GWMgUnlockSet(mgNo);
    GwSystem.mgNo = mgNo - 0x1F5;
    if (lbl_1_bss_16818->flag & 4) {
        GwSystem.mgInstF = 1;
    } else {
        GwSystem.mgInstF = 0;
    }
    fn_1_C76C();
    omOvlCallEx(DLL_instdll, 1, 0, 0);
    while (1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: inlining and register layout (43.7%)
void fn_1_9094(void)
{
    HuVecF camPos;
    HuVecF camTarget;
    HuVecF effPos;
    HuVecF confPos[2];
    OMOVLHIS *his;
    TOURPLAYER *player;
    int a[4];
    int b[4];
    int o0;
    int o1;
    int o2;
    int o3;
    int side;
    HU3DMODELID effMdl;
    s8 i;

    if (lbl_1_bss_1681C->num <= 0) {
        o0 = -1;
    } else {
        o0 = lbl_1_bss_1681C->order[0];
    }
    if (o0 == 0) {
        a[0] = 0;
        a[2] = 1;
    } else {
        a[0] = 1;
        a[2] = 0;
    }
    if (lbl_1_bss_1681C->num <= 1) {
        o1 = -1;
    } else {
        o1 = lbl_1_bss_1681C->order[1];
    }
    if (o1 == 0) {
        a[1] = 2;
        a[3] = 3;
    } else {
        a[1] = 3;
        a[3] = 2;
    }
    if (lbl_1_bss_1681C->num <= 2) {
        o2 = -1;
    } else {
        o2 = lbl_1_bss_1681C->order[2];
    }
    if (o2 == 0) {
        b[2] = a[2];
        b[3] = a[3];
    } else {
        b[2] = a[3];
        b[3] = a[2];
    }
    if (lbl_1_bss_1681C->num <= 3) {
        o3 = -1;
    } else {
        o3 = lbl_1_bss_1681C->order[3];
    }
    if (o3 == 0) {
        b[0] = a[0];
        b[1] = a[1];
    } else {
        b[0] = a[1];
        b[1] = a[0];
    }
    player = &lbl_1_bss_16818->player[lbl_1_bss_1681C->unk12[b[0]]];
    side = lbl_1_bss_16818->sortNo[2];
    lbl_1_bss_16818->sortNo[3] = player->charNo;
    if (lbl_1_bss_16818->streamNo >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_16818->streamNo, 1000);
        lbl_1_bss_16818->streamNo = -1;
    }
    fn_1_49C(6, 60);
    fn_1_2CE8();
    camPos = lbl_1_data_28[side + 4];
    camTarget = lbl_1_data_28[side + 4];
    camTarget.y += 25.0f + (lbl_1_data_180[player->charNo] + CharModelHeightGet(player->charNo));
    camPos.z += 800.0f;
    camPos.y = 300.0f + camTarget.y;
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    Hu3DCameraPosSetV(0x10, &camPos, &lbl_1_bss_1681C->camUp, &camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_1681C->camFov, 20.0f, 60000.0f, 1.2f);
    lbl_1_bss_16818->camPosSave = camPos;
    lbl_1_bss_16818->camTargetSave = camTarget;
    Hu3DModelAttrReset(player->mdlId, 1);
    Hu3DModelCameraSet(player->mdlId, 0x10);
    Hu3DModelLayerSet(player->mdlId, 4);
    Hu3DModelPosSet(player->mdlId, player->pos.x, player->pos.y, player->pos.z);
    lbl_1_bss_16818->guidePos = lbl_1_data_7C[4];
    Hu3DModelPosSetV(lbl_1_bss_16818->guideMdlId, &lbl_1_bss_16818->guidePos);
    if (side == 0) {
        Hu3DModelRotSet(lbl_1_bss_16818->guideMdlId, 0.0f, -30.0f, 0.0f);
    } else {
        Hu3DModelRotSet(lbl_1_bss_16818->guideMdlId, 0.0f, 30.0f, 0.0f);
    }
    effMdl = lbl_1_bss_16818->mdlId[4];
    effPos = lbl_1_data_28[side + 4];
    effPos.y += 200.0f;
    Hu3DModelCameraSet(effMdl, 0x10);
    Hu3DModelPosSetV(effMdl, &effPos);
    lbl_1_bss_16818->flag |= 0x2000;
    fn_1_DA4(fn_1_456C);
    fn_1_448(5, 60);
    confPos[0].x = lbl_1_data_28[side + 4].x - 400.0f;
    confPos[0].y = 430.0f + lbl_1_data_28[side + 4].y;
    confPos[0].z = 80.0f + lbl_1_data_28[side + 4].z;
    confPos[1].x = 400.0f + lbl_1_data_28[side + 4].x;
    confPos[1].y = 430.0f + lbl_1_data_28[side + 4].y;
    confPos[1].z = 80.0f + lbl_1_data_28[side + 4].z;
    fn_1_A6BC(confPos);
    HuAudFXPlayPan(lbl_1_data_248[player->charNo][2], 64);
    if (player->mot != 2) {
        CharMotionShiftSet(player->charNo, player->motId[2], 0.0f, 5.0f, 0);
        player->mot = 2;
    }
    GameMesCreate(4, 3, player->charNo, -1, -1, -1);
    HuAudSStreamPlay(0x81);
    fn_1_40C(225);
    fn_1_DA4(fn_1_10288);
    while ((lbl_1_bss_16818->mesFlag & 0x1000) == 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_16818->flag & 0x20) {
        lbl_1_bss_16818->flag &= ~0x20;
        HuWinExClose(lbl_1_bss_16818->winId);
        HuWinHomeClear(lbl_1_bss_16818->winId);
    }
    fn_1_49C(6, 60);
    fn_1_A910();
    lbl_1_bss_16818->flag &= ~0x2000;
    Hu3DCameraViewportSet(0x10, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(0x10, 0, 0, 640, 480);
    Hu3DCameraPosSetV(0x10, &lbl_1_bss_1681C->camPos, &lbl_1_bss_1681C->camUp, &lbl_1_bss_1681C->camTarget);
    Hu3DCameraPerspectiveSet(0x10, lbl_1_bss_1681C->camFov, 20.0f, 60000.0f, 1.2f);
    lbl_1_bss_16818->camPosSave = lbl_1_bss_1681C->camPos;
    lbl_1_bss_16818->camTargetSave = lbl_1_bss_1681C->camTarget;
    fn_1_CB8C(b);
    fn_1_D29C(1);
    fn_1_263C(0x10);
    Hu3DModelAttrSet(lbl_1_bss_16818->guideMdlId, 1);
    Hu3DModelCameraSet(lbl_1_bss_16818->mdlId[4], 4);
    player = &lbl_1_bss_16818->player[lbl_1_bss_1681C->unk12[b[0]]];
    player->mot = -1;
    if (player->mot != 2) {
        CharMotionSet(player->charNo, player->motId[2]);
        player->mot = 2;
    }
    Hu3DModelAttrReset(player->mdlId, 0x40000001);
    player = &lbl_1_bss_16818->player[lbl_1_bss_1681C->unk12[b[1]]];
    player->mot = -1;
    if (player->mot != 0) {
        CharMotionShiftSet(player->charNo, player->motId[0], 0.0f, 0.0f, 0x40000001);
        player->mot = 0;
    }
    player = &lbl_1_bss_16818->player[lbl_1_bss_1681C->unk12[b[2]]];
    player->mot = -1;
    if (player->mot != 3) {
        CharMotionSet(player->charNo, player->motId[3]);
        player->mot = 3;
    }
    Hu3DModelAttrReset(player->mdlId, 0x40000001);
    player = &lbl_1_bss_16818->player[lbl_1_bss_1681C->unk12[b[3]]];
    player->mot = -1;
    if (player->mot != 3) {
        CharMotionSet(player->charNo, player->motId[3]);
        player->mot = 3;
    }
    Hu3DModelAttrReset(player->mdlId, 0x40000001);
    HuPrcVSleep();
    HuPrcVSleep();
    HuPrcVSleep();
    HuPrcVSleep();
    HuPrcVSleep();
    HuPrcVSleep();
    fn_1_D820(0, lbl_1_bss_16818->player);
    lbl_1_bss_16818->streamNo = HuAudBGMPlay(0x48);
    fn_1_448(5, 60);
    fn_1_DA4(fn_1_102E4);
    while ((lbl_1_bss_16818->mesFlag & 0x2000) == 0) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_16818->flag & 0x10) {
        if (lbl_1_bss_16818->streamNo >= 0) {
            HuAudSStreamFadeOut(lbl_1_bss_16818->streamNo, 1000);
            lbl_1_bss_16818->streamNo = -1;
        }
        if (lbl_1_bss_16818->seNo >= 0) {
            HuAudFXStop(lbl_1_bss_16818->seNo);
            lbl_1_bss_16818->seNo = -1;
        }
        fn_1_49C(6, 60);
        TourModeReset();
        return;
    }
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 3, his->stat);
}

void fn_1_A5D8(void)
{
}

void fn_1_A5DC(void)
{
    int timer = 120;

    while (lbl_1_bss_16760.active != 0) {
        timer--;
        if (timer == 0) {
            lbl_1_bss_16760.spawning = 0;
        }
        fn_1_B318();
        HuPrcVSleep();
    }
    HuPrcEnd();
}

// NONMATCHING: register layout of the float local (93.3%)
float fn_1_A644(void)
{
    int r = (int)frandmod(201) - 100;
    float f = (float)r / 100.0f;
    return f;
}

void fn_1_A6BC(HuVecF *pos)
{
    memset(&lbl_1_bss_16760, 0, sizeof(lbl_1_bss_16760));
    lbl_1_bss_16760.active = 1;
    lbl_1_bss_16760.side = 0;
    lbl_1_bss_16760.spawning = 1;
    lbl_1_bss_16760.scale = 1.0f;
    lbl_1_bss_16760.mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 0xA, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16760.mdlId[1] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 0xB, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16760.mdlId[2] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 0xC, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_16760.mdlId[3] = Hu3DModelCreate(HuDataSelHeapReadNum(DATA_mgtour + 0xD, HU_MEMNUM_OVL, HEAP_MODEL));
    sprintf(lbl_1_bss_16760.objName[0], lbl_1_data_3BC, lbl_1_data_3BF);
    sprintf(lbl_1_bss_16760.objName[1], lbl_1_data_3BC, lbl_1_data_3CB);
    sprintf(lbl_1_bss_16760.objName[2], lbl_1_data_3BC, lbl_1_data_3D7);
    sprintf(lbl_1_bss_16760.objName[3], lbl_1_data_3BC, lbl_1_data_3E3);
    lbl_1_bss_16760.spawnPos[0] = pos[0];
    lbl_1_bss_16760.spawnPos[1] = pos[1];
    lbl_1_bss_16760.timer = 10;
    lbl_1_bss_16760.spawnMax = 1;
    lbl_1_bss_16760.hookId = Hu3DHookFuncCreate(fn_1_B678);
    Hu3DModelCameraSet(lbl_1_bss_16760.hookId, 0x10);
    Hu3DModelLayerSet(lbl_1_bss_16760.hookId, 6);
    HuPrcChildCreate(fn_1_A5DC, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_A910(void)
{
    lbl_1_bss_16760.active = 0;
    Hu3DModelKill(lbl_1_bss_16760.hookId);
}

// NONMATCHING: register/stack layout (42.6%)
void fn_1_A94C(void)
{
    TOURCONFETTIPIECE *piece;
    float ang;
    float t;
    float r;
    s16 i;
    s16 idx;
    s16 cnt;

    for (i = 0; i < 1000; i++) {
        if (lbl_1_bss_0[i].active == 0) {
            lbl_1_bss_0[i].active = 1;
            lbl_1_bss_0[i].life = frandmod(30) + 136;
            lbl_1_bss_16760.scale += 0.001f;
            lbl_1_bss_0[i].scale = lbl_1_bss_16760.scale;
            lbl_1_bss_0[i].moving = 1;
            ang = 360.0f * fn_1_A644();
            lbl_1_bss_0[i].pos.x = lbl_1_bss_16760.spawnPos[lbl_1_bss_16760.side].x + (25.0 * sin(M_PI * ang / 180.0));
            lbl_1_bss_0[i].pos.y = lbl_1_bss_16760.spawnPos[lbl_1_bss_16760.side].y;
            lbl_1_bss_0[i].pos.z = lbl_1_bss_16760.spawnPos[lbl_1_bss_16760.side].z + (25.0 * cos(M_PI * ang / 180.0));
            lbl_1_bss_0[i].rot.x = 0.0f;
            lbl_1_bss_0[i].rot.y = 0.0f;
            lbl_1_bss_0[i].rot.z = 0.0f;
            if (lbl_1_bss_16760.side != 0) {
                lbl_1_bss_0[i].vel.x = 3.0f * (fn_1_A644() - 4.0f);
            } else {
                t = fn_1_A644();
                lbl_1_bss_0[i].vel.x = 3.0f * (4.0f + t);
            }
            r = fn_1_A644();
            lbl_1_bss_0[i].vel.y = -1.0f * (6.5f * r);
            if (lbl_1_bss_0[i].vel.y > 0.0f) {
                piece = &lbl_1_bss_0[i];
                piece->vel.y *= -1.0f;
            }
            if (lbl_1_bss_0[i].vel.y > -2.6000001f) {
                lbl_1_bss_0[i].vel.y = -2.6000001f;
            }
            r = fn_1_A644();
            lbl_1_bss_0[i].vel.z = 0.4f * r;
            r = fn_1_A644();
            lbl_1_bss_0[i].rotSpd.x = 14.0f * r;
            r = fn_1_A644();
            lbl_1_bss_0[i].rotSpd.y = 14.0f * r;
            r = fn_1_A644();
            lbl_1_bss_0[i].rotSpd.z = 14.0f * r;
            idx = frandmod(4);
            lbl_1_bss_0[i].type = idx;
            lbl_1_bss_0[i].col1.x = lbl_1_data_35C[idx].x;
            lbl_1_bss_0[i].col1.y = lbl_1_data_35C[idx].y;
            lbl_1_bss_0[i].col1.z = lbl_1_data_35C[idx].z;
            idx = frandmod(4);
            lbl_1_bss_0[i].col2.x = lbl_1_data_38C[idx].x;
            lbl_1_bss_0[i].col2.y = lbl_1_data_38C[idx].y;
            lbl_1_bss_0[i].col2.z = lbl_1_data_38C[idx].z;
            lbl_1_bss_0[i].tpLvl = 1.0f;
            lbl_1_bss_16760.aliveNum++;
            lbl_1_bss_16760.side = (lbl_1_bss_16760.side == 0);
            cnt = lbl_1_bss_16760.spawnCnt;
            lbl_1_bss_16760.spawnCnt = cnt + 1;
            if (cnt >= lbl_1_bss_16760.spawnMax) {
                break;
            }
        }
    }
}

// NONMATCHING: minor register layout (95.0%)
void fn_1_B318(void)
{
    float x;
    float z;
    s16 i;
    s16 timer;

    if (lbl_1_bss_16760.active != 0) {
        for (i = 0; i < 1000; i++) {
            if (lbl_1_bss_0[i].active != 0) {
                if (lbl_1_bss_0[i].moving != 0) {
                    lbl_1_bss_0[i].pos.x += lbl_1_bss_0[i].vel.x;
                    lbl_1_bss_0[i].pos.y += lbl_1_bss_0[i].vel.y;
                    lbl_1_bss_0[i].pos.z += lbl_1_bss_0[i].vel.z;
                    lbl_1_bss_0[i].rot.x += lbl_1_bss_0[i].rotSpd.x;
                    lbl_1_bss_0[i].rot.y += lbl_1_bss_0[i].rotSpd.y;
                    lbl_1_bss_0[i].rot.z += lbl_1_bss_0[i].rotSpd.z;
                    if (fabsf(lbl_1_bss_0[i].vel.x) > 0.001) {
                        lbl_1_bss_0[i].vel.x -= lbl_1_bss_0[i].vel.x / 40.0f;
                    }
                }
                x = lbl_1_bss_0[i].pos.x;
                z = lbl_1_bss_0[i].pos.z;
            }
        }
        if (lbl_1_bss_16760.spawning != 0) {
            timer = lbl_1_bss_16760.timer;
            lbl_1_bss_16760.timer = timer - 1;
            if (timer <= 0 && lbl_1_bss_16760.aliveNum < 1000) {
                lbl_1_bss_16760.timer = frandmod(2) + 1;
                lbl_1_bss_16760.spawnMax = 1;
                lbl_1_bss_16760.spawnCnt = 0;
                fn_1_A94C();
            }
        }
    }
}

// NONMATCHING: minor register/stack layout (89.1%)
void fn_1_B678(HU3DMODEL *modelP, Mtx *mtx)
{
    Mtx rot;
    Mtx m;
    s16 i;

    if (lbl_1_bss_16760.active != 0) {
        Hu3DModelObjDrawInit();
        for (i = 0; i < 1000; i++) {
            if (lbl_1_bss_0[i].active != 0) {
                PSMTXRotRad(rot, 'z', 0.017453292f * lbl_1_bss_0[i].rot.z);
                PSMTXRotRad(m, 'x', 0.017453292f * lbl_1_bss_0[i].rot.x);
                PSMTXConcat(rot, m, m);
                PSMTXRotRad(rot, 'y', 0.017453292f * lbl_1_bss_0[i].rot.y);
                PSMTXConcat(rot, m, m);
                PSMTXTrans(rot, lbl_1_bss_0[i].pos.x, lbl_1_bss_0[i].pos.y, lbl_1_bss_0[i].pos.z);
                PSMTXConcat(rot, m, m);
                PSMTXConcat(*mtx, m, m);
                Hu3DModelTPLvlSet(lbl_1_bss_16760.mdlId[lbl_1_bss_0[i].type], lbl_1_bss_0[i].tpLvl);
                Hu3DModelObjDraw(lbl_1_bss_16760.mdlId[lbl_1_bss_0[i].type], lbl_1_bss_16760.objName[lbl_1_bss_0[i].type], m);
            }
        }
    }
}

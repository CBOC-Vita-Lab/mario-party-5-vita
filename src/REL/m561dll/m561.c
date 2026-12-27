#include "REL/m561dll.h"

#include "math.h"

typedef struct M561Node_s {
    u16 id;
    s16 val;
    struct M561Node_s *prev;
    struct M561Node_s *next;
} M561Node;

typedef struct M561ModelSlot_s {
    u32 id;
    s16 mdl;
} M561ModelSlot;

// symbol size is 0x104: 4 unreferenced bytes at the end
typedef struct M561ModelCache_s {
    M561ModelSlot slot[0x20];
    s32 pad;
} M561ModelCache;

// symbol size is 0x10: 4 unreferenced bytes at the end
typedef struct M561NodeHead_s {
    u16 id;
    s16 val;
    struct M561Node_s *prev;
    struct M561Node_s *next;
    s32 pad;
} M561NodeHead;

// One particle (size 0x40)
typedef struct M561Par_s {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ HuVecF origin;
    /* 0x10 */ float dist;
    /* 0x14 */ float angle;
    /* 0x18 */ float angleOfs;
    /* 0x1C */ float speed;
    /* 0x20 */ float maxDist;
    /* 0x24 */ float targetY;
    /* 0x28 */ float zRot;
    /* 0x2C */ float scale;
    /* 0x30 */ HuVecF pos;
    /* 0x3C */ s16 frame;
    /* 0x3E */ s16 idx;
} M561Par;

typedef struct M561ParHook_s M561ParHook;
typedef void (*M561ParFunc)(HU3DMODEL *model, M561ParHook *par, Mtx mtx);

// Custom billboard particle system hook data (size 0x6C)
struct M561ParHook_s {
    /* 0x00 */ M561ParFunc func;
    /* 0x04 */ ANIMDATA *anim;
    /* 0x08 */ HuVecF *posRef;
    /* 0x0C */ float *rotRef;
    /* 0x10 */ M561Par *par;
    /* 0x14 */ HuVecF *vtx;
    /* 0x18 */ float *uv;
    /* 0x1C */ float *uvTbl;
    /* 0x20 */ GXColor *color;
    /* 0x24 */ void *dl;
    /* 0x28 */ HuVecF corner[4];
    /* 0x58 */ u32 dlSize;
    /* 0x5C */ float uStep;
    /* 0x60 */ float vStep;
    /* 0x64 */ s16 maxCnt;
    /* 0x66 */ s16 liveCnt;
    /* 0x68 */ s16 frameCnt;
    /* 0x6A */ u8 blend;
    /* 0x6B */ u8 kill;
};

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

// Path key: reach pos at frame, with rotVel added to rot.y per frame
typedef struct M561Path_s {
    /* 0x00 */ s32 frame;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ float rotVel;
} M561Path;

void ObjectSetup(void);
static void fn_1_58C(OMOBJ *obj);
static void fn_1_8C8(OMOBJ *obj);
static void fn_1_1C8C(void);
static void fn_1_1D10(void);
static s32 fn_1_1DB4(M561Player *player);
static void fn_1_1E28(s16 mode, s16 frameNo);
static void fn_1_23BC(s16 mode, s16 frameNo);
static void fn_1_2514(s16 mode, s16 frameNo);
static void fn_1_2860(s16 mode, s16 frameNo);
static void fn_1_289C(s16 mode, s16 frameNo);
static void fn_1_298C(s16 mode, s16 frameNo);
static void fn_1_2B50(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static void fn_1_2BDC(OMOBJ *obj, s32 motNo);
static void fn_1_2C4C(OMOBJ *obj);
static void fn_1_2F2C(OMOBJ *obj);
static void fn_1_3210(OMOBJ *obj);
static void fn_1_3214(void);
static void fn_1_35D4(OMOBJ *obj);
static void fn_1_38EC(OMOBJ *obj);
static void fn_1_5394(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static s32 fn_1_5428(void);
static float fn_1_54BC(s32 from, s32 to, s32 frames);
static void fn_1_55E0(s32 lane);
static void fn_1_5684(void);
static float fn_1_5918(float x1, float z1, float x2, float z2);
static s32 fn_1_5A88(void);
static s32 fn_1_5B20(void);
static s32 fn_1_5BB8(M561Player *player);
static float fn_1_5C48(float from, float to, s32 frames);
static void fn_1_5D58(s32 *arg);
static void fn_1_5D6C(OMOBJ *obj);
static void fn_1_5D9C(void);
static void fn_1_5DCC(u16 time, u16 mode, float amp, float decay, float speed);
static void fn_1_5E28(void);
static s16 fn_1_6078(HuVecF *pos);
static s16 fn_1_60F4(HuVecF *pos);
static s16 fn_1_6170(void);
static void fn_1_61DC(s16 modelId, s16 motId, int lagF);
static void fn_1_71B8(HU3DMODEL *model, M561ParHook *par, Mtx mtx);
static s16 fn_1_7EF8(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH);
static void fn_1_76E4(HU3DMODEL *model, Mtx *mtx);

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

static HuVecF lbl_1_data_0 = { 0.0f, 10000.0f, 10000.0f };
static HuVecF lbl_1_data_C = { 0.0f, 0.0f, 0.0f };
static GXColor lbl_1_data_18 = { 0xFF, 0xFF, 0xFF, 0xFF };
static s32 lbl_1_data_1C = -1;
static s32 lbl_1_data_20 = -1;
static u32 lbl_1_data_24[9] = {
    0x8C0000, 0x8C0019, 0x8C0086, 0x8C0031, 0x8C0002, 0x8C002C, 0x8C0003, 0x8C0004, 0x8C0015,
};
static s32 lbl_1_data_48[9] = {
    0x740001, 0x740002, 0x740003, 0x740004, 0x740005, 0x740006, 0x740007, 0x740008, 0x740009,
};
static M561Path lbl_1_data_6C[4][7] = {
    {
        { 70, { -80.0f, 0.0f, -2420.0f }, 0.0f },
        { 230, { -60.0f, 0.0f, -1345.0f }, 1.0f },
        { 270, { -58.0f, 0.0f, -1077.0f }, 3.8f },
        { 285, { -68.0f, 0.0f, -978.0f }, -14.8f },
        { 300, { -150.0f, 0.0f, -920.0f }, -50.0f },
        { 315, { -239.0f, 0.0f, -875.0f }, -32.2f },
        { 330, { -300.0f, 0.0f, -800.0f }, 0.0f },
    },
    {
        { 70, { -80.0f, 0.0f, -2630.0f }, 0.0f },
        { 230, { -56.0f, 0.0f, -1622.0f }, 4.3f },
        { 280, { -12.0f, 0.0f, -1310.0f }, 10.7f },
        { 310, { 12.0f, 0.0f, -1123.0f }, 0.0f },
        { 325, { 0.0f, 0.0f, -1030.0f }, -7.4f },
        { 345, { -52.0f, 0.0f, -915.0f }, -1.2f },
        { 365, { -100.0f, 0.0f, -830.0f }, 0.0f },
    },
    {
        { 70, { 80.0f, 0.0f, -2530.0f }, 0.0f },
        { 210, { 73.0f, 0.0f, -1626.0f }, -5.0f },
        { 260, { 46.0f, 0.0f, -1304.0f }, -6.5f },
        { 295, { 26.0f, 0.0f, -1079.0f }, 0.0f },
        { 310, { 44.0f, 0.0f, -985.0f }, 13.2f },
        { 325, { 77.0f, 0.0f, -993.0f }, 10.5f },
        { 340, { 100.0f, 0.0f, -830.0f }, 0.0f },
    },
    {
        { 70, { 80.0f, 0.0f, -2330.0f }, 0.0f },
        { 240, { 47.0f, 0.0f, -1212.0f }, -5.0f },
        { 260, { 58.0f, 0.0f, -1081.0f }, -2.4f },
        { 275, { 88.0f, 0.0f, -989.0f }, 31.0f },
        { 290, { 161.0f, 0.0f, -924.0f }, 56.5f },
        { 305, { 248.0f, 0.0f, -878.0f }, 36.5f },
        { 320, { 300.0f, 0.0f, -800.0f }, 0.0f },
    },
};
static M561Path lbl_1_data_29C[2] = {
    { 0x50, { 0.0f, 0.0f, -3000.0f }, 0.0f },
    { 0x172, { 0.0f, 0.0f, -1800.0f }, 0.0f },
};
#ifdef TARGET_PC
/* Both tables are asked for one place more.  The original found the next data there: the next player's first key, for the last player the boss's
 * first one, and for the boss the numbers that follow; the same here, whatever the linker puts behind them. */
static const M561Path m561PathEnd = { (s32)0xC2340000, { 0.0f, 45.0f, 0.0f }, 241.9f };
#define PL_PATH(no, idx) (*(((no) * 7 + (idx) < 28) ? &lbl_1_data_6C[0][0] + ((no) * 7 + (idx)) : &lbl_1_data_29C[((no) * 7 + (idx)) & 1]))
#define BOSS_PATH(idx) (*(((idx) < 2) ? (const M561Path *)&lbl_1_data_29C[idx] : &m561PathEnd))
#else
#define PL_PATH(no, idx) lbl_1_data_6C[no][idx]
#define BOSS_PATH(idx) lbl_1_data_29C[idx]
#endif
static float lbl_1_data_2C4[3] = { -45.0f, 0.0f, 45.0f };
static OMCAMERAVIEW lbl_1_data_2D0 = { { 0.0f, 241.9f, -130.0f }, { -14.8f, 0.0f, 0.0f }, 2481.0f };
static HuVecF lbl_1_data_2EC[8] = {
    { -80.0f, 0.0f, -2420.0f },
    { -80.0f, 0.0f, -2630.0f },
    { 80.0f, 0.0f, -2530.0f },
    { 80.0f, 0.0f, -2330.0f },
    { -300.0f, 0.0f, -800.0f },
    { -100.0f, 0.0f, -800.0f },
    { 100.0f, 0.0f, -800.0f },
    { 300.0f, 0.0f, -800.0f },
};
static HuVecF lbl_1_data_34C = { 0.0f, 0.0f, -3000.0f };
static HuVecF lbl_1_data_358 = { 0.0f, 0.0f, -1440.0f };
static HuVecF lbl_1_data_364 = { 1.0f, 10000.0f, 0.0f };
static HuVecF lbl_1_data_370 = { 0.0f, 1.0f, 0.0f };
static HuVecF lbl_1_data_37C = { 0.0f, 0.0f, 0.0f };
static HuVecF lbl_1_data_388[3] = { { -450.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 450.0f, 0.0f, 0.0f } };
static HuVecF lbl_1_data_3AC[4][4] = {
    { { 0.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -75.0f, 0.0f, 300.0f }, { 75.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -175.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 300.0f }, { 175.0f, 0.0f, 300.0f }, { 0.0f, 0.0f, 0.0f } },
    { { -250.0f, 0.0f, 300.0f }, { -75.0f, 0.0f, 300.0f }, { 75.0f, 0.0f, 300.0f }, { 250.0f, 0.0f, 300.0f } },
};
static s32 lbl_1_data_46C[3] = { 0x200, 0x100, 0x400 };
static MGSEQ_PARAM lbl_1_data_478 = {
    0,
    0,
    fn_1_1E28,
    fn_1_23BC,
    NULL,
    fn_1_2514,
    fn_1_2860,
    fn_1_289C,
    fn_1_298C,
    NULL,
    NULL,
};

static s32 lbl_1_bss_0;
static s32 lbl_1_bss_4[3];
static s32 lbl_1_bss_10[3];
static ANIMDATA *lbl_1_bss_1C;
static u16 lbl_1_bss_20;
static float lbl_1_bss_24;
static float lbl_1_bss_28;
static float lbl_1_bss_2C;
static float lbl_1_bss_30;
static float lbl_1_bss_34;
static float lbl_1_bss_38;
static s32 lbl_1_bss_3C;
static HuVecF lbl_1_bss_40;
static HuVecF lbl_1_bss_4C;
static HuVecF lbl_1_bss_58;
static HuVecF lbl_1_bss_64;
static HuVecF lbl_1_bss_70;
static HuVecF lbl_1_bss_7C;
static s32 lbl_1_bss_88;
static float lbl_1_bss_8C;
static s16 lbl_1_bss_90;
static s16 lbl_1_bss_92;
static s32 lbl_1_bss_94;
static MGTIMER *lbl_1_bss_98;
static s32 lbl_1_bss_9C[2]; // unreferenced (symbol size of lbl_1_bss_98 is 0xC)
static s16 lbl_1_bss_A4;
static HU3DMODELID lbl_1_bss_A6[15];
static OMOBJ **lbl_1_bss_C4;
static OMOBJ **lbl_1_bss_C8;
static M561ModelCache lbl_1_bss_CC;
static s32 lbl_1_bss_1D0;
static s32 lbl_1_bss_1D4[3];
static HuVecF lbl_1_bss_1E0[4];
static HuVecF lbl_1_bss_210[4];
static HuVecF lbl_1_bss_240[4];
static HuVecF lbl_1_bss_270[4];
static HuVecF lbl_1_bss_2A0;
static HuVecF lbl_1_bss_2AC;
static HuVecF lbl_1_bss_2B8;
static HuVecF lbl_1_bss_2C4;
static OMOBJMAN *lbl_1_bss_2D0;
static M561Node lbl_1_bss_2D4;

void fn_1_6F3C(s16 mdl, char *name, HuVecF *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdl, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

M561Par *fn_1_8550(s16 mdl, HuVecF *pos, GXColor *color, float speed, float zRot)
{
    HU3DMODEL *model;
    M561ParHook *par;
    M561Par *p;
    s16 i;

    model = &Hu3DData[mdl];
    par = model->hookData;
    if (par->kill != 0) {
        return NULL;
    }
    for (i = 0, p = par->par; i < par->maxCnt; i++, p++) {
        if (p->idx < 0) {
            break;
        }
    }
    if (i == par->maxCnt) {
        return NULL;
    }
    par->color[i] = *color;
    p->pos = *pos;
    p->scale = speed;
    p->zRot = zRot;
    p->frame = 0;
    p->unk0 = 0;
    p->idx = i;
    return p;
}

void fn_1_8658(s16 mdl, M561ParFunc func)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M561ParHook *par = model->hookData;

    par->func = func;
}

void fn_1_8690(s16 mdl, u8 blend)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    ((M561ParHook *)model->hookData)->blend = blend;
}

void fn_1_86C0(s16 mdl)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M561ParHook *par = model->hookData;

    par->kill = 1;
}

s32 fn_1_86FC(s16 mdl)
{
    HU3DMODEL *model;
    M561ParHook *par;

    model = &Hu3DData[mdl];
    par = model->hookData;
    if (par->kill != 0 && par->liveCnt == 0) {
        HuMemDirectFree(par->par);
        HuMemDirectFree(par->vtx);
        HuMemDirectFree(par->color);
        HuMemDirectFree(par->uv);
        HuMemDirectFree(par->uvTbl);
        HuMemDirectFree(par->dl);
        HuSprAnimKill(par->anim);
        HuMemDirectFree(model->hookData);
        Hu3DModelKill(mdl);
        return 1;
    }
    return 0;
}

void fn_1_87B8(s16 mdl, s16 count, HuVecF *pos, float angle, float maxDist, float targetY)
{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    M561Par *p;
    s16 i;

    for (i = 0; i < count; i++) {
        p = fn_1_8550(mdl, pos, &color, 0.0f, 0.0f);
        if (p == 0) {
            return;
        }
        p->origin = *pos;
        p->dist = 0.0f;
        p->angle = angle;
        p->speed = 10.0f;
        p->maxDist = maxDist;
        p->targetY = targetY;
        p->angleOfs = (20.0f * frandf()) - 10.0f;
        p->speed *= 0.8f + (0.4f * frandf());
        p->maxDist *= 0.9f + (0.3f * frandf());
    }
}

s16 fn_1_8A18(s32 posRef, s32 rotRef, s16 maxCnt)
{
    s16 mdl;

    mdl = fn_1_7EF8(lbl_1_bss_1C, posRef, rotRef, maxCnt, 40.0f, 0x40, 0x40);
    fn_1_8658(mdl, fn_1_71B8);
    fn_1_8690(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    return mdl;
}

void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;

    OSReport("******* M561 ObjectSetup *********\n");
    lbl_1_bss_2D0 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_2D0);
    lbl_1_bss_92 = Hu3DMotionCreate(HuDataSelHeapReadNum(0x740018, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_90 = Hu3DModelCameraCreate(lbl_1_bss_92, 1);
    HuPrcVSleep();
    lbl_1_bss_8C = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_92);
    Hu3DCameraPosGet(1, &lbl_1_bss_7C, &lbl_1_bss_70, &lbl_1_bss_64);
    HuPrcVSleep();
    Hu3DModelKill(lbl_1_bss_90);
    HuPrcVSleep();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPosSetV(1, &lbl_1_bss_7C, &lbl_1_bss_70, &lbl_1_bss_64);
    lbl_1_bss_3C = 0;
    lbl_1_bss_38 = 0.0f;
    lbl_1_bss_A4 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_A4, &lbl_1_data_0, &lbl_1_data_C);
    Hu3DGLightStaticSet(lbl_1_bss_A4, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_A4);
    Hu3DGLightColorSet(lbl_1_bss_A4, lbl_1_data_18.r, lbl_1_data_18.g, lbl_1_data_18.b, lbl_1_data_18.a);
    Hu3DShadowCreate(30.0f, 10.0f, 10000.0f);
    Hu3DShadowPosSet(&lbl_1_data_364, &lbl_1_data_370, &lbl_1_data_37C);
    Hu3DShadowTPLvlSet(0.5f);
    omMakeGroupEx(lbl_1_bss_2D0, 0, 4);
    lbl_1_bss_C8 = omGetGroupMemberListEx(lbl_1_bss_2D0, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_2D0, 0x64, 1, 9, 0, fn_1_58C);
        lbl_1_bss_C8[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M561Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_2D0, 1, 1);
    lbl_1_bss_C4 = omGetGroupMemberListEx(lbl_1_bss_2D0, 1);
    obj = omAddObjEx(lbl_1_bss_2D0, 0x65, 1, 9, 1, fn_1_35D4);
    *lbl_1_bss_C4 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M561Boss), HU_MEMNUM_OVL);
    lbl_1_bss_10[0] = lbl_1_bss_10[1] = lbl_1_bss_10[2] = 0;
    lbl_1_bss_4[0] = lbl_1_bss_4[1] = lbl_1_bss_4[2] = 0;
    lbl_1_bss_1C = HuSprAnimRead(HuDataReadNum(0x740019, HU_MEMNUM_OVL));
    HuSprAnimLock(lbl_1_bss_1C);
    lbl_1_bss_0 = -1;
    fn_1_5D58(&lbl_1_bss_0);
    fn_1_8AE8();
    fn_1_9464();
    MgSeqCreatePrio(&lbl_1_data_478, 1000);
}

static void fn_1_58C(OMOBJ *obj)
{
    M561Player *player;
    s32 i;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->state = 1;
    player->timer = 0;
    player->lane = 0;
    player->jumpAngle = 0.0f;
    player->aiTimer = 0;
    player->inputDone = 0;
    player->out = 0;
    player->baseY = 0.0f;
    player->pathIdx = 0;
    player->pathTime = 0.0f;
    player->rotVel = 0.0f;
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    CharEffectLayerSet(6);
    for (i = 0; i < 9; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_24[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    player->motNo = 5;
    Hu3DModelAttrSet(obj->mdlId[0], 1);
    Hu3DModelAttrSet(obj->mdlId[0], 0x40000001);
    Hu3DMotionSet(obj->mdlId[0], obj->mtnId[5]);
    Hu3DModelShadowSet(obj->mdlId[0]);
    player->dif = GwPlayerConf[player->no].dif;
    switch (player->dif) {
        case 0:
            w0 = frandmod(90) + 90;
            player->aiRange = w0;
            break;
        case 1:
            w1 = frandmod(60) + 60;
            player->aiRange = w1;
            break;
        case 2:
            w2 = frandmod(45) + 45;
            player->aiRange = w2;
            break;
        case 3:
            w3 = frandmod(30) + 30;
            player->aiRange = w3;
            break;
    }
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    player->pos.x = lbl_1_data_2EC[player->no].x;
    player->pos.y = lbl_1_data_2EC[player->no].y;
    player->pos.z = lbl_1_data_2EC[player->no].z;
    player->prevPos = player->pos;
    player->scale = 1.0f;
    omSetSca(obj, player->scale, player->scale, player->scale);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DModelAttrReset(obj->mdlId[0], 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_8C8;
}

// NONMATCHING: 19 Dec structdiff: remaining DIFFs are harmless (original re-indexes the data table for every use where
// this keeps a pointer; signed vs unsigned compare of a masked bit against 0; fneg vs 0.0f - x in state 13)
static void fn_1_8C8(OMOBJ *obj)
{
    HuVecF scr;
    HuVecF scr2;
    HuVecF a;
    HuVecF b;
    float dx;
    float dy;
    float dz;
    float dist;
    float ang;
    float diff;
    s32 near;
    M561Player *player;
    M561Path *path;

    player = obj->data;
    if (lbl_1_bss_94 != 0) {
        if (GwPlayerConf[player->no].type != 0) {
            player->input = fn_1_1DB4(player);
        }
        else {
            player->input = HuPadBtnDown[player->padNo];
        }
    }
    if (player->state == 0) {
        Hu3DCameraPosGet(1, &lbl_1_bss_58, &lbl_1_bss_4C, &lbl_1_bss_40);
        dx = player->pos.x - lbl_1_bss_58.x;
        dy = player->pos.y - lbl_1_bss_58.y;
        dz = player->pos.z - lbl_1_bss_58.z;
        dist = sqrtf((dx * dx) + (dy * dy) + (dz * dz));
        CharModelVoiceVolSet(player->charNo, 127.0 * (fabs(6000.0f - dist) / 6000.0));
    }
    else {
        Hu3D3Dto2D(&player->pos, 1, &scr);
        CharModelVoicePanSet(player->charNo, 32.0f + ((scr.x / 576.0f) * 64.0f));
        CharModelVoiceVolSet(player->charNo, 0x7F);
    }
    switch (player->state) {
        case 0:
            path = &PL_PATH(player->no, player->pathIdx);
            player->dir.x = (path->pos.x - player->pos.x) / (path->frame - player->pathTime);
            player->dir.y = (path->pos.y - player->pos.y) / (path->frame - player->pathTime);
            player->dir.z = (path->pos.z - player->pos.z) / (path->frame - player->pathTime);
            player->pos.x += player->dir.x;
            player->pos.y += player->dir.y;
            player->pos.z += player->dir.z;
            player->rot.y += player->rotVel;
            player->pathTime += 1.0f;
            if (player->pathTime >= PL_PATH(player->no, player->pathIdx).frame) {
                player->pathIdx++;
                player->rot.y = PL_PATH(player->no, player->pathIdx - 1).rotVel;
                player->rotVel = fn_1_5C48(PL_PATH(player->no, player->pathIdx - 1).rotVel, PL_PATH(player->no, player->pathIdx).rotVel, PL_PATH(player->no, player->pathIdx).frame - PL_PATH(player->no, player->pathIdx - 1).frame);
                if (player->pathIdx > 7) {
                    player->state = 1;
                    player->dir.x = player->dir.y = player->dir.z = 0.0f;
                    player->rot.y = 0.0f;
                    player->rotVel = 0.0f;
                    player->pos.x = lbl_1_data_6C[player->no][6].pos.x;
                    player->pos.y = lbl_1_data_6C[player->no][6].pos.y;
                    player->pos.z = lbl_1_data_6C[player->no][6].pos.z;
                    fn_1_2B50(obj, 1, 8.0f, 0x40000001);
                }
            }
            break;
        case 2:
            if (player->input & 0x100) {
                player->lane = 1;
                player->target = &lbl_1_data_388[1];
                player->state = 3;
                player->inputDone = 1;
            }
            if (player->input & 0x200) {
                player->lane = 0;
                player->target = &lbl_1_data_388[0];
                player->state = 3;
                player->inputDone = 1;
            }
            if (player->input & 0x400) {
                player->lane = 2;
                player->target = &lbl_1_data_388[2];
                player->state = 3;
                player->inputDone = 1;
            }
            break;
        case 3:
            fn_1_2B50(obj, 4, 8.0f, 0x40000001);
            player->prevPos.x = player->pos.x;
            player->prevPos.y = player->pos.y;
            player->prevPos.z = player->pos.z;
            player->dir.x = player->target->x - player->pos.x;
            player->dir.y = 0.0f;
            player->dir.z = player->target->z - player->pos.z;
            PSVECNormalize(&player->dir, &player->dir);
            player->rot.y = 180.0 * (atan2(player->dir.x, player->dir.z) / 3.141592653589793);
            player->step.x = 10.0 * HuSin(player->rot.y);
            player->step.y = 0.0f;
            player->step.z = 10.0 * HuCos(player->rot.y);
            PSVECAdd(&player->pos, &player->step, &player->pos);
            fn_1_2C4C(obj);
            fn_1_2F2C(obj);
            b.x = player->target->x;
            b.y = player->target->y;
            b.z = player->target->z;
            a.x = player->pos.x;
            a.y = player->pos.y;
            a.z = player->pos.z;
            if (((a.x - b.x) * (a.x - b.x)) + ((a.z - b.z) * (a.z - b.z)) < 108900.0f) {
                near = 1;
            }
            else {
                near = 0;
            }
            if (near != 0) {
                player->state = 4;
                fn_1_2B50(obj, 0, 8.0f, 0x40000001);
            }
            break;
        case 6:
            if (player->timer > 5) {
                player->state = 3;
                player->timer = 0;
            }
            else {
                player->timer++;
            }
            break;
        case 4:
            if (fn_1_5BB8(player) != 0) {
                player->state = 5;
                player->baseY = player->pos.y;
                player->jumpDist = fn_1_5918(player->pos.x, player->pos.z, lbl_1_data_388[player->lane].x, lbl_1_data_388[player->lane].z);
            }
            break;
        case 5:
            if ((float)player->timer > 60.0f) {
                player->timer = 0;
                player->state = 7;
            }
            else if (player->timer == 0 && fn_1_5BB8(player) == 0) {
                player->state = 4;
            }
            else {
                fn_1_2B50(obj, 6, 8.0f, 0);
                player->pos.y = player->baseY + (550.0 * HuSin(player->jumpAngle));
                player->pos.x = player->pos.x + ((player->jumpDist * HuSin(player->rot.y)) / 60.0);
                player->pos.z = player->pos.z + ((player->jumpDist * HuCos(player->rot.y)) / 60.0);
                player->jumpAngle += 3.0f;
                player->timer++;
            }
            break;
        case 7:
            player->pos.x = lbl_1_data_388[player->lane].x;
            player->pos.y = lbl_1_data_388[player->lane].y;
            player->pos.z = lbl_1_data_388[player->lane].z;
            player->rot.y = 0.0f;
            player->scale = 1.0f;
            fn_1_2BDC(obj, 0);
            break;
        case 8:
            if (player->waitTimer > player->waitMax) {
                player->state = 9;
                omVibrate(player->no, 0x1E, 0xC, 0);
                Hu3D3Dto2D(&player->pos, 1, &scr2);
                CharFXPlayPan(player->charNo, 0x1F9, 32.0f + ((scr2.x / 576.0f) * 64.0f));
            }
            else {
                player->waitTimer++;
            }
            break;
        case 9:
            fn_1_2B50(obj, 8, 8.0f, 0);
            if ((float)player->timer > 45.0f) {
                player->timer = 0;
                player->state = 7;
            }
            else {
                player->pos.y = player->baseY + (500.0 * HuSin(player->jumpAngle));
                player->jumpAngle += 4.0f;
                player->timer++;
            }
            break;
        case 10:
            if (player->waitTimer > player->waitMax) {
                player->state = 11;
                fn_1_2B50(obj, 6, 8.0f, 0);
            }
            else {
                player->waitTimer++;
            }
            break;
        case 11:
            if ((float)player->timer > 60.0f) {
                player->timer = 0;
                player->state = 13;
                fn_1_2B50(obj, 0, 8.0f, 0x40000001);
            }
            else {
                if ((float)player->timer == 55.0f) {
                    fn_1_2B50(obj, 7, 8.0f, 0);
                }
                player->pos.y = player->baseY + (400.0 * HuSin(player->jumpAngle));
                if (player->jumpAngle >= 0.0f && player->jumpAngle < 90.0f) {
                    if (player->pos.y > 200.0f) {
                        player->pos.x = player->pos.x + (1.25 * ((player->jumpDist * HuSin(player->rot.y)) / 60.0));
                        player->pos.z = player->pos.z + (1.25 * ((player->jumpDist * HuCos(player->rot.y)) / 60.0));
                    }
                }
                else if (player->jumpAngle >= 90.0f && player->jumpAngle < 180.0f) {
                    player->pos.x = player->pos.x + (1.25 * ((player->jumpDist * HuSin(player->rot.y)) / 60.0));
                    player->pos.z = player->pos.z + (1.25 * ((player->jumpDist * HuCos(player->rot.y)) / 60.0));
                }
                player->jumpAngle += 3.0f;
                player->timer++;
            }
            break;
        case 12:
            fn_1_2B50(obj, 0, 8.0f, 0x40000001);
            if (player->timer > 0xF) {
                fn_1_2B50(obj, 2, 8.0f, 0);
                player->timer = 0;
                player->state = 13;
            }
            else {
                player->timer++;
            }
            break;
        case 13:
            ang = player->rot.y;
            // NONMATCHING: original emits fsubs 0.0f - ang; MWCC folds it to fneg (differs only in the sign of zero, harmless)
            diff = fmod(0.0f - ang, 360.0);
            if (0.0f > diff) {
                diff += 360.0f;
            }
            if (180.0f < diff) {
                diff -= 360.0f;
            }
            dist = fmod(ang + (0.4f * diff), 360.0);
            if (0.0f > dist) {
                dist += 360.0f;
            }
            player->rot.y = dist;
            break;
    }
    omSetSca(obj, player->scale, player->scale, player->scale);
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
}

static void fn_1_1C8C(void)
{
    M561Player *player;
    s32 i;

    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_C8[i]->data;
        if (player->inputDone == 0) {
            player->input = lbl_1_data_46C[frandmod(3)];
        }
    }
}

static void fn_1_1D10(void)
{
    M561Player *players[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    while (1) {
        if (players[0]->state == 7 && players[1]->state == 7 && players[2]->state == 7 && players[3]->state == 7) {
            break;
        }
        HuPrcVSleep();
    }
}

static s32 fn_1_1DB4(M561Player *player)
{
    s32 input;

    if (player->aiTimer > player->aiRange) {
        input = lbl_1_data_46C[frandmod(3)];
    }
    else {
        player->aiTimer++;
        input = 0;
    }
    return input;
}

static void fn_1_1E28(s16 mode, s16 frameNo)
{
    OMOBJ *obj;
    M561Boss *boss;
    M561Player *player;
    s32 i;

    lbl_1_bss_A6[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000A, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_A6[0]);
    lbl_1_bss_A6[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740014, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740015, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740016, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[6] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740017, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionTimingHookSet(lbl_1_bss_A6[4], fn_1_61DC);
    Hu3DModelAttrSet(lbl_1_bss_A6[3], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_A6[4], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_A6[5], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_A6[6], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_A6[4], 1);
    Hu3DModelAttrSet(lbl_1_bss_A6[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_A6[6], 1);
    lbl_1_bss_A6[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000B, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[7] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_A6[7], 0x40000001);
    lbl_1_bss_A6[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000C, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_A6[2], 0x40000001);
    lbl_1_bss_A6[8] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000F, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[9] = Hu3DModelCreate(HuDataSelHeapReadNum(0x74000E, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[10] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740010, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[11] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740011, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[12] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740011, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_A6[13] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740011, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(lbl_1_bss_A6[i + 8], lbl_1_data_388[i].x, lbl_1_data_388[i].y, lbl_1_data_388[i].z);
        Hu3DModelAttrSet(lbl_1_bss_A6[i + 8], 0x40000002);
        Hu3DMotionTimeSet(lbl_1_bss_A6[i + 8], 0.0f);
        Hu3DModelPosSet(lbl_1_bss_A6[i + 11], lbl_1_data_388[i].x, lbl_1_data_388[i].y, lbl_1_data_388[i].z);
        Hu3DModelAttrSet(lbl_1_bss_A6[i + 11], 0x40000002);
        Hu3DMotionTimeSet(lbl_1_bss_A6[i + 11], 0.0f);
    }
    lbl_1_bss_98 = MgTimerCreate(0);
    MgTimerPosSet(lbl_1_bss_98, 288.0f, 64.0f);
    lbl_1_bss_94 = 0;
    Hu3DCameraPosSetV(1, &lbl_1_bss_7C, &lbl_1_bss_70, &lbl_1_bss_64);
    HuPrcVSleep();
    lbl_1_bss_90 = Hu3DModelCameraCreate(lbl_1_bss_92, 1);
    Hu3DMotionSpeedSet(lbl_1_bss_90, 1.0f);
    Hu3DCameraMotionStart(lbl_1_bss_90, 1);
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_C8[i]->data;
        player->state = 0;
    }
    obj = *lbl_1_bss_C4;
    boss = obj->data;
    boss->state = 0;
    fn_1_5D6C(obj);
    MgSeqModeNext();
}

static void fn_1_23BC(s16 mode, s16 frameNo)
{
    M561Player *player;
    s32 i;
    s32 j;

    for (i = 0; i < 30; i++) {
        HuPrcVSleep();
    }
    for (i = 0; (float)i < lbl_1_bss_8C; i++) {
        if (i == 0x11D) {
            Hu3DModelAttrReset(lbl_1_bss_A6[3], 0x40000002);
        }
        if (i == 0x140) {
            HuAudFXPlay(0x994);
        }
        if (i == 0x14F) {
            for (j = 0; j < 4; j++) {
                player = lbl_1_bss_C8[j]->data;
                omVibrate(player->no, 0xF, 0xC, 0);
            }
        }
        if (i == 0x163) {
            HuAudFXPlay(0x998);
        }
        HuPrcVSleep();
    }
    Hu3DCameraPosGet(1, &lbl_1_bss_7C, &lbl_1_bss_70, &lbl_1_bss_64);
    Hu3DModelKill(lbl_1_bss_90);
    HuPrcVSleep();
    MgSeqModeNext();
}

// NONMATCHING: original keeps the *lbl_1_bss_C4 pointer in r3 for the fn_1_3210 call (same value, no reload)
static void fn_1_2514(s16 mode, s16 frameNo)
{
    M561Player *unused[4];
    M561Player *players[4];
    M561Player *player;
    M561Boss *boss;
    s32 i;

    boss = (*lbl_1_bss_C4)->data;
    fn_1_3210(*lbl_1_bss_C4);
    if (MgSeqFrameNoGet() == 0) {
        Hu3DModelAttrSet(lbl_1_bss_A6[4], 0x40000001);
        Hu3DModelAttrReset(lbl_1_bss_A6[4], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_A6[3], 1);
        Hu3DModelAttrReset(lbl_1_bss_A6[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_A6[5], 1);
        Hu3DModelAttrSet(lbl_1_bss_A6[6], 1);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_C8[i]->data;
            player->state = 2;
            fn_1_2B50(lbl_1_bss_C8[player->no], 0, 8.0f, 0x40000001);
        }
        MgTimerParamSet(lbl_1_bss_98, 300, 0, 0);
        MgTimerModeOnSet(lbl_1_bss_98, 1);
    }
    if (MgTimerDoneCheck(lbl_1_bss_98) != 0 || fn_1_5A88() != 0) {
        if (lbl_1_bss_98->stopF == 0) {
            lbl_1_bss_98->stopF = 1;
            lbl_1_bss_98->mode = 1;
        }
        lbl_1_bss_94 = 0;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_C8[i]->data;
            if (player->inputDone == 0) {
                player->input = lbl_1_data_46C[frandmod(3)];
            }
        }
        for (i = 0; i < 4; i++) {
            unused[i] = lbl_1_bss_C8[i]->data;
        }
        for (i = 0; i < 4; i++) {
            players[i] = lbl_1_bss_C8[i]->data;
        }
        while (1) {
            if (players[0]->state == 7 && players[1]->state == 7 && players[2]->state == 7 && players[3]->state == 7) {
                break;
            }
            HuPrcVSleep();
        }
        boss->state = 2;
        boss->pos.x = lbl_1_data_358.x;
        boss->pos.y = lbl_1_data_358.y;
        boss->pos.z = lbl_1_data_358.z;
        do {
            HuPrcVSleep();
        } while (boss->state != 0xC);
        MgSeqModeNext();
        return;
    }
    lbl_1_bss_94 = 1;
}

static void fn_1_2860(s16 mode, s16 frameNo)
{
    if (MgSeqFrameNoGet() == 0) {
        fn_1_5D9C();
        MgTimerKill(lbl_1_bss_98);
    }
}

static void fn_1_289C(s16 mode, s16 frameNo)
{
    M561Boss *boss;
    s32 i;

    boss = (*lbl_1_bss_C4)->data;
    fn_1_5684();
    if (lbl_1_bss_0 == 0) {
        for (i = 0; i < 30; i++) {
            HuPrcVSleep();
        }
    }
    else {
        for (i = 0; i < (s32)(60.0f * (float)lbl_1_bss_0); i++) {
            HuPrcVSleep();
        }
        for (i = 0; i < 30; i++) {
            HuPrcVSleep();
        }
    }
    MgSeqModeNext();
}

static void fn_1_298C(s16 mode, s16 frameNo)
{
    M561Boss *boss;
    M561Player *player;
    s32 no;
    s32 i;

    boss = (*lbl_1_bss_C4)->data;
    if (MgSeqFrameNoGet() == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_C8[i]->data;
            if (player->out == 0) {
                no = player->no;
                if (!_CheckFlag(0x1000F)) {
                    GwPlayer[no].mgCoinBonus = 10;
                }
            }
        }
        if (lbl_1_bss_0 == 0) {
            boss->state = 0xD;
            HuAudFXPlayPan(0x2C9, fn_1_6078(&boss->pos));
            HuAudJinglePlay(0x7A);
        }
        else if (lbl_1_bss_0 == 4) {
            boss->state = 0xE;
            HuAudFXPlayPan(0x2CA, fn_1_6078(&boss->pos));
            HuAudJinglePlay(0x7B);
        }
        else {
            boss->state = 0xD;
            HuAudFXPlayPan(0x2C9, fn_1_6078(&boss->pos));
            HuAudJinglePlay(0x7A);
        }
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_C8[i]->data;
            if (player->out == 0) {
                fn_1_2B50(lbl_1_bss_C8[i], 2, 8.0f, 0);
            }
        }
    }
}

static void fn_1_2B50(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M561Player *player;

    player = obj->data;
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motNo], 0.0f, speed, attr);
    }
}

static void fn_1_2BDC(OMOBJ *obj, s32 motNo)
{
    M561Player *player;

    player = obj->data;
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionSet(player->charNo, obj->mtnId[player->motNo]);
    }
}

static void fn_1_2C4C(OMOBJ *obj)
{
    float dist;
    float ratio;
    float len;
    float otherLen;
    M561Player *player;
    M561Player *other;
    HuVecF d;
    HuVecF d2;
    HuVecF p0;
    HuVecF p1;
    s32 i;

    player = obj->data;
    PSVECSubtract(&player->pos, &player->prevPos, &d);
    len = PSVECMag(&d);
    if (len != 0.0f) {
        for (i = 0; i < 4; i++) {
            if (i != player->no) {
                other = lbl_1_bss_C8[i]->data;
                p0.x = player->pos.x;
                p0.y = player->pos.y;
                p0.z = player->pos.z;
                p0.y = 0.0f;
                p1.x = other->pos.x;
                p1.y = other->pos.y;
                p1.z = other->pos.z;
                p1.y = 0.0f;
                PSVECSubtract(&p0, &p1, &d);
                dist = PSVECMag(&d);
                if (!(dist >= 159.2f)) {
                    if (player->no > other->no) {
                        player->state = 6;
                        return;
                    }
                    PSVECSubtract(&other->pos, &other->prevPos, &d);
                    otherLen = PSVECMag(&d);
                    PSVECSubtract(&p0, &p1, &d2);
                    PSVECNormalize(&d2, &d2);
                    dist = 160.0f - dist;
                    ratio = ((0.6f * otherLen) + (0.4f * len)) / (len + otherLen);
                    player->pos.x += ratio * (dist * d2.x);
                    player->pos.y += ratio * (dist * d2.y);
                    player->pos.z += ratio * (dist * d2.z);
                    if (other->state == 3 || other->state == 6) {
                        ratio = ((0.6f * len) + (0.4f * len)) / (len + otherLen);
                        other->pos.x += ratio * (dist * -d2.x);
                        other->pos.y += ratio * (dist * -d2.y);
                        other->pos.z += ratio * (dist * -d2.z);
                    }
                }
            }
        }
    }
}

static void fn_1_2F2C(OMOBJ *obj)
{
    HuVecF c;
    float dx;
    float dz;
    float dist;
    s32 near;
    s32 i;
    M561Player *player;

    player = obj->data;
    for (i = 0; i < 3; i++) {
        if (player->lane != i) {
            c.x = lbl_1_data_388[i].x;
            c.y = lbl_1_data_388[i].y;
            c.z = lbl_1_data_388[i].z;
            dx = player->pos.x - lbl_1_data_388[i].x;
            dz = player->pos.z - lbl_1_data_388[i].z;
            dist = sqrtf((dx * dx) + (dz * dz));
            if (((player->pos.x - c.x) * (player->pos.x - c.x)) + ((player->pos.z - c.z) * (player->pos.z - c.z)) < 108900.0f) {
                near = 1;
            }
            else {
                near = 0;
            }
            if (near != 0) {
                dx /= dist;
                dz /= dist;
                player->pos.x = (330.0f * dx) + lbl_1_data_388[i].x;
                player->pos.z = (330.0f * dz) + lbl_1_data_388[i].z;
            }
        }
    }
}

static void fn_1_3210(OMOBJ *obj)
{
}

static void fn_1_3214(void)
{
    GXColor color;

    color.r = 0;
    color.g = 0;
    color.b = 0x90;
    color.a = 0xC0;
    CZoom += HuPadTrigL[0] / 5;
    CZoom -= HuPadTrigR[0] / 5;
    Center.x += 10.0f * (HuPadSubStkX[0] / 59.0f);
    Center.z -= 10.0f * (HuPadSubStkY[0] / 59.0f);
    CRot.x += 5.0f * (HuPadSubStkY[1] / 59.0f);
    CRot.y -= 5.0f * (HuPadSubStkX[1] / 59.0f);
    printWin(0x10, 0x28, 0x180, 0x24, &color);
    fontcolor = 0xE;
    print8(0x10, 0x28, 1.5f, "Center X:%.02f Y:%.02f Z:%.02f", Center.x, Center.y, Center.z);
    print8(0x10, 0x34, 1.5f, "CRot X:%.02f Y:%.02f Z:%.02f", CRot.x, CRot.y, CRot.z);
    print8(0x10, 0x40, 1.5f, "CZoom:%.02f", CZoom);
    if (HuPadBtnDown[0] & 0x400) {
        omCameraViewSet(&lbl_1_data_2D0);
    }
}

static void fn_1_35D4(OMOBJ *obj)
{
    M561Boss *boss;
    s32 i;
    s16 mdl;
    s16 mdl2;

    boss = obj->data;
    obj->mdlId[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x740000, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 9; i++) {
        obj->mtnId[i] = Hu3DJointMotion(obj->mdlId[0], HuDataSelHeapReadNum(lbl_1_data_48[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    boss->motNo = 9;
    fn_1_5394(obj, 0, 0.0f, 0x40000001);
    boss->mdl = obj->mdlId[0];
    boss->pos.x = lbl_1_data_34C.x;
    boss->pos.y = lbl_1_data_34C.y;
    boss->pos.z = lbl_1_data_34C.z;
    boss->rot.x = 0.0f;
    boss->rot.y = 0.0f;
    boss->rot.z = 0.0f;
    boss->state = 1;
    boss->timer = 0;
    boss->prevMotTime = 0.0f;
    boss->parMdl[0] = -1;
    boss->pathIdx = 0;
    boss->pathTime = 0.0f;
    boss->hitL = 0;
    boss->hitR = 0;
    mdl = fn_1_7EF8(lbl_1_bss_1C, 0, 0, 0x80, 40.0f, 0x40, 0x40);
    fn_1_8658(mdl, fn_1_71B8);
    fn_1_8690(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    boss->parMdl[0] = mdl;
    mdl2 = fn_1_7EF8(lbl_1_bss_1C, 0, 0, 0xA, 40.0f, 0x40, 0x40);
    fn_1_8658(mdl2, fn_1_71B8);
    fn_1_8690(mdl2, 0);
    Hu3DModelLayerSet(mdl2, 5);
    boss->parMdl[1] = mdl2;
    Hu3DModelShadowSet(obj->mdlId[0]);
    omSetSca(obj, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_38EC;
}

// NONMATCHING: 19 Dec structdiff: remaining DIFFs are harmless (original re-indexes the data table per use, keeps the
// Hu3DData model pointer in a register, and has an uninitialised `time` that is initialised here for the Vita)
static void fn_1_38EC(OMOBJ *obj)
{
    Mtx rotMtx;
    HuVecF a;
    HuVecF b;
    HuVecF d;
    s32 doEmit1 = 0;
    s32 doEmit2 = 0;
    HuVecF offL = { -80.0f, 0.0f, 70.0f };
    HuVecF offR = { 80.0f, 0.0f, 70.0f };
    HuVecF p0;
    HuVecF p1;
    M561Boss *boss;
    M561Player *player;
    M561Path *path;
    s32 i;
    float ang;
    float time;
    s16 pan;

    boss = obj->data;
    switch (boss->state) {
        case 0:
            Hu3DMotionSpeedSet(obj->mdlId[0], 0.8f);
            fn_1_5394(obj, 8, 8.0f, 0x40000001);
            time = Hu3DMotionTimeGet(obj->mdlId[0]);
            if (boss->prevMotTime < 10.0f && time >= 10.0f) {
                if (boss->motNo == 8) {
                    pan = fn_1_6078(&boss->pos);
                    HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                }
                PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                PSMTXMultVec(rotMtx, &offL, &p0);
                PSVECAdd(&p0, &boss->pos, &p0);
                fn_1_8BCC(1, &p0);
            }
            else if (boss->prevMotTime < 60.0f && time >= 60.0f) {
                if (boss->motNo == 8) {
                    pan = fn_1_6078(&boss->pos);
                    HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                }
                PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                PSMTXMultVec(rotMtx, &offR, &p1);
                PSVECAdd(&p1, &boss->pos, &p1);
                fn_1_8BCC(1, &p1);
            }
            path = (M561Path *)&BOSS_PATH(boss->pathIdx);
            boss->vel.x = (path->pos.x - boss->pos.x) / (path->frame - boss->pathTime);
            boss->vel.y = (path->pos.y - boss->pos.y) / (path->frame - boss->pathTime);
            boss->vel.z = (path->pos.z - boss->pos.z) / (path->frame - boss->pathTime);
            boss->pos.x += boss->vel.x;
            boss->pos.y += boss->vel.y;
            boss->pos.z += boss->vel.z;
            boss->pathTime += 1.0f;
            if (boss->pathTime >= BOSS_PATH(boss->pathIdx).frame) {
                boss->pathIdx++;
                if (boss->pathIdx > 2) {
                    boss->state = 1;
                    boss->vel.x = boss->vel.y = boss->vel.z = 0.0f;
                }
            }
            else {
                boss->prevMotTime = time;
            }
            break;
        case 1:
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            fn_1_5394(obj, 0, 8.0f, 0x40000001);
            break;
        case 2:
            if (boss->timer > 0x1E) {
                boss->timer = 0;
                boss->state = 3;
                fn_1_5394(obj, 7, 8.0f, 0);
            }
            else {
                boss->timer++;
            }
            break;
        case 3:
            Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
            if (boss->timer > 0x50) {
                boss->timer = 0;
                boss->state = 4;
                fn_1_5394(obj, 8, 8.0f, 0x40000001);
            }
            else {
                if (boss->timer == 0x1E) {
                    fn_1_5DCC(0x1E, 2, 5.0f, 0.95f, 90.0f);
                    for (i = 0; i < 4; i++) {
                        player = lbl_1_bss_C8[i]->data;
                        omVibrate(player->no, 0xF, 0xC, 0);
                    }
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                    Hu3DModelAttrReset(lbl_1_bss_A6[5], 0x40000002);
                    Hu3DModelAttrReset(lbl_1_bss_A6[6], 0x40000002);
                    Hu3DModelAttrSet(lbl_1_bss_A6[3], 1);
                    Hu3DModelAttrSet(lbl_1_bss_A6[4], 1);
                    Hu3DModelAttrReset(lbl_1_bss_A6[5], 1);
                    Hu3DModelAttrReset(lbl_1_bss_A6[6], 1);
                    HuAudFXPlay(0x996);
                    HuAudFXPlay(0x999);
                }
                else if (boss->timer == 0x32) {
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
                }
                boss->timer++;
            }
            break;
        case 4:
            Hu3DMotionSpeedSet(obj->mdlId[0], 0.8f);
            time = Hu3DMotionTimeGet(obj->mdlId[0]);
            if (boss->timer > 0xD7) {
                boss->timer = 0;
                boss->state = 5;
                fn_1_5394(obj, 3, 8.0f, 0);
            }
            else {
                if (boss->prevMotTime < 10.0f && time >= 10.0f) {
                    if (boss->motNo == 8) {
                        fn_1_5DCC(0x3C, 1, 2.0f, 0.75f, 90.0f);
                        pan = fn_1_6078(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                    }
                    PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                    PSMTXMultVec(rotMtx, &offL, &p0);
                    PSVECAdd(&p0, &boss->pos, &p0);
                    fn_1_8BCC(1, &p0);
                }
                else if (boss->prevMotTime < 60.0f && time >= 60.0f) {
                    if (boss->motNo == 8) {
                        fn_1_5DCC(0x3C, 1, 2.0f, 0.75f, 90.0f);
                        pan = fn_1_6078(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                    }
                    PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                    PSMTXMultVec(rotMtx, &offR, &p1);
                    PSVECAdd(&p1, &boss->pos, &p1);
                    fn_1_8BCC(1, &p1);
                }
                boss->timer++;
                boss->pos.z += 3.2558138f;
            }
            boss->prevMotTime = time;
            break;
        case 5:
            if (boss->timer > 0x8C) {
                boss->timer = 0;
                boss->state = 8;
                fn_1_5394(obj, 0, 8.0f, 0x40000001);
                boss->prevLane = 1;
                boss->curLane = fn_1_5428();
                boss->turnCnt = 0;
            }
            else {
                Hu3DMotionSpeedSet(obj->mdlId[0], 1.0f);
                boss->timer++;
            }
            break;
        case 8:
            if (boss->timer > 0x1E) {
                boss->timer = 0;
                boss->state = 6;
            }
            else {
                boss->timer++;
            }
            break;
        case 6:
            if (boss->timer > 0x82) {
                time = boss->prevMotTime; // ORIGINAL BUG: time was uninitialized here in the original
                boss->timer = 0;
                if (boss->turnCnt == 0) {
                    if (boss->hitL == 0) {
                        if (frandmod(10) >= 5) {
                            boss->state = 9;
                        }
                        else {
                            boss->state = 0xB;
                        }
                    }
                    else {
                        boss->state = 0xB;
                    }
                }
                else if (boss->turnCnt == 1) {
                    if (boss->hitR == 0) {
                        if (frandmod(10) >= 5) {
                            boss->state = 0xA;
                        }
                        else {
                            boss->state = 0xB;
                        }
                    }
                    else {
                        boss->state = 0xB;
                    }
                }
                boss->rot.y = lbl_1_data_2C4[boss->curLane];
            }
            else {
                boss->rotSpeed = fn_1_54BC(lbl_1_data_2C4[boss->prevLane], lbl_1_data_2C4[boss->curLane], 0x82);
                time = Hu3DMotionTimeGet(obj->mdlId[0]);
                if (boss->rotSpeed == 0.0f) {
                    boss->timer = 0x82;
                    boss->motNo = -1;
                }
                else {
                    fn_1_5394(obj, 1, 8.0f, 0x40000001);
                }
                if (boss->prevMotTime < 25.0f && time >= 25.0f) {
                    if (boss->motNo == 1) {
                        fn_1_5DCC(0x1E, 1, 2.0f, 0.75f, 90.0f);
                        pan = fn_1_6078(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                    }
                }
                else if (boss->prevMotTime < 75.0f && time >= 75.0f && boss->motNo == 1) {
                    fn_1_5DCC(0x1E, 1, 2.0f, 0.75f, 90.0f);
                    pan = fn_1_6078(&boss->pos);
                    HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                }
                boss->rot.y += boss->rotSpeed;
                boss->timer++;
            }
            boss->prevMotTime = time;
            break;
        case 9:
            fn_1_5394(obj, 4, 8.0f, 0);
            if (boss->timer > 0x50) {
                boss->timer = 0;
                boss->state = 8;
                boss->prevLane = boss->curLane;
                boss->curLane = fn_1_5428();
                boss->hitL = 1;
            }
            else {
                if (boss->timer == 0x32) {
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                }
                else if (boss->timer == 0x3C) {
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
                }
                boss->timer++;
            }
            break;
        case 10:
            fn_1_5394(obj, 4, 8.0f, 0);
            if (boss->timer > 0x50) {
                boss->timer = 0;
                boss->state = 8;
                boss->prevLane = boss->curLane;
                boss->curLane = fn_1_5428();
                boss->hitR = 1;
            }
            else {
                if (boss->timer == 0x32) {
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                    doEmit2 = 1;
                    if (lbl_1_data_20 < 0) {
                        lbl_1_data_20 = HuAudFXPlayPan(0x997, fn_1_6170());
                    }
                }
                else if (boss->timer == 0x50) {
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
                    doEmit2 = 0;
                    if (lbl_1_data_20 > 0) {
                        HuAudFXStop(lbl_1_data_20);
                        lbl_1_data_20 = -1;
                    }
                }
                boss->timer++;
            }
            break;
        case 11:
            fn_1_5394(obj, 4, 8.0f, 0);
            if (boss->timer > 0xC8) {
                if (lbl_1_data_1C > 0) {
                    HuAudFXStop(lbl_1_data_1C);
                    lbl_1_data_1C = -1;
                }
                boss->timer = 0;
                fn_1_5394(obj, 0, 8.0f, 0x40000001);
                boss->turnCnt++;
                if (boss->turnCnt == 2) {
                    boss->state = 7;
                    boss->prevLane = boss->curLane;
                    boss->curLane = 1;
                }
                else if (fn_1_5B20() != 0) {
                    boss->state = 7;
                    boss->prevLane = boss->curLane;
                    boss->curLane = 1;
                }
                else {
                    boss->state = 8;
                    boss->prevLane = boss->curLane;
                    boss->curLane = fn_1_5428();
                }
            }
            else {
                if (boss->timer >= 0x32) {
                    Hu3DModelAttrSet(obj->mdlId[0], 0x40000002);
                    doEmit1 = 1;
                    if (lbl_1_data_1C < 0) {
                        lbl_1_data_1C = HuAudFXPlayPan(0x97B, fn_1_6170());
                    }
                    if (boss->timer == 0x50) {
                        Hu3DModelAttrReset(lbl_1_bss_A6[boss->curLane + 8], 0x40000002);
                        Hu3DModelAttrReset(lbl_1_bss_A6[boss->curLane + 11], 0x40000002);
                        fn_1_55E0(boss->curLane);
                        lbl_1_bss_10[boss->curLane] = 1;
                    }
                }
                else if (boss->timer == 0xAA) {
                    Hu3DModelAttrReset(obj->mdlId[0], 0x40000002);
                    doEmit1 = 0;
                }
                boss->timer++;
            }
            break;
        case 7:
            fn_1_5394(obj, 1, 8.0f, 0x40000001);
            if (boss->timer > 0x82) {
                time = boss->prevMotTime; // ORIGINAL BUG: time was uninitialized here in the original
                boss->timer = 0;
                boss->rot.y = lbl_1_data_2C4[boss->curLane];
                boss->state = 0xC;
                fn_1_5394(obj, 0, 8.0f, 0x40000001);
            }
            else {
                boss->rotSpeed = fn_1_54BC(lbl_1_data_2C4[boss->prevLane], lbl_1_data_2C4[boss->curLane], 0x82);
                time = Hu3DMotionTimeGet(obj->mdlId[0]);
                if (boss->rotSpeed == 0.0f) {
                    boss->timer = 0x82;
                }
                if (boss->prevMotTime < 25.0f && time >= 25.0f) {
                    if (boss->motNo == 1) {
                        fn_1_5DCC(0x1E, 1, 2.0f, 0.75f, 90.0f);
                        pan = fn_1_6078(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                    }
                }
                else if (boss->prevMotTime < 75.0f && time >= 75.0f && boss->motNo == 1) {
                    fn_1_5DCC(0x1E, 1, 2.0f, 0.75f, 90.0f);
                    pan = fn_1_6078(&boss->pos);
                    HuAudFXPlayVolPan(0x2C7, fn_1_60F4(&boss->pos), pan);
                }
                boss->rot.y += boss->rotSpeed;
                boss->timer++;
            }
            boss->prevMotTime = time;
            break;
        case 13:
            fn_1_5394(obj, 5, 8.0f, 0);
            break;
        case 14:
            fn_1_5394(obj, 6, 8.0f, 0);
            break;
    }
    if (boss->parMdl[0] >= 0) {
        if (doEmit1 != 0) {
            fn_1_6F3C(obj->mdlId[0], "g000m0-itemhook_M", &a);
            fn_1_6F3C(obj->mdlId[0], "g000m0-ns_hed", &b);
            PSVECSubtract(&a, &b, &d);
            ang = 180.0 * (atan2(d.x, d.z) / 3.141592653589793);
            fn_1_87B8(boss->parMdl[0], 1, &a, ang, 750.0f, 50.0f);
        }
        if (fn_1_86FC(boss->parMdl[0]) != 0) {
            boss->parMdl[0] = -1;
        }
    }
    if (boss->parMdl[1] >= 0) {
        if (doEmit2 != 0) {
            fn_1_6F3C(obj->mdlId[0], "g000m0-itemhook_M", &a);
            fn_1_6F3C(obj->mdlId[0], "g000m0-ns_hed", &b);
            PSVECSubtract(&a, &b, &d);
            ang = 180.0 * (atan2(d.x, d.z) / 3.141592653589793);
            fn_1_87B8(boss->parMdl[1], 1, &a, ang, 350.0f, 50.0f);
        }
        if (fn_1_86FC(boss->parMdl[1]) != 0) {
            boss->parMdl[1] = -1;
        }
    }
    fn_1_5E28();
    omSetTra(obj, boss->pos.x, boss->pos.y, boss->pos.z);
    omSetRot(obj, boss->rot.x, boss->rot.y, boss->rot.z);
}


static void fn_1_5394(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M561Boss *boss;

    boss = obj->data;
    if (boss->motNo != motNo) {
        boss->motNo = motNo;
        Hu3DMotionShiftSet(obj->mdlId[0], obj->mtnId[motNo], 0.0f, speed, attr);
        boss->prevMotTime = Hu3DMotionTimeGet(obj->mdlId[0]);
    }
}

static s32 fn_1_5428(void)
{
    s32 lane;

    if (lbl_1_bss_10[0] != 0 && lbl_1_bss_10[1] != 0 && lbl_1_bss_10[2] != 0) {
        return -1;
    }
    do {
        lane = frandmod(3);
    } while (lbl_1_bss_10[lane] != 0);
    return lane;
}

static float fn_1_54BC(s32 from, s32 to, s32 frames)
{
    float diff;
    float res;

    if (from == to) {
        return 0.0f;
    }
    diff = fmod(to - from, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    res = diff / frames;
    return res;
}

static void fn_1_55E0(s32 lane)
{
    M561Player *player;
    s32 i;
    s32 n;

    i = 0;
    n = 0;
    for (; i < 4; i++) {
        player = lbl_1_bss_C8[i]->data;
        if (player->lane == lane) {
            player->waitMax = n * 0x1E;
            player->waitTimer = 0;
            n++;
            player->state = 8;
            player->jumpAngle = 0.0f;
            player->baseY = player->pos.y;
            player->timer = 0;
            player->out = 1;
        }
    }
}

static void fn_1_5684(void)
{
    M561Player *player;
    s32 lane;
    s32 i;
    s32 n;

    for (i = 0; i < 3; i++) {
        if (lbl_1_bss_10[i] == 0) {
            lane = i;
            break;
        }
    }
    i = 0;
    n = 0;
    for (; i < 4; i++) {
        player = lbl_1_bss_C8[i]->data;
        if (player->lane == lane) {
            player->waitMax = n * 0x3C;
            player->waitTimer = 0;
            n++;
            player->state = 10;
            player->jumpAngle = 0.0f;
            player->baseY = player->pos.y;
            player->timer = 0;
        }
    }
    lbl_1_bss_0 = n;
    i = 0;
    n = 0;
    for (; i < 4; i++) {
        player = lbl_1_bss_C8[i]->data;
        if (player->lane == lane) {
            player->jumpDist = fn_1_5918(player->pos.x, player->pos.z, lbl_1_data_3AC[lbl_1_bss_0 - 1][n].x, lbl_1_data_3AC[lbl_1_bss_0 - 1][n].z);
            // ORIGINAL BUG: writes into the shared lane position table lbl_1_data_388 through the target pointer
            player->target->x = lbl_1_data_3AC[lbl_1_bss_0 - 1][n].x;
            player->target->y = 0.0f;
            player->target->z = lbl_1_data_3AC[lbl_1_bss_0 - 1][n].z;
            player->dir.x = player->target->x - player->pos.x;
            player->dir.y = 0.0f;
            player->dir.z = player->target->z - player->pos.z;
            PSVECNormalize(&player->dir, &player->dir);
            player->rot.y = 180.0 * (atan2(player->dir.x, player->dir.z) / 3.141592653589793);
            n++;
        }
    }
}

static float fn_1_5918(float x1, float z1, float x2, float z2)
{
    float dx;
    float dz;
    float dist;

    dx = x1 - x2;
    dz = z1 - z2;
    dist = sqrtf((dx * dx) + (dz * dz));
    return dist;
}

static s32 fn_1_5A88(void)
{
    M561Player *players[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    if (players[0]->state == 7 && players[1]->state == 7 && players[2]->state == 7 && players[3]->state == 7) {
        return 1;
    }
    return 0;
}

static s32 fn_1_5B20(void)
{
    M561Player *players[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_C8[i]->data;
    }
    if (players[0]->out != 0 && players[1]->out != 0 && players[2]->out != 0 && players[3]->out != 0) {
        return 1;
    }
    return 0;
}

static s32 fn_1_5BB8(M561Player *player)
{
    M561Player *other;
    s32 i;

    for (i = 0; i < 4; i++) {
        other = lbl_1_bss_C8[i]->data;
        if (player != other && other->state == 5 && player->lane == other->lane && other->jumpAngle < 90.0f) {
            return 0;
        }
    }
    return 1;
}

static float fn_1_5C48(float from, float to, s32 frames)
{
    float diff;
    float res;

    if (from == to) {
        return 0.0f;
    }
    diff = fmod(to - from, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    res = diff / frames;
    return res;
}

static void fn_1_5D58(s32 *arg)
{
    lbl_1_bss_88 = -1;
}

static void fn_1_5D6C(OMOBJ *obj)
{
    lbl_1_bss_88 = HuAudSStreamPlay(0x3F);
}

static void fn_1_5D9C(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_88, 100);
}

static void fn_1_5DCC(u16 time, u16 mode, float amp, float decay, float speed)
{
    lbl_1_bss_3C = time;
    lbl_1_bss_34 = amp;
    lbl_1_bss_30 = decay;
    lbl_1_bss_28 = speed;
    lbl_1_bss_2C = 90.0f;
    lbl_1_bss_20 = mode;
}

static void fn_1_5E28(void)
{
    lbl_1_bss_24 = 0.0f;
    if (lbl_1_bss_3C > 0) {
        lbl_1_bss_24 = lbl_1_bss_34 * HuSin(lbl_1_bss_2C);
        lbl_1_bss_2C += lbl_1_bss_28;
        lbl_1_bss_34 *= lbl_1_bss_30;
        lbl_1_bss_3C--;
        if (lbl_1_bss_20 == 2) {
            Hu3DCameraPosSet(1, lbl_1_bss_7C.x, lbl_1_bss_7C.y, lbl_1_bss_7C.z, lbl_1_bss_70.x, lbl_1_bss_70.y, lbl_1_bss_70.z, lbl_1_bss_64.x + lbl_1_bss_24, lbl_1_bss_64.y + lbl_1_bss_24, lbl_1_bss_64.z);
        } else if (lbl_1_bss_20 == 1) {
            Hu3DCameraPosSet(1, lbl_1_bss_7C.x, lbl_1_bss_7C.y, lbl_1_bss_7C.z, lbl_1_bss_70.x, lbl_1_bss_70.y, lbl_1_bss_70.z, lbl_1_bss_64.x, lbl_1_bss_64.y + lbl_1_bss_24, lbl_1_bss_64.z);
        }
    }
}

static s16 fn_1_6078(HuVecF *pos)
{
    HuVecF scr;
    s16 pan;

    Hu3D3Dto2D(pos, 1, &scr);
    pan = 32.0f + (64.0f * (scr.x / 576.0f));
    return pan;
}

static s16 fn_1_60F4(HuVecF *pos)
{
    HuVecF scr;
    s16 vol;

    Hu3D3Dto2D(pos, 1, &scr);
    vol = 64.0f + (63.0f * (scr.y / 480.0f));
    return vol;
}

static s16 fn_1_6170(void)
{
    M561Boss *boss;
    s16 pan;

    pan = 0; // ORIGINAL BUG: pan is uninitialized when curLane is not 0..2
    boss = (*lbl_1_bss_C4)->data;
    if (boss->curLane == 0) {
        pan = 0x20;
    }
    else if (boss->curLane == 1) {
        pan = 0x40;
    }
    else if (boss->curLane == 2) {
        pan = 0x60;
    }
    return pan;
}

static void fn_1_61DC(s16 modelId, s16 motId, int lagF)
{
    if (lagF != 0) {
        HuAudFXPlay(0x995);
    }
}

static void fn_1_6210(void)
{
    lbl_1_bss_2D4.prev = NULL;
    lbl_1_bss_2D4.next = NULL;
}

static void fn_1_6234(u16 id, s16 val)
{
    M561Node *node;
    M561Node *head;
    M561Node *old;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M561Node), HU_MEMNUM_OVL);
    node->id = id;
    node->val = val;
    head = &lbl_1_bss_2D4;
    old = head->next;
    head->next = node;
    if (NULL != old) {
        old->prev = node;
    }
    node->prev = head;
    node->next = old;
}

static s16 fn_1_62BC(s16 id)
{
    M561Node *node;
    M561Node *prev;
    M561Node *next;
    s16 val;

    for (node = lbl_1_bss_2D4.next; NULL != node; node = node->next) {
        if (id == node->id) {
            val = node->val;
            prev = node->prev;
            next = node->next;
            prev->next = next;
            if (NULL != next) {
                next->prev = prev;
            }
            HuMemDirectFree(node);
            return val;
        }
    }
    return -1;
}

static void fn_1_6360(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_CC.slot[i].id = 0;
        lbl_1_bss_CC.slot[i].mdl = -1;
    }
}

static s16 fn_1_63B8(u32 id)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (id == lbl_1_bss_CC.slot[i].id) {
            return Hu3DModelLink(lbl_1_bss_CC.slot[i].mdl);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_CC.slot[i].id == 0) {
            lbl_1_bss_CC.slot[i].id = id;
            lbl_1_bss_CC.slot[i].mdl = Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
            return lbl_1_bss_CC.slot[i].mdl;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
}

static void fn_1_64CC(float t, HuVecF *a, HuVecF *b, HuVecF *out)
{
    float ease;

    if (1.0f < t) {
        t = 1.0f;
    }
    ease = HuSin(90.0f * t) * HuSin(90.0f * t);
    out->x = a->x + (ease * (b->x - a->x));
    out->y = a->y + (ease * (b->y - a->y));
    out->z = a->z + (ease * (b->z - a->z));
}

static void fn_1_6628(HuVecF *pos, HuVecF *up, HuVecF *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_2C4 = *pos;
    lbl_1_bss_2AC = *target;
}

static s32 fn_1_66B4(float t, HuVecF *up)
{
    HuVecF pos;
    HuVecF target;
    float ease;
    float ease2;
    float t1;
    float t2;

    t1 = t;
    if (1.0f < t1) {
        t1 = 1.0f;
    }
    ease = HuSin(90.0f * t1) * HuSin(90.0f * t1);
    pos.x = lbl_1_bss_2C4.x + (ease * (lbl_1_bss_2B8.x - lbl_1_bss_2C4.x));
    pos.y = lbl_1_bss_2C4.y + (ease * (lbl_1_bss_2B8.y - lbl_1_bss_2C4.y));
    pos.z = lbl_1_bss_2C4.z + (ease * (lbl_1_bss_2B8.z - lbl_1_bss_2C4.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
    target.x = lbl_1_bss_2AC.x + (ease2 * (lbl_1_bss_2A0.x - lbl_1_bss_2AC.x));
    target.y = lbl_1_bss_2AC.y + (ease2 * (lbl_1_bss_2A0.y - lbl_1_bss_2AC.y));
    target.z = lbl_1_bss_2AC.z + (ease2 * (lbl_1_bss_2A0.z - lbl_1_bss_2AC.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_1D0 = 1;
    return 0;
}

static s32 fn_1_69E8(float t, HuVecF *up)
{
    HuVecF pos;
    HuVecF target;
    float ease;
    float ease2;
    float t1;
    float t2;
    s32 i;

    for (i = 0; i < 4; i++) {
        t1 = t;
        if (1.0f < t1) {
            t1 = 1.0f;
        }
        ease = HuSin(90.0f * t1) * HuSin(90.0f * t1);
        pos.x = lbl_1_bss_270[i].x + (ease * (lbl_1_bss_240[i].x - lbl_1_bss_270[i].x));
        pos.y = lbl_1_bss_270[i].y + (ease * (lbl_1_bss_240[i].y - lbl_1_bss_270[i].y));
        pos.z = lbl_1_bss_270[i].z + (ease * (lbl_1_bss_240[i].z - lbl_1_bss_270[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
        target.x = lbl_1_bss_210[i].x + (ease2 * (lbl_1_bss_1E0[i].x - lbl_1_bss_210[i].x));
        target.y = lbl_1_bss_210[i].y + (ease2 * (lbl_1_bss_1E0[i].y - lbl_1_bss_210[i].y));
        target.z = lbl_1_bss_210[i].z + (ease2 * (lbl_1_bss_1E0[i].z - lbl_1_bss_210[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_1D0 = 1;
    return 0;
}

static float fn_1_6DCC(float from, float to, float rate)
{
    float diff;
    float res;

    diff = fmod(to - from, 360.0);
    if (0.0f > diff) {
        diff += 360.0f;
    }
    if (180.0f < diff) {
        diff -= 360.0f;
    }
    res = fmod(from + (diff * rate), 360.0);
    if (0.0f > res) {
        res += 360.0f;
    }
    return res;
}

static void fn_1_6ED0(s32 fade)
{
    if (lbl_1_bss_1D4[0] >= 0) {
        if (fade < 0) {
            fade = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_1D4[0], fade);
    }
    lbl_1_bss_1D4[0] = -1;
}


static s32 fn_1_6F94(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

static s32 fn_1_6FD0(HuVecF *a, HuVecF *b, float ra, float rb)
{
    if (((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z)) < ((ra + rb) * (ra + rb))) {
        return 1;
    }
    return 0;
}

static s32 fn_1_7030(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.x / 576.0f) * (max - min));
    return res;
}

static s32 fn_1_70F4(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.y / 480.0f) * (max - min));
    return res;
}

static void fn_1_71B8(HU3DMODEL *model, M561ParHook *par, Mtx mtx)
{
    M561Par *p;
    GXColor *col;
    M561Player *player;
    float t;
    float alpha;
    float scl;
    float clamped;
    s16 i;
    s16 j;

    p = par->par;
    col = par->color;
    par->liveCnt = 0;
    for (i = 0; i < par->maxCnt; i++, p++, col++) {
        if (p->idx >= 0) {
            p->dist += p->speed;
            if (p->maxDist < p->dist) {
                p->idx = -1;
            }
            else {
                par->liveCnt++;
                if (NULL != par->posRef) {
                    p->origin = *par->posRef;
                }
                if (NULL != par->rotRef) {
                    p->angle = *par->rotRef;
                }
                p->pos.x = p->origin.x + (p->dist * HuSin(p->angle + p->angleOfs));
                p->pos.y += 0.03f * (p->targetY - p->pos.y);
                p->pos.z = p->origin.z + (p->dist * HuCos(p->angle + p->angleOfs));
                t = p->dist / p->maxDist;
                alpha = 128.0 * HuCos(90.0f * t);
                if (255.0f < alpha) {
                    clamped = 255.0f;
                }
                else {
                    clamped = alpha;
                }
                col->a = clamped;
                p->frame = par->frameCnt * t;
                if (par->frameCnt <= p->frame) {
                    p->frame = par->frameCnt - 1;
                }
                t *= 2.0f;
                if (1.5f < t) {
                    t = 1.5f;
                }
                p->scale = 1.5 + (3.0 * HuSin(10.0f + (100.0f * t)));
                scl = 40.0f * p->scale;
                for (j = 0; j < 4; j++) {
                    player = lbl_1_bss_C8[j]->data;
                }
            }
        }
    }
}

static void fn_1_7568(float *src, float *dst)
{
    dst[0] = src[0];
    dst[4] = src[1];
    dst[8] = src[2];
    dst[1] = src[4];
    dst[5] = src[5];
    dst[9] = src[6];
    dst[2] = src[8];
    dst[6] = src[9];
    dst[10] = src[10];
    dst[3] = 0.0f;
    dst[7] = 0.0f;
    dst[11] = 0.0f;
}

static void fn_1_75E4(HuVecF *src, HuVecF *dst, s16 count, float scale)
{
    s16 i;

    for (i = 0; i < count; i++, src++, dst++) {
        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
}

static void fn_1_7640(float *out, float (*tbl)[2], s16 idx, float du, float dv)
{
    out[0] = tbl[idx][0];
    out[1] = tbl[idx][1];
    out[2] = du + tbl[idx][0];
    out[3] = tbl[idx][1];
    out[4] = du + tbl[idx][0];
    out[5] = dv + tbl[idx][1];
    out[6] = tbl[idx][0];
    out[7] = dv + tbl[idx][1];
}

static void fn_1_76E4(HU3DMODEL *model, Mtx *mtx)
{
    s16 bmpFmt;
    M561ParFunc func;
    Mtx mtxIn;
    ROMtx roMtx;
    Mtx mtxRot;
    Mtx mtxCat;
    HuVecF base[4];
    HuVecF scaled[4];
    HuVecF rotated[4];
    M561ParHook *par;
    M561Par *p;
    HuVecF *vtx;
    float *uv;
    s16 i;

    par = model->hookData;
    if (par->kill == 0 || par->liveCnt != 0) {
        GXLoadPosMtxImm(*mtx, 0);
        GXSetNumTevStages(1);
        GXSetNumTexGens(1);
        GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        bmpFmt = par->anim->bmp->dataFmt & 0xF;
        if (bmpFmt == 8 || bmpFmt == 7) {
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXA, GX_CC_RASC, GX_CC_ZERO);
        } else {
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_RASC, GX_CC_ZERO);
        }
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
        if (model->attr & 2) {
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
        } else {
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
        }
        HuSprTexLoad(par->anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetZCompLoc(GX_FALSE);
        switch (par->blend) {
            case 0:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
                break;
            case 1:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
                break;
            case 2:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_ZERO, GX_BL_INVDSTCLR, GX_LO_NOOP);
                break;
        }
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        GXSetArray(GX_VA_POS, par->vtx, sizeof(HuVecF));
        GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetArray(GX_VA_CLR0, par->color, sizeof(GXColor));
        GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        GXSetArray(GX_VA_TEX0, par->uv, 8);
        mtxIn[0][0] = (*mtx)[0][0];
        mtxIn[1][0] = (*mtx)[0][1];
        mtxIn[2][0] = (*mtx)[0][2];
        mtxIn[0][1] = (*mtx)[1][0];
        mtxIn[1][1] = (*mtx)[1][1];
        mtxIn[2][1] = (*mtx)[1][2];
        mtxIn[0][2] = (*mtx)[2][0];
        mtxIn[1][2] = (*mtx)[2][1];
        mtxIn[2][2] = (*mtx)[2][2];
        mtxIn[0][3] = 0.0f;
        mtxIn[1][3] = 0.0f;
        mtxIn[2][3] = 0.0f;
        PSMTXReorder(mtxIn, roMtx);
        if (omPauseChk() == 0 && par->func != 0) {
            func = par->func;
            func(model, par, *mtx);
        }
        p = par->par;
        vtx = par->vtx;
        uv = par->uv;
        PSMTXROMultVecArray(roMtx, par->corner, base, 4);
        for (i = 0; i < par->maxCnt; i++, p++, uv += 8) {
            if (p->idx < 0) {
                vtx->x = vtx->y = vtx->z = 0.0f;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0.0f;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0.0f;
                vtx++;
                vtx->x = vtx->y = vtx->z = 0.0f;
                vtx++;
            } else {
                if (p->zRot == 0.0f) {
                    fn_1_75E4(base, scaled, 4, p->scale);
                    PSVECAdd(&scaled[0], &p->pos, vtx++);
                    PSVECAdd(&scaled[1], &p->pos, vtx++);
                    PSVECAdd(&scaled[2], &p->pos, vtx++);
                    PSVECAdd(&scaled[3], &p->pos, vtx++);
                } else {
                    fn_1_75E4(par->corner, scaled, 4, p->scale);
                    PSMTXRotRad(mtxRot, 'Z', 0.017453292f * p->zRot);
                    PSMTXConcat(mtxIn, mtxRot, mtxCat);
                    PSMTXMultVecArray(mtxCat, scaled, rotated, 4);
                    PSVECAdd(&rotated[0], &p->pos, vtx++);
                    PSVECAdd(&rotated[1], &p->pos, vtx++);
                    PSVECAdd(&rotated[2], &p->pos, vtx++);
                    PSVECAdd(&rotated[3], &p->pos, vtx++);
                }
                if (p->frame != -1) {
                    fn_1_7640(uv, (float (*)[2])par->uvTbl, p->frame, par->uStep, par->vStep);
                }
            }
        }
        DCFlushRangeNoSync(par->vtx, par->maxCnt * sizeof(HuVecF) * 4);
        DCFlushRangeNoSync(par->uv, par->maxCnt * 8 * 4);
        GXCallDisplayList(par->dl, par->dlSize);
    }
}

static void fn_1_7E2C(float *uvTbl, s16 count, s16 cols, float du, float dv)
{
    s16 i;
    s16 cx;
    s16 cy;

    for (i = 0; i < count; i++, uvTbl += 2) {
        cx = i % cols;
        cy = i / cols;
        uvTbl[0] = cx * du;
        uvTbl[1] = cy * dv;
    }
}

static s16 fn_1_7EF8(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH)
{
    HU3DMODEL *model;
    M561ParHook *par;
    HU3DMODELID mdl;
    M561Par *p;
    HuVecF *vtx;
    GXColor *col;
    float *uv;
    float *uvTbl;
    void *dl;
    s16 i;
    s16 cols;
    s16 rows;
    s16 frames;
    s16 cx;
    s16 cy;
    s16 k;

    mdl = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_76E4);
    model = &Hu3DData[mdl];
    model->hookData = HuMemDirectMallocNum(HEAP_MODEL, sizeof(M561ParHook), model->mallocNo);
    par = model->hookData;
    anim->useNum++;
    par->anim = anim;
    par->posRef = (HuVecF *)posRef;
    par->rotRef = (float *)rotRef;
    par->maxCnt = maxCnt;
    par->blend = 0;
    par->func = NULL;
    par->liveCnt = maxCnt;
    par->kill = 0;
    par->par = HuMemDirectMallocNum(HEAP_MODEL, maxCnt << 6, model->mallocNo);
    p = par->par;
    for (i = 0; i < maxCnt; i++, p++) {
        p->idx = -1;
        p->frame = -1;
    }
    par->vtx = HuMemDirectMallocNum(HEAP_MODEL, maxCnt * 0xC * 4, model->mallocNo);
    vtx = par->vtx;
    for (i = 0; i < maxCnt * 4; i++, vtx++) {
        vtx->x = 0.0f;
        vtx->y = 0.0f;
        vtx->z = 0.0f;
    }
    par->color = HuMemDirectMallocNum(HEAP_MODEL, maxCnt * 4, model->mallocNo);
    col = par->color;
    for (i = 0; i < maxCnt; i++, col++) {
        col->r = 0xFF;
        col->g = 0xFF;
        col->b = 0xFF;
        col->a = 0xFF;
    }
    par->uv = HuMemDirectMallocNum(HEAP_MODEL, maxCnt * 8 * 4, model->mallocNo);
    uv = par->uv;
    for (i = 0; i < maxCnt; i++) {
        uv[0] = 0.0f;
        uv[1] = 0.0f;
        uv += 2;
        uv[0] = 1.0f;
        uv[1] = 0.0f;
        uv += 2;
        uv[0] = 1.0f;
        uv[1] = 1.0f;
        uv += 2;
        uv[0] = 0.0f;
        uv[1] = 1.0f;
        uv += 2;
    }
    if (cellW != 0 || cellH != 0) {
        cols = anim->bmp->sizeX / cellW;
        rows = anim->bmp->sizeY / cellH;
        par->frameCnt = cols * rows;
        par->uStep = 1.0f / cols;
        par->vStep = 1.0f / rows;
    } else {
        cols = 1;
        par->frameCnt = 1;
        par->uStep = 1.0f;
        par->vStep = 1.0f;
    }
    par->uvTbl = HuMemDirectMallocNum(HEAP_MODEL, par->frameCnt * 8, model->mallocNo);
    fn_1_7E2C(par->uvTbl, par->frameCnt, cols, par->uStep, par->vStep);
    par->corner[0].x = par->corner[3].x = par->corner[2].y = par->corner[3].y = -size;
    par->corner[0].y = par->corner[1].y = size;
    par->corner[1].x = par->corner[2].x = size;
    par->corner[0].z = par->corner[1].z = par->corner[2].z = par->corner[3].z = 0.0f;
    dl = HuMemDirectMallocNum(HEAP_MODEL, 0x20000, model->mallocNo);
    GXBeginDisplayList(dl, 0x20000);
    GXBegin(GX_QUADS, GX_VTXFMT0, maxCnt * 4);
    for (i = 0; i < maxCnt; i++) {
        GXPosition1x16(i * 4);
        GXColor1x16(i);
        GXTexCoord1x16(i * 4);
        GXPosition1x16((i * 4) + 1);
        GXColor1x16(i);
        GXTexCoord1x16((i * 4) + 1);
        GXPosition1x16((i * 4) + 2);
        GXColor1x16(i);
        GXTexCoord1x16((i * 4) + 2);
        GXPosition1x16((i * 4) + 3);
        GXColor1x16(i);
        GXTexCoord1x16((i * 4) + 3);
    }
    GXEnd();
    par->dlSize = GXEndDisplayList();
    DCFlushRangeNoSync(dl, par->dlSize);
    par->dl = HuMemDirectMallocNum(HEAP_MODEL, par->dlSize, model->mallocNo);
    memcpy(par->dl, dl, par->dlSize);
    DCFlushRangeNoSync(par->dl, par->dlSize);
    HuMemDirectFree(dl);
    return mdl;
}







// @@NEXT@@

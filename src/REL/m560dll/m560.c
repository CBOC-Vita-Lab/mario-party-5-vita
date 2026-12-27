#include "REL/m560dll.h"

#include "math.h"

typedef struct M560Node_s {
    u16 id;
    s16 val;
    struct M560Node_s *prev;
    struct M560Node_s *next;
} M560Node;

typedef struct M560ModelSlot_s {
    u32 id;
    s16 mdl;
} M560ModelSlot;

// symbol size is 0x104: 4 unreferenced bytes at the end
typedef struct M560ModelCache_s {
    M560ModelSlot slot[0x20];
    s32 pad;
} M560ModelCache;

// symbol size is 0x10: 4 unreferenced bytes at the end
typedef struct M560NodeHead_s {
    u16 id;
    s16 val;
    struct M560Node_s *prev;
    struct M560Node_s *next;
    s32 pad;
} M560NodeHead;

// One particle (size 0x40)
typedef struct M560Par_s {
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
} M560Par;

typedef struct M560ParHook_s M560ParHook;
typedef void (*M560ParFunc)(HU3DMODEL *model, M560ParHook *par, Mtx mtx);

// Custom billboard particle system hook data (size 0x6C)
struct M560ParHook_s {
    /* 0x00 */ M560ParFunc func;
    /* 0x04 */ ANIMDATA *anim;
    /* 0x08 */ HuVecF *posRef;
    /* 0x0C */ float *rotRef;
    /* 0x10 */ M560Par *par;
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

void ObjectSetup(void);
static void fn_1_4B0(OMOBJ *obj);
static void fn_1_9F8(OMOBJ *obj);
static void fn_1_FE4(OMOBJ *obj);
static s32 fn_1_12B4(M560Player *player);
static u16 fn_1_143C(M560Player *player);
static void fn_1_14E4(void);
static void fn_1_15D8(M560Player *player, s32 arg1);
static void fn_1_1768(M560Player *player);
static void fn_1_1808(s16 mode, s16 frameNo);
static void fn_1_18F8(s16 mode, s16 frameNo);
static void fn_1_1B88(s16 mode, s16 frameNo);
static void fn_1_1C64(s16 mode, s16 frameNo);
static void fn_1_1D00(s16 mode, s16 frameNo);
static void fn_1_1E30(s16 mode, s16 frameNo);
static void fn_1_1F38(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static s32 fn_1_1FE4(void);
static s32 fn_1_2054(void);
static void fn_1_20F4(void);
static void fn_1_20F8(void);
static void fn_1_24B8(OMOBJ *obj);
static void fn_1_268C(OMOBJ *obj);
static void fn_1_3468(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static void fn_1_354C(OMOBJ *obj);
static void fn_1_381C(s32 *arg);
static void fn_1_3830(void);
static void fn_1_3860(void);
static void fn_1_3890(u16 time, float amp, float decay, float speed, s32 mode);
static void fn_1_38EC(void);
static s16 fn_1_3A58(HuVecF *pos);
static s16 fn_1_3AD4(HuVecF *pos);
static s16 fn_1_3B50(void);
static void fn_1_4C34(HU3DMODEL *model, M560ParHook *par, Mtx mtx);
static s16 fn_1_5A9C(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH);
static void fn_1_5288(HU3DMODEL *model, Mtx *mtx);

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

HuVecF lbl_1_data_0 = { 0.0f, 10000.0f, 10000.0f };
HuVecF lbl_1_data_C = { 0.0f, 0.0f, 0.0f };
GXColor lbl_1_data_18 = { 0xFF, 0xFF, 0xFF, 0xFF };
s32 lbl_1_data_1C = -1;
u32 lbl_1_data_20[8] = {
    0x8C0000, 0x8C0019, 0x8700BB, 0x8C0086, 0x8C0001, 0x8C002C, 0x8C0091, 0x8C0020,
};
s32 lbl_1_data_40[9] = {
    0x730010, 0x730011, 0x730012, 0x730013, 0x730014, 0x730015, 0x730016, 0x730017, 0x730018,
};
s32 lbl_1_data_64[7] = { 0x730006, 0x730007, 0x730008, 0x730009, 0x73000A, 0x73000B, 0 };
OMCAMERAVIEW lbl_1_data_80 = { { 0.0f, 150.0f, -1544.0f }, { -10.1f, 0.0f, 0.0f }, 1070.0f };
OMCAMERAVIEW lbl_1_data_9C = { { 0.0f, 334.7f, 0.0f }, { -5.4f, 0.0f, 0.0f }, 1174.0f };
OMCAMERAVIEW lbl_1_data_B8 = { { 553.4f, 334.7f, -2.2f }, { -13.1f, 0.0f, 0.0f }, 2294.0f };
HuVecF lbl_1_data_D4[4] = {
    { -400.0f, 20.0f, 0.0f },
    { -150.0f, 20.0f, 0.0f },
    { 150.0f, 20.0f, 0.0f },
    { 400.0f, 20.0f, 0.0f },
};
HuVecF lbl_1_data_104[4] = {
    { 1000.0f, 40.0f, 230.0f },
    { 1150.0f, 40.0f, 230.0f },
    { 1300.0f, 40.0f, 230.0f },
    { 1450.0f, 40.0f, 230.0f },
};
HuVecF lbl_1_data_134 = { 0.0f, 0.0f, -1400.0f };
HuVecF lbl_1_data_140 = { 0.0f, 5000.0f, 1.0f };
HuVecF lbl_1_data_14C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_158 = { 0.0f, 0.0f, 0.0f };
s32 lbl_1_data_164[7] = { 0x40, 0x20, 0x800, 0x400, 0x100, 0x200, 0x10 };
MGSEQ_PARAM lbl_1_data_180 = {
    0,
    0,
    fn_1_1808,
    fn_1_18F8,
    NULL,
    fn_1_1B88,
    fn_1_1C64,
    fn_1_1D00,
    fn_1_1E30,
    NULL,
    NULL,
};
s32 lbl_1_data_1A8[4] = { 0x984, 0x985, 0x986, 0x987 };
s32 lbl_1_data_1B8[4] = { 0x988, 0x989, 0x98A, 0x98B };
s32 lbl_1_data_1C8[4] = { 0x98C, 0x98D, 0x98E, 0x98F };
s32 lbl_1_data_1D8[4] = { 0x990, 0x991, 0x992, 0x993 };

M560NodeHead lbl_1_bss_510;
OMOBJMAN *lbl_1_bss_50C;
HuVecF lbl_1_bss_500;
HuVecF lbl_1_bss_4F4;
HuVecF lbl_1_bss_4E8;
HuVecF lbl_1_bss_4DC;
HuVecF lbl_1_bss_4AC[4];
HuVecF lbl_1_bss_47C[4];
HuVecF lbl_1_bss_44C[4];
HuVecF lbl_1_bss_41C[4];
s32 lbl_1_bss_410[3];
s32 lbl_1_bss_40C;
M560ModelCache lbl_1_bss_308;
OMOBJ **lbl_1_bss_304;
OMOBJ **lbl_1_bss_300;
OMOBJ *lbl_1_bss_2FC;
HU3DMODELID lbl_1_bss_4E[0x157]; // only the first 4 entries are used (symbol size is 0x2AE)
s16 lbl_1_bss_4C;
s32 lbl_1_bss_2C[8];
s32 lbl_1_bss_28;
s32 lbl_1_bss_24;
s32 lbl_1_bss_20;
float lbl_1_bss_1C; // unreferenced (symbol lbl_1_bss_18 is 8 bytes)
float lbl_1_bss_18;
float lbl_1_bss_14;
float lbl_1_bss_10;
s32 lbl_1_bss_C;
float lbl_1_bss_8;
float lbl_1_bss_4;
ANIMDATA *lbl_1_bss_0;

void fn_1_49B8(s16 mdl, char *name, HuVecF *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdl, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

M560Par *fn_1_60F4(s16 mdl, HuVecF *pos, GXColor *color, float speed, float zRot)
{
    HU3DMODEL *model;
    M560ParHook *par;
    M560Par *p;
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

void fn_1_61FC(s16 mdl, M560ParFunc func)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M560ParHook *par = model->hookData;

    par->func = func;
}

void fn_1_6234(s16 mdl, u8 blend)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    ((M560ParHook *)model->hookData)->blend = blend;
}

void fn_1_6264(s16 mdl)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M560ParHook *par = model->hookData;

    par->kill = 1;
}

s32 fn_1_62A0(s16 mdl)
{
    HU3DMODEL *model;
    M560ParHook *par;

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

void fn_1_635C(s16 mdl, s16 count, HuVecF *pos, float angle, float maxDist, float targetY)
{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    M560Par *p;
    s16 i;

    for (i = 0; i < count; i++) {
        p = fn_1_60F4(mdl, pos, &color, 0.0f, 0.0f);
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

s16 fn_1_65BC(s32 posRef, s32 rotRef, s16 maxCnt)
{
    s16 mdl;

    mdl = fn_1_5A9C(lbl_1_bss_0, posRef, rotRef, maxCnt, 40.0f, 0x40, 0x40);
    fn_1_61FC(mdl, fn_1_4C34);
    fn_1_6234(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    return mdl;
}

// NONMATCHING: one address-load placement differs (99%)
void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;

    OSReport("******* M560 ObjectSetup *********\n");
    lbl_1_bss_50C = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_50C);
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 20.0f, 50000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSet(&lbl_1_data_80);
    lbl_1_bss_2FC = omAddObjEx(lbl_1_bss_50C, 0x7FDA, 0, 0, -1, omOutView);
    lbl_1_bss_2FC->work[0] = 1;
    lbl_1_bss_4C = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_4C, &lbl_1_data_0, &lbl_1_data_C);
    Hu3DGLightStaticSet(lbl_1_bss_4C, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_4C);
    Hu3DGLightColorSet(lbl_1_bss_4C, lbl_1_data_18.r, lbl_1_data_18.g, lbl_1_data_18.b, lbl_1_data_18.a);
    Hu3DShadowCreate(45.0f, 2000.0f, 25000.0f);
    Hu3DShadowPosSet(&lbl_1_data_140, &lbl_1_data_14C, &lbl_1_data_158);
    Hu3DShadowTPLvlSet(0.3f);
    omMakeGroupEx(lbl_1_bss_50C, 0, 4);
    lbl_1_bss_304 = omGetGroupMemberListEx(lbl_1_bss_50C, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_50C, 0x64, 1, 8, 0, fn_1_4B0);
        lbl_1_bss_304[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M560Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    omMakeGroupEx(lbl_1_bss_50C, 2, 1);
    lbl_1_bss_300 = omGetGroupMemberListEx(lbl_1_bss_50C, 2);
    obj = omAddObjEx(lbl_1_bss_50C, 0x66, 1, 9, 2, fn_1_24B8);
    *lbl_1_bss_300 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M560Boss), HU_MEMNUM_OVL);
    lbl_1_bss_0 = HuSprAnimRead(HuDataReadNum(0x730019, HU_MEMNUM_OVL));
    HuSprAnimLock(lbl_1_bss_0);
    fn_1_14E4();
    lbl_1_bss_28 = 0;
    fn_1_381C(&lbl_1_bss_28);
    fn_1_668C();
    fn_1_7008();
    MgSeqCreatePrio(&lbl_1_data_180, 1000);
}

static void fn_1_4B0(OMOBJ *obj)
{
    M560Player *player;
    s32 i;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    float x;
    float y;
    float z;

    player = obj->data;
    player->no = obj->work[0];
    player->charNo = GwPlayerConf[player->no].charNo;
    player->padNo = GwPlayerConf[player->no].padNo;
    player->state = 0;
    player->timer = 0;
    *obj->mdlId = CharModelCreate(player->charNo, 2);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_20[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    player->motNo = 1;
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    Hu3DMotionSet(*obj->mdlId, obj->mtnId[1]);
    Hu3DModelShadowSet(*obj->mdlId);
    player->itemIdx = -1;
    player->hitCnt = 0;
    player->itemIdx = lbl_1_bss_2C[0];
    player->unk20 = 0;
    player->done = 0;
    player->hit = 0;
    player->aiTimer = 0;
    player->dif = GwPlayerConf[player->no].dif;
    switch (player->dif) {
        case 0:
            player->aiRange = 5;
            w0 = frandmod(5) + 0x23;
            player->aiWait = w0;
            break;
        case 1:
            player->aiRange = 8;
            w1 = frandmod(5) + 0x23;
            player->aiWait = w1;
            break;
        case 2:
            player->aiRange = 0xF;
            w2 = frandmod(5) + 0x19;
            player->aiWait = w2;
            break;
        case 3:
            player->aiRange = 0x14;
            w3 = frandmod(5) + 0x14;
            player->aiWait = w3;
            break;
    }
    player->rot.x = player->rot.y = player->rot.z = 0.0f;
    z = lbl_1_data_D4[player->no].z;
    y = lbl_1_data_D4[player->no].y;
    x = lbl_1_data_D4[player->no].x;
    player->pos.x = x;
    player->pos.y = y;
    player->pos.z = z;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    player->mdlBase = Hu3DModelCreate(HuDataSelHeapReadNum(0x730003, HU_MEMNUM_OVL, HEAP_MODEL));
    player->mdlLamp = Hu3DModelCreate(HuDataSelHeapReadNum(0x730004, HU_MEMNUM_OVL, HEAP_MODEL));
    player->mdlHook = Hu3DModelCreate(HuDataSelHeapReadNum(0x730005, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(player->mdlBase, 1);
    Hu3DModelAttrSet(player->mdlBase, 0x40000002);
    Hu3DModelAttrSet(player->mdlLamp, 1);
    Hu3DModelAttrSet(player->mdlLamp, 0x40000002);
    Hu3DModelAttrSet(player->mdlHook, 1);
    Hu3DModelAttrSet(player->mdlHook, 0x40000002);
    player->mdlFx[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x73000C, HU_MEMNUM_OVL, HEAP_MODEL));
    player->mdlFx[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x73000D, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DMotionTimeSet(player->mdlFx[0], 0.0f);
    Hu3DMotionTimeSet(player->mdlFx[1], 0.0f);
    Hu3DModelAttrSet(player->mdlFx[0], 1);
    Hu3DModelAttrSet(player->mdlFx[0], 0x40000002);
    Hu3DModelAttrSet(player->mdlFx[1], 1);
    Hu3DModelAttrSet(player->mdlFx[1], 0x40000002);
    Hu3DModelHookSet(player->mdlBase, "itemhook2", player->mdlHook);
    Hu3DModelPosSet(player->mdlBase, lbl_1_data_D4[player->no].x, 0.0f, lbl_1_data_D4[player->no].z);
    Hu3DModelHookSet(player->mdlHook, "itemhook_lamp", player->mdlLamp);
    for (i = 0; i < 7; i++) {
        player->mdlItem[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_64[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(player->mdlItem[i], 1);
    }
    Hu3DModelAttrReset(player->mdlBase, 1);
    Hu3DModelAttrReset(player->mdlLamp, 1);
    Hu3DModelAttrReset(player->mdlHook, 1);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_9F8;
}

// NONMATCHING: constant load order in pan expression (97%)
static void fn_1_9F8(OMOBJ *obj)
{
    HuVecF scr;
    M560Player *player;
    M560Boss *boss;
    s32 res;
    s16 pan0;
    s16 pan1;
    s16 pan2;

    player = obj->data;
    boss = (*lbl_1_bss_300)->data;
    player->prevPos = player->pos;
    switch (player->state) {
        case 1:
            if (boss->state == 1 || boss->state == 4) {
                res = fn_1_12B4(player);
                if (res == 1) {
                    Hu3DModelHookObjReset(player->mdlHook, "itemhook_fx");
                    Hu3DModelAttrSet(player->mdlFx[1], 0x40000002);
                    Hu3DModelAttrSet(player->mdlFx[1], 1);
                    Hu3DMotionTimeSet(player->mdlFx[1], 0.0f);
                    Hu3DMotionSpeedSet(player->mdlFx[1], 0.0f);
                    Hu3DModelAttrReset(player->mdlFx[0], 0x40000002);
                    Hu3DModelAttrReset(player->mdlFx[0], 1);
                    Hu3DMotionTimeSet(player->mdlFx[0], 0.0f);
                    Hu3DMotionSpeedSet(player->mdlFx[0], 1.0f);
                    Hu3DMotionCalc(player->mdlFx[0]);
                    Hu3DModelHookSet(player->mdlHook, "itemhook_fx", player->mdlFx[0]);
                    fn_1_15D8(player, 1);
                    HuAudFXPlay(lbl_1_data_1B8[player->no]);
                }
                else if (res == 2) {
                    omVibrate(player->no, 0x14, 4, 2);
                    Hu3DModelHookObjReset(player->mdlHook, "itemhook_fx");
                    Hu3DModelAttrSet(player->mdlFx[0], 0x40000002);
                    Hu3DModelAttrSet(player->mdlFx[0], 1);
                    Hu3DMotionTimeSet(player->mdlFx[0], 0.0f);
                    Hu3DMotionSpeedSet(player->mdlFx[0], 0.0f);
                    Hu3DModelAttrReset(player->mdlFx[1], 1);
                    Hu3DModelAttrReset(player->mdlFx[1], 0x40000002);
                    Hu3DMotionTimeSet(player->mdlFx[1], 0.0f);
                    Hu3DMotionSpeedSet(player->mdlFx[1], 1.0f);
                    Hu3DMotionCalc(player->mdlFx[1]);
                    Hu3DModelHookSet(player->mdlHook, "itemhook_fx", player->mdlFx[1]);
                    fn_1_15D8(player, 0);
                    player->state = 2;
                    player->timer = 0;
                    HuAudFXPlay(lbl_1_data_1C8[player->no]);
                }
            }
            break;
        case 2:
            if (player->timer > 0x1E) {
                player->timer = 0;
                player->state = 1;
            }
            else {
                player->timer++;
            }
            break;
        case 4:
            if (player->timer > 0xF) {
                player->timer = 0;
                player->state = 5;
            }
            else {
                player->timer++;
            }
            break;
        case 5:
            fn_1_1F38(obj, 5, 8.0f, 0x40000001);
            if (player->pos.z > 150.0f) {
                player->state = 6;
                player->rot.y = 90.0f;
            }
            else {
                player->pos.z += 5.0f;
                player->pos.y = 20.0f - (0.1875f * player->pos.z);
            }
            break;
        case 6:
            if (player->pos.x > 700.0f) {
                player->pos.x = lbl_1_data_104[lbl_1_bss_28].x;
                player->pos.y = lbl_1_data_104[lbl_1_bss_28].y;
                player->pos.z = lbl_1_data_104[lbl_1_bss_28].z;
                player->rot.y = 0.0f;
                lbl_1_bss_28++;
                player->state = 7;
                fn_1_1F38(obj, 0, 8.0f, 0x40000001);
            }
            else {
                player->pos.x += 10.0f;
            }
            break;
        case 8:
            if (player->timer < 0xF) {
                fn_1_FE4(obj);
            }
            fn_1_1F38(obj, 7, 8.0f, 0);
            if (player->timer > 0x2D) {
                player->state = 9;
                player->timer = 0;
            }
            else {
                player->timer++;
            }
            break;
        case 9:
            fn_1_1F38(obj, 0, 8.0f, 0x40000001);
            if (player->timer == 0) {
                Hu3DMotionOverlaySet(*obj->mdlId, obj->mtnId[6]);
            }
            player->timer++;
            break;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    if (player->state == 5 || player->state == 5) {
        fn_1_354C(obj);
    }
    Hu3D3Dto2D(&player->pos, 1, &scr);
    pan0 = 32.0f + ((scr.x / 576.0f) * 64.0f);
    pan1 = pan0;
    pan2 = pan1;
    CharModelVoicePanSet(player->charNo, pan2);
}

static void fn_1_FE4(OMOBJ *obj)
{
    M560Player *player;
    s32 darken;
    char **eyes;
    HSFDATA *hsf;
    u32 j;
    HU3DMODEL *model;
    s32 i;
    HSFMATERIAL *mat;
    HSFATTRIBUTE *attr;

    player = obj->data;
    darken = 1;
    model = &Hu3DData[*obj->mdlId];
    hsf = model->hsf;
    mat = hsf->material;
    if (player->charNo == 3) {
        for (i = 0; i < model->hsf->materialNum; i++, mat++) {
            if (i != 1 && i != 2) {
                mat->color[0] *= 0.9f;
                mat->color[1] *= 0.9f;
                mat->color[2] *= 0.9f;
            }
        }
        return;
    }
    eyes = CharModelEyeBmpGet(player->charNo, 2);
    for (i = 0; i < hsf->materialNum; i++, mat++) {
        darken = 1;
        for (j = 0; j < mat->attrNum; j++) {
            attr = &hsf->attribute[mat->attr[j]];
            if (strcmp(eyes[0], attr->bitmap->name) == 0 || strcmp(eyes[1], attr->bitmap->name) == 0) {
                darken = 0;
            }
        }
        if (darken != 0) {
            mat->color[0] *= 0.9f;
            mat->color[1] *= 0.9f;
            mat->color[2] *= 0.9f;
        }
    }
}

static s32 fn_1_12B4(M560Player *player)
{
    s32 res;
    u16 btn;
    u16 mask;

    res = 0;
    if (GwPlayerConf[player->no].type != 0) {
        btn = fn_1_143C(player);
    }
    else {
        btn = HuPadBtnDown[player->padNo] & 0xF60;
    }
    mask = lbl_1_data_164[lbl_1_bss_2C[player->hitCnt]];
    if (btn != 0) {
        player->motNo = 2;
        Hu3DModelAttrReset(*lbl_1_bss_304[player->no]->mdlId, 0x40000002);
        CharMotionShiftSet(player->charNo, lbl_1_bss_304[player->no]->mtnId[player->motNo], 0.0f, 4.0f, 0);
        res = 2;
    }
    if ((btn & mask) != 0 && (btn & ~mask) == 0) {
        res = 1;
    }
    return res;
}

static u16 fn_1_143C(M560Player *player)
{
    u16 btn;

    if (player->aiTimer > player->aiWait) {
        player->aiTimer = 0;
        if (frandmod(player->aiRange) == 0) {
            btn = 0x10;
        }
        else {
            btn = lbl_1_data_164[lbl_1_bss_2C[player->hitCnt]];
        }
    }
    else {
        player->aiTimer++;
        btn = 0;
    }
    return btn;
}

static void fn_1_14E4(void)
{
    s32 i;
    s32 cnt;
    s32 j;

    for (i = 0; i < 8;) {
        lbl_1_bss_2C[i] = frandmod(6);
        if (i > 0 && lbl_1_bss_2C[i] == lbl_1_bss_2C[i - 1]) {
            continue;
        }
        for (j = 0, cnt = 0; j < i; j++) {
            if (lbl_1_bss_2C[i] == lbl_1_bss_2C[j]) {
                cnt++;
            }
        }
        if (cnt < 2) {
            i++;
        }
    }
}

static void fn_1_15D8(M560Player *player, s32 arg1)
{
    if (arg1 != 0 && player->hitCnt < 8) {
        Hu3DModelAttrSet(player->mdlItem[player->itemIdx], 1);
        Hu3DModelHookObjReset(player->mdlHook, "itemhook");
        player->hitCnt++;
        if (player->hitCnt == 8) {
            player->state = 4;
            player->timer = 0;
            Hu3DModelAttrReset(player->mdlBase, 0x40000002);
            Hu3DMotionSpeedSet(player->mdlBase, 2.0f);
            Hu3DMotionTimeSet(player->mdlLamp, 8.0f);
            player->done = 1;
            omVibrate(player->no, 0xF, 4, 2);
            HuAudFXPlay(lbl_1_data_1D8[player->no]);
            return;
        }
        player->itemIdx = lbl_1_bss_2C[player->hitCnt];
        Hu3DMotionTimeSet(player->mdlLamp, player->hitCnt);
        Hu3DModelHookSet(player->mdlHook, "itemhook", player->mdlItem[player->itemIdx]);
        Hu3DModelAttrReset(player->mdlItem[player->itemIdx], 1);
    }
}

static void fn_1_1768(M560Player *player)
{
    Hu3DModelAttrSet(player->mdlItem[player->itemIdx], 1);
    Hu3DModelHookObjReset(player->mdlHook, "itemhook");
    Hu3DModelHookObjReset(player->mdlHook, "itemhook_fx");
    Hu3DMotionTimeSet(player->mdlFx[0], 0.0f);
    Hu3DMotionTimeSet(player->mdlFx[1], 0.0f);
    Hu3DModelAttrSet(player->mdlFx[0], 1);
    Hu3DModelAttrSet(player->mdlFx[1], 1);
}

static void fn_1_1808(s16 mode, s16 frameNo)
{
    lbl_1_bss_4E[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x730000, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4E[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x730001, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4E[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x730002, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_4E[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x73000E, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowMapSet(lbl_1_bss_4E[0]);
    Hu3DModelAttrSet(lbl_1_bss_4E[3], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_4E[2], 0x40000001);
    fn_1_3830();
    MgSeqModeNext();
}

static void fn_1_18F8(s16 mode, s16 frameNo)
{
    HuVecF pos = { 80.0f, 0.0f, -1150.0f };
    M560Boss *boss;
    M560Player *player;
    s16 pan;
    s32 i;

    boss = (*lbl_1_bss_300)->data;
    for (i = 0; i < 0x3C; i++) {
        HuPrcVSleep();
    }
    boss->state = 2;
    HuAudFXPlay(0x2C9);
    for (i = 0; i < 0x32; i++) {
        HuPrcVSleep();
    }
    fn_1_6770(1, &pos);
    fn_1_3890(0x3C, 25.0f, 0.85f, 90.0f, 0);
    pan = fn_1_3A58(&boss->pos);
    HuAudFXPlayVolPan(0x2C7, fn_1_3AD4(&boss->pos), pan);
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_304[i]->data;
        omVibrate(player->no, 0xF, 4, 2);
    }
    for (i = 0; i < 0x46; i++) {
        HuPrcVSleep();
    }
    omCameraViewMoveSimple(&lbl_1_data_9C, 0x78);
    for (i = 0; i < 0x6E; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_304[i]->data;
        Hu3DModelAttrReset(player->mdlHook, 0x40000002);
        Hu3DMotionSpeedSet(player->mdlHook, 3.0f);
        HuAudFXPlay(lbl_1_data_1A8[i]);
    }
    for (i = 0; i < 0xF; i++) {
        HuPrcVSleep();
    }
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_304[i]->data;
        fn_1_1F38(lbl_1_bss_304[player->no], 2, 8.0f, 0x40000002);
    }
    for (i = 0; i < 0x2D; i++) {
        HuPrcVSleep();
    }
    MgSeqModeNext();
}

static void fn_1_1B88(s16 mode, s16 frameNo)
{
    M560Boss *boss;
    M560Player *player;
    s32 i;

    boss = (*lbl_1_bss_300)->data;
    if (MgSeqFrameNoGet() == 0) {
        boss->state = 1;
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_304[i]->data;
            player->state = 1;
            Hu3DModelHookSet(player->mdlHook, "itemhook", player->mdlItem[player->itemIdx]);
            Hu3DModelAttrReset(player->mdlItem[player->itemIdx], 1);
        }
    }
    if (boss->state == 6) {
        MgSeqModeNext();
    }
    fn_1_20F4();
}

static void fn_1_1C64(s16 mode, s16 frameNo)
{
    M560Player *player;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        fn_1_3860();
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_304[i]->data;
            fn_1_1F38(lbl_1_bss_304[player->no], 0, 8.0f, 0x40000001);
        }
    }
}

static void fn_1_1D00(s16 mode, s16 frameNo)
{
    M560Player *player;
    s32 i;
    float fov;

    fov = 45.0f;
    for (i = 0; i < 0x1E; i++) {
        HuPrcVSleep();
    }
    if (fn_1_1FE4() != 0) {
        omCameraViewMoveSimple(&lbl_1_data_B8, 0x5A);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_304[i]->data;
            if (player->done == 0) {
                Hu3DModelAttrSet(player->mdlHook, 0x40000004);
                Hu3DMotionSpeedSet(player->mdlHook, 1.0f);
            }
        }
        for (i = 0; i < 0x5A; i++) {
            Hu3DCameraPerspectiveSet(1, fov - 0.2777778f, 20.0f, 50000.0f, 1.2f); // ORIGINAL BUG: fov is never updated
            HuPrcVSleep();
        }
    }
    MgSeqModeNext();
}

static void fn_1_1E30(s16 mode, s16 frameNo)
{
    M560Boss *boss;
    M560Player *player;
    s32 i;
    s32 no;

    boss = (*lbl_1_bss_300)->data;
    if (MgSeqFrameNoGet() == 0) {
        if (fn_1_1FE4() != 0) {
            for (i = 0; i < 4; i++) {
                player = lbl_1_bss_304[i]->data;
                if (player->done != 0) {
                    fn_1_1F38(lbl_1_bss_304[player->no], 3, 8.0f, 0);
                    no = player->no;
                    if (_CheckFlag(0x1000F) == 0) {
                        GwPlayer[no].mgCoinBonus = 10;
                    }
                }
            }
        }
        boss->state = 7;
    }
}

static void fn_1_1F38(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M560Player *player;

    player = obj->data;
    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motNo], 0.0f, speed, attr);
        if (motNo == 7) {
            omVibrate(player->no, 0x1E, 0xC, 0);
        }
    }
}

static s32 fn_1_1FE4(void)
{
    s32 i;
    s32 res;
    M560Player *player;

    res = 0;
    for (i = 0; i < 4; i++) {
        player = lbl_1_bss_304[i]->data;
        if (player->done != 0) {
            res = 1;
            return res;
        }
    }
    return res;
}

static s32 fn_1_2054(void)
{
    M560Player *players[4];
    s32 res;
    s32 i;

    res = 0;
    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_304[i]->data;
    }
    if (players[0]->done != 0 && players[1]->done != 0 && players[2]->done != 0 && players[3]->done != 0) {
        return 1;
    }
    return 0;
}

static void fn_1_20F4(void)
{
}

static void fn_1_20F8(void)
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
        omCameraViewSet(&lbl_1_data_9C);
    }
}

static void fn_1_24B8(OMOBJ *obj)
{
    M560Boss *boss;
    s32 i;

    boss = obj->data;
    *obj->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x73000F, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 9; i++) {
        obj->mtnId[i] = Hu3DJointMotion(*obj->mdlId, HuDataSelHeapReadNum(lbl_1_data_40[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    boss->motNo = 9;
    fn_1_3468(obj, 2, 0.0f, 0x40000001);
    Hu3DModelShadowSet(*obj->mdlId);
    boss->mdl = *obj->mdlId;
    boss->timer = 0;
    boss->parMdl = -1;
    boss->pos.x = lbl_1_data_134.x;
    boss->pos.y = lbl_1_data_134.y;
    boss->pos.z = lbl_1_data_134.z;
    boss->state = 0;
    boss->motTime = 0.0f;
    boss->unk20 = boss->unk24 = boss->speed = 0.0f;
    boss->rot.x = boss->rot.y = boss->rot.z = 0.0f;
    omSetRot(obj, boss->rot.x, boss->rot.y, boss->rot.z);
    omSetSca(obj, 1.5f, 1.5f, 1.5f);
    omSetTra(obj, boss->pos.x, boss->pos.y, boss->pos.z);
    obj->objFunc = fn_1_268C;
}

// NONMATCHING: register/stack-slot allocation (90%)
static void fn_1_268C(OMOBJ *obj)
{
    Mtx rotMtx;
    HuVecF a;
    HuVecF b;
    HuVecF d;
    HuVecF panVec;
    HuVecF offL = { -80.0f, 0.0f, 70.0f };
    HuVecF offR = { 80.0f, 0.0f, 70.0f };
    HuVecF p0;
    HuVecF p1;
    u32 frame;
    M560Boss *boss;
    s32 doEmit;
    s32 i;
    s16 pan;
    float ang;
    float time;
    float dist;

    doEmit = 0;
    boss = obj->data;
    switch (boss->state) {
        case 2:
            fn_1_3468(*lbl_1_bss_300, 3, 8.0f, 0);
            if (boss->timer > 0x78) {
                boss->timer = 0;
                boss->state = 3;
                fn_1_3468(obj, 0, 8.0f, 0x40000001);
            }
            else {
                boss->timer++;
            }
            break;
        case 3:
            if (boss->timer > 8) {
                boss->timer = 0;
                boss->state = 0;
            }
            else {
                if (boss->timer >= 0 && boss->timer < 8) {
                    boss->pos.z += 16.25f;
                }
                boss->timer++;
            }
            break;
        case 4:
            fn_1_3468(obj, 0, 8.0f, 0x40000001);
            if (boss->timer > 0x3C) {
                boss->timer = 0;
                boss->state = 1;
            }
            else {
                if (boss->timer == 0) {
                    dist = fabs(boss->pos.z - -600.0f);
                    boss->speed = dist / 342.0f;
                }
                boss->timer++;
            }
            break;
        case 1:
            if (boss->parMdl >= 0) {
                fn_1_6264(boss->parMdl);
            }
            Hu3DMotionSpeedSet(*obj->mdlId, 0.8f);
            fn_1_3468(obj, 8, 8.0f, 0x40000001);
            time = Hu3DMotionTimeGet(*obj->mdlId);
            if (boss->timer > 342.0f) {
                boss->timer = 0;
                boss->state = 5;
                boss->pos.z = -600.0f;
                fn_1_3468(obj, 4, 8.0f, 0);
                for (i = 0; i < 4; i++) {
                    fn_1_1768(lbl_1_bss_304[i]->data);
                }
            }
            else {
                if (boss->timer == 0) {
                    dist = fabs(boss->pos.z - -600.0f);
                    boss->speed = dist / 342.0f;
                }
                boss->pos.z += boss->speed;
                if (boss->motTime < 10.0f && time >= 10.0f) {
                    if (boss->motNo == 8) {
                        fn_1_3890(0x28, 10.0f, 0.95f, 90.0f, 1);
                        pan = fn_1_3A58(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_3B50(), pan);
                    }
                    PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                    PSMTXMultVec(rotMtx, &offL, &p0);
                    PSVECAdd(&p0, &boss->pos, &p0);
                    fn_1_6770(1, &p0);
                }
                else if (boss->motTime < 60.0f && time >= 60.0f) {
                    if (boss->motNo == 8) {
                        fn_1_3890(0x28, 10.0f, 0.95f, 90.0f, 1);
                        pan = fn_1_3A58(&boss->pos);
                        HuAudFXPlayVolPan(0x2C7, fn_1_3B50(), pan);
                    }
                    PSMTXRotRad(rotMtx, 'Y', 0.017453292f * boss->rot.y);
                    PSMTXMultVec(rotMtx, &offR, &p1);
                    PSVECAdd(&p1, &boss->pos, &p1);
                    fn_1_6770(1, &p1);
                }
                boss->timer++;
            }
            boss->motTime = time;
            break;
        case 5:
            if (boss->timer == 0) {
                boss->parMdl = fn_1_65BC(0, 0, 0x200);
            }
            Hu3DMotionSpeedSet(*obj->mdlId, 1.25f);
            if (boss->timer > 0x2D) {
                doEmit = 1;
                if (lbl_1_data_1C < 0) {
                    lbl_1_data_1C = HuAudFXPlayPan(0x97B, fn_1_3A58(&boss->pos));
                }
            }
            else {
                doEmit = 0;
            }
            boss->timer++;
            if (boss->timer > 0xAA) {
                boss->state = 6;
                boss->timer = 0;
                Hu3DMotionSpeedSet(*obj->mdlId, 1.0f);
                if (lbl_1_data_1C > 0) {
                    HuAudFXStop(lbl_1_data_1C);
                    lbl_1_data_1C = -1;
                }
            }
            break;
        case 6:
            fn_1_3468(obj, 0, 8.0f, 0x40000001);
            Hu3DMotionSpeedSet(*obj->mdlId, 1.0f);
            boss->timer++;
            if (boss->timer > 0x3C) {
                boss->state = 0;
                boss->timer = 0;
            }
            break;
        case 7:
            if (fn_1_2054() != 0) {
                fn_1_3468(obj, 6, 8.0f, 0);
            }
            else {
                fn_1_3468(obj, 5, 8.0f, 0);
            }
            break;
    }
    if (boss->parMdl >= 0) {
        if (doEmit != 0) {
            fn_1_49B8(*obj->mdlId, "g000m0-itemhook_M", &a);
            fn_1_49B8(*obj->mdlId, "g000m0-ns_hed", &b);
            PSVECSubtract(&a, &b, &d);
            ang = 180.0 * (atan2(d.x, d.z) / 3.141592653589793);
            {
                s16 mdl = boss->parMdl;
                GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
                M560Par *p;

                for (i = 0; i < 1; i++) {
                    p = fn_1_60F4(mdl, &a, &color, 0.0f, 0.0f);
                    if (p == 0) {
                        break;
                    }
                    p->origin = a;
                    p->dist = 0.0f;
                    p->angle = ang;
                    p->speed = 10.0f;
                    p->maxDist = 750.0f;
                    p->targetY = 50.0f;
                    p->angleOfs = (20.0f * frandf()) - 10.0f;
                    p->speed *= 0.8f + (0.4f * frandf());
                    p->maxDist *= 0.9f + (0.3f * frandf());
                }
            }
            if (lbl_1_data_1C > 0) {
                panVec.x = 750.0 * sin(3.141592653589793 * ang / 180.0);
                panVec.y = 0.0f;
                panVec.z = 750.0 * cos(3.141592653589793 * ang / 180.0);
                HuAudFXPanning(lbl_1_data_1C, fn_1_3A58(&panVec));
            }
        }
        if (fn_1_62A0(boss->parMdl) != 0) {
            boss->parMdl = -1;
        }
    }
    fn_1_38EC();
    omSetTra(obj, boss->pos.x, boss->pos.y, boss->pos.z);
    omSetRot(obj, boss->rot.x, boss->rot.y, boss->rot.z);
    frame = MgSeqFrameNoGet();
}

static void fn_1_3468(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M560Boss *boss;

    boss = obj->data;
    if (boss->motNo != motNo) {
        boss->motNo = motNo;
        Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[motNo], 0.0f, speed, attr);
        boss->motTime = Hu3DMotionTimeGet(*obj->mdlId);
        if (boss->motNo == 5) {
            HuAudFXPlayPan(0x2C9, fn_1_3A58(&boss->pos));
            HuAudJinglePlay(0x7A);
        }
        if (boss->motNo == 6) {
            HuAudFXPlayPan(0x2CA, fn_1_3A58(&boss->pos));
            HuAudJinglePlay(0x7B);
        }
    }
}

static void fn_1_354C(OMOBJ *obj)
{
    float dist;
    float ratio;
    float len;
    float otherLen;
    M560Player *player;
    M560Player *other;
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
                other = lbl_1_bss_304[i]->data;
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
                    PSVECSubtract(&other->pos, &other->prevPos, &d);
                    otherLen = PSVECMag(&d);
                    PSVECSubtract(&p0, &p1, &d2);
                    PSVECNormalize(&d2, &d2);
                    dist = 160.0f - dist;
                    ratio = ((0.6f * otherLen) + (0.4f * len)) / (len + otherLen);
                    player->pos.x += ratio * (dist * d2.x);
                    player->pos.y += ratio * (dist * d2.y);
                    player->pos.z += ratio * (dist * d2.z);
                    if (player->state == 6) {
                        ratio = ((0.6f * len) + (0.4f * len)) / (len + otherLen);
                        other->pos.x += ratio * (dist * -d2.x);
                        other->pos.y += ratio * (dist * -d2.y);
                        other->pos.z += ratio * (dist * -d2.z);
                    }
                    fn_1_354C(lbl_1_bss_304[i]);
                }
            }
        }
    }
}

static void fn_1_381C(s32 *arg)
{
    lbl_1_bss_24 = -1;
}

static void fn_1_3830(void)
{
    lbl_1_bss_24 = HuAudSStreamPlay(0x3F);
}

static void fn_1_3860(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_24, 100);
}

static void fn_1_3890(u16 time, float amp, float decay, float speed, s32 mode)
{
    lbl_1_bss_20 = time;
    lbl_1_bss_18 = amp;
    lbl_1_bss_14 = decay;
    lbl_1_bss_8 = speed;
    lbl_1_bss_10 = 90.0f;
    lbl_1_bss_C = mode;
}

static void fn_1_38EC(void)
{
    lbl_1_bss_4 = 0.0f;
    if (lbl_1_bss_20 > 0) {
        lbl_1_bss_4 = lbl_1_bss_18 * HuSin(lbl_1_bss_10);
        lbl_1_bss_10 += lbl_1_bss_8;
        lbl_1_bss_18 *= lbl_1_bss_14;
        lbl_1_bss_20--;
        if (lbl_1_bss_C == 0) {
            Center.y = lbl_1_data_80.center.y + lbl_1_bss_4;
            return;
        }
        Center.y = lbl_1_data_9C.center.y + lbl_1_bss_4;
    }
}

static s16 fn_1_3A58(HuVecF *pos)
{
    HuVecF scr;
    s16 pan;

    Hu3D3Dto2D(pos, 1, &scr);
    pan = 32.0f + (64.0f * (scr.x / 576.0f));
    return pan;
}

static s16 fn_1_3AD4(HuVecF *pos)
{
    HuVecF scr;
    s16 vol;

    Hu3D3Dto2D(pos, 1, &scr);
    vol = 64.0f + (63.0f * (scr.y / 480.0f));
    return vol;
}

static s16 fn_1_3B50(void)
{
    M560Boss *boss;
    s16 res;
    s32 den;

    boss = (*lbl_1_bss_300)->data;
    den = fabs(lbl_1_data_134.z - -600.0f);
    res = 88.0 + (39.0 * (fabs(lbl_1_data_134.z - boss->pos.z) / (double)den));
    return res;
}

static void fn_1_3C8C(void)
{
    lbl_1_bss_510.prev = NULL;
    lbl_1_bss_510.next = NULL;
}

static void fn_1_3CB0(u16 id, s16 val)
{
    M560Node *node;
    M560Node *head;
    M560Node *old;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M560Node), HU_MEMNUM_OVL);
    node->id = id;
    node->val = val;
    head = (M560Node *)&lbl_1_bss_510;
    old = head->next;
    head->next = node;
    if (NULL != old) {
        old->prev = node;
    }
    node->prev = head;
    node->next = old;
}

static s16 fn_1_3D38(s16 id)
{
    M560Node *node;
    M560Node *prev;
    M560Node *next;
    s16 val;

    for (node = lbl_1_bss_510.next; NULL != node; node = node->next) {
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

static void fn_1_3DDC(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_308.slot[i].id = 0;
        lbl_1_bss_308.slot[i].mdl = -1;
    }
}

static s16 fn_1_3E34(u32 id)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (id == lbl_1_bss_308.slot[i].id) {
            return Hu3DModelLink(lbl_1_bss_308.slot[i].mdl);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_308.slot[i].id == 0) {
            lbl_1_bss_308.slot[i].id = id;
            lbl_1_bss_308.slot[i].mdl = Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
            return lbl_1_bss_308.slot[i].mdl;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
}

static void fn_1_3F48(float t, HuVecF *a, HuVecF *b, HuVecF *out)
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

static void fn_1_40A4(HuVecF *pos, HuVecF *up, HuVecF *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_500 = *pos;
    lbl_1_bss_4E8 = *target;
}

static s32 fn_1_4130(float t, HuVecF *up)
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
    pos.x = lbl_1_bss_500.x + (ease * (lbl_1_bss_4F4.x - lbl_1_bss_500.x));
    pos.y = lbl_1_bss_500.y + (ease * (lbl_1_bss_4F4.y - lbl_1_bss_500.y));
    pos.z = lbl_1_bss_500.z + (ease * (lbl_1_bss_4F4.z - lbl_1_bss_500.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
    target.x = lbl_1_bss_4E8.x + (ease2 * (lbl_1_bss_4DC.x - lbl_1_bss_4E8.x));
    target.y = lbl_1_bss_4E8.y + (ease2 * (lbl_1_bss_4DC.y - lbl_1_bss_4E8.y));
    target.z = lbl_1_bss_4E8.z + (ease2 * (lbl_1_bss_4DC.z - lbl_1_bss_4E8.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_40C = 1;
    return 0;
}

static s32 fn_1_4464(float t, HuVecF *up)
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
        pos.x = lbl_1_bss_4AC[i].x + (ease * (lbl_1_bss_47C[i].x - lbl_1_bss_4AC[i].x));
        pos.y = lbl_1_bss_4AC[i].y + (ease * (lbl_1_bss_47C[i].y - lbl_1_bss_4AC[i].y));
        pos.z = lbl_1_bss_4AC[i].z + (ease * (lbl_1_bss_47C[i].z - lbl_1_bss_4AC[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
        target.x = lbl_1_bss_44C[i].x + (ease2 * (lbl_1_bss_41C[i].x - lbl_1_bss_44C[i].x));
        target.y = lbl_1_bss_44C[i].y + (ease2 * (lbl_1_bss_41C[i].y - lbl_1_bss_44C[i].y));
        target.z = lbl_1_bss_44C[i].z + (ease2 * (lbl_1_bss_41C[i].z - lbl_1_bss_44C[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_40C = 1;
    return 0;
}

static float fn_1_4848(float from, float to, float rate)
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

static void fn_1_494C(s32 fade)
{
    if (lbl_1_bss_410[0] >= 0) {
        if (fade < 0) {
            fade = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_410[0], fade);
    }
    lbl_1_bss_410[0] = -1;
}


static s32 fn_1_4A10(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

static s32 fn_1_4A4C(HuVecF *a, HuVecF *b, float ra, float rb)
{
    if (((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z)) < ((ra + rb) * (ra + rb))) {
        return 1;
    }
    return 0;
}

static s32 fn_1_4AAC(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.x / 576.0f) * (max - min));
    return res;
}

static s32 fn_1_4B70(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.y / 480.0f) * (max - min));
    return res;
}

static void fn_1_4C34(HU3DMODEL *model, M560ParHook *par, Mtx mtx)
{
    M560Par *p;
    GXColor *col;
    M560Player *player;
    HuVecF sp[4];
    HuVecF sp2[4];
    float t;
    float alpha;
    float scl;
    float clamped;
    s16 i;
    s16 j;
    s32 hit;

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
                if (1.0f < t) {
                    t = 1.0f;
                }
                p->scale = 1.5 + (3.0 * HuSin(100.0f * t));
                scl = 40.0f * p->scale;
                for (j = 0; j < 4; j++) {
                    player = lbl_1_bss_304[j]->data;
                    sp[j] = player->pos;
                    sp[j].y += scl;
                    sp2[j] = player->pos;
                    sp2[j].y += 170.0f - scl;
                    if (p->frame < 0xC) {
                        if (((p->pos.x - player->pos.x) * (p->pos.x - player->pos.x))
                                + ((p->pos.z - player->pos.z) * (p->pos.z - player->pos.z))
                            < 8100.0f) {
                            hit = 1;
                        }
                        else {
                            hit = 0;
                        }
                        if (hit != 0 && player->hit == 0 && player->done == 0) {
                            player->state = 8;
                            player->hit = 1;
                        }
                    }
                }
            }
        }
    }
}

static void fn_1_510C(float *src, float *dst)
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

static void fn_1_5188(HuVecF *src, HuVecF *dst, s16 count, float scale)
{
    s16 i;

    for (i = 0; i < count; i++, src++, dst++) {
        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
}

static void fn_1_51E4(float *out, float (*tbl)[2], s16 idx, float du, float dv)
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

static void fn_1_5288(HU3DMODEL *model, Mtx *mtx)
{
    s16 bmpFmt;
    M560ParFunc func;
    Mtx mtxIn;
    ROMtx roMtx;
    Mtx mtxRot;
    Mtx mtxCat;
    HuVecF base[4];
    HuVecF scaled[4];
    HuVecF rotated[4];
    M560ParHook *par;
    M560Par *p;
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
                    fn_1_5188(base, scaled, 4, p->scale);
                    PSVECAdd(&scaled[0], &p->pos, vtx++);
                    PSVECAdd(&scaled[1], &p->pos, vtx++);
                    PSVECAdd(&scaled[2], &p->pos, vtx++);
                    PSVECAdd(&scaled[3], &p->pos, vtx++);
                } else {
                    fn_1_5188(par->corner, scaled, 4, p->scale);
                    PSMTXRotRad(mtxRot, 'Z', 0.017453292f * p->zRot);
                    PSMTXConcat(mtxIn, mtxRot, mtxCat);
                    PSMTXMultVecArray(mtxCat, scaled, rotated, 4);
                    PSVECAdd(&rotated[0], &p->pos, vtx++);
                    PSVECAdd(&rotated[1], &p->pos, vtx++);
                    PSVECAdd(&rotated[2], &p->pos, vtx++);
                    PSVECAdd(&rotated[3], &p->pos, vtx++);
                }
                if (p->frame != -1) {
                    fn_1_51E4(uv, (float (*)[2])par->uvTbl, p->frame, par->uStep, par->vStep);
                }
            }
        }
        DCFlushRangeNoSync(par->vtx, par->maxCnt * sizeof(HuVecF) * 4);
        DCFlushRangeNoSync(par->uv, par->maxCnt * 8 * 4);
        GXCallDisplayList(par->dl, par->dlSize);
    }
}

static void fn_1_59D0(float *uvTbl, s16 count, s16 cols, float du, float dv)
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

// NONMATCHING: float register order of inlined fn_1_59D0 temps (97%)
static s16 fn_1_5A9C(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH)
{
    HU3DMODEL *model;
    M560ParHook *par;
    HU3DMODELID mdl;
    M560Par *p;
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

    mdl = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_5288);
    model = &Hu3DData[mdl];
    model->hookData = HuMemDirectMallocNum(HEAP_MODEL, sizeof(M560ParHook), model->mallocNo);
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
    fn_1_59D0(par->uvTbl, par->frameCnt, cols, par->uStep, par->vStep);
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








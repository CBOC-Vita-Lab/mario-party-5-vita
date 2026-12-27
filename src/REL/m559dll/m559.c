#include "REL/m559dll.h"

typedef struct M559Node_s {
    u16 id;
    s16 val;
    struct M559Node_s *prev;
    struct M559Node_s *next;
} M559Node;

typedef struct M559ParSlot_s {
    u32 id;
    s16 mdl;
} M559ParSlot;



typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// Work for the lightning/bolt enemy object (size 0x2C)
typedef struct M559Boss_s {
    /* 0x00 */ s16 mdl;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF rot;
    /* 0x1C */ s32 motNo;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 timer;
    /* 0x28 */ s32 effMdl;
} M559Boss;

// Falling object (size 0x58)
typedef struct M559Item_s {
    /* 0x00 */ HU3DMODELID mdl;
    /* 0x02 */ HU3DMODELID shadowMdl;
    /* 0x04 */ HuVecF pos;
    /* 0x10 */ HuVecF start;
    /* 0x1C */ HuVecF rot;
    /* 0x28 */ HuVecF scale;
    /* 0x34 */ float unk34;
    /* 0x38 */ float fallSpeed;
    /* 0x3C */ float unk3C;
    /* 0x40 */ s32 state;
    /* 0x44 */ s32 timer;
    /* 0x48 */ s32 delay;
    /* 0x4C */ s32 fallTime;
    /* 0x50 */ float shadowScale;
    /* 0x54 */ float unk54;
} M559Item;

typedef struct M559Pos_s {
    float x, y, z;
} M559Pos;

// One particle (size 0x40)
typedef struct M559Par_s {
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
} M559Par;

typedef struct M559ParHook_s M559ParHook;
typedef void (*M559ParFunc)(HU3DMODEL *model, M559ParHook *par, Mtx mtx);

// Custom billboard particle system hook data (size 0x6C)
struct M559ParHook_s {
    /* 0x00 */ M559ParFunc func;
    /* 0x04 */ ANIMDATA *anim;
    /* 0x08 */ HuVecF *posRef;
    /* 0x0C */ float *rotRef;
    /* 0x10 */ M559Par *par;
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

void ObjectSetup(void);
static void fn_1_694(OMOBJ *obj);
static void fn_1_A5C(OMOBJ *obj);
static void fn_1_F48(OMOBJ *obj);
static void fn_1_1070(OMOBJ *obj);
static s32 fn_1_1210(HuVecF *pos);
static s32 fn_1_1394(HuVecF *pos, HuVecF *target, float dist);
static s32 fn_1_1668(HuVecF *pos, HuVecF *target, float dist);
static s32 fn_1_1894(OMOBJ *obj);
static s32 fn_1_19D8(OMOBJ *obj);
static void fn_1_1B1C(M559Player *player, OMOBJ *obj);
static void fn_1_1F28(M559Player *player);
static void fn_1_20D8(s16 mode, s16 frameNo);
static void fn_1_23C8(s16 mode, s16 frameNo);
static void fn_1_25F8(s16 mode, s16 frameNo);
static void fn_1_265C(s16 mode, s16 frameNo);
static void fn_1_2714(s16 mode, s16 frameNo);
static void fn_1_27A0(s16 mode, s16 frameNo);
static void fn_1_2948(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static void fn_1_29D4(void);
static void fn_1_29D8(OMOBJ *obj);
static void fn_1_2CA8(void);
static void fn_1_3068(OMOBJ *obj);
static void fn_1_32D0(OMOBJ *obj);
static void fn_1_3854(OMOBJ *obj, s32 motNo, float speed, u32 attr);
static s32 fn_1_3918(s32 quad, float x, float z);
static void fn_1_3A1C(void);
static void fn_1_3DA8(void);
static void fn_1_40A4(void);
static void fn_1_413C(void);
static void fn_1_41D4(float x, float y, float z);
static void fn_1_4364(OMOBJ *obj);
static void fn_1_4504(OMOBJ *obj);
static void fn_1_4848(OMOBJ *obj);
static void fn_1_4910(float x, float y, float z);
static void fn_1_4A9C(OMOBJ *obj);
static void fn_1_4C3C(OMOBJ *obj);
static void fn_1_4F70(OMOBJ *obj);
static void fn_1_5038(OMOBJ *obj);
static float fn_1_5308(s32 arg0, s32 arg1, s32 arg2);
static s32 fn_1_542C(void);
static void fn_1_54C4(void);
static void fn_1_5514(void);
static void fn_1_5564(s32 *arg);
static void fn_1_5578(void);
static void fn_1_55A8(void);
static s16 fn_1_55D8(HuVecF *pos);
static s16 fn_1_5654(HuVecF *pos);
static void fn_1_6678(HU3DMODEL *model, M559ParHook *par, Mtx mtx);
static s16 fn_1_7368(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH);
static void fn_1_6B54(HU3DMODEL *model, Mtx *mtx);
static M559Par *fn_1_79C0(s16 mdl, HuVecF *pos, GXColor *color, float speed, float zRot);
static void fn_1_7C28(s16 mdl, s16 count, HuVecF *pos, float angle, float maxDist, float targetY);
static s16 fn_1_7E88(s32 posRef, s32 rotRef, s16 maxCnt);
static s32 fn_1_7B6C(s16 mdl);
static void fn_1_7AC8(s16 mdl, M559ParFunc func);
static void fn_1_7B00(s16 mdl, u8 blend);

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
static u32 lbl_1_data_1C[8] = {
    0x8C0091, 0x8C0000, 0x8C0086, 0x8C0031, 0x8C0001, 0x8C002C, 0x8C0017, 0x8C0019,
};
static s32 lbl_1_data_3C[5] = { 0x72000B, 0x72000C, 0x72000D, 0x72000E, 0x72000F };
static OMCAMERAVIEW lbl_1_data_50 = { { 0.0f, 241.9f, 304.5f }, { -14.8f, 0.0f, 0.0f }, 1933.0f };
static M559Pos lbl_1_data_6C[4] = {
    { -1000.0f, 0.0f, 0.0f },
    { -800.0f, 0.0f, 0.0f },
    { 800.0f, 0.0f, 0.0f },
    { 1000.0f, 0.0f, 0.0f },
};
static M559Pos lbl_1_data_9C[4] = {
    { -300.0f, 0.0f, 0.0f },
    { -100.36f, 0.0f, 0.0f },
    { 100.36f, 0.0f, 0.0f },
    { 300.66f, 0.0f, 0.0f },
};
static HuVecF lbl_1_data_CC = { 400.0f, 110.0f, -950.0f };
static HuVecF lbl_1_data_D8 = { 200.0f, 110.0f, -950.0f };
static HuVecF lbl_1_data_E4 = { -100.0f, 8000.0f, 0.0f };
static HuVecF lbl_1_data_F0 = { 0.0f, 1.0f, 0.0f };
static HuVecF lbl_1_data_FC = { 0.0f, 0.0f, 0.0f };
static MGSEQ_PARAM lbl_1_data_108 = {
    0,
    0,
    fn_1_20D8,
    fn_1_23C8,
    NULL,
    fn_1_25F8,
    fn_1_265C,
    fn_1_2714,
    fn_1_27A0,
    NULL,
    NULL,
};

static ANIMDATA *lbl_1_bss_0;
static s32 lbl_1_bss_4;
static s32 lbl_1_bss_8;
static float lbl_1_bss_C;
static HU3DMODELID lbl_1_bss_10;
static HU3DMOTID lbl_1_bss_12;
static HuVecF lbl_1_bss_14;
static HuVecF lbl_1_bss_20;
static HuVecF lbl_1_bss_2C;
static s32 lbl_1_bss_38;
static s32 lbl_1_bss_3C;
static s32 lbl_1_bss_40;
static s32 lbl_1_bss_44;
static HuVecF lbl_1_bss_48[0x30];
static HuVecF lbl_1_bss_288[0x64];
static s32 lbl_1_bss_738;
static s32 lbl_1_bss_73C;
static HU3DMODELID lbl_1_bss_740;
static HU3DMODELID lbl_1_bss_742;
static s16 lbl_1_bss_744;
static HU3DMODELID lbl_1_bss_746[7];
static OMOBJ *lbl_1_bss_754[0x30];
static OMOBJ *lbl_1_bss_814[0x65]; // 0x194 bytes in the original; only 0x64 entries are used
static OMOBJ **lbl_1_bss_9A8;
static OMOBJ **lbl_1_bss_9AC;
static M559ParSlot lbl_1_bss_9B0[0x20];
static s32 lbl_1_bss_AB0; // unreferenced 4 bytes at the end of lbl_1_bss_9B0 (symbol size is 0x104)
static s32 lbl_1_bss_AB4;
static s32 lbl_1_bss_AB8[3];
static HuVecF lbl_1_bss_AC4[4];
static HuVecF lbl_1_bss_AF4[4];
static HuVecF lbl_1_bss_B24[4];
static HuVecF lbl_1_bss_B54[4];
static HuVecF lbl_1_bss_B84;
static HuVecF lbl_1_bss_B90;
static HuVecF lbl_1_bss_B9C;
static HuVecF lbl_1_bss_BA8;
static OMOBJMAN *lbl_1_bss_BB4;
static M559Node lbl_1_bss_BB8;

void ObjectSetup(void)
{
    s32 i;
    OMOBJ *obj;

    OSReport("******* M559 ObjectSetup *********\n");
    lbl_1_bss_BB4 = omInitObjMan(200, 0x2000);
    omGameSysInit(lbl_1_bss_BB4);
    lbl_1_bss_12 = Hu3DMotionCreate(HuDataSelHeapReadNum(0x720010, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_10 = Hu3DModelCameraCreate(lbl_1_bss_12, 1);
    HuPrcVSleep();
    lbl_1_bss_C = Hu3DMotionMotionMaxTimeGet(lbl_1_bss_12);
    Hu3DCameraPosGet(1, &lbl_1_bss_2C, &lbl_1_bss_20, &lbl_1_bss_14);
    HuPrcVSleep();
    Hu3DModelKill(lbl_1_bss_10);
    HuPrcVSleep();
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 30.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPosSetV(1, &lbl_1_bss_2C, &lbl_1_bss_20, &lbl_1_bss_14);
    lbl_1_bss_744 = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightPosAimSetV(lbl_1_bss_744, &lbl_1_data_0, &lbl_1_data_C);
    Hu3DGLightStaticSet(lbl_1_bss_744, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_744);
    Hu3DGLightColorSet(lbl_1_bss_744, lbl_1_data_18.r, lbl_1_data_18.g, lbl_1_data_18.b, lbl_1_data_18.a);
    Hu3DShadowCreate(10.0f, 10.0f, 10000.0f);
    Hu3DShadowColSet(0x10, 0x10, 0x10);
    Hu3DShadowPosSet(&lbl_1_data_E4, &lbl_1_data_F0, &lbl_1_data_FC);
    Hu3DShadowTPLvlSet(0.3f);
    omMakeGroupEx(lbl_1_bss_BB4, 0, 4);
    lbl_1_bss_9AC = omGetGroupMemberListEx(lbl_1_bss_BB4, 0);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_BB4, 0x64, 1, 8, 0, fn_1_694);
        lbl_1_bss_9AC[i] = obj;
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M559Player), HU_MEMNUM_OVL);
        obj->work[0] = i;
    }
    CharEffectLayerSet(4);
    omMakeGroupEx(lbl_1_bss_BB4, 3, 1);
    lbl_1_bss_9A8 = omGetGroupMemberListEx(lbl_1_bss_BB4, 3);
    obj = omAddObjEx(lbl_1_bss_BB4, 0x67, 1, 5, 3, fn_1_3068);
    *lbl_1_bss_9A8 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M559Boss), HU_MEMNUM_OVL);
    lbl_1_bss_0 = HuSprAnimRead(HuDataReadNum(0x720011, HU_MEMNUM_OVL));
    HuSprAnimLock(lbl_1_bss_0);
    lbl_1_bss_742 = Hu3DModelCreate(HuDataSelHeapReadNum(0x720006, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_740 = Hu3DModelCreate(HuDataSelHeapReadNum(0x720007, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_742, 1);
    Hu3DModelAttrSet(lbl_1_bss_742, 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_740, 1);
    lbl_1_bss_73C = 0;
    lbl_1_bss_738 = 0;
    for (i = 0; i < 100; i++) {
        lbl_1_bss_814[i] = NULL;
    }
    for (i = 0; i < 48; i++) {
        lbl_1_bss_754[i] = NULL;
    }
    omMakeGroupEx(lbl_1_bss_BB4, 1, 100);
    omGetGroupMemberListEx(lbl_1_bss_BB4, 1);
    omMakeGroupEx(lbl_1_bss_BB4, 2, 48);
    omGetGroupMemberListEx(lbl_1_bss_BB4, 2);
    fn_1_3A1C();
    fn_1_3DA8();
    lbl_1_bss_3C = 0;
    lbl_1_bss_38 = 0;
    fn_1_5564(&lbl_1_bss_38);
    MgSeqCreatePrio(&lbl_1_data_108, 1000);
}

static void fn_1_694(OMOBJ *obj)
{
    M559Player *player;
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
    player->stkX = player->stkY = 0.0f;
    player->state = 0;
    player->timer = 0;
    player->out = 0;
    *obj->mdlId = CharModelCreate(player->charNo, 2);
    for (i = 0; i < 8; i++) {
        obj->mtnId[i] = CharMotionCreate(player->charNo, lbl_1_data_1C[i]);
        CharMotionSet(player->charNo, obj->mtnId[i]);
    }
    player->motNo = 1;
    Hu3DModelAttrSet(*obj->mdlId, 1);
    Hu3DModelAttrSet(*obj->mdlId, 0x40000001);
    Hu3DMotionSet(*obj->mdlId, obj->mtnId[1]);
    Hu3DModelShadowSet(*obj->mdlId);
    Hu3DModelLayerSet(*obj->mdlId, 4);
    CharMotionUpdateSet(player->charNo, 0x8C0017, 0);
    player->dif = GwPlayerConf[player->no].dif;
    player->aiWait = 0;
#ifdef TARGET_PC
    player->aiTimer = 0; /* never set: what the heap held before decided when a computer player draws random numbers */
#endif
    player->aiState = 0;
    switch (player->dif) {
        case 0:
            w0 = frandmod(5) + 20;
            player->aiWaitMax = w0;
            break;
        case 1:
            w1 = frandmod(5) + 15;
            player->aiWaitMax = w1;
            break;
        case 2:
            w2 = frandmod(4) + 6;
            player->aiWaitMax = w2;
            break;
        case 3:
            w3 = frandmod(4) + 1;
            player->aiWaitMax = w3;
            break;
    }
    player->rot.x = player->rot.z = 0.0f;
    if (player->no < 2) {
        player->rot.y = 90.0f;
    } else {
        player->rot.y = -90.0f;
    }
    player->target.x = 0.0f;
    player->target.y = 0.0f;
    player->target.z = 0.0f;
    z = lbl_1_data_6C[player->no].z;
    y = lbl_1_data_6C[player->no].y;
    x = lbl_1_data_6C[player->no].x;
    player->pos.x = x;
    player->pos.y = y;
    player->pos.z = z;
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    player->shadowMdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x720008, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelLayerSet(player->shadowMdl, 4);
    Hu3DModelAttrSet(player->shadowMdl, 0x40000002);
    Hu3DModelAttrSet(player->shadowMdl, 1);
    Hu3DModelPosSet(player->shadowMdl, player->pos.x, player->pos.y, player->pos.z);
    Hu3DModelAttrReset(*obj->mdlId, 1);
    CharMotionDataClose(player->charNo);
    obj->objFunc = fn_1_A5C;
}

static void fn_1_A5C(OMOBJ *obj)
{
    M559Player *player;
    HuVecF sp8;
    s16 pan0;
    s16 pan1;
    s16 pan2;

    player = obj->data;
    Hu3D3Dto2D(&player->pos, 1, &sp8);
    pan0 = 32.0f + ((sp8.x / 576.0f) * 64.0f);
    pan1 = pan0;
    pan2 = pan1;
    CharModelVoicePanSet(player->charNo, pan2);
    if (MgSeqModeGet() == 5) {
        if (GwPlayerConf[player->no].type != 0) {
            if (player->dif == 0 || player->dif == 1) {
                fn_1_F48(obj);
            } else {
                fn_1_1070(obj);
            }
        } else {
            player->stkX = HuPadStkX[player->padNo];
            player->stkY = HuPadStkY[player->padNo];
        }
    }
    switch (player->state) {
        case 0:
            fn_1_2948(obj, 1, 8.0f, 0x40000001);
            break;
        case 1:
            fn_1_2948(obj, 5, 8.0f, 0x40000001);
            if (player->timer > 90.0f) {
                player->timer = 0;
                player->rot.y = 0.0f;
                player->state = 2;
                player->pos.x = lbl_1_data_9C[player->no].x;
                player->pos.y = lbl_1_data_9C[player->no].y;
                player->pos.z = lbl_1_data_9C[player->no].z;
                fn_1_2948(obj, 7, 8.0f, 0x40000001);
            } else {
                if (player->no < 2) {
                    player->pos.x += 7.7777777f;
                } else {
                    player->pos.x -= 7.7777777f;
                }
                player->timer++;
            }
            break;
        case 2:
            player->prevPos = player->pos;
            if (MgSeqModeGet() == 5) {
                fn_1_1B1C(player, obj);
            }
            break;
        case 3:
            fn_1_2948(obj, 1, 8.0f, 0);
            if (player->timer > 40.0f) {
                player->timer = 0;
                player->state = 4;
            } else {
                player->timer++;
                if (player->timer < 15) {
                    fn_1_5038(obj);
                }
            }
            break;
        case 4:
            fn_1_2948(obj, 6, 8.0f, 0x40000001);
            break;
        case 5:
            fn_1_2948(obj, 4, 8.0f, 0x40000001);
            if (player->timer > 30.0f) {
                player->timer = 0;
                player->state = 6;
                fn_1_2948(obj, 1, 8.0f, 0x40000001);
            } else {
                player->rot.y += fn_1_5308(player->saveRotY, 0, 30);
                player->timer++;
            }
            break;
        case 6:
            break;
    }
    omSetTra(obj, player->pos.x, player->pos.y, player->pos.z);
    omSetRot(obj, player->rot.x, player->rot.y, player->rot.z);
    Hu3DModelPosSet(player->shadowMdl, player->pos.x, player->pos.y, player->pos.z);
}

static void fn_1_F48(OMOBJ *obj)
{
    M559Player *player = obj->data;

    player->stkX = player->stkY = 0.0f;
    switch (player->aiState) {
        case 0:
            if (fn_1_1210(&player->target) != 0) {
                player->aiState = 1;
            }
            break;
        case 1:
            player->aiTimer++;
            if (player->aiTimer > 120) {
                player->aiTimer = 0;
                player->aiState = 0;
                return;
            }
            if (fn_1_1894(obj) != 0) {
                player->aiState = 2;
                player->stkX = player->stkY = 0.0f;
                return;
            }
            break;
        case 2:
            player->stkX = player->stkY = 0.0f;
            player->aiWait++;
            if (player->aiWait > player->aiWaitMax) {
                player->aiState = 0;
                player->aiWait = 0;
            }
            break;
    }
}

static void fn_1_1070(OMOBJ *obj)
{
    M559Player *player = obj->data;
    float dist;

    if (player->out != 0) {
        player->stkX = 0.0f;
        player->stkY = 0.0f;
        return;
    }
    if (player->dif == 2) {
        dist = 200.0f;
    } else {
        dist = 150.0f;
    }
    if (MgSeqFrameNoGet() == 0x23) {
        if (fn_1_1394(&player->pos, &player->target, dist) != 0) {
            player->aiState = 1;
        }
    } else if (MgSeqFrameNoGet() == 0xE6 && fn_1_1668(&player->pos, &player->target, dist) != 0) {
        player->aiState = 1;
    }
    if ((player->target.x != 0.0f || player->target.z != 0.0f) && fn_1_19D8(obj) != 0) {
        player->stkX = 0.0f;
        player->stkY = 0.0f;
        player->pos.x = player->target.x;
        player->pos.y = player->target.y;
        player->pos.z = player->target.z;
        player->target.x = 0.0f;
        player->target.y = 0.0f;
        player->target.z = 0.0f;
    }
}

static s32 fn_1_1210(HuVecF *pos)
{
    HuVecF cand;
    HuVecF center;
    s32 ok;
    u32 rx;
    u32 rz;

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    do {
        rx = frandmod(1300);
        cand.x = rx - 635.0f;
        cand.y = 0.0f;
        rz = frandmod(1300);
        cand.z = rz - 635.0f;
        if (((center.x - cand.x) * (center.x - cand.x)) + ((center.z - cand.z) * (center.z - cand.z)) < 342225.0f) {
            ok = 1;
        } else {
            ok = 0;
        }
    } while (ok == 0);
    pos->x = cand.x;
    pos->y = 0.0f;
    pos->z = cand.z;
    // ORIGINAL BUG: the original has no return statement here (r3 is left undefined); fn_1_F48 tests it.
    return 1;
}

static s32 fn_1_1394(HuVecF *pos, HuVecF *target, float dist)
{
    HuVecF cand;
    HuVecF center;
    M559Boss *ent;
    s32 i;
    s32 ok1;
    u32 rx;
    u32 rz;
    s32 ok2;
    s32 ok3;
    // ORIGINAL BUG: the original reads the spilled copy of the `pos` pointer as a float for X (the bits of an
    // address, ~0 as a float on the GameCube) and the zero-valued center.z for Z, so the reference point is
    // effectively the origin, not *pos. The Vita build uses 0.0f for X (pointer bits are not a sane float there).
#ifdef TARGET_PC
#define M559_REFX 0.0f
#else
#define M559_REFX (*(float *)&pos)
#endif

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    while (1) {
        rx = frandmod(1300);
        cand.x = rx - 635.0f;
        cand.y = 0.0f;
        rz = frandmod(1300);
        cand.z = rz - 635.0f;
        if (((center.x - cand.x) * (center.x - cand.x)) + ((center.z - cand.z) * (center.z - cand.z)) < 342225.0f) {
            ok1 = 1;
        } else {
            ok1 = 0;
        }
        if (ok1 == 0) {
            continue;
        }
        if (((cand.x - M559_REFX) * (cand.x - M559_REFX)) + ((cand.z - center.z) * (cand.z - center.z)) < 40000.0f) {
            ok2 = 1;
        } else {
            ok2 = 0;
        }
        if (ok2 == 0) {
            continue;
        }
        for (i = 0; i < 100; i++) {
            if (lbl_1_bss_814[i] != NULL) {
                ent = lbl_1_bss_814[i]->data;
                if (((ent->pos.x - cand.x) * (ent->pos.x - cand.x)) + ((ent->pos.z - cand.z) * (ent->pos.z - cand.z)) < 5625.0f) {
                    ok3 = 1;
                } else {
                    ok3 = 0;
                }
                if (ok3 != 0) {
                    break;
                }
            }
        }
        if (i == 100) {
            break;
        }
    }
#undef M559_REFX
    if (cand.x == 0.0f && cand.z == 0.0f) {
        cand.x = 0.1f;
    }
    target->x = cand.x;
    target->y = 0.0f;
    target->z = cand.z;
    // ORIGINAL BUG: the original has no return statement here (r3 is left undefined); callers test it.
    return 1;
}

static s32 fn_1_1668(HuVecF *pos, HuVecF *target, float dist)
{
    HuVecF cand;
    HuVecF center;
    M559Boss *ent;
    s32 i;
    s32 ok1;
    u32 rx;
    u32 rz;
    s32 ok3;

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    do {
        do {
            rx = frandmod(1300);
            cand.x = rx - 635.0f;
            cand.y = 0.0f;
            rz = frandmod(1300);
            cand.z = rz - 635.0f;
            if (((center.x - cand.x) * (center.x - cand.x)) + ((center.z - cand.z) * (center.z - cand.z)) < 342225.0f) {
                ok1 = 1;
            } else {
                ok1 = 0;
            }
        } while (ok1 == 0);
        for (i = 0; i < 48; i++) {
            if (lbl_1_bss_754[i] != NULL) {
                ent = lbl_1_bss_754[i]->data;
                if (((ent->pos.x - cand.x) * (ent->pos.x - cand.x)) + ((ent->pos.z - cand.z) * (ent->pos.z - cand.z)) < 5625.0f) {
                    ok3 = 1;
                } else {
                    ok3 = 0;
                }
                if (ok3 != 0) {
                    break;
                }
            }
        }
    } while (i != 48);
    target->x = cand.x;
    target->y = 0.0f;
    target->z = cand.z;
    // ORIGINAL BUG: the original has no return statement here (r3 is left undefined); callers test it.
    return 1;
}

static s32 fn_1_1894(OMOBJ *obj)
{
    float limit = 25.001f;
    M559Player *player = obj->data;
    HuVecF dir;
    struct {
        float x;
        float z;
        float pad;
    } v;

    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECSquareMag(&dir) < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    v.x = dir.x;
    v.z = dir.z;
    player->stkX = (s8)(56.0f * v.x);
    player->stkY = (s8)(56.0f * -v.z);
    return 0;
}

static s32 fn_1_19D8(OMOBJ *obj)
{
    float limit = 25.001f;
    M559Player *player = obj->data;
    HuVecF dir;
    struct {
        float x;
        float z;
        float pad;
    } v;

    PSVECSubtract(&player->target, &player->pos, &dir);
    dir.y = 0.0f;
    if (PSVECSquareMag(&dir) < limit) {
        return 1;
    }
    PSVECNormalize(&dir, &dir);
    v.x = dir.x;
    v.z = dir.z;
    player->stkX = (s8)(56.0f * v.x);
    player->stkY = (s8)(56.0f * -v.z);
    return 0;
}

static void fn_1_1B1C(M559Player *player, OMOBJ *obj)
{
    float sumsq;
    float diff;
    float res;
    float rot;
    float fin;
    float ang;
    s32 motNo;

    player->vel.x = 0.0f;
    player->vel.y = 0.0f;
    player->vel.z = 0.0f;
    player->vel.x = player->stkX * 0.25f;
    player->vel.z = -player->stkY * 0.25f;
    motNo = 1;
    sumsq = (player->vel.x * player->vel.x) + (player->vel.z * player->vel.z);
    player->speed = sqrtf(sumsq);
    if (0.0f < player->speed) {
        if (10.0f <= player->speed) {
            player->vel.x /= player->speed;
            player->vel.z /= player->speed;
            player->speed = 10.0f;
            player->vel.x = 10.0f * player->vel.x;
            player->vel.z = 10.0f * player->vel.z;
        }
        ang = 180.0 * (atan2(player->vel.x, player->vel.z) / 3.141592653589793);
        rot = player->rot.y;
        diff = fmod(ang - rot, 360.0);
        if (0.0f > diff) {
            diff += 360.0f;
        }
        if (180.0f < diff) {
            diff -= 360.0f;
        }
        res = fmod(rot + (diff * 0.4f), 360.0);
        if (0.0f > res) {
            res += 360.0f;
        }
        fin = res;
        player->rot.y = fin;
        if (7.0f <= player->speed) {
            motNo = 5;
        } else {
            motNo = 4;
        }
    }
    PSVECAdd(&player->pos, &player->vel, &player->pos);
    fn_1_1F28(player);
    fn_1_29D8(obj);
    if (player->motNo != motNo) {
        player->motNo = motNo;
        Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[player->motNo], 0.0f, 8.0f, 0x40000001);
    }
}

static void fn_1_1F28(M559Player *player)
{
    float x;
    float z;
    float dist;

    x = player->pos.x;
    z = player->pos.z;
    dist = sqrtf((x * x) + (z * z));
    if (585.0f < dist) {
        x /= dist;
        z /= dist;
        player->pos.x = 585.0f * x;
        player->pos.z = 585.0f * z;
    }
}

static void fn_1_20D8(s16 mode, s16 frameNo)
{
    lbl_1_bss_746[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720000, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720001, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720002, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720003, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720004, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720005, HU_MEMNUM_OVL, HEAP_MODEL));
    lbl_1_bss_746[6] = Hu3DModelCreate(HuDataSelHeapReadNum(0x720009, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(lbl_1_bss_746[4], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_746[5], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_746[6], 0x40000002);
    Hu3DModelShadowMapSet(lbl_1_bss_746[0]);
    Hu3DModelLayerSet(lbl_1_bss_746[0], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[1], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[2], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[3], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[4], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[5], 1);
    Hu3DModelLayerSet(lbl_1_bss_746[6], 1);
    Hu3DModelAttrSet(lbl_1_bss_746[2], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_746[6], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_746[6], 1);
    Hu3DCameraPosSetV(1, &lbl_1_bss_2C, &lbl_1_bss_20, &lbl_1_bss_14);
    HuPrcVSleep();
    lbl_1_bss_10 = Hu3DModelCameraCreate(lbl_1_bss_12, 1);
    Hu3DMotionSpeedSet(lbl_1_bss_10, 1.0f);
    Hu3DCameraMotionStart(lbl_1_bss_10, 1);
    Hu3DModelAttrReset(lbl_1_bss_746[4], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_746[5], 0x40000002);
    fn_1_40A4();
    fn_1_413C();
    fn_1_5578();
    MgSeqModeNext();
}

static void fn_1_23C8(s16 mode, s16 frameNo)
{
    M559Boss *boss;
    s32 i;
    s32 j;
    M559Player *player;

    boss = (*lbl_1_bss_9A8)->data;
    for (i = 0; (float)i < lbl_1_bss_C; i++) {
        if (i == 20) {
            for (j = 0; j < 4; j++) {
                player = lbl_1_bss_9AC[j]->data;
                player->state = 1;
            }
        }
        if (i == 80) {
            boss->state = 1;
        }
        if (i == 140) {
            lbl_1_bss_4 = HuAudFXPlayPan(0x97C, 0x37);
        }
        if (i == 280) {
            HuAudFXStop(lbl_1_bss_4);
        }
        if (i == 305) {
            HuAudFXPlay(0x97D);
            HuAudFXPlay(0x97E);
            for (j = 0; j < 4; j++) {
                player = lbl_1_bss_9AC[j]->data;
                omVibrate(player->no, 30, 12, 0);
            }
        }
        if (i == 445) {
            HuAudFXPlay(0x97F);
            for (j = 0; j < 4; j++) {
                player = lbl_1_bss_9AC[j]->data;
                omVibrate(player->no, 30, 12, 0);
            }
        }
        if (i == 400) {
            boss->state = 3;
        }
        if (i == 340) {
            Hu3DMotionTimeSet(lbl_1_bss_746[6], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_746[6], 0x40000002);
            Hu3DModelAttrReset(lbl_1_bss_746[6], 1);
        }
        HuPrcVSleep();
    }
    MgSeqModeNext();
}

static void fn_1_25F8(s16 mode, s16 frameNo)
{
    fn_1_29D4();
    if (MgSeqFrameNoGet() == 5) {
        fn_1_54C4();
        lbl_1_bss_40 = HuAudFXPlay(0x981);
    }
    if (MgSeqFrameNoGet() == 200) {
        fn_1_5514();
    }
    if (MgSeqFrameNoGet() == 330) {
        MgSeqModeNext();
    }
}

static void fn_1_265C(s16 mode, s16 frameNo)
{
    M559Player *player;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        fn_1_55A8();
        HuAudFXFadeOut(lbl_1_bss_40, 100);
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_9AC[i]->data;
            if (player->out == 0) {
                fn_1_2948(lbl_1_bss_9AC[i], 1, 8.0f, 0x40000001);
            }
        }
    }
}

static void fn_1_2714(s16 mode, s16 frameNo)
{
    M559Player *player;
    s32 i;

    if (MgSeqFrameNoGet() == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_9AC[i]->data;
            player->state = 5;
            player->saveRotY = player->rot.y;
            player->timer = 0;
        }
    }
    if (MgSeqFrameNoGet() > 60) {
        MgSeqModeNext();
    }
}

static void fn_1_27A0(s16 mode, s16 frameNo)
{
    M559Boss *boss;
    M559Player *player;
    s32 i;
    s32 no;

    boss = (*lbl_1_bss_9A8)->data;
    if (MgSeqFrameNoGet() == 0) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_9AC[i]->data;
            if (player->out == 0) {
                fn_1_2948(lbl_1_bss_9AC[player->no], 2, 8.0f, 0);
                no = player->no;
                if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                    GwPlayer[no].mgCoinBonus = 10;
                }
            } else {
                Hu3DMotionOverlaySet(*lbl_1_bss_9AC[player->no]->mdlId, *lbl_1_bss_9AC[player->no]->mtnId);
            }
        }
        if (fn_1_542C() != 0) {
            fn_1_3854(*lbl_1_bss_9A8, 4, 8.0f, 0);
            HuAudJinglePlay(0x7B);
            return;
        }
        fn_1_3854(*lbl_1_bss_9A8, 3, 8.0f, 0);
        HuAudJinglePlay(0x7A);
    }
}

static void fn_1_2948(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M559Player *player = obj->data;

    if (player->motNo != motNo) {
        player->motNo = motNo;
        CharMotionShiftSet(player->charNo, obj->mtnId[player->motNo], 0.0f, speed, attr);
    }
}

static void fn_1_29D4(void)
{
}

static void fn_1_29D8(OMOBJ *obj)
{
    M559Player *player = obj->data;
    M559Player *other;
    HuVecF diff;
    HuVecF dir;
    HuVecF a;
    HuVecF b;
    float mag;
    float otherMag;
    float dist;
    float ratio;
    s32 i;

    PSVECSubtract(&player->pos, &player->prevPos, &diff);
    mag = PSVECMag(&diff);
    if (mag != 0.0f) {
        for (i = 0; i < 4; i++) {
            if (i != player->no) {
                other = lbl_1_bss_9AC[i]->data;
                a.x = player->pos.x;
                a.y = player->pos.y;
                a.z = player->pos.z;
                a.y = 0.0f;
                b.x = other->pos.x;
                b.y = other->pos.y;
                b.z = other->pos.z;
                b.y = 0.0f;
                PSVECSubtract(&a, &b, &diff);
                dist = PSVECMag(&diff);
                if (!(dist >= 99.5f)) {
                    PSVECSubtract(&other->pos, &other->prevPos, &diff);
                    otherMag = PSVECMag(&diff);
                    PSVECSubtract(&a, &b, &dir);
                    PSVECNormalize(&dir, &dir);
                    dist = 100.0f - dist;
                    ratio = ((0.6f * otherMag) + (0.4f * mag)) / (mag + otherMag);
                    player->pos.x += ratio * (dist * dir.x);
                    player->pos.y += ratio * (dist * dir.y);
                    player->pos.z += ratio * (dist * dir.z);
                    ratio = ((0.6f * mag) + (0.4f * mag)) / (mag + otherMag);
                    if (other->out == 0) {
                        other->pos.x += ratio * (dist * -dir.x);
                        other->pos.y += ratio * (dist * -dir.y);
                        other->pos.z += ratio * (dist * -dir.z);
                    }
                    fn_1_29D8(lbl_1_bss_9AC[i]);
                }
            }
        }
    }
}

static void fn_1_2CA8(void)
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
        omCameraViewSet(&lbl_1_data_50);
    }
}

static void fn_1_3068(OMOBJ *obj)
{
    M559Boss *boss = obj->data;
    HU3DMODELID effMdl;
    s32 i;
    M559ParHook *par;
    HU3DMODEL *m;
    HU3DMODEL *m2;
    s16 a;
    s16 b;
    M559ParFunc fn;
    u8 bl;
    s16 c;
    s16 d;

    *obj->mdlId = Hu3DModelCreate(HuDataSelHeapReadNum(0x72000A, HU_MEMNUM_OVL, HEAP_MODEL));
    for (i = 0; i < 5; i++) {
        obj->mtnId[i] = Hu3DJointMotion(*obj->mdlId, HuDataSelHeapReadNum(lbl_1_data_3C[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    boss->motNo = 5;
    fn_1_3854(obj, 0, 0.0f, 0x40000001);
    boss->mdl = *obj->mdlId;
    boss->pos.x = lbl_1_data_CC.x;
    boss->pos.y = lbl_1_data_CC.y;
    boss->pos.z = lbl_1_data_CC.z;
    boss->rot.x = 0.0f;
    boss->rot.y = -90.0f;
    boss->rot.z = 0.0f;
    boss->state = 0;
    boss->timer = 0;
    boss->effMdl = -1;
    Hu3DModelShadowSet(*obj->mdlId);
    Hu3DModelLayerSet(*obj->mdlId, 4);
    effMdl = fn_1_7368(lbl_1_bss_0, 0, 0, 0x200, 40.0f, 0x40, 0x40);
    a = effMdl;
    m = &Hu3DData[a];
    par = m->hookData;
    fn = fn_1_6678;
    par->func = fn;
    b = effMdl;
    m2 = &Hu3DData[b];
    bl = 0;
    ((M559ParHook *)m2->hookData)->blend = bl;
    Hu3DModelLayerSet(effMdl, 4);
    c = effMdl;
    d = c;
    boss->effMdl = d;
    omSetTra(obj, boss->pos.x, boss->pos.y, boss->pos.z);
    omSetRot(obj, boss->rot.x, boss->rot.y, boss->rot.z);
    omSetSca(obj, 1.5f, 1.5f, 1.5f);
    obj->objFunc = fn_1_32D0;
}

static void fn_1_32D0(OMOBJ *obj)
{
    M559Boss *boss;
    HuVecF hookPos;
    HuVecF headPos;
    HuVecF dir;
    Mtx mtx;
    Mtx mtx2;
    float angle;
    s32 emit;
    s16 mdlA;
    s16 mdlB;
    s16 effMdl;
    s16 i;
    s16 j;
    s32 killed;
    s16 killMdl;
    HU3DMODEL *model;
    M559ParHook *par;
    M559Par *slot;
    M559Par *ret;
    M559Par *p;
    HU3DMODEL *killModel;
    M559ParHook *killPar;

    emit = 0;
    boss = obj->data;
    switch (boss->state) {
        case 2:
        case 0:
            break;
        case 1:
            fn_1_3854(obj, 2, 8.0f, 0);
            if (boss->timer > 100) {
                boss->timer = 0;
                fn_1_3854(obj, 0, 8.0f, 0x40000001);
                boss->state = 0;
            } else {
                if (boss->timer >= 30 && boss->timer < 90) {
                    Hu3DModelAttrSet(*obj->mdlId, 0x40000002);
                    emit = 1;
                    if (boss->timer == 30) {
                        lbl_1_bss_8 = HuAudFXPlayPan(0x97B, fn_1_55D8(&boss->pos));
                    }
                } else if (boss->timer == 90) {
                    Hu3DModelAttrReset(*obj->mdlId, 0x40000002);
                    emit = 0;
                    HuAudFXStop(lbl_1_bss_8);
                }
                boss->timer++;
            }
            break;
        case 3:
            boss->pos.x = lbl_1_data_D8.x;
            boss->pos.y = lbl_1_data_D8.y;
            boss->pos.z = lbl_1_data_D8.z;
            boss->rot.y = 0.0f;
            boss->state = 0;
            break;
    }
    if (boss->effMdl >= 0) {
        if (emit != 0) {
            mdlA = *obj->mdlId;
            Hu3DModelObjMtxGet(mdlA, "g000m0-itemhook_M", mtx);
            hookPos.x = mtx[0][3];
            hookPos.y = mtx[1][3];
            hookPos.z = mtx[2][3];
            mdlB = *obj->mdlId;
            Hu3DModelObjMtxGet(mdlB, "g000m0-ns_hed", mtx2);
            headPos.x = mtx2[0][3];
            headPos.y = mtx2[1][3];
            headPos.z = mtx2[2][3];
            headPos.y += 100.0f;
            PSVECSubtract(&hookPos, &headPos, &dir);
            angle = 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
            // Hand-expanded fn_1_7C28(boss->effMdl, 1, &hookPos, angle, 250.0f, 0.0f), which inlines fn_1_79C0
            effMdl = boss->effMdl;
            {
                GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
                for (i = 0; i < 1; i++) {
                    model = &Hu3DData[effMdl];
                    par = model->hookData;
                    if (par->kill != 0) {
                        ret = 0;
                        goto slotDone;
                    }
                    for (j = 0, slot = par->par; j < par->maxCnt; j++, slot++) {
                        if (slot->idx < 0) {
                            break;
                        }
                    }
                    if (j == par->maxCnt) {
                        ret = 0;
                        goto slotDone;
                    }
                    par->color[j] = color;
                    slot->pos = hookPos;
                    slot->scale = 0.0f;
                    slot->zRot = 0.0f;
                    slot->frame = 0;
                    slot->unk0 = 0;
                    slot->idx = j;
                    ret = slot;
slotDone:
                    p = ret;
                    if (p == 0) {
                        break;
                    }
                    p->origin = hookPos;
                    p->dist = 0.0f;
                    p->angle = angle;
                    p->speed = 10.0f;
                    p->maxDist = 250.0f;
                    p->targetY = 0.0f;
                    p->angleOfs = (20.0f * frandf()) - 10.0f;
                    p->speed *= 0.8f + (0.4f * frandf());
                    p->maxDist *= 0.9f + (0.3f * frandf());
                }
            }
        }
        // Hand-expanded fn_1_7B6C(boss->effMdl)
        killMdl = boss->effMdl;
        killModel = &Hu3DData[killMdl];
        killPar = killModel->hookData;
        if (killPar->kill != 0 && killPar->liveCnt == 0) {
            HuMemDirectFree(killPar->par);
            HuMemDirectFree(killPar->vtx);
            HuMemDirectFree(killPar->color);
            HuMemDirectFree(killPar->uv);
            HuMemDirectFree(killPar->uvTbl);
            HuMemDirectFree(killPar->dl);
            HuSprAnimKill(killPar->anim);
            HuMemDirectFree(killModel->hookData);
            Hu3DModelKill(killMdl);
            killed = 1;
        } else {
            killed = 0;
        }
        if (killed != 0) {
            boss->effMdl = -1;
        }
    }
    omSetTra(obj, boss->pos.x, boss->pos.y, boss->pos.z);
    omSetRot(obj, boss->rot.x, boss->rot.y, boss->rot.z);
}

static void fn_1_3854(OMOBJ *obj, s32 motNo, float speed, u32 attr)
{
    M559Boss *boss = obj->data;

    if (boss->motNo != motNo) {
        boss->motNo = motNo;
        Hu3DMotionShiftSet(*obj->mdlId, obj->mtnId[motNo], 0.0f, speed, attr);
        if (boss->motNo == 3) {
            HuAudFXPlayPan(0x2C9, fn_1_55D8(&boss->pos));
        }
        if (boss->motNo == 4) {
            HuAudFXPlayPan(0x2CA, fn_1_55D8(&boss->pos));
        }
    }
}

static s32 fn_1_3918(s32 quad, float x, float z)
{
    if (quad == 0) {
        if (x < 0.0f && z < 0.0f) {
            return 1;
        }
        return 0;
    } else if (quad == 1) {
        if (x > 0.0f && z < 0.0f) {
            return 1;
        }
        return 0;
    } else if (quad == 2) {
        if (x < 0.0f && z > 0.0f) {
            return 1;
        }
        return 0;
    } else if (quad == 3) {
        if (x > 0.0f && z > 0.0f) {
            return 1;
        }
        return 0;
    }
    // The original has no return here (quad is always 0..3, so this is never reached).
}

static void fn_1_3A1C(void)
{
    HuVecF cand;
    HuVecF center;
    s32 inRange;
    s32 quad;
    s32 n;
    s32 idx;
    u32 rx;
    u32 rz;
    float px;
    float pz;

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    idx = 0;
    for (quad = 0; quad < 4; quad++) {
        for (n = 0; n < 24; n++) {
            do {
                do {
                    rx = frandmod(1300);
                    cand.x = rx - 635.0f;
                    cand.y = 800.0f;
                    rz = frandmod(1300);
                    cand.z = rz - 635.0f;
                    if (((center.x - cand.x) * (center.x - cand.x)) + ((center.z - cand.z) * (center.z - cand.z)) < 403225.0f) {
                        inRange = 1;
                    } else {
                        inRange = 0;
                    }
                } while (inRange == 0);
                pz = cand.z;
                px = cand.x;
            } while (fn_1_3918(quad, px, pz) == 0);
            lbl_1_bss_288[idx].x = cand.x;
            lbl_1_bss_288[idx].y = 800.0f;
            lbl_1_bss_288[idx].z = cand.z;
            idx++;
        }
    }
    for (n = 0; n < 4; n++) {
        lbl_1_bss_288[idx].x = lbl_1_data_9C[n].x;
        lbl_1_bss_288[idx].y = lbl_1_data_9C[n].y;
        lbl_1_bss_288[idx].z = lbl_1_data_9C[n].z;
        idx++;
    }
}

static void fn_1_3DA8(void)
{
    HuVecF cand;
    HuVecF center;
    s32 idx;
    s32 quad;
    s32 n;
    s32 inRange;
    u32 rx;
    u32 rz;
    float px;
    float pz;

    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    idx = 0;
    for (quad = 0; quad < 4; quad++) {
        for (n = 0; n < 12; n++) {
            do {
                do {
                    rx = frandmod(1300);
                    cand.x = rx - 635.0f;
                    cand.y = 800.0f;
                    rz = frandmod(1300);
                    cand.z = rz - 635.0f;
                    if (((center.x - cand.x) * (center.x - cand.x)) + ((center.z - cand.z) * (center.z - cand.z)) < 403225.0f) {
                        inRange = 1;
                    } else {
                        inRange = 0;
                    }
                } while (inRange == 0);
                pz = cand.z;
                px = cand.x;
            } while (fn_1_3918(quad, px, pz) == 0);
            lbl_1_bss_48[idx].x = cand.x;
            lbl_1_bss_48[idx].y = 800.0f;
            lbl_1_bss_48[idx].z = cand.z;
            idx++;
        }
    }
}

static void fn_1_40A4(void)
{
    float x;
    float z;
    s32 i;

    for (i = 0; i < 100; i++) {
        x = lbl_1_bss_288[i].x;
        z = lbl_1_bss_288[i].z;
        fn_1_41D4(x, 800.0f, z);
    }
}

static void fn_1_413C(void)
{
    float x;
    float z;
    s32 i;

    for (i = 0; i < 48; i++) {
        x = lbl_1_bss_48[i].x;
        z = lbl_1_bss_48[i].z;
        fn_1_4910(x, 800.0f, z);
    }
}

static void fn_1_41D4(float x, float y, float z)
{
    M559Item *item;
    OMOBJ *obj;
    s32 r0_;
    s32 r1_;

    if (lbl_1_bss_73C <= 99) {
        obj = omAddObjEx(lbl_1_bss_BB4, 0x65, 1, 0, 1, fn_1_4364);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M559Item), HU_MEMNUM_OVL);
        item = obj->data;
        item->start.x = item->pos.x = x;
        item->start.y = item->pos.y = y;
        item->start.z = item->pos.z = z;
        item->rot.x = 0.0f;
        item->rot.y = 0.0f;
        item->rot.z = 0.0f;
        item->scale.x = item->scale.y = item->scale.z = 1.0f;
        item->state = 0;
        r0_ = frandmod(45);
        item->delay = r0_ + 15;
        item->timer = 0;
        r1_ = frandmod(20) + 80;
        item->fallTime = r1_;
        item->fallSpeed = item->pos.y / item->fallTime;
        lbl_1_bss_73C++;
    }
}

static void fn_1_4364(OMOBJ *obj)
{
    M559Item *item = obj->data;
    s32 i;

    item->mdl = Hu3DModelLink(lbl_1_bss_742);
    item->shadowMdl = Hu3DModelLink(lbl_1_bss_740);
    item->unk54 = 0.0f;
    Hu3DModelAttrSet(item->mdl, 0x40000001);
    Hu3DModelLayerSet(item->mdl, 5);
    Hu3DModelLayerSet(item->shadowMdl, 2);
    Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
    Hu3DModelPosSet(item->shadowMdl, item->pos.x, 0.2f, item->pos.z);
    Hu3DModelScaleSet(item->shadowMdl, 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(item->mdl, frandmod(Hu3DMotionMaxTimeGet(item->mdl)));
    for (i = 0; i < 100; i++) {
        if (NULL == lbl_1_bss_814[i]) {
            lbl_1_bss_814[i] = obj;
            break;
        }
    }
    Hu3DModelAttrSet(item->mdl, 1);
    Hu3DModelAttrSet(item->shadowMdl, 1);
    obj->objFunc = fn_1_4504;
}

static void fn_1_4504(OMOBJ *obj)
{
    M559Item *item = obj->data;
#ifdef TARGET_PC
    M559Item last;
#endif
    M559Player *player;
    s16 pan;
    s32 i;
    s32 hit;

    switch (item->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(item->mdl, 1);
            Hu3DModelAttrReset(item->shadowMdl, 1);
            item->timer++;
            if (item->timer > item->delay) {
                item->timer = 0;
                item->state = 2;
            }
            break;
        case 2:
            item->pos.y -= item->fallSpeed;
            if (item->pos.y < 0.0f) {
                item->pos.y = 0.0f;
                item->state = 3;
                item->timer = 0;
                if (lbl_1_bss_3C == 0) {
                    lbl_1_bss_3C = 1;
                    HuAudFXPlay(0x982);
                }
            } else {
                item->timer++;
            }
            break;
        case 3:
            item->timer++;
            if (item->timer > 60) {
                item->timer = 0;
                item->state = 4;
            }
            if (item->timer & 1) {
                Hu3DModelAttrSet(item->mdl, 1);
                Hu3DModelAttrSet(item->shadowMdl, 1);
            } else {
                Hu3DModelAttrReset(item->mdl, 1);
                Hu3DModelAttrReset(item->shadowMdl, 1);
            }
            break;
        case 4:
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *item;
            item = &last;
#endif
            fn_1_4848(obj);
            break;
    }
    if (item->pos.y < 150.0f) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_9AC[i]->data;
            if (((player->pos.x - item->pos.x) * (player->pos.x - item->pos.x)) + ((player->pos.z - item->pos.z) * (player->pos.z - item->pos.z)) < 3025.0f) {
                hit = 1;
            } else {
                hit = 0;
            }
            if (hit != 0 && player->out == 0) {
                player->state = 3;
                player->out = 1;
                Hu3DModelAttrReset(player->shadowMdl, 1);
                Hu3DModelAttrReset(player->shadowMdl, 0x40000002);
                omVibrate(player->no, 30, 12, 0);
                pan = fn_1_55D8(&player->pos);
                HuAudFXPlayVolPan(0x983, fn_1_5654(&player->pos), pan);
            }
        }
    }
    Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
    item->shadowScale = 0.3f + (1.0f - (item->pos.y / item->start.y));
    Hu3DModelScaleSet(item->shadowMdl, item->shadowScale, 1.0f, item->shadowScale);
    Hu3DModelPosSet(item->shadowMdl, item->pos.x, 0.2f, item->pos.z);
}

static void fn_1_4848(OMOBJ *obj)
{
    M559Item *item = obj->data;
    s32 i;

    Hu3DModelKill(item->mdl);
    Hu3DModelKill(item->shadowMdl);
    for (i = 0; i < 100; i++) {
        if (obj == lbl_1_bss_814[i]) {
            lbl_1_bss_814[i] = NULL;
            break;
        }
    }
    lbl_1_bss_73C--;
    omDelObjEx(lbl_1_bss_BB4, obj);
}

static void fn_1_4910(float x, float y, float z)
{
    M559Item *item;
    OMOBJ *obj;
    s32 r0_;
    s32 r1_;

    if (lbl_1_bss_738 <= 47) {
        obj = omAddObjEx(lbl_1_bss_BB4, 0x66, 1, 0, 2, fn_1_4A9C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M559Item), HU_MEMNUM_OVL);
        item = obj->data;
        item->start.x = item->pos.x = x;
        item->start.y = item->pos.y = y;
        item->start.z = item->pos.z = z;
        item->rot.x = 0.0f;
        item->rot.y = 0.0f;
        item->rot.z = 0.0f;
        item->scale.x = item->scale.y = item->scale.z = 1.0f;
        item->state = 0;
        r0_ = frandmod(45);
        item->delay = r0_;
        item->timer = 0;
        r1_ = frandmod(20) + 60;
        item->fallTime = r1_;
        item->fallSpeed = item->pos.y / item->fallTime;
        lbl_1_bss_738++;
    }
}

static void fn_1_4A9C(OMOBJ *obj)
{
    M559Item *item = obj->data;
    s32 i;

    item->mdl = Hu3DModelLink(lbl_1_bss_742);
    item->shadowMdl = Hu3DModelLink(lbl_1_bss_740);
    item->unk54 = 0.0f;
    Hu3DModelAttrSet(item->mdl, 0x40000001);
    Hu3DModelLayerSet(item->mdl, 5);
    Hu3DModelLayerSet(item->shadowMdl, 2);
    Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
    Hu3DModelPosSet(item->shadowMdl, item->pos.x, 0.2f, item->pos.z);
    Hu3DModelScaleSet(item->shadowMdl, 0.0f, 0.0f, 0.0f);
    Hu3DMotionTimeSet(item->mdl, frandmod(Hu3DMotionMaxTimeGet(item->mdl)));
    for (i = 0; i < 48; i++) {
        if (NULL == lbl_1_bss_754[i]) {
            lbl_1_bss_754[i] = obj;
            break;
        }
    }
    Hu3DModelAttrSet(item->mdl, 1);
    Hu3DModelAttrSet(item->shadowMdl, 1);
    obj->objFunc = fn_1_4C3C;
}

static void fn_1_4C3C(OMOBJ *obj)
{
    M559Item *item = obj->data;
#ifdef TARGET_PC
    M559Item last;
#endif
    M559Player *player;
    s16 pan;
    s32 i;
    s32 hit;

    switch (item->state) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(item->mdl, 1);
            Hu3DModelAttrReset(item->shadowMdl, 1);
            item->timer++;
            if (item->timer > item->delay) {
                item->timer = 0;
                item->state = 2;
            }
            break;
        case 2:
            item->pos.y -= item->fallSpeed;
            if (item->pos.y < 0.0f) {
                item->pos.y = 0.0f;
                item->state = 3;
                item->timer = 0;
                if (lbl_1_bss_38 == 0) {
                    lbl_1_bss_38 = 1;
                    HuAudFXPlay(0x982);
                }
            } else {
                item->timer++;
            }
            break;
        case 3:
            item->timer++;
            if (item->timer > 60) {
                item->timer = 0;
                item->state = 4;
            }
            if (item->timer & 1) {
                Hu3DModelAttrSet(item->mdl, 1);
                Hu3DModelAttrSet(item->shadowMdl, 1);
            } else {
                Hu3DModelAttrReset(item->mdl, 1);
                Hu3DModelAttrReset(item->shadowMdl, 1);
            }
            break;
        case 4:
#ifdef TARGET_PC /* the call frees the block, which is read on to the end of the function */
            last = *item;
            item = &last;
#endif
            fn_1_4F70(obj);
            break;
    }
    if (item->pos.y < 150.0f) {
        for (i = 0; i < 4; i++) {
            player = lbl_1_bss_9AC[i]->data;
            if (((player->pos.x - item->pos.x) * (player->pos.x - item->pos.x)) + ((player->pos.z - item->pos.z) * (player->pos.z - item->pos.z)) < 3025.0f) {
                hit = 1;
            } else {
                hit = 0;
            }
            if (hit != 0 && player->out == 0) {
                player->state = 3;
                player->out = 1;
                Hu3DModelAttrReset(player->shadowMdl, 1);
                Hu3DModelAttrReset(player->shadowMdl, 0x40000002);
                omVibrate(player->no, 30, 12, 0);
                pan = fn_1_55D8(&player->pos);
                HuAudFXPlayVolPan(0x983, fn_1_5654(&player->pos), pan);
            }
        }
    }
    Hu3DModelPosSet(item->mdl, item->pos.x, item->pos.y, item->pos.z);
    item->shadowScale = 1.3f - (item->pos.y / item->start.y);
    Hu3DModelScaleSet(item->shadowMdl, item->shadowScale, 1.0f, item->shadowScale);
    Hu3DModelPosSet(item->shadowMdl, item->pos.x, 0.2f, item->pos.z);
}

static void fn_1_4F70(OMOBJ *obj)
{
    M559Item *item = obj->data;
    s32 i;

    Hu3DModelKill(item->mdl);
    Hu3DModelKill(item->shadowMdl);
    for (i = 0; i < 48; i++) {
        if (obj == lbl_1_bss_754[i]) {
            lbl_1_bss_754[i] = NULL;
            break;
        }
    }
    lbl_1_bss_738--;
    omDelObjEx(lbl_1_bss_BB4, obj);
}

static void fn_1_5038(OMOBJ *obj)
{
    M559Player *player = obj->data;
    char **eyes;
    HSFDATA *hsf;
    u32 j;
    s32 darken = 1;
    HU3DMODEL *model;
    s32 i;
    HSFMATERIAL *mat;
    HSFATTRIBUTE *attr;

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

static float fn_1_5308(s32 from, s32 to, s32 div)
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
    res = diff / div;
    return res;
}

static s32 fn_1_542C(void)
{
    M559Player *players[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        players[i] = lbl_1_bss_9AC[i]->data;
    }
    if (players[0]->out == 0 && players[1]->out == 0 && players[2]->out == 0 && players[3]->out == 0) {
        return 1;
    }
    return 0;
}

static void fn_1_54C4(void)
{
    M559Item *item;
    s32 i;

    for (i = 0; i < 100; i++) {
        item = lbl_1_bss_814[i]->data;
        item->state = 1;
    }
}

static void fn_1_5514(void)
{
    M559Item *item;
    s32 i;

    for (i = 0; i < 48; i++) {
        item = lbl_1_bss_754[i]->data;
        item->state = 1;
    }
}

static void fn_1_5564(s32 *arg)
{
    lbl_1_bss_44 = -1;
}

static void fn_1_5578(void)
{
    lbl_1_bss_44 = HuAudSStreamPlay(0x3F);
}

static void fn_1_55A8(void)
{
    HuAudSStreamFadeOut(lbl_1_bss_44, 100);
}

static s16 fn_1_55D8(HuVecF *pos)
{
    HuVecF scr;
    s16 pan;

    Hu3D3Dto2D(pos, 1, &scr);
    pan = 32.0f + (64.0f * (scr.x / 576.0f));
    return pan;
}

static s16 fn_1_5654(HuVecF *pos)
{
    HuVecF scr;
    s16 vol;

    Hu3D3Dto2D(pos, 1, &scr);
    vol = 64.0f + (63.0f * (scr.y / 480.0f));
    return vol;
}

// ---- helper library (linked list, particles, camera eases) ----
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

static void fn_1_56D0(void)
{
    lbl_1_bss_BB8.prev = NULL;
    lbl_1_bss_BB8.next = NULL;
}

static void fn_1_56F4(u16 id, s16 val)
{
    M559Node *node;
    M559Node *head;
    M559Node *old;

    node = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M559Node), HU_MEMNUM_OVL);
    node->id = id;
    node->val = val;
    head = &lbl_1_bss_BB8;
    old = head->next;
    head->next = node;
    if (NULL != old) {
        old->prev = node;
    }
    node->prev = head;
    node->next = old;
}

static s16 fn_1_577C(s16 id)
{
    M559Node *node;
    M559Node *prev;
    M559Node *next;
    s16 val;

    for (node = lbl_1_bss_BB8.next; NULL != node; node = node->next) {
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

static void fn_1_5820(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        lbl_1_bss_9B0[i].id = 0;
        lbl_1_bss_9B0[i].mdl = -1;
    }
}

static s16 fn_1_5878(u32 id)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (id == lbl_1_bss_9B0[i].id) {
            return Hu3DModelLink(lbl_1_bss_9B0[i].mdl);
        }
    }
    for (i = 0; i < 32; i++) {
        if (lbl_1_bss_9B0[i].id == 0) {
            lbl_1_bss_9B0[i].id = id;
            lbl_1_bss_9B0[i].mdl = Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
            return lbl_1_bss_9B0[i].mdl;
        }
    }
    return Hu3DModelCreate(HuDataSelHeapReadNum(id, HU_MEMNUM_OVL, HEAP_MODEL));
}

static void fn_1_598C(float t, HuVecF *a, HuVecF *b, HuVecF *out)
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

static void fn_1_5AE8(HuVecF *pos, HuVecF *up, HuVecF *target)
{
    Hu3DCameraPosSetV(1, pos, up, target);
    lbl_1_bss_BA8 = *pos;
    lbl_1_bss_B90 = *target;
}

static s32 fn_1_5B74(float t, HuVecF *up)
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
    pos.x = lbl_1_bss_BA8.x + (ease * (lbl_1_bss_B9C.x - lbl_1_bss_BA8.x));
    pos.y = lbl_1_bss_BA8.y + (ease * (lbl_1_bss_B9C.y - lbl_1_bss_BA8.y));
    pos.z = lbl_1_bss_BA8.z + (ease * (lbl_1_bss_B9C.z - lbl_1_bss_BA8.z));
    t2 = t;
    if (1.0f < t2) {
        t2 = 1.0f;
    }
    ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
    target.x = lbl_1_bss_B90.x + (ease2 * (lbl_1_bss_B84.x - lbl_1_bss_B90.x));
    target.y = lbl_1_bss_B90.y + (ease2 * (lbl_1_bss_B84.y - lbl_1_bss_B90.y));
    target.z = lbl_1_bss_B90.z + (ease2 * (lbl_1_bss_B84.z - lbl_1_bss_B90.z));
    Hu3DCameraPosSetV(1, &pos, up, &target);
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_AB4 = 1;
    return 0;
}

static s32 fn_1_5EA8(float t, HuVecF *up)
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
        pos.x = lbl_1_bss_B54[i].x + (ease * (lbl_1_bss_B24[i].x - lbl_1_bss_B54[i].x));
        pos.y = lbl_1_bss_B54[i].y + (ease * (lbl_1_bss_B24[i].y - lbl_1_bss_B54[i].y));
        pos.z = lbl_1_bss_B54[i].z + (ease * (lbl_1_bss_B24[i].z - lbl_1_bss_B54[i].z));
        t2 = t;
        if (1.0f < t2) {
            t2 = 1.0f;
        }
        ease2 = HuSin(90.0f * t2) * HuSin(90.0f * t2);
        target.x = lbl_1_bss_AF4[i].x + (ease2 * (lbl_1_bss_AC4[i].x - lbl_1_bss_AF4[i].x));
        target.y = lbl_1_bss_AF4[i].y + (ease2 * (lbl_1_bss_AC4[i].y - lbl_1_bss_AF4[i].y));
        target.z = lbl_1_bss_AF4[i].z + (ease2 * (lbl_1_bss_AC4[i].z - lbl_1_bss_AF4[i].z));
        Hu3DCameraPosSetV(1 << i, &pos, up, &target);
    }
    if (1.0f <= t) {
        return 1;
    }
    lbl_1_bss_AB4 = 1;
    return 0;
}

static float fn_1_628C(float from, float to, float rate)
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

static void fn_1_6390(s32 fade)
{
    if (lbl_1_bss_AB8[0] >= 0) {
        if (fade < 0) {
            fade = 1000;
        }
        HuAudSeqFadeOut(lbl_1_bss_AB8[0], fade);
    }
    lbl_1_bss_AB8[0] = -1;
}

static void fn_1_63FC(s16 mdl, char *name, HuVecF *out)
{
    Mtx mtx;

    Hu3DModelObjMtxGet(mdl, name, mtx);
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

static s32 fn_1_6454(s32 min, s32 max)
{
    return min + frandmod(max - min);
}

static s32 fn_1_6490(HuVecF *a, HuVecF *b, float ra, float rb)
{
    if (((b->x - a->x) * (b->x - a->x)) + ((b->z - a->z) * (b->z - a->z)) < ((ra + rb) * (ra + rb))) {
        return 1;
    }
    return 0;
}

static s32 fn_1_64F0(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.x / 576.0f) * (max - min));
    return res;
}

static s32 fn_1_65B4(HuVecF *pos, s32 min, s32 max)
{
    HuVecF scr;
    s32 res;

    Hu3D3Dto2D(pos, 1, &scr);
    res = min + ((scr.y / 480.0f) * (max - min));
    return res;
}

static void fn_1_6678(HU3DMODEL *model, M559ParHook *par, Mtx mtx)
{
    M559Par *p;
    GXColor *col;
    float t;
    float alpha;
    float clamped;
    s16 i;

    p = par->par;
    col = par->color;
    par->liveCnt = 0;
    for (i = 0; i < par->maxCnt; i++, p++, col++) {
        if (p->idx >= 0) {
            p->dist += p->speed;
            if (p->maxDist < p->dist) {
                p->idx = -1;
            } else {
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
                } else {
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
                p->scale = 1.5 * HuSin(5.0f + (100.0f * t));
            }
        }
    }
}

static void fn_1_69D8(float *src, float *dst)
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

static void fn_1_6A54(HuVecF *src, HuVecF *dst, s16 count, float scale)
{
    s16 i;

    for (i = 0; i < count; i++, src++, dst++) {
        dst->x = src->x * scale;
        dst->y = src->y * scale;
        dst->z = src->z * scale;
    }
}

static void fn_1_6AB0(float *out, float (*tbl)[2], s16 idx, float du, float dv)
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

static void fn_1_6B54(HU3DMODEL *model, Mtx *mtx)
{
    s16 bmpFmt;
    M559ParFunc func;
    Mtx mtxIn;
    ROMtx roMtx;
    Mtx mtxRot;
    Mtx mtxCat;
    HuVecF base[4];
    HuVecF scaled[4];
    HuVecF rotated[4];
    M559ParHook *par;
    M559Par *p;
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
                    fn_1_6A54(base, scaled, 4, p->scale);
                    PSVECAdd(&scaled[0], &p->pos, vtx++);
                    PSVECAdd(&scaled[1], &p->pos, vtx++);
                    PSVECAdd(&scaled[2], &p->pos, vtx++);
                    PSVECAdd(&scaled[3], &p->pos, vtx++);
                } else {
                    fn_1_6A54(par->corner, scaled, 4, p->scale);
                    PSMTXRotRad(mtxRot, 'Z', 0.017453292f * p->zRot);
                    PSMTXConcat(mtxIn, mtxRot, mtxCat);
                    PSMTXMultVecArray(mtxCat, scaled, rotated, 4);
                    PSVECAdd(&rotated[0], &p->pos, vtx++);
                    PSVECAdd(&rotated[1], &p->pos, vtx++);
                    PSVECAdd(&rotated[2], &p->pos, vtx++);
                    PSVECAdd(&rotated[3], &p->pos, vtx++);
                }
                if (p->frame != -1) {
                    fn_1_6AB0(uv, (float (*)[2])par->uvTbl, p->frame, par->uStep, par->vStep);
                }
            }
        }
        DCFlushRangeNoSync(par->vtx, par->maxCnt * sizeof(HuVecF) * 4);
        DCFlushRangeNoSync(par->uv, par->maxCnt * 8 * 4);
        GXCallDisplayList(par->dl, par->dlSize);
    }
}

static void fn_1_729C(float *uvTbl, s16 count, s16 cols, float du, float dv)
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

static s16 fn_1_7368(ANIMDATA *anim, s32 posRef, s32 rotRef, s16 maxCnt, float size, s16 cellW, s16 cellH)
{
    HU3DMODEL *model;
    M559ParHook *par;
    HU3DMODELID mdl;
    M559Par *p;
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

    mdl = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_6B54);
    model = &Hu3DData[mdl];
    model->hookData = HuMemDirectMallocNum(HEAP_MODEL, sizeof(M559ParHook), model->mallocNo);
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
    fn_1_729C(par->uvTbl, par->frameCnt, cols, par->uStep, par->vStep);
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

static M559Par *fn_1_79C0(s16 mdl, HuVecF *pos, GXColor *color, float speed, float zRot)
{
    HU3DMODEL *model;
    M559ParHook *par;
    M559Par *p;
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

static void fn_1_7B30(s16 mdl)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M559ParHook *par = model->hookData;

    par->kill = 1;
}

static s32 fn_1_7B6C(s16 mdl)
{
    HU3DMODEL *model;
    M559ParHook *par;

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

static void fn_1_7C28(s16 mdl, s16 count, HuVecF *pos, float angle, float maxDist, float targetY)
{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    M559Par *p;
    s16 i;

    for (i = 0; i < count; i++) {
        p = fn_1_79C0(mdl, pos, &color, 0.0f, 0.0f);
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

static void fn_1_7AC8(s16 mdl, M559ParFunc func)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    M559ParHook *par = model->hookData;

    par->func = func;
}

static void fn_1_7B00(s16 mdl, u8 blend)
{
    HU3DMODEL *model = &Hu3DData[mdl];
    ((M559ParHook *)model->hookData)->blend = blend;
}

static s16 fn_1_7E88(s32 posRef, s32 rotRef, s16 maxCnt)
{
    s16 mdl;

    mdl = fn_1_7368(lbl_1_bss_0, posRef, rotRef, maxCnt, 40.0f, 0x40, 0x40);
    fn_1_7AC8(mdl, fn_1_6678);
    fn_1_7B00(mdl, 0);
    Hu3DModelLayerSet(mdl, 4);
    return mdl;
}


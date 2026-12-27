#include "REL/m516Dll.h"

#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "math.h"
#include "string.h"

// TODO(shared header): include/game/sprite.h
void HuSprTexLoad(ANIMDATA *anim, s16 bmpNo, s16 texMapId, GXTexWrapMode wrapS, GXTexWrapMode wrapT, GXTexFilter filter);

// One expanding ring (hook 1), size 0x18
typedef struct M516Ring_s {
    /* 0x00 */ s32 active;
    /* 0x04 */ GXColor color;
    /* 0x08 */ float size;
    /* 0x0C */ HuVecF pos;
} M516Ring;

// Hook 1 data, size 0xC4
typedef struct M516RingData_s {
    /* 0x00 */ ANIMDATA *anim;
    /* 0x04 */ M516Ring ring[8];
} M516RingData;

// Hook 2 data, size 0x110
typedef struct M516ShadowData_s {
    /* 0x00 */ M516ShadowRef *ref[4];
    /* 0x10 */ float sinTbl[32];
    /* 0x90 */ float cosTbl[32];
} M516ShadowData;

static void fn_1_6F84(OMOBJ *obj);
static void fn_1_6FC8(OMOBJ *obj);
static void fn_1_6FF0(OMOBJ *obj);
static void fn_1_70AC(OMOBJ *obj);
static void fn_1_7164(HU3DMODEL *modelP, Mtx *mtx);
static void fn_1_74B0(OMOBJ *obj);
static void fn_1_75E8(HU3DMODEL *modelP, Mtx *mtx);

static OMOBJ *lbl_1_bss_40;

void fn_1_6F24(HUPROCESS *proc)
{
    lbl_1_bss_40 = omAddObjEx(proc, 50, 2, 0, -1, fn_1_6F84);
    fn_1_6F84(lbl_1_bss_40);
}

void fn_1_6F80(void)
{
}

static void fn_1_6F84(OMOBJ *obj)
{
    fn_1_6FF0(obj);
    fn_1_74B0(obj);
    obj->objFunc = fn_1_6FC8;
}

static void fn_1_6FC8(OMOBJ *obj)
{
    fn_1_70AC(obj);
}

static void fn_1_6FF0(OMOBJ *obj)
{
    M516RingData *data;
    s16 mdl;
    HU3DMODEL *model;

    mdl = Hu3DHookFuncCreate(fn_1_7164);
    obj->mdlId[0] = mdl;
    Hu3DModelLayerSet(mdl, 0);
    model = &Hu3DData[mdl];
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516RingData), 0x10000000);
    model->hookData = data;
    memset(data, 0, sizeof(M516RingData));
    data->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4A0011, 0x10000000, HEAP_MODEL));
}

static void fn_1_70AC(OMOBJ *obj)
{
    s16 mdl;
    GXColor *color;
    M516RingData *data;
    s32 i;
    HU3DMODEL *model;
    M516Ring *ring;
    s32 alpha;

    mdl = obj->mdlId[0];
    model = &Hu3DData[mdl];
    data = model->hookData;
    for (i = 0; i < 8; i++) {
        ring = &data->ring[i];
        if (ring->active != 0) {
            ring->size += 5.0;
            color = &ring->color;
            alpha = color->a - 4;
            color->a = alpha;
            if (alpha <= 0) {
                ring->active = 0;
            }
        }
    }
}

static void fn_1_7164(HU3DMODEL *modelP, Mtx *mtx)
{
    M516RingData *data;
    M516Ring *ring;
    Mtx posMtx;
    s32 i;
    u32 color;
    float size;

    data = modelP->hookData;
    HuSprTexLoad(data->anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_LEQUAL, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    for (i = 0; i < 8; i++) {
        ring = &data->ring[i];
        if (ring->active != 0) {
#ifdef TARGET_PC
            color = (((u32)ring->color.r) << 24) | (((u32)ring->color.g) << 16) | (((u32)ring->color.b) << 8) | ((u32)ring->color.a); // ENDIAN: RGBA word
#else
            color = *(u32 *)&ring->color; // ENDIAN: GXColor read as packed RGBA word
#endif
            size = ring->size;
            PSMTXIdentity(posMtx);
            PSMTXTrans(posMtx, ring->pos.x, ring->pos.y, ring->pos.z);
            PSMTXConcat(*mtx, posMtx, posMtx);
            GXLoadPosMtxImm(posMtx, GX_PNMTX0);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(-size, 0.0f, -size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3f32(size, 0.0f, -size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3f32(size, 0.0f, size);
            GXColor1u32(color);
            GXTexCoord2f32(1.0f, 1.0f);
            GXPosition3f32(-size, 0.0f, size);
            GXColor1u32(color);
            GXTexCoord2f32(0.0f, 1.0f);
        }
    }
}

static void fn_1_74B0(OMOBJ *obj)
{
    M516ShadowData *data;
    s16 mdl;
    HU3DMODEL *model;
    s32 i;
    float angle;

    mdl = Hu3DHookFuncCreate(fn_1_75E8);
    obj->mdlId[1] = mdl;
    Hu3DModelLayerSet(mdl, 5);
    model = &Hu3DData[mdl];
    data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M516ShadowData), 0x10000000);
    model->hookData = data;
    memset(data, 0, sizeof(M516ShadowData));
    for (i = 0, angle = 0.0f; i < 32; i++, angle += 11.0f) {
        data->sinTbl[i] = sin((3.141592653589793 * angle) / 180.0);
        data->cosTbl[i] = cos((3.141592653589793 * angle) / 180.0);
    }
}

static void fn_1_75E8(HU3DMODEL *modelP, Mtx *mtx)
{
    M516ShadowData *data;
    M516ShadowRef *ref;
    Mtx posMtx;
    float *sinTbl;
    float *cosTbl;
    float size;
    s32 i;
    s32 j;

    data = modelP->hookData;
    sinTbl = data->sinTbl;
    cosTbl = data->cosTbl;
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    for (i = 0; i < 4; i++) {
        ref = data->ref[i];
        if (ref != NULL && ref->active != 0) {
            size = ref->size;
            PSMTXIdentity(posMtx);
            PSMTXTrans(posMtx, ref->pos->x, ref->pos->y, ref->pos->z);
            PSMTXConcat(*mtx, posMtx, posMtx);
            GXLoadPosMtxImm(posMtx, GX_PNMTX0);
            GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 34);
            GXPosition3f32(0.0f, 0.0f, 0.0f);
            GXColor1u32(0x80);
            for (j = 0; j < 32; j++) {
                GXPosition3f32(size * sinTbl[j], 0.0f, size * cosTbl[j]);
                GXColor1u32(8);
            }
            GXPosition3f32(*sinTbl * size, 0.0f, *cosTbl * size);
            GXColor1u32(8);
        }
    }
}

void fn_1_78B8(HuVecF *pos, float size)
{
    OMOBJ *obj;
    s16 mdl;
    M516RingData *data;
    HU3DMODEL *model;
    s32 i;
    M516Ring *ring;

    obj = lbl_1_bss_40;
    mdl = obj->mdlId[0];
    model = &Hu3DData[mdl];
    data = model->hookData;
    for (i = 0; i < 8; i++) {
        ring = &data->ring[i];
        if (ring->active == 0) {
            ring->active = 1;
            *(u32 *)&ring->color = 0xFFFFFFFF; // ENDIAN: GXColor written as packed RGBA word
            ring->size = size;
            ring->pos = *pos;
            return;
        }
    }
}

void fn_1_796C(M516ShadowRef *ref)
{
    OMOBJ *obj;
    s16 mdl;
    M516ShadowData *data;
    HU3DMODEL *model;
    s32 i;
    M516ShadowRef **slot;

    obj = lbl_1_bss_40;
    mdl = obj->mdlId[1];
    model = &Hu3DData[mdl];
    data = model->hookData;
    slot = data->ref;
    for (i = 0; i < 4; i++, slot++) {
        if (*slot == NULL) {
            *slot = ref;
            return;
        }
    }
}

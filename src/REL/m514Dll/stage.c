#include "game/data.h"
#include "game/flag.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/process.h"
#include "string.h"

#include "REL/m514Dll.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
static int neverIdle(const HU3DMODEL *modelP)
{
    return 0; // always there; as it only draws, undrawn steps leave it out
}
#endif

typedef struct M514Fog_s {
    /* 0x0 */ float start;
    /* 0x4 */ float end;
    /* 0x8 */ GXColor color;
} M514Fog; // size 0xC

void fn_1_51C0(OMOBJ *obj);
void fn_1_536C(OMOBJ *obj);
void fn_1_5744(HUPROCESS *process);
void fn_1_57F0(OMOBJ *obj);
void fn_1_5858(OMOBJ *obj);
void fn_1_585C(HU3DMODEL *modelP, Mtx *mtx);

static M514Fog lbl_1_data_4A0[3] = {
    { 20.0f, 7700.0f, { 0xFF, 0xFF, 0xEE, 0 } },
    { 20.0f, 15000.0f, { 0xFF, 0xFF, 0xEE, 0 } },
    { 20.0f, 25000.0f, { 0xFF, 0xFF, 0xEE, 0 } },
};
Vec lbl_1_data_4C4 = { -4644.0f, -1228.0f, -4732.0f };
static u32 lbl_1_data_4D0 = 0x42FF7A80;

static OMOBJ *lbl_1_bss_210;
static float lbl_1_bss_214;

void fn_1_510C(HUPROCESS *process)
{
    OMOBJ *obj;
    void *data;

    obj = omAddObjEx(process, 0x14, 6, 0, -1, fn_1_51C0);
    lbl_1_bss_210 = obj;
    obj->stat |= 0x100;
    data = HuMemDirectMallocNum(HEAP_HEAP, 4, 0x10000000);
    obj->data = data;
    memset(data, 0, 4);
    fn_1_5744(process);
    obj->work[0] = 0;
}

void fn_1_51BC(void)
{
}

void fn_1_51C0(OMOBJ *obj)
{
    void *data;
    HU3DMODELID mdl;

    data = obj->data;
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480000, 0x10000000, HEAP_MODEL));
    obj->mdlId[0] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelShadowMapSet(mdl);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480001, 0x10000000, HEAP_MODEL));
    obj->mdlId[1] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480002, 0x10000000, HEAP_MODEL));
    obj->mdlId[2] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000040);
    Hu3DModelLayerSet(mdl, 3);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480003, 0x10000000, HEAP_MODEL));
    obj->mdlId[3] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 2);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x480004, 0x10000000, HEAP_MODEL));
    obj->mdlId[4] = mdl;
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 1);
    Hu3DModelShadowMapSet(mdl);
    if (_CheckFlag(0x30002) == 0) {
        fn_1_57F0(obj);
    }
    obj->objFunc = fn_1_536C;
}

void fn_1_536C(OMOBJ *obj)
{
    if ((obj->work[0] & 3) == 0) {
        fn_1_8180(&lbl_1_data_4C4);
    }
    if ((lbl_1_bss_214 = lbl_1_bss_214 - 0.013) < 1.0) {
        lbl_1_bss_214 = 1.0f;
    }
    if (_CheckFlag(0x30002) == 0) {
        fn_1_5858(obj);
    }
    obj->work[0]++;
}

void fn_1_5430(GXFogType type, s32 idx)
{
    float fov;
    float near;
    float far;
    M514Fog *fog;

    fog = &lbl_1_data_4A0[idx];
    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(type, fog->start, fog->end * lbl_1_bss_214, near, far, fog->color);
}

// NONMATCHING: stack slot order of the by-value GXColor temp differs
void fn_1_54DC(s16 layerNo)
{
    M514Fog *fog = &lbl_1_data_4A0[0];
    float far, near, fov;

    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_LIN, fog->start, fog->end * lbl_1_bss_214, near, far, fog->color);
}

// NONMATCHING: stack slot order of the by-value GXColor temp differs
void fn_1_5574(s16 layerNo)
{
    M514Fog *fog = &lbl_1_data_4A0[1];
    float far, near, fov;

    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_LIN, fog->start, fog->end * lbl_1_bss_214, near, far, fog->color);
}

// NONMATCHING: stack slot order of the by-value GXColor temp differs
void fn_1_5610(s16 layerNo)
{
    M514Fog *fog = &lbl_1_data_4A0[2];
    float far, near, fov;

    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_LIN, fog->start, fog->end * lbl_1_bss_214, near, far, fog->color);
}

// NONMATCHING: stack slot order of the by-value GXColor temp differs
void fn_1_56AC(s16 layerNo)
{
    M514Fog *fog = &lbl_1_data_4A0[0];
    float far, near, fov;

    Hu3DCameraPerspectiveGet(1, &fov, &near, &far);
    GXSetFog(GX_FOG_NONE, fog->start, fog->end * lbl_1_bss_214, near, far, fog->color);
}

void fn_1_5744(HUPROCESS *process)
{
    M514Fog *fog = lbl_1_data_4A0;

    lbl_1_bss_214 = 2.0f;
    Hu3DBGColorSet(fog->color.r, fog->color.g, fog->color.b);
    Hu3DFogSet(fog->start, fog->end, fog->color.r, fog->color.g, fog->color.b);
    Hu3DLayerHookSet(0, fn_1_56AC);
    Hu3DLayerHookSet(2, fn_1_5610);
    Hu3DLayerHookSet(3, fn_1_5574);
    Hu3DLayerHookSet(4, fn_1_54DC);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_56AC); // they set the fog and nothing else
    Hu3DQuietHookAdd((const void *)fn_1_5610);
    Hu3DQuietHookAdd((const void *)fn_1_5574);
    Hu3DQuietHookAdd((const void *)fn_1_54DC);
#endif
}

void fn_1_57F0(OMOBJ *obj)
{
    float *data;
    HU3DMODELID mdl;

    data = obj->data;
    *data = fn_1_9794();
    mdl = Hu3DHookFuncCreate(fn_1_585C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_585C); // draws only
    Hu3DHookIdleSet((const void *)fn_1_585C, neverIdle);
#endif
    obj->mdlId[5] = mdl;
    Hu3DModelLayerSet(mdl, 5);
}

void fn_1_5858(OMOBJ *obj)
{
}

void fn_1_585C(HU3DMODEL *modelP, Mtx *mtx)
{
    OMOBJ *obj;
    float *data;
    Mtx m;

    obj = lbl_1_bss_210;
    data = obj->data;
    PSMTXIdentity(m);
    PSMTXTrans(m, *data, 0.0f, 0.0f);
    PSMTXConcat(*mtx, m, m);
    GXLoadPosMtxImm(m, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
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
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-15.0f, 1.0f, -240.0f);
    GXColor1u32(lbl_1_data_4D0);
    GXPosition3f32(15.0f, 1.0f, -240.0f);
    GXColor1u32(lbl_1_data_4D0);
    GXPosition3f32(15.0f, 1.0f, 230.0f);
    GXColor1u32(lbl_1_data_4D0);
    GXPosition3f32(-15.0f, 1.0f, 230.0f);
    GXColor1u32(lbl_1_data_4D0);
}

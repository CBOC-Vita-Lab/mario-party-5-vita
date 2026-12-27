#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/sprite.h"
}
#include "dolphin/gx.h"
#include "REL/m517Dll/dust_eff.h"

extern "C" void fn_1_1F4C(void *ptr);

// hook of the flat dust quad (BF38 = draw)
extern "C" void fn_1_BDB0(HU3DMODEL *model, Mtx *mtx)
{
    m517::CDustQuad *self = (m517::CDustQuad *)model->hookData;
    self->draw(mtx);
}

m517::CDustQuad::CDustQuad()
{
    m_mdl = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_BDB0);
    HU3DMODEL *model = &Hu3DData[m_mdl];
    model->hookData = this;
    Hu3DModelLayerSet(m_mdl, 4);
    Hu3DModelCameraSet(m_mdl, 1);
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0013, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_color[0] = 0;
    m_color[1] = 0;
    m_color[2] = 0x40;
    m_color[3] = 0x40;
}

m517::CDustQuad::~CDustQuad()
{
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CDustQuad::draw(Mtx *camMtx)
{
    Mtx mtx;
    PSMTXTrans(mtx, m_pos.x, 5.0f + m_pos.y, m_pos.z);
    PSMTXConcat(*camMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXColor col;
    col.r = m_color[0];
    col.g = m_color[1];
    col.b = m_color[2];
    col.a = m_color[3];
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-50.0f, 0.0f, -50.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(50.0f, 0.0f, -50.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(50.0f, 0.0f, 50.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-50.0f, 0.0f, 50.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(1.0f, 0.0f);
}

// hook of the dust fan (C550 = draw)
extern "C" void fn_1_C3E8(HU3DMODEL *model, Mtx *mtx)
{
    m517::CDustFan *self = (m517::CDustFan *)model->hookData;
    self->draw(mtx);
}

m517::CDustFan::CDustFan()
{
    m_mdl = Hu3DHookFuncCreate((HU3DMODELHOOK)fn_1_C3E8);
    HU3DMODEL *model = &Hu3DData[m_mdl];
    model->hookData = this;
    Hu3DModelLayerSet(m_mdl, 2);
    Hu3DModelCameraSet(m_mdl, 1);
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0013, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
}

m517::CDustFan::~CDustFan()
{
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CDustFan::draw(Mtx *camMtx)
{
    Mtx mtx;
    PSMTXTrans(mtx, m_pos.x, 2.0f + m_pos.y, m_pos.z);
    PSMTXConcat(*camMtx, mtx, mtx);
    GXLoadPosMtxImm(mtx, 0);
    HuSprTexLoad(m_anim, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetCullMode(GX_CULL_BACK);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, 10);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXColor4u8(0, 0, 0x40, 0x40);
    GXTexCoord2f32(0.5f, 0.5f);
    for(int i = 0; i < 9; i++) {
        float ang = 3.141592653589793 * (45.0f * i) / 180.0;
        float c = cos(ang);
        float s = sin(ang);
        float x = 100.0f * (0.5f * c);
        float z = 100.0f * (0.5f * s);
        float u = 0.5f + (0.5f * c);
        float v = 0.5f + (0.5f * s);
        GXPosition3f32(x, -16.0f, z);
        GXColor4u8(0, 0, 0x40, 0x40);
        GXTexCoord2f32(u, v);
    }
}

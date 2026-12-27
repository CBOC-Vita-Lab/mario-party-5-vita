#include "REL/m521Dll.h"
#include <dolphin/gx.h>

static void fn_1_AADC(HU3DMODEL *model, Mtx *mtx)
{
    m521::CDebugLine *line = (m521::CDebugLine *)model->hookData;
    line->draw(mtx);
}

m521::CDebugLine::CDebugLine()
{
    HU3DMODELID id = Hu3DHookFuncCreate(fn_1_AADC);
    HU3DMODEL *model = &Hu3DData[id];
    model->hookData = this;
    Hu3DModelLayerSet(id, 5);
    Hu3DModelCameraSet(id, 1);
    m_mdlId = id;
    m_p1.x = 0.0f;
    m_p1.y = 0.0f;
    m_p1.z = 0.0f;
    m_p2.x = 0.0f;
    m_p2.y = 0.0f;
    m_p2.z = 0.0f;
    m_color[0] = 0xFF;
    m_color[1] = 0xFF;
    m_color[2] = 0xFF;
    m_color[3] = 0xFF;
}

m521::CDebugLine::~CDebugLine()
{
    Hu3DModelKill(m_mdlId);
}

void m521::CDebugLine::draw(Mtx *mtx)
{
    u8 *col;
    HuVecF *p1;
    HuVecF *p2;

    GXLoadPosMtxImm(*mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXSetAlphaUpdate(GX_TRUE);
    p1 = &m_p1;
    p2 = &m_p2;
    col = m_color;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    GXPosition3f32(p1->x, p1->y, p1->z);
    GXColor4u8(col[0], col[1], col[2], col[3]);
    // The second vertex reuses p1->z as in the original (p2->z is never read).
    GXPosition3f32(p2->x, p2->y, p1->z);
    GXColor4u8(col[0], col[1], col[2], col[3]);
}

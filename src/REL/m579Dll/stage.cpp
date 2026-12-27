#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"

void fn_1_B5A0(HU3DMODEL *model, Mtx mtx);
void fn_1_B5F0(m579::CStage *stage, Mtx mtx);
void fn_1_B620(void);

static HuVecF lbl_1_data_360 = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_388 = { 0.0f, 0.0f, 1.0f };
static const HuVecF lbl_1_rodata_394 = { 0.0f, 0.0f, 0.0f };
static s8 lbl_1_bss_A88;

static inline void ModelLightOn(HU3DMODELID id)
{
    Hu3DModelLightInfoSet(id, 1);
}

// VARS OK: fn_1_B2C8 (ctor), fn_1_B4E8 (singleton helper), fn_1_B5A0 (draw hook) and fn_1_B98C (dtor) differ from the
// target only by cross-unit symbol names (ms_pointer / vtable / s_objectList labels, GetSingletonPtrRaw is inlined).
m579::CStage::CStage()
    : m_mdl0(0x850000),
    m_mdl1(0x850001)
{
    double dist;
    HU3DMODELID id0 = m_mdl0;
    ModelLightOn(id0);
    m_mdl0.setShadowMapObj("feeld_born");
    m_mdl0.setLayer(2);
    m_mdl0.setAttr(0x40000001);
    m_mdl0.setAttr(0x40000040);
    m_mdl1.setLayer(0);
    m_mdl1.setAttr(0x40000001);
    dist = 816.0 / tan(0.39269908169872414);
    if (lbl_1_bss_A88 == 0) {
        lbl_1_data_360.y = dist;
        lbl_1_bss_A88 = 1;
    }
    Hu3DShadowCreate(45.0f, dist - 400.0, 50.0 + dist);
    Hu3DShadowSizeSet(240);
    Hu3DShadowTPLvlSet(0.4f);
    Hu3DShadowPosSet(&lbl_1_data_360, (HuVecF *)&lbl_1_rodata_388, (HuVecF *)&lbl_1_rodata_394);
}

void m579::CStage::on_update()
{
}

void m579::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    }
}

void fn_1_B5A0(HU3DMODEL *model, Mtx mtx)
{
    Hu3DModelObjDrawInit();
    m579::CStage *stage = CSingleton<m579::CStage>::GetSingletonPtrRaw();
    fn_1_B5F0(stage, mtx);
}

void fn_1_B5F0(m579::CStage *stage, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    fn_1_B620();
}

void fn_1_B620(void)
{
    float vx[80];
    float vz[80];
    int i;
    int n = 0;
    float ang;
    float rad;
    for (i = 0; i < 33; i++) {
        ang = 360.0f * ((float)(i & 0x1F) / 32.0f) - 180.0f;
        ang += 90.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
        rad = (3.141592653589793 * ang) / 180.0;
        vx[n] = 100.0 * (8.5 * cos(rad));
        vz[n] = 100.0 * (8.5 * sin(rad));
        n++;
        vx[n] = 100.0 * (4.5 * cos(rad));
        vz[n] = 100.0 * (4.5 * sin(rad));
        n++;
    }
    GXSetNumTevStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_DISABLE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetCullMode(GX_CULL_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, n);
    for (i = 0; i < n; i++) {
        float x;
        float z;
        z = vz[i];
        x = vx[i];
        GXPosition3f32(x, 0.0f, z);
        GXColor4u8(0x40, 0x40, 0x40, 0xFF);
    }
}

m579::CStage::~CStage()
{
}

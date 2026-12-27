#include "REL/m512Dll.h"

extern "C" {
void fn_1_8780(HU3DMODEL *model, Mtx mtx);
void fn_1_87D0(m512::CStage *stage, Mtx mtx);
void fn_1_8800(void);
}

// shadow camera position / up / target (in .rodata in the original)
static const HuVecF lbl_1_rodata_140 = { 0.0f, 3800.0f, 0.0f };
static const HuVecF lbl_1_rodata_14C = { 0.0f, 0.0f, 1.0f };
static const HuVecF lbl_1_rodata_158 = { 0.0f, 0.0f, 0.0f };

static inline void StageModelInit(HU3DMODELID id, s16 layer, bool light, bool shadowMap, bool motion)
{
    Hu3DModelLayerSet(id, layer);
    if (light) {
        Hu3DModelLightInfoSet(id, 1);
    }
    Hu3DModelPosSet(id, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(id, 0x40000002);
    Hu3DModelAttrSet(id, 0x40000001);
    Hu3DModelAttrReset(id, HU3D_ATTR_DISPOFF);
    if (shadowMap) {
        Hu3DModelShadowMapSet(id);
    }
    if (motion) {
        HU3DMOTID shape = Hu3DMotionShapeIDGet(id);
        Hu3DModelAttrSet(id, 0x40000040);
        Hu3DMotionShapeSet(id, shape);
    }
}

// NONMATCHING: the original keeps the s16 model ids in registers (this spills them to the stack); the vtable is
// named __vt__Q24m5016CStage in config/symbols.txt (same object, 0x35C). Call order, constants and fields identical.
m512::CStage::CStage()
    : m_mdl0(0x460000),
    m_mdl1(0x460001),
    m_mdl2(0x460002),
    m_mdl3(0x460003),
    m_mdl4(0x460004),
    m_mdl5(0x460005),
    m_mdl6(0x460007),
    m_mdl7(0x460008)
{
    StageModelInit(m_mdl0, 2, true, false, false);
    StageModelInit(m_mdl1, 2, false, true, false);
    StageModelInit(m_mdl2, 2, false, false, false);
    StageModelInit(m_mdl3, 1, false, true, false);
    StageModelInit(m_mdl4, 0, false, false, false);
    StageModelInit(m_mdl5, 0, false, false, false);
    StageModelInit(m_mdl6, 2, false, false, true);
    StageModelInit(m_mdl7, 0, false, false, true);
    Hu3DShadowSizeSet(480);
    Hu3DShadowCreate(45.0f, 100.0f, 6000.0f);
    Hu3DShadowTPLvlSet(0.2f);
    Hu3DShadowPosSet((HuVecF *)&lbl_1_rodata_140, (HuVecF *)&lbl_1_rodata_14C, (HuVecF *)&lbl_1_rodata_158);
}

m512::CStage::~CStage()
{
}

void m512::CStage::on_update()
{
}

void m512::CStage::set_phase(int phase)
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

#pragma dont_inline on
extern "C" void fn_1_8780(HU3DMODEL *model, Mtx mtx)
{
    Hu3DModelObjDrawInit();
    m512::CStage *stage = CSingleton<m512::CStage>::GetSingletonPtrRaw();
    fn_1_87D0(stage, mtx);
}

extern "C" void fn_1_87D0(m512::CStage *stage, Mtx mtx)
{
    GXLoadPosMtxImm(mtx, 0);
    fn_1_8800();
}

#pragma dont_inline off
extern "C" void fn_1_8800(void)
{
    float vx[80];
    float vz[80];
    float sx2[33];
    float sz2[33];
    float sx[33];
    float sz[33];
    int count = 0;
    int i;
    for (i = 0; i < 33; i++) {
        float ang = 360.0f * ((float)(i & 0x1F) * 0.03125f) - 180.0f;
        ang += 90.0f;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
        float rad = (3.141592653589793 * ang) / 180.0;
        sx[i] = 100.0 * (15.0 * cos(rad));
        sz[i] = 100.0 * (15.0 * sin(rad));
        sx2[i] = 100.0 * (7.0 * cos(rad));
        sz2[i] = 100.0 * (7.0 * sin(rad));
    }
    for (i = 0; i < 17; i++) {
        vx[count] = 300.0 + sx[i];
        vz[count] = sz[i];
        count++;
        vx[count] = 300.0 + sx2[i];
        vz[count] = sz2[i];
        count++;
    }
    for (i = 16; i < 33; i++) {
        vx[count] = -300.0 + sx[i];
        vz[count] = sz[i];
        count++;
        vx[count] = -300.0 + sx2[i];
        vz[count] = sz2[i];
        count++;
    }
    vx[count] = 300.0 + sx[0];
    vz[count] = sz[0];
    count++;
    vx[count] = 300.0 + sx2[0];
    vz[count] = sz2[0];
    count++;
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
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16)count);
    for (i = 0; i < count; i++) {
        float z = vz[i];
        float x = vx[i];
        GXPosition3f32(x, 0.0f, z);
        GXColor4u8(0x40, 0x40, 0x40, 0xFF);
    }
}

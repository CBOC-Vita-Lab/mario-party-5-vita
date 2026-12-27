#include "REL/m511Dll.h"

extern "C" {
void fn_1_C038(HU3DMODEL *model, Mtx *mtx);
void fn_1_C180(m511::CBoatShadow *shadow, HuVecF *pos, HuVecF *rot);
void fn_1_C1CC(m511::CBoatShadow *shadow, Mtx mtx);
}

m511::CEffect::CEffect()
{
    m_anim[0] = HuSprAnimRead(HuDataSelHeapReadNum(0x450029, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[0]);
    m_anim[1] = HuSprAnimRead(HuDataSelHeapReadNum(0x450028, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[1]);
    m_anim[2] = HuSprAnimRead(HuDataSelHeapReadNum(0x45002A, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[2]);
    m_anim[3] = HuSprAnimRead(HuDataSelHeapReadNum(0x450030, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[3]);
    m_anim[4] = HuSprAnimRead(HuDataSelHeapReadNum(0x45002E, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim[4]);
}

m511::CEffect::~CEffect()
{
    HuSprAnimKill(m_anim[0]);
    HuSprAnimKill(m_anim[1]);
    HuSprAnimKill(m_anim[2]);
    HuSprAnimKill(m_anim[3]);
    HuSprAnimKill(m_anim[4]);
}

void m511::CEffect::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CEffect::on_update()
{
}

#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
extern "C" int PortCfgInt(const char *name, int def);
static bool cutsOn() // MP5_MG_CUTS=0: everything is sent as in the original
{
    static int on = -1;
    if (on < 0) {
        on = PortCfgInt("MP5_MG_CUTS", 1) != 0;
    }
    return on != 0;
}
static int boatShadowIdle(const HU3DMODEL *model)
{
    return cutsOn() && Hu3DWorldBallOut(&((const m511::CBoatShadow *)model->hookData)->m_pos, 220.0f);
}
#endif

extern "C" void fn_1_C038(HU3DMODEL *model, Mtx *mtx)
{
    m511::CBoatShadow *shadow = (m511::CBoatShadow *)model->hookData;
    fn_1_C1CC(shadow, *mtx);
}

m511::CBoatShadow::CBoatShadow()
{
    int mdl = Hu3DHookFuncCreate(fn_1_C038);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_C038); // draws only
    Hu3DHookIdleSet((const void *)fn_1_C038, boatShadowIdle);
#endif
    HU3DMODEL *model = &Hu3DData[(s16)mdl];
    model->hookData = this;
    m_model = mdl;
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x45002D, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
}

m511::CBoatShadow::~CBoatShadow()
{
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim);
}

extern "C" void fn_1_C180(m511::CBoatShadow *shadow, HuVecF *pos, HuVecF *rot)
{
    shadow->m_pos.x = pos->x;
    shadow->m_pos.y = pos->y;
    shadow->m_pos.z = pos->z;
    shadow->m_rot.x = rot->x;
    shadow->m_rot.y = rot->y;
    shadow->m_rot.z = rot->z;
    shadow->m_pos.y += 10.0f;
}

extern "C" void fn_1_C1CC(m511::CBoatShadow *shadow, Mtx mtx)
{
    Mtx trans;
    Mtx rot;
    PSMTXTrans(trans, shadow->m_pos.x, shadow->m_pos.y, shadow->m_pos.z);
    PSMTXRotRad(rot, 'Y', 0.017453292f * shadow->m_rot.y);
    PSMTXConcat(trans, rot, trans);
    PSMTXConcat(mtx, trans, trans);
    GXLoadPosMtxImm(trans, GX_PNMTX0);
    HuSprTexLoad(shadow->m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-80.0f, 0.0f, -160.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(-80.0f, 0.0f, 200.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(80.0f, 0.0f, 200.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(80.0f, 0.0f, -160.0f);
    GXTexCoord2f32(1.0f, 1.0f);
}

// Fog colours used by the stage unit (they land in the effect unit's .data)
GXColor lbl_1_data_430 = { 0x95, 0xAC, 0xE2, 0x00 };
GXColor lbl_1_data_434 = { 0xFF, 0xFF, 0xFF, 0x00 };

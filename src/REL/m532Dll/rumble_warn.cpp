// structdiff triage (m532r, 2026-12-19): fn_1_8130 DIFF = only DATA/CONST noise (vtable label, ptmf data offset); the ctor
// keeps `pos` in a register in the original (r30) while ours spills it to the stack: same logic.
// NONMATCHING: only CRumbleWarn::CRumbleWarn (fn_1_8130, 0x164 vs 0x168) and draw (fn_1_8528, 0x4e4 vs 0x4e0)
// are unpaired: same logic, size differs (inline helper layers / struct copy codegen).
#define private public // CTickTimer::m_tick is read directly by the original code
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "REL/m532Dll.h"
#include <dolphin/gx.h>
#include "game/hsfex.h"

// TODO(shared header): include/dolphin/gx/GXGeometry.h lacks GXSetVtxAttrFmtv
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, GXVtxAttrFmtList *list);

static CTickTimer lbl_1_bss_A08(300);
static CTickTimer lbl_1_bss_A0C(60);

static const GXColor warnColor = { 0, 0, 0, 0 };

static const GXVtxDescList warnVtxDesc[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList warnVtxAttr[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 },
};

m532::CRumbleWarn::CRumbleWarn(HuVecF *pos)
{
    m_proc = &proc_hold;
    m_animA = HuSprAnimRead(HuDataSelHeapReadNum(0x5A0018, 0x10000000, HEAP_MODEL));
    m_animB = HuSprAnimRead(HuDataSelHeapReadNum(0x5A0019, 0x10000000, HEAP_MODEL));
    m_width = m_animA->bmp->sizeX;
    m_height = m_animA->bmp->sizeY;
    m_pos = *pos;
    m_scale = 0.0f;
    m_alpha = 1.0f;
    m_timer = 0;
    setLayer(6);
    HuSprAnimLock(m_animA);
    HuSprAnimLock(m_animB);
}

m532::CRumbleWarn::~CRumbleWarn()
{
    HuSprAnimKill(m_animB);
    HuSprAnimKill(m_animA);
}

void m532::CRumbleWarn::update()
{
    if (!(this->*m_proc)()) {
        delete this;
    }
}

bool m532::CRumbleWarn::proc_grow()
{
    float inc = 0.16666667f;

    if ((m_scale += inc) >= 1.0) {
        m_scale = 1.0f;
        setProc(&proc_wait);
    }
    return true;
}

bool m532::CRumbleWarn::proc_wait()
{
    if (++m_timer >= lbl_1_bss_A0C.m_tick) {
        setProc(&proc_fade);
    }
    return true;
}

bool m532::CRumbleWarn::proc_fade()
{
    float dec = 0.083333336f;

    if ((m_alpha -= dec) <= 0.0f) {
        return false;
    }
    return true;
}

bool m532::CRumbleWarn::proc_hold()
{
    m_scale = 1.0f;
    m_alpha = 1.0f;
    return ++m_timer < lbl_1_bss_A0C.m_tick;
}

void m532::CRumbleWarn::draw(Mtx *mtx)
{
    Mtx inv;
    Mtx mdl;
    float negW;
    float w;
    float h;
    float negH;

    PSMTXInverse(*mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    PSMTXScale(mdl, m_scale, m_scale, m_scale);
    PSMTXTransApply(mdl, mdl, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(*mtx, mdl, mdl);
    PSMTXConcat(mdl, inv, mdl);
    GXLoadPosMtxImm(mdl, 0);
    GXSetNumChans(0);
    HuSprTexLoad(m_animA, 0, 0, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    HuSprTexLoad(m_animB, 0, 1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXColor color = warnColor;
    color.a = (u8)(255.0f * m_alpha);
    GXSetTevColor(GX_TEVREG0, color);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_TEXC, GX_CC_TEXA, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_GEQUAL, (u8)(0.75 * (double)color.a), GX_AOP_AND, GX_LEQUAL, 255);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)warnVtxDesc);
    GXSetVtxAttrFmtv(GX_VTXFMT0, (GXVtxAttrFmtList *)warnVtxAttr);
    negW = -m_width;
    w = m_width;
    h = m_height;
    negH = -m_height;
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(negW, h, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(w, h, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(w, negH, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(negW, negH, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
}

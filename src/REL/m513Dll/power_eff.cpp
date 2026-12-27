#include <math.h>
#include <string.h>
extern "C" {
#include "game/frand.h"
}
#include "game/hu3d.h"
extern "C" {
#include "game/sprite.h"
}
#include "dolphin/gx.h"
#include "REL/m513Dll.h"
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif

using namespace m513;

// Hook of the particle model: update all particles
extern "C" void fn_1_8E78(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    CPowerEffBase *base = (CPowerEffBase *)particleP->work;
    base->updateParticles(mtx);
}

// NOTE: the original inlines this constructor into CPowerEff::CPowerEff (0x604 bytes) and also keeps
// this out-of-line copy; MWCC only inlines it here when it is declared inline, which drops the copy.
// VARS OK: only the ext of the particle id differs (orig mr after the call, ours extsh); orig keeps the anim pointer in one more register
m513::CPowerEffBase::CPowerEffBase()
    : m_active(0)
{
    CPowerInd *power = CPowerInd::GetSingletonPtr();
    ANIMDATA *anim = power->m_anim_960F0;
    int mdl = Hu3DParticleCreate(anim, 2);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_8E78);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_8E78); /* writes its own particles only */
#endif
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelCameraSet(mdl, 1);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_pos2.x = 0.0f;
    m_pos2.y = 0.0f;
    m_pos2.z = 0.0f;
    m_model = mdl;
    int i = 0;
    HU3DPARTICLEDATA *data = m_particle->data;
    for (; i < m_particle->maxCnt; i++, data++) {
        initParticle(data);
        data->time = 0xFF;
    }
}

m513::CPowerEffBase::~CPowerEffBase()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
}

void m513::CPowerEffBase::start(HuVecF *pos)
{
    HU3DPARTICLEDATA *data;
    int i = 0;
    data = m_particle->data;
    for (; i < m_particle->maxCnt; i++, data++) {
        initParticle(data);
    }
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_active = 1;
}

void m513::CPowerEffBase::stop()
{
    int i = 0;
    HU3DPARTICLEDATA *data = m_particle->data;
    for (; i < m_particle->maxCnt; i++, data++) {
        data->color.a = 0;
        data->time = 0xFF;
    }
    m_active = 0;
}

void m513::CPowerEffBase::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m513::CPowerEffBase::initParticle(HU3DPARTICLEDATA *data)
{
    data->time = 0;
    data->parManId = (frand() & 0xF) + 4;
    data->pos.x = m_pos.x + 50.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f));
    data->pos.y = m_pos.y;
    data->pos.z = m_pos.z + 50.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f));
    data->scale = 100.0f * (0.2f + (0.2f * (0.000015258789f * (float)(u16)frand())));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(u16)frand()));
    u32 rnd = frand();
    data->vel.y = 0.0f;
    data->color.r = rnd;
    data->color.g = (rnd >> 8) & 0xFF;
    data->color.b = (rnd >> 16) & 0xFF;
    data->color.a = 0;
}

// NONMATCHING: STRUCT OK; register allocation only
void m513::CPowerEffBase::updateParticles(Mtx mtx)
{
    if (m_active == 0) {
        return;
    }
    HU3DMODEL *model = &Hu3DData[m_model];
    HU3DPARTICLE *particle = m_particle;
    HU3DPARTICLEDATA *data = particle->data;
    for (int i = 0; i < particle->maxCnt; i++, data++) {
        if (data->time != 0xFF) {
            if (data->time == 0) {
                data->color.a += 0x10;
                if (data->color.a > 0xEE) {
                    data->color.a = 0xFF;
                    data->time++;
                }
            } else {
                data->color.a -= data->parManId;
                if (data->color.a < 0x14) {
                    initParticle(data);
                }
            }
            data->zRot += 0.017453292f;
            float prev = data->vel.y;
            data->vel.y = data->vel.y + -0.05448138970072485;
            data->pos.y = data->pos.y + 0.5f * (prev + data->vel.y);
        }
    }
}

void m513::CPowerEffBase::setPos(HuVecF *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
}

void m513::CPowerEffBase::setPos2(HuVecF *pos)
{
    m_pos2.x = pos->x;
    m_pos2.y = pos->y;
    m_pos2.z = pos->z;
}

// Hook of the effect model: draw
extern "C" void fn_1_985C(HU3DMODEL *modelP, Mtx *mtx)
{
    CPowerEff *eff = (CPowerEff *)modelP->hookData;
    eff->render(*mtx);
}

#ifdef TARGET_PC
// the cases in which CPowerEff::render returns at once: 64 of these models exist, a few of them fly
static int effIdle(const HU3DMODEL *modelP)
{
    const CPowerEff *eff = (const CPowerEff *)modelP->hookData;
    return eff->m_state == 0 || eff->m_state > 4 || eff->m_color[3] == 0;
}
#endif

// NONMATCHING: the original inlines CPowerEffBase's ctor here (0x604 bytes, also keeps the out-of-line copy). Tried:
// `inline` on the decl (gives 0x5E8 but drops the out-of-line ctor), auto_inline / always_inline / inline_max_size /
// inline_max_total_size / inline_depth pragmas (no inlining at all: MWCC only inlines a loop-containing ctor when it
// is declared inline). Mine calls the ctor; logic identical (structdiff DIFF is the missing inline expansion).
m513::CPowerEff::CPowerEff()
    : m_time(0.0f)
    , m_state(0)
    , m_wait(0.0f)
    , m_base(0)
    , m_frame(0)
    , m_scale(0.0f)
{
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_target.x = 0.0f;
    m_target.y = 0.0f;
    m_target.z = 0.0f;
    int mdl = Hu3DHookFuncCreate(fn_1_985C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_985C); /* draws one quad, reads its own fields only */
    Hu3DHookIdleSet((const void *)fn_1_985C, effIdle);
#endif
    Hu3DData[mdl].hookData = this;
    Hu3DModelLayerSet(mdl, 4);
    Hu3DModelCameraSet(mdl, 1);
    m_model = mdl;
    m_color[0] = m_color[1] = m_color[2] = 0xFF;
    m_color[3] = 0;
    CPowerEffBase *newBase = new CPowerEffBase();
    m_base.reset(newBase);
}

m513::CPowerEff::~CPowerEff()
{
    Hu3DModelKill(m_model);
}

void m513::CPowerEff::start(HuVecF *from, HuVecF *to, float wait)
{
    m_time = 0.0f;
    m_state = 0;
    m_pos.x = from->x;
    m_pos.y = from->y;
    m_pos.z = from->z;
    m_target.x = to->x;
    m_target.y = to->y;
    m_target.z = to->z;
    m_wait = wait;
    m_frame = 0;
    m_scale = 0.0f;
    m_color[0] = m_color[1] = m_color[2] = 0xFF;
    m_color[3] = 0;
}

void m513::CPowerEff::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

// NONMATCHING: STRUCT OK~; register allocation only. (Round 13c: fixed real logic bug - the cases fall through without
// break in the original, case 4/5 return before the movement tail; the old source broke out of the switch instead.)
void m513::CPowerEff::on_update()
{
    // ORIGINAL: cases fall through (no break) once their condition is met
    switch (m_state) {
    case 0:
        m_time += 1.0 / 60.0;
        if (m_wait > m_time) {
            break;
        }
        m_base.get()->start(&m_pos);
        m_state++;
    case 1:
        m_color[3] += 0x10;
        if (m_color[3] < 0xDC) {
            break;
        }
        m_state++;
    case 2: {
        HuVecF diff;
        float dist;
        PSVECSubtract(&m_pos, &m_target, &diff);
        dist = PSVECMag(&diff);
        if (dist > 50.0f) {
            break;
        }
        m_state++;
    }
    case 3:
        m_color[3] -= 8;
        if (m_color[3] > 8) {
            break;
        }
        m_color[3] = 0;
        m_state++;
    case 4:
        m_base.get()->stop();
        m_state++;
    case 5:
        return;
    }
    if (m_state > 0) {
        HuVecF v = m_pos;
        PSVECSubtract(&m_target, &v, &v);
        PSVECScale(&v, &v, 0.025000002f);
        PSVECAdd(&v, &m_pos, &m_pos);
        m_scale = m_scale + (1.5f - m_scale) / 48.0;
        m_frame++;
        if (m_frame > 0x1F) {
            m_frame = 0;
        }
    }
    CPowerEffBase *base = m_base.get();
    base->m_pos.x = m_pos.x;
    base->m_pos.y = m_pos.y;
    base->m_pos.z = m_pos.z;
}

static const float lbl_1_rodata_220[2][3] = { { 0.1f, 0.0f, 0.0f }, { 0.0f, 0.1f, 0.0f } };

// NONMATCHING: STRUCT OK; register allocation only
void m513::CPowerEff::render(Mtx mtx)
{
    Mtx inv;
    Mtx trans;
    Mtx proj;
    Mtx texMtx;
    Mtx scaleMtx;
    Mtx transMtx;
    if (m_state == 0 || m_state > 4) {
        return;
    }
    if (m_color[3] == 0) {
        return;
    }
    PSMTXInverse(mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    PSMTXTrans(trans, m_pos.x, m_pos.y, m_pos.z);
    PSMTXConcat(trans, inv, trans);
    PSMTXConcat(mtx, trans, mtx);
    GXLoadPosMtxImm(mtx, GX_PNMTX0);
    CPowerInd *power = CPowerInd::GetSingletonPtr();
    GXLoadTexObj(power->getTexObj(), GX_TEXMAP0);
    ANIMDATA *anim = power->getRingAnim();
    HuSprTexLoad(anim, 0, 1, GX_CLAMP, GX_CLAMP, GX_LINEAR);
    ANIMDATA *anim2 = power->getRingFrame(m_frame);
    HuSprTexLoad(anim2, 0, 2, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_CLAMP, GX_AF_SPOT);
    GXSetNumTevStages(3);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ZERO, GX_CC_TEXA, GX_CC_CPREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_RASC, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_APREV, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetNumTexGens(3);
    HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    C_MTXLightPerspective(proj, cam->fov, cam->aspect, 0.5f, -0.5f, 0.5f, 0.5f);
    PSMTXConcat(proj, mtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX3x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumIndStages(1);
    PSMTXTrans(transMtx, 0.0f, 0.0f, 0.0f);
    PSMTXScale(scaleMtx, 1.0f, 1.0f, 1.0f);
    PSMTXConcat(scaleMtx, transMtx, texMtx);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX1, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD2, GX_TEXMAP2);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetIndTexMtx(GX_ITM_0, (f32 (*)[3])lbl_1_rodata_220, 0);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    float size = 40.0f;
    if (m_state > 0) {
        size *= m_scale;
    }
    GXColor col;
    col.r = m_color[0];
    col.g = m_color[1];
    col.b = m_color[2];
    col.a = m_color[3];
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-size, -size, 0.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-size, size, 0.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(size, size, 0.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(size, -size, 0.0f);
    GXColor4u8(col.r, col.g, col.b, col.a);
    GXTexCoord2f32(1.0f, 0.0f);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevDirect(GX_TEVSTAGE2);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
}

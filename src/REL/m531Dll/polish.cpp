#include "REL/m531Dll.h"

#define _MATH_H
extern "C" {
double sin(double);
double cos(double);
}

#define RAND16 (0.000015258789f * (float)(u16)frand())
#define RANDS16 (0.000030517578f * ((float)(u16)frand() - 32768.0f))

// ---- CDust: expanding ring of dust particles
CDust::CDust(HuVecF pos)
    : CParticleEffect(0x590002, 8, 1)
{
    s16 mdl = getModel();
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleHookSet(mdl, CParticleEffect::HookFunc);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
}

void CDust::on_draw(Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLE *par;
    int i;
    int alive;
    s16 mdl;
    HU3DPARTICLE *src;
    HU3DMODEL *model;
    mdl = (s16)(int)m_model;
    model = &Hu3DData[mdl];
    src = m_particle;
    par = src;
    if (par->count == 0) {
        p = par->data;
        for (i = 0; i < par->maxCnt; i++, p++) {
            p->vel.x = sin(0.017453292f * ((360.0f * (float)i) / (float)par->maxCnt));
            p->vel.y = 0.01f + 0.000015258789f * (float)(u16)frand();
            p->vel.z = cos(0.017453292f * ((360.0f * (float)i) / (float)par->maxCnt));
            p->scale = 100.0f + 50.0f * (0.000015258789f * (float)(u16)frand());
            p->pos.x = 0.05f * (100.0f * p->vel.x);
            p->pos.y = 0.0f;
            p->pos.z = 0.05f * (100.0f * p->vel.z);
            p->color.a = 0;
            p->time = 0;
            p->parManId = 0;
            p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(u16)frand()));
        }
    }
    p = par->data;
    alive = 0;
    for (i = 0; i < par->maxCnt; i++, p++) {
        if (p->time == 0 || p->color.a != 0) {
            float speed;
            float f;
            if (p->time == 0) {
                p->color.a += 0x10;
                if (p->color.a >= 0xF0) {
                    p->color.a = 0xF0;
                    p->time++;
                }
            } else if (p->color.a != 0) {
                p->color.a -= 8;
            }
            alive++;
            p->scale += 0.1f * (float)p->parManId++;
            if ((600.0f - p->scale) < 0.0f) {
                f = -600.0f - p->scale;
            } else {
                f = 600.0f - p->scale;
            }
            speed = 0.005f * f;
            if (p->scale <= 0.0f) {
                p->color.a = 0;
            }
            p->pos.x += p->vel.x * speed;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z * speed;
        }
    }
    if (alive == 0) {
        delete this;
    }
}

CDust::~CDust()
{
}

// ---- CEffect: rising column of particles
CEffect::CEffect(int dataNum, int maxCnt, HuVecF pos, HuVecF rot)
    : CParticleEffect(dataNum, maxCnt, 1)
{
    s16 mdl = getModel();
    Hu3DParticleColSet(mdl, 0xE0, 0xFF, 0xFF);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DParticleHookSet(mdl, CParticleEffect::HookFunc);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
}

void CEffect::on_draw(Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLE *par;
    int i;
    s16 mdl;
    HU3DPARTICLE *src;
    HU3DMODEL *model;
    mdl = (s16)(int)m_model;
    model = &Hu3DData[mdl];
    src = m_particle;
    par = src;
    if (par->count == 0) {
        p = par->data;
        for (i = 0; i < par->maxCnt; i++, p++) {
            p->vel.x = 0.0f;
            p->vel.y = 0.0f;
            p->vel.z = 10.0f;
            p->scale = 0.0f;
            p->pos.x = 0.0f;
            p->pos.y = 0.0f;
            p->pos.z = (float)i * (150.0f / (float)par->maxCnt);
            p->color.a = 0xFF;
            p->time = 0;
            p->parManId = 0;
            p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(u16)frand()));
        }
    }
    p = par->data;
    for (i = 0; i < par->maxCnt; i++, p++) {
        if (p->pos.z > 150.0f) {
            p->pos.x = 0.0f;
            p->pos.y = 0.0f;
            p->pos.z = 0.0f;
            p->scale = 0.0f;
            p->color.a = 0xFF;
        } else {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            p->scale = p->pos.z / 1.5f;
        }
    }
}

// ---- CSpark: flickering sparks that fade out
CSpark::CSpark(int maxCnt, HuVecF pos, HuVecF rot)
    : CParticleEffect(0x590004, maxCnt, 1)
{
    s16 mdl = getModel();
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DParticleHookSet(mdl, CParticleEffect::HookFunc);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos.x, pos.y, pos.z);
    Hu3DModelRotSet(mdl, rot.x, rot.y, rot.z);
}

void CSpark::on_draw(Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLE *par;
    int i;
    s16 mdl;
    HU3DPARTICLE *src;
    HU3DMODEL *model;
    mdl = (s16)(int)m_model;
    model = &Hu3DData[mdl];
    src = m_particle;
    par = src;
    if (par->count == 0) {
        for (i = 0, p = par->data; i < par->maxCnt; i++, p++) {
            u32 rnd;
            p->vel.y = 0.0f;
            p->scale = 100.0f * (0.25f + 0.25f * RAND16);
            p->vel.x = p->scale;
            p->pos.x = 150.0f * RANDS16;
            p->pos.y = 150.0f * RANDS16;
            p->pos.z = 100.0f * RANDS16;
            p->time = 0;
            p->zRot = 0.017453292f * (360.0f * RAND16);
            rnd = frand();
            p->color.r = rnd;
            p->color.g = (rnd >> 8) & 0xFF;
            p->color.b = (rnd >> 16) & 0xFF;
            p->color.a = 0;
        }
    }
    par->dataCnt = 0;
    for (i = 0, p = par->data; i < par->maxCnt; i++, p++) {
        if (p->time <= 1) {
            switch (p->time) {
            case 0:
                p->color.a = (float)p->color.a + 4.0f * (0.04f * p->scale);
                par->dataCnt++;
                if (p->color.a < 0xFA) {
                    break;
                }
                p->color.a = 0xFF;
                p->time++;
                // ORIGINAL BUG: missing break, case 0 falls through into case 1 once alpha saturates
            case 1:
                p->color.a = (float)p->color.a - 4.0f * (0.04f * p->scale);
                p->scale = p->vel.x * ((float)p->color.a / 255.0f);
                if (p->scale < 0.0f) {
                    p->scale = 0.0f;
                }
                par->dataCnt++;
                if (p->color.a <= 8) {
                    p->time++;
                }
                break;
            }
            p->zRot += 0.017453292f * p->vel.y;
            p->vel.y += 0.002724069383556748;
            p->pos.y -= p->vel.y;
        }
    }
    if (par->dataCnt == 0) {
        delete this;
    }
}

CSpark::~CSpark()
{
}

// ---- CSparkle: twinkling particles inside a box
CSparkle::CSparkle(int maxCnt, HuVecF min, HuVecF max)
    : CParticleEffect(0x590004, maxCnt, 1)
{
    s16 mdl = getModel();
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DParticleHookSet(mdl, CParticleEffect::HookFunc);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_min = min;
    m_max = max;
    hide();
}

void CSparkle::initParticle(HU3DPARTICLEDATA *p)
{
    u32 rnd;
    p->time = 0;
    p->parManId = (frand() & 0xF) + 4;
    p->pos.x = m_min.x + 50.0f * RANDS16;
    p->pos.y = 50.0f + 50.0f * RANDS16;
    p->pos.z = m_min.z + 50.0f * RANDS16;
    p->scale = 100.0f * (0.2f + 0.2f * RAND16);
    p->zRot = 0.017453292f * (360.0f * RAND16);
    rnd = frand();
    p->color.r = rnd;
    p->color.g = (rnd >> 8) & 0xFF;
    p->color.b = (rnd >> 16) & 0xFF;
    p->color.a = 0;
}

void CSparkle::on_draw(Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLE *par;
    int i;
    s16 mdl;
    HU3DPARTICLE *src;
    HU3DMODEL *model;
    mdl = (s16)(int)m_model;
    model = &Hu3DData[mdl];
    src = m_particle;
    par = src;
    if (par->count == 0) {
        for (i = 0, p = par->data; i < par->maxCnt; i++, p++) {
            initParticle(p);
        }
    }
    for (i = 0, p = par->data; i < par->maxCnt; i++, p++) {
        if (p->time == 0) {
            p->color.a += 4;
            if (p->color.a > 0xFA) {
                p->color.a = 0xFF;
                p->time++;
            }
        } else {
            p->color.a -= p->parManId;
            if (p->color.a < 0x14) {
                initParticle(p);
            }
        }
        p->zRot += 0.017453292f;
    }
}

void CSparkle::setMin(HuVecF *pos)
{
    m_min.x = pos->x;
    m_min.y = pos->y;
    m_min.z = pos->z;
}

void CSparkle::setMax(HuVecF *pos)
{
    m_max.x = pos->x;
    m_max.y = pos->y;
    m_max.z = pos->z;
}

// ---- CRectLine: red rectangle outline on the floor (debug-like hook effect)
CRectLine::CRectLine(OMOBJMAN *objman)
    : CHookEffect(objman, 4, 5, 1)
{
}

CRectLine::~CRectLine()
{
}

void CRectLine::on_update()
{
}

void CRectLine::on_draw(Mtx *mtx)
{
    HuVecF *a = &m_a;
    HuVecF *b = &m_b;
    GXLoadPosMtxImm(*mtx, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_TEX_ST, GX_RGBA6, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_TEX_ST, GX_RGBA8, 0);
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
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(a->x, 0.0f, a->z);
    GXColor4u8(0xFF, 0x28, 0x28, 0xFF);
    GXPosition3f32(a->x, 0.0f, b->z);
    GXColor4u8(0xFF, 0x28, 0x28, 0xFF);
    GXPosition3f32(b->x, 0.0f, b->z);
    GXColor4u8(0xFF, 0x28, 0x28, 0xFF);
    GXPosition3f32(b->x, 0.0f, a->z);
    GXColor4u8(0xFF, 0x28, 0x28, 0xFF);
    GXPosition3f32(a->x, 0.0f, a->z);
    GXColor4u8(0xFF, 0x28, 0x28, 0xFF);
}

CSparkle::~CSparkle() {}

CEffect::~CEffect() {}

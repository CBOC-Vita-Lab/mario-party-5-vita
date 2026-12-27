// This unit of the original includes the real math.h (its weak sqrtf statics 0.5/3.0 start .rodata), so the
// math declarations of the m501 library header are skipped.
#include <math.h>
#define M501_MATH_H
#include "REL/m522Dll.h"
#include <stdio.h>
#include "game/hsfformat.h"
#ifdef TARGET_PC
extern "C" void Hu3DGpuSkinCpu(HSFOBJECT *obj); /* port/hsfskin.h */
#endif

// TODO(shared header): libc decl missing
extern "C" void abort(void);
// TODO(shared header): include/dolphin/gx (GXSetVtxAttrFmtv is not declared)
extern "C" void GXSetVtxAttrFmtv(GXVtxFmt fmt, const GXVtxAttrFmtList *list);

// TODO(shared header): CRandom is only declared inside random.cpp (m522.cpp)
class CRandom {
public:
    static float randomMantissa();
    static float frandom(float min, float max);
};

#include "REL/m522Dll/fire_vec.h"

#define SINGLETON_FILE "singleton.h"

// rotation speed of the sun and of the prominences (set by a static initializer)
// Initialised dynamically from a const defined at the end of the file (matches __sinit, fn_1_4934).
extern const float lbl_1_rodata_16C;
static float lbl_1_bss_0 = lbl_1_rodata_16C;
// initial value of the waves of the sun
static m522::CSunWave lbl_1_bss_4;

// Was missing: fire.o used it and nothing defined it (found by linkcheck.py).
MG_SPEC m522::CSun *CSingleton<m522::CSun>::ms_pointer MG_SPEC_INIT;

// ---------------------------------------------------------------------------------------------
// CSun
// ---------------------------------------------------------------------------------------------

m522::CSun::CSun()
    : CModel(0x500002)
    , m_angle(0.0f)
    , m_speed(lbl_1_bss_0)
    , m_waves(0x400, lbl_1_bss_4)
{
    int mdl = getMdlId();
    setLayer(2);
    setAttr(0x40000001);
    Hu3DModelMatHookSet(mdl, MatHook);
    int lightRes = Hu3DModelLightInfoSet(mdl, 1);
    CSunWave *wave = m_waves.begin();
    CSunWave *end = m_waves.end();
    for (; wave != end; wave++) {
        wave->m_angle = 0.0f;
        wave->m_step = (3.141592653589793 * CRandom::frandom(-2.0f, 2.0f)) / 108.0;
        wave->m_amp = CRandom::frandom(1.0f, 127.0f);
    }
    GXInitTexObj(&m_texObj, m_tex, 0x20, 0x20, GX_TF_IA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
}

m522::CSun::~CSun()
{
}

void m522::CSun::update()
{
    rotate();
    updateTex();
}

void m522::CSun::fn_460()
{
    m_speed = 0.0f;
}

void m522::CSun::fn_474()
{
    setShadowMapObj("sun01");
}

void m522::CSun::rotate()
{
    HuVecF rot = { 0.0f, 0.0f, 0.0f };
    rot.y = m_angle;
    setRot(rot);
    m_angle = m_angle + m_speed;
}

void m522::CSun::updateTex()
{
    CSunWave *wave = m_waves.begin();
    CSunWave *end = m_waves.end();
    s8 *tex = (s8 *)m_tex;
    s8 *texEnd = (s8 *)&m_waves;
    for (; tex != texEnd && wave != end; tex += 2, wave++) {
        double t = wave->advance();
        float *amp = &wave->m_amp;
        tex[0] = 128.0 + *amp * sin(t);
        tex[1] = 128.0 + *amp * cos(t);
    }
    DCFlushRangeNoSync(m_tex, 0x800);
}

float m522::CSunWave::advance()
{
    return m_angle += m_step;
}

static const f32 lbl_1_rodata_50[2][3] = {
    { 0.08f, 0.0f, 0.0f },
    { 0.0f, 0.08f, 0.0f },
};

// material hook: draws the sun through the indirect heat haze texture
void m522::CSun::MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material)
{
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    CSun *sun = GetSingletonPtr();
    GXLoadTexObj(&sun->m_texObj, GX_TEXMAP1);
    GXSetNumIndStages(1);
    GXSetIndTexMtx(GX_ITM_0, (f32(*)[3])lbl_1_rodata_50, 0);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD0, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_4, GX_ITS_4);
    GXSetNumTevStages(2);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_C0, GX_CC_TEXC, GX_CC_HALF, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
}

// ---------------------------------------------------------------------------------------------
// CProminence
// ---------------------------------------------------------------------------------------------

static const char *lbl_1_data_44[2] = { "fire01", "prominence" };

m522::CProminence::CProminence()
    : m_model(new CModel(0x500004))
    , m_rot(0.0f)
{
    setLayer(1);
    m_model->setAttr(1);
    createQuads(0);
    createQuads(1);
}

m522::CProminence::~CProminence()
{
}

void m522::CProminence::createQuads(int kind)
{
    HSFOBJECT *obj = Hu3DModelObjPtrGet(*m_model, lbl_1_data_44[kind]);
    if (obj != 0) {
        HSFBUFFER *face = obj->mesh.face;
        HSFFACE *data = (HSFFACE *)face->data;
        for (int i = 0; i < face->count; i++, data++) {
            if ((data->type & 7) == 3) {
                CFlameQuad quad(kind);
                m_quads.push_back(quad);
            }
        }
    }
}

m522::CFlameQuad::CFlameQuad(int kind)
{
    int frames;
    m_kind = kind;
    if (kind == 0) {
        frames = 0x3F;
    }
    else {
        frames = 0x8F;
    }
    m_frames = frames;
    m_frame = (int)((float)m_frames * CRandom::randomMantissa());
    m_wait = 0;
}

m522::CFlameQuad::CFlameQuad(const CFlameQuad &o)
{
    m_kind = o.m_kind;
    m_frames = o.m_frames;
    m_frame = o.m_frame;
    m_wait = o.m_wait;
}

void m522::CFlameQuad::update()
{
    bool done = false;
    if (m_wait > 0) {
        if (--m_wait == 0) {
            done = true;
        }
    }
    if (m_wait <= 0) {
        if (++m_frame > m_frames) {
            m_frame = 0;
            if (m_kind == 1) {
                float r = 10.0f * CRandom::randomMantissa();
                float s = 60.0f * r;
                float t = s;
                int w = (int)t;
                m_wait = w;
            }
        }
    }
}

// 19 Dec data sweep: removed the unused static lbl_1_rodata_78[2]={4,9}; the compiler pools getUV's local tbl[] as that object
void m522::CFlameQuad::getUV(float *u0, float *v0, float *u1, float *v1)
{
    int tbl[2] = { 4, 9 };
    int *rows = &tbl[m_kind];
    *u0 = 0.0009765625 + (m_frame & 0xF) / 16.0;
    *u1 = ((m_frame & 0xF) + 1) / 16.0 - 0.0009765625;
    *v0 = (double)(m_frame / 16) / (double)*rows + 1.0 / (double)(*rows * 64);
    *v1 = (double)((m_frame / 16) + 1) / (double)*rows - 1.0 / (double)(*rows * 64);
}

void m522::CProminence::update()
{
    CFlameQuad *quad = m_quads.begin();
    CFlameQuad *end = m_quads.end();
    for (; quad != end; quad++) {
        quad->update();
    }
    m_rot = m_rot + lbl_1_bss_0;
}

static const GXVtxDescList lbl_1_rodata_98[3] = {
    { GX_VA_POS, GX_INDEX16 },
    { GX_VA_TEX0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_B0[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_TEX0, GX_TEX_ST, GX_F32, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 }, // 19 Dec data sweep: terminator cnt is 0 (was GX_POS_XYZ = 1)
};

void m522::CProminence::draw(Mtx *mtx)
{
    Mtx inv;
    Mtx rot;
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C, GX_FALSE, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_98);
    GXSetVtxAttrFmtv(GX_VTXFMT0, lbl_1_rodata_B0);
    PSMTXInverse(*mtx, inv);
    inv[0][3] = inv[1][3] = inv[2][3] = 0.0f;
    PSMTXRotRad(rot, 'z', 0.017453292f * m_rot);
    PSMTXConcat(inv, rot, inv);
    CFlameQuad *it = m_quads.begin();
    drawPart(0, mtx, &inv, &it);
    drawPart(1, mtx, &inv, &it);
}

void m522::CProminence::drawPart(int kind, Mtx *mtx, Mtx *inv, CFlameQuad **it)
{
    const char *name = lbl_1_data_44[kind];
    Mtx m;
    Hu3DModelObjMtxGet(*m_model, name, m);
    PSMTXConcat(*mtx, m, m);
    PSMTXConcat(m, *inv, m);
    GXLoadPosMtxImm(m, 0);
    CSunFire::LoadTex(kind, 0, 0, 0, 1);
    HSFOBJECT *obj = Hu3DModelObjPtrGet(*m_model, name);
    HSFBUFFER *face = obj->mesh.face;
    HSFFACE *data = (HSFFACE *)face->data;
#ifdef TARGET_PC
    Hu3DGpuSkinCpu(obj);
#endif
    GXSetArray(GX_VA_POS, obj->mesh.vertex->data, 12);
    for (int i = 0; i < face->count && *it != m_quads.end(); i++, data++) {
        if ((data->type & 7) == 3) {
            int *wait = &(*it)->m_wait;
            if (*wait <= 0) {
                float u0, v0, u1, v1;
                (*it)->getUV(&u0, &v0, &u1, &v1);
                GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                GXPosition1x16(data->index[0].vertex);
                GXTexCoord2f32(u0, v0);
                GXPosition1x16(data->index[2].vertex);
                GXTexCoord2f32(u1, v0);
                GXPosition1x16(data->index[3].vertex);
                GXTexCoord2f32(u1, v1);
                GXPosition1x16(data->index[1].vertex);
                GXTexCoord2f32(u0, v1);
            }
            (*it)++;
        }
    }
}

m522::CSplash::CSplash(const HuVecF &pos, float speed, float life, int num)
{
    setLayer(6);
    m_particles.clear();
    for (int i = 0; i < num; i++) {
        double rx;
        double ry;
        double rz;
        HuVecF start;
        HuVecF dir;
        float v;
        float t;
        rz = CRandom::frandom(-1.0f, 1.0f);
        ry = CRandom::frandom(-0.01f, -1.0f);
        rx = CRandom::frandom(-1.0f, 1.0f);
        dir.x = rx;
        dir.y = ry;
        dir.z = rz;
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &start, 0.1 * speed);
        PSVECAdd(&pos, &start, &start);
        t = 60.0f * life;
        v = speed / t;
        PSVECScale(&dir, &dir, v);
        CSplashParticle particle(start, dir, speed);
        m_particles.push_back(particle);
    }
}

m522::CSplash::~CSplash()
{
}

m522::CSplashParticle::CSplashParticle(const HuVecF &pos, const HuVecF &vel, float range)
    : m_vel(vel)
    , m_lifeMax(range)
    , m_life(range)
    , m_head(0)
{
    m_trail.clear();
    m_trail.assign(8, pos);
}

// moves the velocity 20% toward a random vector (inlined in the original)
static inline float blendVel(float vel, float rnd)
{
    return 0.8 * vel + 0.2 * rnd;
}

bool m522::CSplashParticle::update()
{
    HuVecF *cur = &m_trail[m_head];
    if (++m_head >= m_trail.size()) {
        m_head = 0;
    }
    PSVECAdd(cur, &m_vel, &m_trail[m_head]);
    float mag = PSVECMag(&m_vel);
    m_life = m_life - mag;
    HuVecF rnd = { 0.0f, 0.0f, 0.0f };
    rnd.x = CRandom::frandom(-4.0f, 4.0f);
    rnd.y = CRandom::frandom(0.0f, 4.0f);
    rnd.z = CRandom::frandom(-4.0f, 4.0f);
    m_vel.x = blendVel(m_vel.x, rnd.x);
    m_vel.y = blendVel(m_vel.y, rnd.y);
    m_vel.z = blendVel(m_vel.z, rnd.z);
    return m_life > 0.0f;
}

void m522::CSplash::update()
{
#ifdef TARGET_PC
    // ORIGINAL BUG: the end pointer is computed once and the element after an erased one is skipped
    for (unsigned long i = 0; i < m_particles.size();) {
        CSplashParticle *p = &m_particles.m_data[i];
        if (!p->update()) {
            m_particles.erase(p);
        }
        else {
            i++;
        }
    }
#else
    CSplashParticle *p = m_particles.begin();
    CSplashParticle *end = m_particles.end();
    for (; p != end; p++) {
        if (!p->update()) {
            m_particles.erase(p);
        }
    }
#endif
    if (m_particles.size() == 0) {
        delete this;
    }
}

static const GXVtxDescList lbl_1_rodata_120[3] = {
    { GX_VA_POS, GX_DIRECT },
    { GX_VA_CLR0, GX_DIRECT },
    { GX_VA_NULL, GX_NONE },
};

static const GXVtxAttrFmtList lbl_1_rodata_138[3] = {
    { GX_VA_POS, GX_POS_XYZ, GX_F32, 0 },
    { GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0 },
    { GX_VA_NULL, GX_POS_XY, GX_U8, 0 }, // 19 Dec data sweep: terminator cnt is 0 (was GX_POS_XYZ = 1)
};

void m522::CSplash::draw(Mtx *mtx)
{
    GXLoadPosMtxImm(*mtx, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0xFF, GX_AOP_OR, GX_ALWAYS, 0xFF);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDescv((GXVtxDescList *)lbl_1_rodata_120);
    GXSetVtxAttrFmtv(GX_VTXFMT0, lbl_1_rodata_138);
    GXSetLineWidth(6, GX_TO_ZERO);
    CSplashParticle *p = m_particles.begin();
    CSplashParticle *end = m_particles.end();
    GXBegin(GX_LINES, GX_VTXFMT0, (u16)(m_particles.size() * 2));
    for (; p != end; p++) {
        p->draw();
    }
}

void m522::CSplashParticle::draw()
{
    HuVecF *cur = &m_trail[m_head];
    HuVecF *next = &m_trail[(m_head + 1) % m_trail.size()];
    int alpha = (int)((255.0f * m_life) / m_lifeMax);
    GXPosition3f32(cur->x, cur->y, cur->z);
    GXColor4u8(0xFF, 0xFF, 0, alpha);
    GXPosition3f32(next->x, next->y, next->z);
    GXColor4u8(0xFF, 0, 0, 0);
}

const float lbl_1_rodata_16C = 0.011805556f;

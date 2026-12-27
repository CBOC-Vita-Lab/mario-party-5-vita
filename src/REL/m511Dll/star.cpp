#include "REL/m511Dll.h"
#include <dolphin/gx.h>

extern "C" {
void fn_1_DAB8(int idx, Vec *out);
void fn_1_DF2C(HU3DMODEL *model, Mtx *mtx);
void fn_1_E0B4(m511::CStarLight *light);
void fn_1_E220(m511::CStarLight *light);
void fn_1_E268(m511::CStarLight *light, Mtx mtx);
// TODO(shared header): glow.cpp
void fn_1_9700(m511::CStarGlow *glow, HuVecF *pos, HuVecF *dir);
}

static const HuVecF s_starPos[6] = {
    { -2500.0f, 280.0f, -2000.0f },
    { 2700.0f, 280.0f, -3200.0f },
    { -2000.0f, 280.0f, 3000.0f },
    { 2180.0f, 280.0f, 1600.0f },
    { -3500.0f, 280.0f, 0.0f },
    { 0.0f, 280.0f, -5500.0f },
};

m511::CStarMan::CStarMan()
    : m_star(0x450016)
    , m_glowMdl0(0x450017)
    , m_glowMdl1(0x450018)
    , m_glowMdl2(0x450019)
    , m_glowMdl3(0x45001A)
    , m_glowMdl4(0x45001B)
    , m_frame(0)
    , m_rot(0.0f)
{
    m_starId[0] = m_star;
    m_starId[1] = Hu3DModelLink(m_star);
    m_starId[2] = Hu3DModelLink(m_star);
    m_starId[3] = Hu3DModelLink(m_star);
    m_starId[4] = Hu3DModelLink(m_star);
    for (int i = 0; i < 5; i++) {
        m_light[i].reset(new CStarLight());
        HuVecF pos = s_starPos[i];
        pos.y -= 300.0f;
        CStarLight *light = m_light[i].get();
        light->m_pos.x = pos.x;
        light->m_pos.y = pos.y;
        light->m_pos.z = pos.z;
    }
    for (int i = 0; i < 5; i++) {
        s16 mdl = m_starId[i];
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelPosSetV(mdl, (Point3d *)&s_starPos[i]);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x4000);
        Hu3DModelCameraSet(mdl, 0xF);
    }
    m_glowId[0] = m_glowMdl0;
    m_glowId[1] = m_glowMdl1;
    m_glowId[2] = m_glowMdl2;
    m_glowId[3] = m_glowMdl3;
    m_glowId[4] = m_glowMdl4;
    for (int i = 0; i < 5; i++) {
        s16 mdl = m_glowId[i];
        Hu3DModelLayerSet(mdl, 5);
        Hu3DModelPosSetV(mdl, (Point3d *)&s_starPos[i]);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelAttrSet(mdl, 0x4000);
        Hu3DModelCameraSet(mdl, 0xF);
        m_glow[i].reset(new CStarGlow((HuVecF *)&s_starPos[i]));
    }
    for (int i = 0; i < 5; i++) {
        m_bounce[i] = 0;
        m_spin[i] = 0;
        m_scale[i] = 0;
    }
}

m511::CStarMan::~CStarMan()
{
    for (int i = 1; i < 5; i++) {
        Hu3DModelKill(m_starId[i]);
    }
}

extern "C" void fn_1_DAB8(int idx, Vec *out)
{
#ifdef TARGET_PC
    if (idx > 5) {
        idx = 5; /* who has the last star asks for a seventh place: the ranking then depended on what lies behind the table */
    }
#endif
    out->x = s_starPos[idx].x;
    out->y = s_starPos[idx].y;
    out->z = s_starPos[idx].z;
}

void m511::CStarMan::on_update()
{
    for (int i = 0; i < 5; i++) {
        HuVecF pos = s_starPos[i];
        HuVecF rot;
        float rotY = 0.0f;
        float scale = 1.0f;
        CStarLight *light;
        CStarGlow *glow;
        double curRot;
        s16 mdl;
        if (m_scale[i] != 0) {
            m_scale[i]--;
            scale += (float)(m_scale[i] * 2) / 18.0f;
        }
        float sinv = 0.0f;
        if (m_bounce[i] != 0) {
            m_spin[i] += m_bounce[i];
            if ((float)m_spin[i] > 120.0f) {
                m_spin[i] -= 120.0f;
            }
            rotY = (360.0f * (float)m_spin[i]) / 120.0f;
            if (rotY > 180.0f) {
                rotY -= 360.0f;
            }
            sinv = (float)sin((3.141592653589793 * (double)rotY) / 180.0);
            pos.y += 50.0f * sinv;
        }
        mdl = m_starId[i];
        Hu3DModelPosSetV(mdl, (Point3d *)&pos);
        Hu3DModelRotSet(mdl, 0.0f, rotY, 0.0f);
        Hu3DModelScaleSet(mdl, scale, scale, scale);
        mdl = m_glowId[i];
        Hu3DModelPosSetV(mdl, (Point3d *)&pos);
        Hu3DModelRotSet(mdl, 0.0f, m_rot, 0.0f);
        light = m_light[i].get();
        fn_1_E220(light);
        curRot = m_rot;
        rot.x = 0.0f;
        rot.y = (float)curRot;
        rot.z = 0.0f;
        fn_1_9700(m_glow[i].get(), &pos, &rot);
    }
    m_frame++;
    m_rot += 2.0f;
    if (m_rot > 180.0f) {
        m_rot -= 360.0f;
    }
}

void m511::CStarMan::set_phase(int phase)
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
static int starLightIdle(const HU3DMODEL *model)
{
    const m511::CStarLight *light = (const m511::CStarLight *)model->hookData;
    const float half = 180.0f * light->m_scaleY; // a tube of radius 150, twice this high
    HuVecF mid = light->m_pos;
    mid.y += half;
    return cutsOn() && Hu3DWorldBallOut(&mid, 151.0f + (half < 0.0f ? -half : half));
}
#endif

extern "C" void fn_1_DF2C(HU3DMODEL *model, Mtx *mtx)
{
    m511::CStarLight *light = (m511::CStarLight *)model->hookData;
    fn_1_E268(light, *mtx);
}

m511::CStarLight::CStarLight()
{
    m_scaleY = 1.0f;
    m_time = 0.0f;
    int mdl = Hu3DHookFuncCreate(fn_1_DF2C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_DF2C); // draws only
    Hu3DHookIdleSet((const void *)fn_1_DF2C, starLightIdle);
#endif
    HU3DMODEL *hm = &Hu3DData[(s16)mdl];
    hm->hookData = this;
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelCameraSet(mdl, 0xF);
    m_model = mdl;
    CEffect *effect = CEffect::GetSingletonPtr();
    m_anim = effect->GetAnim(4);
    fn_1_E0B4(this);
}

m511::CStarLight::~CStarLight()
{
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_E0B4(m511::CStarLight *light)
{
    for (int i = 0; i < 0x30; i++) {
        int a;
        if (i < 0x20) {
            a = 0x80;
        } else {
            a = 0;
        }
        light->m_alpha[i] = a;
        float ang = (float)((3.141592653589793 * (double)(22.5f * (float)i)) / 180.0);
        light->m_vtx[i].x = (float)(150.0 * sin((double)ang));
        light->m_vtx[i].y = 180.0f * (float)(i / 16);
        light->m_vtx[i].z = (float)(150.0 * cos((double)ang));
    }
}

extern "C" void fn_1_E220(m511::CStarLight *light)
{
    light->m_time += 0.016666666666666666;
    if (!(light->m_time < 1.0f)) {
        light->m_time = 0.0f;
    }
}

extern "C" void fn_1_E268(m511::CStarLight *light, Mtx mtx)
{
    Mtx transMtx;
    Mtx scaleMtx;
    Mtx texMtx;
    PSMTXTrans(transMtx, light->m_pos.x, light->m_pos.y, light->m_pos.z);
    PSMTXScale(scaleMtx, 1.0f, light->m_scaleY, 1.0f);
    PSMTXConcat(mtx, transMtx, mtx);
    PSMTXConcat(mtx, scaleMtx, scaleMtx);
    GXLoadPosMtxImm(scaleMtx, 0);
    HuSprTexLoad(light->m_anim, 0, 0, GX_REPEAT, GX_REPEAT, GX_LINEAR);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_NOOP);
    GXSetZCompLoc(GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    float texOfs = 2.0f * (1.0f - light->m_time);
    PSMTXTrans(texMtx, 0.0f, texOfs, 0.0f);
    GXLoadTexMtxImm(texMtx, 0x1E, GX_MTX2x4);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x1E, GX_FALSE, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_RASC, GX_CC_HALF, GX_CC_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_RASA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
#ifdef TARGET_PC
    if (cutsOn()) { // each ring as a strip; adding, so the order does not matter
        GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 2 * 34 + 2);
        for (int k = 0; k < 2 * 34 + 2; k++) {
            int n = k < 34 ? k : k == 34 ? 33 : k == 35 ? 0 : k - 36; // two empty places between the rings
            int ring = (k < 35 ? 0 : 0x10) + ((n & 1) ? 0x10 : 0);
            int v = ring + ((n >> 1) & 0xF);
            GXPosition3f32(light->m_vtx[v].x, light->m_vtx[v].y, light->m_vtx[v].z);
            GXColor4u8(0x80, 0x80, 0x50, light->m_alpha[v]);
            GXTexCoord2f32(4.0f * (float)(n >> 1), (n & 1) ? 2.0f : 0.0f);
        }
        return;
    }
#endif
    GXBegin(GX_QUADS, GX_VTXFMT0, 0x80);
    for (int i = 0; i < 0x20; i++) {
        int base = (i / 16) * 0x10;
        int top = base + 0x10;
        int i0 = (i & 0xF) + base;
        int i1 = ((i + 1) & 0xF) + base;
        int i2 = ((i + 1) & 0xF) + top;
        int i3 = (i & 0xF) + top;
        HuVecF v0 = light->m_vtx[i0];
        HuVecF v1 = light->m_vtx[i1];
        HuVecF v2 = light->m_vtx[i2];
        HuVecF v3 = light->m_vtx[i3];
        GXPosition3f32(v0.x, v0.y, v0.z);
        GXColor4u8(0x80, 0x80, 0x50, light->m_alpha[i0]);
        GXTexCoord2f32(0.0f, 0.0f);
        GXPosition3f32(v1.x, v1.y, v1.z);
        GXColor4u8(0x80, 0x80, 0x50, light->m_alpha[i1]);
        GXTexCoord2f32(4.0f, 0.0f);
        GXPosition3f32(v2.x, v2.y, v2.z);
        GXColor4u8(0x80, 0x80, 0x50, light->m_alpha[i2]);
        GXTexCoord2f32(4.0f, 2.0f);
        GXPosition3f32(v3.x, v3.y, v3.z);
        GXColor4u8(0x80, 0x80, 0x50, light->m_alpha[i3]);
        GXTexCoord2f32(0.0f, 2.0f);
    }
}

// structdiff review 2026-12-19: fn_1_E3A4, fn_1_E790, fn_1_EAE0 differ only by relocations (operator new 1E84 vs 1EE8, singleton/vtable symbols). VARS OK.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/kuribo.h"

static GXColor lbl_1_data_4F0 = { 0xF0, 0xFA, 0xA0, 0x00 }; // background / fog color
static HuVecF lbl_1_data_4F4 = { 1.0f, 4179.734f, 3252.001f };
static GXColor lbl_1_data_500 = { 0xFF, 0xFF, 0xFF, 0xFF };

// kuribo placement: position, rotation, mode
static const HuVecF lbl_1_rodata_2A0[4] = {
    { 600.0f, 245.0f, -1085.0f },
    { -950.0f, 147.0f, -587.0f },
    { 545.0f, 257.0f, 498.0f },
    { -200.0f, 61.0f, 752.0f }
};
static const HuVecF lbl_1_rodata_2D0[4] = {
    { 0.0f, -8.0f, 0.0f },
    { 0.0f, 65.0f, 0.0f },
    { 0.0f, -130.0f, 0.0f },
    { 0.0f, 170.0f, 0.0f }
};
static const int lbl_1_rodata_300[4] = { 2, 0, 0, 1 };

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
}

static void fn_1_E820(s16 layerNo);
static void fn_1_E96C(s16 layerNo);

m517::CStage::CStage()
    : m_model0(0x4B0001), m_model1(0x4B0002), m_model2(0x4B0003)
{
    HuVecF lightDir;
    HuVecF shadowPos;
    HuVecF up;
    HuVecF target;
    HuVecF modelPos;
    Hu3DBGColorSet(lbl_1_data_4F0.r, lbl_1_data_4F0.g, lbl_1_data_4F0.b);
    Hu3DLighInit();
    VECNormalize(&lbl_1_data_4F4, &lightDir);
    VECScale(&lightDir, &lightDir, -1.0f);
    s16 lightId = Hu3DGLightCreateV(&lbl_1_data_4F4, &lightDir, &lbl_1_data_500);
    Hu3DGLightInfinitytSet(lightId);
    Hu3DGLightStaticSet(lightId, 1);
    Hu3DShadowCreate(20.0f, 100.0f, 50000.0f);
    Hu3DShadowTPLvlSet(0.4f);
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    VECScale(&lightDir, &shadowPos, -3000.0f);
    VECAdd(&shadowPos, &target, &shadowPos);
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    Hu3DShadowPosSet(&shadowPos, &up, &target);
    Hu3DShadowColSet(0, 0, 0x40);
    Hu3DModelShadowMapSet(m_model1);
    Hu3DModelLayerSet(m_model1, 1);
    Hu3DModelLayerSet(m_model0, 1);
    Hu3DModelLayerSet(m_model2, 1);
    Hu3DModelAttrSet(m_model2, 0x40000001);
    modelPos.x = 0.0f;
    modelPos.y = 0.0f;
    modelPos.z = 0.0f;
    m_model1.setPos(modelPos);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    Hu3DFogSet(1000.0f, 1500.0f, lbl_1_data_4F0.r, lbl_1_data_4F0.g, lbl_1_data_4F0.b);
    Hu3DLayerHookSet(0, fn_1_E820);
    Hu3DLayerHookSet(1, fn_1_E96C);
    for(int i = 0; i < 2; i++) {
        new m517::CKuribo((HuVecF *)&lbl_1_rodata_2A0[i], (HuVecF *)&lbl_1_rodata_2D0[i], lbl_1_rodata_300[i]);
    }
}

void m517::CStage::on_update()
{
}

static void fn_1_E820(s16 layerNo)
{
    HU3DCAMERA *camera = Hu3DCamera;
    HuVecF pos = camera->pos;
    HuVecF target = camera->target;
    HuVecF diff;
    HuVecF dir;
    pos.y = 0.0f;
    target.y = 0.0f;
    VECSubtract(&target, &pos, &dir);
    VECNormalize(&dir, &dir);
    VECScale(&dir, &dir, 100.0f);
    VECSubtract(&dir, &pos, &diff);
    float dist = getVecMag(&diff);
    GXSetFog(GX_FOG_PERSP_LIN, dist, 2000.0f + dist, camera->near, camera->far, lbl_1_data_4F0);
}

static void fn_1_E96C(s16 layerNo)
{
    HU3DCAMERA *camera = Hu3DCamera;
    HuVecF pos = camera->pos;
    HuVecF target = camera->target;
    HuVecF diff;
    HuVecF dir;
    pos.y = 0.0f;
    target.y = 0.0f;
    VECSubtract(&target, &pos, &dir);
    VECNormalize(&dir, &dir);
    VECScale(&dir, &dir, 2200.0f);
    VECSubtract(&dir, &pos, &diff);
    float dist = getVecMag(&diff);
    GXSetFog(GX_FOG_PERSP_EXP, dist - 200.0f, dist, camera->near, camera->far, lbl_1_data_4F0);
}

void m517::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            break;
    }
}

m517::CStage::~CStage()
{
}

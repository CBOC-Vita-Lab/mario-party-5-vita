#include "REL/m521Dll.h"

// VARS OK: structdiff flags for StageGet (fn_1_1490C), CStage::CStage (fn_1_149C0),
// the CSingleton dtor (fn_1_14FF4) and ~CStage (fn_1_15120) are only DATA/CONST label
// names (ms_pointer, .data/.bss offsets); the instructions are identical.
// NONMATCHING (link level): the original inlines CModelPtr/CGameObject/CLinkNode dtors
// into ~CStage and emits no out-of-line copies; we emit 3 extra ones (unpaired).

// door models owned by game_master.cpp
extern m521::CModelPtr<CModel> lbl_1_bss_A30;
extern m521::CModelPtr<CModel> lbl_1_bss_A40;

static CTickTimer lbl_1_bss_A98(120);
static CTickTimer lbl_1_bss_A9C(210);
static CTickTimer lbl_1_bss_AA0(210);

static const HuVecF s_clockPos0 = { -450.0f, 90.0f, 0.0f };
static const HuVecF s_clockPos1 = { 450.0f, 90.0f, 0.0f };
static const HuVecF s_clockPos2 = { 0.0f, 342.593689f, -386.138f }; // 19 Dec review: exact rodata 2E8 (0x43AB4BFE, 0xC3C111AA)

static GXColor s_lightColor = { 0xFF, 0xFF, 0xFF, 0xFF };
static HuVecF s_lightPos = { 0.0f, 100.0f, 1000.0f };
static HuVecF s_shadowDir = { 0.0f, 1000.0f, 400.0f };

static void StageGet(void)
{
    m521::CStage *stage = CSingleton<m521::CStage>::GetSingletonPtr();
}

static void SetupShadowModel(HU3DMODELID id)
{
    Hu3DModelShadowMapSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelLayerSet(id, 0);
}

m521::CStage::CStage()
{
    m_stage = new CModel(0x4F0000U);
    m_fence = new CModel(0x4F0001U);
    Hu3DLighInit();
    HuVecF lightDir;
    PSVECNormalize(&s_lightPos, &lightDir);
    PSVECScale(&lightDir, &lightDir, -1.0f);
    int light = Hu3DGLightCreateV(&s_lightPos, &lightDir, &s_lightColor);
    Hu3DGLightInfinitytSet(light);
    Hu3DShadowCreate(40.0f, 20.0f, 25000.0f);
    SetupShadowModel(*m_stage);
    m_stage->setAttr(0x40000001);
    HuVecF shadowDir;
    PSVECNormalize(&s_shadowDir, &shadowDir);
    Hu3DShadowTPLvlSet(0.5f);
    HuVecF target;
    target.x = 0.0f;
    target.y = 20.0f;
    target.z = -500.0f;
    HuVecF shadowPos;
    PSVECScale(&shadowDir, &shadowPos, 3000.0f);
    PSVECAdd(&shadowPos, &target, &shadowPos);
    HuVecF shadowUp;
    shadowUp.x = 0.0f;
    shadowUp.y = 1.0f;
    shadowUp.z = 0.0f;
    Hu3DShadowPosSet(&shadowPos, &shadowUp, &target);
    Hu3DShadowColSet(0x20, 0x20, 0x20);
    m_stage->resetShadowMapObj("sphere6");
    m_stage->resetShadowMapObj("sphere12");
    m_stage->resetShadowMapObj("ie_ALL");
    m_stage->resetShadowMapObj("cyl9");
    m_stage->resetShadowMapObj("cyl30");
    Hu3DModelShadowSet(*m_fence);
    m_fence->setAttr(8);
    Hu3DModelShadowMapSet(*lbl_1_bss_A30);
    Hu3DModelShadowMapSet(*lbl_1_bss_A40);
    lbl_1_bss_A30->resetShadowMapObj("tobiraRR");
    lbl_1_bss_A30->resetShadowMapObj("tobiraRL");
    lbl_1_bss_A40->resetShadowMapObj("tobiraBR");
    lbl_1_bss_A40->resetShadowMapObj("tobiraBL");
    m_clock0 = new CClock(0, (HuVecF *)&s_clockPos0);
    m_clock1 = new CClock(1, (HuVecF *)&s_clockPos1);
    m_clock2 = new CClock(2, (HuVecF *)&s_clockPos2);
    lbl_1_bss_A50 = m_clock0;
    lbl_1_bss_A54 = m_clock1;
    lbl_1_bss_A58 = m_clock2;
    setProc(&proc_null);
}

m521::CStage::~CStage()
{
}

void m521::CStage::proc_null()
{
}

void m521::CStage::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_clock0->update();
    m_clock1->update();
    m_clock2->update();
}

void m521::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

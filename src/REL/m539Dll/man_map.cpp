#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
#include "REL/m539Dll.h"

using namespace m539;

MG_SPEC CMapMan *CSingleton<CMapMan>::ms_pointer MG_SPEC_INIT;

#define MAP_ASSERT(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "man_map.cpp", line)))

static const HuVecF lbl_1_rodata_1C0[4] = {
    { -961.0f, -60.0f, -1777.0f },
    { -1990.0f, -60.0f, -3153.0f },
    { -777.0f, -60.0f, -3088.0f },
    { -1838.0f, -60.0f, -2113.0f },
};

static const HuVecF lbl_1_rodata_1F0[4] = {
    { -89.0f, -60.0f, -1000.0f },
    { 1021.0f, -60.0f, -1432.0f },
    { 1021.0f, -60.0f, -1225.0f },
    { 1366.0f, -60.0f, -1225.0f },
};

extern "C" void fn_1_50C4(s16 camBit, HuVecF *dir, HuVecF *pos, float depth, float range);

// Marks a model as shadow caster/receiver on the lowest layer
void setShadowCaster(HU3DMODELID model)
{
    Hu3DModelShadowMapSet(model);
    Hu3DModelShadowDispOn(model);
    Hu3DModelLayerSet(model, 0);
}

// (unused in the original: fetches the singleton and drops it)
// VARS OK (fn_1_BEBC, C4B4, C634): structdiff only differs in data labels (CSingleton<CMapMan>::ms_pointer / vtables,
// not placed at the original bss/data offsets); the code is identical.
extern "C" void fn_1_BEBC(void)
{
    CMapMan *map = CMapMan::GetSingletonPtr();
}

// NONMATCHING (fn_1_BF70): same code as the original; the original sign-extends (extsh) the s16 light id when it is
// passed on, and keeps the HU3DGLIGHT locals at other stack offsets.
m539::CMapMan::CMapMan()
    : m_shadowModel(new CModel(0x610001)),
      m_lightModel(new CModel(0x610000))
{
    m_fade.setup(0.0f, 0);
    int lights = Hu3DModelLightInfoSet(m_lightModel->getMdlId(), 1);
    MAP_ASSERT(lights > 0, 0x2A);
    m_heiho[0].reset(new CHeiho((HuVecF *)lbl_1_rodata_1C0, 4));
    m_heiho[1].reset(new CHeiho((HuVecF *)lbl_1_rodata_1F0, 4));
    setShadowCaster(m_shadowModel->getMdlId());
    HU3DLIGHTID light_id = Hu3DModelLightIdGet(m_lightModel->getMdlId(), "inf_light1");
    MAP_ASSERT(light_id >= 0, 0x44);
    HuVecF lightPos;
    HuVecF lightDir;
    GXColor lightCol;
    Hu3DGLightParamGet(light_id, &lightPos, &lightDir, &lightCol);
    HuVecF target = { 0.0f, 300.0f, -85.0f };
    fn_1_50C4(0xF, &lightDir, &target, 600.0f, 530.0f);
    Hu3DShadowMultiTPLvlSet(0.5f, 0xF);
    Hu3DShadowMultiColSet(0x20, 0x20, 0x20, 0xF);
    ANIMDATA *anim = HuSprAnimRead(HuDataSelHeapReadNum(0x61000B, 0x10000000, HEAP_MODEL));
    HUSPRGRPID grp = HuSprGrpCreate(1);
    m_sprGrp = grp;
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0x190, 0));
    HuSprTPLvlSet(grp, 0, 0.0f);
    HuSprPosSet(grp, 0, 288.0f, 240.0f);
    void (CMapMan::*phaseFunc)() = &idle;
    m_phaseFunc = phaseFunc;
    m_lightModel->setAttr(0x40000001);
}

void m539::CMapMan::idle()
{
}

void m539::CMapMan::on_update()
{
    if (m_phaseFunc) {
        (this->*m_phaseFunc)();
    }
    HuSprTPLvlSet(m_sprGrp, 0, m_fade.update());
    m_heiho[0]->update();
    m_heiho[1]->update();
}

void m539::CMapMan::set_phase(int phase)
{
    if (phase == 1) {
        m_fade.setup(1.0f, 0x30);
    }
    m_phaseBit &= ~(1 << phase);
}

m539::CMapMan::~CMapMan()
{
}

m539::CHeihoPtr::CHeihoPtr(CHeiho *ptr)
{
    m_ptr = ptr;
}

void m539::CFader::setup(float to, int time)
{
    setup(time, m_cur, to);
}

void m539::CFader::setup(int time, float from, float to)
{
    m_time = time;
    m_count = 0;
    if (time == 0) {
        m_cur = to;
        m_from = to;
        m_to = to;
        return;
    }
    m_cur = from;
    m_from = from;
    m_to = to;
}

float m539::CFader::update()
{
    float value = m_cur;
    if (m_count <= m_time) {
        double num = (double)++m_count;
        double t = num / (double)(m_time + 1);
        value = (float)((double)m_from * (1.0 - t) + (double)m_to * t);
        m_cur = value;
    }
    return value;
}

static CTickTimer lbl_1_bss_A38(120);
static CTickTimer lbl_1_bss_A3C(210);
static CTickTimer lbl_1_bss_A40(210);

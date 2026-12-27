#include "REL/m537Dll.h"
#include "game/hu3d.h"

// VARS OK: fn_1_9290, fn_1_9520, fn_1_95AC: only relocation symbol names differ (vtable / singleton / .data labels).
// NONMATCHING: the original keeps the CModel id as an int-typed value (extsh at each Hu3DModel*Set call, 4 places in
// the CStage constructor); `HU3DMODELID mdl = *this` compiles the same logic with `mr` instead.
m537::CStage::CStage()
    : CModel(0x5F0001),
    m_shadowModel(new CModel(0x5F0002))
{
    HU3DMODELID mdl = *this;
    Hu3DModelLightInfoSet(mdl, 1);
    setLayer(0);
    setAttr(0x40000001);
    m_shadowModel->setLayer(0);
    m_shadowModel->setShadow();
    initDorries();
    initModels();
    new m537::CWater(mdl);
    new m537::CEffectMgr();
}

m537::CStage::~CStage()
{
}

m537::CDorrie *m537::CStage::getDorrie(int idx)
{
    return m_dorrie[idx].get();
}

void m537::CStage::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m537::CStage::initDorries()
{
    static const float lbl_1_rodata_2A8[4] = { 45.0f, -45.0f, 135.0f, -135.0f };
    for(int i=0; i<4; i++) {
        m_dorrie[i] = new m537::CDorrie(i);
        m_dorrie[i]->setTarget(lbl_1_rodata_2A8[i], 0.0);
    }
}

void m537::CStage::initModels()
{
    static const u32 lbl_1_rodata_2C0[3] = { 0x5F000F, 0x5F0010, 0x5F0011 };
    for(int i=0; i<3; i++) {
        m_model[i] = new CModel(lbl_1_rodata_2C0[i]);
        HU3DMODELID id = *m_model[i];
        float maxTime = Hu3DMotionMaxTimeGet(id);
        float frames = 499.8f;
        Hu3DMotionSpeedSet(id, maxTime/frames);
        Hu3DMotionTimeSet(id, maxTime-(float)i);
        m_model[i]->setAttr(0x40000001);
    }
}

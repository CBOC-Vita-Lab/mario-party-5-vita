#define M568_HEIHO_CPP
#include "game/hu3d.h"
#include "game/data.h"
#include "REL/m568Dll.h"

using namespace m568;

void m568::setModelShadow(HU3DMODELID id)
{
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
}

CHeiho::CHeiho()
    : m_body(new CModel(0x7B0011))
    , m_itemL(new CModel(0x7B0014))
    , m_itemR(new CModel(0x7B0014))
    , m_ski(new CModel(0x7B0013))
{
    void *motData = HuDataSelHeapReadNum(0x7B0012, 0x10000000, HEAP_MODEL);
    HU3DMOTID motId = Hu3DJointMotion(*m_body.get(), motData);
    Hu3DMotionShapeSet(*m_body.get(), motId);
    m_body->setAttr(0x40000040);
    Hu3DModelHookSet(*m_body.get(), "itemhook_L", *m_itemL.get());
    Hu3DModelHookSet(*m_body.get(), "itemhook_R", *m_itemR.get());
    Hu3DModelHookSet(*m_ski.get(), "ski-itemhook-h", *m_body.get());
    m_ski->setAttr(0x40000001);
    setModelShadow(*m_body.get());
    setModelShadow(*m_itemL.get());
    setModelShadow(*m_itemR.get());
    setModelShadow(*m_ski.get());
}

CHeiho::~CHeiho()
{
}

#include "REL/m531Dll.h"

void CObj3D::ObjFunc(OMOBJ *obj)
{
    CObj3D *self = (CObj3D *)obj->data;
    self->on_update();
}

CObj3D::CObj3D(OMOBJMAN *objman, int dataNum, s16 layer, s16 prio, u16 camera)
{
    m_objman = objman;
    m_model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL));
    m_obj = omAddObjEx(objman, prio, 16, 16, -1, CObj3D::ObjFunc);
    m_obj->data = this;
    Hu3DModelLayerSet(m_model, layer);
    Hu3DModelCameraSet(m_model, camera);
    m_pos.x = 0;
    m_pos.y = 0;
    m_pos.z = 0;
    m_rot.x = 0;
    m_rot.y = 0;
    m_rot.z = 0;
    m_scale.x = 1;
    m_scale.y = 1;
    m_scale.z = 1;
}

CObj3D::~CObj3D()
{
    Hu3DModelKill(m_model);
    m_obj->data = NULL;
    omDelObjEx(m_objman, m_obj);
}

void CObj3D::setShadow()
{
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
}

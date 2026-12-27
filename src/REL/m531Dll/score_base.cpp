#include "REL/m531Dll.h"

void CScoreBase::ObjFunc(OMOBJ *obj)
{
    CScoreBase *self = (CScoreBase *)obj->data;
    self->on_update();
}

CScoreBase::CScoreBase(OMOBJMAN *objman)
{
    m_objman = objman;
    m_obj = omAddObjEx(objman, 7, 0, 0, -1, CScoreBase::ObjFunc);
    m_obj->data = this;
}

CScoreBase::~CScoreBase()
{
    m_obj->data = NULL;
    omDelObjEx(m_objman, m_obj);
}

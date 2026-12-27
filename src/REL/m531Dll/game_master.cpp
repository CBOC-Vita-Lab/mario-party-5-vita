#include "REL/m531Dll.h"

static CTickTimer lbl_1_bss_70(120);
static CTickTimer lbl_1_bss_74(210);
static CTickTimer lbl_1_bss_78(210);

typedef void (*PhaseObjFunc)(OMOBJ *);

static const PhaseObjFunc lbl_1_rodata_5D0[8] = {
    CGameBase::PhaseObj0, CGameBase::PhaseObj1, CGameBase::PhaseObj2, CGameBase::PhaseObj3,
    CGameBase::PhaseObj4, CGameBase::PhaseObj5, CGameBase::PhaseObj6, NULL
};

void CGameBase::on_setup(OMOBJMAN *objman)
{
    m_objman = objman;
    m_obj = omAddObjEx(objman, 0, 0, 0, -1, CGameBase::PhaseObj0);
    m_obj->data = this;
    m_obj->objFunc = CGameBase::PhaseObj0;
}

void CGameBase::SetPhase(int phase)
{
    m_phase = phase;
    m_obj->objFunc = lbl_1_rodata_5D0[phase];
}

void CGameBase::PhaseObj0(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase0();
}

void CGameBase::on_phase0() {}

void CGameBase::PhaseObj1(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase1();
}

void CGameBase::on_phase1() {}

void CGameBase::PhaseObj2(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase2();
}

void CGameBase::on_phase2() {}

void CGameBase::PhaseObj3(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase3();
}

void CGameBase::on_phase3() {}

void CGameBase::PhaseObj4(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase4();
}

void CGameBase::on_phase4() {}

void CGameBase::PhaseObj5(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase5();
}

void CGameBase::on_phase5() {}

void CGameBase::PhaseObj6(OMOBJ *obj)
{
    CGameBase *self = (CGameBase *)obj->data;
    self->on_phase6();
}

void CGameBase::on_phase6() {}

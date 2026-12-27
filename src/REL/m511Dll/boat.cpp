#define M511_REAL_MATH
#include "REL/m511Dll.h"

extern "C" {
void fn_1_504(int id, HuVecF *pos, float rotX, float rotY);
void fn_1_598(void);
void fn_1_66C(void);
void fn_1_69C(m511::CBoat *boat);
void fn_1_6C4(m511::CBoat *boat);
void fn_1_714(CLinkList<m511::CBoat> *list, void (*func)(m511::CBoat *));
void fn_1_774(m511::CBoat *begin, m511::CBoat *end, void (*func)(m511::CBoat *));
}

static const u32 s_boatFileIds[4] = { 0x45000D, 0x45000E, 0x45000F, 0x450010 };

CLinkList<m511::CBoat> m511::CBoatMan::s_boatList;
MG_SPEC m511::CBoatMan *CSingleton<m511::CBoatMan>::ms_pointer MG_SPEC_INIT;

m511::CBoatMan::CBoatMan()
{
    for (int i = 0; i < 4; i++) {
        new CBoat(s_boatFileIds[i], i);
    }
}

m511::CBoatMan::~CBoatMan()
{
    fn_1_598();
}

void m511::CBoatMan::on_update()
{
    fn_1_66C();
}

void m511::CBoatMan::set_phase(int phase)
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

m511::CBoat::CBoat(unsigned int fileId, int id)
    : m_model(fileId)
{
    m_id = id;
    m_frame = 0;
    CBoatMan::s_boatList.InsertBack(this);
    HU3DMODELID mdl = m_model;
    Hu3DModelScaleSet(mdl, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelLayerSet(mdl, 3);
    Hu3DModelCameraSet(mdl, 0xF);
    Hu3DMotionTimeSet(mdl, 0.0f);
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    fn_1_6C4(this);
}

MG_SPEC m511::CStage *CSingleton<m511::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CWater *CSingleton<m511::CWater>::ms_pointer MG_SPEC_INIT;

extern "C" void fn_1_504(int id, HuVecF *pos, float rotX, float rotY)
{
    char found = 0;
    m511::CBoat *begin;
    m511::CBoat *end;
    for (begin = m511::CBoatMan::s_boatList.Begin(), end = m511::CBoatMan::s_boatList.End(); begin != end; begin = begin->next()) {
        if (begin->m_id == id) {
            begin->m_pos.x = pos->x;
            begin->m_pos.y = pos->y;
            begin->m_pos.z = pos->z;
            begin->m_rot.x = rotX;
            begin->m_rot.y = rotY;
            return;
        }
    }
}

extern "C" void fn_1_598(void)
{
    while (!m511::CBoatMan::s_boatList.IsEmpty()) {
        delete m511::CBoatMan::s_boatList.Last();
    }
}

extern "C" void fn_1_66C(void)
{
    fn_1_714(&m511::CBoatMan::s_boatList, fn_1_69C);
}

extern "C" void fn_1_69C(m511::CBoat *boat)
{
    fn_1_6C4(boat);
}

extern "C" void fn_1_6C4(m511::CBoat *boat)
{
    boat->m_model.setRot(boat->m_rot);
    boat->m_model.setPos(boat->m_pos);
    boat->m_frame++;
}

extern "C" void fn_1_714(CLinkList<m511::CBoat> *list, void (*func)(m511::CBoat *))
{
    fn_1_774(list->Begin(), list->End(), func);
}

#pragma dont_inline on
extern "C" void fn_1_774(m511::CBoat *begin, m511::CBoat *end, void (*func)(m511::CBoat *))
{
    while (begin != end) {
        func(begin);
        begin = begin->next();
    }
}
#pragma dont_inline reset

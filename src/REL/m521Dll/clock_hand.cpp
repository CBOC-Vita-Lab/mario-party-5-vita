#include "REL/m521Dll.h"

m521::CClockHand::CClockHand(unsigned int fileId, Mtx base)
    : m_model(fileId)
{
    HU3DMODELID id = m_model.getMdlId();
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    PSMTXCopy(base, m_base);
    m_angle = 0.0f;
}

void m521::CClockHand::setAngle(float angle)
{
    Mtx rot;
    m_angle = angle;
    PSMTXRotRad(rot, 'Y', 0.017453292f * angle);
    PSMTXConcat(m_base, rot, m_cur);
    Mtx &mdl = m_model.getMatrix();
    PSMTXCopy(m_cur, mdl);
}

m521::CClockHand::~CClockHand() {}

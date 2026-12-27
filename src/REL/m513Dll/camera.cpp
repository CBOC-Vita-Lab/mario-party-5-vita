#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
#include "REL/m513Dll.h"



m513::CCameraObj::CCameraObj()
{
    m_proc = &proc_FF9C;
    m_angle = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35, 100, 6000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    Hu3DCameraScissorSet(HU3D_CAM0, 0, 0, 640, 480);
    m_camera.resetPos();
}

void m513::CCameraObj::proc_FF9C()
{
    m_camera.writePos(HU3D_CAM0);
}

void m513::CCameraObj::proc_FFCC()
{
    m_camera.readPos(HU3D_CAM0);
    if (Hu3DMotionEndCheck(m_motion)) {
        m_toPos.x = m_camera.m_pos.x;
        m_toPos.y = m_camera.m_pos.y;
        m_toPos.z = m_camera.m_pos.z;
        m_toTarget.x = m_camera.m_target.x;
        m_toTarget.y = m_camera.m_target.y;
        m_toTarget.z = m_camera.m_target.z;
        Hu3DModelKill(m_motion);
        m_phaseBit &= ~1;
        setProc(&proc_FF9C);
    }
}

void m513::CCameraObj::proc_1008C()
{
    HuVecF toTarget = m_toTarget;
    HuVecF toPos = m_toPos;
    float k = 24.0f;
    HuVecF *pos = &m_camera.m_pos;
    HuVecF *up = &m_camera.m_up;
    HuVecF *target = &m_camera.m_target;
    pos->x += (toPos.x - pos->x) / k;
    pos->y += (toPos.y - pos->y) / k;
    pos->z += (toPos.z - pos->z) / k;
    target->x += (toTarget.x - target->x) / k;
    target->y += (toTarget.y - target->y) / k;
    target->z += (toTarget.z - target->z) / k;
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

// NONMATCHING: code identical; only the PTMF constants (&proc_FFCC/&proc_1008C) sit at a different offset in .data
// (the original emits them at the end of .data). structdiff DATA/CONST diffs are that placement only.
void m513::CCameraObj::set_phase(int phase)
{
    switch (phase) {
    case 0: {
        int mot = Hu3DMotionCreateData(0x470003);
        m_motion = Hu3DModelCameraCreate(mot, 1);
        Hu3DCameraMotionStart(m_motion, 1);
        setProc(&proc_FFCC);
        break;
    }
    case 1:
        Hu3DModelKill(m_motion);
        m_phaseBit &= ~(1 << phase);
        break;
    case 2:
        m_phaseBit &= ~(1 << phase);
        break;
    case 3:
        setProc(&proc_1008C);
        m_phaseBit &= ~(1 << phase);
        break;
    case 4:
        m_phaseBit &= ~(1 << phase);
        break;
    }
}

void m513::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    HuVecF diff;
    VECSubtract(&m_camera.m_pos, &m_camera.m_target, &diff);
    m_angle = 180.0 * (atan2(diff.x, diff.z) / M_PI);
}

m513::CCameraObj::~CCameraObj()
{
}

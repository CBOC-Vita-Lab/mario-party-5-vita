#include "REL/m501/m501_math.h"
#include "REL/m539Dll.h"

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a - b) - 0x8000) & 0xFFFF) - 0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625 * fix;
}

extern "C" {

float fn_1_9BDC(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float fn_1_9C94(float a, float b, float max)
{
    float diff = fn_1_9BDC(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    }
    else if (diff > max) {
        ret = max;
    }
    else {
        ret = diff;
    }
    return ret;
}

}

m539::CHeiho::CHeiho(HuVecF *path, int pathNum)
{
    CModel *model = fn_1_72E8(0x61000A);
    m_model.m_ptr = model;
    m_path = path;
    m_pathNum = pathNum;
    CModel *model2 = m_model.m_ptr;
    model2->setAttr(0x40000041);
    m_rotY = 0.0f;
    m_targetRotY = 0.0f;
    m_pos.x = path->x;
    m_pos.y = path->y;
    m_pos.z = path->z;
    m_pathIdx = 0;
    nextPoint();
}

void m539::CHeiho::nextPoint()
{
    int idx = m_pathIdx + 1;
    idx %= m_pathNum;
    m_pathIdx = idx;
    HuVecF *p = &m_path[idx];
    m_target.x = p->x;
    m_target.y = p->y;
    m_target.z = p->z;
    VECSubtract(&m_target, &m_pos, &m_vel);
    VECNormalize(&m_vel, &m_vel);
    VECScale(&m_vel, &m_vel, 3.0f);
}

void m539::CHeiho::update()
{
    HuVecF diff;
    HuVecF rot;
    float mag;
    CModel *model;
    CModel *model2;

    VECAdd(&m_vel, &m_pos, &m_pos);
    VECSubtract(&m_target, &m_pos, &diff);
    mag = VECMag(&diff);
    if (mag < 30.000002f) {
        nextPoint();
    }
    m_targetRotY = 180.0 * (atan2(m_vel.x, m_vel.z) / M_PI);
    m_rotY += fn_1_9C94(m_targetRotY, m_rotY, 5.0f);
    model = m_model.m_ptr;
    model->setPos(m_pos);
    rot.x = 0.0f;
    rot.y = m_rotY;
    rot.z = 0.0f;
    model2 = m_model.m_ptr;
    model2->setRot(rot);
}

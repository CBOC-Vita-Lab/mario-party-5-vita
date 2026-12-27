#define M509_REAL_MATH
#include <math.h>
#include "REL/m509Dll.h"
#include "game/hsfex.h"

extern "C" {
}

extern "C" s16 fn_1_E1A0(HuVecF *pos);
extern "C" s16 fn_1_E4B4(HuVecF *pos);

m509::CCameraObj::CCameraObj()
{
    m_proc = &proc_E724;
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 45.0f, 100.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    static const HuVecF pos = { 0.0f, 4500.0f, 0.0f };
    HuVecF up = { 0.0f, 0.0f, -1.0f };
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    m_camera.m_pos.x = pos.x;
    m_camera.m_pos.y = pos.y;
    m_camera.m_pos.z = pos.z;
    m_camera.m_up.x = up.x;
    m_camera.m_up.y = up.y;
    m_camera.m_up.z = up.z;
    m_camera.m_target.x = target.x;
    m_camera.m_target.y = target.y;
    m_camera.m_target.z = target.z;
    m_timer = 0;
}

extern "C" s16 fn_1_E1A0(HuVecF *pos)
{
    static double lbl_1_bss_68 = 45.0;
    static double lbl_1_bss_78 = 10.0;
    HuVecF camPos, camUp, camTarget;
    HuVecF delta;
    Hu3DCameraPosGet(1, &camPos, &camUp, &camTarget);
    VECSubtract(pos, &camPos, &delta);
    float distSq = (delta.z * delta.z) + ((delta.x * delta.x) + (delta.y * delta.y));
    double scaled = sqrt(distSq) / 100.0;
    float t = (float)((scaled - lbl_1_bss_78) / (lbl_1_bss_68 - lbl_1_bss_78));
    s16 vol = (s16)(127.0f - (32.0f * t));
    int ret;
    if (vol < 0x68) {
        ret = 0x68;
    } else if (vol > 0x7F) {
        ret = 0x7F;
    } else {
        ret = vol;
    }
    return ret;
}

extern "C" s16 fn_1_E4B4(HuVecF *pos)
{
    HuVecF screen;
    int ret;
    int pan;
    Hu3D3Dto2D(pos, 1, &screen);
    screen.x *= 0.11111111f;
    pan = (int)(32.0f + screen.x);
    if (pan < 0) {
        ret = 0;
    } else if (pan > 0x7F) {
        ret = 0x7F;
    } else {
        ret = pan;
    }
    s16 result = ret;
    return result;
}

void m509::CCameraObj::proc_E560()
{
    static const HuVecF goalPos = { 0.0f, 900.0f, 500.0f };
    static const HuVecF goalTarget = { 0.0f, 0.0f, -200.0f };
    const float rate = 0.05f;
    HuVecF *pos = &m_camera.m_pos;
    HuVecF *up = &m_camera.m_up;
    HuVecF *target = &m_camera.m_target;
    pos->x = pos->x + (rate * (goalPos.x - pos->x));
    pos->y = pos->y + (rate * (goalPos.y - pos->y));
    pos->z = pos->z + (rate * (goalPos.z - pos->z));
    target->x = target->x + (rate * (goalTarget.x - target->x));
    target->y = target->y + (rate * (goalTarget.y - target->y));
    target->z = target->z + (rate * (goalTarget.z - target->z));
    Hu3DCameraPosSetV(1, pos, up, target);
}

void m509::CCameraObj::setProc_E560()
{
    setProc(&proc_E560);
}

void m509::CCameraObj::proc_E724()
{
    static const HuVecF upVec = { 0.0f, 0.0f, -1.0f };
    m_camera.m_up.x = upVec.x;
    m_camera.m_up.y = upVec.y;
    m_camera.m_up.z = upVec.z;
    CPlayer::GetCameraPos(&m_camera.m_pos);
    if (m_timer < 60) {
        float base = m_camera.m_pos.y * 0.125f;
        m_camera.m_pos.y = base + (7.0f * base * ((float)m_timer / 60.0f));
    }
    m_camera.m_target.x = m_camera.m_pos.x;
    m_camera.m_target.y = 0.0f;
    m_camera.m_target.z = m_camera.m_pos.z;
    HuVecF *pos = &m_camera.m_pos;
    HuVecF *up = &m_camera.m_up;
    HuVecF *target = &m_camera.m_target;
    Hu3DCameraPosSetV(1, pos, up, target);
    m_timer++;
}

void m509::CCameraObj::proc_E86C()
{
    m_camera.debugView(0);
    if (HuPadBtnDown[0] & PAD_BUTTON_Y) {
        setProc(&proc_E724);
    }
    HuVecF *pos = &m_camera.m_pos;
    HuVecF *up = &m_camera.m_up;
    HuVecF *target = &m_camera.m_target;
    Hu3DCameraPosSetV(1, pos, up, target);
}

void m509::CCameraObj::set_phase(int phase)
{
    switch (phase) {
        case 0:
            m_phaseBit &= ~(1 << phase);
            break;
        case 1:
            m_phaseBit &= ~(1 << phase);
            break;
        case 2:
            m_phaseBit &= ~(1 << phase);
            break;
        case 3:
            CPlayer::StartGoal();
            m_phaseBit &= ~(1 << phase);
            break;
        case 4:
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m509::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

m509::CCameraObj::~CCameraObj()
{
}

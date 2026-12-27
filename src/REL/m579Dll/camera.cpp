#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/pad.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/hsfex.h"

extern "C" {
s16 fn_1_9344(HuVecF *pos);
s16 fn_1_93E4(HuVecF *pos, int playerNo);
void fn_1_9668(HuVecF *pos, int seId);
}

static const CCameraView lbl_1_rodata_1C8 = {
    { -4.401607f, 1200.5063f, 1453.7223f },
    { -0.38001034f, 3.3136682e-9f, 8.0657943e-9f, 0.9249823f }
};
static const HuVecF lbl_1_rodata_1E4 = { 0.0f, 700.0f, 500.0f };
static const HuVecF lbl_1_rodata_1F0 = { 0.0f, 200.0f, 0.0f };

// VARS OK: fn_1_8B0C/8C44/8D28 (ctor, singleton ctor/dtor helpers) differ from the target only by cross-unit
// symbol names (ms_pointer vs lbl_1_bss_A08, vtable labels); structdiff shows no other difference.
m579::CCameraObj::CCameraObj()
{
    m_proc = &CCameraObj::proc_fixed;
    m_motion = -1;
    m_target = 0;
    m_debugOn = 0;
    m_debugFixed = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DBGColorSet(0, 0, 0);
    m_debugCam.setView((CCameraView &)lbl_1_rodata_1C8);
}

m579::CCameraObj::~CCameraObj()
{
}

void m579::CCameraObj::proc_motion()
{
    if (m_motion != -1) {
        m_camera.readPos(HU3D_CAM0);
        if (Hu3DMotionEndCheck(m_motion)) {
            setProc(&CCameraObj::proc_fixed);
            m_phaseBit &= ~1;
        }
    }
}

void m579::CCameraObj::proc_fixed()
{
    m_camera.writePos(HU3D_CAM0);
}

void m579::CCameraObj::proc_follow()
{
    if (!(++m_count < 90.0f)) {
        HuVecF *tpos = &m_target->m_pos;
        CCamera cam;
        CCameraView viewA;
        CCameraView viewB;
        VECAdd(tpos, (HuVecF *)&lbl_1_rodata_1E4, &cam.m_pos);
        VECAdd(tpos, (HuVecF *)&lbl_1_rodata_1F0, &cam.m_target);
        cam.m_up.x = 0.0f;
        cam.m_up.y = 1.0f;
        cam.m_up.z = 0.0f;
        m_camera.getView(viewA);
        cam.getView(viewB);
        m_camera.lerpView(viewA, viewB, 0.05f);
        m_camera.writePos(HU3D_CAM0);
    }
}

void m579::CCameraObj::setTarget(CCamTarget *target)
{
    m_count = 0;
    m_target = target;
    setProc(&CCameraObj::proc_follow);
}

void m579::CCameraObj::set_phase(int phase)
{
    switch (phase) {
    case 0:
        startMotion();
        setProc(&CCameraObj::proc_motion);
        break;
    case 1:
        killMotion();
        m_phaseBit &= ~(1 << phase);
        break;
    case 2:
        m_phaseBit &= ~(1 << phase);
        break;
    case 3:
        m_phaseBit &= ~(1 << phase);
        break;
    case 4:
        m_phaseBit &= ~(1 << phase);
        break;
    }
}

void m579::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
}

void m579::CCameraObj::startMotion()
{
    HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x850002, 0x10000000, HEAP_MODEL));
    m_motion = Hu3DModelCameraCreate(mot, 1);
    Hu3DCameraMotionStart(m_motion, 1);
}

void m579::CCameraObj::killMotion()
{
    Hu3DModelKill(m_motion);
    m_motion = -1;
}

void m579::CCameraObj::debug()
{
    u8 flag;
    HuVecF *pos;
    HuVecF *target;
    HuVecF *up;
    u32 btn = HuPadBtnDown[0];
    if (btn & 0x800) {
        m_debugOn = !m_debugOn;
    }
    if (m_debugOn) {
        if (btn & 0x40) {
            m_debugFixed = !m_debugFixed;
        }
        if (!m_debugFixed) {
            m_debugCam.debugView(0);
        }
        if (btn & 0x20) {
            m_debugCam = m_camera;
        }
        m_debugCam.writePos(HU3D_CAM0);
        pos = &m_debugCam.m_pos;
        target = &m_debugCam.m_target;
        up = &m_debugCam.m_up;
        flag = m_debugFixed ? 0xFF : 0;
    }
}

extern "C" s16 fn_1_9344(HuVecF *pos)
{
    HuVecF scr;
    int clamped;
    int pan;
    Hu3D3Dto2D(pos, HU3D_CAM0, &scr);
    scr.x *= 0.055555556f;
    pan = 48.0f + scr.x;
    if (pan < 0) {
        clamped = 0;
    } else if (pan > 0x7F) {
        clamped = 0x7F;
    } else {
        clamped = pan;
    }
    return clamped;
}

extern "C" s16 fn_1_93E4(HuVecF *pos, int playerNo) // playerNo unused by the original too
{
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF diff;
    s16 vol;
    int clamped;
    Hu3DCameraPosGet(HU3D_CAM0, &camPos, &camUp, &camTarget);
    VECSubtract(pos, &camPos, &diff);
    float mag2 = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    double ratio = sqrt(mag2) / 100.0;
    float t = (ratio - 14.0) / 11.0;
    vol = 127.0f - 32.0f * t;
    if (vol < 0x60) {
        clamped = 0x60;
    } else if (vol > 0x7F) {
        clamped = 0x7F;
    } else {
        clamped = vol;
    }
    return clamped;
}

extern "C" void fn_1_9668(HuVecF *pos, int seId)
{
    HuVecF scr;
    float depth;
    int clamped;
    int pan;
    int vol;
    s16 panOut;
    depth = 9.0f + pos->z / 100.0f;
    if (depth < 0.0f) {
        depth = 0.0f;
    }
    if (depth > 18.0f) {
        depth = 18.0f;
    }
    vol = 96.0 + ((31.0 * depth) / 18.0);
    Hu3D3Dto2D(pos, HU3D_CAM0, &scr);
    scr.x *= 0.055555556f;
    pan = 48.0f + scr.x;
    if (pan < 0) {
        clamped = 0;
    } else if (pan > 0x7F) {
        clamped = 0x7F;
    } else {
        clamped = pan;
    }
    panOut = clamped;
    HuAudFXPlayVolPan(seId, vol, panOut);
}

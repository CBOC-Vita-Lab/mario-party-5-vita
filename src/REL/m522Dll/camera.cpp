#include "REL/m522Dll.h"
#include <string.h>
#include "game/pad.h"
#include "game/data.h"
#include "game/hu3d.h"

// TODO(shared header): CCamera::m_pos/m_up/m_target are private and have no getters;
// they are accessed as the HuVecF triple they are.

// camera view used by the constructor (rodata 0x390)
static const CCameraView lbl_1_rodata_390 = {
    { -194.448059f, 3260.52979f, 1098.86255f },
    { -0.472588420f, 0.000948564033f, 0.000509720878f, 0.881282687f }
};

static inline void setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline double Sq(const double &v) { return v*v; }

m522::CCameraObj::CCameraObj()
{
    m_proc = &proc_write;
    m_motionMdl = -1;
    m_maxTime = 1;
    m_timer = 0;
    m_dbgOn = 0;
    m_dbgFree = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DBGColorSet(0, 0, 0);
    m_debugCam.setView(*(CCameraView *)&lbl_1_rodata_390);
}

m522::CCameraObj::~CCameraObj()
{
}

void m522::CCameraObj::set_phase(int phase)
{
    switch(phase) {
        case 0:
            createMotion();
            setProc(&proc_motion);
            break;

        case 1:
            killMotion();
            m_phaseBit &= ~(1 << phase);
            break;

        case 2:
            m_camera.getView(m_viewCur);
            m_camera.getView(m_viewTo);
            setProc(&proc_lerp);
            m_phaseBit &= ~(1 << phase);
            break;

        case 3:
            startStageView();
            m_phaseBit &= ~(1 << phase);
            break;

        case 4:
            startPlayerView();
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m522::CCameraObj::on_update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
}

void m522::CCameraObj::proc_motion()
{
    if(m_motionMdl != -1) {
        m_camera.readPos(HU3D_CAM0);
        if(Hu3DMotionEndCheck(m_motionMdl)) {
            m_phaseBit &= ~1;
            setProc(&proc_write);
        }
    }
}

void m522::CCameraObj::proc_write()
{
    m_camera.writePos(HU3D_CAM0);
}

void m522::CCameraObj::setFocusDown(float dy)
{
    m_camera.getView(m_viewCur);
    m_viewTo = m_viewCur;
    m_viewTo.pos.y -= dy;
}

void m522::CCameraObj::proc_lerp()
{
    m_camera.lerpView(m_viewCur, m_viewTo, 0.1f);
    m_camera.getView(m_viewCur);
    m_camera.writePos(HU3D_CAM0);
}

void m522::CCameraObj::startStageView()
{
    m_camera.getView(m_viewCur);
    float height = CSingleton<m522::CStage>::GetSingletonPtr()->getHeight();
    HuVecF target = { -580.0f, 0.0f, 0.0f };
    target.y = 450.0 + height;
    struct { HuVecF pos, up, target; } cam;
    cam.pos = ((HuVecF *)&m_camera)[0];
    cam.target = target;
    cam.up.x = 0.0f;
    cam.up.y = 1.0f;
    cam.up.z = 0.0f;
    ((CCamera *)&cam)->getView(m_viewTo);
    m_timer = 0;
    m_maxTime = 180;
    setProc(&proc_ease);
}

static inline int viewIndex()
{
    int r;
    if(m522::CPlayer::CheckWinner() == 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

void m522::CCameraObj::startPlayerView()
{
    static const HuVecF viewPos[2] = { { -580.0f, 450.0f, 0.0f }, { 0.0f, 50.0f, 0.0f } };
    static const HuVecF viewOfs[2] = { { 0.0f, -460.0f, -800.0f }, { 0.0f, -920.0f, -1100.0f } };
    int idx;
    m_camera.getView(m_viewCur);
    float height = CSingleton<m522::CStage>::GetSingletonPtr()->getHeight();
    idx = viewIndex();
    struct { HuVecF pos, up, target; } cam;
    float x, y, z;
    z = viewPos[idx].z;
    y = height + viewPos[idx].y;
    x = viewPos[idx].x;
    setVec(&cam.target, x, y, z);
    PSVECSubtract(&cam.target, &viewOfs[idx], &cam.pos);
    cam.up.x = 0.0f;
    cam.up.y = 1.0f;
    cam.up.z = 0.0f;
    ((CCamera *)&cam)->getView(m_viewTo);
    m_timer = 0;
    m_maxTime = 120;
    setProc(&proc_ease);
}

void m522::CCameraObj::proc_ease()
{
    double t = Sq(1.0 - cos(3.141592653589793 * m_timer / m_maxTime));
    double k = t * 0.25;
    m_camera.lerpView(m_viewCur, m_viewTo, k);
    m_camera.writePos(HU3D_CAM0);
    if(++m_timer > m_maxTime) {
        setProc(&proc_write);
    }
}

void m522::CCameraObj::createMotion()
{
    int mot =Hu3DMotionCreate(HuDataSelHeapReadNum(0x500000, 0x10000000, HEAP_MODEL));
    m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
    Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
}

void m522::CCameraObj::killMotion()
{
    Hu3DModelKill(m_motionMdl);
    m_motionMdl = -1;
}

void m522::CCameraObj::debugUpdate()
{
    u32 btn = HuPadBtnDown[0];
    if(btn & 0x800) {
        m_dbgOn = !m_dbgOn;
    }
    if(m_dbgOn) {
        if(btn & 0x40) {
            m_dbgFree = !m_dbgFree;
        }
        if(!m_dbgFree) {
            m_debugCam.debugView(0);
        }
        if(HuPadBtnDown[0] & 0x20) {
            m_debugCam = m_camera;
        }
        m_debugCam.writePos(HU3D_CAM0);
        struct {
            u8 on;
            HuVecF *up;
            HuVecF *target;
            HuVecF *pos;
        } info;
        info.pos = &((HuVecF *)&m_debugCam)[0];
        info.target = &((HuVecF *)&m_debugCam)[2];
        info.up = &((HuVecF *)&m_debugCam)[1];
        info.on = m_dbgFree ? 0xFF : 0;
    }
}

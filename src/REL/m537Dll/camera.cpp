#include "REL/m537Dll.h"
#include "game/hu3d.h"
#include "game/data.h"
#include "game/pad.h"

static inline double Sq(const double &v) { return v*v; }

// VARS OK: fn_1_8964, fn_1_8AA4, fn_1_8B30, fn_1_8E18, fn_1_8F4C (structdiff 2026-12-19): the only differences are
// relocation symbol names (vtable / singleton pointer / .data labels that are not defined as in the original yet).
// The code is the same instruction for instruction.

m537::CCameraObj::CCameraObj()
{
    m_proc = &proc_idle;
    m_motionMdl = -1;
    m_duration = 180.0;
    m_debugOn = false;
    m_debugFixed = false;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DBGColorSet(0, 0, 0);
    static const CCameraView debugView = {
        { 1.0529807f, 1812.263f, 900.00208f },
        { -0.33956355f, -0.0016347608f, -0.00059535523f, 0.94058156f }
    };
    m_debugCamera.setView((CCameraView &)debugView);
}

m537::CCameraObj::~CCameraObj()
{
}

void m537::CCameraObj::set_phase(int phase)
{
    switch(phase) {
        case 0:
            startMotion();
            setProc(&proc_motion);
            break;

        case 1:
            stopMotion();
            m_phaseBit &= ~(1 << phase);
            break;

        case 2:
            m_phaseBit &= ~(1 << phase);
            break;

        case 3:
            proc_winner();
            m_phaseBit &= ~(1 << phase);
            break;

        case 4:
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m537::CCameraObj::on_update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
}

void m537::CCameraObj::proc_motion()
{
    if(m_motionMdl != -1) {
        m_camera.readPos(HU3D_CAM0);
        if(Hu3DMotionEndCheck(m_motionMdl)) {
            m_phaseBit &= ~1;
            setProc(&proc_idle);
        }
    }
}

void m537::CCameraObj::proc_idle()
{
    m_camera.writePos(HU3D_CAM0);
}

void m537::CCameraObj::proc_winner()
{
    int winner = m537::CPlayer::fn_1_A0D4();
    if(winner >= 0) {
        CCamera cam;
        Mtx mtx;
        m_camera.getView(m_viewFrom);
        m537::CDorrie *dorrie = CSingleton<m537::CStage>::GetSingletonPtr()->getDorrie(winner);
        dorrie->getMtx(0, mtx);
        static const HuVecF camPos = { 0.0f, 96.0f, 420.0f };
        static const HuVecF camTarget = { 0.0f, 96.048218f, 419.00116f };
        static const HuVecF camUp = { 0.0f, 0.998837f, -0.048218f };
        PSMTXMultVec(mtx, &camPos, (HuVecF *)&cam);
        PSMTXMultVec(mtx, &camTarget, &((HuVecF *)&cam)[2]);
        PSMTXMultVec(mtx, &camUp, &((HuVecF *)&cam)[1]);
        cam.getView(m_viewTo);
        m_timer = 0;
        setProc(&proc_lerp);
    }
}

void m537::CCameraObj::proc_lerp()
{
    double t = 0.25*Sq(1.0-cos(3.141592653589793*((double)m_timer/m_duration)));
    m_camera.lerpView(m_viewFrom, m_viewTo, t);
    m_camera.writePos(HU3D_CAM0);
    if((double)++m_timer > m_duration) {
        setProc(&proc_idle);
    }
}

void m537::CCameraObj::startMotion()
{
    HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x5F0000, 0x10000000, HEAP_MODEL));
    m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
    Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
}

void m537::CCameraObj::stopMotion()
{
    Hu3DModelKill(m_motionMdl);
    m_motionMdl = -1;
}

void m537::CCameraObj::fn_1_914C()
{
    u32 btn = HuPadBtnDown[0];
    if(btn & 0x800) {
        m_debugOn = !m_debugOn;
    }
    if(m_debugOn) {
        if(btn & 0x40) {
            m_debugFixed = !m_debugFixed;
        }
        if(!m_debugFixed) {
            m_debugCamera.debugView(0);
        }
        if(HuPadBtnDown[0] & 0x20) {
            m_debugCamera = m_camera;
        }
        m_debugCamera.writePos(HU3D_CAM0);
        HuVecF *pos = &((HuVecF *)&m_debugCamera)[0];
        HuVecF *target = &((HuVecF *)&m_debugCamera)[2];
        HuVecF *up = &((HuVecF *)&m_debugCamera)[1];
        u8 fixed = m_debugFixed ? 0xFF : 0;
    }
}

#include "REL/m521Dll.h"

// VARS OK: camera ctor (fn_1_1416C), CSingleton accessor (fn_1_142EC) and dtor (fn_1_14840): structdiff flags only
// DATA/CONST label names (vtables, s_objectList, ms_pointer). The originals live in other units' data/bss of the same
// module (resolved at link time); every instruction is otherwise identical (checked at the flagged lis/addi pairs).

m521::CCameraObj::CCameraObj()
{
    m_proc = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 26, 100, 2500, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
#ifdef TARGET_PC
    /* WS5: the cabin walls end short of the widened corners; wood-brown clear colour instead of black wedges */
    Hu3DBGColorSet(0x5A, 0x3C, 0x2A);
#endif
}

void m521::CCameraObj::proc_null()
{
}

void m521::CCameraObj::proc_wait()
{
    if (m_timer >= 240) {
        m_phaseBit &= ~1;
        m_camera.readPos(HU3D_CAM0);
        return;
    }
}

void m521::CCameraObj::set_phase(int phase)
{
    m_timer = 0;
    switch (phase) {
        case 0:
            setProc(&proc_wait);
            {
                HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x4F000E, 0x10000000, HEAP_MODEL));
                m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
            }
            Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
            break;

        case 1:
            setProc(&proc_null);
            Hu3DModelKill(m_motionMdl);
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

void m521::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_timer++;
}

void m521::CCameraObj::setFocus(int side)
{
    CCameraView view = { { 395.932037f, 1367.45667f, 292.006104f }, { -0.392372072f, 0.0f, -0.0f, 0.9198066f } };
    if (side == 0) {
        view.pos.x *= -1.0f;
    }
    m_viewCur = view;
    m_viewTo = view;
    m_viewCur.pos.y += 50.0f;
    m_viewCur.pos.z += 200.0f;
    setProc(&proc_lerp);
    m_timer = 0;
}

void m521::CCameraObj::proc_lerp()
{
    int maxTime = 150;
    float t = (float)m_timer / (float)maxTime;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t = (3.0f - (2.0f * t)) * (t * t);
    m_camera.lerpView(m_viewCur, m_viewTo, t);
    m_camera.writePos(HU3D_CAM0);
}

m521::CCameraObj::~CCameraObj()
{
}

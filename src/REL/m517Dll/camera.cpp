// structdiff review 2026-12-19: fn_1_DC4C, fn_1_DDDC, fn_1_E11C, fn_1_E2D8 are STRUCT-equal to the original; the only differences are
// cross-unit relocations (CCameraObj vtable / CSingleton ms_pointer / CGameObject vtable are defined in other units). VARS OK.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m517Dll/camera.h"

static const float lbl_1_rodata_248[6] = { 0.0f, 500.0f, 900.0f, 0.0f, 200.0f, 0.0f };
static const float lbl_1_rodata_260[6] = { 0.0f, 600.0f, 500.0f, 0.0f, 400.0f, 0.0f };

m517::CCameraObj::CCameraObj()
{
    m_proc = &proc_idle;
    m_closeView = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45, 100, 50000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    m_camera.resetPos();
}

void m517::CCameraObj::proc_idle()
{
    m_camera.writePos(HU3D_CAM0);
}

void m517::CCameraObj::proc_move_up()
{
    m_camera.readPos(HU3D_CAM0);
    if(Hu3DMotionEndCheck(m_motionMdl) != 0) {
        Hu3DModelKill(m_motionMdl);
        m_phaseBit &= ~1;
        setProc(&proc_idle);
    }
}

void m517::CCameraObj::proc_ease_view()
{
    HuVecF pos;
    HuVecF target;
    if(m_closeView == 0) {
        pos.x = lbl_1_rodata_248[0];
        pos.y = lbl_1_rodata_248[1];
        pos.z = lbl_1_rodata_248[2];
        target.x = lbl_1_rodata_248[3];
        target.y = lbl_1_rodata_248[4];
        target.z = lbl_1_rodata_248[5];
    } else {
        pos.x = lbl_1_rodata_260[0];
        pos.y = lbl_1_rodata_260[1];
        pos.z = lbl_1_rodata_260[2];
        target.x = lbl_1_rodata_260[3];
        target.y = lbl_1_rodata_260[4];
        target.z = lbl_1_rodata_260[5];
    }
    float rate = 30.0f;
    HuVecF *camPos = (HuVecF *)&m_camera;
    HuVecF *camUp = (HuVecF *)&m_camera + 1;
    HuVecF *camTarget = (HuVecF *)&m_camera + 2;
    camPos->x += (pos.x - camPos->x) / rate;
    camPos->y += (pos.y - camPos->y) / rate;
    camPos->z += (pos.z - camPos->z) / rate;
    camTarget->x += (target.x - camTarget->x) / rate;
    camTarget->y += (target.y - camTarget->y) / rate;
    camTarget->z += (target.z - camTarget->z) / rate;
    Hu3DCameraPosSetV(HU3D_CAM0, camPos, camUp, camTarget);
}

void m517::CCameraObj::set_phase(int phase)
{
    switch(phase) {
        case 0:
            {
                HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x4B0000, 0x10000000, HEAP_MODEL));
                m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
            }
            Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
            setProc(&proc_move_up);
            break;

        case 1:
            Hu3DModelKill(m_motionMdl);
            m_phaseBit &= ~(1 << phase);
            break;

        case 2:
            m_phaseBit &= ~(1 << phase);
            break;

        case 3:
            setProc(&proc_ease_view);
            m_phaseBit &= ~(1 << phase);
            break;

        case 4:
            m_phaseBit &= ~(1 << phase);
            break;
    }
}

void m517::CCameraObj::on_update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
}

m517::CCameraObj::~CCameraObj()
{
}

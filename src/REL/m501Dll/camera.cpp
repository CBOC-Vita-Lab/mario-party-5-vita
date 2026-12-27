#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/mg_cpp/assert.h"
// The singleton in this unit was compiled without its assertions
#define M501_NO_SINGLETON_ASSERT
#include "REL/m501/camera.h"
#include "REL/m501/player.h"

// TODO(shared header): CCamera::m_pos/m_up/m_target are private and have no getters;
// read them as the HuVecF triple they are.

static inline void setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

m501::CCameraObj::CCameraObj()
{
    m_proc = &proc_idle;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 20, 100, 50000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
#ifdef TARGET_PC
    /* WS4: the dessert world ends short of the widened right-hand corner; a pastel clear colour instead of black fills it */
    Hu3DBGColorSet(0xC8, 0xE1, 0xB4);
#endif
}

m501::CCameraObj::~CCameraObj()
{
}

void m501::CCameraObj::set_focus_player(HuVecF *pos)
{
    m_camera.getView(m_viewCur);
    CCamera cam = m_camera;
    HuVecF p;
    setVec(&p, pos->x, pos->y+120.00001f, pos->z);
    cam.setPos(p);
    setVec(&p, 0, 0, 1400);
    cam.applyOffsetLocal(p);
    cam.getView(m_viewTo);
    m_timer = 0;
    setProc(&proc_focus_player);
}

void m501::CCameraObj::proc_focus_player()
{
    int maxTime = 30;
    float t = (float)m_timer/(float)maxTime;
    if(t > 1) {
        t = 1;
    }
    t = (3-(2*t))*(t*t);
    m_camera.lerpView(m_viewCur, m_viewTo, t);
    m_camera.writePos(HU3D_CAM0);
    m_timer++;
}

void m501::CCameraObj::proc_null()
{
}

void m501::CCameraObj::proc_move_up()
{
    float t;
    float t2;
    if(m_timer >= 127 && m_timer <= 185) {
        t = (float)(m_timer-127)/58.0f;
    }
    if(m_timer == 208) {
        m501::CPlayer::PlayerShow();
    }
    if(m_timer >= 208 && m_timer <= 240) {
        t2 = (float)(m_timer-208)/32.0f;
    }
    if(m_timer > 240) {
        setProc(&proc_idle);
        m_phaseBit &= ~1;
        m_camera.readPos(HU3D_CAM0);
    }
    m_timer++;
}

void m501::CCameraObj::proc_idle()
{
    HuVecF *pos = &((HuVecF *)&m_camera)[0];
    HuVecF *up = &((HuVecF *)&m_camera)[1];
    HuVecF *target = &((HuVecF *)&m_camera)[2];
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

void m501::CCameraObj::set_phase(int phase)
{
    switch(phase) {
        case 0:
            m_timer = 0;
            setProc(&proc_move_up);
            {
                HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x3B0003, 0x10000000, HEAP_MODEL));
                m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
            }
            Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
            break;
        
        case 1:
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

void m501::CCameraObj::on_update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
}

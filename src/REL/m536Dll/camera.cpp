#include <math.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/hsfex.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m536/camera.h"

// TODO(shared header): CCamera::m_pos/m_up/m_target are private and have no getters;
// read them as the HuVecF triple they are.

// VARS OK (fn_1_6628, also fn_1_6870 CSingleton dtor): structdiff differences are only symbol names (ms_pointer, vtable,
// s_objectList) and the .data offset of this unit's own constants; instruction stream and constants are identical.
m536::CCameraObj::CCameraObj()
{
    static const HuVecF camPos = { 0, 1700, 480 };
    static const HuVecF camUp = { 0, 1, 0 };
    static const HuVecF camTarget = { 0, 0, 20 };
    m_proc = &proc_idle;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45, 100, 30000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    Hu3DCamera[0].fov = 45;
    m_introSe = HuAudFXPlayVol(0x7D7, 0x7F);
    ((HuVecF *)&m_camera)[0].x = camPos.x;
    ((HuVecF *)&m_camera)[0].y = camPos.y;
    ((HuVecF *)&m_camera)[0].z = camPos.z;
    ((HuVecF *)&m_camera)[1].x = camUp.x;
    ((HuVecF *)&m_camera)[1].y = camUp.y;
    ((HuVecF *)&m_camera)[1].z = camUp.z;
    ((HuVecF *)&m_camera)[2].x = camTarget.x;
    ((HuVecF *)&m_camera)[2].y = camTarget.y;
    ((HuVecF *)&m_camera)[2].z = camTarget.z;
    m_timer = 0;
    proc_idle();
}

void m536::CCameraObj::proc_idle()
{
    HuVecF *pos = &((HuVecF *)&m_camera)[0];
    HuVecF *up = &((HuVecF *)&m_camera)[1];
    HuVecF *target = &((HuVecF *)&m_camera)[2];
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

void m536::CCameraObj::proc_debug()
{
    m_camera.debugView(0);
    if(HuPadBtnDown[0] & PAD_BUTTON_Y) {
        setProc(&proc_idle);
    }
    HuVecF *pos = &((HuVecF *)&m_camera)[0];
    HuVecF *up = &((HuVecF *)&m_camera)[1];
    HuVecF *target = &((HuVecF *)&m_camera)[2];
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

// VARS OK (fn_1_6A70): the three static Vec constants are at other .data offsets than in the original object (data order);
// values are identical.
void m536::CCameraObj::proc_intro()
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    float t;
    int vol;
    if(Hu3DMotionEndCheck(m_motionMdl)) {
        setProc(&proc_idle);
        m_phaseBit &= ~1;
        Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
        HU3DCAMERA *cam = Hu3DCamera;
        ((HuVecF *)&m_camera)[0].x = cam->pos.x;
        ((HuVecF *)&m_camera)[0].y = cam->pos.y;
        ((HuVecF *)&m_camera)[0].z = cam->pos.z;
        ((HuVecF *)&m_camera)[1].x = cam->up.x;
        ((HuVecF *)&m_camera)[1].y = cam->up.y;
        ((HuVecF *)&m_camera)[1].z = cam->up.z;
        ((HuVecF *)&m_camera)[2].x = cam->target.x;
        ((HuVecF *)&m_camera)[2].y = cam->target.y;
        ((HuVecF *)&m_camera)[2].z = cam->target.z;
    }
    if((float)m_timer > 120.0f && (float)m_timer < 180.0f) {
        t = ((float)m_timer-120.0f)/60.0f;
        vol = (int)(127.0f-(39.0f*t));
        HuAudFXVolSet(m_introSe, vol);
    }
    m_timer++;
}

void m536::CCameraObj::proc_end_view()
{
    static const HuVecF endPos = { 0, 600, 400 };
    static const HuVecF endTarget = { 0, 0, -100 };
    HuVecF *pos = &((HuVecF *)&m_camera)[0];
    HuVecF *up = &((HuVecF *)&m_camera)[1];
    HuVecF *target = &((HuVecF *)&m_camera)[2];
    pos->x += 0.05f*(endPos.x-pos->x);
    pos->y += 0.05f*(endPos.y-pos->y);
    pos->z += 0.05f*(endPos.z-pos->z);
    target->x += 0.05f*(endTarget.x-target->x);
    target->y += 0.05f*(endTarget.y-target->y);
    target->z += 0.05f*(endTarget.z-target->z);
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

void m536::CCameraObj::start_end_view()
{
    setProc(&proc_end_view);
}

void m536::CCameraObj::set_phase(int phase)
{
    switch(phase) {
        case 0:
            m_timer = 0;
            setProc(&proc_intro);
            {
                HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x5E0007, 0x10000000, HEAP_MODEL));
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

void m536::CCameraObj::on_update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
    Hu3DFogClear();
}

s16 m536::CCameraObj::CalcPan(HuVecF *pos)
{
    HuVecF scr;
    int ret;
    int pan;
    Hu3D3Dto2D(pos, HU3D_CAM0, &scr);
    scr.x *= 0.055555556f;
    pan = (int)(48.0f+scr.x);
    if(pan < 0) {
        ret = 0;
    } else if(pan > 127) {
        ret = 127;
    } else {
        ret = pan;
    }
    return ret;
}

s16 m536::CCameraObj::CalcVolume(HuVecF *pos)
{
    HuVecF camPos;
    HuVecF camUp;
    HuVecF camTarget;
    HuVecF diff;
    float sqmag;
    double distScaled;
    float scale;
    s16 vol;
    int ret;
    Hu3DCameraPosGet(HU3D_CAM0, &camPos, &camUp, &camTarget);
    VECSubtract(pos, &camPos, &diff);
    sqmag = diff.z*diff.z+(diff.x*diff.x+diff.y*diff.y);
    distScaled = sqrt(sqmag)/100.0;
    scale = (distScaled-17.0)/6.0;
    vol = (s16)(127.0f-(32.0f*scale));
    if(vol < 0x60) {
        ret = 0x60;
    } else if(vol > 0x7F) {
        ret = 0x7F;
    } else {
        ret = vol;
    }
    return ret;
}

// VARS OK (fn_1_72F0): only vtable / ms_pointer symbol-name differences.
m536::CCameraObj::~CCameraObj()
{
}

#define HU_ORIG_HuAudFXPanning
#include "REL/m512Dll.h"
#include "REL/mg_cpp/assert.h"
#include "game/pad.h"
#include "game/hsfex.h"
#include "game/audio.h"

extern "C" {
void fn_1_6B40(m512::CCameraObj *obj, HuVecF *pos, HuVecF *out);
void fn_1_6C98(m512::CCameraObj *obj);
void fn_1_6F0C(m512::CCameraObj *obj);
void fn_1_7074(m512::CCameraObj *obj);
void fn_1_7130(m512::CCameraObj *obj);
void fn_1_7214(m512::CCameraObj *obj);
void fn_1_7488(m512::CCameraObj *obj);
int fn_1_76BC(HuVecF *pos, int se);
int fn_1_7708(HuVecF *pos, int se);
#ifndef TARGET_PC
void fn_1_A350(HuVecF *center, HuVecF *extent);
float fn_1_A4BC(HuVecF *center);
#endif
}
#ifdef TARGET_PC
// GCC: defined with C++ linkage in player.cpp
void fn_1_A350(HuVecF *center, HuVecF *extent);
float fn_1_A4BC(HuVecF *center);
#endif

static const HuVecF lbl_1_rodata_80 = { 0.0f, 2800.0f, 3000.0f };
static const HuVecF lbl_1_rodata_8C = { 0.0f, 1.0f, 0.0f };
static const HuVecF lbl_1_rodata_98 = { 0.0f, 0.0f, 200.0f };

m512::CCameraObj::CCameraObj()
{
    m_proc = &CCameraObj::proc_follow;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 45.0f, 100.0f, 10000.0f, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCamera[0].fov = 45.0f;
    Hu3DFogSet(1500.0f, 30000.0f, 200, 200, 200);
    m_v.pos.x = lbl_1_rodata_80.x;
    m_v.pos.y = lbl_1_rodata_80.y;
    m_v.pos.z = lbl_1_rodata_80.z;
    m_v.up.x = lbl_1_rodata_8C.x;
    m_v.up.y = lbl_1_rodata_8C.y;
    m_v.up.z = lbl_1_rodata_8C.z;
    m_v.target.x = lbl_1_rodata_98.x;
    m_v.target.y = lbl_1_rodata_98.y;
    m_v.target.z = lbl_1_rodata_98.z;
    m_timer = 0;
    fn_1_6C98(this);
}

m512::CCameraObj::~CCameraObj()
{
}

void m512::CCameraObj::proc_follow()
{
    fn_1_6C98(this);
}

void m512::CCameraObj::proc_fixed()
{
    fn_1_6F0C(this);
}

void m512::CCameraObj::proc_motion()
{
    fn_1_7130(this);
}

void m512::CCameraObj::proc_winner()
{
    fn_1_7214(this);
}

extern "C" void fn_1_6B40(m512::CCameraObj *obj, HuVecF *pos, HuVecF *out)
{
    HuVecF extent;
    float dist;
    float side;
    fn_1_A350(pos, &extent);
    dist = extent.x;
    extent.z *= 0.9;
    if (extent.z > dist) {
        dist = extent.z;
    }
    dist += 750.0f;
    pos->y += 100.0f;
#ifdef TARGET_PC
    side = 0.0f;
#endif
    if (extent.x > extent.z) {
        side = 0.1f * (extent.x - extent.z);
    }
    // ORIGINAL BUG: side is uninitialised when extent.x <= extent.z
    pos->z -= side;
    pos->z += 200.0f;
    out->x = pos->x;
    out->y = pos->y + dist * cos(0.7853981633974483);
    out->z = pos->z + dist * sin(0.7853981633974483);
}

extern "C" void fn_1_6C98(m512::CCameraObj *obj)
{
    HuVecF *pos;
    HuVecF *target;
    HuVecF *up;
    HuVecF center;
    HuVecF goal;
    HuVecF extent;
    float dist;
    float side;
    pos = &obj->m_v.pos;
    up = &obj->m_v.up;
    target = &obj->m_v.target;
    fn_1_A350(&center, &extent);
    dist = extent.x;
    extent.z *= 0.9;
    if (extent.z > dist) {
        dist = extent.z;
    }
    dist += 750.0f;
    center.y += 100.0f;
#ifdef TARGET_PC
    side = 0.0f;
#endif
    if (extent.x > extent.z) {
        side = 0.1f * (extent.x - extent.z);
    }
    // ORIGINAL BUG: side is uninitialised when extent.x <= extent.z
    center.z -= side;
    center.z += 200.0f;
    goal.x = center.x;
    goal.y = center.y + dist * cos(0.7853981633974483);
    goal.z = center.z + dist * sin(0.7853981633974483);
    pos->x += 0.05f * (goal.x - pos->x);
    pos->y += 0.05f * (goal.y - pos->y);
    pos->z += 0.05f * (goal.z - pos->z);
    target->x += 0.1f * (center.x - target->x);
    target->y += 0.1f * (center.y - target->y);
    target->z += 0.1f * (center.z - target->z);
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

extern "C" void fn_1_6F0C(m512::CCameraObj *obj)
{
    HuVecF *up = &obj->m_v.up;
    HuVecF center;
    HuVecF goal;
    HuVecF extent;
    float dist;
    float side;
    fn_1_A350(&center, &extent);
    dist = extent.x;
    extent.z *= 0.9;
    if (extent.z > dist) {
        dist = extent.z;
    }
    dist += 750.0f;
    center.y += 100.0f;
#ifdef TARGET_PC
    side = 0.0f;
#endif
    if (extent.x > extent.z) {
        side = 0.1f * (extent.x - extent.z);
    }
    // ORIGINAL BUG: side is uninitialised when extent.x <= extent.z
    center.z -= side;
    center.z += 200.0f;
    goal.x = center.x;
    goal.y = center.y + dist * cos(0.7853981633974483);
    goal.z = center.z + dist * sin(0.7853981633974483);
    Hu3DCameraPosSetV(HU3D_CAM0, &goal, up, &center);
}

extern "C" void fn_1_7074(m512::CCameraObj *obj)
{
    ((CCamera *)&obj->m_v)->debugView(0);
    if (HuPadBtnDown[0] & 0x800) {
        obj->setProc(&m512::CCameraObj::proc_follow);
    }
    HuVecF *pos = &obj->m_v.pos;
    HuVecF *up = &obj->m_v.up;
    HuVecF *target = &obj->m_v.target;
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

extern "C" void fn_1_7130(m512::CCameraObj *obj)
{
    HuVecF pos;
    HuVecF up;
    HuVecF target;
    if (Hu3DMotionEndCheck(obj->m_motionMdl)) {
        obj->setProc(&m512::CCameraObj::proc_follow);
        obj->m_phaseBit &= ~1;
        Hu3DCameraPosGet(HU3D_CAM0, &pos, &up, &target);
        obj->m_v.pos.x = pos.x;
        obj->m_v.pos.y = pos.y;
        obj->m_v.pos.z = pos.z;
        obj->m_v.up.x = up.x;
        obj->m_v.up.y = up.y;
        obj->m_v.up.z = up.z;
        obj->m_v.target.x = target.x;
        obj->m_v.target.y = target.y;
        obj->m_v.target.z = target.z;
    }
    obj->m_timer++;
}

extern "C" void fn_1_7214(m512::CCameraObj *obj)
{
    HuVecF *pos;
    HuVecF *target;
    HuVecF *up;
    HuVecF goal;
    HuVecF center;
    pos = &obj->m_v.pos;
    up = &obj->m_v.up;
    target = &obj->m_v.target;
    float ang = 90.0f + -fn_1_A4BC(&center);
    float dx = 100.0 * (10.0 * cos((3.141592653589793 * ang) / 180.0));
    float dz = 100.0 * (10.0 * sin((3.141592653589793 * ang) / 180.0));
    center.y += 100.0f;
    goal.x = center.x + dx;
    goal.z = center.z + dz;
    goal.y = 300.0f + center.y;
    pos->x += 0.05f * (goal.x - pos->x);
    pos->y += 0.05f * (goal.y - pos->y);
    pos->z += 0.05f * (goal.z - pos->z);
    target->x += 0.1f * (center.x - target->x);
    target->y += 0.1f * (center.y - target->y);
    target->z += 0.1f * (center.z - target->z);
    Hu3DCameraPosSetV(HU3D_CAM0, pos, up, target);
}

extern "C" void fn_1_7488(m512::CCameraObj *obj)
{
    obj->setProc(&m512::CCameraObj::proc_winner);
}

void m512::CCameraObj::set_phase(int phase)
{
    switch (phase) {
    case 0:
        m_timer = 0;
        setProc(&CCameraObj::proc_motion);
        {
            HU3DMOTID mot = Hu3DMotionCreate(HuDataSelHeapReadNum(0x460012, 0x10000000, HEAP_MODEL));
            m_motionMdl = Hu3DModelCameraCreate(mot, HU3D_CAM0);
        }
        Hu3DCameraMotionStart(m_motionMdl, HU3D_CAM0);
        break;
    case 1:
        Hu3DModelKill(m_motionMdl);
        m_phaseBit &= ~(1 << phase);
        break;
    case 2:
        setProc(&CCameraObj::proc_fixed);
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

void m512::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
        Hu3DFogSet(1000.0f, 30000.0f, 200, 200, 200);
    }
}

extern "C" int fn_1_76BC(HuVecF *pos, int se)
{
    CGameObject::ObjPhase phase = CGameObject::GetGlobalPhase();
    if (phase == CGameObject::PHASE_GAME) {
        fn_1_7708(pos, se);
    }
    return -1;
}

extern "C" int fn_1_7708(HuVecF *pos, int se)
{
    HuVecF scr;
    Hu3D3Dto2D(pos, HU3D_CAM0, &scr);
    scr.x *= 0.055555556f;
    int pan;
    int v = (int)(48.0f + scr.x);
    if (v < 0) {
        pan = 0;
    } else if (v > 0x7F) {
        pan = 0x7F;
    } else {
        pan = v;
    }
    s16 panS = pan;
    int handle = HuAudFXPlay(se);
    HuAudFXPanning(handle, panS);
    return handle;
}

#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
#include "game/data.h"
#include "REL/m568Dll.h"

// structdiff review 2026-12-19 (m568r): every remaining DIFF in this unit was read against the asm and is harmless:
// fn_1_9D60/9F04/B59C = cross-unit symbol names only (vtables, bss A14/9F0; see VARS OK below);
// fn_1_A198/A3F8/A664/AE00/B320 = the original's inlined Vec3 constructor / lerp temporaries (frsp + f18-f31 copies, fmul vs fmuls
// on promoted floats, int `dur` loop-count variable). Logic, constants and call order are the same.

// the original builds vectors for calls through an inlined constructor (args in float registers, stored with frsp)
struct Vec3 : HuVecF {
    Vec3(double ax, double ay, double az)
    {
        x = ax;
        y = ay;
        z = az;
    }
};

static inline void setV(HuVecF *v, double ax, double ay, double az)
{
    v->x = ax;
    v->y = ay;
    v->z = az;
}

// inlined linear interpolation helpers of the original (setFog)
static inline float lerpF(double a, double b, float t)
{
    return (1.0 - t) * a + t * b;
}

static inline float lerpG(double a, double b, float t)
{
    return (1.0 - t) * a + t * b;
}

static inline int lerpI(double a, double b, float t)
{
    return (1.0 - t) * a + t * b;
}

static float lbl_1_data_3B4 = 18.966015f;
static float lbl_1_data_3B8 = 23.7f;
static float lbl_1_data_3BC = 38.16f;

// VARS OK: only cross-unit symbol names differ (vtable CGameObject data_23C, s_objectList bss C, singleton bss A14)
m568::CCameraObj::CCameraObj()
{
    m_proc = NULL;
    m_unk44 = 0;
    m_unk48 = 0;
    Hu3DCameraCreate(HU3D_CAM0);
    Hu3DCameraPerspectiveSet(HU3D_CAM0, 35.7766f, 100, 50000, 1.2f);
    Hu3DCameraViewportSet(HU3D_CAM0, 0, 0, 640, 480, 0, 1);
    setFog(0.0f);
}

void m568::CCameraObj::setFog(float t)
{
    float start = lerpF(10000.0, 0.001f, t);
    float end = 1000.0f + start;
    u8 r = lerpI(208.0, 255.0, t);
    u8 g = lerpI(224.0, 255.0, t);
    u8 b = lerpI(224.0, 255.0, t);
    Hu3DFogSet(start, end, r, g, b);
    Hu3DBGColorSet(r, g, b);
}

void m568::CCameraObj::getViewStart(HuVecF *pos, HuVecF *target)
{
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    float z = stage->getScroll() + 922.7f;
    Vec3 bottom(1600.0f, -2000.0f, z - 100.0f * lbl_1_data_3B8 * 0.5f);
    Vec3 top(1600.0f, 2000.0f, z - 100.0f * lbl_1_data_3B8 * 0.5f);
    static_cast<CStageHit &>(*stage).hit(&top, &top, &bottom);
    setV(pos, 400.0f, top.y + 100.0f * (lbl_1_data_3B4 * 0.5f), z - 100.0f * lbl_1_data_3B8);
    setV(target, 0.0f, 0.0f, z);
}

void m568::CCameraObj::getViewEnd(HuVecF *pos, HuVecF *target)
{
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    float z = stage->getScroll() + 100.0f * lbl_1_data_3BC;
    Vec3 bottom(1600.0f, -2000.0f, z - 100.0f * lbl_1_data_3B8 * 0.5f);
    Vec3 top(1600.0f, 2000.0f, z - 100.0f * lbl_1_data_3B8 * 0.5f);
    static_cast<CStageHit &>(*stage).hit(&top, &top, &bottom);
    setV(pos, 1.0f, top.y + 100.0f * lbl_1_data_3B4, z);
    setV(target, 1.0f, top.y, z - 100.0f * lbl_1_data_3B8);
}

void m568::CCameraObj::proc_A664()
{
    HuVecF p0, t0, p1, t1;
    getViewStart(&p0, &t0);
    getViewEnd(&p1, &t1);
    int dur = 150;
    if (m_frame >= dur) {
        setProc(&proc_AE00);
        m_phaseBit &= ~1;
    }
    float t = (float)m_frame / (float)dur;
    m_camera.m_pos.x = lerpG(p0.x, p1.x, t);
    m_camera.m_pos.y = lerpG(p0.y, p1.y, t);
    m_camera.m_pos.z = lerpG(p0.z, p1.z, t);
    m_camera.m_target.x = lerpG(t0.x, t1.x, t);
    m_camera.m_target.y = lerpG(t0.y, t1.y, t);
    m_camera.m_target.z = lerpG(t0.z, t1.z, t);
    m_camera.m_up.x = 0.0f;
    m_camera.m_up.y = 1.0f;
    m_camera.m_up.z = 0.0f;
    m_camera.writePos(1);
}

void m568::CCameraObj::proc_AE00()
{
    HuVecF p, t;
    getViewEnd(&p, &t);
    m_camera.m_pos = p;
    m_camera.m_target = t;
    m_camera.m_up.x = 0.0f;
    m_camera.m_up.y = 1.0f;
    m_camera.m_up.z = 0.0f;
    m_camera.writePos(1);
}

void m568::CCameraObj::proc_B0D0()
{
}

void m568::CCameraObj::debugView()
{
    m_camera.debugView(0);
}

void m568::CCameraObj::set_phase(int phase)
{
    m_frame = 0;
    switch (phase) {
    case 0:
        setProc(&proc_A664);
        break;
    case 1:
        m_phaseBit &= ~(1 << phase);
        break;
    case 2:
        m_phaseBit &= ~(1 << phase);
        break;
    case 4: {
        setProc(NULL);
        CCamera *cam = &m_camera;
        cam->m_up.x = 0.0f;
        cam->m_up.y = 1.0f;
        cam->m_up.z = 0.0f;
        cam->m_pos.x = 0.0f;
        cam->m_pos.y = 712.93f;
        cam->m_pos.z = 3394.86f;
        cam->m_target.x = 0.0f;
        cam->m_target.y = 367.26f;
        cam->m_target.z = -54.77f;
        cam->writePos(1);
        Hu3DCamera[0].fov = 18.43f;
        break;
    }
    }
}

void m568::CCameraObj::on_update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    m_frame++;
}

void m568::CCameraObj::startMoveTo(HuVecF *to, float z)
{
    m_camera.getView(m_viewFrom);
    CCamera cam = m_camera;
    {
        Vec3 v(to->x, 120.00001f + to->y, to->z);
        cam.setPos(v);
    }
    {
        Vec3 v(0.0f, 0.0f, z);
        cam.applyOffsetLocal(v);
    }
    cam.getView(m_viewTo);
    m_frame = 0;
    m_proc = &proc_B4A0;
}

void m568::CCameraObj::proc_B4A0()
{
    int dur = 90;
    float t = (float)m_frame / (float)dur;
    if (t > 1.0f) {
        t = 1.0f;
    }
    t = (3.0f - 2.0f * t) * (t * t);
    m_camera.lerpView(m_viewFrom, m_viewTo, t);
    m_camera.writePos(1);
}

// VARS OK: only cross-unit symbol names differ (vtables data_3E4/23C, singleton bss A14); also covers CSingleton<CCameraObj> dtor fn_1_9F04
m568::CCameraObj::~CCameraObj()
{
}

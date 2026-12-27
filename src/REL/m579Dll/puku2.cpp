#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/hu3d.h"
#include <stdio.h>

// TODO(shared header): libc / operator new decls missing
extern "C" void abort(void);

extern "C" void fn_1_9668(HuVecF *pos, int seId); // camera.cpp

static void fn_1_7468(CLinkList<m579::CPuku> *list, void (*func)(m579::CPuku *));
static void fn_1_74C8(m579::CPuku *begin, CLinkNodeBase *end, void (*func)(m579::CPuku *));
static void fn_1_64E0(m579::CPuku *puku);

// jumping fish list
static CLinkList<m579::CPuku> lbl_1_bss_9FC;
MG_SPEC m579::CEffect *CSingleton<m579::CEffect>::ms_pointer MG_SPEC_INIT;

static const HuVecF lbl_1_rodata_FC = { 0.0f, 0.0f, 0.0f };
static const HuVecF lbl_1_rodata_160 = { 0.0f, 0.0f, 0.0f };

static inline float VecMag(HuVecF *v)
{
    return PSVECMag(v);
}

// VARS OK: fn_1_682C/6990 (ctor/dtor helpers) and fn_1_6AD4 (proc_jump) differ from the target only in data/bss
// symbol identities (ms_pointer<CZako> vs lbl_1_bss_A14, PTMF constants at .data 0x34 vs 0x244 of the other unit).
m579::CPuku::CPuku(CModel &src, int big)
    : m_motion(-1)
    , m_x18(0)
    , m_tick(0)
    , m_model(src)
    , m_used(0)
    , m_big(big)
    , m_inWater(0)
{
    lbl_1_bss_9FC.InsertBack(this);
    Hu3DModelCameraSet(m_model, 1);
    m_model.setScale(big != 0 ? 1.5 : 1.0);
    m_model.setAttr(1);
    m_model.setLayer(0);
    m_model.setShadow();
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_prev.x = 0.0f;
    m_prev.y = 0.0f;
    m_prev.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_model.setPos(m_pos);
    setProc(&CPuku::proc_reset);
}


m579::CPuku *m579::fn_1_62B4(CFishMan *owner, int big)
{
    CPuku *p = lbl_1_bss_9FC.Begin();
    CPuku *end = lbl_1_bss_9FC.End();
    float dist = 2000.0f;
    for (; p != end; p = p->next()) {
        if (p->m_used == 0 && big == p->m_big) {
            p->m_used = 1;
            p->m_owner = owner;
            p->setProc(&CPuku::proc_start);
            return p;
        }
    }
    return 0;
}

void m579::fn_1_6388(void)
{
    while (!lbl_1_bss_9FC.IsEmpty()) {
        CPuku *p = lbl_1_bss_9FC.Last();
        delete p;
    }
}

void m579::fn_1_645C(void)
{
    fn_1_7468(&lbl_1_bss_9FC, fn_1_64E0);
    CPuku *p = lbl_1_bss_9FC.Begin();
    if (p != lbl_1_bss_9FC.End()) {
        p->removeLink();
        lbl_1_bss_9FC.InsertBack(p);
    }
}

static void fn_1_64E0(m579::CPuku *puku)
{
    (puku->*puku->m_proc)();
    puku->updateModel();
    puku->m_tick++;
    puku->checkSplash();
}

void m579::CPuku::checkSplash()
{
    if ((m_pos.y > -150.0 && m_prev.y <= -150.0) || (m_pos.y < -150.0 && m_prev.y >= -150.0)) {
        new CSplash(&m_pos, m_big);
    }
    m_prev.x = m_pos.x;
    m_prev.y = m_pos.y;
    m_prev.z = m_pos.z;
}

void m579::CPuku::updateModel()
{
    if (m_inWater == 0 && m_pos.y > -150.0) {
        int se;
        m_inWater = 1;
        if (m_big != 0) {
            se = 0x95F;
        } else {
            se = 0x956;
        }
        fn_1_9668(&m_pos, se);
    }
    if (m_inWater == 1 && m_pos.y < -150.0) {
        int se;
        m_inWater = 0;
        if (m_big != 0) {
            se = 0x95A;
        } else {
            se = 0x959;
        }
        fn_1_9668(&m_pos, se);
    }
    m_model.setRot(m_rot);
    m_model.setPos(m_pos);
    int layer;
    if (m_pos.y < -150.0) {
        layer = 0;
    } else {
        layer = 5;
    }
    m_model.setLayer(layer);
    float tp = 1.0f;
    if (m_pos.y < -150.0) {
        double t = (-150.0 - m_pos.y) / 550.0;
        double v;
        if (t < 1.0) {
            v = t;
        } else {
            v = 1.0;
        }
        double w = v;
        double x = w;
        tp = 0.5 * (1.0 - x);
    }
    m_model.setTPLvl(tp);
}

void m579::CPuku::setMotion(int motion, u8 loop)
{
    CZako *zako = CZako::GetSingletonPtr();
    s16 mdl = m_model;
    s16 id = *zako->m_motIds.at(motion);
    if (m_motion != motion) {
        m_model.resetAttr(0x40000002);
        Hu3DMotionShiftSet(mdl, id, 0.0f, 8.0f, loop == 0 ? 0x40000001 : 0);
        m_motion = motion;
    }
}

void m579::CPuku::proc_reset()
{
    m_used = 0;
    m_model.setAttr(1);
    m_pos.y = -500.0f;
    m_prev.x = m_pos.x;
    m_prev.y = m_pos.y;
    m_prev.z = m_pos.z;
}

void m579::CPuku::proc_start()
{
    if (m_big != 0) {
        new CWaterSpark(&m_pos);
    }
    m_model.resetAttr(1);
    Hu3DMotionSpeedSet(m_model, 1.0f);
    setMotion(0, 0);
}

void m579::CPuku::proc_jump()
{
    HuVecF targets[5] = {
        { 0.0f, 0.0f, -1000.0f },
        { 0.0f, 0.0f, 1000.0f },
        { 1000.0f, 0.0f, 0.0f },
        { -1000.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f },
    };
    int idx = 0;
    if (m_pos.x > 0.0f) {
        float z = m_pos.z;
        float az;
        if (z < 0.0f) {
            az = -z;
        } else {
            az = z;
        }
        if (m_pos.x > az) {
            idx = 2;
        } else if (m_pos.z > 0.0f) {
            idx = 1;
        }
    } else {
        float z = m_pos.z;
        float az;
        if (z < 0.0f) {
            az = -z;
        } else {
            az = z;
        }
        if (-m_pos.x > az) {
            idx = 3;
        } else if (m_pos.z > 0.0f) {
            idx = 1;
        }
    }
    if (m_mode == 0) {
        idx = 4;
    }
    HuVecF dir = lbl_1_rodata_FC;
    dir.x = m_pos.x;
    dir.z = m_pos.z;
    PSVECSubtract(&targets[idx], &m_pos, &dir);
    float len = VecMag(&dir);
    PSVECScale(&dir, &dir, 1.0f / len);
    float speed = 5.0f;
    PSVECScale(&dir, &dir, speed);
    PSVECSubtract(&dir, &m_vel, &dir);
    PSVECScale(&dir, &dir, 0.05f);
    dir.y = -0.4086104f;
    PSVECAdd(&dir, &m_vel, &m_vel);
    PSVECAdd(&m_vel, &m_pos, &m_pos);
    float x = m_pos.x;
    float z = m_pos.z;
    float d = sqrt(x * x + z * z);
    if (d > 500.0 && d < 800.0) {
        float lim = (m_big != 0) ? 70.0 : 20.0;
        if (m_pos.y < lim) {
            int se;
            m_pos.y = lim;
            m_vel.y = m_vel.y * -0.5f;
            if (m_big != 0) {
                se = 0x958;
            } else {
                se = 0x957;
            }
            fn_1_9668(&m_pos, se);
        }
    }
    m_rot.x = m_rot.x - 0.05f * m_rot.x;
    m_rot.y = m_rot.y + 3.0;
    if (m_rot.y > 180.0f) {
        m_rot.y = m_rot.y - 360.0f;
    }
    if (m_pos.y < -700.0) {
        setProc(&CPuku::proc_reset);
    }
    m_model.resetAttr(1);
    Hu3DMotionSpeedSet(m_model, 1.0f);
    if (m_vel.y > 0.0f) {
        setMotion(1, 0);
    } else {
        setMotion(0, 0);
    }
    if (m_big != 0) {
        new CWaterSpark(&m_pos);
    }
}

void m579::CPuku::setJump(u8 mode)
{
    m_mode = mode;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setProc(&CPuku::proc_jump);
    HuVecF dir = lbl_1_rodata_160;
    dir.x = m_pos.x;
    dir.z = m_pos.z;
    float len = VecMag(&dir);
    PSVECScale(&dir, &dir, 1.0f / len);
    float speed = 5.0f;
    PSVECScale(&dir, &m_vel, speed);
}

static void fn_1_7468(CLinkList<m579::CPuku> *list, void (*func)(m579::CPuku *))
{
    fn_1_74C8(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

static void fn_1_74C8(m579::CPuku *begin, CLinkNodeBase *end, void (*func)(m579::CPuku *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

extern "C" s16 *fn_1_7528(m579::CVecS16 *vec, int idx)
{
    if ((u32)idx >= vec->m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    s16 **pd = &vec->m_data;
    return *pd + idx;
}

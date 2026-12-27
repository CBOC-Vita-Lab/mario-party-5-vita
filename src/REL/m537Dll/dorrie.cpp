#include "REL/m537Dll.h"
#include <stdio.h>
#include "REL/m501/stdvec.h"
#include "game/hu3d.h"
#include "game/data.h"

// TODO(shared header): libc decl missing
extern "C" void abort(void);

#ifndef TARGET_PC // GCC: one definition only (water.cpp has it; MWCC merged the duplicates)
MG_SPEC m537::CWater *CSingleton<m537::CWater>::ms_pointer MG_SPEC_INIT;
#endif

// VARS OK: fn_1_6308, fn_1_68C0: only call-target names differ (fn_1_6D0C = CVecS16Pod::insert is still unpaired).
// NONMATCHING: CVecS16Pod::insert (0x6D0C, 0x2E4 vs 0x3B0 bytes): the original is the MSL POD insert with
// memmove/memcpy paths; the same function is unmatched in m521Dll/player.cpp. Behaviour: insert n copies of a value
// at a position, growing the vector (capacity doubling).

static inline double Sq(const double &v) { return v*v; }
static inline double AbsD(double x)
{
    if (x < 0.0) {
        return -x;
    }
    return x;
}
static inline double MinD(double a, double b) { return (a < b) ? a : b; }
static inline double MaxD(double a, double b) { return (a > b) ? a : b; }

static const char *lbl_1_data_224[2] = { "stage_a", "spling_in" };

static const u32 lbl_1_rodata_80[4] = { 0x5F0003, 0x5F0004, 0x5F0005, 0x5F0006 };

m537::CDorrie::CDorrie(int type)
    : CModel(lbl_1_rodata_80[type]),
    m_angle(0.0, 360.0, 0.0),
    m_cur(0.0),
    m_target(0.0),
    m_time(0.0),
    m_duration(0.0),
    m_pending(false),
    m_frame(0),
    m_motionId(),
    m_shadowDelay(170),
    m_shadow(new CModel(0x5F0007))
{
    setLayer(5);
    initMotions();
    m_shadow->setLayer(1);
    m_shadow->setAttr(0x40000002);
}

m537::CDorrie::~CDorrie()
{
}

void m537::CDorrie::update()
{
    bool fire = false;
    if(m_shadowDelay > 0) {
        if(--m_shadowDelay == 0) {
            fire = true;
        }
    }
    if(fire) {
        setShadowMap();
    }
    updateRot();
    updateOverlay();
    spawnRipple();
    m_frame++;
}

void m537::CDorrie::updateRot()
{
    if(!m_angle.equals(m_target)) {
        if(m_duration <= 0.0 || m_time >= m_duration) {
            m_angle.set(m_target);
        } else {
            double t = Sq(1.0-cos(3.141592653589793*(m_time/m_duration)))*0.25;
            m_angle.step(m_cur, m_target, t);
            m_time += 0.016666666666666666;
        }
        HuVecF rot = { 0.0f, 0.0f, 0.0f };
        rot.y = m_angle.get();
        setRot(rot);
        m_shadow->setRot(rot);
    }
}

void m537::CDorrie::spawnRipple()
{
    if(m_frame % 300 == 0) {
        HuVecF pos;
        getPos(1, &pos);
        CSingleton<m537::CWater>::GetSingletonPtr()->addImpulse(&pos, -0.2f);
    }
}

MtxPtr m537::CDorrie::getMtx(int which, Mtx mtx)
{
    int id = *this;
    switch(which) {
        case 0:
        default:
            id = *this;
            break;

        case 1:
            id = *m_shadow;
            break;
    }
    Hu3DModelObjMtxGet(id, lbl_1_data_224[which], mtx);
    return mtx;
}

HuVecF *m537::CDorrie::getPos(int which, HuVecF *out)
{
    HuVecF zero = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    int id = *this;
    switch(which) {
        case 0:
        default:
            id = *this;
            break;

        case 1:
            id = *m_shadow;
            break;
    }
    Hu3DModelObjMtxGet(id, lbl_1_data_224[which], mtx);
    PSMTXMultVec(mtx, &zero, out);
    return out;
}

void m537::CDorrie::setTarget(double angle, double duration)
{
    m_cur = m_angle.get();
    m_target = angle;
    m_time = 0.0;
    m_duration = duration;
}

void m537::CDorrie::setPending()
{
    m_pending = true;
}

void m537::CDorrie::updateOverlay()
{
    if(m_pending) {
        if(!m_angle.notEquals(m_target)) {
            setOverlay(0, false);
            Hu3DMotionOverlaySpeedSet(*this, 0.4f);
            setLayer(2);
            m_shadow->resetAttr(0x40000002);
            Hu3DMotionSpeedSet(*m_shadow, 0.4f);
            m_pending = false;
        }
    }
}

void m537::CDorrie::initMotions()
{
    m_motionId.clear();
    loadMotion(0x5F0009);
    loadMotion(0x5F0008);
    (m_motionId.size() == 2) ? (void)0 : (void)__assert_fail("m_motion_id.size() == NUMBER_OF_MOTION", "dorrie.cpp", 179);
    int id = *this;
    s16 *mot = m_motionId.at(1);
    Hu3DMotionSet(id, *mot);
    setAttr(0x40000001);
}

void m537::CDorrie::loadMotion(int dataNum)
{
    int id = *this;
    void *data = HuDataSelHeapReadNum(dataNum, 0x10000000, HEAP_MODEL);
    s16 mot = Hu3DJointMotion(id, data);
    s16 **pd = &m_motionId.m_data;
    s16 *pos = *pd + m_motionId.m_size;
    m_motionId.insert(pos, 1, mot);
}

void m537::CDorrie::setOverlay(int idx, bool flag)
{
    int id = *this;
    s16 *mot = m_motionId.at(idx);
    int motId = (s16)*mot;
    Hu3DMotionOverlaySet(id, motId);
    resetAttr(0x40000E00);
    if(flag) {
        setAttr(0x40000200);
    }
}

s16 *m537::CVecS16Pod::at(u32 idx)
{
    if(idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    s16 **pd = &m_data;
    return *pd + idx;
}

void m537::CAngleRange::set(double v)
{
    m_value = wrap(v);
}

bool m537::CAngleRange::equals(double v)
{
    return m_value == wrap(v);
}

bool m537::CAngleRange::notEquals(double v)
{
    return m_value != wrap(v);
}

void m537::CAngleRange::step(double from, double to, double t)
{
    m_value = wrap(from+t*delta(from, to));
}

double m537::CAngleRange::wrap(double v)
{
    if(v < m_min) {
        return m_max-fmod(m_min-v, m_range);
    }
    if(v >= m_max) {
        return m_min+fmod(v-m_max, m_range);
    }
    return v;
}

double m537::CAngleRange::get()
{
    return m_value;
}

m537::CAngleRange::CAngleRange(double a, double b, double v)
{
    m_min = MinD(a, b);
    m_max = MaxD(a, b);
    m_range = m_max - m_min;
    m_value = wrap(v);
}

void m537::CVecS16Pod::insert(s16 *pos, u32 n, const s16 &val)
{
    std::std::__vector_insert<s16>(m_cap, m_size, m_data, pos, n, val);
}

double m537::CAngleRange::delta(double a, double b)
{
    double result;
    double d = wrap(b) - wrap(a);
    double ad = AbsD(d);
    if (ad < m_range * 0.5) {
        result = d;
    } else {
        result = (m_range - ad) * (double)((d < 0.0) ? 1 : -1);
    }
    return result;
}

#include "REL/m512Dll.h"
#include "game/hsfex.h"
#include "REL/m501/m501_random.h"

// The original inlines the MSL sqrt(double) (4 Newton iterations) from math.h.
extern inline double sqrt(double x)
{
    if (x > 0.0) {
        double guess = __frsqrte(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    }
    else if (x == 0)
        return 0;
    else if (x)
        return NAN;

    return INFINITY;
}

extern "C" {
// vector<s16> helpers defined in player.cpp
s16 *fn_1_CA88(m512::CVecS16 *vec, int idx);
void fn_1_CBC0(m512::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_CF70(m512::CVecS16 *vec, u32 n);

s16 fn_1_E904(m512::CZakoMan *zm, int fileId);
void fn_1_EF9C(void);
void fn_1_F070(void);
void fn_1_F0F4(m512::CZako *z);
void fn_1_F168(m512::CZako *z);
void fn_1_F1E4(m512::CZako *z);
int fn_1_FB38(m512::CZako *z);
int fn_1_FCCC(m512::CZako *z);
float fn_1_10444(m512::CZako *z);
void fn_1_105B0(CLinkNodeBase *list, void (*func)(m512::CZako *));
void fn_1_10610(m512::CZako *begin, CLinkNodeBase *end, void (*func)(m512::CZako *));
}

static CTickTimer lbl_1_bss_A88(120);
static CTickTimer lbl_1_bss_A8C(210);
static CTickTimer lbl_1_bss_A90(210);
CLinkList<m512::CZako> m512::CZakoMan::s_zakoList;

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "zako.cpp", line)))

m512::CZakoMan::CZakoMan()
    : m_model(0x460009)
{
    s16 id = m_model.getMdlId();
    Hu3DModelAttrSet(id, 1);
    m_motIds.clear();
    fn_1_CF70(&m_motIds, 3);
    fn_1_E904(this, 0x46000D);
    fn_1_E904(this, 0x46000E);
    fn_1_E904(this, 0x46000F);
    ((m_motIds.size() == 3) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_PMOTION", "zako.cpp", 0x37)));
    HuVecF pos[8] = {
        { -300.0f, 49.0f, -500.0f },
        { 0.0f, 49.0f, -500.0f },
        { 300.0f, 49.0f, -500.0f },
        { -800.0f, 49.0f, 0.0f },
        { 800.0f, 49.0f, 0.0f },
        { -300.0f, 49.0f, 500.0f },
        { 0.0f, 49.0f, 500.0f },
        { 300.0f, 49.0f, 500.0f },
    };
    for (int i = 0; i < 8; i++) {
        new CZako(&pos[i]);
    }
}

extern "C" s16 fn_1_E904(m512::CZakoMan *zm, int fileId)
{
    s16 mot = Hu3DJointMotion((s16)zm->m_model, HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL));
    s16 **pd = &zm->m_motIds.m_data;
    s16 *end = *pd + zm->m_motIds.m_size;
    fn_1_CBC0(&zm->m_motIds, end, 1, &mot);
    return mot;
}

m512::CZakoMan::~CZakoMan()
{
    fn_1_EF9C();
}

void m512::CZakoMan::on_update()
{
    fn_1_F070();
}

void m512::CZakoMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        break;
    }
}

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a - b) - 0x8000) & 0xFFFF) - 0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625 * fix;
}

extern "C" float fn_1_EB1C(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

extern "C" float fn_1_EBD4(float a, float b, float max)
{
    float diff = fn_1_EB1C(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    }
    else if (diff > max) {
        ret = max;
    }
    else {
        ret = diff;
    }
    return ret;
}

extern "C" void fn_1_F070(void)
{
    fn_1_105B0((CLinkNodeBase *)&m512::CZakoMan::s_zakoList, fn_1_F0F4);
    m512::CZako *first = m512::CZakoMan::s_zakoList.Begin();
    if (first != m512::CZakoMan::s_zakoList.End()) {
        first->removeLink();
        m512::CZakoMan::s_zakoList.InsertBack(first);
    }
}

extern "C" void fn_1_EF9C(void)
{
    while (!m512::CZakoMan::s_zakoList.IsEmpty()) {
        m512::CZako *z = (m512::CZako *)m512::CZakoMan::s_zakoList.Last();
        delete z;
    }
}

m512::CZako::CZako(HuVecF *pos)
    : m_zero30(0),
    m_model(0x460009)
{
    CZakoMan::s_zakoList.InsertBack(this);
    m_hit = 0;
    m_angle = 0.0f;
    m_motion = -1;
    m_bump = 0;
    m_speed = 0.0f;
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    s16 id = m_model.getMdlId();
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelScaleSet(id, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrReset(id, 1);
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, 0x4000);
    m_angle = fn_1_10444(this);
    fn_1_FCCC(this);
    m_f40 = m_f44 = m_f48 = 0.0f;
    m_f4C = 0.0f;
    m_f54 = 0;
    m_timer = 0;
    m_turn = 0.0f;
    m_turnTarget = 70.0f * CRandom::randomMantissa() - 40.0f;
    m_radius = 750.0f;
    m_model.setPos(m_pos);
    setProc(&CZako::proc_init);
}

extern "C" void fn_1_F0F4(m512::CZako *z)
{
    (z->*(z->m_proc))();
    z->m_hit = 0;
    fn_1_F1E4(z);
    z->hit() |= fn_1_FCCC(z);
    fn_1_F168(z);
}

extern "C" void fn_1_F168(m512::CZako *z)
{
    double ang = z->m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = ang;
    rot.z = 0.0f;
    z->m_model.setRot(rot);
    z->m_model.setPos(z->m_pos);
}


extern "C" void fn_1_F1E4(m512::CZako *z)
{
    HuVecF mine = z->m_pos;
    if (z->m_bump > 0) {
        z->m_bump--;
    }
    for (m512::CZako *o = m512::CZakoMan::s_zakoList.Begin(), *end = m512::CZakoMan::s_zakoList.End(); o != end; o = o->next()) {
        if (z != o) {
            HuVecF theirs = o->m_pos;
            HuVecF diff;
            PSVECSubtract(&o->m_pos, &z->m_pos, &diff);
            float dist = PSVECMag(&diff);
            if (!(dist >= 120.0f)) {
                float a = 0.5f;
                float b = 1.0f - a;
                HuVecF pushA, pushB;
                PSVECScale(&diff, &diff, (120.0f - dist) / dist);
                PSVECScale(&diff, &pushA, 1.05f * -a);
                PSVECScale(&diff, &pushB, 1.05f * b);
                PSVECAdd(&pushA, &z->m_pos, &z->m_pos);
                PSVECAdd(&pushB, &o->m_pos, &o->m_pos);
                int v;
                if (b >= 0.5f) {
                    v = 5;
                } else {
                    v = 0;
                }
                o->m_bump = v;
                z->hit() |= fn_1_FCCC(z);
                o->hit() |= fn_1_FCCC(o);
            }
        }
    }
}


static inline s16 *vecAt(m512::CVecS16 *v, int i)
{
    return fn_1_CA88(v, i);
}

inline void m512::CZako::setMotionI(int motion, u8 loop)
{
    CZakoMan *zm = CZakoMan::GetSingletonPtr();
    s16 mdl = m_model.getMdlId();
    CVecS16 *v = &zm->m_motIds;
    s16 *r = fn_1_CA88(v, motion);
    s16 *p = r;
    s16 mot = *p;
    if (m_motion != motion) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        Hu3DMotionShiftSet(mdl, mot, 0.0f, 8.0f, (loop == 0) ? 0x40000001 : 0);
        m_motion = motion;
    }
}

void m512::CZako::setMotion(int motion, u8 loop)
{
    CZakoMan *zm = CZakoMan::GetSingletonPtr();
    s16 mdl = m_model.getMdlId();
    s16 *p = fn_1_CA88(&zm->m_motIds, motion);
    s16 mot = *p;
    if (m_motion != motion) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        u32 attr;
        if (loop == 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, mot, 0.0f, 8.0f, attr);
        m_motion = motion;
    }
}

void m512::CZako::proc_init()
{
    setProc(&CZako::proc_walk);
}

// NONMATCHING (fn_1_F534/F7CC/F968, the CZako proc_* methods): only the .data offsets of the Vec literals differ; logic identical
void m512::CZako::proc_walk()
{
    m_angle = fn_1_10444(this);
    if (m_turnTarget > m_turn) {
        m_turn += 2.0;
        if (m_turnTarget < m_turn) {
            m_turn = m_turnTarget;
        }
    }
    if (m_turnTarget < m_turn) {
        m_turn -= 2.0;
        if (m_turnTarget > m_turn) {
            m_turn = m_turnTarget;
        }
    }
    m_angle += m_turn;
    if (m_angle > 180.0f) {
        m_angle -= 360.0f;
    }
    if (m_angle < -180.0f) {
        m_angle += 360.0f;
    }
    if ((m_speed += 0.016666668f) > 1.0f) {
        m_speed = 1.0f;
        if ((CRandom::irandom() & 0x7F) == 0) {
            setProc(&CZako::proc_run);
            m_timer = 0;
        }
    }
    fn_1_FB38(this);
    Hu3DMotionSpeedSet((s16)m_model, m_speed);
    setMotionI(0, 0);
}

void m512::CZako::proc_run()
{
    m_timer++;
    if ((float)m_timer > 60.0f) {
        setProc(&CZako::proc_turn);
    }
    m_speed = 3.0f;
    fn_1_FB38(this);
    Hu3DMotionSpeedSet((s16)m_model, 1.0f);
    setMotionI(1, 1);
}

void m512::CZako::proc_turn()
{
    u8 done = 0;
    if ((m_speed -= 0.033333335f) < 0.0f) {
        m_speed = 0.0f;
        done = 1;
    }
    if (done) {
        m_speed = 0.0f;
        setProc(&CZako::proc_walk);
        m_turnTarget = 70.0f * CRandom::randomMantissa() - 10.0f;
    }
    fn_1_FB38(this);
    Hu3DMotionSpeedSet((s16)m_model, 1.0f);
    setMotionI(2, 0);
}

// NONMATCHING: only the bss placement of the function-local statics differs; logic identical
extern "C" int fn_1_FB38(m512::CZako *z)
{
    static double fps = 60.0;
    Mtx m;
    HuVecF in;
    HuVecF out;
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = 1.5f * z->m_speed;
    PSMTXRotRad(m, 'y', 0.017453292f * z->m_angle);
    PSMTXMultVec(m, &in, &out);
    z->m_pos.x += 100.0 * (out.x / fps);
    z->m_pos.y += 100.0 * (out.y / fps);
    z->m_pos.z += 100.0 * (out.z / fps);
    if (z->m_speed <= 0.01f) {
        return 0;
    }
    return 1;
}

extern "C" int fn_1_FCCC(m512::CZako *z)
{
    float dx = z->m_pos.x - -104.0f;
    float dz = z->m_pos.z - 550.0f;
    double d = sqrt((double)dx * dx + (double)dz * dz);
    if (d < 150.0) {
        z->m_pos.x = -104.0 + 150.0 * (dx / d);
        z->m_pos.z = 550.0 + 150.0 * (dz / d);
        if (z->m_pos.z > 550.0f) {
            z->m_pos.z = 550.0f;
        }
        if (z->m_pos.z < 380.0f) {
            z->m_pos.z = 380.0f;
        }
        return 1;
    }
    if (z->m_pos.x > -300.0 && z->m_pos.x < 300.0) {
        if (z->m_pos.z > 0.0f) {
            if (z->m_pos.z > 550.0f) {
                z->m_pos.z = 550.0f;
                z->m_radius = 550.0f;
                return 1;
            }
            if (z->m_pos.z < 380.0f) {
                z->m_pos.z = 380.0f;
                z->m_radius = 380.0f;
                return 0;
            }
        } else {
            if (z->m_pos.z < -550.0f) {
                z->m_pos.z = -550.0f;
                z->m_radius = 550.0f;
                return 1;
            }
            if (z->m_pos.z > -380.0f) {
                z->m_pos.z = -380.0f;
                z->m_radius = 380.0f;
                return 0;
            }
        }
        float t = z->m_pos.z;
        float r;
        if (t < 0.0f) {
            r = -t;
        } else {
            r = t;
        }
        z->m_radius = r;
        return 0;
    }
    double c = 300.0;
    if (z->m_pos.x < 0.0f) {
        c = -c;
    }
    double ex = z->m_pos.x - c;
    float ez = z->m_pos.z;
    double r2 = sqrt(ex * ex + (double)ez * ez);
    z->m_radius = r2;
    if (r2 < 380.0) {
        z->m_pos.x = c + 380.0 * (ex / r2);
        z->m_pos.z = 380.0 * (ez / r2);
        z->m_radius = 380.0f;
        return 0;
    }
    if (r2 > 550.0) {
        z->m_pos.x = c + 550.0 * (ex / r2);
        z->m_pos.z = 550.0 * (ez / r2);
        z->m_radius = 550.0f;
        return 1;
    }
    return 0;
}

extern "C" float fn_1_10444(m512::CZako *z)
{
    if (z->m_pos.x > -300.0 && z->m_pos.x < 300.0) {
        if (z->m_pos.z > 0.0f) {
            return 90.0f;
        }
        return -90.0f;
    }
    float c = 300.0f;
    if (z->m_pos.x < 0.0f) {
        c = -c;
    }
    float dx = z->m_pos.x - c;
    float dz = z->m_pos.z;
    float a = 90.0 + 180.0 * (atan2(dx, dz) / 3.141592653589793);
    if (a > 180.0f) {
        a -= 360.0f;
    }
    return a;
}

extern "C" void fn_1_105B0(CLinkNodeBase *list, void (*func)(m512::CZako *))
{
    CLinkNodeBase *end = list;
    m512::CZako *begin = (m512::CZako *)list->getNextNode();
    fn_1_10610(begin, end, func);
}

extern "C" void fn_1_10610(m512::CZako *begin, CLinkNodeBase *end, void (*func)(m512::CZako *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

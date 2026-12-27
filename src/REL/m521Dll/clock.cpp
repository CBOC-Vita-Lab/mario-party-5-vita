#include "REL/m521Dll.h"

// CSingleton<CMinigameCore>::ms_pointer (lbl_1_bss_C): first definition in the module, shared by all units.
MG_SPEC CMinigameCore *CSingleton<CMinigameCore>::ms_pointer MG_SPEC_INIT;

extern "C" double fmod(double x, double y);
float Wrap(float a, float b);
bool StepAngle(float *p, float target, float delta);
float WrapMinute(float x);
bool SegCross(HuVecF *a, HuVecF *b, Mtx m, float len);
float AngleDiff(double a, double b);
HuVecF *Dir2D(HuVecF *v, double deg);

// m501_singleton.h redefines ASSERT_LINE with the file name "singleton.h"; clock.cpp asserts use their own name.
#define CLOCK_ASSERT(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "clock.cpp", line)))

// game_master.cpp: set while the game-master "demo" mode is active (lbl_1_bss_A5C)
extern u8 lbl_1_bss_A5C;

static CTickTimer lbl_1_bss_0(120);
static CTickTimer lbl_1_bss_4(210);
static CTickTimer lbl_1_bss_8(210);

// rodata_10: face model data ids per clock id; rodata_20: hand model data ids per clock id
static const int s_faceIds[2][2] = { { 0x4F000A, 0x4F000B }, { 0x4F000C, 0x4F000D } };
static const int s_handIds[3][2] = { { 0x4F0005, 0x4F0004 }, { 0x4F0009, 0x4F0008 }, { 0x4F0007, 0x4F0006 } };
#ifdef TARGET_PC
// The original reads s_faceIds[2] out of bounds, which is the first row of s_handIds in rodata.
#define FACE_IDS(id) ((id) < 2 ? s_faceIds[id] : s_handIds[0])
#else
#define FACE_IDS(id) (s_faceIds[id])
#endif
// rodata_108: sound effect per clock id and hand
static const int s_seIds[2][2] = { { 0x734, 0x736 }, { 0x735, 0x737 } };

bool m521::CClock::IsReady()
{
    bool ready = false;
    if (m_enable[0] != 0 && m_enable[1] != 0) {
        ready = true;
    }
    return ready;
}

m521::CClock::CClock(int id, HuVecF *pos)
    : m_id(id)
    , m_pos(*pos)
{
    Mtx m1;
    Mtx m0;
    Mtx rot;

    if (id >= 0 || id <= 1) {
        // ORIGINAL BUG: the condition is always true; for id 2 the face tables are read out of bounds
        // (the original then reads the first row of the hand table: s_handIds[0]).
        CModel *mdlB = new CModel((unsigned int)FACE_IDS(id)[0]);
        CModel *mdlA = new CModel((unsigned int)FACE_IDS(id)[1]);
        mdlB->setAttr(0x40000002);
        mdlA->setAttr(0x40000002);
        Hu3DModelShadowMapSet(mdlB->getMdlId());
        Hu3DModelShadowMapSet(mdlA->getMdlId());
        m_face[1] = mdlB;
        m_face[0] = mdlA;
    }
    if (id == 2) {
        PSMTXTrans(m0, 0.0f, -8.0f, 8.5f);
        PSMTXTrans(m1, 0.0f, 0.0f, 8.5f);
    } else {
        PSMTXTrans(m0, 0.0f, -7.235f, 0.0f);
        PSMTXTrans(m1, 0.0f, 7.545f, 0.0f);
    }
    if (id == 2) {
        PSMTXRotRad(rot, 'X', 0.6981317f);
        PSMTXConcat(rot, m0, m0);
        PSMTXConcat(rot, m1, m1);
    }
    {
        float x, y, z;
        z = pos->z;
        y = pos->y;
        x = pos->x;
        PSMTXTransApply(m0, m0, x, y, z);
    }
    {
        float x, y, z;
        z = pos->z;
        y = pos->y;
        x = pos->x;
        PSMTXTransApply(m1, m1, x, y, z);
    }
    m_hand[0] = new CClockHand(s_handIds[id][0], m0);
    m_hand[1] = new CClockHand(s_handIds[id][1], m1);
    setAngleA(6, 0);
    setAngleB(6, 0);
    copyAngleB();
    m_timer = 0.0f;
    m_state = 0;
    enable();
    m_moved[0] = 0.0f;
    m_moved[1] = 0.0f;
    m_se[0] = -1;
    m_se[1] = -1;
    m_tick = 0;
    m_lastTick[0] = -1;
    m_lastTick[1] = -1;
}

m521::CClock::~CClock()
{
}

static inline void MtxColumnX(Mtx m, HuVecF *out)
{
    out->x = m[0][0];
    out->y = m[1][0];
    out->z = m[2][0];
}

static inline void MtxColumnXW(Mtx m, HuVecF *out)
{
    float(*m2)[4] = m;
    MtxColumnX(m2, out);
}

void m521::CClock::getHandDir(HuVecF *out, int hand)
{
#ifdef TARGET_PC
    // ORIGINAL BUG: m_hand[hand] is not range-checked; a hand outside 0..1 reads out of bounds.
    if (hand < 0 || hand > 1) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return;
    }
#endif
    CClockHand *h = m_hand[hand];
    float(*m)[4] = h->m_cur;
    MtxColumnXW(m, out);
}

void m521::CClock::getHandPoint(HuVecF *out, int hand, float a, float b)
{
    float(*m)[4] = NULL;
    switch (hand) {
        case 0: {
            a *= -250.0f;
            CClockHand *h = m_hand[0];
            float(*t)[4] = h->m_cur;
            float(*t2)[4] = t;
            m = t2;
            break;
        }
        case 1: {
            a *= -330.0f;
            CClockHand *h = m_hand[1];
            float(*t)[4] = h->m_cur;
            float(*t2)[4] = t;
            m = t2;
            break;
        }
    }
    out->x = b;
    out->y = 0.0f;
    out->z = a;
    PSMTXMultVec(m, out, out);
}

void m521::CClock::start()
{
    m_timer = 30.0f;
    m_state = 1;
    disable();
}

bool m521::CClock::isIdle()
{
    return m_state == 0;
}

void m521::CClock::setAngleA(int a, int b)
{
    m_time = (float)(b + (a * 60));
    m_angle[0] = (-360.0f * m_time) / 720.0f;
    m_angle[1] = (-360.0f * m_time) / 60.0f;
    m_lag[0] = 0;
    m_lag[1] = 0;
}

void m521::CClock::setAngleB(int a, int b)
{
    float t = (float)(b + (a * 60));
    m_target[0] = (-360.0f * t) / 720.0f;
    m_target[1] = (-360.0f * t) / 60.0f;
}

void m521::CClock::copyAngleB()
{
    m_target2[0] = m_target[0];
    m_target2[1] = m_target[1];
}

// The original inlines Wrap/StepAngle/WrapMinute into later functions but also keeps out-of-line copies.
#pragma auto_inline on
float Wrap(float a, float b)
{
    a = fmod(a, b);
    if (a < 0.0f) {
        a += b;
    }
    return a;
}

bool StepAngle(float *p, float target, float delta)
{
    float cur = Wrap(*p + delta, 360.0);
    float dst = Wrap(target, 360.0);
    bool res = ((cur - dst) < 0.0f ? -(cur - dst) : (cur - dst)) < (delta < 0.0f ? -delta : delta);
    *p = res ? dst : cur;
    return res;
}

float WrapMinute(float x)
{
    float q = Wrap(2.0f * x, 720.0) / 720.0f;
    return 59.0f * q;
}
#pragma auto_inline reset

void m521::CClock::update()
{
    updateState();
    m_hand[1]->setAngle(m_angle[1]);
    m_hand[0]->setAngle(m_angle[0]);
    CModel *f1 = m_face[1];
    if (f1 != NULL) {
        s16 mdl = f1->getMdlId();
        Hu3DMotionTimeSet(mdl, WrapMinute(m_moved[1]));
    }
    CModel *f0 = m_face[0];
    if (f0 != NULL) {
        s16 mdl = f0->getMdlId();
        Hu3DMotionTimeSet(mdl, WrapMinute(m_moved[0]));
    }
    bool stopA = false;
    if (m_cnt[0].m_val > 0) {
        if (--m_cnt[0].m_val == 0) {
            stopA = true;
        }
    }
    if (stopA) {
        stopSe(0);
    }
    bool stopB = false;
    if (m_cnt[1].m_val > 0) {
        if (--m_cnt[1].m_val == 0) {
            stopB = true;
        }
    }
    if (stopB) {
        stopSe(1);
    }
    m_lag[0] = m_lag[0] - 1;
    m_lag[1] = m_lag[1] - 1;
    m_tick = m_tick + 1;
}

void m521::CClock::updateState()
{
    switch (m_state) {
        case 0:
            break;
        case 1:
            m_angle[0] = m_angle[0] - m_timer;
            m_angle[1] = m_angle[1] - m_timer;
            m_timer = m_timer - 1.0 / 6.0;
            if (m_timer < 10.0f) {
                m_state = m_state + 1;
            }
            break;
        case 2:
            rotate(0, -m_timer);
            rotate(1, -m_timer);
            if (IsReady()) {
                m_state = 0;
            }
            break;
    }
}

// The original inlines Taper/HitHand into the later functions but also keeps out-of-line copies (fn_1_1034/fn_1_1090).
#pragma auto_inline on
float Taper(float x)
{
    return 0.2 + 0.8f * sin(M_PI * x);
}

bool HitHand(HuVecF *dir, float *depth, HuVecF *p, Mtx inv, float len, float width)
{
    HuVecF l;
    PSMTXMultVec(inv, p, &l);
    if (l.z > 0.0f || l.z < -len) {
        return 0;
    }
    if (l.y > 30.000002f) {
        return 0;
    }
    width = width * Taper(-l.z / len);
    float ax = l.x;
    if ((ax < 0.0f ? -ax : ax) > width) {
        return 0;
    }
    *depth = (l.x < 0.0f ? -width : width) - l.x;
    dir->x = inv[0][0];
    dir->y = inv[0][1];
    dir->z = inv[0][2];
    return 1;
}
#pragma auto_inline reset

bool SegCross(HuVecF *a, HuVecF *b, Mtx m, float len)
{
    HuVecF la;
    HuVecF lb;
    PSMTXMultVec(m, a, &la);
    PSMTXMultVec(m, b, &lb);
    if (la.z > 0.0f || la.z < -len) {
        return 0;
    }
    if (lb.z > 0.0f || lb.z < -len) {
        return 0;
    }
    return la.x * lb.x < 0.0f;
}

// NONMATCHING: branch direction of the (hand >= 0) test differs (original: bge to body + b to the return-0; mine: blt to
// return-0). Same logic.
u8 m521::CClock::isEnabled(int hand)
{
    if (hand < 2) {
        if (hand >= 0) {
            return (u8)(m_enable[hand] & 0xFF);
        } else {
        }
    }
    return 0;
}

int m521::CClock::rotate(int hand, float delta)
{
    // the original's parameter is called `id` (assert text "id >= 0 && id < 2")
    ((hand >= 0 && hand < 2) ? ((void)0) : (void)(__assert_fail("id >= 0 && id < 2", "clock.cpp", 0x115)));
    int result = -1;
    float before = m_angle[hand];
    if (m_enable[hand] == 0) {
        if (m_id == 2 || lbl_1_bss_A5C != 0) {
            float tgt = m_target[hand];
            float cur = Wrap(m_angle[hand] + delta, 360.0);
            float dst = Wrap(tgt, 360.0);
            float diff = cur - dst;
            float ad = diff < 0.0f ? -diff : diff;
            float ae = delta < 0.0f ? -delta : delta;
            bool res = ad < ae;
            m_angle[hand] = res ? dst : cur;
            m_enable[hand] = res;
        } else {
            m_angle[hand] = Wrap(m_angle[hand] + delta, 360.0);
        }
        if (m_enable[hand] != 0) {
            switch (m_id) {
                case 0:
                    stopSe(0);
                    HuAudFXPlay(0x738);
                    break;
                case 1:
                    stopSe(1);
                    HuAudFXPlay(0x739);
                    break;
            }
        } else {
            playSe(hand);
        }
        result = m_enable[hand] != 0 ? 1 : -1;
    } else if (m_lastTick[hand] != m_tick) {
        m_lastTick[hand] = m_tick;
        if (m_lag[hand] < 0) {
            m_lag[hand] = 0;
        }
        m_lag[hand] += 2;
        if (m_lag[hand] > 0x28) {
            m_lag[hand] = 0;
            m_enable[hand] = 0;
            m_angle[hand] += 2.0f * delta;
        }
    }
    m_moved[hand] += (m_angle[hand] - before);
    return result;
}

int m521::CClock::pushOut(HuVecF *p)
{
    Mtx inv1;
    Mtx inv0;
    HuVecF dir;
    HuVecF s;
    float push;
    CClockHand *h1 = m_hand[1];
    CClockHand *h0 = m_hand[0];
    float(*m1)[4] = h1->getMtx();
    PSMTXInverse(m1, inv1);
    float(*m0)[4] = h0->getMtx();
    PSMTXInverse(m0, inv0);
    for (int i = 0; i < 10; i++) {
        if (HitHand(&dir, &push, p, inv1, 330.0f, 70.0f)) {
            PSVECScale(&dir, &s, push);
            PSVECAdd(&s, p, p);
        }
        if (HitHand(&dir, &push, p, inv0, 250.0f, 80.0f)) {
            PSVECScale(&dir, &s, push);
            PSVECAdd(&s, p, p);
        }
    }
    return 0;
}

int m521::CClock::checkPush(HuVecF *p, HuVecF *dirOut, float *depthOut)
{
    Mtx inv1;
    Mtx inv0;
    CClockHand *h1 = m_hand[1];
    CClockHand *h0 = m_hand[0];
    float(*m1)[4] = h1->getMtx();
    PSMTXInverse(m1, inv1);
    float(*m0)[4] = h0->getMtx();
    PSMTXInverse(m0, inv0);
    if (HitHand(dirOut, depthOut, p, inv0, 250.0f, 80.0f)) {
        return 0;
    }
    if (HitHand(dirOut, depthOut, p, inv1, 330.0f, 70.0f)) {
        return 1;
    }
    return -1;
}

int m521::CClock::checkSegment(HuVecF *a, HuVecF *b)
{
    Mtx inv1;
    Mtx inv0;
    CClockHand *h1 = m_hand[1];
    CClockHand *h0 = m_hand[0];
    float(*m1)[4] = h1->getMtx();
    PSMTXInverse(m1, inv1);
    float(*m0)[4] = h0->getMtx();
    PSMTXInverse(m0, inv0);
    if (SegCross(a, b, inv0, 250.0f)) {
        return 0;
    }
    if (SegCross(a, b, inv1, 330.0f)) {
        return 1;
    }
    return -1;
}

int m521::CClock::whichFree(int hand)
{
    if (hand == 0) {
        if (m_enable[0] == 0) {
            return 0;
        }
        if (m_enable[1] == 0) {
            return 1;
        }
    } else {
        if (m_enable[1] == 0) {
            return 1;
        }
        if (m_enable[0] == 0) {
            return 0;
        }
    }
    return -1;
}

static inline float AbsF(float x)
{
    return x < 0.0f ? -x : x;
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

float AngleDiff(double a, double b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

HuVecF *Dir2D(HuVecF *v, double deg)
{
    v->x = cos((M_PI * deg) / 180.0);
    v->y = sin((M_PI * deg) / 180.0);
    v->z = 0.0f;
    return v;
}

bool m521::CClock::fixHand(int hand)
{
    return canSwap(hand, swapDir(hand));
}

bool m521::CClock::checkSpan(float angle)
{
    HuVecF a;
    HuVecF b;
    float a0 = m_angle[0];
    a.x = cos((M_PI * a0) / 180.0);
    a.y = sin((M_PI * a0) / 180.0);
    a.z = 0.0f;
    float a1 = m_angle[1];
    b.x = cos((M_PI * a1) / 180.0);
    b.y = sin((M_PI * a1) / 180.0);
    b.z = 0.0f;
    float d = PSVECDotProduct(&a, &b);
    return d > cos((M_PI * (angle * 0.5f)) / 180.0);
}

bool m521::CClock::canSwap(int hand, int dir)
{
    HuVecF v0;
    HuVecF v1;
    float o = m_angle[hand ^ 1];
    v1.x = cos((M_PI * o) / 180.0);
    v1.y = sin((M_PI * o) / 180.0);
    v1.z = 0.0f;
    float c = m_angle[hand];
    v0.x = cos((M_PI * c) / 180.0);
    v0.y = sin((M_PI * c) / 180.0);
    v0.z = 0.0f;
    float d0 = PSVECDotProduct(&v0, &v1);
    float o2 = m_angle[hand ^ 1];
    v1.x = cos((M_PI * o2) / 180.0);
    v1.y = sin((M_PI * o2) / 180.0);
    v1.z = 0.0f;
    float c2 = m_angle[hand] + (float)dir;
    v0.x = cos((M_PI * c2) / 180.0);
    v0.y = sin((M_PI * c2) / 180.0);
    v0.z = 0.0f;
    bool r = false;
    if (PSVECDotProduct(&v0, &v1) > d0 && d0 > cos(0.7853981633974483)) {
        r = true;
    }
    return r;
}

bool m521::CClock::checkOverlap(float angle)
{
    HuVecF v0;
    HuVecF v1;
    HuVecF v2;
    HuVecF v3;
    float c = cos((M_PI * angle) / 180.0);
    float t0 = m_target[0];
    v0.x = cos((M_PI * t0) / 180.0);
    v0.y = sin((M_PI * t0) / 180.0);
    v0.z = 0.0f;
    float t1 = m_target[1];
    v1.x = cos((M_PI * t1) / 180.0);
    v1.y = sin((M_PI * t1) / 180.0);
    v1.z = 0.0f;
    float u0 = m_target2[0];
    v2.x = cos((M_PI * u0) / 180.0);
    v2.y = sin((M_PI * u0) / 180.0);
    v2.z = 0.0f;
    float u1 = m_target2[1];
    v3.x = cos((M_PI * u1) / 180.0);
    v3.y = sin((M_PI * u1) / 180.0);
    v3.z = 0.0f;
    bool r = true;
    u8 f = 1;
    if (!(PSVECDotProduct(&v0, &v1) > c) && !(PSVECDotProduct(&v0, &v2) > c)) {
        f = 0;
    }
    if (f == 0 && !(PSVECDotProduct(&v1, &v3) > c)) {
        r = false;
    }
    return r;
}

bool m521::CClock::checkNear(float angle)
{
    HuVecF va;
    HuVecF vb;
    HuVecF v;
    float c = cos((M_PI * angle) / 180.0);
    float t0 = m_target[0];
    va.x = cos((M_PI * t0) / 180.0);
    va.y = sin((M_PI * t0) / 180.0);
    va.z = 0.0f;
    float t1 = m_target[1];
    vb.x = cos((M_PI * t1) / 180.0);
    vb.y = sin((M_PI * t1) / 180.0);
    vb.z = 0.0f;
    for (int i = 0; i < 2; i++) {
        float a = m_angle[i];
        v.x = cos((M_PI * a) / 180.0);
        v.y = sin((M_PI * a) / 180.0);
        v.z = 0.0f;
        if (PSVECDotProduct(&va, &v) > c) {
            return 1;
        }
        if (PSVECDotProduct(&vb, &v) > c) {
            return 1;
        }
    }
    return 0;
}

int m521::CClock::swapDir(int hand)
{
    float t = AngleDiff(m_target[hand], m_angle[hand]);
    float o = AngleDiff(m_angle[hand ^ 1], m_angle[hand]);
    if (t * o >= 0.0f) {
        float at = t < 0.0f ? -t : t;
        float ao = o < 0.0f ? -o : o;
        if (at > ao) {
            t *= -1.0f;
        }
    }
    float s;
    if (t == 0.0f) {
        s = 0.0f;
    } else {
        s = t < 0.0f ? -1.0f : 1.0f;
    }
    return (int)s;
}

float m521::CClock::arcDist(int hand)
{
    float t = AngleDiff(m_target[hand], m_angle[hand]);
    float o = AngleDiff(m_angle[hand ^ 1], m_angle[hand]);
    if (t * o < 0.0f || (t < 0.0f ? -t : t) < (o < 0.0f ? -o : o)) {
        return t < 0.0f ? -t : t;
    }
    return 360.0f - (t < 0.0f ? -t : t);
}

// NONMATCHING: the four inlined arcDist() bodies differ in branch layout / stack temporaries from the original
// (structdiff DIFF: branch targets only). Logic is identical: both sums of two arcDist values are compared with <=.
int m521::CClock::checkStuck()
{
    if (m_enable[1] != 0 && m_enable[0] != 0) {
        return -1;
    }
    if (m_enable[0] == 0 && m_enable[1] != 0) {
        return 0;
    }
    if (m_enable[1] == 0 && m_enable[0] != 0) {
        return 1;
    }
    float s0 = arcDist(0) + arcDist(1);
    float s1 = arcDist(1) + arcDist(0);
    int r;
    if (s0 <= s1) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

void m521::CClock::enable()
{
    m_enable[0] = 1;
    m_enable[1] = 1;
}

void m521::CClock::disable()
{
    m_enable[0] = 0;
    m_enable[1] = 0;
}

bool m521::CClock::checkHand(HuVecF *pos, int id)
{
    Mtx inv;
    HuVecF l;
    CLOCK_ASSERT(id >= 0 && id < 2, 0x217);
    CClockHand *h = m_hand[id];
    float(*m)[4] = h->getMtx();
    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, pos, &l);
    if (l.z > 0.0f) {
        return 0;
    }
    float lx = l.x;
    float alx = lx < 0.0f ? -lx : lx;
    if (alx > 220.00000000000003) {
        return 0;
    }
    if (l.x * (float)swapDir(id) < 0.0f) {
        return 0;
    }
    return 1;
}

void m521::CClock::playSe(int hand)
{
#ifdef TARGET_PC
    // ORIGINAL BUG: m_se[hand] / m_cnt[hand] are not range-checked; a hand outside 0..1 indexes out of bounds.
    if (hand < 0 || hand > 1) {
        return;
    }
#endif
    if (m_id < 2 && CGameObject::GetGlobalPhase() == CGameObject::PHASE_GAME) {
        if (m_se[hand] != -1) {
            m_cnt[hand].m_val = 5;
            return;
        }
        m_se[hand] = HuAudFXPlay(s_seIds[m_id][hand]);
        m_cnt[hand].m_val = 5;
    }
}

void m521::CClock::stopSe(int hand)
{
#ifdef TARGET_PC
    // ORIGINAL BUG: m_se[hand] is not range-checked; a hand outside 0..1 indexes out of bounds.
    if (hand < 0 || hand > 1) {
        return;
    }
#endif
    if (m_id < 2 && m_se[hand] != -1) {
        HuAudFXStop(m_se[hand]);
        m_se[hand] = -1;
    }
}

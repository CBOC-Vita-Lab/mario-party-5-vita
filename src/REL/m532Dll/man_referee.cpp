// structdiff triage (m532r, 2026-12-19): fn_1_B3C4, fn_1_B450, fn_1_B988, fn_1_BC50 DIFF = only DATA/CONST noise (ptmf data
// offsets, vtable / singleton labels). fn_1_AFC0 (ctor) differs only in s16 extsh/mr inline layers. fn_1_C6E4
// (vector<short>::insert) re-read line by line against the asm (length check, memmove path with alias fix-up, realloc with
// doubling + memcpy of both halves): same algorithm; the original's lhz vs our lha is only the element copy (sth either way).
// NONMATCHING: 28/32 functions pair. Unpaired (same logic, size differs): ctor fn_1_AFC0 (0x260 vs 0x27c: original
// passes s16 locals with extsh at call sites), addMotion fn_1_C2B8 (one extra mr), setMotion fn_1_C358 (extsh),
// std::vector<short>::insert fn_1_C6E4 (0x268 vs 0x3b0, MSL inline-layer temps).
// The state machine logic follows the asm.
#include <math.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "REL/m532Dll.h"

// TODO(shared header): memmove is not declared in string.h
#ifndef TARGET_PC
extern "C" void *memmove(void *dst, const void *src, unsigned long n);
#endif

#define NUMBER_OF_MOTION 8
static CTickTimer lbl_1_bss_A50(300);
static CTickTimer lbl_1_bss_A54(60);

// bss_A24: CSingleton<CRefereeMan>::ms_pointer
MG_SPEC m532::CRefereeMan *CSingleton<m532::CRefereeMan>::ms_pointer MG_SPEC_INIT;

static const HuVecF refereeStartPos = { 0.0f, 98.0f, 370.0f };
static const HuVecF refereeJumpGoal = { 0.0f, 4.0f, 500.0f };
static const HuVecF refereeZero = { 0.0f, 0.0f, 0.0f };

m532::CRefereeMan::CRefereeMan()
    : CModel(0x5A000A), m_proc(&proc_idle), m_itemR(0x5A0013), m_itemL(0x5A0014), m_targetBall(0),
      m_pos(refereeStartPos), m_timer(6), m_motion_id(), m_motion(-1), m_prevTime(0.0f)
{
    setLayer(3);
    setShadow();
    Hu3DModelHookSet(*(CModel *)this, "itemhook_R", m_itemR);
    Hu3DModelHookSet(*(CModel *)this, "itemhook_L", m_itemL);
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    loadMotions();
    setMotion(0, 1);
}

m532::CRefereeMan::~CRefereeMan()
{
}

bool m532::CRefereeMan::isIdleWait()
{
    bool ret = false;
    if (m_motion == 3 && getMotionTime() == 0.0f) {
        ret = true;
    }
    return ret;
}

void m532::CRefereeMan::startThrow()
{
    setMotion(7, 0);
    setProc(&proc_throwWait);
}

bool m532::CRefereeMan::canAct()
{
    bool ret = true;
    if (isMotionEnd() == 0 && m_motion != 0) {
        ret = false;
    }
    return ret;
}

void m532::CRefereeMan::cheer(int kind)
{
    switch (kind) {
        case 0:
            setMotion(4, 0);
            HuAudFXPlay(0x7B3);
            break;
        case 1:
            setMotion(5, 0);
            HuAudFXPlay(0x7B3);
            break;
        case 2:
        case 3:
            setMotion(6, 0);
            HuAudFXPlay(0x7B4);
            break;
    }
    setProc(&proc_idle);
}

float m532::CRefereeMan::getThrowTime() const
{
    return Hu3DMotionMotionMaxTimeGet(m_motion_id.at(7)) / 60.0f;
}

void m532::CRefereeMan::set_phase(int phase)
{
    switch (phase) {
        case 0:
            startPhase0();
            break;
        case 1:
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

void m532::CRefereeMan::on_update()
{
    (this->*m_proc)();
    CModel::setPos(m_pos);
    updateSe();
}

void m532::CRefereeMan::resetIdle()
{
    setMotion(0, 1);
    setProc(&proc_idle);
}

void m532::CRefereeMan::proc_idle()
{
}

void m532::CRefereeMan::startPhase0()
{
    HuVecF target = refereeZero;
    target.x = refereeStartPos.x;
    target.y = 150.0 + refereeStartPos.y;
    target.z = refereeStartPos.z;
    m_targetBall = CSingleton<CMapMan>::GetSingletonPtr()->shootNearest(&target);
    setProc(&proc_waitBall);
}

void m532::CRefereeMan::proc_waitBall()
{
    CBallShot *ball = (CBallShot *)CActor::GetPtr(m_targetBall);
    if (ball == 0 || ball->isDone() != 0) {
        setMotion(2, 0);
        HuAudFXPlay(0x7AF);
        CPlayer::IdleAll();
        setProc(&proc_afterCatch);
    }
}

void m532::CRefereeMan::proc_afterCatch()
{
    if (isMotionEnd() != 0) {
        setMotion(0, 1);
        setProc(&proc_timer);
    }
}

void m532::CRefereeMan::proc_timer()
{
    u8 fire = 0;
    if (m_timer > 0) {
        if (--m_timer == 0) {
            fire = 1;
        }
    }
    if (fire != 0) {
        jumpTo((HuVecF *)&refereeJumpGoal);
    }
}

void m532::CRefereeMan::jumpTo(HuVecF *goal)
{
    float d;
    float dist;
    double dz;
    double dx;
    float dy;
    float distSq;
    float vy;

    m_goal.x = goal->x;
    m_goal.y = goal->y;
    m_goal.z = goal->z;
    dz = goal->z - m_pos.z;
    dx = goal->x - m_pos.x;
    m_vel.x = (float)dx;
    m_vel.y = 0.0f;
    m_vel.z = (float)dz;
    d = VECMag(&m_vel);
    dist = d;
    dy = goal->y - m_pos.y;
    distSq = dist * dist;
    vy = (float)sqrt((0.27240694f * distSq) / (2.0f * (dist - dy)));
    VECScale(&m_vel, &m_vel, vy / dist);
    m_vel.y = vy;
    setMotion(3, 0);
    setProc(&proc_jump);
}

void m532::CRefereeMan::proc_jump()
{
    VECAdd(&m_vel, &m_pos, &m_pos);
    m_vel.y = m_vel.y - 0.27240694f;
    if (m_pos.y <= m_goal.y) {
        m_pos.x = m_goal.x;
        m_pos.y = m_goal.y;
        m_pos.z = m_goal.z;
        if (isMotionEnd() != 0) {
            m_phaseBit &= ~1;
            setMotion(0, 1);
            setProc(&proc_idle);
        }
    }
}

void m532::CRefereeMan::proc_throwWait()
{
    if (isMotionEnd() != 0) {
        setMotion(0, 1);
        setProc(&proc_idle);
    }
}

void m532::CRefereeMan::loadMotions()
{
    m_motion_id.clear();
    addMotion(0x5A000B);
    addMotion(0x5A000C);
    addMotion(0x5A000D);
    addMotion(0x5A000E);
    addMotion(0x5A000F);
    addMotion(0x5A0010);
    addMotion(0x5A0011);
    addMotion(0x5A0012);
    ASSERT_LINE(m_motion_id.size() == NUMBER_OF_MOTION, 233);
}

void m532::CRefereeMan::addMotion(int fileId)
{
    void *data = HuDataSelHeapReadNum(fileId, 0x10000000, HEAP_MODEL);
    s16 mot = Hu3DJointMotion(*(CModel *)this, data);
    m_motion_id.push_back(mot);
}

void m532::CRefereeMan::setMotion(int idx, u8 loop)
{
    HU3DMODELID mdl = *(CModel *)this;
    HU3DMOTID mot = m_motion_id.at(idx);
    if (m_motion != idx || isMotionEnd() != 0) {
        setAttr(0x40000002);
        u32 attr;
        if (loop != 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        Hu3DMotionShiftSet(mdl, mot, 0.0f, 12.0f, attr);
        m_motion = idx;
        if (idx == 6) {
            Hu3DMotionShiftStartEndSet(mdl, 0.0f, 14.0f);
        }
    }
}

u8 m532::CRefereeMan::isMotionEnd()
{
    return Hu3DMotionEndCheck(*(CModel *)this) != 0;
}

float m532::CRefereeMan::getMotionTime()
{
    HU3DMODELID mdl = *(CModel *)this;
    if (Hu3DMotionShiftIDGet(mdl) >= 0) {
        return Hu3DMotionShiftTimeGet(mdl) - 1.0f;
    }
    return Hu3DMotionTimeGet(mdl);
}

void m532::CRefereeMan::updateSe()
{
    float time = getMotionTime();
    if (m_motion == 7 && m_prevTime < 30.0f) {
        if (time >= 30.0f) {
            HuAudFXPlay(0x7B2);
        }
    }
    m_prevTime = time;
}

short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    short **pd = &m_data;
    return (*pd)[idx];
}

void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val)
{
    if (n == 0) {
        return;
    }
    unsigned long max = 0x7FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        short *end = m_data + m_size;
        long after = end - pos;
        const short *x = &val;
        if (pos + n <= x && x < end) {
            x += n;
        }
        if (after != 0) {
            memmove(end + n - after, pos, after * sizeof(short));
        }
        short *d = pos;
        for (unsigned long i = n; i != 0; i--) {
            *d = *x;
            d++;
        }
        m_size += n;
    } else {
        long idx = pos - m_data;
        short *old = m_data;
        unsigned long newSize = m_size + n;
        unsigned long newCap = m_cap ? m_cap : 1;
        while (newSize > newCap) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        short *nd = (short *)::operator new(newCap * sizeof(short));
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = nd;
        short *d = m_data + idx;
        for (unsigned long i = n; i != 0; i--) {
            *d = val;
            d++;
        }
        if (old) {
            memcpy(m_data, old, idx * sizeof(short));
            memcpy(m_data + idx + n, old + idx, (m_size - idx) * sizeof(short));
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}

const short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx) const
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    short *const *pd = &m_data;
    return (*pd)[idx];
}

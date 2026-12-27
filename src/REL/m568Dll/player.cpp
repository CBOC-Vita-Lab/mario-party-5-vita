#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include <stdio.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/object.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll/player.h"

// structdiff review 2026-12-19 (m568r): fn_1_1019C/104FC differ only in float-constant load order and the cross-unit symbol
// bss A0C (CASet<CPlayerList>::sm_ptr); fn_1_10CBC/11380 are STRUCT OK. fn_1_11A4C (vector::insert) and fn_1_11E04 (vector::reserve)
// were re-read line by line against the asm: same algorithm (length checks, in-place shift with aliasing fix-up, doubling reallocation,
// copy loops, delete of the old block); the original just keeps every inlined MSL accessor in a stack temporary.
// 11A4C is reported "missing" by check.py only because its size (0x2D4 vs 0x3B8) breaks the size pairing.

using namespace m568;

// TODO(shared header): libc / operator new decls missing
extern "C" void abort(void);

static CTickTimer lbl_1_bss_A80(120);
static CTickTimer lbl_1_bss_A84(210);
static CTickTimer lbl_1_bss_A88(210);

static const float lbl_1_rodata_414[4] = { -300.0f, 0.0f, 300.0f, 600.0f }; // start x positions of the team players

// pair functor: counts the overlapping spheres (operator() is fn_1_FD38)
struct CCountOverlap {
    int m_count;
    int get() const { return m_count; }
};
void countOverlap(CCountOverlap *count, CSphere *a, CSphere *b);

// walks all pairs of players (fn_1_1198C).
// ORIGINAL QUIRK: the original takes the counter BY VALUE, but MWCC hands the callee the caller's own object (no copy), so
// the count reaches the caller. Written here as an explicit pointer, which generates the same code and is portable.
static void countOverlaps(CLinkList<CPlayer> *list, CCountOverlap *func);

// small accessors the original inlines (parameter copies show in the register allocation)
static inline u8 isDead(CTube *tube)
{
    return tube->m_dead;
}

static inline HuVecF *getPos(CTube *tube)
{
    return &tube->m_pos;
}

static inline void setSkill(CInput *input, float skill)
{
    input->m_skill = skill;
}

static inline float degToRad(float deg)
{
    return 0.017453292f * deg;
}

static bool isSoloPlayer(int no)
{
    return GwPlayerConf[no].grp == 0;
}

// fn_1_FD38
void countOverlap(CCountOverlap *count, CSphere *a, CSphere *b)
{
    if (a->checkOverlap(b)) {
        count->m_count += 1;
    }
}

void CPlayer::resetPos()
{
    initPos(-4000.0f, 16000.0f);
    m_tube->setPos(&m_sphere.m_pos);
}

void CPlayer::startSolo()
{
    initPos(-500.0f, 0.0f);
    setMotion(5, false);
    setProc(&procFollow);
    m_onTube = m_solo;
    finish();
}

void CPlayer::startTeam()
{
    initPos(0.0f, -500.0f);
    setMotion(5, false);
    setProc(&procFollow);
    m_onTube = !m_solo;
    finish();
}

void CPlayer::setRunMotionA()
{
    int motion;
    if (m_onTube) {
        motion = 6;
    } else {
        motion = 7;
    }
    setMotion(motion, true);
}

void CPlayer::setRunMotionB()
{
    int motion;
    if (m_onTube) {
        motion = 6;
    } else {
        motion = 7;
    }
    setMotion(motion, true);
}

void CPlayer::finish()
{
    if (m_onTube) {
        CMinigameCore::AddWinner(m_no);
    }
    m_input.reset(0);
    if (!m_onTube) {
        m_tube.reset(0);
    } else {
        m_tube->stopProc();
        HuVecF pos = m_sphere.m_pos;
        pos.z -= 250.0f;
        m_tube->setPos(&pos);
    }
}

void CPlayer::procFollow()
{
    Mtx mtx;
    PSMTXIdentity(mtx);
    float x, y, z;
    z = m_sphere.m_pos.z;
    y = m_sphere.m_pos.y;
    x = m_sphere.m_pos.x;
    Mtx &dst = m_model->getMatrix();
    PSMTXTransApply(mtx, dst, x, y, z);
}

void CPlayer::initPos(float teamZ, float soloZ)
{
    m_sphere.m_pos.y = 0.0f;
    m_sphere.m_pos.z = m_solo ? soloZ : teamZ;
    if (m_solo) {
        m_sphere.m_pos.x = (CGameObject::GetGlobalPhase() == 3) ? -150.0f : 0.0f;
        return;
    }
    for (int i = 0; i < 4; i++) {
        m_sphere.m_pos.x = lbl_1_rodata_414[i];
        bool ground = snapToGround(&m_sphere.m_pos);
        CCountOverlap count;
        count.m_count = 0;
        countOverlaps(CASet<CPlayerList>::GetPtr(), &count);
        if (count.get() == 0) {
            return;
        }
    }
    ASSERT_FILE(!"DIE!", "player.cpp", 0x8C);
}

static CTube *createTube(int no)
{
    return new CTube(isSoloPlayer(no) ? 0 : 1, GwPlayerConf[no].charNo);
}

static CInput *createCtrl(int no)
{
    if (GwPlayerConf[no].grp == 0) {
        if (GwPlayerConf[no].type != 0) {
            return new CInputChaser();
        }
        return new CInputPad(no);
    }
    if (GwPlayerConf[no].type != 0) {
        return new CInputRunner();
    }
    return new CInputPad(no);
}

#define NUMBEROF_MOTION 8

CPlayer::CPlayer(int no)
    : m_input(createCtrl(no))
    , m_zero3C(0)
    , m_model(new CModel(GwPlayerConf[no].charNo, 2))
    , m_tube(createTube(no))
{
    m_solo = isSoloPlayer(no);
    CASet<CPlayerList>::GetPtr()->InsertBack(this);
    m_sphere.m_radius = 150.0f;
    setSkill(m_input.get(), (GwPlayerConf[no].dif + 1) * 0.25f);
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_motion = -1;
    m_mot_id.clear();
    m_mot_id.reserve(8);
    loadMotion(0x8C0053);
    loadMotion(0x8C0054);
    loadMotion(0x8C0055);
    loadMotion(0x8C0056);
    loadMotion(0x8C003F);
    loadMotion(0x8C0000);
    loadMotion(0x8C0006);
    loadMotion(0x8C0007);
    ASSERT_FILE(m_mot_id.size() == NUMBEROF_MOTION, "player.cpp", 0xC1);
    CharMotionDataClose(m_charNo);
    HU3DMODELID id = m_model->getMdlId();
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, 1);
    resetPos();
    setProc(&procIdle);
    m_spin = 0.0f;
}

void CPlayer::loadMotion(u32 fileId)
{
    s16 mot = CharMotionCreate(m_charNo, fileId);
    int val = mot;
    unsigned long **pd = &m_mot_id.m_data;
    unsigned long *end = *pd + m_mot_id.m_size;
    m_mot_id.insert(end, 1, (unsigned long &)val);
}

void CPlayer::update()
{
    if (m_proc) {
        (this->*m_proc)();
    }
    int no = m_no;
    if (GwPlayerConf[no].type == 0) {
        CTube *tube = m_tube.get();
        if (tube != 0 && tube->takeEvent()) {
            omVibrate(no, 30, 6, 6);
        }
    }
}

void CPlayer::setMotion(int motion, bool loop)
{
    HU3DMODELID id = m_model->getMdlId();
    s16 mot = m_mot_id.at(motion);
    if (m_motion != motion) {
        if (m_motion == 3) {
            Hu3DModelAttrSet(id, 0x40000002);
        }
        if (motion != 3) {
            CharMotionShiftSet(m_charNo, mot, 0.0f, (motion == 5) ? 0.0 : 18.0, (loop == 0) ? 0x40000001 : 0);
        } else {
            CharMotionShiftSet(m_charNo, mot, 9.0f, 18.0f, 0x40000002);
        }
        m_motion = motion;
    }
}

void CPlayer::procIdle()
{
    if (m_solo) {
        setMotion(0, false);
    } else {
        setMotion(3, false);
    }
    setProc(&procRun);
}

void CPlayer::procRun()
{
    updateInput();
    updateTube();
}

void CPlayer::updateInput()
{
    if (CGameObject::GetGlobalPhase() != 2) {
        slideMotion(0.0f);
        return;
    }
    if (m_input.get() == 0 || m_tube.get() == 0) {
        return;
    }
    CInput *ctrl = m_input.get();
    ctrl->poll(m_tube.get());
    if (ctrl->m_state.m_btnB) {
        m_tube->applyWind();
        motionStumble();
        return;
    }
    HuVecF force = { 0.0f, 0.0f, 0.0f };
    force.x = ctrl->m_state.m_stick;
    if (ctrl->m_state.m_btnA) {
        force.z = -1.0f;
        motionBrake();
    } else {
        slideMotion(ctrl->m_state.m_stick);
    }
    m_tube->addForce(&force);
}

void CPlayer::updateTube()
{
    Mtx mtx;
    Mtx rot;
    Qtrn quat;
    PSMTXRotRad(mtx, 'Y', 3.1415927f);
    if (isDead(m_tube.get())) {
        m_spin += 6.0;
        if (m_spin > 360.0f) {
            m_spin = m_spin - 360.0f;
        }
        PSMTXTransApply(mtx, mtx, 0.0f, -50.0f, 0.0f);
        float ang = m_spin;
        PSMTXRotRad(rot, 'X', 0.017453292f * ang);
        PSMTXConcat(rot, mtx, mtx);
        PSMTXTransApply(mtx, mtx, 0.0f, 50.0f, 0.0f);
    }
    m_tube->getQuat(&quat);
    PSMTXQuat(rot, &quat);
    PSMTXConcat(rot, mtx, mtx);
    HuVecF *p = getPos(m_tube.get());
    float x, y, z;
    z = p->z;
    y = p->y;
    x = p->x;
    Mtx &dst = m_model.get()->getMatrix();
    PSMTXTransApply(mtx, dst, x, y, z);
    if (isDead(m_tube.get())) {
        setMotion(4, false);
        return;
    }
}

void CPlayer::slideMotion(float t)
{
    if (!m_solo) {
        setMotion(3, false);
        if (m_motion == 3) {
            m_model->setAttr(0x40000002);
            t = 9.0f + (-9.0f * t);
            HU3DMODELID id = m_model->getMdlId();
            Hu3DMotionTimeSet(id, t);
            Hu3DModelAttrSet(id, 0x40000002);
        }
    }
}

void CPlayer::motionStumble()
{
    if (!m_solo) {
        setMotion(1, true);
    }
}

void CPlayer::motionBrake()
{
    if (!m_solo) {
        setMotion(2, true);
    }
}

template <> unsigned long &std::__vector_pod<unsigned long, std::allocator<unsigned long> >::at(unsigned long idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    unsigned long **pd = &m_data;
    return (*pd)[idx];
}

static void countOverlaps(CLinkList<CPlayer> *list, CCountOverlap *func)
{
    CPlayer *a = list->Begin();
    CPlayer *end = list->End();
    CPlayer *last = (CPlayer *)((CLinkNodeBase *)end)->getPrevNode();
    for (; a != last; a = a->next()) {
        CPlayer *b = a->next();
        for (; b != end; b = b->next()) {
            countOverlap(func, a->getSphere(), b->getSphere());
        }
    }
}

// NONMATCHING: the original is a deeply inlined MSL template; same algorithm (see m501Dll/player.cpp)
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::insert(unsigned long *pos, unsigned long n, const unsigned long &val)
{
    std::__vector_insert<unsigned long>(m_cap, m_size, m_data, pos, n, val);
}

// NONMATCHING: same algorithm as the original (fn_1_11E04, 0x134 bytes); the original goes through many inlined accessor temporaries.
template <> void std::__vector_pod<unsigned long, std::allocator<unsigned long> >::reserve(unsigned long n)
{
    if (n > m_cap) {
        if (n > 0x3FFFFFFF) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        unsigned long *old = m_data;
        unsigned long *newData = (unsigned long *)::operator new(n * sizeof(unsigned long));
        if (!newData) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = newData;
        if (old) {
            unsigned long *dst = m_data;
            unsigned long *src = old;
            for (; src < &old[m_size]; src++, dst++) {
                *dst = *src;
            }
            ::operator delete(old);
        }
        m_cap = n;
    }
}

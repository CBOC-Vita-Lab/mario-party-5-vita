// structdiff triage (m532r, 2026-12-19): DIFF verdicts of fn_1_F03C, F38C, F5C4, F6E0, FE8C, 106A0, 108A8, 10A88, 10C5C,
// 111A4, 11430, 1162C, 11FAC = only DATA/CONST noise (rodata Vec constants share one label in the original but have equal
// values, ptmf data offsets, singleton labels) plus fn_1_12CF8 naming (our vector<Vec>::insert is the generic MSL
// algorithm). fn_1_F38C (JudgeFirst): re-read against the asm, same decision tree and results (return 0/1/3, x = +-90 or 0);
// only the order of the four result blocks differs. fn_1_1260C (AllRumbleOK) and fn_1_13390 (CAngle::diff, inlined wrap) were
// re-read as well: same logic, extra inline layers. fn_1_1259C was a real bug (HuPadRumbleGet was C++-mangled); fixed.
// NONMATCHING: 68/77 functions pair. Unpaired (logic equal to the asm, size differs): ctor fn_1_FE8C, proc_catch
// fn_1_10A88 and proc_throw fn_1_10C5C (singleton-call arg has one extra mr), moveTo fn_1_11FAC / createMotion
// fn_1_12254 (extra mr), AllRumbleOK fn_1_1260C, std::vector<Vec>::insert fn_1_12CF8, vector clear fn_1_13334
// (original has an element-dtor loop), CAngle::diff fn_1_13390 (0x218 vs 0x22c).
// Proc names are guesses from the behaviour: ready, reach, catch, return, throw, aim, pass, watch, intro, walk...
#define private public // CTickTimer::m_tick is read directly by the original code
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/charman.h"
// TODO(shared header): include/game/hsfex.h lacks extern "C" guards
extern "C" {
#include "game/hsfex.h"
}
#include "game/object.h"
// TODO(shared header): include/game/pad.h lacks extern "C" guards (HuPadRumbleGet was emitted as HuPadRumbleGet__Fv)
extern "C" {
#include "game/pad.h"
}
#include "game/gamework.h"
#include "REL/m532Dll.h"
#include "REL/m517Dll/random.h"

extern "C" double atan2(double, double);
extern "C" double fmod(double, double);
extern inline double fabs(double x)
{
    return __fabs(x);
}

#ifdef TARGET_PC
// GCC needs the explicit specialization declared before its first use (defined near the end of this file)
template <> void std::__vector_imp<Vec, std::allocator<Vec>, 0>::insert(Vec *pos, unsigned long n, const Vec &val);
#endif

// Fixed positions (rodata 0x3B0..0x438). The x coordinate is mirrored for side 0.
static const HuVecF lbl_1_rodata_3B0 = { 90.0f, 116.0f, 300.0f };
static const HuVecF lbl_1_rodata_3BC = { 320.0f, 0.0f, 455.0f };
static const HuVecF lbl_1_rodata_3C8[3] = {
    { 265.0f, 98.0f, 207.0f },
    { 205.0f, 98.0f, 155.0f },
    { 145.0f, 98.0f, 102.0f },
};
static const HuVecF lbl_1_rodata_3EC[3] = {
    { 336.0f, 280.0f, 126.0f },
    { 275.0f, 280.0f, 75.0f },
    { 213.0f, 280.0f, 23.0f },
};
static const HuVecF lbl_1_rodata_410 = { 0.0f, 156.0f, 335.0f };
static const HuVecF lbl_1_rodata_41C = { 245.0f, 98.0f, 305.0f };
static const HuVecF lbl_1_rodata_428 = { 210.0f, 98.0f, 314.0f };
static const HuVecF lbl_1_rodata_434 = { 315.0f, 3.5f, 427.0f };
static const HuVecF lbl_1_rodata_508 = { 0.0f, 0.0f, 0.0f };
struct HeightTbl {
    float v[13];
};
static const HeightTbl lbl_1_rodata_4D4 = { {
    170.0f, 170.0f, 210.0f, 190.0f, 170.0f, 210.0f, 240.0f, 170.0f, 170.0f, 170.0f, 170.0f, 170.0f, 170.0f
} };
struct RangeTbl {
    int v[4][2];
};
static const RangeTbl lbl_1_rodata_474 = { { { -4, 0 }, { -2, 0 }, { -1, 0 }, { 0, 0 } } };
static const int lbl_1_rodata_564[4] = { 0x80000000, 0x40000000, 0x20000000, 0x10000000 };

static CTickTimer lbl_1_bss_A80(300);
static CTickTimer lbl_1_bss_A84(60);
static CTickTimer lbl_1_bss_A88(120);
static CTickTimer lbl_1_bss_A8C(210);
static CTickTimer lbl_1_bss_A90(210);

static CLinkList<m532::CPlayer> lbl_1_bss_AA0;
static CLinkList<m532::CPlayer> lbl_1_bss_AB4;
#define listA lbl_1_bss_AA0
#define listB lbl_1_bss_AB4

static Vec *pathErase(std::vector<Vec> *self, Vec *pos);

static inline Vec *pathBegin(std::vector<Vec> &v)
{
    Vec **pd = &v.m_data;
    return *pd;
}

static inline Vec *pathEnd(std::vector<Vec> &v)
{
    Vec **pd = &v.m_data;
    return *pd + v.m_size;
}


static inline int countTeam(CLinkList<m532::CPlayer> *list)
{
    int n = 0;
    for (m532::CPlayer *it = list->Begin(); it != list->End(); it = it->next()) {
        n++;
    }
    return n;
}

#define NUMBEROF_MOTION 9
static const double kRadToDeg = 180.0 / 3.141592653589793;

// 3D position -> stereo pan of a sound effect
s16 m532::GetVoicePan(HuVecF *pos)
{
    HuVecF pos2d;
    int ret;
    int pan;

    Hu3D3Dto2D(pos, 1, &pos2d);
    pos2d.x *= 0.11111111f;
    pan = 32.0f + pos2d.x;
    if (pan < 0) {
        ret = 0;
    } else if (pan > 127) {
        ret = 127;
    } else {
        ret = pan;
    }
    return ret;
}

void m532::PlaySe3D(int seId, HuVecF *pos)
{
    HuVecF pos2d;
    int ret;
    int pan;
    s16 pan2;

    Hu3D3Dto2D(pos, 1, &pos2d);
    pos2d.x *= 0.11111111f;
    pan = 32.0f + pos2d.x;
    if (pan < 0) {
        ret = 0;
    } else if (pan > 127) {
        ret = 127;
    } else {
        ret = pan;
    }
    pan2 = ret;
    HuAudFXPlayPan(seId, pan2);
}

void m532::CPlayer::CreateAll()
{
    for (int i = 0; i < 4; i++) {
        new CPlayer(i);
    }
    InitTeam(&listA, 0);
    InitTeam(&listB, 1);
    listA.Begin()->setMotion(2, true);
    listB.Begin()->setMotion(2, true);
    CharEffectLayerSet(3);
}

void m532::CPlayer::InitTeam(CLinkList<CPlayer> *list, int side)
{
    CPlayer *first;
    CPlayer *second;
    int sign;

    if (CRandom::irandom() & 1) {
        CPlayer *head = list->Begin();
        head->removeLink();
        list->InsertBack(head);
    }
    first = list->Begin();
    second = first->next();
    int s;
    if (side == 0) {
        s = -1;
    } else {
        s = 1;
    }
    sign = s;
    first->m_pos = lbl_1_rodata_3B0;
    first->m_pos.x = first->m_pos.x * (float)sign;
    first->m_angle.set(first->m_targetAngle = (float)(sign * -45));
    second->m_pos = lbl_1_rodata_3BC;
    second->m_pos.x = second->m_pos.x * (float)sign;
    second->m_angle.set(second->m_targetAngle = (float)(sign * -135));
}

void m532::CPlayer::UpdateAll()
{
    execList(&listA, UpdatePlayer);
    execList(&listB, UpdatePlayer);
}

void m532::CPlayer::UpdatePlayer(CPlayer *player)
{
    (player->*player->m_proc)();
    player->updateModel();
}

void m532::CPlayer::IdleAll()
{
    listA.Begin()->setMotion(0, true);
    listB.Begin()->setMotion(0, true);
}

void m532::CPlayer::StartAll(int limit)
{
    CPlayer *players[2] = { 0, 0 };
    players[0] = listA.Begin();
    players[1] = listB.Begin();
    for (CPlayer **it = players; it != players + 2; it++) {
        (*it)->startTurn(limit);
    }
}

// Decides which side wins the round from the remaining time of the first throwers.
// Returns 0/1 = winner side, 3 = both ran out of time in time. *outX gets the x shift of the ball.
int m532::CPlayer::JudgeFirst(float *outX)
{
    CPlayer *a = listA.Begin();
    CPlayer *b = listB.Begin();
    int ra = a->getRemain();
    int rb = b->getRemain();

    if (ra >= 0 || rb < 0) {
        if (rb >= 0 || ra < 0) {
            if (ra < 0 && rb < 0) {
                if (ra <= rb) {
                    if (rb <= ra && (CRandom::irandom() & 1)) {
                        goto side0;
                    }
                    goto side1;
                }
                goto side0;
            }
            if (ra >= lbl_1_bss_A84.m_tick && rb >= lbl_1_bss_A84.m_tick) {
                *outX = 0.0f;
                return 3;
            }
            if (ra < rb || (rb >= ra && (CRandom::irandom() & 1))) {
                *outX = -lbl_1_rodata_3B0.x;
                return 0;
            }
            *outX = lbl_1_rodata_3B0.x;
            return 1;
        }
    side0:
        *outX = lbl_1_rodata_3B0.x;
        return 0;
    }
side1:
    *outX = -lbl_1_rodata_3B0.x;
    return 1;
}

bool m532::CPlayer::IsRoundOver()
{
    CPlayer *a = listA.Begin();
    CPlayer *b = listB.Begin();

    if (a->m_proc == &proc_catch || b->m_proc == &proc_catch) {
        return true;
    }
    if (a->m_ball == 0 && b->m_ball == 0) {
        return true;
    }
    return false;
}

void m532::CPlayer::GoHome()
{
    CPlayer *a = listA.Begin();
    CPlayer *b = listB.Begin();

    if (a->moveTo(&lbl_1_rodata_3B0)) {
        a->setMotion(1, true);
    }
    a->setProc(&proc_arrive);
    if (b->moveTo(&lbl_1_rodata_3B0)) {
        b->setMotion(1, true);
    }
    b->setProc(&proc_arrive);
}

void m532::CPlayer::Decide(int winner)
{
    CPlayer *a = listA.Begin();
    CPlayer *b = listB.Begin();
    bool aLost = a->getRemain() < 0;
    bool bLost = b->getRemain() < 0;
    HuVecF pos;

    switch (winner) {
        case 0: {
            CHandle ball;
            if (bLost) {
                b->startAim(CMapMan::GetSingletonPtr()->shootNearest(b->getCenterPos(&pos)));
                return;
            }
            ball = CMapMan::GetSingletonPtr()->shootNearest(a->getCatchPos(&pos));
            a->startCatch(ball);
            b->startWatch(ball);
            return;
        }

        case 1: {
            CHandle ball;
            if (aLost) {
                a->startAim(CMapMan::GetSingletonPtr()->shootNearest(a->getCenterPos(&pos)));
                return;
            }
            ball = CMapMan::GetSingletonPtr()->shootNearest(b->getCatchPos(&pos));
            b->startCatch(ball);
            a->startWatch(ball);
            return;
        }

        default: {
            CHandle ball;
            ball = CMapMan::GetSingletonPtr()->shootNearest((HuVecF *)&lbl_1_rodata_410);
            a->startWatch(ball);
            b->startWatch(ball);
            return;
        }
    }
}

void m532::CPlayer::ShowResult()
{
    SwapTeam(&listA, 0);
    SwapTeam(&listB, 1);
}

void m532::CPlayer::SwapTeam(CLinkList<CPlayer> *list, int side)
{
    CPlayer *first = list->Begin();
    CPlayer *second = first->next();

    first->startIntro();
    second->startWin();
    second->rumble(0);
    first->removeLink();
    list->InsertBack(first);
}

bool m532::CPlayer::IsAllIdle()
{
    bool ret;
    CPlayer *a = listA.Begin();
    CPlayer *b = listB.Begin();

    ret = false;
    if (a->m_proc == &proc_idle && b->m_proc == &proc_idle) {
        ret = true;
    }
    return ret;
}

void m532::CPlayer::SetResult(int winner)
{
    switch (winner) {
        case 0:
            SetResultTeam(&listA, 7);
            SetResultTeam(&listB, 8);
            break;

        case 1:
            SetResultTeam(&listA, 8);
            SetResultTeam(&listB, 7);
            break;

        case 2:
        case 3: {
            CPlayer *a1;
            CPlayer *b1;
            CPlayer *a2;
            CPlayer *b2;
            SetResultTeam(&listA, 8);
            SetResultTeam(&listB, 8);
            a1 = listA.Begin();
            a2 = a1->next();
            b1 = listB.Begin();
            b2 = b1->next();
            CharLoseVoicePlay(a1->m_charNo, a2->m_charNo, b1->m_charNo, b2->m_charNo);
            break;
        }
    }
}

#pragma dont_inline on
void m532::CPlayer::SetResultTeam(CLinkList<CPlayer> *list, int motion)
{
    HuVecF camPos;
    HuVecF camTarget;
    CPlayer *p = list->Begin();
    CPlayer *end = list->End();

    Hu3DCameraPosGet(1, &camPos, &camTarget, &camTarget);
    for (; p != end; p = p->next()) {
        float dx;
        float dz;
        float ang;
        float a2;
        dz = camPos.z - p->m_pos.z;
        dx = camPos.x - p->m_pos.x;
        ang = atan2(dx, dz);
        a2 = ang;
        p->m_targetAngle = (float)(180.0 * ((double)a2 / 3.141592653589793));
        p->setProc(&proc_turnEnd);
        p->setMotion(motion, false);
        if (motion == 7) {
            CMinigameCore::AddWinner(p->m_no);
        }
    }
}

#pragma dont_inline reset

void m532::CPlayer::Close()
{
    while (!listA.IsEmpty()) {
        delete listA.Last();
    }
    while (!listB.IsEmpty()) {
        delete listB.Last();
    }
}

m532::CPlayer::CPlayer(int no)
    : CModel(GwPlayerConf[no].charNo, 1),
    m_no(no),
    m_charNo(GwPlayerConf[no].charNo),
    m_grp(GwPlayerConf[no].grp),
    m_padNo(GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo),
    m_dif(GwPlayerConf[no].dif),
    m_ball(0),
    m_count(0),
    m_limit(0),
    m_trigger(0),
    m_angle(0.0f, 360.0f, 0.0f),
    m_timer(0),
    m_proc(&proc_init),
    m_curMotion(-1)
{
    int team;
    CLinkList<CPlayer> *list;

    setLayer(3);
    setShadow();
    if (m_grp == 0) {
        list = &listA;
    } else {
        list = &listB;
    }
    team = m_grp;
    if (countTeam(list) >= 2) {
        team = (m_grp == 0) ? 1 : 0;
    }
    if (team == 0) {
        list = &listA;
    } else {
        list = &listB;
    }
    list->InsertBack(this);
    m_side = (team == 0) ? 0 : 1;
    loadMotions();
    setMotion(0, true);
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
}

m532::CPlayer::~CPlayer()
{
}

void m532::CPlayer::proc_init()
{
}

void m532::CPlayer::startTurn(int limit)
{
    RangeTbl tbl;
    int off;
    int rnd;
    int lo;
    int hi;

    m_count = lbl_1_bss_A80.m_tick;
    m_limit = limit;
    off = 15;
    tbl = lbl_1_rodata_474;
    tbl.v[0][1] = (int)(1.1 * (double)lbl_1_bss_A84.m_tick - (double)off);
    tbl.v[1][1] = (int)((double)lbl_1_bss_A84.m_tick - (double)off);
    tbl.v[2][1] = (int)(0.5 * (double)lbl_1_bss_A84.m_tick - (double)off);
    tbl.v[3][1] = (int)(0.4 * (double)lbl_1_bss_A84.m_tick - (double)off);
    lo = tbl.v[m_dif][0];
    hi = tbl.v[m_dif][1];
    rnd = (int)CRandom::frandom((float)lo, (float)hi);
    if (rnd >= 0) {
        rnd += off;
    }
    m_trigger = limit - rnd;
    setProc(&proc_ready);
}

void m532::CPlayer::proc_ready()
{
    int cnt = m_count;
    if (m_limit == cnt) {
        rumble(1);
    }
    if (isInput()) {
        setMotion(2, true);
        goto done;
    }
    if (getRemain() >= lbl_1_bss_A84.m_tick) {
        goto clear;
    }
    {
        bool expired = false;
        if (m_count > 0) {
            if (--m_count == 0) {
                expired = true;
            }
        }
        if (!expired) {
            goto opp;
        }
    }
clear:
    m_count = 0;
    goto done;
opp:
    {
        CPlayer *o = getOpponent();
        if (o->m_proc == &proc_idle && o->getRemain() < 0) {
            m_count = 0;
            goto done;
        }
        return;
    }
done:
    setProc(&proc_idle);
}

bool m532::CPlayer::isInput()
{
    if (m_padNo >= 0) {
        return (u8)((HuPadBtnDown[m_padNo] & 0x100) != 0);
    }
    int cnt = m_count;
    return cnt == m_trigger;
}

void m532::CPlayer::startCatch(CHandle ball)
{
    m_ball = ball;
    setProc(&proc_reach);
}

void m532::CPlayer::proc_reach()
{
    CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);

    if (ball) {
        HuVecF ballPos;
        HuVecF d;
        HuVecF handPos;
        float dist;
        float a;
        float b;

        ball->predictPos(&ballPos, 0.21666667f);
        getCatchPos(&d);
        d.y += CharModelHeightGet(m_charNo) * 0.5f;
        PSVECSubtract(&ballPos, &d, &d);
        a = PSVECMag(&d);
        b = a;
        dist = b;
        if (dist < 50.0) {
            setMotion(3, false);
            getOpponent()->setMotion(0, true);
            PlaySe3D(0x7AD, getHandPos(&handPos));
            setProc(&proc_catch);
        }
    }
}

void m532::CPlayer::proc_catch()
{
    if (!(getMotionTime() < 12.0f)) {
        updateBallPos();
        if (CharMotionEndCheck(m_charNo)) {
            int idx;
            int n = CScoreMan::GetSingletonPtr()->getPoint(m_side) - 1;
            if (n < 0) {
                idx = 0;
            } else if (n > 2) {
                idx = 2;
            } else {
                idx = n;
            }
            moveTo(&lbl_1_rodata_3C8[idx]);
            setMotion(5, true);
            setProc(&proc_return);
        }
    }
}

void m532::CPlayer::proc_return()
{
    updateBallPos();
    if (movePath()) {
        setMotion(6, false);
        setProc(&proc_throw);
    }
}

void m532::CPlayer::proc_throw()
{
    HuVecF dir;
    int n;
    int idx;
    float dx;
    float dz;
    float ang;
    float a2;

    updateBallPos();
    n = CScoreMan::GetSingletonPtr()->getPoint(m_side) - 1;
    if (n < 0) {
        idx = 0;
    } else if (n > 2) {
        idx = 2;
    } else {
        idx = n;
    }
    VEC_COPY(dir,lbl_1_rodata_3EC[idx]);
    if (m_side == 0) {
        dir.x *= -1.0f;
    }
    PSVECSubtract(&dir, &m_pos, &dir);
    dz = dir.z;
    dx = dir.x;
    ang = atan2(dx, dz);
    a2 = ang;
    m_angle.approach((float)(180.0 * ((double)a2 / 3.141592653589793)), 0.1);
    if (!(getMotionTime() < 15.0f)) {
        CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);
        if (ball) {
            HuVecF target;
            int n2 = CScoreMan::GetSingletonPtr()->getPoint(m_side) - 1;
            int idx2;
            if (n2 < 0) {
                idx2 = 0;
            } else if (n2 > 2) {
                idx2 = 2;
            } else {
                idx2 = n2;
            }
            VEC_COPY(target, lbl_1_rodata_3EC[idx2]);
            if (m_side == 0) {
                target.x *= -1.0f;
            }
            ball->aimAt(&target);
            PlaySe3D(0x7B0, ball->getPos());
            m_ball = 0;
        }
        if (CharMotionEndCheck(m_charNo)) {
            m_timer = 60;
            setMotion(0, true);
            setProc(&proc_idle);
        }
    }
}

void m532::CPlayer::startAim(CHandle ball)
{
    m_ball = ball;
    setProc(&proc_aim);
}

void m532::CPlayer::proc_aim()
{
    CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);

    if (ball) {
        HeightTbl yTbl = lbl_1_rodata_4D4;
        HuVecF pos = lbl_1_rodata_508;
        HuVecF ballPos;

        pos.x = m_pos.x;
        pos.y = m_pos.y + yTbl.v[m_charNo];
        pos.z = m_pos.z;
        ball->predictPos(&ballPos, 0.083333336f);
        if (!(ballPos.y > pos.y)) {
            setMotion(4, false);
            rumble(2);
            setProc(&proc_pass);
        }
    }
}

void m532::CPlayer::proc_pass()
{
    if (!(getMotionTime() < 5.0f)) {
        CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);
        if (ball) {
            CPlayer *opp = getOpponent();
            HuVecF pos;

            ball->aimAt(opp->getCatchPos(&pos));
            PlaySe3D(0x7AF, ball->getPos());
            opp->m_ball = m_ball;
            opp->setProc(&proc_reach);
            opp->setMotion(2, true);
            m_ball = 0;
            setProc(&proc_watch);
        }
    }
}

void m532::CPlayer::startWatch(CHandle ball)
{
    m_ball = ball;
    setProc(&proc_watch);
}

void m532::CPlayer::proc_watch()
{
    CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);

    if (ball == 0 || ball->isDone()) {
        m_ball = 0;
        setMotion(0, true);
        setProc(&proc_idle);
    }
}

void m532::CPlayer::startIntro()
{
    int mot;
    u8 flag;

    moveTo(&lbl_1_rodata_3C8[0]);
    moveTo(&lbl_1_rodata_41C);
    moveTo(&lbl_1_rodata_434);
    moveTo(&lbl_1_rodata_3BC);
    flag = (m_timer <= 0);
    if (flag != 0) {
        mot = 1;
    } else {
        mot = 0;
    }
    setMotion(mot, true);
    setProc(&proc_intro);
}

void m532::CPlayer::proc_intro()
{
    bool expired = false;
    int ang;

    if (m_timer > 0) {
        if (--m_timer == 0) {
            expired = true;
        }
    }
    if (expired) {
        setMotion(1, true);
    }
    if (m_timer <= 0 && movePath()) {
        if (m_side == 0) {
            ang = 135;
        } else {
            ang = -135;
        }
        m_targetAngle = (float)ang;
        setProc(&proc_turn);
    }
}

void m532::CPlayer::startWin()
{
    moveTo(&lbl_1_rodata_434);
    moveTo(&lbl_1_rodata_428);
    moveTo(&lbl_1_rodata_3B0);
    setMotion(1, true);
    setProc(&proc_walk);
}

void m532::CPlayer::proc_walk()
{
    int ang;

    if (movePath()) {
        if (m_side == 0) {
            ang = 45;
        } else {
            ang = -45;
        }
        m_targetAngle = (float)ang;
        setProc(&proc_turn);
    }
}

void m532::CPlayer::proc_arrive()
{
    if (movePath()) {
        setMotion(0, true);
        setProc(&proc_idle);
    }
}

void m532::CPlayer::proc_turn()
{
    m_angle.approach(m_targetAngle, 0.1);
    if (fabs(m_angle.diffTo(m_targetAngle)) < 1.0) {
        m_angle.set(m_targetAngle);
        setMotion(0, true);
        setProc(&proc_idle);
    }
}

void m532::CPlayer::proc_turnEnd()
{
    m_angle.approach(m_targetAngle, 0.1);
    if (CharMotionEndCheck(m_charNo)) {
        setProc(&proc_idle);
    }
}

void m532::CPlayer::proc_idle()
{
}

m532::CPlayer *m532::CPlayer::getOpponent()
{
    CPlayer *ret;

    if (m_side == 0) {
        ret = listB.Begin();
    } else {
        ret = listA.Begin();
    }
    return ret;
}

bool m532::CPlayer::movePath()
{
    HuVecF d;
    float dist;
    double step;
    double st;
    float dx;
    float dz;
    float d1;
    float d2;
    double st2;
    float ang;
    float a2;
    unsigned long cnt;

    cnt = m_path.m_size;
    if (cnt == 0) {
        return true;
    }
    PSVECSubtract(pathBegin(m_path), &m_pos, &d);
    d1 = PSVECMag(&d);
    d2 = d1;
    dist = d2;
    if (3.3333333333333335 < dist) {
        st = 3.3333333333333335;
    } else {
        st = (double)dist;
    }
    st2 = st;
    step = st2;
    if (step <= 0.0) {
        pathErase(&m_path, pathBegin(m_path));
        return m_path.m_size == 0;
    }
    dz = d.z;
    dx = d.x;
    ang = atan2(dx, dz);
    a2 = ang;
    m_angle.approach((float)(180.0 * ((double)a2 / 3.141592653589793)), 0.1);
    PSVECScale(&d, &d, (float)(step / (double)dist));
    HuVecF *p1 = &d;
    HuVecF *p2 = p1;
    PSVECAdd(p2, &m_pos, &m_pos);
    return false;
}

void m532::CPlayer::updateModel()
{
    HuVecF rot = { 0.0f, 0.0f, 0.0f };

    rot.y = m_angle.get();
    setPos(m_pos);
    setRot(rot);
    CharModelVoicePanSet(m_charNo, GetVoicePan(&m_pos));
}

int m532::CPlayer::getRemain()
{
    int cnt = m_count;
    return m_limit - cnt;
}

HuVecF *m532::CPlayer::getHandPos(HuVecF *out)
{
    char *hook = CharModelItemHookGet(m_charNo, 2, 0);
    Hu3DModelObjPosGet(*this, hook, out);
    return out;
}

// Position in front of the player where the ball is caught
HuVecF *m532::CPlayer::getCatchPos(HuVecF *out)
{
    float sign;
    float s;

    *out = m_pos;
    if (out->x == 0.0f) {
        s = 0.0f;
    } else {
        if (out->x < 0.0f) {
            sign = -1.0f;
        } else {
            sign = 1.0f;
        }
        s = sign;
    }
    out->x = (float)((double)out->x + (100.0 * (0.3 * -s)));
    out->z = (float)((double)out->z + 30.0);
    return out;
}

HuVecF *m532::CPlayer::getCenterPos(HuVecF *out)
{
    *out = m_pos;
    out->y += CharModelHeightGet(m_charNo) * 0.5f;
    return out;
}

void m532::CPlayer::updateBallPos()
{
    CBallShot *ball = (CBallShot *)CActor::GetPtr(m_ball);

    if (ball) {
        HuVecF pos;
        char *hook = CharModelItemHookGet(m_charNo, 2, 0);
        Hu3DModelObjPosGet(*this, hook, &pos);
        HuVecF *pp = &pos;
        ball->reset(pp);
    }
}

bool m532::CPlayer::moveTo(const HuVecF *target)
{
    HuVecF p = *target;
    float dist;
    float a;
    float b;

    if (m_side == 0) {
        p.x *= -1.0f;
    }
    Vec **pd = &m_path.m_data;
    Vec *e = *pd + m_path.m_size;
    m_path.insert(e, 1, p);
    PSVECSubtract(&m_pos, &p, &p);
    a = PSVECMag(&p);
    b = a;
    dist = b;
    return dist >= 3.3333333f;
}

void m532::CPlayer::showWarn()
{
    HuVecF pos = m_pos;

    pos.y = (float)((double)pos.y + (50.0 + CharModelHeightGet(m_charNo)));
    new CRumbleWarn(&pos);
}

void m532::CPlayer::loadMotions()
{
    m_motion_id.clear();
    createMotion(0x8C0000);
    createMotion(0x8C0001);
    createMotion(0x8700D0);
    createMotion(0x8700D1);
    createMotion(0x8700D2);
    createMotion(0x8C008C);
    createMotion(0x8C008D);
    createMotion(0x8C0030);
    createMotion(0x8C0031);
    ASSERT_LINE(m_motion_id.size() == NUMBEROF_MOTION, 894);
    CharMotionDataClose(m_charNo);
}

void m532::CPlayer::createMotion(u32 dataNum)
{
    s16 id = CharMotionCreate(m_charNo, dataNum);
    m_motion_id.push_back(id);
}

void m532::CPlayer::setMotion(int no, bool loop)
{
    if (m_curMotion != no || CharMotionEndCheck(m_charNo)) {
        CharModelAttrSet(m_charNo, 0x40000002);
        bool special = false;
        int shift;
        u32 attr;
        bool s2;
        float fs;

        if (m_charNo == 6 && no == 3) {
            special = true;
        }
        s2 = special;
        if (s2) {
            shift = 0;
        } else {
            shift = 16;
        }
        fs = (float)shift;
        if (loop) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(m_charNo, m_motion_id.at(no), 0.0f, fs, attr);
        m_curMotion = no;
    }
}

float m532::CPlayer::getMotionTime()
{
    if (CharMotionShiftIDGet(m_charNo) >= 0) {
        return CharMotionShiftTimeGet(m_charNo) - 1.0f;
    }
    return CharMotionTimeGet(m_charNo);
}

void m532::CPlayer::rumble(int kind)
{
    switch (kind) {
        case 0:
            omVibrate(m_no, 12, 4, 2);
            break;

        case 1:
            if (AllRumbleOK()) {
                omVibrate(m_no, lbl_1_bss_A84.m_tick, 12, 0);
                break;
            }
            showWarn();
            break;

        case 2:
            omVibrate(m_no, 12, 12, 0);
            break;
    }
}

u8 m532::CPlayer::IsRumbleOn(int pad)
{
    u8 ret;

    if (pad < 0) {
        ret = true;
    } else {
        ret = (lbl_1_rodata_564[pad] & HuPadRumbleGet()) != 0;
    }
    return ret;
}

bool m532::CPlayer::AllRumbleOK()
{
    if (GwCommon.rumbleF == 0) {
        return false;
    }
    int pad0 = listA.Begin()->m_padNo;
    int pad1 = listA.Begin()->next()->m_padNo;
    int pad2 = listB.Begin()->m_padNo;
    int pad3 = listB.Begin()->next()->m_padNo;
    if (pad0 < 0 && pad1 < 0 && pad2 < 0 && pad3 < 0) {
        return true;
    }
    bool ret = false;
    bool f2 = false;
    bool f1 = false;
    u8 a = IsRumbleOn(pad0);
    if (a) {
        u8 b = IsRumbleOn(pad1);
        if (b) {
            f1 = true;
        }
    }
    if (f1) {
        u8 c = IsRumbleOn(pad2);
        if (c) {
            f2 = true;
        }
    }
    if (f2) {
        u8 d = IsRumbleOn(pad3);
        if (d) {
            ret = true;
        }
    }
    return ret;
}

void m532::CAngle::set(float val)
{
    m_val = wrap(val);
}

float m532::CAngle::diffTo(float to)
{
    return diff(m_val, to);
}

void m532::CAngle::approach(float to, double rate)
{
    float d = diff(m_val, to);
    m_val = wrap(m_val + rate * d);
}

float m532::CAngle::wrap(float val)
{
    if (val < m_min) {
        return m_max - (float)fmod((double)(m_min - val), (double)m_range);
    }
    if (val >= m_max) {
        return m_min + (float)fmod((double)(val - m_max), (double)m_range);
    }
    return val;
}

float m532::CAngle::get()
{
    return m_val;
}

void m532::CPlayer::execList(CLinkList<CPlayer> *list, void (*func)(CPlayer *))
{
    execList(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

void m532::CPlayer::execList(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *))
{
    while (begin != (CPlayer *)end) {
        func(begin);
        begin = begin->next();
    }
}

m532::CAngle::CAngle(float a, float b, float val)
{
    float mn;
    float mx;
    float mn2;
    float mx2;

    if (a < b) {
        mn = a;
    } else {
        mn = b;
    }
    mn2 = mn;
    m_min = mn2;
    if (a > b) {
        mx = a;
    } else {
        mx = b;
    }
    mx2 = mx;
    m_max = mx2;
    m_range = m_max - m_min;
    m_val = wrap(val);
}

float m532::CAngle::diff(float from, float to)
{
    float a = wrap(to);
    float b = wrap(from);
    float d = a - b;
    float ad;
    float ret;

    if (d < 0.0f) {
        ad = -d;
    } else {
        ad = d;
    }
    if (ad < m_range * 0.5f) {
        ret = d;
    } else {
        int sign;
        if (d < 0.0f) {
            sign = 1;
        } else {
            sign = -1;
        }
        ret = (m_range - ad) * (float)sign;
    }
    return ret;
}

// std::vector<HuVecF>::erase(pos): fn_1_12C38 in the original (an out-of-line MSL instantiation)
#pragma dont_inline on
static Vec *pathErase(std::vector<Vec> *self, Vec *pos)
{
    Vec **pd = &self->m_data;
    Vec *end = *pd + self->m_size;
    Vec *last = end;
    unsigned long n = (last - pos) - 1;
    if (n != 0) {
        Vec *dst = pos;
        Vec *src = pos + 1;
        while (src < last) {
            dst->x = src->x;
            dst->y = src->y;
            dst->z = src->z;
            src++;
            dst++;
        }
    }
    Vec **pd2 = &self->m_data;
    Vec *newEnd = *pd2 + (self->m_size -= 1);
    (void)newEnd;
    return pos;
}
#pragma dont_inline reset

// std::vector<HuVecF>::insert (explicit instantiation used by the path list)
// NONMATCHING: equivalent algorithm, not instruction-exact.
template <> void std::__vector_imp<Vec, std::allocator<Vec>, 0>::insert(Vec *pos, unsigned long n, const Vec &val)
{
    std::__vector_insert<Vec>(m_cap, m_size, m_data, pos, n, val);
}

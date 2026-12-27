#include "REL/m522Dll.h"
#include <math.h>
#include <stdio.h>
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/mg/actman.h"
#include "game/object.h"
#include "game/pad.h"

// TODO(shared header): libc / allocator decls missing
extern "C" void abort(void);
extern "C" double __fabs(double);
extern inline double fabs(double x)
{
    return __fabs(x);
}
#ifndef TARGET_PC
extern "C" void *memmove(void *, const void *, unsigned long);
#else
#include <string.h>
#endif
void *operator new(unsigned long);
void operator delete(void *);

// TODO(shared header): CRandom is only declared inside random.cpp (m522.cpp)
class CRandom {
public:
    static float randomMantissa();
    static float frandom(float max);
    static float frandom(float min, float max);
};

#define PL_ASSERT(cond, str, line) ((cond) ? (void)0 : (void)__assert_fail(str, "player.cpp", line))

// larger of two values (the original inlines these helpers: result goes through a few register copies)
static inline double MaxD(double a, double b)
{
    return a > b ? a : b;
}

static inline float Max(float a, float b)
{
    return a > b ? a : b;
}

static inline float Lerp(float a, double b, float t)
{
    return (1.0 - t) * a + t * b;
}

static inline double LerpD(double a, double b, double t)
{
    return (1.0 - t) * a + t * b;
}

static inline void ScaleVec(HuVecF *v, float s)
{
    HuVecF *p = v;
    PSVECScale(p, p, s);
}

static inline float Atan2F(double y, double x)
{
    return atan2(y, x);
}

static CTickTimer lbl_1_bss_A48(120);
static CTickTimer lbl_1_bss_A4C(210);
static CTickTimer lbl_1_bss_A50(210);
static int lbl_1_bss_A54;
static CLinkList<m522::CPlayer> lbl_1_bss_A64;

s16 m522::CPlayer::GetPan(HuVecF *pos)
{
    int ret;
    HuVecF v;
    Hu3D3Dto2D(pos, (u16)1, &v);
    v.x *= 0.11111111f;
    int pan = (int)(32.0f + v.x);
    if (pan < 0) {
        ret = 0;
    }
    else if (pan > 0x7F) {
        ret = 0x7F;
    }
    else {
        ret = pan;
    }
    return ret;
}

static const HuVecF lbl_1_rodata_4D0[3] = {
    { 0.0f, 2500.0f, -200.0f },
    { -173.2f, 3000.0f, 100.0f },
    { 173.2f, 3500.0f, 100.0f },
};

void m522::CPlayer::CreateAll()
{
    lbl_1_bss_A54 = 0;
    const HuVecF *startPos = lbl_1_rodata_4D0;
    for (int i = 0; i < 4; i++) {
        if (GwPlayerConf[i].grp == 0) {
            new CPlayerSolo(i);
        }
        else {
            new CPlayerTeam(i, *startPos++);
        }
    }
    CharEffectLayerSet(5);
}

void m522::CPlayer::UpdateAll()
{
    execList(&lbl_1_bss_A64, UpdatePlayer);
    MgActorExec();
    CPlayer *first = lbl_1_bss_A64.Begin();
    if (first != lbl_1_bss_A64.End()) {
        first->removeLink();
        lbl_1_bss_A64.InsertBack(first);
    }
}

void m522::CPlayer::PhaseStart()
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        begin->setProc(&CPlayer::proc_start);
    }
}

void m522::CPlayer::PhaseGame()
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        begin->setProc(&CPlayer::proc_game);
    }
}

void m522::CPlayer::PhaseFinish()
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        begin->proc_finish();
    }
}

void m522::CPlayer::PhaseClose()
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        begin->proc_close();
    }
}

// ORIGINAL BUG: the base destructor is not virtual, so the derived destructors (fn_1_107E0 /
// fn_1_1289C) never run here and the models / mg player of the derived classes are not freed.
void m522::CPlayer::Close()
{
    while (!lbl_1_bss_A64.IsEmpty()) {
        delete lbl_1_bss_A64.Last();
    }
}

int m522::CPlayer::GetAliveNum()
{
    return lbl_1_bss_A54;
}

// 0: nobody is left, 1: only the team is left, -1: both sides are still alive
int m522::CPlayer::CheckWinner()
{
    if (lbl_1_bss_A54 <= 0) {
        return 0;
    }
    if (lbl_1_bss_A54 == GetTeamLeftNum()) {
        return 1;
    }
    return -1;
}

m522::CPlayer *m522::CPlayer::Find(int no)
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        if (begin->m_no == no) {
            return begin;
        }
    }
    return 0;
}

m522::CPlayer *m522::CPlayer::FindSolo()
{
    CPlayer *begin;
    CPlayer *end;
    for (begin = lbl_1_bss_A64.Begin(), end = lbl_1_bss_A64.End(); begin != end; begin = begin->next()) {
        if (begin->m_group == 0) {
            return begin;
        }
    }
    return 0;
}

m522::CPlayer::CPlayer(int no)
    : m_proc(&CPlayer::proc_init)
    , m_no(no)
    , m_charNo(GwPlayerConf[no].charNo)
    , m_group(GwPlayerConf[no].grp)
    , m_padNo(GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo)
    , m_dif(GwPlayerConf[no].dif)
    , m_vibWait(0)
    , m_time(0)
    , m_motNo(-1)
{
    lbl_1_bss_A64.InsertBack(this);
}

m522::CPlayer::~CPlayer()
{
}

void m522::CPlayer::UpdatePlayer(CPlayer *player)
{
    (player->*(player->m_proc))();
    player->updateModel();
    int vibEnd = 0;
    if (player->m_vibWait > 0) {
        if (--player->m_vibWait == 0) {
            vibEnd = 1;
        }
    }
    player->m_time++;
}

void m522::CPlayer::createMotion(u32 dataNum)
{
    s16 motId = CharMotionCreate(m_charNo, dataNum);
    s16 **pd = &m_motId.m_data;
    s16 *pos = *pd + m_motId.m_size;
    m_motId.insert(pos, 1, motId);
}

void m522::CPlayer::setMotion(u32 no, u8 loop)
{
    PL_ASSERT(no < m_motId.size(), "motion < m_motion_id.size()", 0x101);
    if (m_motNo != (int)no || CharMotionEndCheck(m_charNo)) {
        CharModelAttrSet(m_charNo, 0x40000002);
        u32 attr;
        if (loop) {
            attr = 0x40000001;
        }
        else {
            attr = 0;
        }
        s16 *mot = m_motId.at(no);
        CharMotionShiftSet(m_charNo, *mot, 0.0f, 16.0f, attr);
        m_motNo = no;
    }
}

float m522::CPlayer::getMotionTime()
{
    if (CharMotionShiftIDGet(m_charNo) >= 0) {
        return CharMotionShiftTimeGet(m_charNo) - 1.0f;
    }
    return CharMotionTimeGet(m_charNo);
}

void m522::CPlayer::setDisp(u8 on)
{
    if (on) {
        CharModelAttrReset(m_charNo, 1);
    }
    else {
        CharModelAttrSet(m_charNo, 1);
    }
    CharModelFxFlagSet(m_charNo, on);
}

void m522::CPlayer::vibrate(int type)
{
    switch (type) {
        case 0:
        case 1:
            omVibrate(m_no, 12, 6, 6);
            break;
        case 2:
            omVibrate(m_no, 6, 3, 6);
            break;
        case 3:
            if (m_vibWait <= 0) {
                omVibrate(m_no, 12, 12, 0);
                int wait = 18;
                m_vibWait = wait;
            }
            break;
        case 4:
            omVibrate(m_no, 24, 12, 0);
            break;
    }
}

// ---------------------------------------------------------------------------------------------
// CPlayerSolo
// ---------------------------------------------------------------------------------------------

m522::CPlayerSolo::CPlayerSolo(int no)
    : CPlayer(no)
    , CModel(GwPlayerConf[no].charNo, 2)
    , m_cmd(2)
    , m_baseY(0.0f)
    , m_phase(0.0f)
    , m_amp(10.0f)
    , m_rotY(90.0f)
    , m_rotX(0.0f)
    , m_sunModel(new CModel(0x500009))
    , m_sunModelB(new CModel(0x50000A))
{
    m_sunMot = Hu3DJointMotion(*m_sunModelB, HuDataSelHeapReadNum(0x50000B, 0x10000000, HEAP_MODEL));
    m_sunY = m_rotY;
    m_hook = CharModelItemHookGet(m_charNo, 4, 0);
    m_comWait = 0;
    setLayer(5);
    Hu3DModelHookSet(*(CModel *)this, m_hook, *m_sunModel);
    m_sunModelB->setLayer(5);
    m_sunModelB->setAttr(0x40000001);
    double h = CStage::GetSingletonPtr()->getHeight() - 100.0f;
    m_pos.x = -550.0f;
    m_pos.y = h;
    m_pos.z = 0.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    updateModel();
    createMotions();
    setMotion(0, true);
}

m522::CPlayerSolo::~CPlayerSolo()
{
}

int m522::CPlayerSolo::getCommand()
{
    int cmd;
    if (getMotionTime() > 15.0f) {
        cmd = m_cmd;
    } else {
        cmd = 2;
    }
    return cmd;
}

void m522::CPlayerSolo::proc_game()
{
    PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_wait;
    setProc(proc);
}

void m522::CPlayerSolo::proc_wait()
{
    float amp = m_amp;
    float newAmp = 0.99 * amp + 0.1;
    float setAmp = newAmp;
    m_amp = setAmp;
    if (m_comWait <= 0) {
        if (!CStage::GetSingletonPtr()->isReady()) {
            return;
        }
        m_cmd = getInput();
        switch (m_cmd) {
            case 0: {
                setMotion(1, false);
                HuAudFXPlayPan(0x73A, GetPan(&m_pos));
                PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_attack;
                setProc(proc);
                return;
            }
            case 1: {
                setMotion(1, false);
                HuAudFXPlayPan(0x73A, GetPan(&m_pos));
                PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_kick;
                setProc(proc);
                return;
            }
        }
    }
}

void m522::CPlayerSolo::proc_attack()
{
    m_amp *= 0.8;
    float t = getMotionTime();
    if (!(t < 25.0f)) {
        CStage *stage;
        HuVecF pos = { -400.0f, 0.0f, 0.0f };
        pos.y = 100.0f + CStage::GetSingletonPtr()->getHeight();
        HuVecF rot = { 0.0f, 90.0f, 0.0f };
        CStage::GetSingletonPtr()->dropBlock(&pos);
        CharEffectHitCreate(1, &pos, &rot);
        omVibrate(m_no, 12, 6, 6);
        m_amp = 0.0f;
        m_baseY = m_pos.y;
        PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_return;
        setProc(proc);
    }
}

void m522::CPlayerSolo::proc_return()
{
    float t = getMotionTime();
    if (t <= 30.0f) {
        return;
    }
    float len = CharMotionMaxTimeGet(m_charNo) - 30.0f;
    float h = CStage::GetSingletonPtr()->getHeight() - 100.0f;
    float y = Max(200.0f, h);
    float r = (t - 30.0f) / len;
    m_pos.y = Lerp(m_baseY, y, r);
    if (CharMotionEndCheck(m_charNo)) {
        m_phase = 3.1415927f;
        m_amp = 80.0f;
        setMotion(0, true);
        m_cmd = 2;
        PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_wait;
        setProc(proc);
    }
}

void m522::CPlayerSolo::proc_kick()
{
    float t = getMotionTime();
    if (t >= 16.0f) {
        CharModelAttrSet(m_charNo, 0x40000004);
        PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_down;
        setProc(proc);
    }
}

void m522::CPlayerSolo::proc_down()
{
    if (CharMotionEndCheck(m_charNo)) {
        setMotion(0, true);
        m_cmd = 2;
        PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_wait;
        setProc(proc);
        return;
    }
    if (getInput() == 0) {
        m_cmd = 0;
        CharModelAttrReset(m_charNo, 0x40000004);
        PlayerProc proc = (PlayerProc)&CPlayerSolo::proc_attack;
        setProc(proc);
    }
}

void m522::CPlayerSolo::proc_fall()
{
    m_amp *= 0.9;
    m_vel.y = 0.01 * ((400.0f + CStage::GetSingletonPtr()->getHeight()) - m_pos.y);
    m_rotY = MaxD(m_rotY - 0.5172413793103449, 0.0);
}

void m522::CPlayerSolo::proc_float()
{
    m_vel.y = m_vel.y - 0.27240694f;
    if (m_pos.y < -100.0f) {
        setMotion(3, true);
        m_vel.x = -8.333333f;
        m_vel.y = 16.666666f;
        m_vel.z = -8.333333f;
        omVibrate(m_no, 24, 12, 0);
        setProc(&CPlayerSolo::proc_end_a);
    }
}

void m522::CPlayerSolo::proc_end_a()
{
    m_vel.y = m_vel.y - 0.27240694f;
    m_rotY = m_rotY + 0.1 * (-135.0f - m_rotY);
}

void m522::CPlayerSolo::proc_end_b()
{
    m_rotX = m_rotX + 0.01 * (-30.0f - m_rotX);
}

void m522::CPlayerSolo::proc_close()
{
    s16 pan = GetPan(&m_pos);
    if (lbl_1_bss_A54 > 0) {
        Hu3DMotionSet(*m_sunModelB, m_sunMot);
        m_sunModelB->resetAttr(0x40000001);
        setMotion(2, true);
        omVibrate(m_no, 6, 3, 6);
        HuAudFXPlayPan(0x748, pan);
        setProc(&CPlayerSolo::proc_float);
        return;
    }
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setMotion(4, true);
    CharFXPlayPan(m_charNo, 0x1FA, pan);
    setProc(&CPlayerSolo::proc_end_b);
}

void m522::CPlayerSolo::proc_finish()
{
    if (lbl_1_bss_A54 <= 0) {
        CMinigameCore::AddWinner(m_no);
    }
    CharModelHookDustCreate(m_charNo, m_hook);
    m_vel.x = -0.16666667f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    setProc(&CPlayerSolo::proc_fall);
}

void m522::CPlayerSolo::updateModel()
{
    double x, y, z;
    HuVecF v;
    z = m_pos.z;
    y = m_pos.y + m_amp * sin(m_phase);
    x = m_pos.x;
    v.x = x;
    v.y = y;
    v.z = z;
    setPos(v);
    PSVECAdd(&m_vel, &m_pos, &m_pos);
    m_phase += 0.05235987755982988;
    double rx, ry;
    ry = m_rotY;
    rx = m_rotX;
    v.x = rx;
    v.y = ry;
    v.z = 0.0f;
    setRot(v);
    char *hook = CharModelItemHookGet(m_charNo, 4, 4);
    Hu3DModelObjPosGet(*this, hook, &v);
    m_sunModelB->setPos(v);
    m_sunY = m_sunY + 0.01 * (m_rotY - m_sunY);
    double sy = m_sunY;
    v.x = 0.0f;
    v.y = sy;
    v.z = 0.0f;
    m_sunModelB->setRot(v);
}

int m522::CPlayerSolo::getInput()
{
    int ret;
    if (m_padNo >= 0) {
        ret = getInputHuman();
    }
    else {
        ret = getInputCom();
    }
    return ret;
}

int m522::CPlayerSolo::getInputHuman()
{
    u32 btn = HuPadBtnDown[m_padNo];
    if (btn & 0x100) {
        return 0;
    }
    if (btn & 0x200) {
        return 1;
    }
    return 2;
}

int m522::CPlayerSolo::getInputCom()
{
    if (m_cmd != 2) {
        return 2;
    }
    double k = 0.2 * (4 - m_dif);
    double p = 60.0 * k;
    double q = p;
    if (CRandom::randomMantissa() > 1.0 / q) {
        return 2;
    }
    int left = GetTeamLeftNum();
    int alive = GetAliveNum();
    if (left < alive) {
        double pa = 1.0 - (double)left / (double)alive;
        double pb = 0.3 * m_dif;
        double pp = LerpD(pa, 1.0, pb);
        if (CRandom::randomMantissa() < pp) {
            return 0;
        }
    }
    float r = CRandom::frandom(3.0f);
    if (r > 2.0) {
        return 1;
    }
    if (r > 1.0) {
        return 0;
    }
    return 2;
}

void m522::CPlayerSolo::createMotions()
{
    m_motId.clear();
    createMotion(0x8C005E);
    createMotion(0x8C005F);
    createMotion(0x8C002B);
    createMotion(0x8C0015);
    createMotion(0x8C0060);
    Hu3DMotionAttrSet(*m_motId.at(4), 1);
    PL_ASSERT(m_motId.size() == 5, "m_motion_id.size() == NUMBEROF_MOTION", 0x29D);
    CharMotionDataClose(m_charNo);
}

// ---------------------------------------------------------------------------------------------
// CPlayerTeam
// ---------------------------------------------------------------------------------------------

static const MGACTOR_PARAM lbl_1_rodata_5E8 = {
    0.0f, 40.0f, 0, 0, (COL_NARROW_HOOK)m522::CPlayer::HitCallback, 0, 0, 0,
};

m522::CPlayerTeam::CPlayerTeam(int no, const HuVecF &pos)
    : CPlayer(no)
    , m_out(0)
    , m_hitWait(0)
    , m_pos(pos)
    , m_rotY(-90.0f)
    , m_rotX(0.0f)
    , m_landing(0)
    , m_flying(0)
    , m_savedProc((PlayerProc)&CPlayerTeam::proc_com)
    , m_comWait(0)
    , m_stageReady(1)
    , m_hasHint(0)
{
    MGACTOR_PARAM param = lbl_1_rodata_5E8;
    param.height = CharModelHeightGet(m_charNo);
    param.param = no;
    m_mgPlayer = MgPlayerCreate(no, &param, 4, 1, 0x13, NULL);
    MgPlayerAttrSet(m_mgPlayer, 2);
    MgPlayerVibrateCreate(m_mgPlayer);
    MgPlayerPauseOn(m_mgPlayer);
    createMotions();
    s16 mdl = m_mgPlayer->actor->mdlId;
    Hu3DModelShadowSet(mdl);
    Hu3DModelLayerSet(mdl, 5);
    m_startPos.x = pos.x;
    m_startPos.y = pos.y;
    m_startPos.z = pos.z;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    MgActorPosUpdate(m_mgPlayer->actor, &m_startPos);
    m_mgPlayer->actor->rotY = m_rotY;
    lbl_1_bss_A54++;
}

// ORIGINAL BUG: never run, CPlayer::Close() deletes through the non-virtual base destructor
m522::CPlayerTeam::~CPlayerTeam()
{
    MgActorKill(m_mgPlayer->actor);
}

int m522::CPlayer::GetTeamLeftNum()
{
    int n = 0;
    for (CPlayer *p = lbl_1_bss_A64.Begin(); p != lbl_1_bss_A64.End(); p = p->next()) {
        if (p->m_group != 0 && ((CPlayerTeam *)p)->m_out == 0 && ((CPlayerTeam *)p)->isHit()) {
            n++;
        }
    }
    return n;
}

void m522::CPlayerTeam::proc_init()
{
    checkLand();
}

void m522::CPlayerTeam::proc_start()
{
    m_flying = 0;
    MgPlayerPauseOff(m_mgPlayer, &m_startPos);
    MgPlayerAttrSet(m_mgPlayer, 1);
    m_landing = 1;
    setProc(&CPlayer::proc_init);
}

void m522::CPlayerTeam::proc_game()
{
    MgPlayerAttrReset(m_mgPlayer, 1);
    setProc(&CPlayerTeam::proc_move);
}

void m522::CPlayerTeam::proc_move()
{
    if (m_padNo < 0) {
        updatePad();
    }
    HuVecF p;
    MgActorPosGet(m_mgPlayer->actor, &p);
    if (p.y < CStage::GetSingletonPtr()->getHeight() - 50.0 || p.x > 500.0f) {
        knockOut();
        m_flying = 1;
        MgPlayerPauseOn(m_mgPlayer);
        setMotion(0, true);
        m_vel.x = p.x;
        m_vel.y = p.y;
        m_vel.z = p.z;
        PSVECSubtract(&m_vel, &m_pos, &m_vel);
        omVibrate(m_no, 6, 3, 6);
        PlayerProc proc = (PlayerProc)&CPlayerTeam::proc_check;
        setProc(proc);
    }
    m_pos.x = p.x;
    m_pos.y = p.y;
    m_pos.z = p.z;
    u8 expired = 0;
    if (m_hitWait > 0) {
        if (--m_hitWait == 0) {
            expired = 1;
        }
    }
    if (isHit()) {
        if (m_hitWait <= 0) {
            MgPlayerAttrReset(m_mgPlayer, 1);
        }
        else {
            MgPlayerAttrSet(m_mgPlayer, 1);
        }
    }
    else {
        MgPlayerAttrReset(m_mgPlayer, 1);
        m_hitWait = 18;
    }
    bool ready = CStage::GetSingletonPtr()->isReady();
    if (isHit() && m_stageReady && ready == 0) {
        omVibrate(m_no, 12, 6, 6);
    }
    m_stageReady = ready;
}

void m522::CPlayerTeam::proc_check()
{
    HuVecF xz = { 0.0f, 0.0f, 0.0f };
    xz.x = m_pos.x;
    xz.z = m_pos.z;
    float len = PSVECMag(&xz);
    if (len < 500.0f) {
        double vx = m_vel.x;
        double ax = fabs(vx);
        int sx;
        if (m_pos.x < 0.0f) {
            sx = -1;
        }
        else {
            sx = 1;
        }
        m_vel.x = sx * ax;
        double vz = m_vel.z;
        double az = fabs(vz);
        int sz;
        if (m_pos.z < 0.0f) {
            sz = -1;
        }
        else {
            sz = 1;
        }
        m_vel.z = sz * az;
    }
    HuVecF c = { 0.0f, -2400.0f, 0.0f };
    HuVecF d;
    PSVECSubtract(&c, &m_pos, &d);
    float dist = PSVECMag(&d);
    if (dist < 2400.0f) {
        startFly();
    }
}

void m522::CPlayerTeam::startFly()
{
    knockOut();
    if (!MgPlayerAttrCheck(m_mgPlayer, 0x400)) {
        HuVecF *ap = &m_mgPlayer->actor->pos;
        m_pos.x = ap->x;
        m_pos.y = ap->y;
        m_pos.z = ap->z;
    }
    double x, z;
    z = m_pos.z;
    x = m_pos.x;
    m_vel.x = x;
    m_vel.y = 0.0f;
    m_vel.z = z;
    PSVECNormalize(&m_vel, &m_vel);
    ScaleVec(&m_vel, 10.0f);
    m_vel.y = 13.333333f;
    m_rotY = 180.0 * (Atan2F(m_pos.x, m_pos.z) / 3.141592653589793);
    m_rotX = 0.0f;
    m_flying = 1;
    MgPlayerPauseOn(m_mgPlayer);
    setMotion(1, true);
    omVibrate(m_no, 24, 12, 0);
    HuAudFXPlayPan(0x746, GetPan(&m_pos));
    PlayerProc proc = (PlayerProc)&CPlayerTeam::proc_fly;
    setProc(proc);
}

void m522::CPlayerTeam::proc_fly()
{
}

void m522::CPlayerTeam::proc_spin()
{
    if (isHit() || m_out != 0) {
        float *rot = &m_mgPlayer->actor->rotY;
        CAngleRange range(0.0f, 360.0f, *rot);
        *rot = range.step(0.0f, 0.1);
        float v = *rot;
        if (fabs(v) < 0.1) {
            *rot = 0.0f;
            PlayerProc proc = (PlayerProc)&CPlayer::proc_init;
            setProc(proc);
        }
    }
}

void m522::CPlayerTeam::proc_close()
{
    if (m_out == 0 && lbl_1_bss_A54 > 0) {
        setMotion(2, false);
        setProc(&CPlayer::proc_init);
    }
}

void m522::CPlayerTeam::knockOut()
{
    if (m_out == 0) {
        MgActorColAttrSet(m_mgPlayer->actor, 4);
        MgPlayerAttrSet(m_mgPlayer, 1);
        m_out = 1;
        lbl_1_bss_A54--;
    }
}

void m522::CPlayerTeam::proc_finish()
{
    if (lbl_1_bss_A54 > 0) {
        CMinigameCore::AddWinner(m_no);
        MgActorColAttrSet(m_mgPlayer->actor, 4);
        MgPlayerAttrSet(m_mgPlayer, 1);
        if (m_out == 0) {
            MgPlayerComStkOn(m_mgPlayer);
            setProc(&CPlayerTeam::proc_spin);
        }
    }
}

void m522::CPlayerTeam::restore()
{
    m_landing = 1;
    CharModelAttrReset(m_charNo, 1);
    CharModelFxFlagSet(m_charNo, 1);
    m_flying = 0;
    MgPlayerPauseOff(m_mgPlayer, &m_startPos);
    m_mgPlayer->actor->rotY = 0.0f;
}

void m522::CPlayerTeam::updateModel()
{
    if (m_flying == 0) {
        HuVecF *ap = &m_mgPlayer->actor->pos;
        HuVecF p;
        p.x = ap->x;
        p.y = ap->y;
        p.z = ap->z;
        CharModelVoicePanSet(m_charNo, GetPan(&p));
        return;
    }
    int mdl = (s16)m_mgPlayer->actor->mdlId;
    PSVECAdd(&m_vel, &m_pos, &m_pos);
    m_vel.y = m_vel.y - 0.27240694f;
    Hu3DModelPosSetV(mdl, &m_pos);
    CharModelVoicePanSet(m_charNo, GetPan(&m_pos));
    Hu3DModelRotSet(mdl, m_rotX, m_rotY, 0.0f);
}

u8 m522::CPlayerTeam::isHit()
{
    u32 *attr = &m_mgPlayer->actor->colGroundAttr;
    return (*attr & 0x407F) != 0;
}

#pragma inline_max_size(300)
int m522::CPlayer::HitCallback(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b)
{
    int no = a->paramB;
    CPlayer *p = Find(no);
    if (p == 0) {
        return 0;
    }
    CPlayerTeam *team = (CPlayerTeam *)p;
    if (b->type == 0) {
        team->m_hasHint = 1;
        team->m_hint.x = b->point.x;
        team->m_hint.y = b->point.y;
        team->m_hint.z = b->point.z;
        return 0;
    }
    if (b->type != 1) {
        return 0;
    }
    team->startFly();
    CharFXPlayPan(team->m_charNo, 0x1F9, GetPan(&team->m_pos));
    return 0;
}

#pragma inline_max_size reset
void m522::CPlayerTeam::createMotions()
{
    m_motId.clear();
    createMotion(0x8C002B);
    createMotion(0x8C0015);
    createMotion(0x8C0006);
    PL_ASSERT(m_motId.size() == 3, "m_motion_id.size() == NUMBEROF_MOTION", 0x424);
    CharMotionDataClose(m_charNo);
}

void m522::CPlayerTeam::checkLand()
{
    if (m_landing != 0) {
        HuVecF p;
        MgActorPosGet(m_mgPlayer->actor, &p);
        if (p.y <= 1.0 + CStage::GetSingletonPtr()->getHeight()) {
            omVibrate(m_no, 12, 6, 6);
            m_landing = 0;
        }
    }
}

void m522::CPlayerTeam::updatePad()
{
    (this->*m_savedProc)();
    m_hasHint = 0;
    m_pad.apply(m_mgPlayer);
}

void m522::CPlayerTeam::proc_com()
{
    u8 jumpNow = 0;
    CPlayer *solo = FindSolo();
    if (solo) {
        int cmd = ((CPlayerSolo *)solo)->getCommand();
        switch (cmd) {
            case 0:
                jumpNow = CRandom::frandom((float)(5 - m_dif)) / 5.0 < 0.048;
                break;
            case 1:
                jumpNow = CRandom::frandom((float)(m_dif + 1)) * 0.25 < 0.08;
                break;
        }
    }
    bool ready = CStage::GetSingletonPtr()->isReady();
    if (isHit()) {
        if (jumpNow) {
            m_pad.pressA(true);
            float r = CRandom::frandom(0.2f, 1.0f);
            float t = 60.0f * r;
            m_comWait = (int)t;
        }
    }
    else {
        bool hold = 0;
        if (m_dif == 0 && CRandom::randomMantissa() < 0.016666666666666666) {
            hold = 1;
        }
        if (ready == 0 || m_comWait > 0) {
            m_pad.pressA(hold);
        }
    }
    u8 expired = 0;
    if (m_comWait > 0) {
        if (--m_comWait == 0) {
            expired = 1;
        }
    }
    HuVecF mypos;
    MgActorPosGet(m_mgPlayer->actor, &mypos);
    HuVecF target = { 0.0f, 0.0f, 0.0f };
    target.x = mypos.x;
    target.z = mypos.z;
    HuVecF nearPos;
    bool found = getNearBubble(&nearPos, 150.0f);
    if (found) {
        if (m_hasHint) {
            nearPos.x = 0.6 * nearPos.x + 0.4 * m_hint.x;
            nearPos.y = 0.6 * nearPos.y + 0.4 * m_hint.y;
            nearPos.z = 0.6 * nearPos.z + 0.4 * m_hint.z;
        }
        target.x = mypos.x - nearPos.x;
        target.y = 0.0f;
        target.z = mypos.z - nearPos.z;
        PSVECNormalize(&target, &target);
        HuVecF *t = &target;
        PSVECScale(t, t, 400.0f);
        target.x += mypos.x;
        target.z += mypos.z;
    }
    double limit;
    if (found) {
        limit = 400.0;
    }
    else {
        limit = 250.0;
    }
    float lim = limit;
    float mag = PSVECMag(&target);
    if (mag > lim || found) {
        PSVECScale(&target, &target, lim / mag);
        moveToward(&target, 0.016666666666666666 * (100.0 * (2.0 + 0.3 * m_dif)));
    }
}

bool m522::CPlayerTeam::getNearBubble(HuVecF *out, float range)
{
    std::vector<unsigned int> &handles = CBubbleMan::GetSingletonPtr()->getHandles();
    unsigned long *it = handles.begin();
    unsigned long *end = handles.end();
    u8 found = 0;
    int num = 0;
    HuVecF mypos;
    MgActorPosGet(m_mgPlayer->actor, &mypos);
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    for (; it != end; it++) {
        HuVecF bp;
        ((CBubble *)CSunEffect::GetPtr(*it))->getPos(&bp);
        HuVecF d;
        d.x = bp.x - mypos.x;
        d.y = 0.0f;
        d.z = bp.z - mypos.z;
        float dist = PSVECMag(&d);
        if (dist <= range) {
            range = dist;
            PSVECAdd(&bp, out, out);
            num++;
            found = 1;
        }
    }
    if (num > 0) {
        PSVECScale(out, out, 1.0 / num);
    }
    return found;
}

bool m522::CPlayerTeam::moveToward(HuVecF *target, float speed)
{
    float s;
    if (speed < 10.0f) {
        s = speed;
    }
    else {
        s = 10.0f;
    }
    HuVecF cur;
    MgActorPosGet(m_mgPlayer->actor, &cur);
    HuVecF d;
    double dz = target->z - cur.z;
    double dx = target->x - cur.x;
    d.x = dx;
    d.y = 0.0f;
    d.z = dz;
    float mag = PSVECMag(&d);
    if (mag < s) {
        return 1;
    }
    PSVECScale(&d, &d, s / mag);
    m_pad.moveTo(d);
    return 0;
}

// ---------------------------------------------------------------------------------------------
// computer pad
// ---------------------------------------------------------------------------------------------

void m522::CComPad::decay()
{
    m_stickX = m_stickX * 0.9;
    m_stickY = m_stickY * 0.9;
    m_btnDown = 0;
    m_btn = 0;
}

void m522::CComPad::pressA(bool hold)
{
    m_btn |= 0x100;
    if (hold) {
        m_btnDown |= 0x100;
    }
}

bool m522::CComPad::moveTo(const HuVecF &dir)
{
    HuVecF v = { 0.0f, 0.0f, 0.0f };
    v.x = dir.x;
    v.z = dir.z;
    CAngleRange range(-3.1415927f, 3.1415927f, m_angle);
    float a = atan2(v.x, v.z);
    float scale = 1.0 - fabs(range.deltaTo(a) * 0.5f) / 3.141592653589793;
    float speed = scale * PSVECMag(&v);
    m_angle = range.step(a, 0.05);
    m_stickX = speed * sin(range.get());
    m_stickY = -speed * cos(range.get());
    bool done = false;
    if (m_stickX == 0.0f && m_stickY == 0.0f) {
        done = true;
    }
    return done;
}

void m522::CComPad::apply(MGPLAYER *player)
{
    float x = m_stickX / 10.0f;
    float fx;
    if (x < -1.0f) {
        fx = -1.0f;
    }
    else if (x > 1.0f) {
        fx = 1.0f;
    }
    else {
        fx = x;
    }
    float y = m_stickY / 10.0f;
    float fy;
    if (y < -1.0f) {
        fy = -1.0f;
    }
    else if (y > 1.0f) {
        fy = 1.0f;
    }
    else {
        fy = y;
    }
    MgPlayerPadSet(player, (int)(56.0f * fx), (int)(56.0f * fy), m_btnDown, m_btn | m_btnDown);
    m_stickX = m_stickX * 0.9;
    m_stickY = m_stickY * 0.9;
    m_btnDown = 0;
    m_btn = 0;
}

void m522::CPlayer::proc_init()
{
}

void m522::CPlayer::proc_start()
{
}

inline m522::CAngleRange::CAngleRange(float a, float b, float v)
{
    float lo;
    if (a < b) {
        lo = a;
    }
    else {
        lo = b;
    }
    float t0 = lo;
    m_min = t0;
    float hi;
    if (a > b) {
        hi = a;
    }
    else {
        hi = b;
    }
    float t1 = hi;
    m_max = t1;
    m_range = m_max - m_min;
    m_value = wrap(v);
}

inline float m522::CAngleRange::deltaTo(float to)
{
    return delta(m_value, to);
}

inline float m522::CAngleRange::step(float to, double t)
{
    m_value = wrap(m_value + t * delta(m_value, to));
    return m_value;
}

inline float m522::CAngleRange::wrap(float v)
{
    if (v < m_min) {
        return m_max - (float)fmod(m_min - v, m_range);
    }
    if (v >= m_max) {
        return m_min + (float)fmod(v - m_max, m_range);
    }
    return v;
}

inline float m522::CAngleRange::get()
{
    return m_value;
}

// ---------------------------------------------------------------------------------------------
// list / vector helpers
// ---------------------------------------------------------------------------------------------

namespace m522 {
template <class T>
inline T *CMotionIdListT<T>::at(u32 idx)
{
    if (idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    T **pd = &m_data;
    return *pd + idx;
}
}

inline void m522::CPlayer::execList(CLinkList<CPlayer> *list, void (*func)(CPlayer *))
{
    execRange(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

inline void m522::CPlayer::execRange(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

// NONMATCHING: the original is a deeply inlined MSL template (every member access goes through an
// inline accessor with stack temporaries); this is the same algorithm written directly.
// vector<s16>::insert (MSL __vector_insert, POD path with memmove/memcpy)
namespace m522 {
template <class T>
inline void CMotionIdListT<T>::insert(T *pos, u32 n, const T &val)
{
    if (n == 0) {
        return;
    }
    u32 max = 0x7FFFFFFF;
    if (n > max || m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (m_size + n <= m_cap) {
        s16 *data = m_data;
        s16 *end = data + m_size;
        const s16 *x = &val;
        s32 tail = end - pos;
        if (pos + n <= x && x < end) {
            x += n;
        }
        if (tail != 0) {
            memmove(pos + n, pos, tail * 2);
        }
        for (u32 i = n; i != 0; i--) {
            *pos = *x;
            pos++;
        }
        m_size += n;
    }
    else {
        s16 *old = m_data;
        s32 idx = pos - old;
        u32 newSize = m_size + n;
        u32 newCap = m_cap;
        if (newCap == 0) {
            newCap = 1;
        }
        while (newCap < newSize) {
            if (newCap < max / 2) {
                newCap *= 2;
            }
            else {
                newCap = max;
            }
        }
        s16 *nd = (s16 *)::operator new(newCap * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        m_data = nd;
        s16 *d = nd + idx;
        for (u32 i = n; i != 0; i--) {
            *d = val;
            d++;
        }
        if (old) {
            memcpy(m_data, old, idx * 2);
            memcpy(m_data + idx + n, old + idx, (m_size - idx) * 2);
            ::operator delete(old);
        }
        m_size = newSize;
        m_cap = newCap;
    }
}
}

inline float m522::CAngleRange::delta(float a, float b)
{
    float wb = wrap(b);
    float wa = wrap(a);
    float d = wb - wa;
    float ad;
    if (d < 0.0f) {
        ad = -d;
    }
    else {
        ad = d;
    }
    float r;
    if (ad < m_range * 0.5f) {
        r = d;
    }
    else {
        int s;
        if (d < 0.0f) {
            s = 1;
        }
        else {
            s = -1;
        }
        r = (m_range - ad) * s;
    }
    return r;
}

#include "REL/m536Dll.h"
// TODO(shared header): include/string.h lacks extern "C" guards
extern "C" {
#include <string.h>
}
#include <stdio.h>
#include "game/charman.h"
#include "game/audio.h"
#include "game/pad.h"
#include "game/object.h"
#include "game/gamework.h"
#include "game/flag.h"
#include "REL/m536/random.h"

#include <stdlib.h>

#define NUMBEROF_MOTION 6

// unused timers left over from the shared minigame template, they are only constructed
static CTickTimer lbl_1_bss_A80(120);
static CTickTimer lbl_1_bss_A84(210);
static CTickTimer lbl_1_bss_A88(210);

CLinkList<m536::CPlayer> m536::CPlayer::s_list;
static unsigned char s_engineSeAny; // AA0: some player is racing this frame
static unsigned char s_engineSeOn; // AA1: engine loop is playing
static int s_rankCounter; // AA4
static unsigned char s_playing; // AA8: hits cost life while set
static m536::CPlayer *s_lastAlive; // AAC

static int s_engineSeHandle = -1;

static inline int AngleToFix(double deg)
{
    return (int)deg;
}

static inline int WrapAngle(int a, int b)
{
    return (((a-b)-0x8000) & 0xFFFF)-0x8000;
}

static inline float FixToAngle(int fix)
{
    return 0.0054931640625*fix;
}

float m536::CPlayer::SubAngle(float a, float b)
{
    int ia = AngleToFix(182.04444444444445*a);
    int ib = AngleToFix(182.04444444444445*b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float m536::CPlayer::SubAngleMax(float a, float b, float max)
{
    float diff = SubAngle(a, b);
    float ret;
    if(diff < -max) {
        ret = -max;
    } else if(diff > max) {
        ret = max;
    } else {
        ret = diff;
    }
    return ret;
}

void m536::CPlayer::UpdateEngineSe()
{
    if(s_engineSeAny) {
        if(!s_engineSeOn) {
            s_engineSeOn = 1;
            s_engineSeHandle = HuAudFXPlay(0x7CF);
        }
    } else if(s_engineSeOn) {
        s_engineSeOn = 0;
        HuAudFXStop(s_engineSeHandle);
    }
}

void m536::CPlayer::updatePos()
{
    static HuVecF lbl_1_data_3CC = { 0.0f, 10.0f, -150.0f };
    static HuVecF lbl_1_data_3D8 = { 0.0f, 50.0f, 140.0f };
    float x;
    float z;
    HuVecF pos;
    Mtx mtx;
    float cornerX = 417.99997f;
    float step = 7.0f;
    switch(m_no) {
        case 0:
            x = -cornerX;
            z = -cornerX;
            break;
        case 1:
            x = cornerX;
            z = -cornerX;
            break;
        case 2:
            x = -cornerX;
            z = cornerX;
            break;
        case 3:
            x = cornerX;
            z = cornerX;
            break;
    }
    float fps = 60.0f;
    if(--m_waitTimer < 0) {
        m_waitTimer = 0;
        if(m_winMove) {
            float diff = SubAngle(-20.0f, m_angle);
            float target = 120.0f/fps;
            if(diff < 0.0f || diff > 5.0f) {
                if(m_angVel > target) {
                    m_angVel -= 14.0f/fps;
                    if(m_angVel < target) {
                        m_angVel = target;
                    }
                } else {
                    m_angVel += 7.0f/fps;
                    if(m_angVel > target) {
                        m_angVel = target;
                    }
                }
            } else {
                m_angVel = 0.0f;
            }
        } else {
            float speed = 200.0f + 100.0f*(float)m_life;
            if(m_angVel < (speed-7.0f)/fps) {
                m_angVel += 7.0f/fps;
            }
            if(m_angVel > (7.0f+speed)/fps) {
                m_angVel -= 7.0f/fps;
            }
        }
        if((m_angle += m_angVel) > 180.0f) {
            m_angle -= 360.0f;
        }
    }
    if(m_angVel > 1.0f) {
        s_engineSeAny = 1;
    }
    pos.x = x;
    pos.y = step;
    pos.z = z;
    if(m_winner) {
        int winMax = 120;
        if(++m_winTimer > winMax) {
            m_winTimer = winMax;
            if(m_winSeOn) {
                m_winSeOn = false;
                HuAudFXStop(m_winSeHandle);
            }
        } else if(!m_winSeOn) {
            m_winSeOn = true;
            m_winSeHandle = HuAudFXPlay(0x7D6);
        }
        float t = (float)m_winTimer/(float)winMax;
        pos.x -= x*t;
        pos.z -= z*t;
    }
    if(m_posInit) {
        CGunAnim::SetPos(m_no, &pos);
        CGunAnim::SetRotY(m_no, m_angle);
    }
    m_posInit = true;
    PSMTXRotRad(mtx, 'y', 0.017453292f*m_angle);
    PSMTXTransApply(mtx, mtx, pos.x, pos.y, pos.z);
    PSMTXMultVec(mtx, (Vec *)&lbl_1_data_3CC, (Vec *)&m_pos);
    PSMTXMultVec(mtx, (Vec *)&lbl_1_data_3D8, (Vec *)&m_gunPos);
}

void m536::CPlayer::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

// VARS OK (fn_1_A4A8): differences are bss/data symbol names (s_list, s_engineSe*, s_rankCounter, ms_pointer) and the call
// to reserve(), which is fn_1_D4F4 in the original (reserve is NONMATCHING, see below).
m536::CPlayer::CPlayer(int no)
    : m_winner(false),
    m_winTimer(0),
    m_winSeOn(false),
    m_model(GwPlayerConf[no].charNo, 1),
    m_mot_id()
{
    s_rankCounter = 0;
    s_list.InsertBack(this);
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    printf("m_char_id %d\n", m_charNo);
    m_comLevel = GwPlayerConf[no].dif;
    m_padNo = GwPlayerConf[no].type != 0 ? -1 : GwPlayerConf[no].padNo;
    m_winMove = false;
    m_posInit = false;
    m_angle = 360.0f*CRandom::randomMantissa()-180.0f;
    m_angVel = 0.0f;
    m_waitTimer = 240;
    s_engineSeAny = 0;
    s_engineSeOn = 0;
    updatePos();
    m_fallRot = 0.0f;
    m_dead = false;
    m_rank = 0;
    m_life = 3;
    m_invTimer = 0;
    m_fireTimer = 0;
    m_fireReq = false;
    m_motNo = -1;
    m_mot_id.clear();
    m_mot_id.reserve(NUMBEROF_MOTION);
    createMotion(0x870028);
    createMotion(0x8C002F);
    createMotion(0x8C0031);
    createMotion(0x8C003F);
    createMotion(0x8C001A);
    createMotion(0x8C0005);
    ((m_mot_id.size() == NUMBEROF_MOTION) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 243)));
    CharModelFxFlagSet(m_charNo, 0);
    CharMotionDataClose(m_charNo);
    Hu3DModelLayerSet(m_model, 2);
    Hu3DModelCameraSet(m_model, 1);
    double rotY = m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = 0.0f;
    m_model.setRot(rot);
    m_model.setPos(m_pos);
    PlayerProc proc = &proc_start;
    m_proc = proc;
    CScore::GetSingletonPtr()->setScore(m_no, m_charNo);
    CScore::GetSingletonPtr()->setDigits(m_no, m_life);
}

void m536::CPlayer::createMotion(int dataNum)
{
    short val = CharMotionCreate(m_charNo, dataNum);
    short **pd = &m_mot_id.m_data;
    short *pos = *pd + m_mot_id.m_size;
    m_mot_id.insert(pos, 1, val);
}

void m536::CPlayer::UpdateAll()
{
    s_engineSeAny = 0;
    ExecList((CLinkNodeBase *)&s_list, Update);
    UpdateEngineSe();
    CPlayer *first = s_list.Begin();
    if(first != s_list.End()) {
        first->removeLink();
        s_list.InsertBack(first);
    }
}

// VARS OK (fn_1_AC40): only the s_list / s_playing bss symbol names differ.
bool m536::CPlayer::CheckFinish()
{
    s_playing = 1;
    CPlayer *begin;
    CPlayer *end;
    int dead = 0;
    for(begin = s_list.Begin(), end = s_list.End(); begin != end; begin = begin->next()) {
        if(begin->m_dead) {
            dead++;
        }
    }
    if(dead < 3) {
        return false;
    }
    return true;
}

// NONMATCHING (89%): same instructions and stack layout; only the callee-saved GPR numbering of n/i/alive/bonus differs.
// (swap temps `a`/`b` are plain locals: that reproduces the original's two-register swap.)
// VARS OK (fn_1_ACD4): only bss symbol names (s_list, s_playing, s_lastAlive, ms_pointer).
void m536::CPlayer::StartWinnerMove()
{
    CPlayer *players[4];
    int score[4];
    int i;
    int j;
    s_playing = 0;
    CPlayer *player = s_list.Begin();
    CPlayer *end = s_list.End();
    int order[4] = { 0, 1, 2, 3 };
    int alive = 0;
    int n = 0;
    for(; player != end; player = player->next()) {
        players[n] = player;
        if(!player->m_dead) {
            s_lastAlive = player;
            alive++;
            player->m_waitTimer = 0;
            player->m_winMove = true;
            score[n] = player->m_life*100000;
        } else {
            score[n] = player->m_rank;
        }
        n++;
    }
    if(alive != 1) {
        s_lastAlive = 0;
    } else {
        s_lastAlive->m_winner = true;
        CCameraObj::GetSingletonPtr()->start_end_view();
        CGunAnim::StartShadow(s_lastAlive->m_no);
    }
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            if(score[j] < score[j+1]) {
                int a = score[j];
                int b = score[j+1];
                score[j] = b;
                score[j+1] = a;
                a = order[j];
                b = order[j+1];
                order[j] = b;
                order[j+1] = a;
            }
        }
    }
    int bonus = 0;
    for(i=0; i<4; i++) {
        int id = players[order[i]]->m_no;
        if(!_CheckFlag(0x1000F)) {
            GwPlayer[id].mgCoinBonus = bonus;
        }
        printf("player %d rank %d test %d\n", players[order[i]]->m_no, bonus, score[i]);
        if(i < 3 && score[i] != score[i+1]) {
            bonus++;
        }
    }
}

bool m536::CPlayer::StartPlayerWin()
{
    CPlayer *player;
    CPlayer *end;
    bool lose;
    int alive;
    int n;
    s16 ids[4];
    for(player = s_list.Begin(), end = s_list.End(), lose = true, alive = 0, n = 0; player != end; player = player->next()) {
        if(!player->m_dead) {
            alive++;
        }
    }
    player = s_list.Begin();
    end = s_list.End();
    if(alive < 4) {
        for(; player != end; player = player->next()) {
            ids[n++] = player->m_charNo;
            if(!player->m_dead) {
                PlayerProc proc = &proc_win;
                player->m_proc = proc;
                CharFXPlayPan(player->m_charNo, 0x1FA, CCameraObj::CalcPan(&player->m_pos));
                lose = false;
            }
        }
    } else {
        for(; player != end; player = player->next()) {
            ids[n++] = player->m_charNo;
            PlayerProc proc = &proc_lose;
            player->m_proc = proc;
        }
    }
    if(lose) {
        CharLoseVoicePlay(ids[0], ids[1], ids[2], ids[3]);
    }
    return lose;
}

void m536::CPlayer::Update(CPlayer *player)
{
    (player->*(player->m_proc))();
    s_rankCounter++;
    if(!player->m_dead) {
        player->m_rank = s_rankCounter;
    }
    if(--player->m_invTimer < 0) {
        player->m_invTimer = 0;
    } else if((float)player->m_invTimer > 30.0f) {
        omVibrate(player->m_no, 12, 12, 0);
    }
    double rotY = player->m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = rotY;
    rot.z = 0.0f;
    player->m_model.setRot(rot);
    player->m_model.setPos(player->m_pos);
    CharModelVoicePanSet(player->m_charNo, CCameraObj::CalcPan(&player->m_pos));
    CharModelVoiceVolSet(player->m_charNo, CCameraObj::CalcVolume(&player->m_pos));
}

void m536::CPlayer::setMotion(int no, bool loop)
{
    HU3DMODELID mdl = m_model;
    short &motRef = m_mot_id.at(no);
    HU3DMOTID mot = motRef;
    if(m_motNo != no) {
        Hu3DModelAttrReset(mdl, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0, 8, !loop ? 0x40000001 : 0);
        m_motNo = no;
    }
}

void m536::CPlayer::proc_start()
{
    setMotion(0, false);
    PlayerProc proc = &proc_game;
    m_proc = proc;
}

// VARS OK (fn_1_B4B0): only bss symbol names (ms_pointer, s_list, s_playing) and the .data offset of the Vec constants.
bool m536::CPlayer::HitCheck(int owner, HuVecF *pos)
{
    CPlayer *player;
    CPlayer *end;
    int unused;
    for(player = s_list.Begin(), end = s_list.End(), unused = 0; player != end; player = player->next()) {
        if(player->m_no != owner && player->m_invTimer == 0 && player->m_life > 0) {
            double dx = player->m_pos.x - pos->x;
            double dz = player->m_pos.z - pos->z;
            if(dx * dx + dz * dz < 40000.0) {
                if(s_playing) {
                    if(--player->m_life <= 0) {
                        player->m_vel.x = 0.0f;
                        player->m_vel.y = 50.0f;
                        player->m_vel.z = 0.0f;
                        PlayerProc proc = &proc_dead;
                        player->m_proc = proc;
                        player->m_dead = true;
                        CharFXPlayPan(player->m_charNo, 0x1F9, CCameraObj::CalcPan(&player->m_pos));
                        HU3DMODELID mdl = player->m_model;
                        Hu3DModelAttrReset(mdl, 1);
                    } else {
                        CharFXPlayPan(player->m_charNo, 0x1FD, CCameraObj::CalcPan(&player->m_pos));
                        CGunAnim::StartWheel(player->m_no, player->m_life);
                        player->m_invTimer = 90;
                        player->m_fireReq = false;
                    }
                    CScore::GetSingletonPtr()->setDigits(player->m_no, player->m_life);
                }
                return true;
            }
        }
    }
    return false;
}

// VARS OK (fn_1_B700): only the ms_pointer symbol name differs.
void m536::CPlayer::Shoot(int id, HuVecF *pos, float rotY)
{
    CKiller::GetSingletonPtr()->Fire(id, pos, rotY);
    CGunAnim::StartBody(id);
}

void m536::CPlayer::proc_game()
{
    if(CGameObject::GetGlobalPhase() == CGameObject::PHASE_GAME) {
        if(--m_fireTimer < 0) {
            m_fireTimer = 0;
        }
        proc_input();
    }
    updateModel();
    if(m_invTimer != 0) {
        setMotion(4, true);
    } else if(m_fireTimer == 0) {
        setMotion(0, false);
    } else {
        setMotion(5, true);
    }
}

void m536::CPlayer::proc_dead()
{
    omVibrate(m_no, 12, 12, 0);
    setMotion(3, true);
    m_pos.x += m_vel.x;
    m_pos.y += m_vel.y;
    m_pos.z += m_vel.z;
    m_vel.y -= 0.8333333f;
    if((m_fallRot -= 10.0f) < -180.0f) {
        m_fallRot += 360.0f;
    }
    if(m_vel.y < 0.0f) {
        PlayerProc proc = &proc_hide;
        m_proc = proc;
    }
    const char *motName = "root_motion";
    Hu3DMotionForceSet(m_model, motName, 0x80, m_fallRot);
}

void m536::CPlayer::proc_hide()
{
    HU3DMODELID mdl = m_model;
    Hu3DModelAttrSet(mdl, 1);
}

void m536::CPlayer::proc_win()
{
    updateModel();
    setMotion(1, true);
}

void m536::CPlayer::proc_lose()
{
    updateModel();
    setMotion(2, true);
}

float m536::CPlayer::CalcAngle(HuVecF *a, HuVecF *b)
{
    return 180.0*(atan2(a->x - b->x, a->z - b->z)/3.141592653589793);
}

// findTarget is auto-inlined into aiFire (and aiFire into proc_input) in the original, while the out-of-line
// copies exist too; the size pragma makes CW inline them the same way.
static inline float AbsF(float x)
{
    if(x < 0.0f) {
        return -x;
    }
    return x;
}

#pragma inline_max_size(2000)
// VARS OK (fn_1_BD44): only s_list symbol name and the .data offset of the two static Vec constants.
bool m536::CPlayer::findTarget(float *diff, bool *noTarget)
{
    static HuVecF lbl_1_data_4AC = { 0.0f, 0.0f, 1.0f };
    static HuVecF lbl_1_data_4B8 = { 0.0f, 0.0f, 0.0f };
    Mtx mtx;
    HuVecF fwd;
    PSMTXRotRad(mtx, 'y', 0.017453292f*m_angle);
    PSMTXMultVec(mtx, (Vec *)&lbl_1_data_4AC, (Vec *)&fwd);
    float fwdAngle = CalcAngle(&fwd, &lbl_1_data_4B8);
    float best = 0.0f;
    float d = 0.0f;
    float bestAbs = 90.0f;
    CPlayer *player;
    CPlayer *end;
    float angle;
    int unused;
    int humans = 0;
    for(player = s_list.Begin(), end = s_list.End(), unused = 0; player != end; player = player->next()) {
        if(player->m_no != m_no && player->m_invTimer == 0 && player->m_life > 0) {
            angle = CalcAngle(&player->m_pos, &m_pos);
            d = SubAngle(angle, fwdAngle);
            if(AbsF(d) < bestAbs) {
                best = d;
                bestAbs = AbsF(d);
            }
        }
        if(player->m_padNo >= 0 && player->m_life > 0) {
            humans++;
        }
    }
    if(humans == 0) {
        *noTarget = true;
    }
    *diff = best;
    if(bestAbs >= 60.0f) {
        return false;
    }
    return true;
}

// aiFire is exact apart from data/bss symbol names (VARS OK fn_1_C0FC). The inlined AbsF() (return in two branches) gives
// the original's register form at depth 1 and keeps the standalone findTarget at its original size.
bool m536::CPlayer::aiFire()
{
    float diff = 0.0f;
    bool noTarget = false;
    if(findTarget(&diff, &noTarget)) {
        if(noTarget == true) {
            if(AbsF(diff) < 7.0f && (CRandom::irandom() & 3) == 0) {
                return true;
            }
            return false;
        }
        switch(m_comLevel) {
            case 0:
                if((CRandom::irandom() & 0x3F) == 0) {
                    return true;
                }
                break;
            case 1:
                if(AbsF(diff) < 40.0f && (CRandom::irandom() & 0x1F) == 0) {
                    return true;
                }
                break;
            case 2:
                if(AbsF(diff) < 25.0f && (CRandom::irandom() & 0x1F) == 0) {
                    return true;
                }
                break;
            case 3:
                if(AbsF(diff) < 10.0f && (CRandom::irandom() & 0xF) == 0) {
                    return true;
                }
                break;
        }
    }
    return false;
}

// NONMATCHING (94%): same size and instruction stream as the original. Differences: `(float)m_fireTimer == 30.0f` loads the
// constant first (original: after the int->float conversion, so fsubs f1 / fcmpu f1,f0) and the callee-saved GPR numbering of
// the sound id temp. Logic identical.
void m536::CPlayer::proc_input()
{
    if(m_invTimer == 0) {
        if((float)m_fireTimer < 120.0f && (float)m_fireTimer > 114.0f) {
            omVibrate(m_no, 12, 12, 0);
        }
        if((float)m_fireTimer == 30.0f) {
            int se;
            if(m_pos.x > 0.0f) {
                se = 0x7D5;
            } else {
                se = 0x7D4;
            }
            s16 id = se;
            HuAudFXPlay(id);
        }
        if(m_fireReq) {
            if((float)m_fireTimer <= 120.0f) {
                Shoot(m_no, &m_gunPos, m_angle);
                m_fireReq = false;
            }
        }
        if(m_fireTimer == 0) {
            HuVecF unused;
            unused.x = m_pos.x;
            unused.y = 70.0f + m_pos.y;
            unused.z = m_pos.z;
            bool fire = false;
            if(m_padNo < 0) {
                if(aiFire()) {
                    fire = true;
                }
            } else if((HuPadBtnDown[m_padNo] & PAD_BUTTON_A) != 0) {
                fire = true;
            }
            if(fire) {
                m_fireReq = true;
                m_fireTimer = 0x81;
                m_waitTimer = 30;
                m_angVel = 0.0f;
            }
        }
    }
}

void m536::CPlayer::updateModel()
{
    updatePos();
    HU3DMODELID mdl = m_model;
    if((float)m_invTimer < 6.0f || (m_invTimer & 1) == 0) {
        Hu3DModelAttrReset(mdl, 1);
        return;
    }
    Hu3DModelAttrSet(mdl, 1);
}

template <> short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx)
{
    if(idx >= m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    short **pd = &m_data;
    return (*pd)[idx];
}

void m536::CPlayer::ExecList(CLinkNodeBase *list, void (*func)(CPlayer *))
{
    CPlayer *end = (CPlayer *)list;
    CPlayer *begin = (CPlayer *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CPlayer::ExecList(CPlayer *begin, CPlayer *end, void (*func)(CPlayer *))
{
    while(begin != end) {
        func(begin);
        begin = begin->next();
    }
}

// NONMATCHING: 0x2E4 vs 0x3B0 bytes. The original is a deeply inlined MSL template (every accessor returns through a stack slot,
// shifts use memmove, copies memcpy). Logic proven block by block against fn_1_D144 on 19 Dec: n==0 return; length check
// (max 0x7FFFFFFF, size > max-n); in-place path when size+n <= cap (alias fix-up of &val, shift [pos,end) up by n, fill n copies,
// size += n); else reallocate (cap = cap ? cap : 1, double until >= size+n or clamp to max, operator new, NULL check, n copies of
// val at idx, copy [old,old+idx) and [old+idx,old+size) around the gap, delete old, size/cap update).
template <> void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val)
{
    std::__vector_insert<short>(m_cap, m_size, m_data, pos, n, val);
}

// NONMATCHING: reserve() is 0x124 vs 0x128 bytes. Same operations as the original MSL inline chain (capacity check, max_size
// check, allocate, memcpy of the old range, delete, set capacity); differences: the original keeps the inlined max_size()
// `this` copy in a register (mr r18,r31) and passes the allocator `this` through two stack slots.
struct VPMax {
    unsigned long max2()
    {
        unsigned long m = 0x7FFFFFFF;
        return m;
    }
    unsigned long max()
    {
        return max2();
    }
};

template <> void std::__vector_pod<short, std::allocator<short> >::reserve(unsigned long n)
{
    __vector_pod *self1 = this;
    if(n > self1->m_cap) {
        VPMax *self2 = (VPMax *)this;
        if(n > self2->max()) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        short **pd = &m_data;
        short *old = *pd;
        short **pd2 = &m_data;
        __vector_pod *self3 = this;
        short *newData = (short *)::operator new(n*sizeof(short));
        if(!newData) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        short *nd = newData;
        *pd2 = nd;
        if(old) {
            short **pd3 = &m_data;
            short *dst0 = *pd3;
            short *last = old + m_size;
            int cnt = last - old;
            memcpy(dst0, old, cnt*sizeof(short));
            ::operator delete(old);
        }
        __vector_pod *self4 = this;
        self4->m_cap = n;
    }
}

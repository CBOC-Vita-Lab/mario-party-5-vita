#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/charman.h"
#include "game/pad.h"
#include "game/audio.h"
#include "game/object.h"
#include <stdio.h>
#include <string.h>

// TODO(shared header): libc / operator new decls missing
extern "C" void abort(void);
#ifndef TARGET_PC
extern "C" void *memmove(void *, const void *, unsigned long);
#endif
void *operator new(unsigned long);
void operator delete(void *);

// sqrt(double) comes from math.h (inlined by the original)

// vector<s16>::insert / reserve (defined below)
void fn_1_106CC(m579::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_10A7C(m579::CVecS16 *vec, u32 n);
void fn_1_E01C(m579::CPlayer *p);
void fn_1_E060(m579::CPlayer *p);
void fn_1_1060C(CLinkList<m579::CPlayer> *list, void (*func)(m579::CPlayer *));
void fn_1_1066C(m579::CPlayer *begin, CLinkNodeBase *end, void (*func)(m579::CPlayer *));

// fishline.cpp
m579::CFishMan *fn_1_11778(HuVecF *pos);
bool fn_1_11844(HuVecF *pos);
m579::CFishMan *fn_1_11990(HuVecF *pos);
float fn_1_11C34(m579::CFishMan *target, HuVecF *pos);
void fn_1_13FE0(m579::CFishMan *line);
void fn_1_1404C(m579::CFishMan *line, u8 arg);

extern "C" {
// camera.cpp
s16 fn_1_9344(HuVecF *pos);
s16 fn_1_93E4(HuVecF *pos, int playerNo);
void fn_1_9668(HuVecF *pos, int seId);
// m579.cpp library: appends a player number to the list of winners (takes ONE argument)
void fn_1_255C(int playerNo);
}

static CTickTimer lbl_1_bss_AB8(120);
static CTickTimer lbl_1_bss_ABC(210);
static CTickTimer lbl_1_bss_AC0(210);
static m579::CPlayer *lbl_1_bss_AC4;
static CLinkList<m579::CPlayer> lbl_1_bss_AD4;

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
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

// angle a - b wrapped to -180..180
float fn_1_C6D4(float a, float b);
float fn_1_C6D4(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float fn_1_C78C(float a, float b, float max);
float fn_1_C78C(float a, float b, float max)
{
    float diff = fn_1_C6D4(a, b);
    float ret;
    if (diff < -max) {
        ret = -max;
    } else if (diff > max) {
        ret = max;
    } else {
        ret = diff;
    }
    return ret;
}

// start position of a player on the ring around the pond
void fn_1_C8F0(HuVecF *pos, int idx);
void fn_1_C8F0(HuVecF *pos, int idx)
{
    float ang[4] = { 0.0f, 90.0f, 270.0f, 180.0f };
    float radius = 900.0f;
    float a = 45.0f + (180.0f + ang[idx]);
    float t = (3.141592653589793 * a) / 180.0;
    double x;
    double z;
    z = radius * sin(t);
    x = radius * cos(t);
    pos->x = x;
    pos->y = 0.0f;
    pos->z = z;
}

void fn_1_CA2C(void)
{
    while (!lbl_1_bss_AD4.IsEmpty()) {
        delete lbl_1_bss_AD4.Last();
    }
}

// NONMATCHING: ctor 0x4B8 vs 0x4B0 (second CScore call temp chain). Other partial player functions are logic-equivalent
// (re-verified 2026-12-19c against the asm) but differ only in inlined temp chains / register numbers / PTMF .data offsets:
//  - fn_1_D594 (finish), fn_1_DE88: VARS OK (ms_pointer / bss label names only);
//  - fn_1_D6A4 goHome: the original keeps the inlined "scale to 700" temps (mag, 700.0f, 700/mag) in f18-f30; ours recomputes them;
//  - fn_1_DA38 goStart, fn_1_EA28 cast: PTMF .data labels differ; the singleton-pointer temp is spilled on the stack in the original;
//  - fn_1_E6C8 proc_move: same singleton-pointer stack temp (orig 0x10/0xc(r1)), ours uses registers; saved-register numbers differ;
//  - fn_1_F8B0 move: STRUCT OK, only f-register numbers differ; fn_1_101C8 getCpuInput: orig loads 30.0 after the int conversions
//    and keeps 0.0f in f31, ours loads 30.0 before; fn_1_E9BC: s16 id kept in a saved register in ours.
m579::CPlayer::CPlayer(int no)
    : m_zero38(0.0f),
    m_stickMag(0.0f),
    m_state(0),
    m_model(GwPlayerConf[no].charNo, 1),
    m_win(0),
    m_fish(0),
    m_near(0),
    m_idle(0),
    m_catch(0),
    m_tick(0),
    m_active(0)
{
    lbl_1_bss_AD4.InsertBack(this);
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_dif = GwPlayerConf[no].dif;
    int pad;
    if (GwPlayerConf[no].type != 0) {
        pad = -1;
    } else {
        pad = GwPlayerConf[no].padNo;
    }
    m_padNo = pad;
    m_motion = -1;
    m_motIds.clear();
    fn_1_10A7C(&m_motIds, 7);
    addMotion(0x8C0000);
    s16 dustMot0 = addMotion(0x8C0001);
    CharNpcDustVoiceOffSet(m_model.getMdlId(), dustMot0, 0);
    s16 dustMot1 = addMotion(0x8C0002);
    CharNpcDustVoiceOffSet(m_model.getMdlId(), dustMot1, 1);
    addMotion(0x8C0076);
    addMotion(0x8C0077);
    addMotion(0x8C0030);
    addMotion(0x8C0031);
    ((m_motIds.size() == 7) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0x86)));
    CharMotionDataClose(m_charNo);
    s16 id = m_model.getMdlId();
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    fn_1_C8F0(&m_pos, no);
    m_angle = m_targetAngle = m_angle = 90.0f + getAngle();
    m_dist = 500.0f;
    m_model.setPos(m_pos);
    setProc(&CPlayer::proc_goStart);
    CScore::GetSingletonPtr()->setup(m_no, m_charNo);
    CScore::GetSingletonPtr()->setValue(m_no, 0);
}

// vector<s16> deleting destructors (weak in the original)
m579::CPlayer::~CPlayer()
{
}

s16 m579::CPlayer::addMotion(u32 fileId)
{
    s16 mot = CharMotionCreate(m_charNo, fileId);
    s16 **pd = &m_motIds.m_data;
    s16 *end = *pd + m_motIds.m_size;
    fn_1_106CC(&m_motIds, end, 1, &mot);
    return mot;
}

void fn_1_D2C0(void)
{
    fn_1_1060C(&lbl_1_bss_AD4, fn_1_E01C);
    fn_1_1060C(&lbl_1_bss_AD4, fn_1_E060);
    m579::CPlayer *first = lbl_1_bss_AD4.Begin();
    if (first != lbl_1_bss_AD4.End()) {
        first->removeLink();
        lbl_1_bss_AD4.InsertBack(first);
    }
}

void fn_1_D358(void)
{
    m579::CPlayer *p = lbl_1_bss_AD4.Begin();
    m579::CPlayer *end = lbl_1_bss_AD4.End();
    int j;
    int ties;
    int n;
    lbl_1_bss_AC4 = 0;
    m579::CPlayer *players[4];
    int score[4];
    int order[4] = { 0, 1, 2, 3 };
    int unusedZero = 0; // ORIGINAL: stack slot initialised with 0 and never read
    n = 0;
    for (; p != end; p = p->next()) {
        players[n] = p;
        score[n] = p->m_catch;
        n++;
    }
    for (int i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (score[j] < score[j + 1]) {
                int a = score[j];
                int b = score[j + 1];
                score[j] = b;
                score[j + 1] = a;
                a = order[j];
                b = order[j + 1];
                order[j] = b;
                order[j + 1] = a;
            }
        }
    }
    ties = 1;
    for (int i = 1; i < 4; i++) {
        if (score[0] == score[i]) {
            ties++;
        }
    }
    if (ties != 4 || score[0] != 0) {
        if (ties == 1) {
            lbl_1_bss_AC4 = players[order[0]];
        }
        for (int i = 0; i < ties; i++) {
            players[order[i]]->m_win = 1;
#ifdef TARGET_PC
            CMinigameCore::AddWinner(players[order[i]]->m_no); // fn_1_255C is this library function; the extern "C" declaration above has no definition
#else
            fn_1_255C(players[order[i]]->m_no);
#endif
        }
    }
}

// finish: camera follows the winner, everybody walks to the pond edge
void fn_1_D594(void)
{
    m579::CPlayer *p;
    m579::CPlayer *end;
    if (lbl_1_bss_AC4 != 0) {
        m579::CCameraObj::GetSingletonPtr()->setTarget(lbl_1_bss_AC4);
    }
    for (p = lbl_1_bss_AD4.Begin(), end = lbl_1_bss_AD4.End(); p != end; p = p->next()) {
        s16 id = p->m_model.getMdlId();
        p->setProc(&m579::CPlayer::proc_goHome);
        p->m_state = 1;
    }
}

void m579::CPlayer::proc_goHome()
{
    HuVecF home;
    HuVecF d;
    float len;
    float diff;
    float step;
    int mot;
    if (m_fish != 0) {
        castMain();
        return;
    }
    float mag = VECMag(&m_pos);
    home.x = (700.0f * m_pos.x) / mag;
    home.y = (700.0f * m_pos.y) / mag;
    home.z = (700.0f * m_pos.z) / mag;
    VECScale(&m_pos, &home, 700.0 / VECMag(&m_pos));
    VECSubtract(&home, &m_pos, &d);
    len = VECMag(&d);
    if (len > 25.0f) {
        VECScale(&d, &d, 1.0f / len);
        move(&d);
        if (m_stickMag > 0.5f) {
            mot = 2;
        } else {
            mot = 1;
        }
        setMotion(mot, 0);
        return;
    }
    diff = fn_1_C6D4(0.0f, m_angle);
    if (diff < -13.666667f) {
        step = -13.666667f;
    } else if (diff > 13.666667f) {
        step = 13.666667f;
    } else {
        step = diff;
    }
    m_angle += step;
    float absStep;
    if (step < 0.0f) {
        absStep = -step;
    } else {
        absStep = step;
    }
    if (absStep < 0.01f) {
        setMotion(0, 0);
    } else {
        m_state = 0x12;
    }
    m_stickMag = 0.0f;
}

void m579::CPlayer::proc_goStart()
{
    HuVecF home;
    HuVecF d;
    float len;
    float diff;
    float step;
    int mot;
    if ((float)m_tick < 240.0f) {
        setMotion(0, 0);
        return;
    }
    {
        // same ring as fn_1_C8F0 but with radius 650 (inlined in the original)
        float ang[4] = { 0.0f, 90.0f, 270.0f, 180.0f };
        float radius = 650.0f;
        float a = 45.0f + (180.0f + ang[m_no]);
        float t = (3.141592653589793 * a) / 180.0;
        double x;
        double z;
        z = radius * sin(t);
        x = radius * cos(t);
        home.x = x;
        home.y = 0.0f;
        home.z = z;
    }
    VECSubtract(&home, &m_pos, &d);
    len = VECMag(&d);
    if (len > 25.0f) {
        VECScale(&d, &d, 1.0f / len);
        move(&d);
        if (m_stickMag > 0.5f) {
            mot = 2;
        } else {
            mot = 1;
        }
        setMotion(mot, 0);
        return;
    }
    diff = fn_1_C6D4(0.0f, m_angle);
    if (diff < -13.666667f) {
        step = -13.666667f;
    } else if (diff > 13.666667f) {
        step = 13.666667f;
    } else {
        step = diff;
    }
    m_angle += step;
    float absStep;
    if (step < 0.0f) {
        absStep = -step;
    } else {
        absStep = step;
    }
    if (absStep < 0.01f) {
        setMotion(0, 0);
        setProc(&CPlayer::proc_wait);
        m_active = 1;
    } else {
        m_state = 0x12;
    }
    m_stickMag = 0.0f;
}

// end of game: all players play their win / lose motion; true when nobody won
bool fn_1_DE88(void)
{
    s16 chars[4];
    int n;
    bool noWinner;
    m579::CPlayer *p;
    m579::CPlayer *end;
    for (p = lbl_1_bss_AD4.Begin(), end = lbl_1_bss_AD4.End(), noWinner = true, n = 0; p != end; p = p->next()) {
        chars[n++] = p->m_charNo;
        s16 id = p->m_model.getMdlId();
        if (p->m_win != 0) {
            p->setProc(&m579::CPlayer::proc_win);
            noWinner = false;
        } else {
            p->setProc(&m579::CPlayer::proc_lose);
        }
    }
    if (noWinner) {
        CharLoseVoicePlay(chars[0], chars[1], chars[2], chars[3]);
    }
    return noWinner;
}

void m579::CPlayer::proc_win()
{
    setMotion(5, 1);
}

void m579::CPlayer::proc_lose()
{
    setMotion(6, 1);
}

void fn_1_E01C(m579::CPlayer *p)
{
    (p->*p->m_proc)();
    p->m_tick++;
}

void fn_1_E060(m579::CPlayer *p)
{
    if (p->m_active != 0) {
        p->collide();
        p->limitPos();
    }
    p->updateModel();
}

void m579::CPlayer::updateModel()
{
    double ang = m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = ang;
    rot.z = 0.0f;
    m_model.setRot(rot);
    m_model.setPos(m_pos);
    CharModelVoicePanSet(m_charNo, fn_1_9344(&m_pos));
    CharModelVoiceVolSet(m_charNo, fn_1_93E4(&m_pos, m_no));
}

// push players apart: keeps a distance of 130 between players
void m579::CPlayer::collide()
{
    CPlayer *other;
    CPlayer *end;
    if (m_free != 0) {
        for (other = lbl_1_bss_AD4.Begin(), end = lbl_1_bss_AD4.End(); other != end; other = other->next()) {
            if (this != other) {
                float dx = other->m_pos.x - m_pos.x;
                float dz = other->m_pos.z - m_pos.z;
                double dist = sqrt((double)dx * (double)dx + (double)dz * (double)dz);
                if (!(dist > 130.0) && 0.0 != dist) {
                    double mx = (130.0 * dx) / dist;
                    double mz = (130.0 * dz) / dist;
                    if (other->m_free == 0) {
                        m_pos.x = other->m_pos.x - mx;
                        m_pos.z = other->m_pos.z - mz;
                    } else {
                        double cx = 0.5 * (other->m_pos.x + m_pos.x);
                        double cz = 0.5 * (other->m_pos.z + m_pos.z);
                        mx *= 0.5;
                        mz *= 0.5;
                        m_pos.x = cx - mx;
                        m_pos.z = cz - mz;
                        other->m_pos.x = cx + mx;
                        other->m_pos.z = cz + mz;
                    }
                    limitPos();
                    other->limitPos();
                }
            }
        }
    }
}

void m579::CPlayer::setMotion(int motion, u8 loop)
{
    s16 id = m_model.getMdlId();
    s16 mot = *m_motIds.at(motion);
    if (m_motion != motion) {
        Hu3DModelAttrReset(id, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0.0f, 8.0f, loop == 0 ? 0x40000001 : 0);
        m_motion = motion;
    }
}

void m579::CPlayer::proc_wait()
{
    m_phase = 0;
    setMotion(0, 0);
    setProc(&CPlayer::proc_move);
}

void m579::CPlayer::proc_move()
{
    HuVecF dir;
    HuVecF snd;
    bool pressed = false;
    m_free = 1;
    m_phase = 0;
    if (m_padNo < 0) {
        if (fn_1_11844(&m_pos)) {
            pressed = true;
        }
    } else if ((HuPadBtnDown[m_padNo] & 0x100) != 0) {
        pressed = true;
    }
    if (pressed) {
        m_fish = fn_1_11778(&m_pos);
        if (m_fish != 0) {
            m_fish->m_active = 1;
            fn_1_13FE0(m_fish);
            m_timer = 0;
            m_free = 0;
            int kind = m_fish->m_kind;
            if (kind < 7) {
                m_catch += 1;
            }
            if (kind == 7) {
                m_catch += 3;
            }
            CScore *score = CScore::GetSingletonPtr();
            score->setValue(m_no, m_catch);
            fn_1_9668(&m_pos, 0x95D);
            setProc(&CPlayer::proc_cast);
            proc_cast();
            return;
        }
    }
    getInput(&dir);
    if (move(&dir)) {
        int mot;
        if (m_stickMag > 0.5f) {
            mot = 2;
        } else {
            mot = 1;
        }
        setMotion(mot, 0);
    } else {
        setMotion(0, 0);
    }
}

// matrix of the fishing rod hook
void fn_1_E9BC(m579::CPlayer *p, Mtx mtx);
void fn_1_E9BC(m579::CPlayer *p, Mtx mtx)
{
    const char *hook = CharModelItemHookGet(p->m_charNo, 2, 0);
    int id = p->m_model.getMdlId();
    Hu3DModelObjMtxGet(id, hook, mtx);
}

void m579::CPlayer::proc_cast()
{
    float step;
    float diff;
    m_phase = 1;
    m_targetAngle = 180.0 * (atan2(-m_pos.x, -m_pos.z) / 3.141592653589793);
    diff = fn_1_C6D4(m_targetAngle, m_angle);
    if (diff < -21.333334f) {
        step = -21.333334f;
    } else if (diff > 21.333334f) {
        step = 21.333334f;
    } else {
        step = diff;
    }
    m_angle += step;
    m_timer++;
    if ((float)m_timer > 48.0f) {
        m_timer = 0;
        if (m_fish != 0) {
            fn_1_1404C(m_fish, 1);
        }
        m_phase = 2;
        setProc(&CPlayer::proc_reel);
        setMotion(4, 1);
        return;
    }
    if ((float)m_timer < 12.0f) {
        Hu3DMotionTimeSet(m_model.getMdlId(), 0.0f);
    } else {
        CFishMan *line = m_fish;
        line->m_hold = 1;
        line->m_player = this;
    }
    if (m_fish != 0 && (float)m_timer < 30.0f) {
        int kind = m_fish->m_kind;
        if (kind < 7) {
            omVibrate(m_no, 0xC, 6, 6);
        }
        if (kind == 7) {
            omVibrate(m_no, 0xC, 0xC, 0);
        }
    }
    setMotion(3, 1);
}

void m579::CPlayer::proc_reel()
{
    m_phase = 2;
    m_timer++;
    if ((float)m_timer > 60.0f) {
        m_timer = 0;
        setProc(&CPlayer::proc_move);
        CFishMan *line = m_fish;
        line->m_hold = 0;
        line->m_flag1E = 0;
        line->m_kind = 8;
        line->m_active = 0;
        m_fish = 0;
    }
    setMotion(4, 1);
}

void m579::CPlayer::proc_castOld()
{
    float step;
    float diff;
    m_targetAngle = 180.0 * (atan2(-m_pos.x, -m_pos.z) / 3.141592653589793);
    diff = fn_1_C6D4(m_targetAngle, m_angle);
    if (diff < -21.333334f) {
        step = -21.333334f;
    } else if (diff > 21.333334f) {
        step = 21.333334f;
    } else {
        step = diff;
    }
    m_angle += step;
    if ((float)m_timer > 48.0f) {
        m_timer = 0;
        m_phase = 2;
        if (m_fish != 0) {
            fn_1_1404C(m_fish, 1);
        }
    } else if ((float)m_timer < 12.0f) {
        Hu3DMotionTimeSet(m_model.getMdlId(), 0.0f);
    } else {
        CFishMan *line = m_fish;
        line->m_hold = 1;
        line->m_player = this;
    }
    setMotion(3, 1);
}

void m579::CPlayer::castMain()
{
    float step;
    float diff;
    m_timer++;
    if (m_phase == 1) {
        m_targetAngle = 180.0 * (atan2(-m_pos.x, -m_pos.z) / 3.141592653589793);
        diff = fn_1_C6D4(m_targetAngle, m_angle);
        if (diff < -21.333334f) {
            step = -21.333334f;
        } else if (diff > 21.333334f) {
            step = 21.333334f;
        } else {
            step = diff;
        }
        m_angle += step;
        if ((float)m_timer > 48.0f) {
            m_timer = 0;
            m_phase = 2;
            if (m_fish != 0) {
                fn_1_1404C(m_fish, 1);
            }
        } else if ((float)m_timer < 12.0f) {
            Hu3DMotionTimeSet(m_model.getMdlId(), 0.0f);
        } else {
            CFishMan *line = m_fish;
            line->m_hold = 1;
            line->m_player = this;
        }
        setMotion(3, 1);
        return;
    }
    if ((float)m_timer > 60.0f) {
        m_timer = 0;
        CFishMan *line = m_fish;
        line->m_hold = 0;
        line->m_flag1E = 0;
        line->m_kind = 8;
        line->m_active = 0;
        m_fish = 0;
    }
    setMotion(4, 1);
}

void m579::CPlayer::setMotionRest()
{
    setMotion(5, 1);
}

// turn towards the direction and walk; returns false without input
bool m579::CPlayer::move(HuVecF *dir)
{
    HuVecF fwd;
    HuVecF step;
    float diff;
    float turn;
    float speed;
    float dot;
    float rad;
    m_stickMag = VECMag(dir);
    if (m_stickMag < 0.01f) {
        Hu3DMotionSpeedSet(m_model.getMdlId(), 1.0f);
        return false;
    }
    speed = m_stickMag;
    if (m_stickMag < 0.5) {
        speed = 2.0f * m_stickMag;
    }
    Hu3DMotionSpeedSet(m_model.getMdlId(), speed);
    m_targetAngle = 180.0 * (atan2(dir->x, dir->z) / 3.141592653589793);
    diff = fn_1_C6D4(m_targetAngle, m_angle);
    if (diff < -13.666667f) {
        turn = -13.666667f;
    } else if (diff > 13.666667f) {
        turn = 13.666667f;
    } else {
        turn = diff;
    }
    m_angle += turn;
    rad = (3.141592653589793 * m_angle) / 180.0;
    double c = cos(rad);
    fwd.x = sin(rad);
    fwd.y = 0.0f;
    fwd.z = c;
    dot = VECDotProduct(&fwd, dir);
    if (dot < 0.0f) {
        return true;
    }
    float stepLen = 7.0f;
    stepLen = stepLen * (1.6666666666666667 * dot);
    VECScale(&fwd, &step, stepLen * m_stickMag);
    VECAdd(&step, &m_pos, &m_pos);
    return true;
}

void m579::CPlayer::getInput(HuVecF *dir)
{
    dir->x = 0.0f;
    dir->y = 0.0f;
    dir->z = 0.0f;
    if (CGameObject::GetGlobalPhase() == 2) {
        // NONMATCHING: the original loads 0.0f with lfs into the double locals, ours uses lfd (same value)
        double x = 0.0f;
        double z = 0.0f;
        if (m_padNo < 0) {
            getCpuInput(dir);
            if (m_dif == 0) {
                VECScale(dir, dir, 0.7f);
            }
            if (m_dif == 1) {
                VECScale(dir, dir, 0.85f);
            }
        } else {
            x = 0.017857144f * (float)HuPadStkX[m_padNo];
            z = 0.017857144f * (float)HuPadStkY[m_padNo];
            dir->x = x;
            dir->y = 0.0f;
            dir->z = -z;
        }
    }
}

// keep the player on the ring around the pond; true if it was pushed back from the outside
bool m579::CPlayer::limitPos()
{
    float x = m_pos.x;
    float z = m_pos.z;
    double d = sqrt((double)x * (double)x + (double)z * (double)z);
    m_dist = d;
    if (d < 580.0) {
        m_pos.x = 580.0 * (x / d);
        m_pos.z = 580.0 * (z / d);
        m_dist = 580.0f;
        return false;
    }
    if (d > 750.0) {
        m_pos.x = 750.0 * (x / d);
        m_pos.z = 750.0 * (z / d);
        m_dist = 750.0f;
        return true;
    }
    return false;
}

float m579::CPlayer::getAngle()
{
    float x = m_pos.x;
    float z = m_pos.z;
    float a = 90.0 + (180.0 * (atan2(x, z) / 3.141592653589793));
    if (a > 180.0f) {
        a -= 360.0f;
    }
    return a;
}

// CPU: walk towards the nearest fish; the lower the difficulty the longer it waits
void m579::CPlayer::getCpuInput(HuVecF *dir)
{
    float a;
    float t;
    float ang;
    float rad;
    CFishMan *target = fn_1_11990(&m_pos);
    if (target == m_near) {
        m_idle++;
    } else {
        m_near = target;
        m_idle = 0;
    }
    if (m_idle < 30.0 * (4 - m_dif)) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        return;
    }
    if (target == 0) {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
        m_idle = 0;
        return;
    }
    if (fn_1_11C34(target, &m_pos) < 300.0f) {
        VECSubtract(&target->m_pos, &m_pos, dir);
        VECScale(dir, dir, 1.0f / getVecMag(dir));
        return;
    }
    a = 180.0 * (atan2(m_pos.x, m_pos.z) / 3.141592653589793);
    t = 180.0 * (atan2(target->m_pos.x, target->m_pos.z) / 3.141592653589793);
    if (fn_1_C6D4(t, a) > 0.0f) {
        ang = a;
    } else {
        ang = 180.0f + a;
        if (ang > 180.0f) {
            ang -= 360.0f;
        }
    }
    rad = (3.141592653589793 * ang) / 180.0;
    double z = -sin(rad);
    dir->x = cos(rad);
    dir->y = 0.0f;
    dir->z = z;
}

void fn_1_1060C(CLinkList<m579::CPlayer> *list, void (*func)(m579::CPlayer *))
{
    fn_1_1066C(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

void fn_1_1066C(m579::CPlayer *begin, CLinkNodeBase *end, void (*func)(m579::CPlayer *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

// vector<s16>::insert (MSL __vector_insert, POD path with memmove/memcpy)
// NONMATCHING: the original is a deeply inlined MSL template (every member access goes through an
// inline accessor with stack temporaries); this is the same algorithm written directly.
void fn_1_106CC(m579::CVecS16 *vec, s16 *pos, u32 n, s16 *val)
{
    if (n == 0) {
        return;
    }
    u32 max = 0x7FFFFFFF;
    if (n > max || vec->m_size > max - n) {
        fprintf(&__files[2], "vector::insert length error\n");
        abort();
    }
    if (vec->m_size + n <= vec->m_cap) {
        s16 *data = vec->m_data;
        s16 *end = data + vec->m_size;
        s16 *x = val;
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
        vec->m_size += n;
    } else {
        s16 *old = vec->m_data;
        s32 idx = pos - old;
        u32 newSize = vec->m_size + n;
        u32 newCap = vec->m_cap;
        if (newCap == 0) {
            newCap = 1;
        }
        while (newCap < newSize) {
            if (newCap < max / 2) {
                newCap *= 2;
            } else {
                newCap = max;
            }
        }
        s16 *nd = (s16 *)::operator new(newCap * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        vec->m_data = nd;
        s16 *d = nd + idx;
        for (u32 i = n; i != 0; i--) {
            *d = *val;
            d++;
        }
        if (old) {
            memcpy(vec->m_data, old, idx * 2);
            memcpy(vec->m_data + idx + n, old + idx, (vec->m_size - idx) * 2);
            ::operator delete(old);
        }
        vec->m_size = newSize;
        vec->m_cap = newCap;
    }
}

// NONMATCHING: same as fn_1_106CC (inlined MSL template written directly)
// vector<s16>::reserve
void fn_1_10A7C(m579::CVecS16 *vec, u32 n)
{
    if (n > vec->m_cap) {
        u32 max = 0x7FFFFFFF;
        if (n > max) {
            fprintf(&__files[2], "vector::reserve length error\n");
            abort();
        }
        s16 *old = vec->m_data;
        s16 *nd = (s16 *)::operator new(n * 2);
        if (!nd) {
            fprintf(&__files[2], "Memory allocation failure");
            abort();
        }
        vec->m_data = nd;
        if (old) {
            memcpy(vec->m_data, old, vec->m_size * 2);
            ::operator delete(old);
        }
        vec->m_cap = n;
    }
}

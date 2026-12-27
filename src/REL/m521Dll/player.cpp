#include "REL/m521Dll.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/pad.h"

// VARS OK: fn_1_15664 (ctor), 15E68, 15F04 differ only in DATA/CONST labels (sm_ptr,
// data_684, s_doorObj); the ctor also loads the 0.25f lv constant in a different order.
// NONMATCHING: fn_1_17A6C and fn_1_17E1C are MSL vector<s16> insert helpers, re-implemented
// smaller than the original (0x238 vs 0x3b0, 0xd4 vs 0x128).
#include "game/audio.h"
#include "game/object.h"
#include "REL/mg_cpp/sphere.h"
#include <stdio.h>
#include <string.h>

// TODO(shared header): libc / operator new decls missing
extern "C" void abort(void);
extern "C" double atan2(double, double);
extern "C" double sin(double);
extern "C" double cos(double);
#ifndef TARGET_PC
extern "C" void *memmove(void *, const void *, unsigned long);
#endif
void *operator new(unsigned long);
void operator delete(void *);

extern u8 lbl_1_bss_A4C;
// door models owned by game_master.cpp
extern m521::CModelPtr<CModel> lbl_1_bss_A30;
extern m521::CModelPtr<CModel> lbl_1_bss_A40;

void fn_1_17A6C(m521::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_17E1C(m521::CVecS16 *vec, u32 n);

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "player.cpp", line)))

static CTickTimer lbl_1_bss_AA8(120);
static CTickTimer lbl_1_bss_AAC(210);
static CTickTimer lbl_1_bss_AB0(210);

static float lbl_1_data_680 = 20.0f;
static const float s_slotX[4] = { -600.0f, -300.0f, 300.0f, 600.0f };
static const HuVecF s_hidePos = { 0.0f, 0.0f, 0.0f };
static const char *s_doorObj[4] = { "cyara1", "cyara2", "cyara3", "cyara4" };

static inline bool IsStickOn(m521::CDriver::INFO *info)
{
    return info->m_mag >= 0.7f;
}

static inline void EmptyInline()
{
}

static inline bool Countdown(int &t)
{
    bool done = false;
    if (t > 0) {
        if (--t == 0) {
            done = true;
        }
    }
    return done;
}

// stereo pan of a voice from the screen position
s16 fn_1_15298(HuVecF *pos);
s16 fn_1_15298(HuVecF *pos)
{
    HuVecF p;
    Hu3D3Dto2D(pos, 1, &p);
    p.x *= 0.11111111f;
    int pan = (int)(32.0f + p.x);
    int ret;
    if (pan < 0) {
        ret = 0;
    } else if (pan > 0x7F) {
        ret = 0x7F;
    } else {
        ret = pan;
    }
    return ret;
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

float fn_1_15338(float a, float b);
float fn_1_15338(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float fn_1_153F0(float a, float b, float max);
float fn_1_153F0(float a, float b, float max)
{
    float diff = fn_1_15338(a, b);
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

bool fn_1_15554(m521::CDriver::INFO *info);
bool fn_1_15554(m521::CDriver::INFO *info)
{
    return IsStickOn(info);
}

void fn_1_15578(m521::CPlayer *p);
void fn_1_15578(m521::CPlayer *p)
{
    p->m_pos.y = lbl_1_data_680;
    p->m_pos.x = s_slotX[p->m_slot];
    p->m_pos.z = 0.0f;
}

m521::CDriver *fn_1_155B8(int no, m521::CPlayer *player);
m521::CDriver *fn_1_155B8(int no, m521::CPlayer *player)
{
    if (GwPlayerConf[no].type != 0) {
        return new m521::CDriverAsAI(player);
    }
    return new m521::CDriverAsPad(no);
}

// CPlayerSet: a_set.h
static inline m521::CPlayerSet *GetSet()
{
    (m521::CPlayerSet::sm_ptr != 0) ? ((void)0) : (void)(__assert_fail("sm_ptr != 0", "a_set.h", 0x24));
    return m521::CPlayerSet::sm_ptr;
}

m521::CPlayer::CPlayer(int no, int slot)
    : m_driver(fn_1_155B8(no, this)),
      m_slot(slot),
      m_i38(0),
      m_cooldown(0),
      m_timer40(0),
      m_timer44(0),
      m_timer48(0)
{
    m_model = new CModel(GwPlayerConf[no].charNo, 2);
    GetSet()->InsertBack(this);
    m_f34 = 50.0f;
    m_no = no;
    m_charNo = GwPlayerConf[no].charNo;
    m_motion = -1;
    m_motIds.m_size = 0;
    fn_1_17E1C(&m_motIds, 10);
    addMotion(0x8C0000);
    addMotion(0x8C0036);
    addMotion(0x8C0001);
    addMotion(0x8C0075);
    addMotion(0x8C0006);
    addMotion(0x8C0031);
    addMotion(0x8C0003);
    addMotion(0x8C0004);
    addMotion(0x8C0030);
    addMotion(0x8C002E);
    // original text: m_mot_id.size() == NUMBEROF_MOTION
    (m_motIds.size() == 10) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0x77));
    CharMotionDataClose(m_charNo);
    s16 id = *m_model;
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelLayerSet(id, 0);
    Hu3DModelCameraSet(id, 1);
    fn_1_15578(this);
    setProc(&CPlayer::proc_start);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    m_state = 0;
    m_angle = 0.0f;
    m_angleTo = 0.0f;
    m_hide = 0;
    float lv = (GwPlayerConf[no].dif + 1) * 0.25f;
    m_driver->m_info.m_lv = lv;
    m_event = -1;
}

bool m521::CPlayer::isCPU()
{
    return GwPlayerConf[m_no].type != 0;
}

// collision between two players
void fn_1_15D94(m521::CPlayer *a, m521::CPlayer *b);
void fn_1_15D94(m521::CPlayer *a, m521::CPlayer *b)
{
    if (!((CSphere *)&a->m_pos)->resolveOverlap((CSphere *)&b->m_pos, 0.5f, 1.001f)) {
        return;
    }
}

void m521::CPlayer::addMotion(u32 fileId)
{
    s16 mot = CharMotionCreate(m_charNo, fileId);
    s16 **pd = &m_motIds.m_data;
    fn_1_17A6C(&m_motIds, *pd + m_motIds.m_size, 1, &mot);
}

void fn_1_15E68(int slot, Mtx mtx);
void fn_1_15E68(int slot, Mtx mtx)
{
    CModel *door;
    if ((slot & 2) == 0) {
        door = lbl_1_bss_A30;
    } else {
        door = lbl_1_bss_A40;
    }
    Hu3DModelObjMtxGet(door->getMdlId(), (char *)s_doorObj[slot & 3], mtx);
}

void m521::CPlayer::update()
{
    s16 pan = fn_1_15298(&m_pos);
    CharModelVoicePanSet(m_charNo, pan);
    if (m_event >= 0 && !isBusy()) {
        m_timer40 = 0x9C;
        switch (m_event) {
        case 0:
            CharMotionVoiceOnSet(m_charNo, 0x30, 0);
            CharWinLoseVoicePlay(m_charNo, 0x8C0030, 0x1FB);
            setMotion(8, 1);
            setState(6);
            break;
        case 1:
            setMotion(9, 1);
            setState(6);
            break;
        }
        m_event = -1;
    }
    if (m_proc) {
        (this->*m_proc)();
    }
    m_angle = m_angle + fn_1_153F0(m_angleTo, m_angle, 13.666667f);
    movePos();
    limitPos();
    getClock()->pushOut(&m_pos);
    if (m_hide == 0) {
        HuVecF rot;
        double ry = m_angle;
        rot.x = 0.0f;
        rot.y = ry;
        rot.z = 0.0f;
        m_model->setRot(rot);
        m_model->setPos(m_pos);
    } else {
        HuVecF zero = s_hidePos;
        m_model->setRot(zero);
        m_model->setPos(zero);
        Mtx &mtx = m_model->getMatrix();
        fn_1_15E68(m_slot, mtx);
        if (GwPlayerConf[m_no].charNo == 6) {
            Mtx rotM;
            PSMTXRotRad(rotM, 'Y', 0.43633232f);
            PSMTXTransApply(mtx, mtx, -20.0f, 0.0f, -50.0f);
            PSMTXConcat(mtx, rotM, mtx);
        }
    }
    bool done = Countdown(m_cooldown);
}

void m521::CPlayer::rumble(int kind)
{
    int no = m_no;
    if (GwPlayerConf[no].type == 0) {
        switch (kind) {
        case 0:
            omVibrate(no, 0xC, 6, 6);
            return;
        case 1:
            omVibrate(no, 0xC, 4, 2);
            return;
        case 2:
            omVibrate(no, 0xC, 0xC, 0);
            break;
        }
    }
}


// the clock a slot plays on: slots 0/1 left, 2/3 right
m521::CClock *m521::CPlayer::getClock()
{
    m521::CClock *clock;
    if (m_slot < 2) {
        clock = lbl_1_bss_A50;
    } else {
        clock = lbl_1_bss_A54;
    }
    return clock;
}

void m521::CPlayer::setMotion(int motion, u8 once)
{
    s16 id = *m_model;
    s16 mot = *m_motIds.at(motion);
    if (m_motion != motion) {
        u32 flag;
        if (once == 0) {
            flag = 0x40000001;
        } else {
            flag = 0;
        }
        CharMotionShiftSet(m_charNo, mot, 0.0f, 18.0f, flag);
        m_motion = motion;
        switch (motion) {
            case 4:
                break;
            case 5:
                if (lbl_1_bss_A4C != 0) {
                    CharWinLoseVoicePlay(m_charNo, 0x8C0031, 0x200);
                }
                break;
        }
    }
}

void m521::CPlayer::proc_start()
{
    s16 id = *m_model;
    s16 mot = *m_motIds.at(0);
    if (m_motion != 0) {
        CharMotionShiftSet(m_charNo, mot, 0.0f, 18.0f, 0x40000001);
        m_motion = 0;
    }
    setProc(&CPlayer::proc_main);
}

void m521::CPlayer::limitPos()
{
    if (m_pos.y < lbl_1_data_680) {
        m_pos.y = lbl_1_data_680;
        m_vel.y = 0.0f;
    }
    int cx;
    if (m_slot < 2) {
        cx = -0x1C2;
    } else {
        cx = 0x1C2;
    }
    HuVecF c;
    c.x = (float)cx;
    c.y = m_pos.y;
    c.z = 0.0f;
    CSphere seg;
    seg.m_pos = c;
    seg.m_radius = 30.000002f;
    seg.resolveOverlap((CSphere *)&m_pos, 0.0f, 1.0f);
    HuVecF d;
    VECSubtract(&m_pos, &c, &d);
    float len = VECMag(&d);
    float mag = len;
    if (!(mag < 320.0f)) {
        VECScale(&d, &d, 1.0f + ((320.0f - mag) / mag));
        VECAdd(&c, &d, &m_pos);
    }
}

void m521::CPlayer::movePos()
{
    m_acc.y = m_acc.y + -3.3333333333333335;
    HuVecF prev;
    prev.x = m_vel.x;
    prev.y = m_vel.y;
    prev.z = m_vel.z;
    VECAdd(&m_acc, &m_vel, &m_vel);
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    VECAdd(&m_vel, &prev, &prev);
    VECScale(&prev, &prev, 0.5f);
    VECAdd(&prev, &m_pos, &m_pos);
    if (m_state == 5) {
        CClock *clock = getClock();
        HuVecF dir;
        float depth;
        int hit = clock->checkPush(&m_pos, &dir, &depth);
        m_hit = hit;
        if (hit < 0) {
            setState(1);
            return;
        }
        if (getClockDist() >= 328.0f) {
            float off = 6.0f;
            float ang;
            if (depth < 0.0f) {
                ang = off + 180.0 * (atan2(dir.x, dir.z) / 3.141592653589793);
            } else {
                ang = 180.0 * (atan2(-dir.x, -dir.z) / 3.141592653589793) - off;
            }
            m_angle = ang;
        }
        CClock *clock2 = getClock();
        float d;
        if (depth < -0.6666667f) {
            d = -0.6666667f;
        } else if (depth > 0.6666667f) {
            d = 0.6666667f;
        } else {
            d = depth;
        }
        if (clock2->rotate(hit, d) == 1) {
            int no = m_no;
            if (GwPlayerConf[no].type == 0) {
                omVibrate(no, 0xC, 4, 2);
            }
        }
    }
}

float m521::CPlayer::getClockDist()
{
    CClock *clock = getClock();
    HuVecF d;
    VECSubtract(&clock->m_pos, &m_pos, &d);
    return VECMag(&d);
}

void m521::CPlayer::setState(int state)
{
    m_cooldown = 0x96;
    switch (state) {
    case 0:
        m_timer48 = 1;
        break;
    case 1:
        setMotion(2, 0);
        break;
    case 2: {
        setMotion(6, 1);
        m_acc.y += 50.0;
        CDriver::INFO *info = &m_driver->m_info;
        m_acc.x += 1.2f * info->m_x;
        m_acc.z += 1.2f * info->m_y;
        break;
    }
    case 4:
        setMotion(7, 1);
        m_timer44 = 0x12;
        break;
    case 5:
        setMotion(3, 0);
        break;
    case 6:
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        break;
    }
    m_state = state;
    m_frame = 0;
}

void m521::CPlayer::state_idle()
{
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    CDriver::INFO *info = &m_driver->m_info;
    if (info->m_btn != 0) {
        setState(2);
        return;
    }
    if (IsStickOn(info)) {
        setState(1);
        return;
    }
    bool done = Countdown(m_timer48);
    if (done) {
        setMotion(0, 0);
    }
}

void m521::CPlayer::state_walk()
{
    if (!readInput()) {
        CClock *clock = getClock();
        HuVecF dir;
        float depth;
        if (clock->checkPush(&m_pos, &dir, &depth) >= 0) {
            HuVecF face;
            getFacing(&face);
            float dot = VECDotProduct(&dir, &face);
            float a;
            if (dot < 0.0f) {
                a = -dot;
            } else {
                a = dot;
            }
            if (a > 0.707f) {
                setState(5);
            }
        }
    }
}

bool m521::CPlayer::readInput()
{
    CDriver::INFO *info = &m_driver->m_info;
    if (info->m_btn != 0) {
        setState(2);
        return true;
    }
    if (!IsStickOn(info)) {
        setState(0);
        return true;
    }
    m_angleTo = 180.0 * (atan2(info->m_x, info->m_y) / 3.141592653589793);
    HuVecF face;
    getFacing(&face);
    HuVecF in;
    double ix;
    double iz;
    iz = info->m_y;
    ix = info->m_x;
    in.x = ix;
    in.y = 0.0f;
    in.z = iz;
    float dot = VECDotProduct(&face, &in);
    if (dot > 0.0f) {
        float s = dot * (6.666667f * info->m_mag);
        VECScale(&face, &m_vel, s);
    }
    return false;
}

void m521::CPlayer::state_push()
{
    if (readInput()) {
        return;
    }
}

void m521::CPlayer::state_fall()
{
    if (m_vel.y < 0.0f) {
        setState(3);
    }
}

void m521::CPlayer::state_land()
{
    float h = m_pos.y - 30.000002f;
    if (h <= lbl_1_data_680) {
        setState(4);
        return;
    }
}

void m521::CPlayer::state_stun()
{
    movePos();
    Countdown(m_timer44);
    if (m_pos.y <= lbl_1_data_680) {
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        if (m_timer44 <= 0) {
            setState(0);
        }
    }
}

void m521::CPlayer::getFacing(HuVecF *out)
{
    float rad = (3.141592653589793 * m_angle) / 180.0;
    double c = cos(rad);
    double s = sin(rad);
    out->x = s;
    out->y = 0.0f;
    out->z = c;
}

void m521::CPlayer::proc_main()
{
    if (m_driver) {
        CDriver *drv = m_driver;
        if (CGameObject::GetGlobalPhase() == 2) {
            drv->update();
        } else {
            drv->m_info.m_x = 0.0f;
            drv->m_info.m_y = 0.0f;
            drv->m_info.m_mag = 0.0f;
            drv->m_info.m_btn = 0;
        }
        switch (m_state) {
        case 0:
            state_idle();
            break;
        case 1:
            state_walk();
            break;
        case 2:
            state_fall();
            break;
        case 3:
            state_land();
            break;
        case 4:
            state_stun();
            break;
        case 5:
            state_push();
            break;
        case 6:
            state_end();
            break;
        }
        m_frame++;
    }
}

bool m521::CPlayer::isBusy()
{
    switch (m_state) {
        case 2:
        case 3:
        case 4:
            return true;
        default:
            return false;
    }
}

void m521::CPlayer::reqWin()
{
    m_event = 0;
}

void m521::CPlayer::reqLose()
{
    m_event = 1;
}

void m521::CPlayer::state_end()
{
    bool done = Countdown(m_timer40);
    if (CharMotionEndCheck(m_charNo) || done) {
        setState(0);
    }
}

void m521::CPlayer::reset()
{
    setState(0);
    m_angleTo = 0.0f;
}

void m521::CPlayer::setWin()
{
    s16 id = *m_model;
    s16 mot = *m_motIds.at(4);
    if (m_motion != 4) {
        CharMotionShiftSet(m_charNo, mot, 0.0f, 18.0f, 0);
        m_motion = 4;
    }
}

void m521::CPlayer::setLose()
{
    s16 id = *m_model;
    s16 mot = *m_motIds.at(5);
    if (m_motion != 5) {
        CharMotionShiftSet(m_charNo, mot, 0.0f, 18.0f, 0);
        m_motion = 5;
        if (lbl_1_bss_A4C != 0) {
            CharWinLoseVoicePlay(m_charNo, 0x8C0031, 0x200);
        }
    }
}

void m521::CPlayer::setHide()
{
    m_hide = 1;
}

// vector<s16>::at
extern "C" s16 *fn_1_179F4(m521::CVecS16 *vec, int idx)
{
    if ((u32)idx >= vec->m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    s16 **pd = &vec->m_data;
    return *pd + idx;
}

// NONMATCHING: the original is a deeply inlined MSL template; this is the same algorithm written directly.
// vector<s16>::insert (POD path with memmove/memcpy)
void fn_1_17A6C(m521::CVecS16 *vec, s16 *pos, u32 n, s16 *val)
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

// NONMATCHING: same as fn_1_17A6C (inlined MSL template written directly)
// vector<s16>::reserve
void fn_1_17E1C(m521::CVecS16 *vec, u32 n)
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

#include "REL/m512Dll.h"
#include "game/hsfex.h"
#include "game/charman.h"
#include "game/pad.h"
#include "game/audio.h"
#include "game/object.h"
#include "REL/m501/m501_random.h"
#include <stdio.h>
#include <string.h>

// TODO(shared header): libc / operator new decls missing
extern "C" void abort(void);
extern "C" double atan2(double, double);
#ifndef TARGET_PC
extern "C" void *memmove(void *, const void *, unsigned long);
#endif
void *operator new(unsigned long);
void operator delete(void *);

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
// vector<s16> helpers (defined below)
s16 *fn_1_CA88(m512::CVecS16 *vec, int idx);
void fn_1_CBC0(m512::CVecS16 *vec, s16 *pos, u32 n, s16 *val);
void fn_1_CF70(m512::CVecS16 *vec, u32 n);
}

// camera / score units (defined there as extern "C")
extern "C" {
void fn_1_7488(m512::CCameraObj *cam);
int fn_1_76BC(HuVecF *pos, int se);
void fn_1_DC94(m512::CMgStatus *status, int idx, int charNo);
void fn_1_DDDC(m512::CMgStatus *status, int idx, int count, u32 param);
}

// The original functions have C++ linkage (extern "C" ones that use template inlines are emitted
// in a different order by MWCC, which breaks the pairing with the original object).
s16 fn_1_9B08(m512::CPlayer *p, u32 fileId);
void fn_1_9C20(void);
void fn_1_A50C(m512::CPlayer *p);
void fn_1_A604(m512::CPlayer *p);
void fn_1_A6E0(m512::CPlayer *p);
void fn_1_AB34(m512::CPlayer *p);
void fn_1_B420(m512::CPlayer *p);
u8 fn_1_BE20(m512::CPlayer *p);
void fn_1_C0C0(m512::CPlayer *p);
int fn_1_C3C8(m512::CPlayer *p);
float fn_1_C91C(m512::CPlayer *p);
void fn_1_CB00(CLinkList<m512::CPlayer> *list, void (*func)(m512::CPlayer *));
void fn_1_CB60(m512::CPlayer *begin, CLinkNodeBase *end, void (*func)(m512::CPlayer *));

#undef ASSERT_LINE
#define ASSERT_LINE(x, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, "player.cpp", line)))

static int lbl_1_data_370[4] = { 0, 1, 2, 3 };

static CTickTimer lbl_1_bss_A40(120);
static CTickTimer lbl_1_bss_A44(210);
static CTickTimer lbl_1_bss_A48(210);
static m512::CPlayer *lbl_1_bss_A4C;
static CLinkList<m512::CPlayer> lbl_1_bss_A5C;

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

float fn_1_8E48(float a, float b)
{
    int ia = AngleToFix(182.04444444444445 * a);
    int ib = AngleToFix(182.04444444444445 * b);
    int diff = WrapAngle(ia, ib);
    return FixToAngle(diff);
}

float fn_1_8F00(float a, float b, float max)
{
    float diff = fn_1_8E48(a, b);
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

void fn_1_9064(HuVecF *pos, int idx);
void fn_1_9064(HuVecF *pos, int idx)
{
    double z = 100.0 + (750.0 + lbl_1_data_370[idx] * 140);
    pos->x = -50.0f;
    pos->y = 0.0f;
    pos->z = z;
}

void m512::CPlayer::shuffleOrder()
{
    for (int i = 0; i < 4; i++) {
        int j = CRandom::irandom() & 3;
        int a = lbl_1_data_370[i];
        int b = lbl_1_data_370[j];
        lbl_1_data_370[i] = b;
        lbl_1_data_370[j] = a;
    }
}

void fn_1_91AC(void)
{
    while (!lbl_1_bss_A5C.IsEmpty()) {
        delete lbl_1_bss_A5C.Last();
    }
}

// NONMATCHING: only the .data offset of the Vec literal differs (base-offset artifact); logic identical
m512::CPlayer::CPlayer(int no)
    : m_zero3C(0),
    m_model(GwPlayerConf[no].charNo, 3),
    m_itemModel(0x460006),
    m_foot(0),
    m_zeroA0(0)
{
    lbl_1_bss_A5C.InsertBack(this);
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
    m_hit = 0;
    m_angle = 0.0f;
    m_turn = 0.0f;
    m_motion = -1;
    m_bump = 0;
    m_flag84 = 0;
    m_lap = 0;
    m_out = 0;
    m_winner = 0;
    m_speed = 0.0f;
    m_timer = 60;
    m_motIds.clear();
    fn_1_CF70(&m_motIds, 4);
    fn_1_9B08(this, 0x87008F);
    fn_1_9B08(this, 0x870090);
    fn_1_9B08(this, 0x8C006C);
    fn_1_9B08(this, 0x8C006D);
    ((m_motIds.size() == 4) ? ((void)0) : (void)(__assert_fail("m_mot_id.size() == NUMBEROF_MOTION", "player.cpp", 0x95)));
    CharMotionDataClose(m_charNo);
    s16 id = m_model.getMdlId();
    Hu3DModelShadowSet(id);
    Hu3DModelShadowDispOn(id);
    Hu3DModelLayerSet(id, 3);
    Hu3DModelCameraSet(id, 1);
    Hu3DModelAttrSet(id, 0x4000);
    fn_1_9064(&m_pos, no);
    m_angle = fn_1_C91C(this);
    fn_1_C3C8(this);
    m_prevPos.x = m_pos.x;
    m_prevPos.y = m_pos.y;
    m_prevPos.z = m_pos.z;
    m_vel.x = m_vel.y = m_vel.z = 0.0f;
    m_velMag = 0.0f;
    m_rank = 0;
    m_score = 1;
    m_radius = 750.0f;
    m_model.setPos(m_pos);
    setProc(&CPlayer::proc_A);
    m_mirror = Hu3DModelLink((s16)m_model);
    Hu3DModelShadowReset(m_mirror);
    Hu3DModelLayerSet(m_mirror, 0);
    Hu3DModelCameraSet(m_mirror, 1);
    Hu3DModelAttrReset(m_mirror, 1);
    CMgStatus *status = CMgStatus::GetSingletonPtr();
    fn_1_DC94(status, m_no, m_charNo);
    fn_1_DDDC(CMgStatus::GetSingletonPtr(), m_no, m_lap, m_score);
    m_hook[0] = m_itemModel.getMdlId();
    m_hook[1] = Hu3DModelLink((s16)m_itemModel);
    m_hook[2] = Hu3DModelLink((s16)m_itemModel);
    m_hook[3] = Hu3DModelLink((s16)m_itemModel);
    for (int i = 0; i < 4; i++) {
        s16 h = m_hook[i];
        Hu3DModelShadowSet(h);
        Hu3DModelShadowDispOn(h);
        Hu3DModelCameraSet(h, 1);
        Hu3DModelAttrReset(m_mirror, 1);
        char *hookName;
        if ((i & 1) != 0) {
            hookName = CharModelItemHookGet(m_charNo, 8, 2);
        } else {
            hookName = CharModelItemHookGet(m_charNo, 8, 3);
        }
        if (i < 2) {
            Hu3DModelHookSet((s16)m_model, hookName, h);
            Hu3DModelLayerSet(h, 3);
        } else {
            Hu3DModelHookSet(m_mirror, hookName, h);
            Hu3DModelLayerSet(h, 0);
        }
    }
}

m512::CPlayer::~CPlayer()
{
    Hu3DModelKill(m_hook[1]);
    Hu3DModelKill(m_hook[2]);
    Hu3DModelKill(m_hook[3]);
    Hu3DModelKill(m_mirror);
}

s16 fn_1_9B08(m512::CPlayer *p, u32 fileId)
{
    s16 mot = CharMotionCreate(p->m_charNo, fileId);
    s16 **pd = &p->m_motIds.m_data;
    s16 *end = *pd + p->m_motIds.m_size;
    fn_1_CBC0(&p->m_motIds, end, 1, &mot);
    return mot;
}

void fn_1_9B84(void)
{
    fn_1_CB00(&lbl_1_bss_A5C, fn_1_A50C);
    fn_1_CB00(&lbl_1_bss_A5C, fn_1_A6E0);
    fn_1_9C20();
    m512::CPlayer *first = lbl_1_bss_A5C.Begin();
    if (first != lbl_1_bss_A5C.End()) {
        first->removeLink();
        lbl_1_bss_A5C.InsertBack(first);
    }
}

void fn_1_9C20(void)
{
    int n = 0;
    m512::CPlayer *p = lbl_1_bss_A5C.Begin();
    m512::CPlayer *end = lbl_1_bss_A5C.End();
    m512::CPlayer *players[4];
    float score[4];
    int order[4] = { 0, 1, 2, 3 };
    for (; p != end; p = p->next()) {
        players[n] = p;
        score[n] = p->m_polar + (float)(p->m_lap * 360);
        p->m_rank = 0;
        n++;
    }
    if (CGameObject::GetGlobalPhase() == 2) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (score[j] < score[j + 1]) {
                    float a = score[j];
                    float b = score[j + 1];
                    score[j] = b;
                    score[j + 1] = a;
                    a = order[j];
                    b = order[j + 1];
                    order[j] = (int)b;
                    order[j + 1] = (int)a;
                }
            }
        }
        int rank = 0;
        for (int i = 0; i < 4; i++) {
            players[order[i]]->m_rank = rank;
            if (i < 3 && score[i] != score[i + 1]) {
                rank++;
            }
        }
    }
}

bool fn_1_9EAC(bool all)
{
    m512::CPlayer *p = lbl_1_bss_A5C.Begin();
    m512::CPlayer *end = lbl_1_bss_A5C.End();
    int n = 0;
    if (all) {
        for (; p != end; p = p->next()) {
            if (p->m_out) {
                n++;
            }
        }
        if (n >= 4) {
            return true;
        }
    } else {
        float best = -1.0f;
        for (; p != end; p = p->next()) {
            if (p->m_out && p->m_outScore > best) {
                if (lbl_1_bss_A4C) {
                    lbl_1_bss_A4C->m_winner = 0;
                }
                best = p->m_outScore;
                p->m_winner = 1;
                lbl_1_bss_A4C = p;
                n++;
            }
        }
        if (n == 0) {
            return false;
        }
        CMinigameCore::AddWinner(lbl_1_bss_A4C->m_no);
        fn_1_7488(m512::CCameraObj::GetSingletonPtr());
        return true;
    }
    return false;
}

bool fn_1_A040(bool all)
{
    m512::CPlayer *p = lbl_1_bss_A5C.Begin();
    m512::CPlayer *end = lbl_1_bss_A5C.End();
    int n = 0;
    if (all) {
        for (; p != end; p = p->next()) {
            if (p->m_out) {
                GWMgScoreSet(p->m_no, p->m_score);
                n++;
            } else {
                GWMgScoreSet(p->m_no, 0);
            }
        }
    } else {
        for (; p != end; p = p->next()) {
            if (p->m_out) {
                p->m_out = 0;
                n++;
            }
        }
        if (lbl_1_bss_A4C) {
            lbl_1_bss_A4C->m_out = 1;
        }
    }
    if (n > 0) {
        return false;
    }
    return true;
}

void fn_1_A160(void)
{
    s16 chars[4];
    int n = 0;
    for (m512::CPlayer *p = lbl_1_bss_A5C.Begin(), *end = lbl_1_bss_A5C.End(); p != end; p = p->next()) {
        chars[n++] = p->m_charNo;
    }
    CharLoseVoicePlay(chars[0], chars[1], chars[2], chars[3]);
}

void fn_1_A1F0(void)
{
    if (lbl_1_bss_A4C) {
        CharFXPlay(lbl_1_bss_A4C->m_charNo, 0x1FA);
    }
}

u32 fn_1_A23C(void)
{
    int best = 0x4650;
    for (m512::CPlayer *p = lbl_1_bss_A5C.Begin(), *end = lbl_1_bss_A5C.End(); p != end; p = p->next()) {
        if (p->m_out && p->m_padNo >= 0 && p->m_score < best) {
            best = p->m_score;
        }
    }
    return best;
}

void fn_1_A2C8(void)
{
    if (lbl_1_bss_A4C) {
        fn_1_7488(m512::CCameraObj::GetSingletonPtr());
    }
}

void fn_1_A350(HuVecF *center, HuVecF *extent)
{
    m512::CPlayer *p = lbl_1_bss_A5C.Begin();
    m512::CPlayer *end = lbl_1_bss_A5C.End();
    float maxX = 0.0f;
    float minX = 0.0f;
    float maxZ = 0.0f;
    float minZ = 0.0f;
    for (; p != end; p = p->next()) {
        if (p->m_pos.x > maxX) {
            maxX = p->m_pos.x;
        }
        if (p->m_pos.x < minX) {
            minX = p->m_pos.x;
        }
        if (p->m_pos.z > maxZ) {
            maxZ = p->m_pos.z;
        }
        if (p->m_pos.z < minZ) {
            minZ = p->m_pos.z;
        }
    }
    center->x = (maxX + minX) * 0.5f;
    center->y = 0.0f;
    center->z = (maxZ + minZ) * 0.5f;
    extent->x = maxX - minX;
    extent->y = 0.0f;
    extent->z = maxZ - minZ;
}

float fn_1_A4BC(HuVecF *pos)
{
    pos->x = lbl_1_bss_A4C->m_pos.x;
    pos->y = lbl_1_bss_A4C->m_pos.y;
    pos->z = lbl_1_bss_A4C->m_pos.z;
    return lbl_1_bss_A4C->m_angle;
}

void fn_1_A50C(m512::CPlayer *p)
{
    (p->*(p->m_proc))();
    p->m_hit = 0;
    fn_1_AB34(p);
    p->hit() |= fn_1_C3C8(p);
    fn_1_A604(p);
    if (CGameObject::GetGlobalPhase() == 2) {
        if ((float)p->m_timer < 6.0f && p->m_padNo >= 0 && p->m_out == 0) {
            omVibrate(p->m_no, 12, 12, 0);
        }
        p->m_timer++;
    }
}

void fn_1_A604(m512::CPlayer *p)
{
    double ang = p->m_angle;
    HuVecF rot;
    rot.x = 0.0f;
    rot.y = ang;
    rot.z = 0.0f;
    p->m_model.setRot(rot);
    p->m_model.setPos(p->m_pos);
    Hu3DModelScaleSet(p->m_mirror, 1.0f, -1.0f, 1.0f);
    Hu3DModelAttrSet(p->m_mirror, 0x800000);
    Hu3DModelRotSet(p->m_mirror, rot.x, rot.y, rot.z);
    Hu3DModelPosSet(p->m_mirror, p->m_pos.x, p->m_pos.y, p->m_pos.z);
}

void fn_1_A6E0(m512::CPlayer *p)
{
    float dx = p->m_pos.x - p->m_prevPos.x;
    p->m_vel.x = dx;
    float dy;
    dy = p->m_vel.y = p->m_pos.y - p->m_prevPos.y;
    float dz = p->m_pos.z - p->m_prevPos.z;
    p->m_vel.z = dz;
    p->m_velMag = sqrt(dx * dx + dz * dz) / 100.0;
    if (CGameObject::GetGlobalPhase() == 2 && p->m_out == 0) {
        if (p->m_pos.z > 0.0f) {
            if (p->m_flag84) {
                if (p->m_pos.x >= 0.0f && p->m_prevPos.x < 0.0f) {
                    p->m_lap++;
                    p->m_flag84 = 0;
                    if (p->m_lap >= 5) {
                        p->m_out = 1;
                        p->m_outScore = p->m_pos.x;
                    }
                    fn_1_DDDC(m512::CMgStatus::GetSingletonPtr(), p->m_no, p->m_lap, p->m_score);
                    if ((p->m_no & 1) != 0) {
                        HuAudFXPlay(0x6C7);
                    } else {
                        HuAudFXPlay(0x6C6);
                    }
                }
            }
        } else {
            if (p->m_pos.x <= 0.0f && p->m_prevPos.x > 0.0f) {
                p->m_flag84 = 1;
            }
        }
    }
    p->m_prevPos.x = p->m_pos.x;
    p->m_prevPos.y = p->m_pos.y;
    p->m_prevPos.z = p->m_pos.z;
    if (CGameObject::GetGlobalPhase() != 2 || p->m_out == 1) {
        return;
    }
    p->m_score++;
    float ang = 180.0 * (atan2(p->m_pos.x, p->m_pos.z) / 3.141592653589793);
    if (ang < 0.0f) {
        ang += 360.0f;
    }
    p->m_polar = ang;
}

void fn_1_AB34(m512::CPlayer *p)
{
    HuVecF mine = p->m_pos;
    if (p->m_bump > 0) {
        p->m_bump--;
    }
    for (m512::CPlayer *o = lbl_1_bss_A5C.Begin(), *end = lbl_1_bss_A5C.End(); o != end; o = o->next()) {
        if (p != o) {
            HuVecF theirs = o->m_pos;
            HuVecF diff;
            PSVECSubtract(&o->m_pos, &p->m_pos, &diff);
            float dist = PSVECMag(&diff);
            if (!(dist >= 120.0f)) {
                float a = 0.5f;
                float b = 1.0f - a;
                HuVecF pushA, pushB;
                PSVECScale(&diff, &diff, (120.0f - dist) / dist);
                PSVECScale(&diff, &pushA, 1.05f * -a);
                PSVECScale(&diff, &pushB, 1.05f * b);
                PSVECAdd(&pushA, &p->m_pos, &p->m_pos);
                PSVECAdd(&pushB, &o->m_pos, &o->m_pos);
                int v;
                if (b >= 0.5f) {
                    v = 5;
                } else {
                    v = 0;
                }
                o->m_bump = v;
                if ((float)p->m_timer > 30.0f) {
                    p->m_timer = 0;
                }
                if ((float)o->m_timer > 30.0f) {
                    o->m_timer = 0;
                }
                if (p->m_timer == 0 || o->m_timer == 0) {
                    fn_1_76BC(&p->m_pos, 0x6C3);
                }
                p->hit() |= fn_1_C3C8(p);
                o->hit() |= fn_1_C3C8(o);
            }
        }
    }
}

void m512::CPlayer::setMotion(int motion, u8 loop)
{
    s16 id = m_model.getMdlId();
    s16 *p = fn_1_CA88(&m_motIds, motion);
    s16 mot = *p;
    if (m_motion != motion) {
        CharModelAttrReset(m_charNo, 0x40000002);
        u32 attr;
        if (loop == 0) {
            attr = 0x40000001;
        } else {
            attr = 0;
        }
        CharMotionShiftSet(m_charNo, mot, 0.0f, 8.0f, attr);
        Hu3DModelAttrReset(m_mirror, 0x40000002);
        u32 attr2;
        if (loop == 0) {
            attr2 = 0x40000001;
        } else {
            attr2 = 0;
        }
        Hu3DMotionShiftSet(m_mirror, mot, 0.0f, 8.0f, attr2);
        m_motion = motion;
    }
}

inline void m512::CPlayer::setMotionI(int motion, u8 loop)
{
    s16 id = m_model.getMdlId();
    s16 *p = fn_1_CA88(&m_motIds, motion);
    s16 mot = *p;
    if (m_motion != motion) {
        CharModelAttrReset(m_charNo, 0x40000002);
        CharMotionShiftSet(m_charNo, mot, 0.0f, 8.0f, (loop == 0) ? 0x40000001 : 0);
        Hu3DModelAttrReset(m_mirror, 0x40000002);
        Hu3DMotionShiftSet(m_mirror, mot, 0.0f, 8.0f, (loop == 0) ? 0x40000001 : 0);
        m_motion = motion;
    }
}

void m512::CPlayer::proc_A()
{
    setMotionI(0, 0);
    setProc(&CPlayer::proc_B);
}

void m512::CPlayer::proc_B()
{
    m_angle = fn_1_C91C(this);
    fn_1_C0C0(this);
    m_angle += m_turn;
    if (m_angle > 180.0f) {
        m_angle -= 360.0f;
    }
    if (m_angle < -180.0f) {
        m_angle += 360.0f;
    }
    fn_1_B420(this);
    if (fn_1_BE20(this)) {
        if (m_winner) {
            CharMotionSpeedSet(m_charNo, 1.0f);
            Hu3DMotionSpeedSet(m_mirror, 1.0f);
            setMotionI(3, 0);
        } else if (m_pad8) {
            setMotionI(2, 0);
        } else {
            setMotionI(1, 0);
        }
    } else {
        setMotionI(0, 0);
    }
}

static const u32 lbl_1_rodata_274[8] = { 0x6BB, 0x6BC, 0x6BD, 0x6BE, 0x6BF, 0x6C0, 0x6C1, 0x6C2 };

// NONMATCHING: only the placement of the two function-local statics (fps/dt + init flag) differs (bss offsets a68/a70); logic identical
void fn_1_B420(m512::CPlayer *p)
{
    static double fps = 60.0;
    double vx;
    double vy;
    double vz;
    double len;
    float rankMul;
    float gain;
    float newAngle;
    float mult;
    float lateral;
    float lateralAbsA;
    float lateralAbsB;
    char *hookA;
    char *hookB;
    Mtx m;
    Mtx inv;
    HuVecF out;
    HuVecF in;

    vx = fps * p->m_vel.x / 100.0;
    vy = fps * p->m_vel.y / 100.0;
    vz = fps * p->m_vel.z / 100.0;
    len = sqrt(vx * vx + vz * vz);
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = len;
    PSMTXRotRad(m, 'y', 0.017453292f * p->m_angle);
    PSMTXMultVec(m, &in, &out);
    vx = (1.0 / 60.0) * (59.0 * vx + out.x);
    vy = (1.0 / 60.0) * (59.0 * vy + out.y);
    vz = (1.0 / 60.0) * (59.0 * vz + out.z);
    rankMul = 1.0f + 0.1f * (float)p->m_rank;
    gain = 1.0f;
    if (p->m_padNo < 0) {
        float tbl[4] = { 0.43f, 0.7f, 0.9f, 1.0f };
        gain = tbl[p->m_dif];
    }
    in.x = 0.0f;
    in.y = 0.0f;
    in.z = gain * (0.003 * p->m_speed * rankMul);
    newAngle = p->m_angle + 0.05 * p->m_turn;
    if (p->m_angle > 180.0f) {
        p->m_angle -= 360.0f;
    }
    if (p->m_angle < -180.0f) {
        p->m_angle += 360.0f;
    }
    PSMTXRotRad(m, 'y', 0.017453292f * newAngle);
    PSMTXMultVec(m, &in, &out);
    static double dt = 3600.0 / fps;
    vx += dt * out.x;
    vy += dt * out.y;
    vz += dt * out.z;
    mult = 1.0f;
    in.x = vx;
    in.y = vy;
    in.z = vz;
    PSMTXInverse(m, inv);
    PSMTXMultVec(inv, &in, &out);
    if (p->m_hit) {
        if ((float)p->m_timer > 30.0f) {
            p->m_timer = 0;
        }
        mult *= 10.0f;
    }
    if (p->m_speed <= 0.3) {
        mult *= 1.3f;
    }
    if (p->m_out == 1) {
        mult *= 3.0f;
    }
    HuVecF v;
    v.z = out.z - 0.003 * out.z * mult;
    v.x = out.x - 0.008 * out.x * mult;
    v.y = 0.0f;
    lateral = out.x;
    PSMTXMultVec(m, &v, &out);
    p->m_pos.x += 100.0 * (out.x / fps);
    p->m_pos.y += 100.0 * (out.y / fps);
    p->m_pos.z += 100.0 * (out.z / fps);
    p->m_hit = 0;
    HuVecF b;
    HuVecF a;
    hookA = CharModelItemHookGet(p->m_charNo, 8, 2);
    hookB = CharModelItemHookGet(p->m_charNo, 8, 3);
    Hu3DModelObjPosGet((s16)p->m_model, hookA, &a);
    Hu3DModelObjPosGet((s16)p->m_model, hookB, &b);
    if (p->m_velMag > 0.01f) {
        if (a.y < b.y) {
            if (p->m_foot == 1) {
                p->m_foot = 0;
                fn_1_76BC(&p->m_pos, lbl_1_rodata_274[p->m_no * 2 + 1]);
            }
            if (lateral < 0.0f) {
                lateralAbsA = -lateral;
            } else {
                lateralAbsA = lateral;
            }
            if (lateralAbsA > 10.0f && (p->m_score & 1)) {
                new m512::CDust(&a);
            }
        } else {
            if (p->m_foot == 0) {
                p->m_foot = 1;
                fn_1_76BC(&p->m_pos, lbl_1_rodata_274[p->m_no * 2]);
            }
            if (lateral < 0.0f) {
                lateralAbsB = -lateral;
            } else {
                lateralAbsB = lateral;
            }
            if (lateralAbsB > 10.0f && (p->m_score & 1)) {
                new m512::CDust(&b);
            }
        }
    }
}

u8 fn_1_BE20(m512::CPlayer *p)
{
    if (p->m_speed < 0.01f) {
        CharMotionSpeedSet(p->m_charNo, 1.0f);
        Hu3DMotionSpeedSet(p->m_mirror, 1.0f);
        return 0;
    }
    CharMotionSpeedSet(p->m_charNo, 0.75 * (1.5f * p->m_speed));
    Hu3DMotionSpeedSet(p->m_mirror, 0.75 * (1.5f * p->m_speed));
    return 1;
}

float fn_1_BEFC(m512::CPlayer *p, float f)
{
    u8 inA = 0;
    u8 inB = 0;
    float mult = 0.55f;
    switch (p->m_dif) {
    case 1:
        mult = 1.0f;
        break;
    case 2:
        mult = 1.65f;
        break;
    case 3:
        mult = 1.8f;
        break;
    }
    if (p->m_dif > 0) {
        if (p->m_pos.x > -300.0 && p->m_pos.x < 300.0) {
            inA = 1;
        }
        if (p->m_pos.x > 150.0f && p->m_pos.z > 0.0f) {
            inB = 1;
        }
        if (p->m_pos.x < -150.0f && p->m_pos.z < 0.0f) {
            inB = 1;
        }
        if ((p->m_lap > 0 || p->m_flag84 != 0) && inA == 0 && inB != 0) {
            mult *= 2.0f;
        }
    }
    f = f * mult;
    if (f < -1.0f) {
        f = -1.0f;
    }
    if (inA != 0 && inB == 0) {
        f = 0.0f;
    }
    return f;
}

void fn_1_C0C0(m512::CPlayer *p)
{
#ifdef TARGET_PC
    // ORIGINAL BUG: CPU players have m_padNo == -1 and HuPadBtn[-1] is read before the check below
    u32 btn = (p->m_padNo >= 0) ? HuPadBtn[p->m_padNo] : 0;
#else
    u32 btn = HuPadBtn[p->m_padNo];
#endif
    u8 acc = 0;
    int phase = CGameObject::GetGlobalPhase();
    if (phase == 0 || phase == 1) {
        return;
    }
    float steer = 0.0f;
    if (p->m_padNo < 0 || p->m_out == 1 || phase != 2) {
        if (p->m_out == 0) {
            steer = -(p->m_radius - 750.0) / 700.0;
            steer = fn_1_BEFC(p, steer);
            acc = 1;
        } else {
            steer = -(p->m_radius - 750.0) / 700.0;
            steer += 0.5f;
            if (steer < 0.0f) {
                steer *= 2.0f;
            }
            if (steer < -1.0f) {
                steer = -1.0f;
            }
            acc = 1;
        }
    } else {
        steer = 0.017857144f * (float)(s8)HuPadStkX[p->m_padNo];
        if (btn & 0x100) {
            acc = 1;
        }
    }
    p->m_pad8 = 0;
    if (steer < -0.5f) {
        p->m_pad8 = 1;
    }
    if (acc != 0) {
        p->m_speed = 1.0f;
    } else {
        p->m_speed -= 0.15;
        if (p->m_speed < 0.0f) {
            p->m_speed = 0.0f;
        }
    }
    if (p->m_speed > 1.0f) {
        p->m_speed = 1.0f;
    }
    if ((p->m_out == 1 || phase != 2) && p->m_speed > 0.3f) {
        p->m_speed = 0.3f;
    }
    p->m_turn -= 8.0f * steer;
    p->m_turn *= 0.9f;
}

int fn_1_C3C8(m512::CPlayer *p)
{
    double cx;
    double dx;
    double dz;
    double len;
    if (p->m_pos.x > -300.0 && p->m_pos.x < 300.0) {
        if (p->m_pos.z > 0.0f) {
            if (p->m_pos.z > 1450.0f) {
                p->m_pos.z = 1450.0f;
                p->m_radius = 1450.0f;
                return 1;
            }
            if (p->m_pos.z < 750.0f) {
                p->m_pos.z = 750.0f;
                p->m_radius = 750.0f;
                return 1;
            }
        } else {
            if (p->m_pos.z < -1450.0f) {
                p->m_pos.z = -1450.0f;
                p->m_radius = 1450.0f;
                return 1;
            }
            if (p->m_pos.z > -750.0f) {
                p->m_pos.z = -750.0f;
                p->m_radius = 750.0f;
                return 1;
            }
        }
        float z = p->m_pos.z;
        float a;
        if (z < 0.0f) {
            a = -z;
        } else {
            a = z;
        }
        p->m_radius = a;
        return 0;
    }
    cx = 300.0;
    if (p->m_pos.x < 0.0f) {
        cx = -cx;
    }
    dx = p->m_pos.x - cx;
    dz = p->m_pos.z;
    len = sqrt(dx * dx + dz * dz);
    p->m_radius = len;
    if (len < 750.0) {
        p->m_pos.x = cx + 750.0 * (dx / len);
        p->m_pos.z = 750.0 * (dz / len);
        p->m_radius = 750.0f;
        if ((float)p->m_timer > 30.0f) {
            fn_1_76BC(&p->m_pos, 0x6C5);
        }
        return 1;
    }
    if (len > 1450.0) {
        p->m_pos.x = cx + 1450.0 * (dx / len);
        p->m_pos.z = 1450.0 * (dz / len);
        p->m_radius = 1450.0f;
        if ((float)p->m_timer > 30.0f) {
            fn_1_76BC(&p->m_pos, 0x6C4);
        }
        return 1;
    }
    return 0;
}

float fn_1_C91C(m512::CPlayer *p)
{
    float r;
    float cx;
    float dx;
    float dz;
    if (p->m_pos.x > -300.0 && p->m_pos.x < 300.0) {
        if (p->m_pos.z > 0.0f) {
            return 90.0f;
        }
        return -90.0f;
    }
    cx = 300.0f;
    if (p->m_pos.x < 0.0f) {
        cx = -cx;
    }
    dx = p->m_pos.x - cx;
    dz = p->m_pos.z;
    r = 90.0 + 180.0 * (atan2(dx, dz) / 3.141592653589793);
    if (r > 180.0f) {
        r -= 360.0f;
    }
    return r;
}

extern "C" s16 *fn_1_CA88(m512::CVecS16 *vec, int idx)
{
    if ((u32)idx >= vec->m_size) {
        fprintf(&__files[2], "vector::at index out of range");
        abort();
    }
    s16 **pd = &vec->m_data;
    return *pd + idx;
}

void fn_1_CB00(CLinkList<m512::CPlayer> *list, void (*func)(m512::CPlayer *))
{
    fn_1_CB60(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

void fn_1_CB60(m512::CPlayer *begin, CLinkNodeBase *end, void (*func)(m512::CPlayer *))
{
    while ((CLinkNodeBase *)begin != end) {
        func(begin);
        begin = begin->next();
    }
}

// NONMATCHING: the original is a deeply inlined MSL template (every member access goes through an
// inline accessor with stack temporaries); this is the same algorithm written directly.
// vector<s16>::insert (MSL __vector_insert, POD path with memmove/memcpy)
extern "C" void fn_1_CBC0(m512::CVecS16 *vec, s16 *pos, u32 n, s16 *val)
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

// NONMATCHING: same as fn_1_CBC0 (inlined MSL template written directly)
// vector<s16>::reserve
extern "C" void fn_1_CF70(m512::CVecS16 *vec, u32 n)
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

#include "REL/m531Dll.h"

#define _MATH_H
extern "C" {
double sin(double);
double cos(double);
double atan2(double, double);
double fmod(double, double);
#include "game/audio.h"
#include "game/charman.h"
#include "game/pad.h"
#include "game/hsfex.h"
}

// ---- angle helpers (degrees)
float AngleLerp(float from, float to, float rate)
{
    float diff;
    float res;
    diff = (float)fmod((double)(to - from), 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    res = (float)fmod((double)(from + rate * diff), 360.0);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

float AngleDiff(float from, float to)
{
    float diff;
    diff = (float)fmod((double)(to - from), 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    return diff;
}

static inline OMOBJMAN *objmanOf(CFlow *f)
{
    return f->m_objman;
}

// by-value getters: the original returned the vectors through hidden temporaries
static inline HuVecF playerPos(CPlayer *p)
{
    return p->m_pos;
}

static inline HuVecF playerFront(CPlayer *p)
{
    return p->m_front;
}

static const int lbl_1_data_348[4] = { -1, -1, 1, 1 };
static const HuVecF lbl_1_data_358 = { 0.0f, 0.0f, 100.0f };
static const int lbl_1_rodata_4CC[3] = { 0x590008, 0x590009, 0 };
static const int lbl_1_rodata_524[2] = { 0x7A6, 0x7A7 };
static const int lbl_1_rodata_548[4] = { 0x36, 0x2A, 0x1E, 0x18 };
static const int lbl_1_rodata_5A8[2] = { 0x590006, 0x590007 };

// harmless: only the vtable symbol differs (original vtable is in object_setup .data).
CPlayer::CPlayer(CFlow *flow, CClean *clean, CMotionInfo *tbl, int count, s16 playerNo, int idx)
    : CPlayerBase(objmanOf(flow), tbl, count, playerNo, 1)
{
    m_turnVel = 0.0f;
    m_flow = flow;
    m_clean = clean;
    m_timer = 0.0f;
    m_landed = 0;
    m_fall = 0.0f;
    m_turnTarget = 0.0f;
    m_hitCnt = 0;
    m_hit = 0;
    m_idx = idx;
    m_flagF8 = 0;
    m_tick = 0;
    m_score = 1.0f;
    m_thresh = 0.9f;
    m_side = m_idx >> 1;
    m_turnAmt = 0;
    s16 cn = (s16)(int)m_charNo;
    CharModelStepFxSet(cn, 0);
    initHookModel();
    CharEffectLayerSet(4);
    m_front.x = 0.0f;
    m_front.y = 0.0f;
    m_front.z = 0.0f;
    m_offset.x = 0.0f;
    m_offset.y = 0.0f;
    m_offset.z = 0.0f;
    m_sparkle = new CSparkle(0x20, m_pos, m_rot);
    pickTarget();
}

CPlayer::~CPlayer()
{
    delete m_sparkle;
}

void CPlayer::initHookModel()
{
    char *hook;
    s16 c;
    s16 mdl;
    setReqMot(0xB);
    m_item = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_rodata_4CC[m_side], 0x10000000, HEAP_MODEL));
    c = (int)m_charNo;
    hook = CharModelItemHookGet(c, 2, 0);
    mdl = (int)m_model;
    Hu3DModelHookSet(mdl, hook, m_item);
    Hu3DModelAttrSet(m_item, 0x40000002);
}

void CPlayer::createDust()
{
    char *hook;
    s16 c1;
    s16 c2;
    c1 = (int)m_charNo;
    hook = CharModelItemHookGet(c1, 2, 0);
    c2 = (int)m_charNo;
    CharModelHookDustCreate(c2, hook);
}

void CPlayer::on_idle()
{
    float old;
    float half;
    m_timer += 0.016666666666666666;
    if (m_timer > 3.0f) {
        old = m_fall;
        m_fall += 1.0896277777777779;
        half = 0.5f * (old + m_fall);
        m_pos.y -= half;
        if (m_pos.y < 10.0f) {
            m_pos.y = 10.0f;
            if (m_landed == 0) {
                new CDust(*(HuVecF *)&m_pos);
                m_landed = 1;
                s16 no = (int)m_no;
                omVibrate(no, 0x1E, 0xC, 0);
            }
        }
    }
    CPlayerBase::on_idle();
    HuVecF pos = *(HuVecF *)&m_pos;
    HuVecF *pp = &pos;
    s16 c = (int)m_charNo;
    fn_1_D0C4(c, pp);
}

void CPlayer::on_play()
{
    CPlayerBase::on_play();
    CSparkle *sp = m_sparkle;
    sp->setMin(&m_front);
    sp->setMax(&m_rot);
    HuVecF pos = *(HuVecF *)&m_pos;
    HuVecF *pp = &pos;
    s16 c = (int)m_charNo;
    fn_1_D0C4(c, pp);
}

void CPlayer::on_finish()
{
    HuVecF diff;
    HuVecF pos;
    float diffAng;
    float speed;
    float newAng;
    float dist;
    float rad;
    float ang;
    float cur;
    float deg;
    float mag;
    u8 arrived;
    arrived = 0;
    PSVECSubtract((Vec *)&m_unk6C[3], (Vec *)&m_pos, (Vec *)&diff);
    mag = PSVECMag((Vec *)&diff);
    dist = mag;
    deg = (float)(180.0 * (atan2((double)diff.x, (double)diff.z) / 3.141592653589793));
    ang = m_rot.y;
    diffAng = (float)fmod((double)(deg - ang), 360.0);
    if (diffAng < 0.0f) {
        diffAng += 360.0f;
    }
    if (diffAng > 180.0f) {
        diffAng -= 360.0f;
    }
    newAng = (float)fmod((double)(ang + 0.2f * diffAng), 360.0);
    if (newAng < 0.0f) {
        newAng += 360.0f;
    }
    cur = newAng;
    m_rot.y = cur;
    speed = 0.0f;
    if (dist < 50.0f) {
        speed = 2.0f * (1.6666666f * (1.0f - ((50.0f - dist) / 100.0f)));
        if (speed < 2.0f) {
            speed = 2.0f;
        }
    } else {
        speed = 5.0f;
    }
    m_reqMot = 1;
    if (dist < 20.0f) {
        m_pos.x = m_unk6C[3];
        m_pos.y = m_unk6C[4];
        m_pos.z = m_unk6C[5];
        m_rot.y = 0.0f;
        m_reqMot = 0;
        arrived = 1;
    } else {
        rad = (float)((3.141592653589793 * (double)m_rot.y) / 180.0);
        m_pos.x = (double)m_pos.x + (double)speed * sin((double)rad);
        m_pos.z = (double)m_pos.z + (double)speed * cos((double)rad);
    }
    updateXForm(this);
    if (arrived != 0) {
        m_flag55 = 1;
    }
    pos = *(HuVecF *)&m_pos;
    HuVecF *pp = &pos;
    s16 c = (int)m_charNo;
    fn_1_D0C4(c, pp);
}

void CPlayer::on_wait()
{
    static CFlow *s_flow;
    static s8 s_init;
#ifdef TARGET_PC
    s_init = 0; // ORIGINAL BUG: the flow pointer is cached forever
#endif
    if (s_init == 0) {
        s_flow = m_flow;
        s_init = 1;
    }
    CFlowCamera *c3;
    CFlow *f;
    CFlowCamera *c1;
    CFlowCamera *c2;
    float a;
    f = s_flow;
    c1 = f->m_camera;
    c2 = c1;
    c3 = c2;
    a = c3->m_angle;
    m_rot.y = a;
    CPlayerBase::on_wait();
    HuVecF pos = *(HuVecF *)&m_pos;
    HuVecF *pp = &pos;
    s16 c = (int)m_charNo;
    fn_1_D0C4(c, pp);
}

void CPlayer::startPlayObj()
{
    CPlayerBase::startPlayObj();
    m_sparkle->show();
    Hu3DModelAttrReset(m_item, 0x40000002);
    Hu3DModelAttrSet(m_item, 0x40000001);
    s8 pad = m_padNo;
    if (HuPadStkX[pad] == 0 && (s16)m_type == 0) {
        m_dir = lbl_1_data_348[m_idx];
        m_stickX = (float)(m_dir << 7);
        if (m_stickX < 0.0f) {
            m_turnTarget = 2.0f;
        } else if (m_stickX > 0.0f) {
            m_turnTarget = -2.0f;
        }
    } else {
        int dir;
        if ((frand() & 1) == 0) {
            dir = -1;
        } else {
            dir = 1;
        }
        m_dir = dir;
    }
    int se[2] = { 0x7A6, 0x7A7 };
    m_se = HuAudFXPlay(se[m_side]);
}

void CPlayer::startFinishObj()
{
    char *hook;
    s16 c1;
    s16 c2;
    c1 = (int)m_charNo;
    hook = CharModelItemHookGet(c1, 2, 0);
    c2 = (int)m_charNo;
    CharModelHookDustCreate(c2, hook);
    CPlayerBase::startFinishObj();
    delete m_sparkle;
    m_sparkle = NULL;
    HuAudFXStop(m_se);
}

void CPlayer::on_pad()
{
    CPlayerBase::on_pad();
}

void CPlayer::on_com()
{
    static CFlow *s_flow;
    static s8 s_init;
#ifdef TARGET_PC
    s_init = 0; // ORIGINAL BUG: the flow pointer is cached forever
#endif
    if (s_init == 0) {
        s_flow = m_flow;
        s_init = 1;
    }
    HuVecF *cell = &m_cell;
    float *score = &m_score;
    s16 d2;
    s16 d1;
    d1 = (int)m_dif;
    d2 = d1;
    *score = getScore();
    s_flow->setScoreValue(m_side, (int)cell->x, (int)cell->z, *score);
    steer(d2);
    pickTarget();
    m_tick++;
}

void CPlayer::pickTarget()
{
    static CFlow *s_flow;
    static s8 s_init;
    HuVecF *cell;
    int a, b, c, d;
    u8 sel;
    int idx;
    u8 left;
    u8 t1, t2;
    float score;
    if (!(m_score < m_thresh)) {
#ifdef TARGET_PC
        s_init = 0; // ORIGINAL BUG: the flow pointer is cached forever
#endif
        if (s_init == 0) {
            s_flow = m_flow;
            s_init = 1;
        }
        cell = &m_cell;
        idx = m_idx;
        left = 0;
        if (idx != 1 && idx != 2) {
            left = 1;
        }
        if (left != 0) {
            t1 = 1;
        } else {
            t1 = 0;
        }
        sel = t1;
        if (m_flagF8 == 1) {
            if (sel == 1) {
                t2 = 0;
            } else {
                t2 = 1;
            }
            sel = t2;
        }
        score = 1.0f;
        if (sel != 0) {
            for (a = 0; a < 5; a++) {
                for (b = 0; b < 5; b++) {
                    cell->x = (float)b;
                    cell->z = (float)a;
                    score = s_flow->getScoreValue(m_side, (int)cell->x, (int)cell->z);
                    if (score < m_thresh) {
                        return;
                    }
                }
            }
        } else {
            for (c = 4; c >= 0; c--) {
                for (d = 4; d >= 0; d--) {
                    cell->x = (float)d;
                    cell->z = (float)(c + 5);
                    score = s_flow->getScoreValue(m_side, (int)cell->x, (int)cell->z);
                    if (score < m_thresh) {
                        return;
                    }
                }
            }
        }
        m_thresh += 0.05f;
        if (m_thresh > 1.0f) {
            m_flagF8 = 1;
            m_thresh = 1.0f;
        }
    }
}

void CPlayer::pickOtherTarget(int col, int row)
{
    static CFlow *s_flow;
    static s8 s_init;
    HuVecF *cell;
    int a, b, c, d;
    u8 sel;
    int idx;
    u8 left;
    u8 t1, t2;
    float score;
#ifdef TARGET_PC
    s_init = 0; // ORIGINAL BUG: the flow pointer is cached forever
#endif
    if (s_init == 0) {
        s_flow = m_flow;
        s_init = 1;
    }
    cell = &m_cell;
    idx = m_idx;
    left = 0;
    if (idx != 1 && idx != 2) {
        left = 1;
    }
    if (left != 0) {
        t1 = 1;
    } else {
        t1 = 0;
    }
    sel = t1;
    if (m_flagF8 == 1) {
        if (sel == 1) {
            t2 = 0;
        } else {
            t2 = 1;
        }
        sel = t2;
    }
    score = 1.0f;
    if (sel != 0) {
        for (a = 4; a >= 0; a--) {
            if (a == row) {
                continue;
            }
            for (b = 4; b >= 0; b--) {
                if (b == col) {
                    continue;
                }
                cell->x = (float)b;
                cell->z = (float)a;
                score = s_flow->getScoreValue(m_side, (int)cell->x, (int)cell->z);
                if (score < m_thresh) {
                    return;
                }
            }
        }
    } else {
        for (c = 0; c < 5; c++) {
            if ((c + 5) == row) {
                continue;
            }
            for (d = 0; d < 5; d++) {
                if (d == col) {
                    continue;
                }
                cell->x = (float)d;
                cell->z = (float)(c + 5);
                score = s_flow->getScoreValue(m_side, (int)cell->x, (int)cell->z);
                if (score < m_thresh) {
                    return;
                }
            }
        }
    }
}

float CPlayer::getScore()
{
    HuVecF a;
    HuVecF b;
    float res;
    float ofs;
    HuVecF *aim;
    HuVecF *cell;
    int idx;
    cell = &m_cell;
    aim = &m_aimPos;
    res = 0.0f;
    idx = m_idx;
    if ((idx >> 1) == 0) {
        ofs = 615.0f;
    } else {
        ofs = -95.0f;
    }
    a.x = 100.0f * cell->x - ofs;
    a.y = 0.0f;
    a.z = -230.0f + 100.0f * cell->z;
    b.x = 100.0f + a.x;
    b.y = 0.0f;
    b.z = 100.0f + a.z;
    res = m_clean->getAreaRatio(&a, &b);
    aim->x = a.x + 0.5f * (b.x - a.x);
    aim->y = 0.0f;
    aim->z = a.z + 0.5f * (b.z - a.z);
    return res;
}

void CPlayer::steer(int dif)
{
    HuVecF diff;
    float a;
    float ang;
    float dist;
    float ad;
    float t;
    float ry;
    float deg;
    float mag;
    PSVECSubtract((Vec *)&m_aimPos, (Vec *)&m_pos, (Vec *)&diff);
    mag = PSVECMag((Vec *)&diff);
    dist = mag;
    deg = (float)(180.0 * (atan2((double)diff.x, (double)diff.z) / 3.141592653589793));
    ry = m_rot.y;
    a = (float)fmod((double)(deg - ry), 360.0);
    if (a < 0.0f) {
        a += 360.0f;
    }
    if (a > 180.0f) {
        a -= 360.0f;
    }
    t = a;
    ang = t;
    if (m_hit != 0) {
        int dir;
        if ((ang - m_rot.y) > 0.0f) {
            dir = 1;
        } else {
            dir = -1;
        }
        m_dir = dir;
        m_stickX = (float)(m_dir << 7);
        return;
    }
    if (dist < 100.0f) {
        if (dist < 50.0f) {
            pickOtherTarget((int)m_cell.x, (int)m_cell.z);
        }
    } else if (m_tick > m_turnAmt) {
        int dir;
        m_tick = 0;
        if (ang < 0.0f) {
            ad = -ang;
        } else {
            ad = ang;
        }
        m_turnAmt = (int)ad;
        if (ang < 0.0f) {
            dir = 1;
        } else {
            dir = -1;
        }
        m_dir = dir;
        switch (dif) {
        case 0:
        case 1:
            if (m_turnAmt < lbl_1_rodata_548[dif]) {
                m_turnAmt = lbl_1_rodata_548[dif];
            }
            break;
        case 2:
        case 3:
            if (dist > 150.0f && m_turnAmt < lbl_1_rodata_548[dif]) {
                m_turnAmt = lbl_1_rodata_548[dif];
            }
            break;
        }
    }
    m_stickX = (float)(m_dir << 7);
}

void CPlayer::on_post()
{
    Mtx mtx;
    float rad;
    if ((u8)m_finished == 0) {
        if (m_stickX < 0.0f) {
            m_turnTarget = 2.0f;
        } else if (m_stickX > 0.0f) {
            m_turnTarget = -2.0f;
        }
        m_turnVel = m_turnVel + ((m_turnTarget - m_turnVel) / 30.0f);
        if (m_turnTarget != 0.0f) {
            m_rot.y = m_rot.y + m_turnVel;
            rad = (float)((3.141592653589793 * (double)m_rot.y) / 180.0);
            m_pos.x = (double)m_pos.x + 0.5 * (1.6666666269302368 * sin((double)rad));
            m_pos.z = (double)m_pos.z + 0.5 * (1.6666666269302368 * cos((double)rad));
            m_reqMot = 0xA;
        } else {
            m_reqMot = 0xB;
        }
        if (m_rot.y >= 360.0f) {
            m_rot.y = m_rot.y - 360.0f;
        }
        if (m_rot.y < 0.0f) {
            m_rot.y += 360.0f;
        }
        PSMTXRotRad(mtx, 'y', m_rot.y * 0.017453292f);
        PSMTXMultVecSR(mtx, (Vec *)&lbl_1_data_358, (Vec *)&m_offset);
        PSVECAdd((Vec *)&m_pos, (Vec *)&m_offset, (Vec *)&m_front);
        collide();
        clampArea();
        PSVECAdd((Vec *)&m_pos, (Vec *)&m_offset, (Vec *)&m_front);
    }
}

void CPlayer::clampArea()
{
    HuVecF pos = *(HuVecF *)&m_pos;
    HuVecF a = *(HuVecF *)&m_pos;
    HuVecF b = *(HuVecF *)&m_front;
    int t;
    int right;
    float ov;
    if (m_idx < 2) {
        t = 0;
    } else {
        t = 1;
    }
    right = t;
    if (right == 0) {
        a.x += 555.0f;
        b.x += 555.0f;
    } else {
        a.x += -95.0f;
        b.x += -95.0f;
    }
    a.z += 252.0f;
    b.z += 252.0f;
    if ((a.x - 60.000004f) < 0.0f) {
        ov = a.x - 60.000004f;
        pos.x -= ov;
    }
    if ((60.000004f + a.x) > 460.0f) {
        ov = (60.000004f + a.x) - 460.0f;
        pos.x -= ov;
    }
    if ((a.z - 60.000004f) < 0.0f) {
        ov = a.z - 60.000004f;
        pos.z -= ov;
    }
    if ((60.000004f + a.z) > 876.0f) {
        ov = (60.000004f + a.z) - 876.0f;
        pos.z -= ov;
    }
    if ((b.x - 50.0f) < 0.0f) {
        ov = b.x - 50.0f;
        pos.x -= ov;
    }
    if ((50.0f + b.x) > 460.0f) {
        ov = (50.0f + b.x) - 460.0f;
        pos.x -= ov;
    }
    if ((b.z - 50.0f) < 0.0f) {
        ov = b.z - 50.0f;
        pos.z -= ov;
    }
    if ((50.0f + b.z) > 876.0f) {
        ov = (50.0f + b.z) - 876.0f;
        pos.z -= ov;
    }
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_pos.z = pos.z;
}

void CPlayer::collide()
{
    static CFlow *s_flow;
    static s8 s_init;
    HuVecF *pos = &m_pos;
    HuVecF front = *(HuVecF *)&m_front;
    HuVecF hitPos;
    HuVecF diff;
    HuVecF half1;
    HuVecF half2;
    CPlayer *partner;
    float dist;
    float m1, m2, m3;
    u32 idx;
    int i;
    int target;
    CPlayer *c1, *c2, *c3;
    int pi;
    CFlow *fl;
#ifdef TARGET_PC
    s_init = 0; // ORIGINAL BUG: the flow pointer is cached forever
#endif
    if (s_init == 0) {
        s_flow = m_flow;
        s_init = 1;
    }
    idx = m_idx;
    target = (int)((idx & 1) ^ 1) + (((int)idx / 2) * 2);
    for (i = 0; i < 4; i++) {
        fl = s_flow;
        c1 = fl->m_player[i];
        c2 = c1;
        partner = c2;
        pi = partner->m_idx;
        if (target == pi) {
            break;
        }
    }
    HuVecF other = playerPos(partner);
    m_hit = 0;
    PSVECSubtract((Vec *)pos, (Vec *)&other, (Vec *)&diff);
    m1 = PSVECMag((Vec *)&diff);
    dist = m1;
    if (dist < 120.00001f) {
        PSVECScale((Vec *)&diff, (Vec *)&diff, (120.00001f - dist) / dist);
        PSVECScale((Vec *)&diff, (Vec *)&half1, -0.5f);
        PSVECScale((Vec *)&diff, (Vec *)&half2, 0.5f);
        PSVECAdd((Vec *)&half1, (Vec *)&other, (Vec *)&other);
        PSVECAdd((Vec *)&half2, (Vec *)pos, (Vec *)pos);
        partner->m_pos.x = other.x;
        partner->m_pos.y = other.y;
        partner->m_pos.z = other.z;
        m_hit = 1;
    }
    hitPos = playerFront(partner);
    PSVECSubtract((Vec *)pos, (Vec *)&hitPos, (Vec *)&diff);
    m2 = PSVECMag((Vec *)&diff);
    dist = m2;
    if (dist < 120.00001f) {
        PSVECScale((Vec *)&diff, (Vec *)&diff, (120.00001f - dist) / dist);
        PSVECScale((Vec *)&diff, (Vec *)&half1, -0.5f);
        PSVECScale((Vec *)&diff, (Vec *)&half2, 0.5f);
        PSVECAdd((Vec *)&half1, (Vec *)&other, (Vec *)&other);
        PSVECAdd((Vec *)&half2, (Vec *)pos, (Vec *)pos);
        partner->m_pos.x = other.x;
        partner->m_pos.y = other.y;
        partner->m_pos.z = other.z;
        m_hit = 1;
    }
    hitPos = playerFront(partner);
    PSVECSubtract((Vec *)&front, (Vec *)&hitPos, (Vec *)&diff);
    m3 = PSVECMag((Vec *)&diff);
    dist = m3;
    if (dist < 100.0f) {
        HuVecF mid = diff;
        PSVECScale((Vec *)&mid, (Vec *)&mid, -0.5f);
        PSVECAdd((Vec *)&front, (Vec *)&mid, (Vec *)&mid);
        PSVECScale((Vec *)&diff, (Vec *)&diff, (100.0f - dist) / dist);
        PSVECScale((Vec *)&diff, (Vec *)&half1, -0.5f);
        PSVECScale((Vec *)&diff, (Vec *)&half2, 0.5f);
        PSVECAdd((Vec *)&half1, (Vec *)&other, (Vec *)&other);
        PSVECAdd((Vec *)&half2, (Vec *)pos, (Vec *)pos);
        partner->m_pos.x = other.x;
        partner->m_pos.y = other.y;
        partner->m_pos.z = other.z;
        if ((m_hitCnt & 0x1F) == 0) {
            CharEffectHitCreate(1, (HuVecF *)&mid, (HuVecF *)&m_rot);
        }
        m_hitCnt++;
        s16 no = (int)m_no;
        omVibrate(no, 1, 6, 6);
        m_hit = 1;
        return;
    }
    m_hitCnt = 0;
}

CPlayerIntro::CPlayerIntro(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum)
    : CPlayerModel(objman, tbl, count, dataNum)
{
    int i;
    CObjStar *s;
    m_tick = 0;
    m_vel = 20.0f;
    m_hit = 0;
    HuVecF pos[2] = { { -325.0f, 0.0f, -100.0f }, { 325.0f, 0.0f, -100.0f } };
    for (i = 0; i < 2; i++) {
        m_star[i] = new CObjStar(objman, lbl_1_rodata_5A8[i], i);
        s = m_star[i];
        s->m_pos.x = pos[i].x;
        s->m_pos.y = pos[i].y;
        s->m_pos.z = pos[i].z;
    }
    HuAudFXPlay(0x7A2);
}

CPlayerModel::~CPlayerModel()
{
}

CPlayerIntro::~CPlayerIntro()
{
    int i;
    for (i = 0; i < 2; i++) {
        delete m_star[i];
    }
}

void CPlayerIntro::on_play()
{
    int i;
    m_rot.y = 90.0f;
    m_tick++;
    if ((float)m_tick < 72.0f) {
        m_reqMot = 1;
        m_pos.x += 5.0f;
    } else {
        m_reqMot = 2;
        m_pos.x += 11.666667f;
        if (m_hit == 0) {
            s16 m1 = (s16)(int)m_model;
            Hu3DMotionSpeedSet(m1, 2.0f);
        } else {
            s16 m2 = (s16)(int)m_model;
            Hu3DMotionSpeedSet(m2, 0.5f);
        }
    }
    if (m_pos.x > -340.0f && m_pos.x < -300.0f) {
        for (i = 0; i < 2; i++) {
            m_star[i]->start();
        }
    }
    if (m_pos.x > -200.0f && m_pos.x < 300.0f) {
        if (m_pos.x < 0.0f) {
            m_vel = m_vel + (-m_vel / 6.0f);
            m_pos.y = m_pos.y + m_vel;
        } else {
            m_vel = m_vel + ((20.0f - m_vel) / 6.0f);
            m_pos.y = m_pos.y + -m_vel;
        }
        if (m_hit == 0) {
            CharEffectShoeHitCreate(1, (Vec *)&m_pos, (Vec *)&m_rot);
            m_hit = 1;
        }
    }
    updateXForm(this);
}

void CPlayerModel::on_play()
{
}

// TODO: purpose of this initializer is not clear (three ints, 0x78 0xD2 0xD2)
struct CPlayerColor {
    int a, b, c;
    CPlayerColor(int x, int y, int z)
    {
        a = x;
        b = y;
        c = z;
    }
};
// harmless: the original keeps these in separate bss slots (2c/30); only the bss symbol differs.
static CPlayerColor lbl_1_bss_28(0x78, 0xD2, 0xD2);

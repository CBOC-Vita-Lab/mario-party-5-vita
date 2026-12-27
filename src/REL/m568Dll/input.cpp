#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
#include "game/pad.h"
#include "game/gamework.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll.h"
#include "REL/m517Dll/random.h"

using namespace m568;

// NONMATCHING (several functions, logic verified against the asm): the original's inlined list iterators/float helpers
// keep extra copies in registers and on the stack (findMarkerAhead, findSoloTube, read(), evade, resetTimers, ...).
// fn_1_67BC/6678/6704/67E4/6954 are out-of-line copies of helpers that fn_1_69E0 inlines. dodge() (fn_1_7500) is unused.

MG_SPEC CStage *CSingleton<CStage>::ms_pointer MG_SPEC_INIT;        // bss 9F0
MG_SPEC CMarkerList *CASet<CMarkerList>::sm_ptr MG_SPEC_INIT;       // bss 9F4
MG_SPEC CTubeList *CASet<CTubeList>::sm_ptr MG_SPEC_INIT;           // bss 9F8

// ---------------------------------------------------------------- CInput

void CInput::poll(CTube *tube)
{
    m_state.m_btnB = 0;
    m_state.m_btnA = 0;
    m_state.m_stick = 0.0f;
    read(&m_state, tube);
}

CInputPad::CInputPad(int slot)
{
    m_slot = slot;
    m_pad = GwPlayerConf[slot].padNo;
}

CInput::~CInput()
{
}

void CInputPad::read(CInputState *out, CTube *tube)
{
    out->m_stick = 0.017857144f * HuPadStkX[m_pad];
    int btn = HuPadBtn[m_pad];
    out->m_btnA = (btn & 0x100) != 0;
    out->m_btnB = (btn & 0x200) != 0;
}

CInputRunner::CInputRunner()
{
}

// ---------------------------------------------------------------- CPU helpers

// direction bits for the 8 compass directions (1 = press A, 2 = press B, 4 = left, 8 = right)
static const u8 lbl_1_rodata_C8[8] = { 1, 9, 8, 10, 2, 6, 4, 5 };

static int lbl_1_data_264 = 800; static bool findMarkerAhead(HuVecF *out, HuVecF *pos)
{
    CMarkerList *markers = CASet<CMarkerList>::GetPtr();
    CMarker *begin;
    CMarker *end;
    end = markers->End();
    begin = markers->Begin();
    for (; begin != end; begin = begin->next()) {
        if (!begin->isPlayed()) {
            HuVecF *mp = begin->getPos();
            out->x = mp->x;
            out->y = mp->y;
            out->z = mp->z;
            float dz = pos->z - out->z;
            if (dz < 500.0f && dz > -200.0f) {
                float dx = pos->x - out->x;
                float adx;
                if (dx < 0.0f) {
                    adx = -dx;
                } else {
                    adx = dx;
                }
                if (adx < 200.0f) {
                    return true;
                }
            }
        }
    }
    return false;
}

static CTube *findSoloTube()
{
    CTubeList *tubes = CASet<CTubeList>::GetPtr();
    CTube *begin;
    CTube *end;
    end = tubes->End();
    begin = tubes->Begin();
    for (; begin != end; begin = begin->next()) {
        if (begin->isSolo()) {
            return begin;
        }
    }
    return NULL;
}

// which sides of the visible area (-1..1) the point is beyond by 0.5: 1 = z<-0.5, 2 = z>0.5, 4 = x<-0.5, 8 = x>0.5
static int getSideMask(HuVecF *p)
{
    int mask = 0;
    if (p->z < -0.5f) {
        mask |= 1;
    }
    if (p->z > 0.5f) {
        mask |= 2;
    }
    if (p->x < -0.5f) {
        mask |= 4;
    }
    if (p->x > 0.5f) {
        mask |= 8;
    }
    return mask;
}

static int getDirIndex(float x, float z)
{
    double angle = atan2(x, -z);
    if (angle < 0.0) {
        angle += 6.283185307179586;
    }
    angle += 0.39269908169872414;
    int dir = (int)(8.0 * angle / 6.283185307179586) & 7;
    return dir;
}

static bool isDirBlocked(int mask, int dir)
{
    dir &= 7;
    return (lbl_1_rodata_C8[dir] & mask) != 0;
}

static int pickDir(int mask, float x, float z)
{
    int dir = getDirIndex(x, z);
    int d = dir + 4;
    if (isDirBlocked(mask, d)) {
        for (int i = 0; i < 3; i++) {
            d = (dir + 4) - i;
            if (!isDirBlocked(mask, d)) {
                break;
            }
            d = dir + i;
            d += 4;
            if (!isDirBlocked(mask, d)) {
                break;
            }
        }
    }
    d &= 7;
    return lbl_1_rodata_C8[d];
}

// flee: A when the threat is ahead (z<0), else B; steer away sideways
static void steerAway(HuVecF *v, CInputState *out)
{
    if (v->z < 0.0f) {
        out->m_btnA = 1;
    } else {
        out->m_btnB = 1;
    }
    int side;
    if (v->x < 0.0f) {
        side = -1;
    } else {
        side = 1;
    }
    out->m_stick = (float)side;
}

void CInputRunner::read(CInputState *out, CTube *tube)
{
    HuVecF *pos = tube->getPos();
    if (!avoidMarker(out, tube)) {
        CTube *solo = findSoloTube();
        if (solo != NULL) {
            HuVecF local;
            float radius = tube->m_radius;
            toStageUnit(&local, pos, radius);
            HuVecF *sp = solo->getPos();
            float dz = sp->z - pos->z;
            float dx = sp->x - pos->x;
            if ((dz * dz) + (dx * dx) < (float)(lbl_1_data_264 * lbl_1_data_264)) {
                HuVecF *vel = solo->getVel();
                int mask = getSideMask(&local);
                int bits = pickDir(mask, dx, dz);
                if ((bits & 1) != 0) {
                    out->m_btnA = 1;
                }
                if ((bits & 2) != 0) {
                    out->m_btnB = 1;
                }
                if ((bits & 4) != 0) {
                    out->m_stick = -1.0f;
                }
                if ((bits & 8) != 0) {
                    out->m_stick = 1.0f;
                }
                if (bits != 0) {
                    return;
                }
            }
            evade(out, tube, solo);
        }
    }
}

// steer around the next marker; true if one is close
bool CInputRunner::avoidMarker(CInputState *out, CTube *tube)
{
    HuVecF mpos;
    HuVecF *pos = &tube->m_pos;
    if (!findMarkerAhead(&mpos, pos)) {
        return false;
    }
    if (mpos.x < -400.0f) {
        out->m_stick = 1.0f;
        return true;
    }
    if (mpos.x > 400.0f) {
        out->m_stick = -1.0f;
        return true;
    }
    if (mpos.x < pos->x) {
        out->m_stick = 1.0f;
    } else {
        out->m_stick = -1.0f;
    }
    return true;
}

static float absF(float v)
{
    float r;
    if (v < 0.0f) {
        r = -v;
    } else {
        r = v;
    }
    return r;
}

// keep the distance to the solo tube
void CInputRunner::evade(CInputState *out, CTube *tube, CTube *solo)
{
    HuVecF *pos = &tube->m_pos;
    float radius = tube->m_radius;
    HuVecF local;
    toStageUnit(&local, pos, radius);
    HuVecF *sp = &solo->m_pos;
    float sx = sp->x - pos->x;
    float sz = sp->z - pos->z;
    float skill = m_skill;
    float limit = 450.0f + (100.0f * skill);
    float dx = pos->x - sp->x;
    float adx;
    if (dx < 0.0f) {
        adx = -dx;
    } else {
        adx = dx;
    }
    if (adx < limit) {
        float d = pos->x - sp->x;
        float c;
        if (d < -1.0f) {
            c = -1.0f;
        } else if (d > 1.0f) {
            c = 1.0f;
        } else {
            c = d;
        }
        out->m_stick = c;
    }
    if (local.z > -0.5f && local.z < 0.5f) {
        if (sz > 0.0f) {
            out->m_btnA = 1;
        } else {
            out->m_btnB = 1;
        }
    } else {
        if (absF(sp->z - pos->z) < 200.0f) {
            if (local.z < 0.0f) {
                out->m_btnB = 1;
            } else {
                out->m_btnA = 1;
            }
        }
    }
    if (local.x > -0.5f && local.x < 0.5f) {
        int side;
        if (sx > 0.0f) {
            side = -1;
        } else {
            side = 1;
        }
        out->m_stick = (float)side;
        return;
    }
    if (absF(sp->x - pos->x) < 200.0f) {
        int side;
        if (local.x > 0.0f) {
            side = -1;
        } else {
            side = 1;
        }
        out->m_stick = (float)side;
    }
}

// NONMATCHING: unused function; stack layout of the locals differs (vel is a copy-initialised Vec in the original)
void CInputRunner::dodge(CInputState *out, CTube *a, CTube *b)
{
    HuVecF d;
    HuVecF up;
    HuVecF cross;
    VECSubtract(a->getPos(), b->getPos(), &d);
    d.y = 0.0f;
    HuVecF *bv = &b->m_vel;
    HuVecF vel = *bv;
    vel.y = 0.0f;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    out->m_btnA = 1;
    VECCrossProduct(&d, &up, &cross);
    if (cross.z < 0.0f) {
        out->m_btnA = 1;
    } else {
        out->m_btnB = 1;
    }
    int side;
    if (cross.x < 0.0f) {
        side = -1;
    } else {
        side = 1;
    }
    out->m_stick = (float)side;
}

// ---------------------------------------------------------------- CInputChaser (CPU for the solo tube)

CInputChaser::CInputChaser()
{
    m_retarget = 0;
    m_nearest = 0;
    m_target = NULL;
    resetTimers();
}

void CInputChaser::read(CInputState *out, CTube *tube)
{
    HuVecF *pos = tube->getPos();
    CTube *target = findTarget(pos);
    if (target != NULL) {
        float c;
        float dx;
        float dz;
        float radius;
        HuVecF local;
        HuVecF *tp = target->getPos();
        radius = tube->m_radius;
        toStageUnit(&local, pos, radius);
        dx = tp->x - pos->x;
        if (dx < -1.0f) {
            c = -1.0f;
        } else if (dx > 1.0f) {
            c = 1.0f;
        } else {
            c = dx;
        }
        out->m_stick = c;
        dz = tp->z - pos->z;
        if (local.z > -0.8 && local.z < 0.8) {
            if (dz < 0.0f) {
                out->m_btnA = 1;
                return;
            }
            out->m_btnB = 1;
        }
    }
}

static float secToFrames(float s)
{
    return 60.0f * s;
}

void CInputChaser::resetTimers()
{
    int a = (int)(30.0f + secToFrames(getSkill() * CRandom::frandom(4.0f, 10.0f)));
    m_retarget = a;
    int b = (int)secToFrames((1.0f - getSkill()) * CRandom::frandom(2.0f, 4.0f));
    m_nearest = b;
}

CTube *CInputChaser::findTarget(HuVecF *pos)
{
    if (m_target == NULL || (m_target != NULL && m_target->isDead())) {
        m_target = nearestTube(pos);
        return m_target;
    }
    bool expired = false;
    if (m_retarget > 0) {
        if (--m_retarget == 0) {
            expired = true;
        }
    }
    if (expired) {
        resetTimers();
    }
    bool pick = false;
    if (m_nearest > 0) {
        if (--m_nearest == 0) {
            pick = true;
        }
    }
    if (pick) {
        m_target = nearestTube(pos);
        return m_target;
    }
    if (m_nearest > 0) {
        CTubeList *tubes = CASet<CTubeList>::GetPtr();
        int skip = (++m_rot >> 8) & 3;
        CTube *begin;
        CTube *end;
        end = tubes->End();
        begin = tubes->Begin();
        for (; begin != end; begin = begin->next()) {
            skip--;
            if (skip < 0 && !begin->isSolo() && !begin->isDead()) {
                return begin;
            }
        }
    }
    return m_target;
}

CTube *CInputChaser::nearestTube(HuVecF *pos)
{
    CTubeList *tubes = CASet<CTubeList>::GetPtr();
    CTube *best;
    float bestDist;
    CTube *begin;
    CTube *end;
    end = tubes->End();
    begin = tubes->Begin();
    best = NULL;
    bestDist = -1.0f;
    for (; begin != end; begin = begin->next()) {
        if (!begin->isSolo() && !begin->isDead()) {
            float d = begin->distSq(pos);
            if (bestDist > d || bestDist < 0.0f) {
                bestDist = d;
                best = begin;
            }
        }
    }
    return best;
}

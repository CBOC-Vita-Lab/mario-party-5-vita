#include <math.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/gamework.h"
#include "game/pad.h"
extern "C" {
#include "game/frand.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m517Dll/gameobj.h"
#include "REL/m517Dll/effect.h"
#include "REL/m517Dll/player.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/input.h"

// bss A08 belongs to this unit
template <>
MG_SPEC CSet<m517::CPlayer> *CSet<m517::CPlayer>::sm_ptr MG_SPEC_INIT;

static const HuVecF lbl_1_rodata_F0 = { 0.0f, 0.0f, 0.0f };
static float lbl_1_data_284[4] = { 100.0f, 150.0f, 250.0f, 300.0f };
static float lbl_1_data_2C4[4] = { 0.7f, 0.8f, 0.9f, 1.0f };
static float lbl_1_data_2D4[5] = { 10.0f, 8.0f, 3.0f, 2.0f, 3.0f };
static float lbl_1_data_2E8[4] = { 0.3f, 0.4f, 0.4f, 0.5f };

// min/max helpers: every inline level leaves its result in a stack temporary
static inline HuVecF *vptr(HuVecF *p)
{
    return p;
}

static inline float magOf(HuVecF *v)
{
    return VECMag(v);
}

static inline float maxf0(float a, float b)
{
    float r;
    if(a > b) {
        r = a;
    } else {
        r = b;
    }
    return r;
}

static inline float maxf1(float a, float b)
{
    float r = maxf0(a, b);
    return r;
}

static inline float maxf2(float a, float b)
{
    float r = maxf1(a, b);
    return r;
}

static inline float minf0(float a, float b)
{
    float r;
    if(a < b) {
        r = a;
    } else {
        r = b;
    }
    return r;
}

static inline float minf1(float a, float b)
{
    float r = minf0(a, b);
    return r;
}

static inline float minf2(float a, float b)
{
    float r = minf1(a, b);
    return r;
}

CInput::CInput()
{
    m_vec.x = 0.0f;
    m_vec.y = 0.0f;
    m_vec.z = 0.0f;
    m_level = 0;
}

void CInput::poll()
{
    m_vec.x = 0.0f;
    m_vec.y = 0.0f;
    update(&m_vec);
}

CInputPad::CInputPad(int idx)
{
    m_idx = idx;
    m_padNo = GwPlayerConf[idx].padNo;
}

void CInputPad::update(HuVecF *out)
{
    int pad = m_padNo;
    double x = 0.017857144f * (float)HuPadStkX[pad];
    double y = 0.017857144f * (float)HuPadStkY[pad];
    double len;
    x = sin(M_PI * x / 2.0);
    y = sin((M_PI * y) / -2.0);
    len = sqrt(x * x + y * y);
    if(len > 1.0) {
        double inv = 1.0 / len;
        x *= inv;
        y *= inv;
        len = 1.0;
    }
    out->x = x;
    out->y = y;
    out->z = len;
}

CInputAI::CInputAI(int target, int level)
{
    m_target = target;
    m_time = 0.0f;
    m_active = 1;
    m_level = level;
    m_move.x = 0.0f;
    m_move.y = 0.0f;
    m_move.z = 0.0f;
    m_targetDir.x = 0.0f;
    m_targetDir.y = 0.0f;
    m_targetDir.z = 0.0f;
    m_goal.x = 0.0f;
    m_goal.y = 0.0f;
    m_goal.z = 0.0f;
    m_goalSmooth.x = 0.0f;
    m_goalSmooth.y = 0.0f;
    m_goalSmooth.z = 0.0f;
}

CInputAI::~CInputAI()
{
}

void CInputAI::update(HuVecF *out)
{
    HuVecF delta;
    scanPlayers();
    VECSubtract(&m_targetPos, &m_selfPos, &delta);
    float dist = magOf(&delta);
    if(!(magOf(&m_targetDir) <= 0.0f)) {
        m_active = calcTarget(dist);
        float rate = 0.02f;
        if(m_active == 0) {
            m_move.y = m_move.y + (-out->z * rate);
        } else {
            m_move.y = 1.0f;
        }
        m_goalSmooth.x = m_goalSmooth.x + ((m_goal.x - m_goalSmooth.x) / 54.0f);
        m_goalSmooth.y = m_goalSmooth.y + ((m_goal.y - m_goalSmooth.y) / 54.0f);
        m_goalSmooth.z = m_goalSmooth.z + ((m_goal.z - m_goalSmooth.z) / 54.0f);
        VECSubtract(&m_goalSmooth, &m_selfPos, &delta);
        if(magOf(&delta) > 100.0f) {
            VECNormalize(&delta, &delta);
            float mv = m_move.y;
            VECScale(&delta, &delta, mv);
            m_move.x = delta.x;
            m_move.z = delta.z;
        }
        out->x = m_move.x;
        out->y = m_move.z;
        out->z = m_move.y;
        m_time += 0.016666666666666666;
    }
}

// NONMATCHING: STRUCT OK. GPR layout: orig keeps `level` in r25 (one register below ours) and the bool arg copy in r28
bool CInputAI::calcTarget(float dist)
{
    m517::CStage *stage = CSingleton<m517::CStage>::GetSingletonPtr();
    float radius = stage->getRadius();
    int level = m_level;
    float limit = radius - lbl_1_data_284[level];
    HuVecF self = m_selfPos;
    HuVecF target = m_targetPos;
    int zone = 0;
    float targetLen;
    float selfLen = VECMag(&self);
    if(selfLen > limit) {
        zone |= 1;
    }
    float targetPosLen = VECMag(&target);
    if(targetPosLen > limit) {
        zone |= 2;
    }
    float jitterA = 100.0f * (3.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
    float jitterB = 10.0f * (0.000015258789f * (float)(frand() & 0xFFFF));
    if(dist > 500.0f) {
        return false;
    }
    if(m_targetSpeed < 0.05) {
        return false;
    }
    targetLen = magOf(&m_targetPos);
    switch(zone) {
        case 0:
            m_goal = calcCircle(700.0f + jitterA, 90.0f + jitterB, true);
            break;
        case 1:
            m_goal = calcCircle(600.0f + jitterA, 90.0f + jitterB, true);
            break;
        case 2:
            m_goal = calcFlee(700.0f + jitterA);
            break;
        case 3:
            if(targetLen < 300.0f) {
                bool near;
                if(dist > 400.0f) {
                    near = true;
                } else {
                    near = false;
                }
                bool useDir = near;
                m_goal = calcCircle(600.0f + jitterA, 130.0f + jitterB, useDir);
            } else {
                m_goal = calcFlee(700.0f + jitterA);
            }
            break;
    }
    return true;
}

HuVecF CInputAI::calcCircle(float dist, float angle, bool useDir)
{
    HuVecF self = m_selfPos;
    HuVecF target = m_targetPos;
    HuVecF dir = m_targetDir;
    HuVecF res;
    HuVecF d;
    Mtx rot;
    if(useDir != 1) {
        VECSubtract(&self, &target, &d);
        VECNormalize(&d, &d);
    } else {
        d = dir;
        VECNormalize(&d, &d);
    }
    HuVecF p = d;
    PSMTXRotRad(rot, 'Y', 0.017453292f * angle);
    PSMTXMultVecSR(rot, &p, &p);
    VECScale(&p, &p, dist);
    VECAdd(&p, &m_targetPos, &p);
    res = p;
    HuVecF segDir = m_targetDir;
    HuVecF segA = m_targetPos;
    VECNormalize(&segDir, &segDir);
    VECScale(&segDir, &segDir, dist);
    VECAdd(&segA, &segDir, &segA);
    bool hit1 = segIntersect(&m_selfPos, &p, &m_targetPos, &segA);
    segDir = m_targetDir;
    segA = m_targetPos;
    VECNormalize(&segDir, &segDir);
    VECScale(&segDir, &segDir, -dist);
    VECAdd(&segA, &segDir, &segA);
    bool hit2 = segIntersect(&m_selfPos, &p, &m_targetPos, &segA);
    if(hit1 || hit2) {
        p = d;
        PSMTXRotRad(rot, 'Y', 0.017453292f * (180.0f + angle));
        PSMTXMultVecSR(rot, &p, &p);
        VECScale(&p, &p, dist);
        VECAdd(&p, &m_targetPos, &p);
        res = p;
    }
    return res;
}

HuVecF CInputAI::calcFlee(float dist)
{
    HuVecF v = m_targetPos;
    VECNormalize(&v, &v);
    VECScale(&v, &v, -dist);
    return v;
}

float CInputAI::orient(HuVecF a, HuVecF b, HuVecF c)
{
    float cross = c.x * (a.z - b.z) + (a.x * (b.z - c.z) + b.x * (c.z - a.z));
    if(cross > 0.0f) {
        return 1.0f;
    }
    if(cross < 0.0f) {
        return -1.0f;
    }
    return 0.0f;
}

bool CInputAI::straddle(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d)
{
    return (u8)(0.0f >= orient(*c, *a, *b) * orient(*d, *a, *b));
}

// NONMATCHING: logic proven equal to fn_1_8EB8 (4 bounding-box rejects x/z/x/z, then both straddle tests), but the original
// evaluates max(c,d) before min(a,b) in each reject and compares min > max; same size, only operand order/branch senses differ.
bool CInputAI::segIntersect(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *d)
{
    if(minf2(a->x, b->x) > maxf2(c->x, d->x)) {
        return false;
    }
    if(minf2(a->z, b->z) > maxf2(c->z, d->z)) {
        return false;
    }
    if(minf2(c->x, d->x) > maxf2(a->x, b->x)) {
        return false;
    }
    if(minf2(c->z, d->z) > maxf2(a->z, b->z)) {
        return false;
    }
    bool hit = straddle(a, b, c, d);
    if(hit) {
        hit = straddle(c, d, a, b);
    }
    return hit;
}

// NONMATCHING: same stack-temporary pattern as CInputAI2::scanPlayers (End(), pos pointer, ball/delta copies)
void CInputAI::scanPlayers()
{
    CSet<m517::CPlayer> *set = CSet<m517::CPlayer>::GetSet();
    m517::CPlayer *cur = set->Begin();
    m517::CPlayer *end = set->End();
    while(cur != end) {
        if(cur->m_isSolo != 0) {
            HuVecF pos = cur->m_sphere.m_pos;
            HuVecF *posP = &pos;
            m_targetPos.x = posP->x;
            m_targetPos.y = posP->y;
            m_targetPos.z = posP->z;
            m_targetPos.y = 0.0f;
            float speed;
            if(cur->m_isSolo == 0) {
                speed = 0.0f;
            } else {
                m517::CBall *ball = cur->m_ball.get();
                speed = ball->getSpeed();
            }
            m_targetSpeed = speed;
            float speed2;
            if(cur->m_isSolo == 0) {
                speed2 = 0.0f;
            } else {
                m517::CBall *ball = cur->m_ball.get();
                speed2 = ball->getSpeed();
            }
            if(speed2 > 0.05f) {
                HuVecF zero = lbl_1_rodata_F0;
                HuVecF v;
                if(cur->m_isSolo == 0) {
                    v = zero;
                } else {
                    m517::CBall *ball = cur->m_ball.get();
                    v = ball->m_delta;
                }
                m_targetDir = v;
            }
        } else {
            int id = cur->m_no;
            if(m_target == id) {
                HuVecF pos = cur->m_sphere.m_pos;
                HuVecF *posP = &pos;
                m_selfPos.x = posP->x;
                m_selfPos.y = posP->y;
                m_selfPos.z = posP->z;
                m_selfPos.y = 0.0f;
            }
        }
        cur = cur->next();
    }
}

CInputAI2::CInputAI2(int level)
{
    m_time = 0.0f;
    m_curOpp = 0;
    m_mode = 0;
    m_count = 0;
    m_level = level;
    for(int i = 0; i < 3; i++) {
        m_oppOut[i] = 0;
        m_oppBall[i] = 0;
    }
}

void CInputAI2::update(HuVecF *out)
{
    HuVecF delta;
    scanPlayers();
    int level = getLevel();
    if(m_mode != 2) {
        pickTarget();
        HuVecF v = m_oppVel[m_curOpp];
        float speed = VECMag(&v);
        if(speed <= 0.0f || m_mode == 0) {
            HuVecF *tp = &m_oppPos[m_curOpp];
            VECSubtract(tp, &m_selfPos, &delta);
        } else {
            HuVecF c = m_oppPos[m_curOpp];
            VECNormalize(&v, &v);
            VECScale(&v, &v, 500.0f);
            VECAdd(&v, &c, &c);
            VECSubtract(&c, &m_selfPos, &delta);
        }
    } else {
        HuVecF w;
        w.x = 0.0f;
        w.y = 0.0f;
        w.z = 0.0f;
        VECSubtract(&w, &m_selfPos, &delta);
        float dist = VECMag(&delta);
        if(dist < 100.0f) {
            m_mode = frand() & 1;
        }
    }
    VECNormalize(&delta, &delta);
    out->x = out->x + ((delta.x - out->x) * lbl_1_data_2C4[level]);
    out->y = out->y + ((delta.z - out->y) * lbl_1_data_2C4[level]);
    out->z = 1.0f;
    m_time += 1.0 / 60.0;
}

void CInputAI2::pickTarget()
{
    int level = getLevel();
    int i = 0;
    while(i < 3) {
        if(m_oppOut[i] == 0 && m_oppBall[i] != 0 && level > 1) {
            m_curOpp = i;
            m_mode = 1;
            return;
        }
        i++;
    }
    if(!(m_time < lbl_1_data_2D4[level]) || m_oppOut[m_curOpp] != 0) {
        float best = 1000.0f;
        float far = 0.0f;
        i = 0;
        while(i < 3) {
            if(m_oppOut[i] == 0) {
                HuVecF delta;
                VECSubtract(&m_selfPos, &m_oppPos[i], &delta);
                float dist = magOf(&delta);
                if(m_selfSpeed > lbl_1_data_2E8[level]) {
                    if(dist < best) {
                        best = dist;
                        m_curOpp = i;
                    }
                } else if(dist > far) {
                    far = dist;
                    m_curOpp = i;
                }
            }
            i++;
        }
        if((m_count & 1) != 0) {
            m_mode = 2;
        } else {
            m_mode = frand() & 1;
        }
        m_count++;
        m_time = 0.0f;
    }
}

// NONMATCHING: orig routes `end = set->End()` and the pos pointer (`&pos` after the struct copy) through stack temporaries
// (stw/lwz), keeps the vel copy (m_delta) as lwz/stw words and the has-ball flag via a u8 stack slot; ours uses mr chains / lfs-stfs
void CInputAI2::scanPlayers()
{
    CSet<m517::CPlayer> *set = CSet<m517::CPlayer>::GetSet();
    m517::CPlayer *cur = set->Begin();
    m517::CPlayer *end = set->End();
    int n = 0;
    while(cur != end) {
        if(cur->m_isSolo != 0) {
            HuVecF pos = *cur->getPos();
            HuVecF *posP = vptr(&pos);
            m_selfPos.x = posP->x;
            m_selfPos.y = posP->y;
            m_selfPos.z = posP->z;
            m_selfPos.y = 0.0f;
            float speed;
            if(cur->m_isSolo == 0) {
                speed = 0.0f;
            } else {
                m517::CBall *ball = cur->m_ball.get();
                speed = ball->getSpeed();
            }
            m_selfSpeed = speed;
        } else {
            HuVecF pos = cur->m_sphere.m_pos;
            HuVecF *posP = &pos;
            m_oppPos[n].x = posP->x;
            m_oppPos[n].y = posP->y;
            m_oppPos[n].z = posP->z;
            m_oppPos[n].y = 0.0f;
            HuVecF vel;
            vel.x = cur->m_delta.x;
            vel.y = cur->m_delta.y;
            vel.z = cur->m_delta.z;
            m_oppVel[n] = vel;
            m_oppOut[n] = cur->m_caught;
            u8 hasBall;
            if(cur->m_motion == 5) {
                hasBall = 1;
            } else {
                hasBall = 0;
            }
            u8 flag = hasBall;
            m_oppBall[n] = flag;
            n++;
        }
        cur = cur->next();
    }
}

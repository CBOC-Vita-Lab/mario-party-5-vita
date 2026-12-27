#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/data.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll.h"

// structdiff review 2026-12-19 (m568r): all DIFFs of this unit were read against the asm; the non-symbol differences are the original's
// hidden pointer copies (`HuVecF *p = &m_pos` in 12448, double `addi/mr` copies in addDrag/bounce), `int n = 4` style loop-count variables
// (134D4: cmpw vs cmpwi) and frsp/float-helper temporaries (12FD8/1375C/14238). No difference in constants, fields or branch conditions.

using namespace m568;

// inlined by the original (updateGameProc): exponential smoothing of the up vector
static inline float blendUp(float a, float b)
{
    return 0.9099999964237213 * a + 0.09000000357627869 * b;
}

static inline float DotCopy(HuVecF *a, HuVecF *b)
{
    return PSVECDotProduct((Vec *)a, (Vec *)b);
}

static inline float MagCopy(HuVecF *a)
{
    return PSVECMag((Vec *)a);
}

static const int lbl_1_rodata_4D4[4] = { 0x903, 0x904, 0x905, 0x906 }; // hit-ground sfx per slot
static const int lbl_1_rodata_518[4] = { 0, 0x907, 0x908, 0x909 };     // knock-out sfx per slot
static const int lbl_1_rodata_52C[5] = { 0x8FF, 0x900, 0x901, 0x902, 0 }; // rolling sfx per slot

int getModelId(u32 charNo)
{
    switch (charNo) {
    case 0:
        return 0x7B0007;
    case 1:
        return 0x7B0008;
    case 2:
        return 0x7B0009;
    case 3:
        return 0x7B000A;
    case 4:
        return 0x7B000B;
    case 5:
        return 0x7B000C;
    case 6:
        return 0x7B000D;
    case 7:
        return 0x7B000E;
    case 8:
        return 0x7B000F;
    case 9:
    case 10:
    case 11:
    case 12:
        return 0x7B0010;
    default:
        ASSERT_FILE(!"invalid cid", "tube.cpp", 0x35);
        return 0;
    }
}

CTube::CTube(int type, int charNo)
    : m_solo(type == 0)
    , m_dead(false)
    , m_event(0)
    , m_model(m_solo ? 0x7B0006 : getModelId(charNo))
{
    CASet<CTubeList>::GetPtr()->InsertBack(this);
    m_slot = 0;
    m_sfxRoll = -1;
    if (m_solo) {
        m_sfxSolo = HuAudFXPlay(0x90C);
    } else {
        m_sfxSolo = -1;
    }
    m_radius = m_solo ? 135.0 : 100.0;
    if (m_solo) {
        m_model.setAttr(0x40000001);
    } else {
        m_model.setAttr(0x40000080);
        m_model.setAttr(0x40000002);
    }
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
    Hu3DModelLayerSet(m_model, 0);
    Hu3DModelCameraSet(m_model, 1);
    m_mass = (type == 0) ? 30 : 2;
    m_proc = &procRun;
}

CTube::~CTube()
{
}

void CTube::setPos(HuVecF *pos)
{
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_prevPos.x = pos->x;
    m_prevPos.y = pos->y;
    m_prevPos.z = pos->z;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_force.x = 0.0f;
    m_force.y = 0.0f;
    m_force.z = 0.0f;
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    m_up.x = 0.0f;
    m_up.y = 1.0f;
    m_up.z = 0.0f;
    m_upTarget.x = 0.0f;
    m_upTarget.y = 1.0f;
    m_upTarget.z = 0.0f;
    m_quat.x = 0.0f;
    m_quat.y = 0.0f;
    m_quat.z = 0.0f;
    m_quat.w = 1.0f;
    updateMtx();
}

void CTube::getQuat(Qtrn *dst)
{
    dst->x = m_quat.x;
    dst->y = m_quat.y;
    dst->z = m_quat.z;
    dst->w = m_quat.w;
}

void CTube::addForce(HuVecF *f)
{
    PSVECAdd((Vec *)f, (Vec *)&m_dir, (Vec *)&m_dir);
}

// NONMATCHING: temporaries / symbol names only (62%).
void CTube::applyWind()
{
    HuVecF top;
    HuVecF bottom;
    HuVecF tmp;
    HuVecF tmp2;
    top.x = 0.0f;
    top.y = 20.0f;
    top.z = 0.0f;
    toWorld(&top, &top);
    bottom.x = 0.0f;
    bottom.y = -20.0f;
    bottom.z = 0.0f;
    toWorld(&bottom, &bottom);
    CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
    if (stage->hit(&bottom, &top, &bottom)) {
        HuVecF *n = stage->getHitNormal();
        PSVECScale((Vec *)n, (Vec *)&tmp, -PSVECDotProduct((Vec *)n, (Vec *)&m_vel));
        PSVECAdd((Vec *)&m_vel, (Vec *)&tmp, (Vec *)&tmp);
        PSVECScale((Vec *)&tmp, (Vec *)&tmp2, -1.0f);
        PSVECAdd((Vec *)&tmp2, (Vec *)&m_force, (Vec *)&m_force);
    }
}

void CTube::getLocal(HuVecF *out)
{
    float radius = m_radius;
    toStageUnit(out, &m_pos, radius);
}

void CTube::stopProc()
{
    m_model.setAttr(0x40000002);
    setProc(NULL);
}

// NONMATCHING: temporaries / symbol names (cross-unit bss) only (46%).
void CTube::updateGameProc()
{
    if (CGameObject::GetGlobalPhase() != 2) {
        if (m_solo) {
            HuVecF top;
            HuVecF bottom;
            HuVecF tmp;
            HuVecF tmp2;
            top.x = 0.0f;
            top.y = 20.0f;
            top.z = 0.0f;
            toWorld(&top, &top);
            bottom.x = 0.0f;
            bottom.y = -20.0f;
            bottom.z = 0.0f;
            toWorld(&bottom, &bottom);
            CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
            if (stage->hit(&bottom, &top, &bottom)) {
                HuVecF *n = stage->getHitNormal();
                PSVECScale((Vec *)n, (Vec *)&tmp, -PSVECDotProduct((Vec *)n, (Vec *)&m_vel));
                PSVECAdd((Vec *)&m_vel, (Vec *)&tmp, (Vec *)&tmp);
                PSVECScale((Vec *)&tmp, (Vec *)&tmp2, -1.0f);
                PSVECAdd((Vec *)&tmp2, (Vec *)&m_force, (Vec *)&m_force);
            }
        } else {
            m_dir.z = -1.0f;
        }
    }
    if (m_proc) {
        (this->*m_proc)();
    }
    m_up.x = blendUp(m_up.x, m_upTarget.x);
    m_up.y = blendUp(m_up.y, m_upTarget.y);
    m_up.z = blendUp(m_up.z, m_upTarget.z);
    updateMtx();
    m_prevPos.x = m_pos.x;
    m_prevPos.y = m_pos.y;
    m_prevPos.z = m_pos.z;
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    playSfxAt(&m_pos, m_sfxRoll);
    playSfxAt(&m_pos, m_sfxSolo);
}

void CTube::procRun()
{
    addGravity();
    integrate();
    if (!m_dead) {
        clampToStage(&m_pos, getRadius());
    }
    move();
    integrate2();
}

void CTube::procRunEnd()
{
    HuVecF g;
    addGravity();
    integrate();
    if (!m_dead) {
        clampToStage(&m_pos, getRadius());
    }
    move();
    integrate2();
    getGravityDir(&g);
    float d = DotCopy(&g, &m_vel);
    if (d > 0.0f) {
        setProc(NULL);
    }
}

void CTube::setNormal(HuVecF *n)
{
    float x = n->x;
    float ax;
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    if (!(ax > sin(0.10471975511965977))) {
        m_upTarget.x = n->x;
        m_upTarget.y = n->y;
        m_upTarget.z = n->z;
    }
}

void CTube::slide(HuVecF *n)
{
    HuVecF up;
    Qtrn q;
    Mtx mtx;
    HuVecF tmp;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_1_ED98(&q, &up, n);
    PSMTXQuat(mtx, &q);
    PSMTXMultVecSR(mtx, (Vec *)&m_dir, (Vec *)&tmp);
    PSVECScale((Vec *)&tmp, (Vec *)&tmp, 10.0f);
    PSVECAdd((Vec *)&tmp, (Vec *)&m_force, (Vec *)&m_force);
}

// NONMATCHING: temporaries / register allocation only (56%).
void CTube::move()
{
    checkSides();
    CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
    HuVecF start;
    start.x = m_prevPos.x;
    start.y = m_prevPos.y;
    start.z = m_prevPos.z;
    start.y += 200.0f;
    if (!stage->hit(&m_pos, &start, &m_pos)) {
        stopRollSfx();
        float r = m_radius;
        HuVecF probe;
        HuVecF world;
        HuVecF hitPos;
        probe.x = 0.0f;
        probe.y = 100.0f;
        probe.z = r;
        toWorld(&world, &probe);
        world.x = 0.0f;
        world.y = 0.0f;
        world.z = r;
        // ORIGINAL BUG: 'world' (the local point) is passed as segment start instead of the transformed point
        toWorld(&probe, &world);
        if (!stage->hit(&hitPos, &world, &probe)) {
            HuVecF *n = stage->getHitNormal();
            HuVecF normal;
            normal.x = n->x;
            normal.y = n->y;
            normal.z = n->z;
            float nx = normal.x;
            float ax = (nx < 0.0f) ? -nx : nx;
            if (!(ax > sin(0.10471975511965977))) {
                m_upTarget.x = normal.x;
                m_upTarget.y = normal.y;
                m_upTarget.z = normal.z;
            }
        }
        return;
    }
    HuVecF *n = stage->getHitNormal();
    HuVecF normal;
    HuVecF tmp;
    Mtx mtx;
    Qtrn q;
    HuVecF up;
    normal.x = n->x;
    normal.y = n->y;
    normal.z = n->z;
    if (bounce(&normal, &m_vel) < -8.0f) {
        new CBurstFx(&m_pos);
        m_event = 2;
        HuAudFXPlay(lbl_1_rodata_4D4[m_slot]);
        startRollSfx();
    }
    new CDustFx(&m_pos, 100.0f);
    float nx = normal.x;
    float ax = (nx < 0.0f) ? -nx : nx;
    if (!(ax > sin(0.10471975511965977))) {
        m_upTarget.x = normal.x;
        m_upTarget.y = normal.y;
        m_upTarget.z = normal.z;
    }
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_1_ED98(&q, &up, &normal);
    PSMTXQuat(mtx, &q);
    PSMTXMultVecSR(mtx, (Vec *)&m_dir, (Vec *)&tmp);
    PSVECScale((Vec *)&tmp, (Vec *)&tmp, 10.0f);
    PSVECAdd((Vec *)&tmp, (Vec *)&m_force, (Vec *)&m_force);
    integrate();
}

float CTube::bounce(HuVecF *n, HuVecF *v)
{
    HuVecF tmp;
    float d = DotCopy(v, n);
    if (d < 0.0f) {
        float s = m_mass * -d;
        PSVECScale((Vec *)n, (Vec *)&tmp, s);
        HuVecF *q;
        HuVecF *p = &tmp;
        q = p;
        addToForce(q);
    }
    return d;
}

void CTube::checkSides()
{
    int n = 4;
    for (int i = 0; i < n; i++) {
        float r;
        float ang;
        double s;
        double c;
        float rad;
        HuVecF p;
        rad = m_radius;
        r = 1.2f * rad;
        ang = (6.283185307179586 * (double)i) / (double)n;
        c = r * cos(ang);
        s = r * sin(ang);
        p.x = s;
        p.y = 200.0f;
        p.z = c;
        probe(&p);
    }
    integrate();
}

void CTube::addGravity()
{
    HuVecF g;
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    getGravity(&g, m_mass);
    PSVECAdd((Vec *)&g, (Vec *)&m_force, (Vec *)&m_force);
}

void CTube::addDrag(float k)
{
    HuVecF tmp;
    float s = -0.8f * m_mass * k;
    PSVECScale((Vec *)&m_vel, (Vec *)&tmp, s);
    HuVecF *q;
    HuVecF *p = &tmp;
    q = p;
    addToForce(q);
}

// NONMATCHING: size 0x1C0 (original) vs 0x238; inlined iterator/temporary layout differs (logic reviewed equal).
int CTube::probe(HuVecF *p)
{
    HuVecF a;
    HuVecF b;
    HuVecF hitPos;
    HuVecF diff;
    HuVecF dir;
    HuVecF along;
    HuVecF tmp;
    a.x = 0.0f;
    a.y = p->y;
    a.z = 0.0f;
    toWorld(&a, &a);
    toWorld(&b, p);
    CStageHit *stage = &static_cast<CStageHit &>(*CSingleton<CStage>::GetSingletonPtr());
    if (!stage->hit(&hitPos, &a, &b)) {
        return 0;
    }
    PSVECSubtract((Vec *)&hitPos, (Vec *)&b, (Vec *)&diff);
    PSVECAdd((Vec *)&diff, (Vec *)&m_pos, (Vec *)&m_pos);
    PSVECSubtract((Vec *)&b, (Vec *)&a, (Vec *)&dir);
    PSVECNormalize((Vec *)&dir, (Vec *)&dir);
    PSVECScale((Vec *)&dir, (Vec *)&along, PSVECDotProduct((Vec *)&dir, (Vec *)&m_vel));
    HuVecF *n = stage->getHitNormal();
    float d = PSVECDotProduct((Vec *)&along, (Vec *)n);
    if (d < 0.0f) {
        PSVECScale((Vec *)n, (Vec *)&tmp, m_mass * -d);
        PSVECAdd((Vec *)&tmp, (Vec *)&m_force, (Vec *)&m_force);
    }
    return 1;
}

void CTube::integrate()
{
    HuVecF a;
    float inv = 1.0f / m_mass;
    PSVECScale((Vec *)&m_force, (Vec *)&a, inv);
    m_force.x = 0.0f;
    m_force.y = 0.0f;
    m_force.z = 0.0f;
    PSVECAdd((Vec *)&a, (Vec *)&m_acc, (Vec *)&m_acc);
}

void m568::projectOnGravity(HuVecF *out, HuVecF *in)
{
    HuVecF g;
    getGravityDir(&g);
    float d = DotCopy(&g, in);
    PSVECScale((Vec *)&g, (Vec *)out, d);
}

void CTube::clampSpeed(float max)
{
    HuVecF *v = &m_vel;
    HuVecF along;
    HuVecF rest;
    HuVecF g;
    float len;
    getGravityDir(&g);
    float d = DotCopy(&g, v);
    PSVECScale((Vec *)&g, (Vec *)&along, d);
    PSVECSubtract((Vec *)v, (Vec *)&along, (Vec *)&rest);
    len = MagCopy(&rest);
    if (!(len < max)) {
        PSVECNormalize((Vec *)&rest, (Vec *)&rest);
        PSVECScale((Vec *)&rest, (Vec *)v, max);
        PSVECAdd((Vec *)&along, (Vec *)v, (Vec *)v);
    }
}

// NONMATCHING: STRUCT OK~ (34%): C++ struct copy emits lfs/stfs where the original has lwz/stw, and the inlined clampSpeed
// parameter copies differ.
void CTube::integrate2()
{
    HuVecF old;
    HuVecF sum;
    old.x = m_vel.x;
    old.y = m_vel.y;
    old.z = m_vel.z;
    PSVECAdd((Vec *)&m_acc, (Vec *)&old, (Vec *)&m_vel);
    clampSpeed(25.0f);
    m_acc.x = 0.0f;
    m_acc.y = 0.0f;
    m_acc.z = 0.0f;
    PSVECAdd((Vec *)&m_vel, (Vec *)&old, (Vec *)&sum);
    clampSpeed(25.0f);
    PSVECScale((Vec *)&sum, (Vec *)&sum, 0.5f);
    PSVECAdd((Vec *)&sum, (Vec *)&m_pos, (Vec *)&m_pos);
}

void CTube::updateMtx()
{
    HuVecF up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_1_ED98(&m_quat, &up, &m_up);
    PSMTXQuat(m_mtx, &m_quat);
    PSMTXTransApply(m_mtx, m_mtx, m_pos.x, m_pos.y, m_pos.z);
    Mtx &mtx = m_model.getMatrix();
    PSMTXCopy(m_mtx, mtx);
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    m_model.setPos(m_pos);
}

void CTube::toWorld(HuVecF *out, HuVecF *in)
{
    PSMTXMultVec(m_mtx, (Vec *)in, (Vec *)out);
}

// NONMATCHING: STRUCT OK (97%): the original calls knockOut with an extra `mr r4` argument; needs a header signature change.
void CTube::collide(CTube *a, CTube *b)
{
    HuVecF dir;
    HuVecF tmp;
    float total = a->m_mass + b->m_mass;
    float t = (total - a->m_mass) / total;
    float d;
    HuVecF *q1;
    HuVecF *q2;
    HuVecF *p1;
    HuVecF *p2;
    // TODO(shared header): CSphere layout (pos, radius) matches CTube::m_pos/m_radius
    if (((CSphere *)&a->m_pos)->resolveOverlap((CSphere *)&b->m_pos, t, 1.001f)) {
        if (a->m_solo || b->m_solo) {
            a->knockOut();
            b->knockOut();
            return;
        }
        PSVECSubtract((Vec *)&b->m_pos, (Vec *)&a->m_pos, (Vec *)&dir);
        PSVECNormalize((Vec *)&dir, (Vec *)&dir);
        d = DotCopy(&a->m_vel, &dir);
        if (d > 0.0f) {
            PSVECScale((Vec *)&dir, (Vec *)&tmp, 0.8f * -d);
            p1 = &tmp;
            q1 = p1;
            PSVECAdd((Vec *)q1, (Vec *)&a->m_vel, (Vec *)&a->m_vel);
        }
        d = -DotCopy(&b->m_vel, &dir);
        if (d > 0.0f) {
            PSVECScale((Vec *)&dir, (Vec *)&tmp, 0.8f * d);
            p2 = &tmp;
            q2 = p2;
            PSVECAdd((Vec *)q2, (Vec *)&b->m_vel, (Vec *)&b->m_vel);
        }
    }
}

// NONMATCHING: STRUCT OK (95%): r25/r26 temp swap only.
void CTube::hitMarker(CTube *t, CMarker *m)
{
    HuVecF n;
    if (!m->isPlayed()) {
        HuVecF *pos = &t->m_pos;
        HuVecF *mpos = m->getPos();
        ((CSphere *)pos)->resolveOverlap((CSphere *)mpos, 1.0f, 1.0f);
        t->m_event = 8;
        if (t->isSolo()) {
            float d;
            float s;
            HuVecF *q;
            HuVecF *p;
            PSVECSubtract((Vec *)pos, (Vec *)mpos, (Vec *)&n);
            PSVECNormalize((Vec *)&n, (Vec *)&n);
            d = DotCopy(&t->m_vel, &n);
            s = 0.2f * (-d * t->m_mass);
            PSVECScale((Vec *)&n, (Vec *)&n, s);
            p = &n;
            q = p;
            t->addToForce(q);
        }
    }
}

// NONMATCHING: header declares `u8 takeEvent()`; the original returns bool (no clrlwi). Needs header change.
u8 CTube::takeEvent()
{
    bool r = m_event != 0;
    m_event = 0;
    return r;
}

void CTube::knockOut()
{
    HuVecF g;
    HuVecF axis;
    HuVecF cross;
    float s1;
    float s2;
    if (CGameObject::GetGlobalPhase() == 2 && (m_solo | m_dead) == 0) {
        m_model.resetAttr(0x40000080);
        m_model.resetAttr(0x40000002);
        m_dead = true;
        m_event = 2;
        HuAudFXPlay(lbl_1_rodata_518[m_slot]);
        getGravityDir(&g);
        m_vel.x = 0.0f;
        m_vel.y = 0.0f;
        m_vel.z = 0.0f;
        s1 = -40.0f * m_mass;
        PSVECScale((Vec *)&g, (Vec *)&m_force, s1);
        axis.x = -1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        PSVECCrossProduct((Vec *)&g, (Vec *)&axis, (Vec *)&cross);
        s2 = -20.0f * m_mass;
        PSVECScale((Vec *)&cross, (Vec *)&cross, s2);
        PSVECAdd((Vec *)&cross, (Vec *)&m_force, (Vec *)&m_force);
        setProc(&CTube::procRunEnd);
    }
}

void CTube::startRollSfx()
{
    if (m_sfxRoll == -1) {
        m_sfxRoll = HuAudFXPlay(lbl_1_rodata_52C[m_slot]);
    }
}

void CTube::stopRollSfx()
{
    if (m_sfxRoll != -1) {
        HuAudFXStop(m_sfxRoll);
        m_sfxRoll = -1;
    }
}

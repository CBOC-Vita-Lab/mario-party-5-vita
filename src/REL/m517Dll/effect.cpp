// structdiff review 2026-12-19: fn_1_44, fn_1_3B4, fn_1_5AC, fn_1_B58, fn_1_11A8, fn_1_1A44 and fn_1_1CEC are STRUCT-equal; the only
// differences are relocations (CSingleton<CStage>::ms_pointer, frand, operator new at 1E84 vs the m517.cpp copy) and register/stack
// allocation. fn_1_1E84 (operator new) is emitted after the empty CGameObject::on_update (1E80) in the original, before it here: order only.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/audio.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/data.h"
extern "C" {
#include "game/frand.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/m517Dll/gameobj.h"
#include "REL/m517Dll/effect.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/player.h"

// Cross-unit functions that are still unnamed in the original
extern "C" void fn_1_ED24(Qtrn *dst, HuVecF *from, HuVecF *to);
extern "C" void fn_1_1B6EC(int sfxId, HuVecF *pos);
extern "C" void fn_1_1BC6C(int sfx, HuVecF *pos);


extern "C" void fn_1_0(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);

// bss: CSet<CBall>::sm_ptr at 0, singleton pointer of CStage at 0x10
template <>
MG_SPEC CSet<m517::CBall> *CSet<m517::CBall>::sm_ptr MG_SPEC_INIT;
// TODO: bss 4/8/C are the singleton pointers of the player / paper / choro sets (classes not recovered yet)
void *lbl_1_bss_4;
void *lbl_1_bss_8;
void *lbl_1_bss_C;
template <>
MG_SPEC m517::CStage *CSingleton<m517::CStage>::ms_pointer MG_SPEC_INIT;

extern "C" void fn_1_0(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    m517::CBallTrail *trail = (m517::CBallTrail *)particle->work;
    trail->update(mtx);
}

inline void *operator new(size_t n);

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
}

static inline void setVec(HuVecF *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline HuVecF *scaleVec(HuVecF *src, HuVecF *dst, float by)
{
    VECScale(src, dst, by);
    return dst;
}

m517::CBallTrail::CBallTrail()
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0011, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    s16 mdl = Hu3DParticleCreate(m_anim, 0x10);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_0);
    Hu3DParticleColSet(mdl, 0xF0, 0xE0, 0x80);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 2);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_mdl = (s16)mdl;
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    if(m_particle->count == 0) {
        int i = 0;
        HU3DPARTICLEDATA *p = m_particle->data;
        while(i < m_particle->maxCnt) {
            p->time = 3;
            i++;
            p++;
        }
        m_particle->dataCnt = 0;
    }
}

m517::CBallTrail::~CBallTrail()
{
    m_particle->work = 0;
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CBallTrail::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CBallTrail::initParticle(HU3DPARTICLEDATA *p)
{
    p->time = 0;
    p->parManId = (frand() & 0xF) + 4;
    p->pos.x = m_pos.x + 50.0f * (((float)(frand() & 0xFFFF) - 32768.0f) * 0.000030517578f);
    p->pos.z = m_pos.z + 50.0f * (((float)(frand() & 0xFFFF) - 32768.0f) * 0.000030517578f);
    p->scale = 100.0f * (0.5f + 0.000015258789f * (float)(frand() & 0xFFFF));
    p->pos.y = m_pos.y + 0.5f * p->scale;
    p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
    p->color.a = 0;
}

void m517::CBallTrail::update(Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[m_mdl];
    HU3DPARTICLE *particle = m_particle;
    int i = 0;
    HU3DPARTICLEDATA *p = particle->data;
    while(i < particle->maxCnt) {
        if(p->time <= 2) {
            switch(p->time) {
                case 0:
                    initParticle(p);
                    p->time++;
                case 1:
                    p->color.a += 8;
                    if(p->color.a >= 0xF0) {
                        p->color.a = 0xFF;
                        p->time++;
                case 2:
                        p->color.a -= p->parManId;
                        if(p->color.a <= 0x14) {
                            p->color.a = 0;
                            p->time++;
                        }
                    }
                    break;
            }
            p->zRot += 0.017453292f;
        }
        i++;
        p++;
    }
}

void m517::CBallTrail::setPos(HuVecF *pos)
{
    HuVecF delta;
    HuVecF cur = *pos;
    cur.y = 0.0f;
    VECSubtract(&cur, &m_pos, &delta);
    float mag = getVecMag(&delta);
    if(!(mag < 10.0f)) {
        m_pos = cur;
        HU3DPARTICLEDATA *p = &m_particle->data[m_particle->dataCnt];
        if(p->time > 2) {
            p->time = 0;
        }
        m_particle->dataCnt++;
        if(m_particle->dataCnt >= 0x10) {
            m_particle->dataCnt = 0;
        }
    }
}

void m517::CBallTrail::setDir(HuVecF *dir)
{
    m_dir.x = dir->x;
    m_dir.y = dir->y;
    m_dir.z = dir->z;
}

bool fn_1_9EC(CSphere *a, CSphere *b, float t)
{
    HuVecF delta;
    HuVecF ofs;
    float r = 130.0f + b->getRadius();
    VECSubtract(&b->m_pos, &a->m_pos, &delta);
    float mag = getVecMag(&delta);
    if(mag >= r) {
        return false;
    } else {
        float scale = t;
        float otherScale = 1.0f - t;
        VECScale(&delta, &delta, (r - mag) / mag);
        a->applyOfs(scaleVec(&delta, &ofs, -scale));
        b->applyOfs(scaleVec(&delta, &ofs, otherScale));
        return true;
    }
}

m517::CBall::CBall(int id)
    : m_id(id),
    m_wallHit(0),
    m_model(0x4B0004),
    m_trail(0)
{
    CSet<CBall>::GetSet()->InsertBack(this);
    m_sphere.m_radius = 100.0f;
    Hu3DModelShadowSet(m_model);
    Hu3DModelShadowDispOn(m_model);
    Hu3DModelLayerSet(m_model, 1);
    Hu3DModelCameraSet(m_model, 1);
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_v94.x = 0.0f;
    m_v94.y = 0.0f;
    m_v94.z = 0.0f;
    m_v88.x = 0.0f;
    m_v88.y = 0.0f;
    m_v88.z = 0.0f;
    m_accel.x = 0.0f;
    m_accel.y = 0.0f;
    m_accel.z = 0.0f;
    m_delta.x = 0.0f;
    m_delta.y = 0.0f;
    m_delta.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_rot.w = 1.0f;
    PSMTXIdentity(m_mtx);
    m_trail = new CBallTrail();
    m_sfx = HuAudFXPlay(0x6F2);
    HuAudFXVolSet(m_sfx, 0);
    BallProc none = 0;
    m_proc = none;
}

m517::CBall::~CBall()
{
    HuAudFXStop(m_sfx);
}

void m517::CBall::reset(HuVecF *pos)
{
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    HuVecF *dst = getPos();
    dst->x = pos->x;
    dst->y = pos->y;
    dst->z = pos->z;
    m_sphere.m_pos.y += 100.0f;
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
    m_v94.x = 0.0f;
    m_v94.y = 0.0f;
    m_v94.z = 0.0f;
    m_accel.x = 0.0f;
    m_accel.y = 0.0f;
    m_accel.z = 0.0f;
}

float m517::CBall::getSpeed()
{
    HuVecF vel = getVel();
    return getVecMag(&vel) / 11.666666666666666;
}

void m517::CBall::getRotation(Qtrn *dst)
{
    dst->x = m_rot.x;
    dst->y = m_rot.y;
    dst->z = m_rot.z;
    dst->w = m_rot.w;
}

void m517::CBall::setAccel(HuVecF *accel)
{
    m_accel.x = accel->x;
    m_accel.y = accel->y;
    m_accel.z = accel->z;
}

void m517::CBall::clearVel()
{
    m_vel.x = 0.0f;
    m_vel.y = 0.0f;
    m_vel.z = 0.0f;
}

void m517::CBall::update()
{
    if(m_proc) {
        (this->*m_proc)();
    }
    move();
    VECSubtract(&m_sphere.m_pos, &m_prevPos, &m_delta);
    m_prevPos = m_sphere.m_pos;
    CBallTrail *trail = m_trail.get();
    trail->setPos(&m_sphere.m_pos);
    m_accel.x = 0.0f;
    m_accel.y = 0.0f;
    m_accel.z = 0.0f;
    HuVecF sfxPos = m_sphere.m_pos;
    HuVecF *sfxPosP = &sfxPos;
    fn_1_1BC6C(m_sfx, sfxPosP);
    float vol = getVecMag(&m_delta) / 11.666666666666666;
    if(vol < 0.0f) {
        vol = 0.0f;
    }
    if(vol > 1.0f) {
        vol = 1.0f;
    }
    s16 volInt = 127.0f * vol;
    HuAudFXVolSet(m_sfx, volInt);
}

void m517::CBall::clampVel(float max)
{
    float rx;
    float vx = m_vel.x;
    if(vx < -max) {
        rx = -max;
    } else if(vx > max) {
        rx = max;
    } else {
        rx = vx;
    }
    m_vel.x = rx;
    float rz;
    float vz = m_vel.z;
    if(vz < -max) {
        rz = -max;
    } else if(vz > max) {
        rz = max;
    } else {
        rz = vz;
    }
    m_vel.z = rz;
}

void m517::CBall::move()
{
    HuVecF scaled;
    addVel(scaleVec(&m_accel, &scaled, 0.3f));
    float rx;
    float vx = m_vel.x;
    if(vx < -11.666667f) {
        rx = -11.666667f;
    } else if(vx > 11.666667f) {
        rx = 11.666667f;
    } else {
        rx = vx;
    }
    m_vel.x = rx;
    float rz;
    float vz = m_vel.z;
    if(vz < -11.666667f) {
        rz = -11.666667f;
    } else if(vz > 11.666667f) {
        rz = 11.666667f;
    } else {
        rz = vz;
    }
    m_vel.z = rz;
    HuVecF step = m_vel;
    m_vel.y += 0.27240694444444447;
    step.y = -(0.5f * (step.y + m_vel.y));
    HuVecF prev = m_sphere.m_pos;
    VECAdd(&step, &m_sphere.m_pos, &m_sphere.m_pos);
    clampArena();
    VECScale(&m_vel, &m_vel, 0.99f);
    rotate(&prev, &m_sphere.m_pos);
    m_model.setPos(m_sphere.m_pos);
}

void m517::CBall::rotate(HuVecF *prev, HuVecF *cur)
{
    HuVecF to;
    HuVecF from;
    Qtrn q;
    double r = m_sphere.getRadius();
    double dx;
    double dz = prev->z - cur->z;
    dx = prev->x - cur->x;
    setVec(&to, dx, -r, dz);
    setVec(&from, 0.0f, -r, 0.0f);
    fn_1_ED24(&q, &from, &to);
    PSQUATMultiply(&q, &m_rot, &m_rot);
    PSQUATNormalize(&m_rot, &m_rot);
    PSMTXQuat(m_mtx, &m_rot);
    Mtx &mdlMtx = m_model.getMatrix();
    PSMTXCopy(m_mtx, mdlMtx);
}

void m517::CBall::clampArena()
{
    HuVecF flat;
    HuVecF corr;
    CStage *stage = CSingleton<CStage>::GetSingletonPtr();
    float radius = stage->getRadius();
    double pz = m_sphere.m_pos.z;
    double px = m_sphere.m_pos.x;
    flat.x = px;
    flat.y = 0.0f;
    flat.z = pz;
    float mag = getVecMag(&flat);
    float limit = radius - 100.0f;
    if(mag > limit) {
        float diff = limit - mag;
        VECScale(&flat, &corr, diff / mag);
        VECAdd(&corr, &m_sphere.m_pos, &m_sphere.m_pos);
        VECAdd(&corr, &m_vel, &m_vel);
        if(m_wallHit == 0 && getVecMag(&m_vel) > 1.6666666666666667) {
            HuVecF sfxPos = m_sphere.m_pos;
            HuVecF *sfxPosP = &sfxPos;
            fn_1_1B6EC(0x6F4, sfxPosP);
            m_wallHit = 1;
        }
    } else {
        m_wallHit = 0;
    }
    if(m_sphere.m_pos.y < 100.0f) {
        m_sphere.m_pos.y = 100.0f;
        m_vel.y = 0.0f;
    }
}

void m517::CBall::collideBall(CBall *a, CBall *b)
{
    CSphere *other = &b->m_sphere;
    CSphere *self = &a->m_sphere;
    if(!self->resolveOverlap(other, 0.5f, 1.0f)) {
        return;
    }
}

void fn_1_1CEC(m517::CBall *ball, m517::CPlayer *player)
{
    if(player->m_isSolo == 0 && player->m_caught == 0) {
        CSphere *self = &ball->m_sphere;
        CSphere *other = &player->m_sphere;
        bool hit;
        {
            // inlined body of fn_1_9EC(self, other, 0.0f)
            HuVecF delta;
            HuVecF ofs;
            float r = 130.0f + other->getRadius();
            VECSubtract(&other->m_pos, &self->m_pos, &delta);
            float mag = getVecMag(&delta);
            if(mag >= r) {
                hit = false;
            } else {
                float scale = 0.0f;
                float otherScale = 1.0f;
                VECScale(&delta, &delta, (r - mag) / mag);
                self->applyOfs(scaleVec(&delta, &ofs, -scale));
                other->applyOfs(scaleVec(&delta, &ofs, otherScale));
                hit = true;
            }
        }
        if(hit) {
            player->hitBall(ball);
        }
    }
}

// emitted as a deferred function after the vtable's empty on_update
inline void *operator new(size_t n)
{
    void *ptr = HuMemDirectMallocNum(HEAP_HEAP, n, HU_MEMNUM_OVL);
    ASSERT_LINE(ptr != NULL, 23);
    return ptr;
}

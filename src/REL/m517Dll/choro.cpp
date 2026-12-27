// structdiff review 2026-12-19: fn_1_FCA0, fn_1_12628, fn_1_126B4 differ from the original only by cross-unit relocations
// (vtables / singleton pointers owned by other units). VARS OK.
// Unpaired (size differs, logic still equal by block-by-block reading): see tools/port/notes/m517Dll.md.
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/frand.h"
#include "game/sprite.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/m517Dll/random.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/choro.h"
#include "REL/m517Dll/player.h"

extern "C" int fn_1_1B6EC(int seNo, HuVecF *pos);    // TODO(shared header): audio unit
static inline void playSe(int seNo, HuVecF *pos)
{
    fn_1_1B6EC(seNo, pos);
}

// TODO(shared header): bss of this unit = CSet<CChoro> singleton pointer (0xA1C of the module bss)
template <>
MG_SPEC CSet<m517::CChoro> *CSet<m517::CChoro>::sm_ptr MG_SPEC_INIT;
template <>
MG_SPEC m517::CChoroMgr *CSingleton<m517::CChoroMgr>::ms_pointer MG_SPEC_INIT;

static const int lbl_1_rodata_3FC[3] = { 0x4B0008, 0x4B0008, 0x4B0009 };

static void fn_1_1342C(m517::CChoroMgr *mgr); // the original passes `this` (unused)

static inline float getVecMag(HuVecF *vec)
{
    return VECMag(vec);
}

extern "C" void fn_1_FAB0(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    m517::CChoroDust *self = (m517::CChoroDust *)particle->work;
    self->update(mtx);
}

m517::CChoroDust::CChoroDust()
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0011, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    HU3DMODELID mdl = Hu3DParticleCreate(m_anim, 6);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_FAB0);
    Hu3DParticleColSet(mdl, 0xF0, 0xE0, 0x80);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_mdl = mdl;
    m_done = 1;
    initParticles(m_particle);
    Hu3DModelAttrSet(mdl, 1);
}

m517::CChoroDust::~CChoroDust()
{
    m_particle->work = 0;
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CChoroDust::reset(HuVecF *pos)
{
    Hu3DModelPosSet(m_mdl, pos->x, pos->y, pos->z);
    Hu3DParticleTPLvlSet(m_mdl, 0.0f);
    m_done = 0;
    Hu3DModelAttrReset(m_mdl, 1);
}

void m517::CChoroDust::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CChoroDust::initParticles(HU3DPARTICLE *particle)
{
    HU3DPARTICLEDATA *p = particle->data;
    for(int i = 0; i < particle->maxCnt; i++, p++) {
        p->vel.x = sin(0.017453292f * ((360.0f * i) / particle->maxCnt));
        p->vel.y = p->accel.y = 0.27240694444444447 * (10.0f + (15.0f * (0.000015258789f * (float)(frand() & 0xFFFF))));
        p->vel.z = cos(0.017453292f * ((360.0f * i) / particle->maxCnt));
        p->scale = 100.0f;
        p->pos.x = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        p->pos.y = 0.0f;
        p->pos.z = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        p->color.a = 0;
        p->time = 0;
        p->parManId = (CRandom::irandom() & 0xF) + 0xF;
        p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
    }
}

void m517::CChoroDust::update(Mtx mtx)
{
    if(m_done == 0) {
        HU3DMODEL *model = &Hu3DData[m_mdl];
        HU3DPARTICLE *particle = m_particle;
        u8 allDone = 1;
        HU3DPARTICLEDATA *p = particle->data;
        for(int i = 0; i < particle->maxCnt; i++, p++) {
            if(p->time != 2) {
                if(p->time == 0) {
                    p->color.a += p->parManId;
                    if(p->color.a >= 0xDC) {
                        p->color.a = 0xDC;
                        p->time++;
                    }
                } else if(p->color.a > 0x20) {
                    p->color.a -= (u8)(0.5f * p->parManId);
                } else {
                    p->time++;
                }
                p->scale += 3.3333333333333335;
                float prevVelY = p->vel.y;
                p->vel.y += -0.27240694444444447;
                float dy = 0.5f * (prevVelY + p->vel.y);
                p->pos.x += 0.016666666666666666 * (100.0f * (2.0f * p->vel.x));
                p->pos.y += dy;
                p->pos.z += 0.016666666666666666 * (100.0f * (2.0f * p->vel.z));
                allDone = 0;
            }
        }
        m_done = allDone;
        if(m_done != 0) {
            HU3DPARTICLEDATA *q = particle->data;
            for(int i = 0; i < particle->maxCnt; i++, q++) {
                q->vel.x = sin(0.017453292f * ((360.0f * i) / particle->maxCnt));
                q->vel.y = q->accel.y = 0.27240694444444447 * (10.0f + (15.0f * (0.000015258789f * (float)(frand() & 0xFFFF))));
                q->vel.z = cos(0.017453292f * ((360.0f * i) / particle->maxCnt));
                q->scale = 100.0f;
                q->pos.x = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
                q->pos.y = 0.0f;
                q->pos.z = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
                q->color.a = 0;
                q->time = 0;
                q->parManId = (CRandom::irandom() & 0xF) + 0xF;
                q->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
            }
            Hu3DModelAttrSet(m_mdl, 1);
        }
    }
}

m517::CChoro::CChoro()
    : m_mdl0(0x4B0005),
    m_mdl1(0x4B0006),
    m_mdl2(0x4B0007),
    m_active(0),
    m_visible(0),
    m_flee(0),
    m_fleeAngle(0.0f),
    m_type(-1),
    m_time(0.0f),
    m_time2(0.0f),
    m_scale(1.0f),
    m_state(0),
    m_dir(0),
    m_motionStarted(0),
    m_dust(0)
{
    m_pos.x = 0.0f;
    m_pos.y = 0.0f;
    m_pos.z = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    CSet<CChoro>::GetSet()->InsertBack(this);
    m_radius = 30.000002f;
    m_mdl0.setPos(m_pos);
    m_mdl1.setPos(m_pos);
    Hu3DModelAttrSet(m_mdl0, 1);
    Hu3DModelAttrSet(m_mdl0, 0x40000002);
    Hu3DModelAttrSet(m_mdl1, 1);
    Hu3DModelAttrSet(m_mdl1, 0x40000002);
    Hu3DModelAttrSet(m_mdl2, 1);
    HU3DMODELID id2 = m_mdl2;
    for(int i = 0; i < 3; i++) {
        m_motion[i] = Hu3DJointMotion(m_mdl2, HuDataSelHeapReadNum(lbl_1_rodata_3FC[i], HU_MEMNUM_OVL, HEAP_MODEL));
    }
    Hu3DMotionSet(id2, m_motion[0]);
    Hu3DModelAttrSet(id2, 0x40000002);
    Hu3DModelAttrSet(id2, 0x40000001);
    Hu3DModelLayerSet(m_mdl2, 1);
    Hu3DModelCameraSet(m_mdl2, 1);
    Hu3DModelLayerSet(m_mdl0, 1);
    Hu3DModelCameraSet(m_mdl0, 1);
    Hu3DModelLayerSet(m_mdl1, 1);
    Hu3DModelCameraSet(m_mdl1, 1);
    m_mdl2.setPos(m_pos);
    hideShadow();
    m_active = 0;
    ChoroProc proc = &procNone;
    m_proc = proc;
    m_wait = 0.0f;
    m_dust = new CChoroDust();
}

m517::CChoro::~CChoro()
{
}

void m517::CChoro::setPos(HuVecF *pos)
{
    m_mdl0.setPos(*pos);
    m_mdl1.setPos(*pos);
    HuVecF *q = &m_pos;
    HuVecF *p = q;
    p->x = pos->x;
    p->y = pos->y;
    p->z = pos->z;
    m_pos.y = -120.00001f;
}

void m517::CChoro::resetPopModel()
{
    Hu3DMotionTimeSet(m_mdl0, 0.0f);
    Hu3DModelAttrReset(m_mdl0, 1);
    Hu3DModelAttrReset(m_mdl0, 0x40000002);
}

void m517::CChoro::hideShadow()
{
    Hu3DModelAttrReset(m_mdl1, 0x40000002);
}

void m517::CChoro::procNone()
{
}

void m517::CChoro::procNone2()
{
}

// activate() and setPos() are also inlined by the original (CChoroMgr::spawn); standalone copies exist too.
#define CHORO_ACTIVATE_BODY(type, delay) \
    m_type = type;                                                 \
    m_delay = delay;                                               \
    m_active = 1;                                                  \
    m_time = 0.0f;                                                 \
    m_time2 = 0.0f;                                                \
    m_rot.x = 0.0f;                                                \
    m_rot.y = 0.0f;                                                \
    m_rot.z = 0.0f;                                                \
    m_dir = frand() & 1;                                           \
    if(type == -1) {                                               \
        m_wait = 0.0f;                                             \
    } else {                                                       \
        m_wait = 2.0f * (0.000015258789f * (float)(frand() & 0xFFFF)); \
    }                                                              \
    m_state = 0;                                                 \
    m_flee = 0;                                                    \
    m_fleeAngle = 0.0f;                                            \
    m_scale = 1.0f;                                                \
    Hu3DModelScaleSet(m_mdl0, 1.0f, 1.0f, 1.0f);                   \
    Hu3DModelAttrSet(m_mdl1, 1);                                   \
    Hu3DModelAttrSet(m_mdl1, 0x40000002);                          \
    m_motionStarted = 0;                                           \
    m_visible = 1;

inline void m517::CChoro::activateInl(int type, float delay)
{
    CHORO_ACTIVATE_BODY(type, delay)
}

inline void m517::CChoro::setPosInl(HuVecF *pos)
{
    m_mdl0.setPos(*pos);
    m_mdl1.setPos(*pos);
    HuVecF *q = &m_pos;
    HuVecF *p = q;
    p->x = pos->x;
    p->y = pos->y;
    p->z = pos->z;
    m_pos.y = -120.00001f;
}

void m517::CChoro::activate(int type, float delay)
{
    m_type = type;
    m_delay = delay;
    m_active = 1;
    m_time = 0.0f;
    m_time2 = 0.0f;
    m_rot.x = 0.0f;
    m_rot.y = 0.0f;
    m_rot.z = 0.0f;
    m_dir = frand() & 1;
    float wait;
    if(type == -1) {
        wait = 0.0f;
    } else {
        wait = 2.0f * (0.000015258789f * (float)(frand() & 0xFFFF));
    }
    m_wait = wait;
    m_state = 0;
    m_flee = 0;
    m_fleeAngle = 0.0f;
    m_scale = 1.0f;
    Hu3DModelScaleSet(m_mdl0, 1.0f, 1.0f, 1.0f);
    Hu3DModelAttrSet(m_mdl1, 1);
    Hu3DModelAttrSet(m_mdl1, 0x40000002);
    m_motionStarted = 0;
    m_visible = 1;
}

// The original inlines deactivate() into checkFlee / procStop / fn_1_1342C and also emits it standalone.
#define CHORO_DEACTIVATE_BODY(flee, angle)                                         \
    if(m_state > 2) {                                                              \
        Hu3DModelAttrSet(m_mdl0, 1);                                               \
        Hu3DModelAttrReset(m_mdl1, 1);                                             \
        Hu3DModelAttrReset(m_mdl1, 0x40000002);                                    \
        s16 mdl = m_mdl2;                                                          \
        Hu3DMotionShiftSet(mdl, m_motion[0], 0.0f, 2.0f, 0x40000005);              \
        Hu3DMotionSpeedSet(mdl, 2.0f);                                             \
    } else {                                                                       \
        m_scale = 1.0f;                                                            \
    }                                                                              \
    m_flee = flee;                                                                 \
    m_fleeAngle = angle;                                                           \
    m_active = 0;

void m517::CChoro::deactivate(u8 flee, float angle)
{
    CHORO_DEACTIVATE_BODY(flee, angle)
}

inline void m517::CChoro::deactivateInl(u8 flee, float angle)
{
    CHORO_DEACTIVATE_BODY(flee, angle)
}

#pragma auto_inline off
void m517::CChoro::idle()
{
    if(m_type != -1 && !(m_time < m_wait)) {
        if(m_type == 0) {
            switch(m_dir) {
                case 0:
                    m_rot.y += (45.0f - m_rot.y) / 6.0f;
                    if(m_time2 < m_swing) {
                        break;
                    }
                    m_swing = 0.000015258789f * (float)(frand() & 0xFFFF);
                    m_time2 = 0.0f;
                    m_dir++;
                case 1:
                    m_rot.y += (-45.0f - m_rot.y) / 6.0f;
                    if(m_time2 < m_swing) {
                        break;
                    }
                    m_swing = 0.000015258789f * (float)(frand() & 0xFFFF);
                    m_time2 = 0.0f;
                    m_dir = 0;
            }
        } else {
            if(m_motionStarted == 0) {
                s16 mdl = m_mdl2;
                Hu3DMotionShiftSet(mdl, m_motion[1], 0.0f, 8.0f, 0);
                Hu3DMotionStartEndSet(mdl, 0.0f, 10.0f);
                m_motionStarted = 1;
            } else {
                s16 mdl = m_mdl2;
                if(Hu3DMotionTimeGet(mdl) >= 10.0f) {
                    Hu3DModelAttrSet(mdl, 0x40000002);
                }
            }
            float ang = (3.141592653589793 * (360.0f * m_time2 * m_freq)) / 180.0;
            m_pos.y = -20.0 + (10.0 * sin(ang));
        }
        m_time2 += 1.0 / 60.0;
    }
}
#pragma auto_inline reset

static float fn_1_1174C(float from, float to, float rate)
{
    float diff = fmod(to - from, 360.0);
    if(diff < 0.0f) {
        diff += 360.0f;
    }
    if(diff > 180.0f) {
        diff -= 360.0f;
    }
    float res = fmod(from + (rate * diff), 360.0);
    if(res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

void m517::CChoro::update()
{
    checkFlee();
    if(m_active != 0) {
        switch(m_state) {
            case 0:
                m_time += 1.0 / 60.0;
                if(m_time < m_delay) {
                    break;
                }
                m_time = 0.0f;
                resetPopModel();
                {
                    HuVecF pos = m_pos;
                    pos.y = 0.0f;
                    if(m_type != -1) {
                        HuVecF sePos = pos;
                        playSe(0x6F5, &sePos);
                    }
                }
                m_state++;
            case 1:
                if(Hu3DMotionEndCheck(m_mdl0) == 0) {
                    break;
                }
                m_time = 0.0f;
                m_state++;
            case 2:
                m_time += 1.0 / 60.0;
                if(m_time < m_wait) {
                    break;
                }
                m_state++;
            case 3: {
                s16 mdl = m_mdl2;
                Hu3DModelAttrReset(mdl, 1);
                Hu3DMotionShiftSet(mdl, m_motion[0], 0.0f, 8.0f, 0);
                Hu3DModelAttrReset(mdl, 0x40000002);
                Hu3DMotionSpeedSet(mdl, 1.0f);
                Hu3DModelAttrSet(m_mdl0, 1);
                Hu3DMotionTimeSet(m_mdl1, 0.0f);
                Hu3DModelAttrReset(m_mdl1, 1);
                HuVecF pos = m_pos;
                pos.y = 0.0f;
                CChoroDust *dust = m_dust.get();
                dust->reset(&pos);
                m_swing = 0.000015258789f * (float)(frand() & 0xFFFF);
                m_time = 0.0f;
                HuVecF sePos = m_pos;
                playSe(0x6F6, &sePos);
                m_state++;
            }
            case 4:
                m_time += 1.0 / 60.0;
                m_pos.y += (-20.0f - m_pos.y) / 6.0f;
                if(m_time < 0.5f) {
                    break;
                }
                m_wait = 0.5f + (0.5f * (0.000015258789f * (float)(frand() & 0xFFFF)));
                m_time2 = 0.0f;
                m_freq = 2.0f * (0.000015258789f * (float)(frand() & 0xFFFF));
                m_duration = 3.0f + (2.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
                m_time = 0.0f;
                Hu3DMotionShiftSet(m_mdl2, m_motion[2], 0.0f, 32.0f, 0x40000001);
                m_state++;
            case 5:
                m_time += 1.0 / 60.0;
                idle();
                if(m_time < m_duration) {
                    break;
                }
                {
                    HU3DMODELID mdl = m_mdl2;
                    Hu3DMotionShiftSet(mdl, m_motion[0], 0.0f, 2.0f, 0x40000005);
                    Hu3DMotionSpeedSet(mdl, 2.0f);
                    Hu3DModelAttrReset(mdl, 0x40000002);
                }
                Hu3DModelAttrReset(m_mdl1, 0x40000002);
                m_time = 0.0f;
                m_state++;
            case 6:
                m_active = 0;
        }
    } else if(m_state <= 2) {
        if(m_visible == 1) {
            m_scale += (-m_scale) / 24.0f;
            if(m_scale < 0.2f) {
                s16 mdl = m_mdl2;
                Hu3DMotionShiftSet(mdl, m_motion[0], 0.0f, 2.0f, 0x40000005);
                Hu3DMotionSpeedSet(mdl, 2.0f);
                Hu3DModelAttrSet(mdl, 0x40000002);
                Hu3DModelAttrSet(mdl, 1);
                Hu3DModelAttrReset(mdl, 0x40000004);
                m_state = 0;
                m_visible = 0;
                Hu3DModelAttrSet(m_mdl0, 1);
                Hu3DModelScaleSet(m_mdl0, 1.0f, 1.0f, 1.0f);
                m_scale = 1.0f;
            } else {
                Hu3DModelScaleSet(m_mdl0, m_scale, m_scale, m_scale);
            }
        }
    } else {
        m_pos.y += (-200.0f - m_pos.y) / 48.0f;
        if(m_flee != 0) {
            m_rot.y = fn_1_1174C(m_rot.y, m_fleeAngle, 0.5f);
        } else {
            m_rot.y += (-m_rot.y) / 12.0f;
        }
        if(m_visible == 1 && m_pos.y < -180.0f) {
            s16 mdl = m_mdl2;
            Hu3DModelAttrSet(mdl, 0x40000002);
            Hu3DModelAttrSet(mdl, 1);
            Hu3DModelAttrReset(mdl, 0x40000004);
            m_state = 0;
            m_visible = 0;
        }
    }
    m_mdl2.setPos(m_pos);
    m_mdl2.setRot(m_rot);
    if(m_proc != 0) {
        (this->*m_proc)();
    }
}

void m517::CChoro::collide(CChoro *choro, CPlayer *player)
{
    if(player->m_isSolo == 0 && choro->getActive() != 0) {
        HuVecF diff;
        HuVecF *cq;
        HuVecF *pq;
        pq = &player->getSphere()->m_pos;
        cq = choro->getPos();
        VECSubtract(cq, pq, &diff);
        float r = 2.0f * choro->getRadius();
        if(getVecMag(&diff) < r) {
            player->hitChoro(choro);
        }
    }
}

void m517::CChoro::checkFlee()
{
    if(m_active != 0) {
        HuVecF target = CStage::GetSingletonPtr()->getPos();
        HuVecF diff;
        VECSubtract(&target, &m_pos, &diff);
        float mag = getVecMag(&diff);
        if(!(mag > 200.0f)) {
            float angle = 180.0 * (atan2(diff.x, diff.z) / 3.141592653589793);
            deactivateInl(1, angle);
        }
    }
}

m517::CChoroMgr::CChoroMgr()
    : m_timer(0.0f),
    m_count(0)
{
    for(int i = 0; i < 12; i++) {
        ((float *)&m_slot[i])[0] = 0.0f;
        ((float *)&m_slot[i])[1] = 0.0f;
        ((float *)&m_slot[i])[2] = 0.0f;
    }
    MgrProc proc = &procNone;
    m_proc = proc;
}

m517::CChoroMgr::~CChoroMgr()
{
}

void m517::CChoroMgr::set_phase(int phase)
{
    switch(phase) {
        case 0: {
            MgrProc proc = &procIntro;
            m_proc = proc;
            m_phaseBit &= ~(1 << phase);
            return;
        }
        case 1: {
            MgrProc proc = &procStop;
            m_proc = proc;
            m_phaseBit &= ~(1 << phase);
            return;
        }
        case 2: {
            MgrProc proc = &procSpawn;
            m_proc = proc;
            m_phaseBit &= ~(1 << phase);
            return;
        }
        case 3: {
            MgrProc proc = &procNone;
            m_proc = proc;
            fn_1_1342C(this);
            m_phaseBit &= ~(1 << phase);
            return;
        }
        case 4:
            m_phaseBit &= ~(1 << phase);
    }
}

void m517::CChoroMgr::on_update()
{
    if(m_proc != 0) {
        (this->*m_proc)();
    }
}

void m517::CChoroMgr::procIntro()
{
    static int s_frame = 0;
    static int s_spawned = 0;
    m_timer += 1.0 / 60.0;
    if((float)s_frame == 72.0f && s_spawned == 0) {
        CSet<CChoro> *set = CSet<CChoro>::GetSet();
        CChoro *choro = set->Begin();
        for(int i = -1; i < 2; i++) {
            HuVecF pos;
            pos.x = (float)(150.0f * i);
            pos.y = 0.0f;
            pos.z = 0.0f;
            choro->activateInl(-1, 0.0f);
            choro->setPosInl(&pos);
            choro = choro->next();
        }
        s_spawned = 1;
    }
    s_frame++;
}

void m517::CChoroMgr::procStop()
{
    CSet<CChoro> *set = CSet<CChoro>::GetSet();
    CChoro *choro = set->Begin();
    for(int i = 0; i < 3; i++) {
        choro->deactivateInl(0, 0.0f);
        choro = choro->next();
    }
}

void m517::CChoroMgr::procSpawn()
{
    m_timer += 1.0 / 60.0;
    if(m_timer > 5.0f) {
        m_count++;
        if(m_count > 12) {
            m_count = 12;
        }
        spawn();
        m_timer = 0.0f;
    }
}

void m517::CChoroMgr::procNone()
{
}

void m517::CChoroMgr::spawn()
{
    CSet<CChoro> *set = CSet<CChoro>::GetSet();
    CChoro *first = set->Begin();
    CChoro *end = set->End();
    int spawned = 0;
    int idx = 0;
    CChoro *choro = first;
    while(choro != end && spawned < m_count) {
        HuVecF pos;
        if((u8)choro->m_active == 0) {
            bool found = findPos(first, end, &pos);
            if(found) {
                ((float *)&m_slot[idx])[0] = pos.x;
                ((float *)&m_slot[idx])[1] = pos.y;
                ((float *)&m_slot[idx])[2] = pos.z;
                float delay = CRandom::irandom() & 3;
                choro->activateInl(0, delay);
                choro->setPosInl(&pos);
                spawned++;
            }
        }
        choro = choro->next();
        idx++;
    }
}

bool m517::CChoroMgr::findPos(CChoro *first, CChoro *end, HuVecF *out)
{
    CStage *stage = CStage::GetSingletonPtr();
    float radius = 400.0f;
    for(int attempt = 0; attempt < 5; attempt++) {
        HuVecF cand;
        cand.x = radius * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f));
        cand.y = 0.0f;
        cand.z = radius * (0.000030517578f * ((float)(frand() & 0xFFFF) - 32768.0f));
        u8 ok = 1;
        int idx = 0;
        for(CChoro *choro = first; choro != end; choro = choro->next(), idx++) {
            if((u8)choro->m_active != 0) {
                HuVecF diff;
                VECSubtract(&m_slot[idx], &cand, &diff);
                float d = VECMag(&diff);
                if(d < 200.0f) {
                    ok = 0;
                }
            }
        }
        if(ok == 1) {
            out->x = cand.x;
            out->y = cand.y;
            out->z = cand.z;
            return 1;
        }
    }
    return 0;
}

static void fn_1_1342C(m517::CChoroMgr *mgr)
{
    m517::CChoro *choro;
    CSet<m517::CChoro> *set = CSet<m517::CChoro>::GetSet();
    choro = set->Begin();
    m517::CChoro *end = set->End();
    for(; choro != end; choro = choro->next()) {
        choro->deactivateInl(0, 0.0f);
    }
}

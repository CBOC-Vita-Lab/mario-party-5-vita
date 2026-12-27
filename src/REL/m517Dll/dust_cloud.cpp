// structdiff review 2026-12-19: fn_1_1A678 / fn_1_1AE48 (the CDustCloudA/B destructors) differ only by vtable relocations
// (__vt__ of the cloud and of CGameObject resolve to other units' symbols). VARS OK.
#include "REL/m501/m501_math.h"
#include <string.h>
#include <math.h>
#include "game/hu3d.h"
#include "game/data.h"
extern "C" {
#include "game/frand.h"
#include "game/sprite.h"
}
#include "REL/m517Dll/random.h"
#include "REL/m517Dll/dust_cloud.h"

extern "C" void fn_1_1A4D4(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    m517::CDustCloudA *cloud = (m517::CDustCloudA *)particle->work;
    cloud->update(mtx);
}

m517::CDustCloudA::CDustCloudA(HuVecF *pos, GXColor color, int count)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0011, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    // NONMATCHING: original keeps the raw (not sign-extended) call result in the register (header returns s16): 1 instruction (mr) fewer here
    int mdl = Hu3DParticleCreate(m_anim, count);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_1A4D4);
    Hu3DParticleColSet(mdl, color.r, color.g, color.b);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_mdl = mdl;
}

m517::CDustCloudA::~CDustCloudA()
{
    m_particle->work = 0;
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CDustCloudA::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CDustCloudA::update(Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[m_mdl];
    HU3DPARTICLE *particle = m_particle;
    HU3DPARTICLEDATA *p;
    int i;
    if(particle->count == 0) {
        p = particle->data;
        for(i = 0; i < particle->maxCnt; i++, p++) {
            p->vel.x = sin(0.017453292f * ((360.0f * i) / particle->maxCnt));
            p->vel.y = p->accel.y = 0.27240694444444447 * (10.0f + (30.0f * (0.000015258789f * (float)(frand() & 0xFFFF))));
            p->vel.z = cos(0.017453292f * ((360.0f * i) / particle->maxCnt));
            p->scale = 200.0f;
            p->pos.x = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
            p->pos.y = 0.0f;
            p->pos.z = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
            p->color.a = 0;
            p->time = 0;
            p->parManId = (CRandom::irandom() & 0xF) + 0xF;
            p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
        }
    }
    u8 allDone = 1;
    p = particle->data;
    for(i = 0; i < particle->maxCnt; i++, p++) {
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
    if(allDone) {
        delete this;
    }
}

extern "C" void fn_1_1AC90(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    m517::CDustCloudB *cloud = (m517::CDustCloudB *)particle->work;
    cloud->update(mtx);
}

m517::CDustCloudB::CDustCloudB(HuVecF *pos)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x4B0011, HU_MEMNUM_OVL, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    // NONMATCHING: original keeps the raw (not sign-extended) call result in the register (header returns s16): 1 instruction (mr) fewer here
    int mdl = Hu3DParticleCreate(m_anim, 6);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_1AC90);
    Hu3DParticleColSet(mdl, 0xF0, 0xE0, 0x80);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 0);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_mdl = mdl;
    initParticles(m_particle);
}

m517::CDustCloudB::~CDustCloudB()
{
    m_particle->work = 0;
    Hu3DModelKill(m_mdl);
    HuSprAnimKill(m_anim);
}

void m517::CDustCloudB::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m517::CDustCloudB::initParticles(HU3DPARTICLE *particle)
{
    HU3DPARTICLEDATA *p = particle->data;
    for(int i = 0; i < particle->maxCnt; i++, p++) {
        p->vel.x = sin(0.017453292f * ((360.0f * i) / particle->maxCnt));
        p->vel.y = p->accel.y = 0.27240694444444447 * (10.0f + (15.0f * (0.000015258789f * (float)(frand() & 0xFFFF))));
        p->vel.z = cos(0.017453292f * ((360.0f * i) / particle->maxCnt));
        p->scale = 50.0f;
        p->pos.x = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        p->pos.y = 0.0f;
        p->pos.z = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        p->color.a = 0;
        p->time = 0;
        p->parManId = (CRandom::irandom() & 0xF) + 0xF;
        p->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(frand() & 0xFFFF)));
    }
}

void m517::CDustCloudB::update(Mtx mtx)
{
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
    if(allDone) {
        delete this;
    }
}

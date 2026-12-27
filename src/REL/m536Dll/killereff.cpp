#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/data.h"
#include "REL/m536/killereff.h"
#include "REL/m501/m501_random.h"

static ANIMDATA *lbl_1_bss_A28;

CLinkList<m536::CKillerEffSpark> m536::CKillerEffSpark::s_list;
CLinkList<m536::CKillerEffRing> m536::CKillerEffRing::s_list;
CLinkList<m536::CKillerEffBurst> m536::CKillerEffBurst::s_list;

// VARS OK (fn_1_73BC ctor; fn_1_74C0 CSingleton dtor; fn_1_754C dtor): only vtable / ms_pointer / s_objectList symbol names.
m536::CKillerEff::CKillerEff()
{
    lbl_1_bss_A28 = HuSprAnimRead(HuDataSelHeapReadNum(0x5E000E, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_A28);
}

m536::CKillerEff::~CKillerEff()
{
    CKillerEffSpark::Close();
    CKillerEffRing::Close();
    CKillerEffBurst::Close();
    HuSprAnimKill(lbl_1_bss_A28);
}

void m536::CKillerEff::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m536::CKillerEff::on_update()
{
    CKillerEffSpark::UpdateAll();
    CKillerEffRing::UpdateAll();
    CKillerEffBurst::UpdateAll();
}

m536::CKillerEffSpark::CKillerEffSpark(HuVecF *pos)
{
    s_list.InsertBack(this);
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 100.0f);
    Hu3DParticleHookSet(m_model, ParticleHook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk = 0;
}

m536::CKillerEffSpark::~CKillerEffSpark()
{
    Hu3DModelKill(m_model);
}

void m536::CKillerEffSpark::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

void m536::CKillerEffSpark::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
}

void m536::CKillerEffSpark::Update(CKillerEffSpark *eff)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[eff->m_model].hookData;
    if(particle->dataCnt < 0) {
        delete eff;
    }
}

void m536::CKillerEffSpark::ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *init;
    HU3DPARTICLEDATA *d;
    int g;
    int b;
    int a;
    int count;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    count = 0;
    if(particleP->count == 0) {
        for(init=particleP->data; init != end; init++) {
            init->vel.x = 5.0f*(CRandom::randomMantissa()-0.5f);
            init->vel.y = 5.0f*(CRandom::randomMantissa()-0.5f);
            init->vel.z = 5.0f*(CRandom::randomMantissa()-0.5f);
            init->pos.x = init->pos.y = init->pos.z = 0.0f;
            init->color.r = 0xFF;
            init->color.g = 0x80;
            init->color.b = 0;
            init->color.a = 0xFF;
        }
    }
    for(d=particleP->data; d != end; d++) {
        VECAdd(&d->vel, &d->pos, &d->pos);
        d->color.r = 0xFF;
        g = d->color.g;
        g += 0x20;
        if(g > 0xFF) {
            g = 0xFF;
        }
        d->color.g = g;
        b = d->color.b;
        b += 0x20;
        if(b > 0xFF) {
            b = 0xFF;
        }
        d->color.b = b;
        a = d->color.a;
        a -= 8;
        if(a < 0) {
            a = 0;
            d->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        d->color.a = a;
        count++;
    }
    particleP->emitCnt = count;
}

m536::CKillerEffRing::CKillerEffRing(HuVecF *pos, float rotY)
{
    s_list.InsertBack(this);
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 32);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelRotSet(m_model, 0.0f, rotY, 0.0f);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 0.0f);
    Hu3DParticleHookSet(m_model, ParticleHook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk = 0;
}

m536::CKillerEffRing::~CKillerEffRing()
{
    Hu3DModelKill(m_model);
}

void m536::CKillerEffRing::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

void m536::CKillerEffRing::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
}

void m536::CKillerEffRing::Update(CKillerEffRing *eff)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[eff->m_model].hookData;
    if(particle->dataCnt < 0) {
        delete eff;
    }
}

void m536::CKillerEffRing::ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *init;
    HU3DPARTICLEDATA *d;
    int a;
    int count;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if(particleP->count == 0) {
        for(init=particleP->data; init != end; init++) {
            float angle = M_PI*((360.0f*CRandom::randomMantissa())-180.0f)/180.0;
            init->vel.x = 10.0*cos(angle);
            init->vel.y = 10.0*sin(angle);
            init->vel.z = 0.0f;
            init->pos.x = 0.0f;
            init->pos.y = 0.0f;
            init->pos.z = 0.0f;
            init->color.r = 0xE0;
            init->color.g = 0xE8;
            init->color.b = 0xFF;
            init->color.a = 0x80;
            init->scale = 150.0f;
        }
    }
    count = 0;
    for(d=particleP->data; d != end; d++) {
        VECAdd(&d->vel, &d->pos, &d->pos);
        d->vel.x *= 0.95;
        d->vel.y *= 0.95;
        d->vel.z *= 0.95;
        a = d->color.a;
        a -= 4;
        if(a < 0) {
            a = 0;
            d->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        d->color.a = a;
        count++;
    }
    particleP->emitCnt = count;
}

m536::CKillerEffBurst::CKillerEffBurst(HuVecF *pos)
{
    s_list.InsertBack(this);
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 32);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelRotSet(m_model, 0.0f, 0.0f, 0.0f);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 0.0f);
    Hu3DParticleHookSet(m_model, ParticleHook);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_unk = 0;
}

m536::CKillerEffBurst::~CKillerEffBurst()
{
    Hu3DModelKill(m_model);
}

void m536::CKillerEffBurst::Close()
{
    while(!s_list.IsEmpty()) {
        delete s_list.Last();
    }
}

void m536::CKillerEffBurst::UpdateAll()
{
    ExecList((CLinkNodeBase *)&s_list, Update);
}

void m536::CKillerEffBurst::Update(CKillerEffBurst *eff)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[eff->m_model].hookData;
    if(particle->dataCnt < 0) {
        delete eff;
    }
}

static HuVecF lbl_1_data_314 = { 0, 0, 10 };

void m536::CKillerEffBurst::ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    Mtx mx;
    Mtx my;
    HuVecF tmp;
    HU3DPARTICLEDATA *init;
    HU3DPARTICLEDATA *d;
    int r;
    int g;
    int a;
    int count;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if(particleP->count == 0) {
        for(init=particleP->data; init != end; init++) {
            float ax = (360.0f*CRandom::randomMantissa())-180.0f;
            float ay = (360.0f*CRandom::randomMantissa())-180.0f;
            MTXRotRad(mx, 'x', 0.017453292f*ax);
            MTXRotRad(my, 'y', 0.017453292f*ay);
            MTXConcat(mx, my, mx);
            MTXMultVec(mx, &lbl_1_data_314, &tmp);
            init->vel.x = tmp.x;
            init->vel.y = tmp.y;
            init->vel.z = tmp.z;
            init->pos.x = 0.0f;
            init->pos.y = 0.0f;
            init->pos.z = 0.0f;
            init->color.r = 0xE0;
            init->color.g = 0xE8;
            init->color.b = 0;
            init->color.a = 0xFF;
            init->scale = 50.0f;
        }
    }
    count = 0;
    for(d=particleP->data; d != end; d++) {
        VECAdd(&d->vel, &d->pos, &d->pos);
        d->vel.x *= 0.95;
        d->vel.y *= 0.95;
        d->vel.z *= 0.95;
        r = d->color.r;
        r -= 8;
        if(r < 0) {
            r = 0;
        }
        d->color.r = r;
        g = d->color.g;
        g -= 0x10;
        if(g < 0) {
            g = 0;
        }
        d->color.g = g;
        a = d->color.a;
        a -= 8;
        if(a < 0) {
            a = 0;
            d->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        d->color.a = a;
        d->scale += 5.0f;
        count++;
    }
    particleP->emitCnt = count;
}

void m536::CKillerEffSpark::ExecList(CLinkNodeBase *list, void (*func)(CKillerEffSpark *))
{
    CKillerEffSpark *end = (CKillerEffSpark *)list;
    CKillerEffSpark *begin = (CKillerEffSpark *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CKillerEffRing::ExecList(CLinkNodeBase *list, void (*func)(CKillerEffRing *))
{
    CKillerEffRing *end = (CKillerEffRing *)list;
    CKillerEffRing *begin = (CKillerEffRing *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CKillerEffBurst::ExecList(CLinkNodeBase *list, void (*func)(CKillerEffBurst *))
{
    CKillerEffBurst *end = (CKillerEffBurst *)list;
    CKillerEffBurst *begin = (CKillerEffBurst *)list->getNextNode();
    ExecList(begin, end, func);
}

void m536::CKillerEffBurst::ExecList(CKillerEffBurst *begin, CKillerEffBurst *end, void (*func)(CKillerEffBurst *))
{
    while(begin != end) {
        // ORIGINAL BUG: func may delete begin, the next node is read from the freed node afterwards
#ifdef TARGET_PC
        CKillerEffBurst *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

void m536::CKillerEffRing::ExecList(CKillerEffRing *begin, CKillerEffRing *end, void (*func)(CKillerEffRing *))
{
    while(begin != end) {
        // ORIGINAL BUG: func may delete begin, the next node is read from the freed node afterwards
#ifdef TARGET_PC
        CKillerEffRing *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

void m536::CKillerEffSpark::ExecList(CKillerEffSpark *begin, CKillerEffSpark *end, void (*func)(CKillerEffSpark *))
{
    while(begin != end) {
        // ORIGINAL BUG: func may delete begin, the next node is read from the freed node afterwards
#ifdef TARGET_PC
        CKillerEffSpark *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

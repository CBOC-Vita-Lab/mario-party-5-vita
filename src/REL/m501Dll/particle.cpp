#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/data.h"
#include "REL/m501/particle.h"
#include "REL/m501/asiato.h"
#include "REL/m501/m501_random.h"

static ANIMDATA *lbl_1_bss_D0;
static int lbl_1_bss_D4; // unreferenced (gap in the original bss)

extern "C" void fn_1_A810(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
extern "C" void fn_1_AAA4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);

// RGB color per aisu type
static const u8 lbl_1_rodata_1B0[8][3] = {
    { 0xF9, 0xB5, 0xCD },
    { 0xF1, 0xD4, 0xA3 },
    { 0x6B, 0xC0, 0xB7 },
    { 0x94, 0x61, 0x3E },
    { 0x74, 0xE4, 0x82 },
    { 0xF0, 0xDF, 0x6F },
    { 0xFF, 0xB0, 0x6C },
    { 0xF1, 0xD4, 0xA3 }
};

m501::CParticle::CParticle()
    : m_model(0x3B0007)
{
    lbl_1_bss_D0 = HuSprAnimRead(HuDataSelHeapReadNum(0x3B0008, 0x10000000, HEAP_MODEL));
    m501::CAsiatoMan::init();
}

m501::CParticle::~CParticle()
{
    m501::CAsiatoMan::close();
}

void m501::CParticle::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m501::CParticle::on_update()
{
    m501::CAsiatoMan::update();
}

CModel &m501::CParticle::getInstance()
{
    return CSingleton<CParticle>::GetSingletonPtr()->m_model;
}

void m501::CParticle::createFallParticle(HuVecF *pos, int type)
{
    HU3DMODELID mdl = Hu3DParticleCreate(lbl_1_bss_D0, 0x20);
    Hu3DModelPosSetV(mdl, pos);
    Hu3DParticleScaleSet(mdl, 1.0f);
    Hu3DParticleHookSet(mdl, fn_1_A810);
    HU3DMODEL *model = &Hu3DData[mdl];
    *(const u8 **)&model->motShapeWork.start = lbl_1_rodata_1B0[type];
}

void m501::CParticle::createTakeParticle(HuVecF *pos, int type)
{
    HU3DMODELID mdl = Hu3DParticleCreate(lbl_1_bss_D0, 0x20);
    Hu3DModelPosSetV(mdl, pos);
    Hu3DParticleScaleSet(mdl, 1.0f);
    Hu3DParticleHookSet(mdl, fn_1_AAA4);
    HU3DMODEL *model = &Hu3DData[mdl];
    *(const u8 **)&model->motShapeWork.start = lbl_1_rodata_1B0[type];
}

extern "C" void fn_1_A810(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if(particleP->count == 0) {
        const u8 *color = *(const u8 **)&modelP->motShapeWork.start;
        HU3DPARTICLEDATA *p;
        for(p = particleP->data; p != end; p++) {
            p->pos.x = 0;
            p->pos.y = 0;
            p->pos.z = 0;
            float angle = CRandom::frandom(-3.1415927f, 3.1415927f);
            float speed = CRandom::frandom(10, 20);
            p->vel.x = speed*sin(angle);
            p->vel.y = CRandom::frandom(10, 20);
            p->vel.z = speed*cos(angle);
            p->color.r = color[0];
            p->color.g = color[1];
            p->color.b = color[2];
            p->scale = 20;
        }
    }
    int count = 0;
    HU3DPARTICLEDATA *p;
    for(p = particleP->data; p != end; p++) {
        if(p->scale != 0) {
            VECAdd(&p->vel, &p->pos, &p->pos);
            p->vel.x *= 0.999f;
            p->vel.y -= 3;
            p->vel.z *= 0.999f;
            if(p->pos.y <= 1) {
                p->pos.y = 1;
                p->vel.y *= -0.8f;
            }
            p->scale -= 1.25f;
            if(p->scale <= 0) {
                p->scale = 0;
            }
            count++;
        }
    }
    particleP->emitCnt = (s16)count;
}

extern "C" void fn_1_AAA4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if(particleP->count == 0) {
        const u8 *color = *(const u8 **)&modelP->motShapeWork.start;
        HU3DPARTICLEDATA *p;
        for(p = particleP->data; p != end; p++) {
            p->pos.x = 0;
            p->pos.y = 0;
            p->pos.z = 0;
            float angle = CRandom::frandom(-3.1415927f, 3.1415927f);
            float speed = CRandom::frandom(10, 20);
            p->vel.x = speed*sin(angle);
            p->vel.z = speed*cos(angle);
            p->vel.y = 0;
            p->color.r = color[0];
            p->color.g = color[1];
            p->color.b = color[2];
            p->scale = 20;
        }
    }
    int count = 0;
    HU3DPARTICLEDATA *p;
    for(p = particleP->data; p != end; p++) {
        if(p->scale != 0) {
            VECAdd(&p->vel, &p->pos, &p->pos);
            p->vel.x *= 0.999f;
            p->vel.z *= 0.999f;
            p->scale -= 2;
            if(p->scale <= 0) {
                p->scale = 0;
            }
            count++;
        }
    }
    particleP->emitCnt = (s16)count;
}

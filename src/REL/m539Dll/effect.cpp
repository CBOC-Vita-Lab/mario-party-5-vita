#include "REL/m501/m501_math.h"
#include "REL/m539Dll.h"

extern "C" void DCStoreRangeNoSync(void *addr, u32 nBytes);

void m539::CBurstEffect::HookFunc(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    CBurstEffect *self = (CBurstEffect *)particle->work;
    self->update(mtx);
}

// NONMATCHING: the original sign-extends the model id (extsh) before each call; here the s16 local is passed as is (same value)
m539::CBurstEffect::CBurstEffect(HuVecF *pos)
{
    m_anim = HuSprAnimRead(HuDataSelHeapReadNum(0x61000C, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(m_anim);
    HU3DMODELID model = Hu3DParticleCreate(m_anim, 0x10);
    m_particle = (HU3DPARTICLE *)Hu3DData[model].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(model, HookFunc);
    Hu3DParticleColSet(model, 0xF0, 0xF0, 0xF0);
    Hu3DParticleTPLvlSet(model, 0.0f);
    Hu3DParticleBlendModeSet(model, 0);
    Hu3DModelLayerSet(model, 5);
    Hu3DModelPosSet(model, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(model, 0.0f, 0.0f, 0.0f);
    m_model = (s16)model;
    m_done = 1;
    initParticles(m_particle);
    Hu3DModelAttrSet(model, 1);
    Hu3DModelPosSet(m_model, pos->x, pos->y, pos->z);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    m_done = 0;
    Hu3DModelAttrReset(m_model, 1);
}

m539::CBurstEffect::~CBurstEffect()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
    HuSprAnimKill(m_anim);
}

void m539::CBurstEffect::initParticles(HU3DPARTICLE *particle)
{
    HU3DPARTICLEDATA *data = particle->data;
    int i;
    for (i = 0; i < particle->maxCnt; i++, data++) {
        data->vel.x = sin(0.017453292f * ((360.0f * (float)i) / (float)particle->maxCnt));
        data->vel.y = cos(0.017453292f * ((360.0f * (float)i) / (float)particle->maxCnt));
        data->vel.z = 0.0f;
        data->scale = 50.0f;
        data->pos.x = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        data->pos.y = 100.0f * (0.01f * ((float)(CRandom::irandom() & 0x3F) - 31.0f));
        data->pos.z = 0.0f;
        data->color.a = 0;
        data->time = 0;
        data->parManId = (CRandom::irandom() & 0xF) + 0xF; // used as the alpha fade-in speed
        data->zRot = 0.017453292f * CRandom::frandom(0.0f, 360.0f);
    }
}

void m539::CBurstEffect::update(Mtx mtx)
{
    HU3DMODEL *model;
    HU3DPARTICLE *particle;
    HU3DPARTICLEDATA *data;
    u8 done;
    int i;

    if (m_done == 0) {
        model = &Hu3DData[m_model];
        particle = m_particle;
        done = 1;
        data = particle->data;
        for (i = 0; i < particle->maxCnt; i++, data++) {
            if (data->time != 2) {
                if (data->time == 0) {
                    data->color.a = data->color.a + data->parManId;
                    if (data->color.a >= 0xDC) {
                        data->color.a = 0xDC;
                        data->time++;
                    }
                }
                else if (data->color.a > 0x10) {
                    data->color.a -= 0x10;
                }
                else {
                    data->color.a = 0;
                    data->time++;
                }
                data->scale += 2.5;
                data->pos.x += 0.016666666666666666 * (100.0f * (1.5f * data->vel.x));
                data->pos.y += 0.016666666666666666 * (100.0f * (1.5f * data->vel.y));
                done = 0;
            }
        }
        DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3DPARTICLEDATA));
        m_done = done;
        if (m_done != 0) {
            Hu3DModelAttrSet(m_model, 1);
        }
    }
}

#include <math.h>
#include <string.h>
extern "C" {
#include "game/frand.h"
}
#include "game/hu3d.h"
#include "REL/m513Dll.h"
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif

extern "C" void fn_1_72AC(m513::CTaimatsu *taimatsu, Mtx mtx);

// Hook of the torch particle: update all particles
extern "C" void fn_1_6D0C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    m513::CTaimatsu *taimatsu = (m513::CTaimatsu *)particleP->work;
    fn_1_72AC(taimatsu, mtx);
}

// VARS OK: only the ext of the particle id differs (orig mr after the call, ours extsh); orig keeps the anim pointer in one more register
m513::CTaimatsu::CTaimatsu(HuVecF *pos)
{
    m_time = 0;
    m_tick = 0;
    m_count = 1;
    int mdl = Hu3DParticleCreate(CPowerInd::GetSingletonPtr()->getTorchAnim(), 0x10);
    m_particle = (HU3DPARTICLE *)Hu3DData[mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_6D0C);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_6D0C); /* writes its own particles only */
#endif
    Hu3DParticleColSet(mdl, 0xE0, 0x60, 0x30);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 5);
    Hu3DModelPosSet(mdl, pos->x, pos->y, pos->z);
    Hu3DModelRotSet(mdl, 0, 0, 0);
    m_model = mdl;
    HU3DPARTICLEDATA *data = m_particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        data->time = 0;
    }
}

m513::CTaimatsu::~CTaimatsu()
{
    m_particle->work = 0;
    Hu3DModelKill(m_model);
}

void m513::CTaimatsu::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m513::CTaimatsu::on_update()
{
    m_time += 1.0 / 60.0;
    if (m_count < 0x10) {
        m_tick++;
        if ((m_tick & 3) == 0) {
            m_count++;
        }
    }
}

extern "C" void fn_1_7078(m513::CTaimatsu *taimatsu, HU3DPARTICLEDATA *data)
{
    data->vel.x = 0;
    data->vel.y = 0;
    data->vel.z = 0;
    data->scale = 50.0f;
    data->pos.x = 20.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f));
    data->pos.y = 0.5f * data->scale;
    data->pos.z = 20.0f * (0.000030517578f * ((float)(u16)frand() - 32768.0f));
    data->color.r = 0xE0;
    data->color.g = 0x60;
    data->color.b = 0x30;
    data->color.a = 0;
    data->time = 0;
    data->parManId = 0.5f * (7.0f + (15.0f * (0.000015258789f * (float)(u16)frand())));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(u16)frand()));
}

// NONMATCHING: STRUCT OK; register numbers / fp reg allocation only
extern "C" void fn_1_72AC(m513::CTaimatsu *taimatsu, Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[taimatsu->m_model];
    HU3DPARTICLE *particle = taimatsu->m_particle;
    HU3DPARTICLEDATA *data = particle->data;
    for (int i = 0; i < taimatsu->m_count; i++, data++) {
        if (data->time <= 2) {
            switch (data->time) {
            case 0:
                fn_1_7078(taimatsu, data);
                data->time++;
                // fallthrough
            case 1:
                data->color.a += data->parManId;
                if (data->color.a < 0xE6) {
                    break;
                }
                data->color.a = 0xFF;
                data->time++;
                // fallthrough
            case 2:
                data->color.a -= data->parManId;
                if (data->color.a > 0xF) {
                    break;
                }
                data->color.a = 0;
                data->time = 0;
                break;
            }
            data->scale -= 1.0 / 6.0;
            if (data->scale < 0) {
                data->scale = 0;
            }
            float prevVelY = data->vel.y;
            data->vel.y += 0.027240694850362426;
            if (data->vel.y > 0.5448138888888889) {
                data->vel.y = 0.5448139f;
            }
            prevVelY = 0.5f * (prevVelY + data->vel.y);
            data->pos.y += prevVelY;
            data->pos.x *= 0.95f;
            data->pos.z *= 0.95f;
            data->color.r = data->color.r * 0.999f;
            data->color.g = data->color.g * 0.999f;
            data->color.b = data->color.b * 0.999f;
        }
    }
    DCStoreRangeNoSync(particle->data, particle->maxCnt * sizeof(HU3DPARTICLEDATA));
}

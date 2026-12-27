#include "REL/m511Dll.h"
extern "C" {
#include "game/frand.h"
#ifdef TARGET_PC
#include "game/EnvelopeExec.h"
#endif
}

MG_SPEC m511::CEffect *CSingleton<m511::CEffect>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CCameraObj *CSingleton<m511::CCameraObj>::ms_pointer MG_SPEC_INIT;

extern "C" {
void fn_1_8488(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);
void fn_1_894C(m511::CGlow *glow, HU3DPARTICLEDATA *data);
void fn_1_8B8C(m511::CGlow *glow, Mtx mtx);
void fn_1_8EF4(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);
void fn_1_917C(m511::CStarGlow *glow, HU3DPARTICLEDATA *data);
void fn_1_93BC(m511::CStarGlow *glow, Mtx mtx);
void fn_1_9700(m511::CStarGlow *glow, HuVecF *pos, HuVecF *dir);
}

static inline void m511_setVec(HuVecF *v, double x, double y, double z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline m511::CGlow *GetGlow(HU3DPARTICLE *particle)
{
    return (m511::CGlow *)particle->work;
}

extern "C" void fn_1_8488(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    fn_1_8B8C(GetGlow(particle), mtx);
}

m511::CGlow::CGlow(CPlayer *player)
{
    m_player = player;
    m_time = 0.0f;
    m_done = 0;
    m_count = 0;
    m_num = 1;
    CEffect *effect = CEffect::GetSingletonPtr();
    int mdl = Hu3DParticleCreate(effect->GetAnim(), 8);
    m_particle = (HU3DPARTICLE *)Hu3DData[(s16)mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_8488);
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 6);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    m_pos = m_player->GetPos();
    m511_setVec(&m_rot, 0.0f, m_player->GetRotY(), 0.0f);
    HU3DPARTICLEDATA *data = m_particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        fn_1_894C(this, data);
    }
    m_model = mdl;
}

m511::CGlow::~CGlow()
{
    Hu3DModelKill(m_model);
}

void m511::CGlow::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m511::CGlow::on_update()
{
    m_pos = m_player->GetPos();
    m511_setVec(&m_rot, 0.0f, m_player->GetRotY(), 0.0f);
    if (m_done != 1) {
        m_count++;
        if ((m_count & 1) == 0) {
            m_num++;
            if (m_num >= 8) {
                m_num = 8;
            }
        }
        m_time += 0.016666666666666666;
        if (m_time > 3.0f) {
            m_done = 1;
        }
    }
}

extern "C" void fn_1_894C(m511::CGlow *glow, HU3DPARTICLEDATA *data)
{
    data->time = 0;
    data->parManId = (frand() & 0xF) + 7;
    data->pos.x = glow->m_pos.x + (50.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
    data->pos.y = 100.0f + glow->m_pos.y;
    data->pos.z = glow->m_pos.z + (50.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
    data->scale = 100.0f * (0.2f + (0.1f * (0.000015258789f * (float)(int)(u16)CRandom::irandom())));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(int)(u16)CRandom::irandom()));
    u32 col = frand();
    data->color.r = col;
    data->color.g = (col >> 8) & 0xFF;
    data->color.b = (col >> 16) & 0xFF;
    data->color.a = 0;
}

extern "C" void fn_1_8B8C(m511::CGlow *glow, Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[glow->m_model];
    HU3DPARTICLE *particle = glow->m_particle;
    u8 allDone = 1;
    int i;
    HU3DPARTICLEDATA *data;
    i = 0;
    data = particle->data;
    for (; (i < particle->maxCnt, i < glow->m_num); i++, data++) {
        if (data->time <= 1) {
            if (data->time == 0) {
                data->color.a += data->parManId;
                if (data->color.a > 0xE6) {
                    data->color.a = 0xFF;
                    data->time++;
                }
            }
            else {
                data->color.a -= data->parManId;
                if (data->color.a < 0x19) {
                    if (glow->m_done == 1) {
                        data->time++;
                    }
                    else {
                        data->time = 0;
                        data->parManId = (frand() & 0xF) + 7;
                        data->pos.x = glow->m_pos.x + (50.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
                        data->pos.y = 100.0f + glow->m_pos.y;
                        data->pos.z = glow->m_pos.z + (50.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
                        data->scale = 100.0f * (0.2f + (0.1f * (0.000015258789f * (float)(int)(u16)CRandom::irandom())));
                        data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(int)(u16)CRandom::irandom()));
                        u32 col = frand();
                        data->color.r = col;
                        data->color.g = (col >> 8) & 0xFF;
                        data->color.b = (col >> 16) & 0xFF;
                        data->color.a = 0;
                    }
                }
            }
            data->zRot += 0.08726646f;
            allDone = 0;
        }
    }
    if (allDone != 0) {
        delete glow;
    }
}

static inline m511::CStarGlow *GetStarGlow(HU3DPARTICLE *particle)
{
    return (m511::CStarGlow *)particle->work;
}

extern "C" void fn_1_8EF4(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx)
{
    fn_1_93BC(GetStarGlow(particle), mtx);
}

m511::CStarGlow::CStarGlow(HuVecF *pos)
{
    m_unk20 = 0;
    m_unk24 = 1;
    m_pos.x = pos->x;
    m_pos.y = pos->y;
    m_pos.z = pos->z;
    m_dir.x = 0.0f;
    m_dir.y = 0.0f;
    m_dir.z = 0.0f;
    CEffect *effect = CEffect::GetSingletonPtr();
    int mdl = Hu3DParticleCreate(effect->GetAnim(), 0x28);
    m_particle = (HU3DPARTICLE *)Hu3DData[(s16)mdl].hookData;
    m_particle->work = this;
    Hu3DParticleHookSet(mdl, fn_1_8EF4);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)fn_1_8EF4); // writes its own particles only
#endif
    Hu3DParticleColSet(mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleTPLvlSet(mdl, 0.0f);
    Hu3DParticleBlendModeSet(mdl, 1);
    Hu3DModelLayerSet(mdl, 7);
    Hu3DModelPosSet(mdl, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(mdl, 0.0f, 0.0f, 0.0f);
    HU3DPARTICLEDATA *data = m_particle->data;
    for (int i = 0; i < m_particle->maxCnt; i++, data++) {
        fn_1_917C(this, data);
    }
    m_model = mdl;
}

m511::CStarGlow::~CStarGlow()
{
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_917C(m511::CStarGlow *glow, HU3DPARTICLEDATA *data)
{
    data->time = 0;
    data->parManId = (frand() & 0xF) + 7;
    data->pos.x = glow->m_pos.x + (70.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
    data->pos.y = glow->m_pos.y;
    data->pos.z = glow->m_pos.z + (70.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
    data->scale = 100.0f * (0.2f + (0.3f * (0.000015258789f * (float)(int)(u16)CRandom::irandom())));
    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(int)(u16)CRandom::irandom()));
    u32 col = frand();
    data->vel.y = 0.0f;
    data->color.r = col;
    data->color.g = (col >> 8) & 0xFF;
    data->color.b = (col >> 16) & 0xFF;
    data->color.a = 0;
}

extern "C" void fn_1_93BC(m511::CStarGlow *glow, Mtx mtx)
{
    HU3DMODEL *model = &Hu3DData[glow->m_model];
    HU3DPARTICLE *particle = glow->m_particle;
    int i;
    HU3DPARTICLEDATA *data;
    i = 0;
    data = particle->data;
    for (; i < particle->maxCnt; i++, data++) {
        if (data->time != 0xFF) {
            if (data->time == 0) {
                data->color.a += 4;
                if (data->color.a > 0xFA) {
                    data->color.a = 0xFF;
                    data->time++;
                }
            }
            else {
                data->color.a -= data->parManId;
                if (data->color.a < 0x19) {
                    data->time = 0;
                    data->parManId = (frand() & 0xF) + 7;
                    data->pos.x = glow->m_pos.x + (70.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
                    data->pos.y = glow->m_pos.y;
                    data->pos.z = glow->m_pos.z + (70.0f * (0.000030517578f * ((float)(int)(u16)CRandom::irandom() - 32768.0f)));
                    data->scale = 100.0f * (0.2f + (0.3f * (0.000015258789f * (float)(int)(u16)CRandom::irandom())));
                    data->zRot = 0.017453292f * (360.0f * (0.000015258789f * (float)(int)(u16)CRandom::irandom()));
                    u32 col = frand();
                    data->vel.y = 0.0f;
                    data->color.r = col;
                    data->color.g = (col >> 8) & 0xFF;
                    data->color.b = (col >> 16) & 0xFF;
                    data->color.a = 0;
                }
            }
            data->zRot += 0.017453292f;
            float oldVel = data->vel.y;
            data->vel.y += -0.08172208658067717;
            oldVel = 0.5f * (oldVel + data->vel.y);
            data->pos.y += oldVel;
        }
    }
}

extern "C" void fn_1_9700(m511::CStarGlow *glow, HuVecF *pos, HuVecF *dir)
{
    glow->m_pos.x = pos->x;
    glow->m_pos.y = pos->y;
    glow->m_pos.z = pos->z;
    glow->m_dir.x = dir->x;
    glow->m_dir.y = dir->y;
    glow->m_dir.z = dir->z;
}

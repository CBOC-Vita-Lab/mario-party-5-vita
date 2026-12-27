#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/data.h"
#include "REL/mg_cpp/assert.h"
#include "REL/m568Dll.h"
#include "REL/m568Dll/effect.h"
#include "REL/m517Dll/random.h"
#ifdef TARGET_PC
extern "C" {
#include "game/EnvelopeExec.h"
}
#endif

// structdiff review 2026-12-19 (m568r): fn_1_B668/B7B4/B840 (CEffectMan ctor/dtor + weak copies) differ only in cross-unit symbol names
// (vtables data_23C/430, bss A10 CSingleton<CEffectMan>::ms_pointer, bss C s_objectList): VARS OK, STRUCT-equivalent.

using namespace m568;

static void killDust();
static void updateDust();
static void checkDust(CDustFx *fx);
static void dustHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void killBurst();
static void updateBurst();
static void checkBurst(CBurstFx *fx);
static void burstHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void snowHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
static void forEachDust(CLinkList<CDustFx> *list, void (*func)(CDustFx *));
static void forEachBurst(CLinkList<CBurstFx> *list, void (*func)(CBurstFx *));
static void iterBurst(CBurstFx *begin, CLinkNodeBase *end, void (*func)(CBurstFx *));
static void iterDust(CDustFx *begin, CLinkNodeBase *end, void (*func)(CDustFx *));

static void createModel(CEffectMan *man);

static ANIMDATA *lbl_1_bss_A28; // dust/burst sprite
static ANIMDATA *lbl_1_bss_A2C; // snow sprite
static int lbl_1_bss_A30;       // number of snow particles
static int lbl_1_bss_A34;       // number of active snow particles
static CLinkList<CDustFx> lbl_1_bss_A44;
static CLinkList<CBurstFx> lbl_1_bss_A58;

static HuVecF lbl_1_data_424 = { 0.0f, 0.0f, 0.0f };

// ---------------------------------------------------------------- CEffectMan

CEffectMan::CEffectMan()
{
    lbl_1_bss_A28 = HuSprAnimRead(HuDataSelHeapReadNum(0x7B0016, 0x10000000, HEAP_MODEL));
    lbl_1_bss_A2C = HuSprAnimRead(HuDataSelHeapReadNum(0x7B0015, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_A28);
    lbl_1_bss_A30 = lbl_1_bss_A34 = 0x200;
    createModel(this);
}

CEffectMan::~CEffectMan()
{
    Hu3DModelKill(m_model);
    killDust();
    killBurst();
    HuSprAnimKill(lbl_1_bss_A28);
}

static inline float clamp01(float v)
{
    if (v < 0.0f) {
        return 0.0f;
    }
    if (v > 1.0f) {
        return 1.0f;
    }
    return v;
}

void m568::setSnowDensity(float rate)
{
    rate = clamp01(rate);
    lbl_1_bss_A34 = (int)((float)lbl_1_bss_A30 * rate);
}

static inline float ratio(int v, int lo, int hi)
{
    float num = v - lo;
    float den = hi - lo;
    return num / den;
}

void CEffectMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    m_unk14 = 0;
}

void CEffectMan::on_update()
{
    if (CGameObject::GetGlobalPhase() == 2) {
        int lo = 0;
        int hi = 0x384;
        if (m_unk14 >= lo && m_unk14 <= hi) {
            float num = m_unk14 - lo;
            float den = hi - lo;
            setSnowDensity(1.0 - num / den);
        }
    } else if (CGameObject::GetGlobalPhase() == 3) {
        setSnowDensity(0.2f);
    }
    updateDust();
    updateBurst();
    m_unk14++;
}

static void createModel(CEffectMan *man)
{
    man->m_model = Hu3DParticleCreate(lbl_1_bss_A2C, (s16)lbl_1_bss_A30);
    Hu3DModelPosSetV(man->m_model, &lbl_1_data_424);
    Hu3DModelLayerSet(man->m_model, 7);
    Hu3DParticleScaleSet(man->m_model, 20.0f);
    Hu3DParticleHookSet(man->m_model, snowHook);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)snowHook); // writes its own particles only
#endif
}

static void snowHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HuVecF camPos, camTarget, camUp;
    Hu3DCameraPosGet(1, &camPos, &camTarget, &camUp);
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if (particleP->count == 1) {
        HU3DPARTICLEDATA *p;
        for (p = particleP->data; p != end; p++) {
            p->pos.x = camPos.x + 1500.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
            p->pos.y = camPos.y * CRandom::randomMantissa();
            p->pos.z = camPos.z - 6000.0f * CRandom::randomMantissa() - 1000.0f;
            p->vel.x = 3.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
            p->vel.y = -10.0f - 3.0f * CRandom::randomMantissa();
            p->vel.z = 3.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
            p->color.r = 0xE0;
            p->color.g = 0xE8;
            p->color.b = 0xFF;
        }
    }
    if (particleP->count != 0) {
        int count = 0;
        HU3DPARTICLEDATA *p;
        for (p = particleP->data; p != end; p++) {
            VECAdd(&p->vel, &p->pos, &p->pos);
            if (p->pos.y <= 0.0f || p->pos.z > camPos.z) {
                p->pos.x = camPos.x + 1500.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
                p->pos.y = camPos.y + 200.0f * CRandom::randomMantissa();
                p->pos.z = camPos.z - 6000.0f * CRandom::randomMantissa() - 1000.0f;
                p->vel.x = 3.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
                p->vel.y = -10.0f - 3.0f * CRandom::randomMantissa();
                p->vel.z = 3.0f * (2.0f * (CRandom::randomMantissa() - 0.5f));
            }
            if (lbl_1_bss_A34 > count) {
                p->scale = 20.0f;
            } else {
                p->scale = 0.0f;
            }
            count++;
        }
        particleP->emitCnt = count;
#ifdef TARGET_PC
        Hu3DPartWrote(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA)); // data: no search for display lists in it
#else
        DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
#endif
    }
}

// ---------------------------------------------------------------- CDustFx

CDustFx::CDustFx(HuVecF *pos, float scale)
{
    lbl_1_bss_A44.InsertBack(this);
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 2);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, scale);
    Hu3DParticleHookSet(m_model, dustHook);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)dustHook); // writes its own particles only
#endif
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_frame = 0;
}

CDustFx::~CDustFx()
{
    Hu3DModelKill(m_model);
}

static void killDust()
{
    while (!lbl_1_bss_A44.IsEmpty()) {
        delete lbl_1_bss_A44.Last();
    }
}

static void updateDust()
{
    forEachDust(&lbl_1_bss_A44, checkDust);
}

static void checkDust(CDustFx *fx)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[fx->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete fx;
    }
}

static void dustHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    int count = 0;
    if (particleP->count == 0) {
        HU3DPARTICLEDATA *p;
        for (p = particleP->data; p != end; p++) {
            float ang = 3.141592653589793 * (360.0f * CRandom::randomMantissa() - 180.0f) / 180.0;
            p->vel.x = cos(ang);
            p->vel.y = 0.0f;
            p->vel.z = sin(ang);
            p->pos.x = p->vel.x * p->scale;
            p->pos.y = 50.0f;
            p->pos.z = p->vel.z * p->scale;
            p->vel.x *= 5.0f;
            p->vel.z *= 5.0f;
            p->color.r = 0xE0;
            p->color.g = 0xE8;
            p->color.b = 0xFF;
            p->color.a = 0x80;
            p->scale = 100.0f;
        }
    }
    HU3DPARTICLEDATA *p;
    for (p = particleP->data; p != end; p++) {
        VECAdd(&p->vel, &p->pos, &p->pos);
        p->vel.x *= 0.95;
        p->vel.y *= 0.95;
        p->vel.z *= 0.95;
        int a = p->color.a;
        a -= 4;
        if (a < 0) {
            a = 0;
            p->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        p->color.a = a;
        count++;
    }
    particleP->emitCnt = (s16)count;
#ifdef TARGET_PC
    Hu3DPartWrote(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA)); // data: no search for display lists in it
#else
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
#endif
}

// ---------------------------------------------------------------- CBurstFx

CBurstFx::CBurstFx(HuVecF *pos)
{
    lbl_1_bss_A58.InsertBack(this);
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 0x20);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 0.0f);
    Hu3DParticleHookSet(m_model, burstHook);
#ifdef TARGET_PC
    Hu3DQuietHookAdd((const void *)burstHook); // writes its own particles only
#endif
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_frame = 0;
}

CBurstFx::~CBurstFx()
{
    Hu3DModelKill(m_model);
}

static void killBurst()
{
    while (!lbl_1_bss_A58.IsEmpty()) {
        delete lbl_1_bss_A58.Last();
    }
}

static void updateBurst()
{
    forEachBurst(&lbl_1_bss_A58, checkBurst);
}

static void checkBurst(CBurstFx *fx)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[fx->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete fx;
    }
}

static void burstHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    if (particleP->count == 0) {
        HU3DPARTICLEDATA *p;
        for (p = particleP->data; p != end; p++) {
            float ang = 3.141592653589793 * (360.0f * CRandom::randomMantissa() - 180.0f) / 180.0;
            p->vel.x = cos(ang);
            p->vel.y = 0.0f;
            p->vel.z = sin(ang);
            p->pos.x = 100.0f * p->vel.x;
            p->pos.y = 50.0f;
            p->pos.z = 100.0f * p->vel.z;
            p->vel.x *= 10.0f;
            p->vel.z *= 10.0f;
            p->color.r = 0xE0;
            p->color.g = 0xE8;
            p->color.b = 0xFF;
            p->color.a = 0x80;
            p->scale = 150.0f;
        }
    }
    int count = 0;
    HU3DPARTICLEDATA *p;
    for (p = particleP->data; p != end; p++) {
        VECAdd(&p->vel, &p->pos, &p->pos);
        p->vel.x *= 0.95;
        p->vel.y += 0.2;
        p->vel.z *= 0.95;
        int a = p->color.a;
        a -= 4;
        if (a < 0) {
            a = 0;
            p->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        p->color.a = a;
        count++;
    }
    particleP->emitCnt = (s16)count;
#ifdef TARGET_PC
    Hu3DPartWrote(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA)); // data: no search for display lists in it
#else
    DCStoreRangeNoSync(particleP->data, particleP->maxCnt * sizeof(HU3DPARTICLEDATA));
#endif
}

// ---------------------------------------------------------------- list helpers

static void forEachDust(CLinkList<CDustFx> *list, void (*func)(CDustFx *))
{
    iterDust(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

static void forEachBurst(CLinkList<CBurstFx> *list, void (*func)(CBurstFx *))
{
    iterBurst(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

// ORIGINAL BUG: func() may delete the node, and the original then reads the next pointer from the freed node.
static void iterBurst(CBurstFx *begin, CLinkNodeBase *end, void (*func)(CBurstFx *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        CBurstFx *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

static void iterDust(CDustFx *begin, CLinkNodeBase *end, void (*func)(CDustFx *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        CDustFx *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

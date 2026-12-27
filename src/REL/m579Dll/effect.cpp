#define M511_REAL_MATH
#include <math.h>
#include "REL/m579Dll.h"
#include "game/data.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}

void fn_1_BF38(void);
void fn_1_C534(CLinkList<m579::CSplash> *list, void (*func)(m579::CSplash *));
extern "C" {
void fn_1_C008(void);
void fn_1_C038(m579::CSplash *splash);
void fn_1_C0A0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_C2F0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_C594(m579::CSplash *begin, CLinkNodeBase *end, void (*func)(m579::CSplash *));
}

static CTickTimer lbl_1_bss_A90(120);
static CTickTimer lbl_1_bss_A94(210);
static CTickTimer lbl_1_bss_A98(210);
static ANIMDATA *lbl_1_bss_A9C;
#ifdef TARGET_PC
CLinkList<m579::CSplash> m579::CEffect::s_splashList;
#else
CLinkList<m579::CEffect> m579::CEffect::s_splashList;
#endif

// VARS OK: fn_1_BA70/BB74/BC00 (ctor and singleton/list helpers) differ from the target only by cross-unit
// symbol names (ms_pointer, vtable, s_objectList labels); structdiff shows no other difference.
m579::CEffect::CEffect()
{
    lbl_1_bss_A9C = HuSprAnimRead(HuDataSelHeapReadNum(0x850003, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_A9C);
}

m579::CEffect::~CEffect()
{
    fn_1_BF38();
    HuSprAnimKill(lbl_1_bss_A9C);
}

void m579::CEffect::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m579::CEffect::on_update()
{
    fn_1_C008();
}

m579::CSplash::CSplash(HuVecF *pos, int big)
{
    m_count = 0;
#ifdef TARGET_PC
    m579::CEffect::s_splashList.InsertBack(this);
#else
    m579::CEffect::s_splashList.InsertBack((m579::CEffect *)this);
#endif
    m_model = Hu3DParticleCreate(lbl_1_bss_A9C, 0x20);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 5);
    if (big == 0) {
        Hu3DParticleScaleSet(m_model, 20.0f);
        Hu3DParticleHookSet(m_model, fn_1_C0A0);
    } else {
        Hu3DParticleScaleSet(m_model, 30.0f);
        Hu3DParticleHookSet(m_model, fn_1_C2F0);
    }
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    new m579::CRipple(pos, (float)(big == 0 ? 200 : 400));
}

m579::CSplash::~CSplash()
{
    Hu3DModelKill(m_model);
}

void fn_1_BF38(void)
{
    while (!m579::CEffect::s_splashList.IsEmpty()) {
        m579::CSplash *splash = (m579::CSplash *)m579::CEffect::s_splashList.Last();
        delete splash;
    }
}

extern "C" void fn_1_C008(void)
{
    fn_1_C534((CLinkList<m579::CSplash> *)&m579::CEffect::s_splashList, fn_1_C038);
}

extern "C" void fn_1_C038(m579::CSplash *splash)
{
    if (++splash->m_count > 0x40) {
        delete splash;
    }
}

extern "C" void fn_1_C0A0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLEDATA *q;
    int alpha;
    int count;
    float radius;
    float ang;
    float c;
    float s;
    void *hookData;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    count = 0;
    if (particleP->count == 0) {
        hookData = modelP->hookData;
        radius = 10.0f;
        for (p = particleP->data; p != end; p++) {
            ang = (M_PI * (360.0f * CRandom::randomMantissa() - 180.0f)) / 180.0;
            c = cos(ang);
            s = sin(ang);
            p->pos.x = c * radius;
            p->pos.y = 10.0f;
            p->pos.z = s * radius;
            p->vel.x = 3.0f * c;
            p->vel.y = 10.89627777777778 * (0.5 + 0.5 * CRandom::randomMantissa());
            p->vel.z = 3.0f * s;
            p->color.r = 0xE0;
            p->color.g = 0xF0;
            p->color.b = 0xFF;
            p->color.a = 0xFF;
        }
    }
    for (q = particleP->data; q != end; q++) {
        q->vel.y = q->vel.y - 0.27240694444444447;
        VECScale(&q->vel, &q->vel, 0.9f);
        VECAdd(&q->vel, &q->pos, &q->pos);
        alpha = q->color.a;
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
            q->scale = 0.0f;
        }
        q->color.a = alpha;
        count++;
    }
    particleP->emitCnt = count;
}

extern "C" void fn_1_C2F0(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLEDATA *q;
    int alpha;
    int count;
    float radius;
    float ang;
    float c;
    float s;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    count = 0;
    if (particleP->count == 0) {
        radius = 30.0f;
        for (p = particleP->data; p != end; p++) {
            ang = (M_PI * (360.0f * CRandom::randomMantissa() - 180.0f)) / 180.0;
            c = cos(ang);
            s = sin(ang);
            p->pos.x = c * radius;
            p->pos.y = 15.0f;
            p->pos.z = s * radius;
            p->vel.x = 3.0f * c;
            p->vel.y = 10.89627777777778 * (0.5 + 0.5 * CRandom::randomMantissa());
            p->vel.z = 3.0f * s;
            p->color.r = 0xE0;
            p->color.g = 0xF0;
            p->color.b = 0xFF;
            p->color.a = 0xFF;
        }
    }
    for (q = particleP->data; q != end; q++) {
        q->vel.y = q->vel.y - 0.27240694444444447;
        VECScale(&q->vel, &q->vel, 0.9f);
        VECAdd(&q->vel, &q->pos, &q->pos);
        alpha = q->color.a;
        alpha -= 4;
        if (alpha < 0) {
            alpha = 0;
            q->scale = 0.0f;
        }
        q->color.a = alpha;
        count++;
    }
    particleP->emitCnt = count;
}

void fn_1_C534(CLinkList<m579::CSplash> *list, void (*func)(m579::CSplash *))
{
    fn_1_C594(list->Begin(), (CLinkNodeBase *)list->End(), func);
}

extern "C" void fn_1_C594(m579::CSplash *begin, CLinkNodeBase *end, void (*func)(m579::CSplash *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        // ORIGINAL BUG: func may delete begin, then begin->next is read from freed memory
        m579::CSplash *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

#include "REL/m512Dll.h"
#include "game/data.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "REL/m501/m501_random.h"

extern "C" {
void fn_1_7CDC(void);
void fn_1_7DAC(void);
void fn_1_7DDC(m512::CDust *dust);
void fn_1_7E5C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_7FD4(CLinkNodeBase *list, void (*func)(m512::CDust *));
void fn_1_8034(m512::CDust *begin, CLinkNodeBase *end, void (*func)(m512::CDust *));
}

static ANIMDATA *lbl_1_bss_A28;
#ifdef TARGET_PC
CLinkList<m512::CDust> m512::CDustMan::s_dustList;
#else
CLinkList<m512::CDustMan> m512::CDustMan::s_dustList;
#endif

m512::CDustMan::CDustMan()
{
    lbl_1_bss_A28 = HuSprAnimRead(HuDataSelHeapReadNum(0x460015, 0x10000000, HEAP_MODEL));
    HuSprAnimLock(lbl_1_bss_A28);
}

m512::CDustMan::~CDustMan()
{
    fn_1_7CDC();
    HuSprAnimKill(lbl_1_bss_A28);
}

void m512::CDustMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
}

void m512::CDustMan::on_update()
{
    fn_1_7DAC();
}

m512::CDust::CDust(HuVecF *pos)
{
#ifdef TARGET_PC
    m512::CDustMan::s_dustList.InsertBack(this);
#else
    m512::CDustMan::s_dustList.InsertBack((m512::CDustMan *)this);
#endif
    m_model = Hu3DParticleCreate(lbl_1_bss_A28, 1);
    Hu3DModelPosSetV(m_model, pos);
    Hu3DModelLayerSet(m_model, 6);
    Hu3DParticleScaleSet(m_model, 30.0f);
    Hu3DParticleHookSet(m_model, fn_1_7E5C);
    Hu3DParticleTPLvlSet(m_model, 0.0f);
    Hu3DParticleBlendModeSet(m_model, 0);
    m_pad = 0;
}

m512::CDust::~CDust()
{
    Hu3DModelKill(m_model);
}

extern "C" void fn_1_7CDC(void)
{
    while (!m512::CDustMan::s_dustList.IsEmpty()) {
        m512::CDust *dust = (m512::CDust *)m512::CDustMan::s_dustList.Last();
        delete dust;
    }
}

extern "C" void fn_1_7DAC(void)
{
    fn_1_7FD4((CLinkNodeBase *)&m512::CDustMan::s_dustList, fn_1_7DDC);
}

extern "C" void fn_1_7DDC(m512::CDust *dust)
{
    HU3DPARTICLE *particle = (HU3DPARTICLE *)Hu3DData[dust->m_model].hookData;
    if (particle->dataCnt < 0) {
        delete dust;
    }
}

extern "C" void fn_1_7E5C(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    HU3DPARTICLEDATA *p;
    HU3DPARTICLEDATA *q;
    int alpha;
    int count;
    HU3DPARTICLEDATA *end = &particleP->data[particleP->maxCnt];
    count = 0;
    if (particleP->count == 0) {
        for (p = particleP->data; p != end; p++) {
            p->vel.x = 4.0f * (CRandom::randomMantissa() - 0.5f);
            p->vel.y = 5.0f + 2.0f * CRandom::randomMantissa();
            p->vel.z = 4.0f * (CRandom::randomMantissa() - 0.5f);
            p->pos.x = p->pos.y = p->pos.z = 0.0f;
            p->color.r = 0xFF;
            p->color.g = 0xFF;
            p->color.b = 0xFF;
            p->color.a = 0x80;
        }
    }
    for (q = particleP->data; q != end; q++) {
        VECAdd(&q->vel, &q->pos, &q->pos);
        alpha = q->color.a;
        alpha -= 12;
        if (alpha < 0) {
            alpha = 0;
            q->scale = 0.0f;
            particleP->dataCnt = -1;
        }
        q->color.a = alpha;
        count++;
    }
    particleP->emitCnt = count;
}

extern "C" void fn_1_7FD4(CLinkNodeBase *list, void (*func)(m512::CDust *))
{
    m512::CDust *end = (m512::CDust *)list;
    m512::CDust *begin = (m512::CDust *)list->getNextNode();
    fn_1_8034(begin, (CLinkNodeBase *)end, func);
}

extern "C" void fn_1_8034(m512::CDust *begin, CLinkNodeBase *end, void (*func)(m512::CDust *))
{
    while ((CLinkNodeBase *)begin != end) {
#ifdef TARGET_PC
        // ORIGINAL BUG: func may delete begin, then begin->next is read from freed memory
        m512::CDust *next = begin->next();
        func(begin);
        begin = next;
#else
        func(begin);
        begin = begin->next();
#endif
    }
}

extern "C" CLinkNode<m512::CDust> *fn_1_7C1C(CLinkNode<m512::CDust> *node, s16 flag)
{
    if (node != 0) {
        ((CLinkNodeBase *)node)->~CLinkNodeBase();
        // KNOWN: orig passes flag 0 (li r4,0); ours -1 (explicit dtor call form); logic equal
        if (flag > 0) {
            ::operator delete(node);
        }
    }
    return node;
}

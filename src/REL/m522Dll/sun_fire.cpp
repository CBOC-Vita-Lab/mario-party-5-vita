#include "REL/m522Dll.h"
#include <string.h>

static void forEachRange(m522::CSunEffect *begin, m522::CSunEffect *end, void (*func)(m522::CSunEffect *));
static void forEachList(CLinkList<m522::CSunEffect> &list, void (*func)(m522::CSunEffect *));
static void execList(CLinkList<m522::CSunEffect> &list, void (*func)(m522::CSunEffect *));

// Was missing: sun_fire.o used it and nothing defined it (found by linkcheck.py).
MG_SPEC m522::CSunFire *CSingleton<m522::CSunFire>::ms_pointer MG_SPEC_INIT;

static CLinkList<m522::CSunEffect> g_effectList;
static CHandleMan *g_handleMan;

static const int lbl_1_rodata_420[2] = { 0x500005, 0x500006 };

m522::CSunFire::CSunFire(CHandleMan *handleMan)
{
    m_handleMan = handleMan;
    for(int i=0; i<2; i++) {
        m_sprite[i] = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_rodata_420[i], 0x10000000, HEAP_MODEL));
    }
    g_handleMan = m_handleMan;
}

m522::CSunFire::~CSunFire()
{
    m522::CSunEffect::CloseAll();
}

void m522::CSunFire::LoadTex(int idx, int texMapId, int wrapS, int wrapT, int filter)
{
    HuSprTexLoad(GetInstance()->m_sprite[idx], 0, texMapId, (GXTexWrapMode)wrapS, (GXTexWrapMode)wrapT, (GXTexFilter)filter);
}

void m522::CSunFire::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch(phase) {
        case 3:
            m522::CSunEffect::TerminateAll();
            m_phaseBit &= ~(1 << phase);
            break;

        case 0:
        case 5:
            break;
    }
}

void m522::CSunFire::on_update()
{
    m522::CSunEffect::UpdateAll();
}

void m522::CSunEffect::UpdateAll()
{
    execList(g_effectList, m522::CSunEffect::Update);
}

void m522::CSunEffect::Update(m522::CSunEffect *effect)
{
    effect->update();
}

void m522::CSunEffect::DrawHook(HU3DMODEL *model, Mtx *mtx)
{
    ((m522::CSunEffect *)model->hookData)->draw(mtx);
}

void m522::CSunEffect::TerminateAll()
{
    forEachList(g_effectList, m522::CSunEffect::Terminate);
}

void m522::CSunEffect::Terminate(m522::CSunEffect *effect)
{
    effect->terminate();
}

void m522::CSunEffect::CloseAll()
{
    while(!g_effectList.IsEmpty()) {
        delete g_effectList.Last();
    }
}

m522::CSunEffect::CSunEffect()
    : CModel(DrawHook)
{
    m_handle = g_handleMan->createHandle(this);
    g_effectList.InsertBack(this);
    setHookData(this);
}

m522::CSunEffect::~CSunEffect()
{
    g_handleMan->deleteHandle(m_handle);
}

// object names of the stage blocks (used by stage.cpp)
const char *lbl_1_data_540[8] = {
    "brock_a",
    "brock_b",
    "brock_c",
    "brock_d",
    "brock_e",
    "brock_f",
    "brock_g",
    "brock_h"
};

CHandle m522::CSunEffect::getHandle()
{
    return m_handle;
}

m522::CSunEffect *m522::CSunEffect::GetPtr(CHandle handle)
{
    return (m522::CSunEffect *)g_handleMan->getPtr(handle);
}

static void forEachList(CLinkList<m522::CSunEffect> &list, void (*func)(m522::CSunEffect *))
{
    forEachRange(list.Begin(), list.End(), func);
}

static void execList(CLinkList<m522::CSunEffect> &list, void (*func)(m522::CSunEffect *))
{
    if(list.IsEmpty()) {
        return;
    }
    CLinkList<m522::CSunEffect> temp;
    list.Copy(&temp);
    while(!temp.IsEmpty()) {
        m522::CSunEffect *effect = temp.Begin();
        effect->removeLink();
        list.InsertBack(effect);
        func(effect);
    }
}

static void forEachRange(m522::CSunEffect *begin, m522::CSunEffect *end, void (*func)(m522::CSunEffect *))
{
    while(begin != end) {
        func(begin);
        begin = begin->next();
    }
}

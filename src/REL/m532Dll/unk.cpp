// structdiff triage (m532r, 2026-12-19): fn_1_E54C, fn_1_E638, fn_1_E6C4 DIFF = only DATA/CONST symbol-name noise
// (CGameObject vtable / s_objectList / singleton labels); instruction streams are otherwise identical.
// NONMATCHING: (cross-unit symbol names only, see above)
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/mg_cpp/model.h"
#include "REL/m532Dll.h"

static CHandleMan *g_actorHandleMan; // bss 0xA7C
static CLinkList<m532::CActor> g_actorList; // bss 0xA74

static void execActorList(CLinkList<m532::CActor> &list, void (*func)(m532::CActor *actor));
static void std_for_each(CLinkList<m532::CActor> &list, void (*func)(m532::CActor *actor));
static void for_each_range(m532::CActor *first, m532::CActor *last, void (*func)(m532::CActor *actor));

m532::CActorMan::CActorMan(CHandleMan *handleMan)
{
    m_handleMan = handleMan;
    g_actorHandleMan = m_handleMan;
}

m532::CActorMan::~CActorMan()
{
    CActor::Close();
}

void m532::CActorMan::set_phase(int phase)
{
    m_phaseBit &= ~(1 << phase);
    switch (phase) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            CActor::FinishAll();
            m_phaseBit &= ~(1 << phase);
            break;
        case 4:
            break;
    }
}

void m532::CActorMan::on_update()
{
    CActor::UpdateAll();
}

void m532::CActor::UpdateAll()
{
    execActorList(g_actorList, UpdateOne);
}

void m532::CActor::UpdateOne(CActor *actor)
{
    actor->update();
}

void m532::CActor::DrawHook(HU3DMODEL *modelP, Mtx *mtx)
{
    ((CActor *)modelP->hookData)->draw(mtx);
}

void m532::CActor::FinishAll()
{
    std_for_each(g_actorList, FinishOne);
}

void m532::CActor::FinishOne(CActor *actor)
{
    actor->finish();
}

void m532::CActor::Close()
{
    while (!g_actorList.IsEmpty()) {
        delete g_actorList.Last();
    }
}

m532::CActor::CActor()
    : CModel(DrawHook)
{
    m_handle = g_actorHandleMan->createHandle(this);
    g_actorList.InsertBack(this);
    setHookData(this);
}

m532::CActor::~CActor()
{
    g_actorHandleMan->deleteHandle(m_handle);
}

CHandle m532::CActor::getHandle()
{
    return m_handle;
}

m532::CActor *m532::CActor::GetPtr(CHandle handle)
{
    return (CActor *)g_actorHandleMan->getPtr(handle);
}

static void std_for_each(CLinkList<m532::CActor> &list, void (*func)(m532::CActor *actor))
{
    for_each_range(list.Begin(), list.End(), func);
}

static void execActorList(CLinkList<m532::CActor> &list, void (*func)(m532::CActor *actor))
{
    if (list.IsEmpty()) {
        return;
    }
    CLinkList<m532::CActor> temp;
    list.Copy(&temp);

    while (!temp.IsEmpty()) {
        m532::CActor *actor = temp.Begin();
        actor->removeLink();
        list.InsertBack(actor);
        func(actor);
    }
}

static void for_each_range(m532::CActor *first, m532::CActor *last, void (*func)(m532::CActor *actor))
{
    while (first != last) {
        func(first);
        first = first->next();
    }
}

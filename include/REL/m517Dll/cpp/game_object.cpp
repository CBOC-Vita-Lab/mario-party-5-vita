#include "REL/mg_cpp/game_object.h"

CLinkList<CGameObject> CGameObject::s_objectList;

CGameObject::ObjPhase CGameObject::s_phase;

#ifdef TARGET_PC
/* an object may delete itself in the call: its next one was read from the freed block */
#define OBJ_STEP(cur, call) { \
        CLinkNodeBase *node = (CLinkNodeBase *)cur, *prev = node->m_prev; \
        CGameObject *next = cur->next(); \
        call; \
        if(prev->m_next == node || ((CLinkNodeBase *)next)->m_prev == node) { \
            next = cur->next(); \
        } \
        cur = next; \
    }
#else
#define OBJ_STEP(cur, call) call; cur = cur->next()
#endif

void CGameObject::SetGlobalPhase(CGameObject::ObjPhase phase)
{
    CGameObject *cur = s_objectList.Begin();
    CGameObject *end = s_objectList.End();
    s_phase = phase;
    while(cur != end) {
        cur->m_phaseBit |= 1 << phase;
        OBJ_STEP(cur, cur->set_phase(phase));
    }
}

bool CGameObject::IsAllStop()
{
    CGameObject *cur = s_objectList.Begin();
    CGameObject *end = s_objectList.End();
    while(cur != end) {
        CGameObject::ObjPhase phase = CGameObject::s_phase;
        if(cur->m_phaseBit & (1 << phase)) {
            return false;
        }
        cur = cur->next();
    }
    return true;
}

void CGameObject::UpdateAll()
{
    CGameObject *cur = s_objectList.Begin();
    CGameObject *end = s_objectList.End();
    while(cur != end) {
        OBJ_STEP(cur, cur->on_update());
    }
}

void CGameObject::Close()
{
    while(!s_objectList.IsEmpty()) {
        delete s_objectList.Last();
    }
}

CGameObject::ObjPhase CGameObject::GetGlobalPhase()
{
    return s_phase;
}
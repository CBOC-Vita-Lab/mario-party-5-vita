#ifndef M501_GAMEOBJ_H
#define M501_GAMEOBJ_H

// TODO(shared header): REL/mg_cpp/game_object.h does not match the original CGameObject:
//  - the constructor must clear m_phaseBit and insert the object into s_objectList (inlined in
//    every subclass constructor in the original),
//  - m_phaseBit must be accessible by subclasses (set_phase() clears bits in it),
//  - set_phase takes int (original symbols are set_phase__...Fi),
//  - the destructor/on_update are out of line (vtable is extern in the subclass units).
// This header is a corrected copy of that class for the m501 units. It replaces the shared one.
#define MGCPP_GAME_OBJECT_H

#include "REL/mg_cpp/assert.h"
#include "REL/mg_cpp/linknode.h"

class CGameObject : protected CLinkNode<CGameObject> {
public:
    CGameObject()
    {
        m_phaseBit = 0;
        s_objectList.InsertBack(this);
    }
    virtual ~CGameObject() {}
    
public:
    enum ObjPhase {
        PHASE_INIT,
        PHASE_START,
        PHASE_GAME,
        PHASE_FINISH,
        PHASE_CLOSE
    };
    virtual void set_phase(int phase) = 0;
    virtual void on_update();
public:
    static void SetGlobalPhase(ObjPhase phase);
    static bool IsAllStop();
    static void UpdateAll();
    static void Close();
    static ObjPhase GetGlobalPhase();
    
protected:
    int m_phaseBit;
    
public:
    static CLinkList<CGameObject> s_objectList;
    static ObjPhase s_phase;
};

#ifdef TARGET_PC
// GCC: the original's weak empty CGameObject::on_update (key function) has no source here; an inline definition makes the vtable/typeinfo be emitted in every unit that needs them
inline void CGameObject::on_update() {}
#endif

#endif

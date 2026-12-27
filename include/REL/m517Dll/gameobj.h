#ifndef M517_GAMEOBJ_H
#define M517_GAMEOBJ_H

// m517 variant of the corrected CGameObject copy (see REL/m501/m501_gameobj.h):
// here the destructor AND on_update() are both inline (fn_1_1E80 is the empty on_update in the
// effect unit, and the vtable lbl_1_data_68 is emitted there). It takes the include guard of the
// m501 copy so that only one of them is ever seen.
#define M501_GAMEOBJ_H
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
    virtual void on_update() {}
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

#endif

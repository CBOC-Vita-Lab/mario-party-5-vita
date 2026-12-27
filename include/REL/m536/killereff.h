#ifndef M536_KILLEREFF_H
#define M536_KILLEREFF_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/linknode.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m536 {

// Orange spark particle burst (random velocity)
class CKillerEffSpark : public CLinkNode<CKillerEffSpark> {
public:
    CKillerEffSpark(HuVecF *pos);
    ~CKillerEffSpark();

    static void Close();
    static void UpdateAll();
    static void Update(CKillerEffSpark *eff);
    static void ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
    static void ExecList(CLinkNodeBase *list, void (*func)(CKillerEffSpark *));
    static void ExecList(CKillerEffSpark *begin, CKillerEffSpark *end, void (*func)(CKillerEffSpark *));

public:
    HU3DMODELID m_model; //0x8
    int m_unk; //0xC
    static CLinkList<CKillerEffSpark> s_list;
};

// Ring shaped particle burst (rotated by the given Y angle)
class CKillerEffRing : public CLinkNode<CKillerEffRing> {
public:
    CKillerEffRing(HuVecF *pos, float rotY);
    ~CKillerEffRing();

    static void Close();
    static void UpdateAll();
    static void Update(CKillerEffRing *eff);
    static void ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
    static void ExecList(CLinkNodeBase *list, void (*func)(CKillerEffRing *));
    static void ExecList(CKillerEffRing *begin, CKillerEffRing *end, void (*func)(CKillerEffRing *));

public:
    HU3DMODELID m_model; //0x8
    int m_unk; //0xC
    static CLinkList<CKillerEffRing> s_list;
};

// Spherical particle burst
class CKillerEffBurst : public CLinkNode<CKillerEffBurst> {
public:
    CKillerEffBurst(HuVecF *pos);
    ~CKillerEffBurst();

    static void Close();
    static void UpdateAll();
    static void Update(CKillerEffBurst *eff);
    static void ParticleHook(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
    static void ExecList(CLinkNodeBase *list, void (*func)(CKillerEffBurst *));
    static void ExecList(CKillerEffBurst *begin, CKillerEffBurst *end, void (*func)(CKillerEffBurst *));

public:
    HU3DMODELID m_model; //0x8
    int m_unk; //0xC
    static CLinkList<CKillerEffBurst> s_list;
};

class CKillerEff : private CGameObject, public CSingleton<CKillerEff> {
public:
    CKillerEff();
    ~CKillerEff();
    virtual void set_phase(int phase);
    virtual void on_update();
};

};

#endif

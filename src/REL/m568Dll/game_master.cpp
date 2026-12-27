#include "REL/m568Dll/nomath.h"
#include <dolphin.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/wipe.h"
#include "game/gamework.h"
#include "REL/m568Dll.h"
#include "REL/m517Dll/random.h"

using namespace m568;

// NONMATCHING (whole file, logic verified against the asm): the original's inlined CLinkList iterators keep many
// stack temporaries (on_update/thread_exec/on_setup/~CObjListHolder differ in size and register use only).
// m568r review 2026-12-19: 7F1C/8C24/8D04 differ only in cross-unit symbol names (bss 9F8/A0C, vtables); 80E8 lacks the two calls to the
// empty fn_1_837C/8380 (CPlayerBuf::releaseA/B, no-ops, inlined away here); 8824 only in spill temporaries (clrlwi/stack copy).
// CPlayer::m_model is a std::auto_ptr<CModel> (deleted in the inlined ~CPlayer, fn_1_370C): 85CC is exact with it.
// anyTubeAtGoal (fn_1_8C24) and allTubesDead (fn_1_8D04) are out-of-line copies of loops that thread_exec also inlines.

// static initialiser fn_1_985C: three tick timers (never read in this module; they only exist as static objects)
static CTickTimer lbl_1_bss_A00(120);
static CTickTimer lbl_1_bss_A04(210);
static CTickTimer lbl_1_bss_A08(210);

MG_SPEC CPlayerList *CASet<CPlayerList>::sm_ptr MG_SPEC_INIT;           // bss A0C
MG_SPEC CEffectMan *CSingleton<CEffectMan>::ms_pointer MG_SPEC_INIT;    // bss A10
MG_SPEC CCameraObj *CSingleton<CCameraObj>::ms_pointer MG_SPEC_INIT;    // bss A14

CGameMaster::CGameMaster()
    : CSubThread(0x8000)
    , m_objs(new CObjListHolder())
{
}

CObjListHolder::~CObjListHolder()
{
}

// two empty 4-byte functions (fn_1_837C/8380) of the original's vector allocator helper; unused here
namespace m568 {
class CPlayerBuf {
public:
    void releaseB();
    void releaseA();
};
}

void CPlayerBuf::releaseB()
{
}

void CPlayerBuf::releaseA()
{
}

CGameMaster::~CGameMaster()
{
}

void CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new CStage();
    new CCameraObj();
    new CEffectMan();
    for (int i = 0; i < 4; i++) {
        new CPlayer(i);
    }
    // number the team tubes 1.., the solo tube is 0
    CTubeList *tubes = CASet<CTubeList>::GetPtr();
    int n = 1;
    for (CTube *t = tubes->Begin(); t != tubes->End(); t = t->next()) {
        if (t->m_solo) {
            t->m_slot = 0;
        } else {
            t->m_slot = n++;
        }
    }
}

static void hitTubeMarker(CTube *tube, CMarker *marker)
{
    if (((CSphere *)tube->getPos())->checkOverlap(marker->getSphere())) {
        CTube::hitMarker(tube, marker);
        marker->hit(tube);
    }
}

// calls fn for every pair of distinct nodes of a list
template <typename T>
static void forEachPair(CLinkList<T> *list, void (*fn)(T *, T *))
{
    T *a;
    T *b;
    T *end;
    T *last;
    a = list->Begin();
    end = list->End();
    last = list->Last();
    for (; a != last; a = a->next()) {
        for (b = a->next(); b != end; b = b->next()) {
            fn(a, b);
        }
    }
}

// calls fn for every combination of one node of each list
template <typename A, typename B>
static void forEachCross(CLinkList<A> *listA, CLinkList<B> *listB, void (*fn)(A *, B *))
{
    A *a;
    A *endA;
    a = listA->Begin();
    endA = listA->End();
    for (; a != endA; a = a->next()) {
        B *b;
        B *endB;
        b = listB->Begin();
        endB = listB->End();
        for (; b != endB; b = b->next()) {
            fn(a, b);
        }
    }
}

void CGameMaster::on_update()
{
    if (wakeupThread(0) >= 0) {
        CGameObject::UpdateAll();
        CPlayerList *players = CASet<CPlayerList>::GetPtr();
        CTubeList *tubes = CASet<CTubeList>::GetPtr();
        CMarkerList *markers = CASet<CMarkerList>::GetPtr();
        void (CPlayer::*playerProc)() = &CPlayer::update;
        CPlayer *p;
        CPlayer *pend;
        p = players->Begin();
        pend = players->End();
        for (; p != pend; p = p->next()) {
            (p->*playerProc)();
        }
        forEachPair(tubes, CTube::collide);
        forEachCross(tubes, markers, hitTubeMarker);
        void (CTube::*tubeProc)() = &CTube::updateGameProc;
        CTube *t;
        CTube *tend;
        t = tubes->Begin();
        tend = tubes->End();
        for (; t != tend; t = t->next()) {
            (t->*tubeProc)();
        }
    }
}

bool anyTubeAtGoal()
{
    CTubeList *tubes = CASet<CTubeList>::GetPtr();
    CTube *begin;
    CTube *end;
    end = tubes->End();
    begin = tubes->Begin();
    for (; begin != end; begin = begin->next()) {
        if (!begin->isSolo() && !begin->isDead()) {
            HuVecF *p = &begin->m_pos;
            if (p->z < -39000.0f) {
                return true;
            }
        }
    }
    return false;
}

bool allTubesDead()
{
    CTubeList *tubes = CASet<CTubeList>::GetPtr();
    CTube *begin;
    CTube *end;
    end = tubes->End();
    begin = tubes->Begin();
    for (; begin != end; begin = begin->next()) {
        if (!begin->isSolo() && !begin->isDead()) {
            return false;
        }
    }
    return true;
}

void CGameMaster::thread_exec(u32 code)
{
    int stream = HuAudSStreamPlay(0x35);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    // at most 1800 frames
    int frames = 0x708;
    while (--frames != 0) {
        if (allTubesDead()) {
            break;
        }
        if (anyTubeAtGoal()) {
            break;
        }
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(stream, 100);
    StartFinishGameMes();
    for (int i = 0; (float)i < 150.0f; i++) {
        sleepThread(0);
    }
    WipeCreate(2, 6, 60);
    for (int i = 0; i < 60; i++) {
        sleepThread(0);
    }
    HuAudFadeOut(150);
    {
        CPlayerList *players = CASet<CPlayerList>::GetPtr();
        CTubeList *tubes = CASet<CTubeList>::GetPtr();
        bool dead = true;
        for (CTube *t = tubes->Begin(); t != tubes->End(); t = t->next()) {
            if (!t->m_solo && !t->m_dead) {
                dead = false;
                break;
            }
        }
        if (dead) {
            void (CPlayer::*proc)() = &CPlayer::startSolo;
            for (CPlayer *p = players->Begin(); p != players->End(); p = p->next()) {
                (p->*proc)();
            }
        } else {
            void (CPlayer::*proc)() = &CPlayer::startTeam;
            for (CPlayer *p = players->Begin(); p != players->End(); p = p->next()) {
                (p->*proc)();
            }
        }
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    WipeCreate(1, 6, 60);
    for (int i = 0; i < 120; i++) {
        sleepThread(0);
    }
    {
        CPlayerList *players = CASet<CPlayerList>::GetPtr();
        CTubeList *tubes = CASet<CTubeList>::GetPtr();
        bool dead = true;
        for (CTube *t = tubes->Begin(); t != tubes->End(); t = t->next()) {
            if (!t->m_solo && !t->m_dead) {
                dead = false;
                break;
            }
        }
        if (dead) {
            void (CPlayer::*proc)() = &CPlayer::setRunMotionA;
            for (CPlayer *p = players->Begin(); p != players->End(); p = p->next()) {
                (p->*proc)();
            }
        } else {
            void (CPlayer::*proc)() = &CPlayer::setRunMotionB;
            for (CPlayer *p = players->Begin(); p != players->End(); p = p->next()) {
                (p->*proc)();
            }
        }
    }
    HuAudJinglePlay(0x79);
    StartWinnerGameMes();
    for (int i = 0; i < 30.0; i++) {
        sleepThread(0);
    }
    static const HuVecF zero = { 0.0f, 0.0f, 0.0f };
    CCameraObj::GetSingletonPtr()->startMoveTo((HuVecF *)&zero, 2500.0f);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

void CGameMaster::on_close()
{
    CGameObject::Close();
}

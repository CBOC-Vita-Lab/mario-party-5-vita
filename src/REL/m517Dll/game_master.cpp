// structdiff review 2026-12-19: fn_1_A168, fn_1_AC64, fn_1_B310, fn_1_B414, fn_1_B4C4, fn_1_B5C0, fn_1_B660, fn_1_B730 are STRUCT-equal;
// they differ only by the operator new relocation (original has a single weak new at effect 1E84) and register allocation. VARS OK.
#define M517_VEC_DTOR_HOOKS // CPlayer's vector<short> dtor (inlined into ~CSetHolder) calls two empty helpers: see stdvec.h
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m517Dll/game_master.h"
#include "REL/m517Dll/camera.h"
#include "REL/m517Dll/stage.h"
#include "REL/m517Dll/random.h"

using m517::CPlayer;
using m517::CBall;
using m517::CChoro;
using m517::CCameraObj;
using m517::CHandModels;

// bss: the singleton pointer of the camera lives in this unit (0xA20), the choro list pointer is
// defined in choro.cpp and the player list pointer in input.cpp
template <>
MG_SPEC m517::CCameraObj *CSingleton<m517::CCameraObj>::ms_pointer MG_SPEC_INIT;

// the three timers (120, 210, 210 ticks) of the module, constructed by fn_1_BD6C
static CTickTimer lbl_1_bss_A10(120);
static CTickTimer lbl_1_bss_A14(210);
static CTickTimer lbl_1_bss_A18(210);

// fn_1_A740 / fn_1_A744: empty helpers called from the inlined vector<short> destructor
template <>
void std::__vector_pod<short, std::allocator<short> >::dtorHookB()
{
}

template <>
void std::__vector_pod<short, std::allocator<short> >::dtorHookA()
{
}


m517::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_holder(new CSetHolder()),
    m_timer(new CTimer(0)),
    m_hands(0),
    m_paper(0),
    m_soloWon(0),
    m_running(0)
{
}

m517::CGameMaster::~CGameMaster()
{
}

void m517::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new CStage();
    new CCameraObj();
    for(int i = 0; i < 4; i++) {
        new CPlayer(i);
    }
    for(int i = 0; i < 12; i++) {
        new CChoro();
    }
    new CChoroMgr();
    m_paper = new CPaperImages();
}

// pairs of two lists
template <typename A, typename B>
static void forEachPair(CSet<A> *a, CSet<B> *b, void (*func)(A *, B *));
template <typename A>
static void forEachPair(CSet<A> *set, void (*func)(A *, A *));

// STRUCT-equal to fn_1_ADA8 (reviewed 12/19): the original runs three begin/end loops over the lists with PTMF calls and the
// three forEachPair calls (<CPlayer>, <CBall,CPlayer>, <CChoro,CPlayer> = fn_1_BCD8/BC3C/BBA0); it only routes the list
// iterators through extra inline temporaries (stack ld/st), which is why the size differs. NONMATCHING (temp layers).
void m517::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CSet<CPlayer> *players = CSet<CPlayer>::GetSet();
    CSet<CBall> *balls = CSet<CBall>::GetSet();
    CSet<CChoro> *choros = CSet<CChoro>::GetSet();
    void (CPlayer::*playerProc)() = &CPlayer::update;
    for(CPlayer *p = players->Begin(); p != (CPlayer *)players; p = p->next()) {
        (p->*playerProc)();
    }
    if(m_running == 1) {
        forEachPair(players, CPlayer::collidePair);
        forEachPair(balls, players, fn_1_1CEC);
        forEachPair(choros, players, CChoro::collide);
    }
    void (CBall::*ballProc)() = &CBall::update;
    for(CBall *b = balls->Begin(); b != (CBall *)balls; b = b->next()) {
        (b->*ballProc)();
    }
    void (CChoro::*choroProc)() = &CChoro::update;
    for(CChoro *c = choros->Begin(); c != (CChoro *)choros; c = c->next()) {
        (c->*choroProc)();
    }
}

void m517::CGameMaster::thread_exec(u32 code)
{
    int bgm = HuAudBGMPlay(0x53);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    m_hands = new CHandModels();
    setIntroProcs();
    while(!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    setPlayProcs();
    m_hands = 0;
    m_running = 1;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_timer.get()->setParam(0xA8C, 0, 0);
    m_timer.get()->setModeOn(1);
    int unused = 0; // dead store in the original (li r0,0; stw r0,8(r1))
    while(!checkEnd()) {
        sleepThread(0);
    }
    finishPlayers();
    HuAudSStreamFadeOut(bgm, 100);
    if(m_soloWon != 0) {
        CCameraObj::GetSingletonPtr()->setCloseView(1);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    m_timer.get()->stop();
    StartFinishGameMes();
    for(int i = 0; i < 120; i++) {
        sleepThread(0);
    }
    while(!checkAllIdle()) {
        sleepThread(0);
    }
    m_running = 0;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    setResults();
    HuAudJinglePlay(0x79);
    StartWinnerGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while(true) {
        sleepThread(0);
    }
}

void m517::CGameMaster::on_close()
{
    deletePlayers();
    deleteBalls();
    deleteChoros();
    CGameObject::Close();
}

bool m517::CGameMaster::checkEnd()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    bool allCaught = true;
    while(p != end) {
        if(p->m_isSolo == 0 && p->m_caught != 1) {
            allCaught = false;
        }
        p = p->next();
    }
    if(allCaught) {
        m_soloWon = 1;
        return true;
    }
    if(m_timer.get()->checkDone()) {
        m_soloWon = 0;
        return true;
    }
    return false;
}

bool m517::CGameMaster::checkAllIdle()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
        if(p->m_busy > 0) {
            return false;
        }
        p = p->next();
    }
    return true;
}

void m517::CGameMaster::setResults()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
        if(m_soloWon != 0) {
            if(p->m_isSolo != 0) {
                p->setResult(1);
            } else {
                p->setResult(0);
            }
        } else if(p->m_isSolo != 0) {
            p->setResult(0);
        } else {
            p->setResult(1);
        }
        p = p->next();
    }
}

void m517::CGameMaster::finishPlayers()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
        p->finish();
        p = p->next();
    }
}

void m517::CGameMaster::setIntroProcs()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
        CPlayer::PlayerProc proc = &CPlayer::procIntro;
        p->m_proc = proc;
        p = p->next();
    }
}

void m517::CGameMaster::setPlayProcs()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
        CPlayer::PlayerProc proc = &CPlayer::procStart;
        p->m_proc = proc;
        p = p->next();
    }
    CSet<CChoro> *cset = CSet<CChoro>::GetSet();
    CChoro *c = cset->Begin();
    CChoro *cend = cset->End();
    while(c != cend) {
        CChoro::ChoroProc cproc = &CChoro::procNone2;
        c->m_proc = cproc;
        c = c->next();
    }
}

// ORIGINAL BUG: the next element is read from the node that was just deleted
void m517::CGameMaster::deletePlayers()
{
    CSet<CPlayer> *set = CSet<CPlayer>::GetSet();
    CPlayer *p = set->Begin();
    CPlayer *end = set->End();
    while(p != end) {
#ifdef TARGET_PC
        CPlayer *next = p->next();
#endif
        delete p;
#ifdef TARGET_PC
        p = next;
#else
        p = p->next();
#endif
    }
}

// ORIGINAL BUG: the next element is read from the node that was just deleted
void m517::CGameMaster::deleteBalls()
{
    CSet<CBall> *set = CSet<CBall>::GetSet();
    CBall *b = set->Begin();
    CBall *end = set->End();
    while(b != end) {
#ifdef TARGET_PC
        CBall *next = b->next();
#endif
        delete b;
#ifdef TARGET_PC
        b = next;
#else
        b = b->next();
#endif
    }
}

// ORIGINAL BUG: the next element is read from the node that was just deleted
void m517::CGameMaster::deleteChoros()
{
    CSet<CChoro> *set = CSet<CChoro>::GetSet();
    CChoro *c = set->Begin();
    CChoro *end = set->End();
    while(c != end) {
#ifdef TARGET_PC
        CChoro *next = c->next();
#endif
        delete c;
#ifdef TARGET_PC
        c = next;
#else
        c = c->next();
#endif
    }
}

template <typename A, typename B>
static void forEachPair(CSet<A> *a, CSet<B> *b, void (*func)(A *, B *))
{
    A *x = a->Begin();
    A *endA = a->End();
    for(; x != endA; x = x->next()) {
        B *y = b->Begin();
        B *endB = b->End();
        for(; y != endB; y = y->next()) {
            func(x, y);
        }
    }
}

template <typename A>
static void forEachPair(CSet<A> *set, void (*func)(A *, A *))
{
    A *x = set->Begin();
    A *end = set->End();
    A *last = set->Last();
    for(; x != last; x = x->next()) {
        for(A *y = x->next(); y != end; y = y->next()) {
            func(x, y);
        }
    }
}

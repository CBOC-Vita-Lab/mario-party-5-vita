#include "REL/m579Dll.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/flag.h"
#include "game/charman.h"

// player.cpp (C++ linkage in the original)
void fn_1_CA2C(void);
void fn_1_D2C0(void);
void fn_1_D358(void);
void fn_1_D594(void);
bool fn_1_DE88(void);

// singleton pointers (bss A08..A14, A24); the other singletons live in puku2.cpp / fishman.cpp
MG_SPEC m579::CCameraObj *CSingleton<m579::CCameraObj>::ms_pointer MG_SPEC_INIT;
MG_SPEC m579::CWater *CSingleton<m579::CWater>::ms_pointer MG_SPEC_INIT;
MG_SPEC m579::CZakoMan *CSingleton<m579::CZakoMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m579::CZako *CSingleton<m579::CZako>::ms_pointer MG_SPEC_INIT;

static CTickTimer lbl_1_bss_A18(120);
static CTickTimer lbl_1_bss_A1C(210);
static CTickTimer lbl_1_bss_A20(210);

MG_SPEC m579::CWaterEff *CSingleton<m579::CWaterEff>::ms_pointer MG_SPEC_INIT;

m579::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0)
{
}

m579::CGameMaster::~CGameMaster()
{
}

// VARS OK: fn_1_7748 (on_setup) and fn_1_7914 (thread_exec) differ from the target only in the callee symbol names
// (CWaterEff / CPlayer ctors and fn_1_D358 are C++-mangled in other units here); structdiff shows no other difference.
void m579::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new m579::CWater();
    new m579::CEffect();
    new m579::CStage();
    new m579::CCameraObj();
    new m579::CScore();
    new m579::CFishLine();
    new m579::CZako();
    new m579::CWaterEff();
    new m579::CZakoMan();
    CharEffectLayerSet(3);
    for (int i = 0; i < 4; i++) {
        new m579::CPlayer(i);
    }
}

void m579::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    fn_1_D2C0();
}

void m579::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x4D);
    HuAudFXPlay(0x95E);
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_timer.setParam(0x708, 0, 0);
    m_timer.setModeOn(1);
    m_timer.setPos(292.0f, 416.0f);
    while (!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stop();
    fn_1_D358();
    fn_1_D594();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for (int i = 0; i < 0xB4; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    bool win = fn_1_DE88();
    int jingle;
    if (win) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    StartWinnerGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

bool m579::CGameMaster::checkEnd()
{
    return m_timer.checkDone();
}

void m579::CGameMaster::thread_init()
{
}

void m579::CGameMaster::on_close()
{
    fn_1_CA2C();
    CGameObject::Close();
}

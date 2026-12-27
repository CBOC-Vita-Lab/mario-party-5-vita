#include "REL/m522Dll.h"
#include <string.h>
#include "REL/m501/m501_random.h"
#include "game/audio.h"
#include "game/wipe.h"
#include "game/gamework.h"
#include "REL/mg_cpp/game_object.h"

int lbl_1_bss_A10;
int lbl_1_bss_A14;
int lbl_1_bss_A18;

MG_SPEC m522::CCameraObj *CSingleton<m522::CCameraObj>::ms_pointer MG_SPEC_INIT;

// The original's static initializer (fn_1_D0E4) only stores the three timer constants. A real static object would add a
// bss symbol, so the initializer is registered by hand in .ctors.
static void sinit_timers(void)
{
    lbl_1_bss_A10 = 120;
    lbl_1_bss_A14 = 210;
    lbl_1_bss_A18 = 210;
}
#ifndef TARGET_PC
__declspec(section ".ctors") static void (*const lbl_ctor_timers)(void) = sinit_timers;
#else
// TARGET_PC: GCC has no __declspec(section); run the same initializer as a load-time constructor
__attribute__((constructor)) static void sinit_timers_pc(void) { sinit_timers(); }
#endif

m522::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0),
    m_handleMan(0x1000)
{
}

m522::CGameMaster::~CGameMaster()
{
}

void m522::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new m522::CSunFire(&m_handleMan);
    new m522::CStage();
    new m522::CCameraObj();
    m522::CPlayer::CreateAll();
}

void m522::CGameMaster::on_update()
{
    wakeupThread(0);
    m522::CPlayer::UpdateAll();
    CGameObject::UpdateAll();
}

void m522::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    while(WipeCheck()) {
        sleepThread(0);
    }
    HuAudFXPlay(0x749);
    while(!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    int stream = HuAudBGMPlay(0x3A);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    m522::CPlayer::PhaseStart();
    StartStartGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m522::CPlayer::PhaseGame();
    m_timer.setParam(0x708, 0, 0);
    m_timer.setModeOn(1);
    while(!checkEnd()) {
        sleepThread(0);
    }
    m_timer.stop();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    m522::CPlayer::PhaseFinish();
    StartFinishGameMes();
    HuAudSStreamFadeOut(stream, 100);
    for(int i=0; i<180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    m522::CPlayer::PhaseClose();
    StartWinnerGameMes();
    HuAudJinglePlay(0x79);
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while(1) {
        sleepThread(-1);
    }
}

bool m522::CGameMaster::checkEnd()
{
    if(!CSingleton<m522::CStage>::GetSingletonPtr()->isReady()) {
        return false;
    }
    int num = m522::CPlayer::CheckWinner();
    if(num < 0) {
        return false;
    }
    if(num == 0) {
        return true;
    }
    bool ret = true;
    if(!m_timer.checkDone()) {
        if(CSingleton<m522::CStage>::GetSingletonPtr()->getWaitCount() > 0) {
            ret = false;
        }
    }
    return ret;
}

bool m522::CGameMaster::isTimeUp()
{
    return m_timer.checkDone();
}

void m522::CGameMaster::on_close()
{
    m522::CPlayer::Close();
    CGameObject::Close();
}

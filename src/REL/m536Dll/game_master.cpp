#include "REL/m536Dll.h"
#include "REL/m501/m501_random.h"
#include "REL/mg_cpp/game_object.h"
#include "game/audio.h"
#include <stdio.h>

int lbl_1_bss_9F0;
int lbl_1_bss_9F4;
int lbl_1_bss_9F8;

MG_SPEC m536::CScore *CSingleton<m536::CScore>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CKiller *CSingleton<m536::CKiller>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CGun *CSingleton<m536::CGun>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CKillerEff *CSingleton<m536::CKillerEff>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CStage2 *CSingleton<m536::CStage2>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CStage *CSingleton<m536::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m536::CCameraObj *CSingleton<m536::CCameraObj>::ms_pointer MG_SPEC_INIT;

struct CTimerInit {
    int m_pad;
    CTimerInit()
    {
        lbl_1_bss_9F0 = 120;
        lbl_1_bss_9F4 = 210;
        lbl_1_bss_9F8 = 210;
    }
};
static CTimerInit g_timerInit;

m536::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0)
{
}

m536::CGameMaster::~CGameMaster()
{
    printf("%s\n", __FUNCTION__);
}

void m536::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new m536::CKillerEff();
    new m536::CStage();
    new m536::CStage2();
    new m536::CCameraObj();
    new m536::CScore();
    new m536::CKiller();
    for(int i=0; i<4; i++) {
        new m536::CPlayer(i);
    }
    new m536::CGun();
}

void m536::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    m536::CPlayer::UpdateAll();
}

void m536::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x54);
    while(!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    bool timerOn = false;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_frame = 0;
    m_timer.setParam(0x708, 0, 0);
    while(!checkEnd()) {
        if(!timerOn && m_frame > 0x3F48) {
            m_timer.setModeOn(1);
            timerOn = true;
        }
        sleepThread(0);
    }
    if(timerOn) {
        m_timer.stop();
    }
    m536::CPlayer::StartWinnerMove();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for(int i=0; i<180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    bool allWin = m536::CPlayer::StartPlayerWin();
    int jingle;
    if(allWin) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    for(int i=0; i<lbl_1_bss_9F8; i++) {
        sleepThread(0);
    }
    ExitReq();
    while(1) {
        sleepThread(-1);
    }
}

bool m536::CGameMaster::checkEnd()
{
    m_frame++;
    bool end = true;
    if(!m_timer.checkDone()) {
        if(!m536::CPlayer::CheckFinish()) {
            end = false;
        }
    }
    return end;
}

void m536::CGameMaster::on_unused()
{
}

void m536::CGameMaster::on_close()
{
    m536::CKiller::Close();
    m536::CPlayer::Close();
    CGameObject::Close();
}

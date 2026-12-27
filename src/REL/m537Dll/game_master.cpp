#include "REL/m537Dll.h"
#include "game/hu3d.h"
#include "game/audio.h"
#include "game/gamework.h"

// VARS OK: fn_1_84C4 (CGameMaster::on_setup): the only differences are the call target names (CCenterObj constructor
// is still a mangled name until center_obj.cpp pairs fn_1_FF4C by size).
MG_SPEC m537::CStage *CSingleton<m537::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m537::CCameraObj *CSingleton<m537::CCameraObj>::ms_pointer MG_SPEC_INIT;
MG_SPEC m537::CCenterObj *CSingleton<m537::CCenterObj>::ms_pointer MG_SPEC_INIT;

int lbl_1_bss_A00;
int lbl_1_bss_A04;
int lbl_1_bss_A08;

struct CTimerInit {
    int m_pad;
    CTimerInit()
    {
        lbl_1_bss_A00 = 120;
        lbl_1_bss_A04 = 210;
        lbl_1_bss_A08 = 210;
    }
};
static CTimerInit g_timerInit;

m537::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0)
{
}

m537::CGameMaster::~CGameMaster()
{
}

void m537::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    HuVecF shadow[3] = { { 0.0f, 8000.0f, 0.0f }, { 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f } };
    Hu3DShadowCreate(30.0f, 6800.0f, 7200.0f);
    Hu3DShadowPosSet(&shadow[0], &shadow[1], &shadow[2]);
    Hu3DShadowSizeSet(0xF0);
    Hu3DShadowTPLvlSet(0.4f);
    new m537::CStage();
    new m537::CCameraObj();
    m537::CPlayer::fn_1_99D0();
    new m537::CCenterObj();
}

void m537::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    m537::CPlayer::fn_1_9ACC();
    m537::CCenterObj::UpdateAll();
}

void m537::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    HuAudFXPlay(0x7DC);
    while(!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x36);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m537::CPlayer::fn_1_9B64();
    m_timer.setParam(0xE10, 0, 0);
    m_timer.setModeOn(1);
    while(!fn_1_87C4()) {
        sleepThread(0);
    }
    m_timer.stop();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    m537::CPlayer::fn_1_9BFC();
    StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for(int i=0; i<180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    m537::CPlayer::fn_1_9D74();
    int jingle;
    if(m537::CPlayer::fn_1_A0C4() >= 4) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    for(int i=0; i<lbl_1_bss_A08; i++) {
        sleepThread(0);
    }
    ExitReq();
    while(1) {
        sleepThread(-1);
    }
}

bool m537::CGameMaster::fn_1_87C4()
{
    bool run = true;
    if(!m_timer.checkDone()) {
        if(m537::CPlayer::fn_1_A0C4() > 1) {
            run = false;
        }
    }
    return run;
}

bool m537::CGameMaster::fn_1_881C()
{
    return m_timer.checkDone();
}

void m537::CGameMaster::on_close()
{
    m537::CPlayer::fn_1_9EE4();
    CGameObject::Close();
    delete CSingleton<m537::CCenterObj>::GetSingletonPtrRaw();
}

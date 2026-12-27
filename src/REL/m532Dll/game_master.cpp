// structdiff triage (m532r, 2026-12-19): fn_1_8C78 and fn_1_8F60 DIFF = only DATA/CONST noise (ms_pointer__* singleton
// labels vs lbl_1_bss_*); no opcode/branch/constant differences, so the logic equals the asm.
// NONMATCHING: thread_exec (fn_1_8C78) and run_game (fn_1_8F60): logic follows the asm/draft, sizes differ
// (the original keeps float temporaries in registers and copies singleton pointers more often).
#define private public // CTickTimer::m_tick is read directly by the original code
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m532Dll.h"
#include "REL/mg_cpp/game_object.h"
#include "REL/m517Dll/random.h"
#include "game/audio.h"
#include <dolphin/os.h>
#include "REL/mg_cpp/assert.h"

#define PLAYING_GAME (-1)

// Singleton pointers defined in this unit (bss 0xA24 and 0xA2C)
MG_SPEC m532::CScoreMan *CSingleton<m532::CScoreMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m532::CCameraObj *CSingleton<m532::CCameraObj>::ms_pointer MG_SPEC_INIT;

static CTickTimer lbl_1_bss_A10(120);
static CTickTimer lbl_1_bss_A14(210);
static CTickTimer lbl_1_bss_A18(210);
static CTickTimer lbl_1_bss_A1C(300);
static CTickTimer lbl_1_bss_A20(60);

m532::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0),
    m_handleMan(0x1000)
{
}

m532::CGameMaster::~CGameMaster()
{
}

void m532::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new CActorMan(&m_handleMan);
    new CBallModelMan();
    new CCameraObj();
    new CMapMan();
    new CScoreMan();
    new CRefereeMan();
    CPlayer::CreateAll();
}

void m532::CGameMaster::on_update()
{
    wakeupThread(0);
    m532::CPlayer::UpdateAll();
    CGameObject::UpdateAll();
}

static inline float secToFrames(float s)
{
    return 60.0f * s;
}

void m532::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    while (!CRefereeMan::GetSingletonPtr()->isIdleWait()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x32);
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    int frame = 0;
    while (!CheckGameMes()) {
        if (frame == lbl_1_bss_A10.m_tick - (int)secToFrames(CRefereeMan::GetSingletonPtr()->getThrowTime())) {
            CRefereeMan::GetSingletonPtr()->startThrow();
        }
        sleepThread(0);
        frame++;
    }
    int result = run_game();
    m_timer.stop();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    CPlayer::GoHome();
    StartFinishGameMes();
    HuAudSStreamFadeOut(bgm, 100);
    for (int i = 0; i < 180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    CRefereeMan::GetSingletonPtr()->cheer(result);
    CPlayer::SetResult(result);
    StartWinnerGameMes();
    bool noWinner = true;
    if (result != 2 && result != 3) {
        noWinner = false;
    }
    int jingle;
    if (noWinner) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

// Runs the throwing rounds (up to 5). Returns 0/1 = winning side, 2 = draw, 3 = nobody scored.
int m532::CGameMaster::run_game()
{
    int game_result = PLAYING_GAME;
    int round;

    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    for (round = 1; round <= 5; round++) {
        if (round > 1) {
            CRefereeMan::GetSingletonPtr()->startThrow();
            while (!CRefereeMan::GetSingletonPtr()->canAct()) {
                sleepThread(0);
            }
        }
        m_timer.setParam(lbl_1_bss_A1C.m_tick, 0, 0);
        m_timer.setModeOn(1);
        CMapMan::GetSingletonPtr()->startSun();
        int startDelay = (int)CRandom::frandom((float)lbl_1_bss_A20.m_tick, (float)lbl_1_bss_A1C.m_tick);
        CPlayer::StartAll(startDelay);
        while (!m_timer.checkDone() && !CPlayer::IsAllIdle()) {
            sleepThread(0);
        }
        m_timer.stop();
        float x = 0.0f;
        int winner = CPlayer::JudgeFirst(&x);
        while (!CMapMan::GetSingletonPtr()->isBallNear(x)) {
            sleepThread(0);
        }
        CMapMan::GetSingletonPtr()->stopSun();
        switch (winner) {
            case 0:
                CScoreMan::GetSingletonPtr()->addPoint(0);
                break;
            case 1:
                CScoreMan::GetSingletonPtr()->addPoint(1);
                break;
        }
        CPlayer::Decide(winner);
        while (!CPlayer::IsRoundOver()) {
            sleepThread(0);
        }
        CRefereeMan::GetSingletonPtr()->cheer(winner);
        CScoreMan::GetSingletonPtr()->finish();
        while (!CPlayer::IsAllIdle() || !CRefereeMan::GetSingletonPtr()->canAct()) {
            sleepThread(0);
        }
        for (int i = 0; i < 60; i++) {
            sleepThread(0);
        }
        CRefereeMan::GetSingletonPtr()->resetIdle();
        game_result = CScoreMan::GetSingletonPtr()->judge(round);
        if (game_result == PLAYING_GAME && round < 5) {
            CPlayer::ShowResult();
            while (!CPlayer::IsAllIdle()) {
                sleepThread(0);
            }
            continue;
        }
        break;
    }
    // 19 Dec review: the original reports this file (data 0x358 "game_master.cpp"), not singleton.h
    ((game_result != PLAYING_GAME) ? ((void)0) : (void)(__assert_fail("game_result != PLAYING_GAME", "game_master.cpp", 175)));
    return game_result;
}

bool m532::CGameMaster::is_timer_done()
{
    return m_timer.checkDone();
}

void m532::CGameMaster::on_close()
{
    m532::CPlayer::Close();
    CGameObject::Close();
}

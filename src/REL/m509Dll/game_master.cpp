#include "REL/m509Dll.h"
#include "game/audio.h"
#include "game/gamework.h"

extern "C" {
s16 fn_1_E1A0(HuVecF *pos);
bool fn_1_C85C(m509::CGameMaster *gm);
}

int lbl_1_bss_38;
int lbl_1_bss_3C;
int lbl_1_bss_40;

MG_SPEC m509::CStage *CSingleton<m509::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m509::CCameraObj *CSingleton<m509::CCameraObj>::ms_pointer MG_SPEC_INIT;

struct CTimerInit {
    int m_pad;
    CTimerInit()
    {
        lbl_1_bss_38 = 120;
        lbl_1_bss_3C = 210;
        lbl_1_bss_40 = 210;
    }
};
static CTimerInit g_timerInit;

static const HuVecF lbl_1_rodata_220 = { 0.0f, 0.0f, 0.0f };

m509::CGameMaster::CGameMaster()
    : CSubThread(0x10000),
      m_timer(0),
      m_rng(0x1571)
{
}

m509::CGameMaster::~CGameMaster()
{
    printf("%s\n", "m509::CGameMaster::~CGameMaster()");
}

void m509::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    new m509::CStage();
    new m509::CCameraObj();
    for (int i = 0; i < 4; i++) {
        new m509::CPlayer(i);
    }
    m509::CPlayer::createStartSpr();
}

void m509::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    m509::CPlayer::UpdateAll();
}

void m509::CGameMaster::thread_exec(u32 code)
{
    new m509::CInseki();
    new m509::CEisei();
    new m509::CMaze();
    new m509::CMazeGen();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    HuAudFXPlay(0x692);
    for (int i = 0; i < 180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    int bgm = HuAudBGMPlay(0x3E);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    int frame = 0;
    int spawnTime = 0;
    int spawnCnt = 0;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_timer.setParam(0xA8C, 0, 0);
    m_timer.setModeOn(1);
    while (!fn_1_C85C(this)) {
        if (frame >= spawnTime * 60) {
            HuVecF pos = lbl_1_rodata_220;
            m509::CMazeGen::GetSingletonPtr()->generate(CRandom::irandom());
            HuAudFXPlayVol(0x68F, fn_1_E1A0(&pos));
            CPlayer::ResetCells();
            spawnCnt++;
            spawnTime += 2;
        }
        frame++;
        sleepThread(0);
    }
    m_timer.stop();
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(bgm, 100);
    StartFinishGameMes();
    for (int i = 0; i < 180; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    bool win = CPlayer::StartEnd();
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

extern "C" bool fn_1_C85C(m509::CGameMaster *gm)
{
    bool done = true;
    if (!gm->m_timer.checkDone() && !m509::CPlayer::CheckGoal()) {
        done = false;
    }
    return done;
}

void m509::CGameMaster::thread_init()
{
}

void m509::CGameMaster::on_close()
{
    m509::CPlayer::removePlayer();
    CGameObject::Close();
}

#include "REL/m511Dll.h"
#include "game/charman.h"

// Functions of other units (names not recovered)
extern "C" {
unsigned char fn_1_15E48(m511::CStopwatch *stopwatch);
void fn_1_F010(void);
void fn_1_F074(void);
}

extern "C" {
void fn_1_822C(m511::CGameMaster *gm);
unsigned char fn_1_8304(m511::CGameMaster *gm);
unsigned char fn_1_83C0(m511::CGameMaster *gm);
}



int lbl_1_bss_A18;
int lbl_1_bss_A1C;
int lbl_1_bss_A20;

MG_SPEC m511::CMgStatus *CSingleton<m511::CMgStatus>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CStopwatch *CSingleton<m511::CStopwatch>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CStarMan *CSingleton<m511::CStarMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CKibakoMan *CSingleton<m511::CKibakoMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m511::CStarYajiMan *CSingleton<m511::CStarYajiMan>::ms_pointer MG_SPEC_INIT;

struct CTimerInit {
    int m_pad;
    CTimerInit()
    {
        lbl_1_bss_A18 = 120;
        lbl_1_bss_A1C = 210;
        lbl_1_bss_A20 = 210;
    }
};
static CTimerInit g_timerInit;

m511::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0)
{
    m_record = GWMgRecordGet(2);
    m_isRecord = (unsigned char)(_CheckFlag(0x30002) != 0);
}

m511::CGameMaster::~CGameMaster()
{
    printf("%s\n", "m511::CGameMaster::~CGameMaster()");
}

void m511::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    printf("%s\n", "m511::CGameMaster::on_setup(Process_s *)");
    new CEffect();
    new CWaterDeep();
    new CWater();
    new CStage();
    new CCameraObj();
    new CMgStatus(m_isRecord);
    m_stopwatch = new CStopwatch(m_record, m_isRecord);
    new CStarYajiMan();
    new CBoatMan();
    CPlayer::shuffleOrder();
    for (int i = 0; i < 4; i++) {
        new CPlayer(i);
    }
    new CStarMan();
    new CKibakoMan();
}

void m511::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    m511::CPlayer::updateAll();
}

void m511::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    CKibakoMan::GetSingletonPtr()->createKibako();
    StartFadeIn();
    int se = HuAudFXPlay(0x6B8);
    HuAudFXPlay(0x6B9);
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    int bgm = HuAudBGMPlay(0x35);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    bool timerOn = false;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    fn_1_F010();
    m_frame = 0;
    m_timer.setParam(0x708, 0, 0);
    m_timer.setPos(292.0f, 416.0f);
    while (!fn_1_8304(this)) {
        if (!timerOn && m_frame > 0x3F48) {
            m_timer.setModeOn(1);
            timerOn = true;
        }
        sleepThread(0);
    }
    unsigned char win = m511::CPlayer::setScores(m_isRecord);
    if (timerOn) {
        m_timer.stop();
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    fn_1_F074();
    HuAudSStreamFadeOut(bgm, 100);
    fn_1_822C(this);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    if (!m_isRecord) {
        int jingle;
        if (win) {
            jingle = 0x7B;
        }
        else {
            jingle = 0x79;
        }
        HuAudJinglePlay(jingle);
        if (win) {
            m511::CPlayer::loseVoice();
        }
        else {
            m511::CPlayer::winnerVoice2();
        }
        StartWinnerGameMes();
        m511::CPlayer::winnerVoice();
        while (!CheckGameMes()) {
            sleepThread(0);
        }
    }
    HuAudFXFadeOut(se, 100);
    ExitReq();
    while (true) {
        sleepThread(-1);
    }
}

extern "C" void fn_1_822C(m511::CGameMaster *gm)
{
    CMinigameCore::StartFinishGameMes();
    while (!CMinigameCore::CheckGameMes()) {
        gm->sleepThread(0);
    }
    if (fn_1_83C0(gm) && !gm->m_isRecord) {
        unsigned long record = gm->m_record;
        m511::CStopwatch *stopwatch = gm->m_stopwatch;
        MgTimerRecordSet(stopwatch->m_mgTimer, record);
        if (!_CheckFlag(0x1000F)) {
            GWMgRecordSet(2, gm->m_record);
            CMinigameCore::StartRecordGameMes(gm->m_record);
            while (!CMinigameCore::CheckGameMes()) {
                gm->sleepThread(0);
            }
        }
    }
}

extern "C" unsigned char fn_1_8304(m511::CGameMaster *gm)
{
    gm->m_frame++;
    if (gm->m_isRecord) {
        unsigned char done = 1;
        if (!fn_1_15E48(gm->m_stopwatch) && !m511::CPlayer::checkFinish(gm->m_isRecord)) {
            done = 0;
        }
        return done;
    }
    unsigned char done = 1;
    if (!gm->m_timer.checkDone() && !m511::CPlayer::checkFinish(gm->m_isRecord)) {
        done = 0;
    }
    return done;
}

extern "C" unsigned char fn_1_83C0(m511::CGameMaster *gm)
{
    unsigned char updated = 0;
    unsigned long best = m511::CPlayer::getBestScore();
    if (gm->m_record > best) {
        gm->m_record = best;
        updated = 1;
    }
    return updated;
}

void m511::CGameMaster::thread_init()
{
}

void m511::CGameMaster::on_close()
{
    m511::CPlayer::deleteAll();
    CGameObject::Close();
}


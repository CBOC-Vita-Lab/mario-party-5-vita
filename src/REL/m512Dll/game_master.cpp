#include "REL/m512Dll.h"
#include "game/audio.h"
#include "game/gamework.h"
#include "game/flag.h"
#include "REL/m501/m501_random.h"

extern "C" {
void fn_1_650C(m512::CGameMaster *gm);
bool fn_1_65E4(m512::CGameMaster *gm);
bool fn_1_66A0(m512::CGameMaster *gm);
#ifndef TARGET_PC
void fn_1_91AC(void);
void fn_1_9B84(void);
bool fn_1_9EAC(bool timeAttack);
bool fn_1_A040(bool timeAttack);
void fn_1_A160(void);
void fn_1_A1F0(void);
u32 fn_1_A23C(void);
#endif
bool fn_1_D60C(m512::CStopwatch *stopwatch);
}
#ifdef TARGET_PC
// GCC: these are defined with C++ linkage in player.cpp (a declaration slip: extern "C" here)
void fn_1_91AC(void);
void fn_1_9B84(void);
bool fn_1_9EAC(bool timeAttack);
bool fn_1_A040(bool timeAttack);
void fn_1_A160(void);
void fn_1_A1F0(void);
u32 fn_1_A23C(void);
#endif

int lbl_1_bss_9F0;
int lbl_1_bss_9F4;
int lbl_1_bss_9F8;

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

MG_SPEC m512::CMgStatus *CSingleton<m512::CMgStatus>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CStopwatch *CSingleton<m512::CStopwatch>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CZako2 *CSingleton<m512::CZako2>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CZakoMan *CSingleton<m512::CZakoMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CDustMan *CSingleton<m512::CDustMan>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CStage *CSingleton<m512::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m512::CCameraObj *CSingleton<m512::CCameraObj>::ms_pointer MG_SPEC_INIT;

m512::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0)
{
    m_record = GWMgRecordGet(3);
    m_timeAttack = _CheckFlag(0x30002);
}

m512::CGameMaster::~CGameMaster()
{
    printf("%s\n", "m512::CGameMaster::~CGameMaster()");
}

void m512::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    Hu3DBGColorSet(0x1D, 0x80, 0xFD);
    new m512::CStage();
    new m512::CCameraObj();
    new m512::CMgStatus(m_timeAttack);
    m_stopwatch = new m512::CStopwatch(m_record, m_timeAttack);
    m512::CPlayer::shuffleOrder();
    for (int i = 0; i < 4; i++) {
        new m512::CPlayer(i);
    }
    new m512::CDustMan();
    new m512::CZako2();
    new m512::CZakoMan();
}

void m512::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    fn_1_9B84();
}

void m512::CGameMaster::thread_init()
{
}

void m512::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x55);
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    bool timerOn = false;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_frame = 0;
    m_timer.setParam(0x708, 0, 0);
    while (!fn_1_65E4(this)) {
        if (!timerOn && m_frame > 0x3F48) {
            m_timer.setModeOn(1);
            timerOn = true;
        }
        sleepThread(0);
    }
    bool win = fn_1_A040(m_timeAttack);
    if (timerOn) {
        m_timer.stop();
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(bgm, 100);
    fn_1_650C(this);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    if (!m_timeAttack) {
        int jingle;
        if (win) {
            jingle = 0x7B;
        } else {
            jingle = 0x79;
        }
        HuAudJinglePlay(jingle);
        if (win) {
            fn_1_A160();
        } else {
            fn_1_A1F0();
        }
        StartWinnerGameMes();
        while (!CheckGameMes()) {
            sleepThread(0);
        }
    }
    ExitReq();
    while (1) {
        sleepThread(-1);
    }
}

extern "C" void fn_1_650C(m512::CGameMaster *gm)
{
    gm->StartFinishGameMes();
    while (!gm->CheckGameMes()) {
        gm->sleepThread(0);
    }
    if (fn_1_66A0(gm) && !gm->m_timeAttack) {
        int record = gm->m_record;
        m512::CStopwatch *stopwatch = gm->m_stopwatch;
        MgTimerRecordSet(stopwatch->m_timer, record);
        if (!_CheckFlag(0x1000F)) {
            GWMgRecordSet(3, gm->m_record);
            gm->StartRecordGameMes(gm->m_record);
            while (!gm->CheckGameMes()) {
                gm->sleepThread(0);
            }
        }
    }
}

extern "C" bool fn_1_65E4(m512::CGameMaster *gm)
{
    gm->m_frame = gm->m_frame + 1;
    if (gm->m_timeAttack) {
        bool done = true;
        if (!fn_1_D60C(gm->m_stopwatch) && !fn_1_9EAC(gm->m_timeAttack)) {
            done = false;
        }
        return done;
    }
    bool done = true;
    if (!gm->m_timer.checkDone() && !fn_1_9EAC(gm->m_timeAttack)) {
        done = false;
    }
    return done;
}

extern "C" bool fn_1_66A0(m512::CGameMaster *gm)
{
    bool updated = false;
    u32 best = fn_1_A23C();
    if ((u32)gm->m_record > best) {
        gm->m_record = best;
        updated = true;
    }
    return updated;
}

void m512::CGameMaster::on_close()
{
    fn_1_91AC();
    CGameObject::Close();
}

#include <math.h>
#include <string.h>
#include "game/hu3d.h"
#include "game/audio.h"
extern "C" {
#include "game/gamework.h"
}
#include "game/charman.h"
#include "REL/m513Dll.h"
#include "REL/m501/m501_random.h"

using namespace m513;

static CTickTimer lbl_1_bss_A00(120);
static CTickTimer lbl_1_bss_A04(210);
static CTickTimer lbl_1_bss_A08(210);

// Singleton / set pointers (bss of this unit)
MG_SPEC m513::CPowerInd *CSingleton<m513::CPowerInd>::ms_pointer MG_SPEC_INIT;
MG_SPEC m513::CHeihoMove *CSingleton<m513::CHeihoMove>::ms_pointer MG_SPEC_INIT;
MG_SPEC m513::CCameraObj *CSingleton<m513::CCameraObj>::ms_pointer MG_SPEC_INIT;
MG_SPEC m513::CStage *CSingleton<m513::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m513::CScore *CSingleton<m513::CScore>::ms_pointer MG_SPEC_INIT;
MG_SPEC m513::CFlowerList *CASet<m513::CFlowerList>::sm_ptr MG_SPEC_INIT;
MG_SPEC m513::CKuriboList *CASet<m513::CKuriboList>::sm_ptr MG_SPEC_INIT;
MG_SPEC m513::CPlayerList *CASet<m513::CPlayerList>::sm_ptr MG_SPEC_INIT;
MG_SPEC m513::CHeihoList *CASet<m513::CHeihoList>::sm_ptr MG_SPEC_INIT;

m513::CGameMaster::CGameMaster()
    : CSubThread(0x8000)
    , m_objs(new CObjListHolder())
    , m_heihoMove(0)
    , m_timer(0)
{
}




m513::CGameMaster::~CGameMaster()
{
}

void m513::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    CRandom::setSeed(OSGetTick());
    m_heihoMove.reset(new CHeihoMove());
    m_record = GWMgRecordGet(4);
    m_multi = (u8)(_CheckFlag(0x30002) != 0);
    m_newRecord = 0;
    new CScore(m_record, m_multi);
    new CPowerInd();
    new CStage();
    new CCameraObj();
    for (int i = 0; i < 4; i++) {
        new CPlayer(i, m_multi);
        new CHeiho(i);
    }
    HuVecF kuriboPos[8] = {
        { -287.5f, 40.0f, -1056.0f }, { -225.0f, 85.0f, -1125.0f },
        { -162.5f, 40.0f, -1056.0f }, { 62.5f, 40.0f, -1056.0f },
        { -1056.0f, 40.0f, -287.5f }, { -1125.0f, 85.0f, -225.0f },
        { -1056.0f, 40.0f, -162.5f }, { -1056.0f, 40.0f, 62.5f },
    };
    HuVecF kuriboRot[8] = {
        { 0.0f, -45.0f, 0.0f }, { 0.0f, -45.0f, 0.0f },
        { 0.0f, -45.0f, 0.0f }, { 0.0f, -45.0f, 0.0f },
        { 0.0f, 135.0f, 0.0f }, { 0.0f, 135.0f, 0.0f },
        { 0.0f, 135.0f, 0.0f }, { 0.0f, 135.0f, 0.0f },
    };
    int j;
    for (j = 0; j < 8; j++) {
        new CKuribo(&kuriboPos[j], &kuriboRot[j]);
    }
    HuVecF torchPos[4] = {
        { -1018.704f, 148.30652f, -48.94452f }, { -1018.704f, 148.30652f, -400.0594f },
        { -398.4353f, 148.30652f, -978.414f }, { -49.52887f, 148.30652f, -978.414f },
    };
    for (j = 0; j < 4; j++) {
        new CTaimatsu(&torchPos[j]);
    }
    m_winner = -1;
}

template <class T, class F>
static inline void for_each_obj(CLinkList<T> *list, F f)
{
    T *first = list->Begin();
    T *last = list->End();
    while (first != last) {
        (first->*f)();
        first = first->next();
    }
}

void m513::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CFlowerList *flowers = CASet<CFlowerList>::GetPtr();
    CHeihoList *heihos = CASet<CHeihoList>::GetPtr();
    CKuriboList *kuribos = CASet<CKuriboList>::GetPtr();
    for_each_obj(players, &CPlayer::update);
    for_each_obj(flowers, &CFlower::callProc);
    for_each_obj(heihos, &CHeiho::update);
    for_each_obj(kuribos, &CKuribo::update);
}

void m513::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    int bgm = HuAudBGMPlay(0x58);
    fn_D1AC();
    while (!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    for (int i = 0; (float)i < 60.0f; i++) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    while (!CheckGameMes()) {
        sleepThread(0);
    }
    m_heihoMove.reset(0);
    fn_D27C();
    CScore *score = CScore::GetSingletonPtr();
    u8 timerOn = 0;
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    score->startTimers();
    m_timer.setParam(0x708, 0, 0);
    m_timer.setPos(286.0f, 416.0f);
    while (!fn_CB88()) {
        fn_CD44();
        if (timerOn == 0 && score->getValue(0) > 0x3F48) {
            m_timer.setModeOn(1);
            timerOn = 1;
        }
        sleepThread(0);
    }
    fn_CF4C();
    HuAudSStreamFadeOut(bgm, 100);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    score->startCount();
    if (!m_multi && timerOn == 1) {
        m_timer.stop();
    }
    StartFinishGameMes();
    for (int i = 0; i < 0x78; i++) {
        sleepThread(0);
    }
    fn_D034();
    while (!fn_CE9C()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    if (!m_multi) {
        fn_D610();
        int jingle;
        if (m_winner != -1) {
            jingle = 0x79;
        } else {
            jingle = 0x7B;
        }
        HuAudJinglePlay(jingle);
        StartWinnerGameMes();
        if (m_winner == -1) {
            fn_CA7C();
        }
        while (!CheckGameMes()) {
            sleepThread(0);
        }
    }
    ExitReq();
    while (true) {
        sleepThread(0);
    }
}

void m513::CGameMaster::fn_CA7C()
{
    s16 charNo[4];
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    int i = 0;
    while (p != pEnd) {
        charNo[i] = p->getCharNo();
        p = p->next();
        i++;
    }
    CharLoseVoicePlay(charNo[0], charNo[1], charNo[2], charNo[3]);
}

void m513::CGameMaster::on_close()
{
    fn_D34C();
    fn_D4C8();
    fn_D56C();
    CGameObject::Close();
}

bool m513::CGameMaster::fn_CB88()
{
    CScore *score = CScore::GetSingletonPtr();
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    p->removeLink();
    players->InsertBack(p);
    p = players->Begin();
    CPlayer *pEnd = players->End();
    bool allDone = true;
    while (p != pEnd) {
        if (p->m_state > 0) {
            allDone = false;
        } else if (p->m_unk50 == 0) {
            allDone = false;
        } else if (!m_multi && m_winner == -1) {
            m_winner = p->getIdx();
            return true;
        }
        p = p->next();
    }
    if (allDone == true) {
        return true;
    }
    if (m_multi && score->isDone()) {
        return true;
    }
    if (m_timer.checkDone()) {
        return true;
    }
    return false;
}

void m513::CGameMaster::fn_CD44()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CKuriboList *kuribos = CASet<CKuriboList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    CKuribo *k = kuribos->Begin();
    CKuribo *kEnd = kuribos->End();
    int goal = 3;
    bool none = true;
    while (p != pEnd) {
        if (p->fn_12E88() == goal) {
            none = false;
        }
        p = p->next();
    }
    int mode = (none == true) ? 0 : 1;
    while (k != kEnd) {
        k->fn_FC08(mode);
        k = k->next();
    }
}

bool m513::CGameMaster::fn_CE9C()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
        if (p->m_state > 0) {
            return false;
        }
        p = p->next();
    }
    return true;
}

void m513::CGameMaster::fn_CF4C()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
        if (p->m_unk50 == 0) {
            p->fn_12FDC();
        } else if (p->fn_13050() == 0) {
            unsigned int rec = p->getRecord();
            if (rec < (unsigned int)m_record) {
                m_record = rec;
                m_newRecord = 1;
            }
        }
        p = p->next();
    }
}

void m513::CGameMaster::fn_D034()
{
    CKuriboList *kuribos = CASet<CKuriboList>::GetPtr();
    CKuribo *k = kuribos->Begin();
    CKuribo *kEnd = kuribos->End();
    int rec;
    while (k != kEnd) {
        k->fn_FAE4();
        k = k->next();
    }
    CScore *score = CScore::GetSingletonPtr();
    if (m_newRecord && !m_multi) {
        for (int i = 0; i < 0x3C; i++) {
            sleepThread(0);
        }
        rec = m_record;
        MgTimerRecordSet(score->m_timer, rec);
        if (!_CheckFlag(0x1000F)) {
            StartRecordGameMes(m_record);
            for (int i = 0; i < 0xB4; i++) {
                sleepThread(0);
            }
        }
        GWMgRecordSet(4, m_record);
    }
}

void m513::CGameMaster::fn_D1AC()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
        CPlayer::PlayerProc proc = &CPlayer::procStart;
        p->m_proc = proc;
        p = p->next();
    }
}

void m513::CGameMaster::fn_D27C()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
        CPlayer::PlayerProc proc = &CPlayer::procGame;
        p->m_proc = proc;
        p = p->next();
    }
}

void m513::CGameMaster::fn_D34C()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
#ifdef TARGET_PC
        CPlayer *next = p->next(); /* before the block is free */
        delete p;
        p = next;
#else
        delete p;
        p = p->next();
#endif
    }
}

void m513::CGameMaster::fn_D4C8()
{
    CHeihoList *heihos = CASet<CHeihoList>::GetPtr();
    CHeiho *h = heihos->Begin();
    CHeiho *hEnd = heihos->End();
    while (h != hEnd) {
#ifdef TARGET_PC
        CHeiho *next = h->next(); /* before the block is free */
        delete h;
        h = next;
#else
        delete h;
        h = h->next();
#endif
    }
}

void m513::CGameMaster::fn_D56C()
{
    CKuriboList *kuribos = CASet<CKuriboList>::GetPtr();
    CKuribo *k = kuribos->Begin();
    CKuribo *kEnd = kuribos->End();
    while (k != kEnd) {
#ifdef TARGET_PC
        CKuribo *next = k->next(); /* before the block is free */
        delete k;
        k = next;
#else
        delete k;
        k = k->next();
#endif
    }
}

void m513::CGameMaster::fn_D610()
{
    CPlayerList *players = CASet<CPlayerList>::GetPtr();
    CPlayer *p = players->Begin();
    CPlayer *pEnd = players->End();
    while (p != pEnd) {
        if (m_winner != -1) {
            if (m_winner == p->getIdx()) {
                p->fn_12E90(1);
            } else {
                p->fn_12E90(0);
            }
        } else {
            p->fn_12E90(0);
        }
        p = p->next();
    }
}


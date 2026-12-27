#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m501/game_master.h"
#include "REL/m501/aisu.h"
#include "REL/m501/player.h"
#include "REL/m501/stage.h"
#include "REL/m501/particle.h"
#include "REL/m501/camera.h"
#include "REL/m501/m501_random.h"
#include "REL/mg_cpp/game_object.h"

#include "game/audio.h"
#include "game/gamework.h"
#include "game/charman.h"

int lbl_1_bss_58;
int lbl_1_bss_5C;
int lbl_1_bss_60;

MG_SPEC m501::CStage *CSingleton<m501::CStage>::ms_pointer MG_SPEC_INIT;
MG_SPEC m501::CCameraObj *CSingleton<m501::CCameraObj>::ms_pointer MG_SPEC_INIT;

struct CTimerInit {
    int m_pad;
    CTimerInit()
    {
        lbl_1_bss_58 = 120;
        lbl_1_bss_5C = 210;
        lbl_1_bss_60 = 210;
    }
};
static CTimerInit g_timerInit;

static int lbl_1_data_238 = 300;

m501::CGameMaster::CGameMaster()
    : CSubThread(0x8000),
    m_timer(0),
    m_coneModel(0x3B0006),
    m_aisuModel(0x3B0005),
    m_handleMan(0x1000)
{
    Hu3DModelShadowSet(m_coneModel);
    Hu3DModelShadowDispOn(m_coneModel);
    Hu3DModelLayerSet(m_coneModel, 0);
}

m501::CGameMaster::~CGameMaster()
{
}

void m501::CGameMaster::on_setup(OMOBJMAN *objMan)
{
    Hu3DModelAttrSet(m_aisuModel, HU3D_ATTR_DISPOFF);
    m501::CAisu::Init(&m_handleMan);
    CRandom::setSeed(OSGetTick());
    new m501::CStage();
    new m501::CParticle();
    new m501::CCameraObj();
    for(int i=0; i<4; i++) {
        new m501::CPlayer(i);
    }
}

void m501::CGameMaster::on_update()
{
    wakeupThread(0);
    CGameObject::UpdateAll();
    m501::CPlayer::UpdateAll();
    m501::CAisu::UpdateAll();
}

void m501::CGameMaster::thread_exec(u32 code)
{
    CGameObject::SetGlobalPhase(CGameObject::PHASE_INIT);
    StartFadeIn();
    HuAudFXPlay(0x628);
    int bgmSe = HuAudFXPlay(0x396);
    while(!CGameObject::IsAllStop()) {
        sleepThread(0);
    }
    HuAudFXStop(bgmSe);
    CGameObject::SetGlobalPhase(CGameObject::PHASE_START);
    StartStartGameMes();
    int stream = HuAudSStreamPlay(0x35);
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_GAME);
    m_timer.setParam(0x708, 0, 0);
    m_timer.setModeOn(1);
    int wait = 0;
    while(!m_timer.checkDone()) {
        int time = m_timer.getValue();
        if(!((float)time < 150.0f)) {
            wait--;
            if(wait < 0) {
                for(int i=3; i>0; i--) {
                    newAisu();
                    for(int j=0; (float)j<12.0f; j++) {
                        sleepThread(0);
                    }
                }
                wait = (int)(90.0f+(float)(CRandom::irandom() % 108));
            }
        }
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_FINISH);
    HuAudSStreamFadeOut(stream, 100);
    m501::CPlayer::startWinnerMove();
    StartFinishGameMes();
    for(int i=0; i<120; i++) {
        sleepThread(0);
    }
    while(!m501::CPlayer::CheckWinIdle()) {
        sleepThread(0);
    }
    CGameObject::SetGlobalPhase(CGameObject::PHASE_CLOSE);
    bool allWin = m501::CPlayer::StartPlayerWin();
    int jingle;
    if(allWin) {
        jingle = 0x7B;
    } else {
        jingle = 0x79;
    }
    HuAudJinglePlay(jingle);
    if(allWin) {
        for(int i=0; i<4; i++) {
            CharFXPlay(GwPlayerConf[i].charNo, 0x200);
        }
    } else {
        for(int i=0; i<4; i++) {
            if(CheckWinner(i)) {
                CharFXPlay(GwPlayerConf[i].charNo, 0x1FA);
            }
        }
    }
    StartWinnerGameMes();
    while(!CheckGameMes()) {
        sleepThread(0);
    }
    ExitReq();
    while(1) {
        sleepThread(-1);
    }
}

// the original symbol name of this helper is unknown (not mangled)
static inline float Sq(const float &v) { return v*v; }
#define SQMAG(x, y) (Sq(x)+Sq(y))

// Reference-parameter form: the original keeps the data pointer address in a register here
static inline HuVec2f *vecBegin(std::vector<HuVec2f> &v)
{
    HuVec2f **pd = &v.m_data;
    return *pd;
}

static inline HuVec2f *vecEnd(std::vector<HuVec2f> &v)
{
    HuVec2f **pd = &v.m_data;
    return *pd + v.m_size;
}

extern "C" bool fn_1_6C44(std::vector<HuVec2f> *list, float x, float z)
{
    if(SQMAG(x, z) > 206297.66f) {
        return true;
    }
    float px = 1578.489f+x;
    float pz = 414.244f+z;
    HuVec2f *begin;
    HuVec2f *end;
    for(begin=vecBegin(*list), end=vecEnd(*list); begin != end; begin++) {
        if(SQMAG(begin->x-px, begin->y-pz) < (float)(lbl_1_data_238*lbl_1_data_238)) {
            return true;
        }
    }
    return false;
}

static inline bool isBlocked(std::vector<HuVec2f> &list, float x, float z)
{
    if(SQMAG(x, z) > 206297.66f) {
        return true;
    }
    float px = 1578.489f+x;
    float pz = 414.244f+z;
    HuVec2f *begin;
    HuVec2f *end;
    for(begin=list.begin(), end=list.end(); begin != end; begin++) {
        if(SQMAG(begin->x-px, begin->y-pz) < (float)(lbl_1_data_238*lbl_1_data_238)) {
            return true;
        }
    }
    return false;
}

static inline void SetVec(HuVecF *vec, double x, double y, double z)
{
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void m501::CGameMaster::newAisu()
{
    HuVecF pos;
    std::vector<HuVec2f> list;
    m501::CPlayer::GetXZPos(&list);
    m501::CAisu::GetXZPos(list);
    int tries = 200;
    while(1) {
        float x = CRandom::frandom(-454.2f, 454.2f);
        float z = CRandom::frandom(-454.2f, 454.2f);
        tries--;
        if(tries == 0) {
            return;
        }
        if(!isBlocked(list, x, z)) {
            float y = 100.0f*CRandom::frandom(8.0f, 40.0f);
            SetVec(&pos, 1578.489f+x, 5060.02f+y, 414.244f+z);
            new m501::CAisu(CRandom::irandom() % 8, &pos);
            return;
        }
    }
}

void m501::CGameMaster::on_close()
{
    m501::CPlayer::Close();
    m501::CAisu::Close();
    CGameObject::Close();
}

const CModel &m501::CGameMaster::GetConeModel()
{
    m501::CGameMaster *gm = (m501::CGameMaster *)CSingleton<CMinigameCore>::GetSingletonPtrRaw();
    return gm->m_coneModel;
}

const CModel &m501::CGameMaster::GetAisuModel()
{
    m501::CGameMaster *gm = (m501::CGameMaster *)CSingleton<CMinigameCore>::GetSingletonPtrRaw();
    return gm->m_aisuModel;
}

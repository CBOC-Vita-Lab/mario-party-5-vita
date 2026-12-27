#ifndef M517_GAME_MASTER_H
#define M517_GAME_MASTER_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/m517Dll/a_set.h"
#include "REL/m517Dll/autoptr.h"
#include "REL/m517Dll/effect.h"
#include "REL/m517Dll/choro.h"
#include "REL/m517Dll/player.h"
#include "REL/m517Dll/paper_eff.h"

namespace m517 {
    // The three object lists of the game (size 0x18). The lists register themselves as the single
    // instance of their element type (CSet<T>::sm_ptr).
    class CSetHolder {
    public:
        CSet<CPlayer> m_players; //0x0
        CSet<CBall> m_balls;     //0x8
        CSet<CChoro> m_choros;   //0x10
    };

    class CGameMaster : public CMinigameCore, public CSubThread {
    public:
        CGameMaster();
        ~CGameMaster();

        virtual void on_setup(OMOBJMAN *objMan);
        virtual void on_update();
        virtual void on_close();
        virtual void thread_exec(u32 code);

    private:
        bool checkEnd();
        void setResults();
        // member functions that do not use `this` (the original passes it anyway)
        bool checkAllIdle();
        void finishPlayers();
        void setIntroProcs();
        void setPlayProcs();
        void deletePlayers();
        void deleteBalls();
        void deleteChoros();

    private:
        CAutoPtr<CSetHolder> m_holder;      //0x358
        CAutoPtr<CTimer> m_timer;           //0x35C
        CAutoPtr<CHandModels> m_hands;      //0x360
        CAutoPtr<CPaperImages> m_paper;     //0x364
        u8 m_soloWon;                       //0x368
        u8 m_running;                       //0x369
    };
};

#endif

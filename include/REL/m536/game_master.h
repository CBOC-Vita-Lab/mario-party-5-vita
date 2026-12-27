#ifndef M536_GAME_MASTER_H
#define M536_GAME_MASTER_H

#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"

namespace m536 {
    class CGameMaster : public CMinigameCore, public CSubThread {
    public:
        CGameMaster();
        ~CGameMaster();

        virtual void on_setup(OMOBJMAN *objMan);
        virtual void on_update();
        virtual void on_close();
        virtual void on_unused();
        virtual void thread_exec(u32 code);

    private:
        bool checkEnd();

    private:
        CTimer m_timer; //0x358
        int m_frame; //0x35C
    };
};

#endif

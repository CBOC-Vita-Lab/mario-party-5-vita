#ifndef M501_GAME_MASTER_H
#define M501_GAME_MASTER_H

#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/handle.h"

namespace m501 {
    class CGameMaster : public CMinigameCore, public CSubThread {
    public:
        CGameMaster();
        ~CGameMaster();
        
        virtual void on_setup(OMOBJMAN *objMan);
        virtual void on_update();
        virtual void on_close();
        virtual void thread_exec(u32 code);
    
    private:
        void newAisu();
    
    public:
        static const CModel &GetConeModel();
        static const CModel &GetAisuModel();
        
    private:
        CTimer m_timer; //0x358
        CModel m_coneModel; //0x35C
        CModel m_aisuModel; //0x35E
        CHandleMan m_handleMan; //0x360
    };
};

#endif

#ifndef M501_STAGE_H
#define M501_STAGE_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/minigame_core.h"

namespace m501 {
    class CStage : private CGameObject, public CSingleton<CStage> {
    public:
        CStage();
        ~CStage();
        void setAisuMotion();
        virtual void on_update();
        virtual void set_phase(int phase);
        
    private:
        CModel m_stageModel; //0x10
        CModel m_shadowModel; //0x12
        CModel m_cameraModel; //0x14
        CModel m_aisuModel; //0x16
        CTickTimer m_aisuMotionTimer; //0x18
        float m_angle; //0x1C
    };
};

#endif

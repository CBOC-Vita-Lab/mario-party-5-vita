#ifndef M517_STAGE_H
#define M517_STAGE_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/model.h"

namespace m517 {
    // Skeleton; members are filled in by stage.cpp.
    class CStage : private CGameObject, public CSingleton<CStage> {
    public:
        CStage();
        ~CStage();
        virtual void set_phase(int phase);
        virtual void on_update();

        // playfield radius (the original inlines this to the constant 600)
        float getRadius() { return 600.0f; }

        // position the choros run away from
        HuVecF getPos() { return m_pos; }

    private:
        CModel m_model0; //0x10
        CModel m_model1; //0x12
        CModel m_model2; //0x14
    public:
        // the point the choros run away from (the solo player's position)
        HuVecF m_pos;    //0x18
    };
};

#endif

#ifndef M501_PARTICLE_H
#define M501_PARTICLE_H

#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"

namespace m501 {
    class CParticle : private CGameObject, public CSingleton<CParticle> {
    public:
        CParticle();
        ~CParticle();
        virtual void set_phase(int phase);
        virtual void on_update();
        
        static CModel &getInstance();
        static void createFallParticle(HuVecF *pos, int type);
        static void createTakeParticle(HuVecF *pos, int type);
        
    private:
        CModel m_model; //0x10
    };
};

#endif

#ifndef M517_DUST_CLOUD_H
#define M517_DUST_CLOUD_H

#include "REL/m517Dll/gameobj.h"
#include "humath.h"
#include "game/hu3d.h"
#include "game/sprite.h"

namespace m517 {
    // Puff of dust particles that frees itself when all particles have faded out.
    class CDustCloudA : private CGameObject {
    public:
        CDustCloudA(HuVecF *pos, GXColor color, int count);
        ~CDustCloudA();
        virtual void set_phase(int phase);
        void update(Mtx mtx);

    private:
        HU3DMODELID m_mdl;          //0x10
        ANIMDATA *m_anim;           //0x14
        HU3DPARTICLE *m_particle;   //0x18
    };

    // Small ring of dust particles (fixed color, 6 particles)
    class CDustCloudB : private CGameObject {
    public:
        CDustCloudB(HuVecF *pos);
        ~CDustCloudB();
        virtual void set_phase(int phase);
        void initParticles(HU3DPARTICLE *particle);
        void update(Mtx mtx);

    private:
        HU3DMODELID m_mdl;          //0x10
        ANIMDATA *m_anim;           //0x14
        HU3DPARTICLE *m_particle;   //0x18
    };
};

#endif

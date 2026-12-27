#ifndef M517_DUST_EFF_H
#define M517_DUST_EFF_H

#include "humath.h"
#include "game/hu3d.h"
#include "game/sprite.h"

namespace m517 {
    // Textured quad that is drawn flat on the floor through a hook model (size 0x18).
    // Used under kuribo (layer 4).
    class CDustQuad {
    public:
        CDustQuad();
        ~CDustQuad();
        void draw(Mtx *camMtx);

    public:
        ANIMDATA *m_anim;   //0x0
        HuVecF m_pos;       //0x4
        HU3DMODELID m_mdl;  //0x10
        u8 m_color[4];      //0x12 (r, g, b, a)
    };

    // Round fan-shaped dust drawn flat on the floor through a hook model (size 0x14).
    class CDustFan {
    public:
        CDustFan();
        ~CDustFan();
        void draw(Mtx *camMtx);

    public:
        ANIMDATA *m_anim;   //0x0
        HuVecF m_pos;       //0x4
        HU3DMODELID m_mdl;  //0x10
    };
};

#endif

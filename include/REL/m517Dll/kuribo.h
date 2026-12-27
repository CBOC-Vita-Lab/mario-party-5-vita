#ifndef M517_KURIBO_H
#define M517_KURIBO_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m517Dll/stdvec.h"
#include "REL/m517Dll/autoptr.h"
#include "REL/m517Dll/dust_eff.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m517 {
    // Goomba standing around the stage (two of them are created by CStage).
    // Layout: CModel at 0, CGameObject at 4 (its vptr at 0xC), own vptr after the members (0x54).
    // data members (0x14..0x54); a separate non-virtual base because the original puts the own vptr after them
    class CKuriboData {
    public:
        CKuriboData() : m_dust(0) {}
        ~CKuriboData() {}

    protected:
        std::vector<short> m_motions;   //0x14 (capacity, size, data)
        CAutoPtr<CDustQuad> m_dust;     //0x20
        unsigned int m_curMotion;       //0x24
        int m_timer;                    //0x28
        int m_mode;                     //0x2C (-1 = idle, 0 = spin, 1/2 = sway)
        HuVecF m_pos;                   //0x30
        HuVecF m_rot;                   //0x3C
        int m_state;                    //0x48
        int m_wait;                     //0x4C
        int m_dir;                      //0x50
    };

    class CKuribo : public CModel, private CGameObject, private CKuriboData {
    public:
        CKuribo(HuVecF *pos, HuVecF *rot, int mode);
        ~CKuribo();

        virtual void set_phase(int phase);
        virtual void on_update();

        // never called in this module (they do not use `this`)
        void setLight(s16 mdlId);
        void setAmbient(s16 mdlId);

    private:
        void loadMotion(int dataNum);
        void setMotion(unsigned int idx);
        void moveSpin();  // mode 0: walks around in a circle
        void moveSway();  // mode 1/2: turns left and right on the spot
    };
};


#endif

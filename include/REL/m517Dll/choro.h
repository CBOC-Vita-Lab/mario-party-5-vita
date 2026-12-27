#ifndef M517_CHORO_H
#define M517_CHORO_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m517Dll/a_set.h"
#include "REL/m517Dll/autoptr.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "game/hu3d.h"
#include "game/sprite.h"

namespace m517 {
    class CChoro;
    class CPlayer;

    // Dust puff that is shown when a choro pops out of the ground (size 0x20)
    class CChoroDust : private CGameObject {
    public:
        CChoroDust();
        ~CChoroDust();
        virtual void set_phase(int phase);
        void reset(HuVecF *pos);
        void initParticles(HU3DPARTICLE *particle);
        void update(Mtx mtx);

    private:
        HU3DMODELID m_mdl;          //0x10
        ANIMDATA *m_anim;           //0x14
        HU3DPARTICLE *m_particle;   //0x18
        u8 m_done;                  //0x1C
    };

    // Small enemy that pops up from the ground and tries to hit the ball (size 0x7C)
    class CChoro : public CLinkNode<CChoro> {
    public:
        typedef void (CChoro::*ChoroProc)();

        CChoro();
        ~CChoro();

        u8 getActive() { return m_active; }
        float getRadius() { return m_radius; }
        HuVecF *getPos() { return &m_pos; }
        void setPos(HuVecF *pos);
        void resetPopModel();
        void hideShadow();
        void procNone();
        void procNone2();
        void activate(int type, float delay);
        void deactivate(u8 flee, float angle);
        inline void activateInl(int type, float delay);
        inline void setPosInl(HuVecF *pos);
        inline void deactivateInl(u8 flee, float angle); // same body, inlined by the original at its call sites
        void idle();
        void update();
        static void collide(CChoro *choro, CPlayer *player);
        void checkFlee();

    public:
        s16 m_motion[3];        //0x08 (idle, wiggle, walk)
        CModel m_mdl0;          //0x0E (pop up)
        CModel m_mdl1;          //0x10 (shadow)
        CModel m_mdl2;          //0x12 (choro)
        HuVecF m_pos;           //0x14
        float m_radius;         //0x20
        HuVecF m_rot;           //0x24
        u8 m_active;            //0x30
        u8 m_visible;           //0x31
        u8 m_flee;              //0x32
        float m_fleeAngle;      //0x34
        float m_unk38;          //0x38 (unused)
        int m_type;            //0x3C (-1: intro, 0: random)
        float m_time;           //0x40
        float m_time2;          //0x44
        float m_wait;           //0x48
        float m_swing;          //0x4C
        float m_freq;           //0x50
        float m_duration;       //0x54
        float m_delay;          //0x58
        float m_scale;          //0x5C
        int m_state;            //0x60
        int m_dir;              //0x64
        u8 m_motionStarted;     //0x68
        CAutoPtr<CChoroDust> m_dust; //0x6C
        ChoroProc m_proc;       //0x70
    };

    // Manager that spawns the choros (size 0x54)
    class CChoroMgr : private CGameObject, public CSingleton<CChoroMgr> {
    public:
        typedef void (CChoroMgr::*MgrProc)();

        CChoroMgr();
        ~CChoroMgr();
        virtual void set_phase(int phase);
        virtual void on_update();

        void procIntro();
        void procStop();
        void procSpawn();
        void procNone();
        void spawn();
        bool findPos(CChoro *first, CChoro *end, HuVecF *out);

    private:
        MgrProc m_proc;     //0x10
        float m_timer;      //0x1C
        int m_count;        //0x20
        HuVecF m_slot[12];  //0x24
    };
};

#endif

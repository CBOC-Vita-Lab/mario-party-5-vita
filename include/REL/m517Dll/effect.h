#ifndef M517_EFFECT_H
#define M517_EFFECT_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/sphere.h"
#include "REL/m517Dll/a_set.h"
#include "REL/m517Dll/autoptr.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m517 {
    // Dust particle trail that follows a ball (size 0x34)
    class CBallTrail : private CGameObject {
    public:
        CBallTrail();
        ~CBallTrail();
        virtual void set_phase(int phase);

        void setPos(HuVecF *pos);
        void setDir(HuVecF *dir);
        void initParticle(HU3DPARTICLEDATA *p);
        void update(Mtx mtx);

    private:
        HU3DMODELID m_mdl;          //0x10
        ANIMDATA *m_anim;           //0x14
        HU3DPARTICLE *m_particle;   //0x18
        HuVecF m_pos;               //0x1C
        HuVecF m_dir;               //0x28
    };


    class CBall : public CLinkNode<CBall> {
    public:
        typedef void (CBall::*BallProc)();

        CBall(int id);
        ~CBall();

        void reset(HuVecF *pos);
        float getSpeed();
        void getRotation(Qtrn *dst);
        void setAccel(HuVecF *accel);
        void clearVel();
        void update();
        void clampVel(float max);
        void move();
        void rotate(HuVecF *prev, HuVecF *cur);
        void clampArena();

        static void collideBall(CBall *a, CBall *b);

        HuVecF &getVel() { return m_vel; }
        HuVecF *getPos() { return &m_sphere.m_pos; }
        void addVel(HuVecF *v) { VECAdd(v, &m_vel, &m_vel); }

    public:
        Qtrn m_rot;                   //0x08
        Mtx m_mtx;                    //0x18
        BallProc m_proc;              //0x48
        CSphere m_sphere;             //0x54 (pos), 0x60 (radius)
        HuVecF m_prevPos;             //0x64
        HuVecF m_vel;                 //0x70
        HuVecF m_delta;               //0x7C
        HuVecF m_v88;                 //0x88
        HuVecF m_v94;                 //0x94
        HuVecF m_accel;               //0xA0
        int m_id;                     //0xAC
        u8 m_wallHit;                 //0xB0
        int m_sfx;                    //0xB4
        CModel m_model;               //0xB8
        CAutoPtr<CBallTrail> m_trail; //0xBC
    };

    class CPlayer;
};

// ball vs. rival player collision (called for every ball/player pair by the game master)
void fn_1_1CEC(m517::CBall *ball, m517::CPlayer *player);

#endif

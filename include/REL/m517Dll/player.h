#ifndef M517_PLAYER_H
#define M517_PLAYER_H

#include "REL/m517Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/m517Dll/a_set.h"
#include "REL/m517Dll/autoptr.h"
#include "REL/m517Dll/stdvec.h"
#include "REL/m517Dll/effect.h"
#include "REL/m517Dll/paper_eff.h"
#include "REL/m517Dll/dust_eff.h"
#include "REL/m517Dll/input.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/sphere.h"
#include "humath.h"
#include "game/hu3d.h"

namespace m517 {
    class CChoro;

    // The four hands that crush the ball players at the start of the game (size 0x10)
    class CHandModels : public CSingleton<CHandModels> {
    public:
        CHandModels();
        ~CHandModels();
        bool getTransform(int idx, HuVecF *pos, HuVecF *rot);

    private:
        CAutoPtr<CModel> m_model[4];  //0x0
    };

    // One of the four players (size 0xD4). The player with grp == 0 steers the ball, the others are the rivals.
    class CPlayer : public CLinkNode<CPlayer> {
    public:
        typedef void (CPlayer::*PlayerProc)();

        CPlayer(int no);
        ~CPlayer() {}

        int getBusy() { return m_busy; }
        CSphere *getSphere() { return &m_sphere; }
        HuVecF *getPos() { return &m_sphere.m_pos; }
        void resetPos();
        void finish();
        void setStartPos(float z, float soloZ);
        void addMotion(unsigned int dataNum);
        void update();
        void setMotion(int idx, u8 once, float shift);
        void procNone();
        void procIntro();
        void procStart();
        void procPlay();
        void procCaught();
        void procIdle();
        void hitBall(CBall *ball);
        void hitChoro(CChoro *choro);
        void setResult(u8 win);
        void procSoloEnd();
        void procRivalEnd();
        void procEnd();
        void moveSolo(HuVecF *in);
        void applyGravity();
        void moveRival(HuVecF *in);
        void clampArena();

        static void collidePair(CPlayer *a, CPlayer *b);

    public:
        int m_busy;                         //0x08
        u8 m_caught;                        //0x0C
        PlayerProc m_proc;                  //0x10
        int m_no;                           //0x1C
        int m_slot;                         //0x20
        int m_charNo;                       //0x24
        int m_motion;                       //0x28
        bool m_isSolo;                      //0x2C
        CSphere m_sphere;                   //0x30 (pos), 0x3C (radius)
        HuVecF m_rot;                       //0x40
        HuVecF m_scale;                     //0x4C
        HuVecF m_vel;                       //0x58
        HuVecF m_delta;                     //0x64
        HuVecF m_vec70;                     //0x70
        int m_step;                         //0x7C
        int m_state;                        //0x80
        float m_time;                       //0x84
        HuVecF m_target;                    //0x88
        HuVecF m_goal;                      //0x94
        u8 m_flagA0;                        //0xA0
        float m_timer;                      //0xA4
        int m_wait;                         //0xA8
        u8 m_flagAC;                        //0xAC
        int m_arrived;                      //0xB0
        std::vector<short> m_mot_id;        //0xB4
        CAutoPtr<CModel> m_model;           //0xC0
        CAutoPtr<CInput> m_input;           //0xC4
        CAutoPtr<CBall> m_ball;             //0xC8
        CAutoPtr<CPaper> m_paper;           //0xCC
        CAutoPtr<CDustFan> m_fan;           //0xD0
    };
};

#endif

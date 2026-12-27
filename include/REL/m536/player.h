#ifndef M536_PLAYER_H
#define M536_PLAYER_H

#include "REL/m501/stdvec.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/minigame_core.h"
#include "humath.h"
#include "game/hu3d.h"

// 2 byte POD element vector (HU3DMOTID list). The m501 stdvec.h only knows 4 byte POD elements.
namespace std {
    template <class A> class __vector_imp<short, A, 1> : public __vector_pod<short, A> {
    public:
        ~__vector_imp() {}
    };

    template <class A> class vector<short, A> : public __vector_imp<short, A, 1> {
    public:
        unsigned long size() const { return this->m_size; }
        ~vector() {}
    };
}

// Defined once, in player.cpp.
template <> short &std::__vector_pod<short, std::allocator<short> >::at(unsigned long idx);
template <> void std::__vector_pod<short, std::allocator<short> >::reserve(unsigned long n);
template <> void std::__vector_pod<short, std::allocator<short> >::insert(short *pos, unsigned long n, const short &val);

namespace m536 {
    class CPlayer : public CLinkNode<CPlayer> {
    private:
        typedef void (CPlayer::*PlayerProc)();

    public:
        CPlayer(int no);

        static void UpdateAll();
        static void Close();
        static bool CheckFinish();
        static void StartWinnerMove();
        static bool StartPlayerWin();
        static bool HitCheck(int owner, HuVecF *pos);
        static float SubAngle(float a, float b);
        static float SubAngleMax(float a, float b, float max);

    private:
        static void UpdateEngineSe();
        static void Update(CPlayer *player);
        static void ExecList(CLinkNodeBase *list, void (*func)(CPlayer *));
        static void ExecList(CPlayer *begin, CPlayer *end, void (*func)(CPlayer *));
        static float CalcAngle(HuVecF *a, HuVecF *b);
        static void Shoot(int id, HuVecF *pos, float rotY);

        void createMotion(int dataNum);
        void setMotion(int no, bool loop);
        void updatePos();
        void updateModel();
        bool findTarget(float *diff, bool *noTarget);
        bool aiFire();

        void setProc(PlayerProc proc)
        {
            m_proc = proc;
        }
        void proc_start();
        void proc_game();
        void proc_dead();
        void proc_hide();
        void proc_win();
        void proc_lose();
        void proc_input();

    private:
        static CLinkList<CPlayer> s_list;
        PlayerProc m_proc; //0x08
        bool m_posInit; //0x14
        int m_no; //0x18
        int m_charNo; //0x1C
        int m_padNo; //0x20
        int m_motNo; //0x24
        int m_comLevel; //0x28
        float m_fallRot; //0x2C
        HuVecF m_pos; //0x30
        HuVecF m_gunPos; //0x3C
        HuVecF m_vel; //0x48
        bool m_dead; //0x54
        bool m_winner; //0x55
        int m_winTimer; //0x58
        bool m_winMove; //0x5C
        int m_rank; //0x60
        float m_angle; //0x64
        float m_angVel; //0x68
        int m_waitTimer; //0x6C
        int m_life; //0x70
        int m_invTimer; //0x74
        bool m_fireReq; //0x78
        int m_fireTimer; //0x7C
        bool m_winSeOn; //0x80
        int m_winSeHandle; //0x84
        CModel m_model; //0x88
        std::vector<short> m_mot_id; //0x8C
    };
};

#endif

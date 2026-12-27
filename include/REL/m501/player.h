#ifndef M501_PLAYER_H
#define M501_PLAYER_H

#include "REL/m501/stdvec.h"
#include "REL/m501/joint.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/sphere.h"
#include "REL/mg_cpp/minigame_core.h"
#include "humath.h"

namespace m501 { class CPlayer; }
extern "C" HuVecF *fn_1_C400(m501::CPlayer *player, HuVecF *out);
extern "C" float fn_1_C59C(m501::CPlayer *player);
namespace m501 {
    class CAisu;
    class CPlayer;
    
    class CPlayer : public CLinkNode<CPlayer> {
    private:
        typedef void (CPlayer::*PlayerProc)();
        
    public:
        CPlayer(int no);
        
        static void UpdateAll();
        static void Close();
        static void PlayerShow();
        static void GetXZPos(std::vector<HuVec2f> *list);
        static bool CheckWinIdle();
        static bool StartPlayerWin();
        static void startWinnerMove();
        static void SortPlayerList();
        static void GetStartPos(HuVecF *pos, int no);
        static s16 getVoicePan(HuVecF *pos);
        static float SubAngle(float a, float b);
        static float SubAngleMax(float a, float b, float max);
        static void GetStickData(char *x, char *y, char deadZone, char maxVal);
        
    private:
        static void UpdatePlayer(CPlayer *player);
        static void CheckAisu(CPlayer *player);
        static bool ComparePlayer(CLinkNodeBase *a, CLinkNodeBase *b);
        static void execPlayerList(CLinkNodeBase *list, void (*func)(CPlayer *));
        static void execPlayerList(CPlayer *begin, CPlayer *end, void (*func)(CPlayer *));
        
        void createMotion(int dataNum);
        void doStageCollide();
        void getJointPos(HuVecF *pos);
        void startConeDrop(int handle);
        int centerAisu();
        void updateComTargetPos();
        void shrinkCone();
        void setMotion(int no, bool loop);
        float getWinAngleSpeed(float a, float b);
        bool movePlayer(HuVecF *dir);
        void getMoveDir(HuVecF *dir);
        void clampMag();
        void getComMoveDir(HuVecF *dir);
        
        void setProc(PlayerProc proc)
        {
            m_proc = proc;
        }
        void proc_hold_cone();
        void proc_main();
        void proc_drop_cone_start();
        void proc_drop_cone();
        void proc_winner_move();
        void proc_lose();
        void proc_win();
        void proc_shrink_cone();
        
    private:
        static CLinkList<CPlayer> playerList;
        PlayerProc m_proc; //0x08
        int m_no; //0x14
        int m_charNo; //0x18
        int m_padNo; //0x1C
        float m_comLevel; //0x20
        int m_aisuNum; //0x24
        bool m_winner; //0x28
        unsigned int m_coneHandle; //0x2C
        CTickTimer m_idleTimer; //0x30
        CTickTimer m_winTimer; //0x34
        float m_angle; //0x38
        float m_targetAngle; //0x3C
        float m_moveMag; //0x40
        float m_coneScale; //0x44
        CSphere m_sphere; //0x48
        Mtx m_mtx; //0x58
        HuVecF m_lastAsiatoPos; //0x88
        int m_asiatoCount; //0x94
        bool m_running; //0x98
        CModel m_model; //0x9A
        CModel m_coneModel; //0x9C
        CJoint m_joint; //0xA0
        CJoint *m_coneJoint; //0x114
        int m_motNo; //0x118
        std::vector<int> m_mot_id; //0x11C
        int m_comWait; //0x128
        int m_unk12C; //0x12C
        HuVecF m_comTarget; //0x130
        unsigned int m_comAisuHandle; //0x13C
        HuVecF m_comLocalPos; //0x140
    };
};

#endif

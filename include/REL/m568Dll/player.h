// player.cpp: the four players of the tube slide.
// Read by REL/m568Dll.h at the right point (needs CInput/CTube); including it first just pulls in m568Dll.h.
#ifndef M568DLL_H
#include "REL/m568Dll.h"
#else
#ifndef M568DLL_PLAYER_H
#define M568DLL_PLAYER_H
#include "REL/m501/stdvec.h"

namespace m568 {

class CPlayerList;

// pointer to the player's character model; no destructor is emitted for it in the original
class CModelRef {
public:
    CModelRef(CModel *p = 0) : m_ptr(p) {}
    CModel *get() const { return m_ptr; }
    CModel *operator->() const { return m_ptr; }
    CModel *m_ptr;
};

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int no); // fn_1_104FC
#ifdef TARGET_PC
    ~CPlayer()
    {
        if (m_tube.m_ptr && !tubeAlive(m_tube.m_ptr)) {
            m_tube.m_ptr = 0;
        }
    }
#else
    ~CPlayer() {}
#endif

    void setProc(PlayerProc proc) { m_proc = proc; }
    CSphere *getSphere() { return &m_sphere; }

    void resetPos();       // fn_1_FD8C
    void startSolo();      // fn_1_FDEC
    void startTeam();      // fn_1_FE8C
    void setRunMotionA();  // fn_1_FF34
    void setRunMotionB();  // fn_1_FF8C
    void finish();         // fn_1_FFE4
    void procFollow();     // fn_1_100F8
    void initPos(float teamZ, float soloZ); // fn_1_1019C
    void update();         // fn_1_10E9C
    void loadMotion(u32 fileId);            // fn_1_10E14
    void setMotion(int motion, bool loop);  // fn_1_10F54
    void procIdle();       // fn_1_11098
    void procRun();        // fn_1_11230
    void updateInput();    // fn_1_11268
    void updateTube();     // fn_1_11380
    void slideMotion(float t); // fn_1_11630
    void motionStumble();  // fn_1_11784
    void motionBrake();    // fn_1_1184C

    std::auto_ptr<CInput> m_input;     // 0x8
    PlayerProc m_proc;                 // 0xC
    int m_no;                          // 0x18
    int m_charNo;                      // 0x1C
    int m_motion;                      // 0x20
    float m_spin;                      // 0x24
    bool m_solo;                       // 0x28 (member of the solo group)
    CSphere m_sphere;                  // 0x2C (pos), 0x38 (radius)
    int m_zero3C;                      // 0x3C
    bool m_onTube;                     // 0x40
    std::vector<int> m_mot_id;         // 0x44
    std::auto_ptr<CModel> m_model;     // 0x50 (deleted by the inlined ~CPlayer: fn_1_370C call in game_master's list dtor)
    std::auto_ptr<CTube> m_tube;       // 0x54
};

class CPlayerList : public CLinkList<CPlayer>, public CASet<CPlayerList> {
public:
    CPlayerList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x1D); sm_ptr = this; }
    ~CPlayerList() { while (!IsEmpty()) { delete Last(); } }
};

} // namespace m568

#endif
#endif

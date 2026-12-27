#ifndef M539DLL_H
#define M539DLL_H

// Minigame 539 (C++). Shared declarations for all units of m539Dll.
#include <dolphin/types.h>
#include <string.h>
#include "game/hu3d.h"
extern "C" {
#include "game/sprite.h"
}
// TODO(shared header): uses the corrected copies of the mg_cpp singleton/gameobj headers from REL/m501
#include "REL/m501/m501_singleton.h"
#include "REL/m501/m501_gameobj.h"
#include "REL/mg_cpp/linknode.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/m517Dll/random.h"
// TODO(shared header): CCamera::m_pos/m_up/m_target are private
#define private public
#include "REL/mg_cpp/camera.h"
#undef private

// TODO(shared header): include/game/mg/score.h lacks extern "C" guards
extern "C" {
#include "game/mg/score.h"
}
#include "game/mg/timer.h"
#include "REL/mg_cpp/timer.h"

namespace std {
// TODO(shared header): no std::auto_ptr in the shared headers; only the used part
template <typename T>
class auto_ptr {
public:
    auto_ptr(T *p = 0) : m_ptr(p) {}
    ~auto_ptr() { delete m_ptr; }
    void reset(T *p)
    {
        if (m_ptr != p) {
            delete m_ptr;
            m_ptr = p;
        }
    }
    T *get() const { return m_ptr; }
    T *operator->() const { return m_ptr; }
    T &operator*() const { return *m_ptr; }
    T *m_ptr;
};
// same as auto_ptr but without a constructor (the owner assigns m_ptr itself)
template <typename T>
class auto_ptr_raw {
public:
    ~auto_ptr_raw() { delete m_ptr; }
    T *get() const { return m_ptr; }
    T *operator->() const { return m_ptr; }
    T &operator*() const { return *m_ptr; }
    T *m_ptr;
};
}; // namespace std

#ifndef ASSERT_FILE
#define ASSERT_FILE(x, file, line) ((x) ? ((void)0) : (void)(__assert_fail(#x, file, line)))
#endif

// TODO(shared header): global namespace like the original (symbol CASet<...>::sm_ptr)
template <typename T>
class CASet {
public:
    static T *sm_ptr;
    static T *GetPtr()
    {
        ASSERT_FILE(sm_ptr != 0, "a_set.h", 0x20);
        return sm_ptr;
    }
};

namespace m539 {

// ---------------------------------------------------------------------------------------
// Pad input (input.cpp)
struct CInputData {
    int m_unk0; // 0x0 (never touched)
    bool m_pressed; // 0x4
    unsigned int isPressed() const { return m_pressed; }
};

class CInput {
public:
    CInput() { m_data.m_pressed = 0; }
    virtual ~CInput() {}
    virtual void readPad(CInputData &data) = 0;
    void read();
    CInputData &getData() { return m_data; }
    bool isPressed()
    {
        CInputData &d = getData();
        return d.isPressed();
    }
    void clearPressed() { m_data.m_pressed = 0; }

protected:
    CInputData m_data; // 0x4
};

class CInputMan : public CInput {
public:
    CInputMan(int index);
    virtual ~CInputMan() {}
    virtual void readPad(CInputData &data);

protected:
    int m_index; // 0xC
    int m_pad; // 0x10
};

class CInputCom : public CInput, public CSubThread {
public:
    CInputCom();
    virtual ~CInputCom() {}
    virtual void readPad(CInputData &data);
    virtual void thread_exec(u32 code);
};

// ---------------------------------------------------------------------------------------
// Model cache (drum.cpp): returns a shared model for a file id
extern "C" CModel *fn_1_72E8(u32 fileId);

// Patrolling character that walks along a looped path (heiho.cpp)
class CHeiho {
public:
    CHeiho(HuVecF *path, int pathNum);
    ~CHeiho() {}
    void nextPoint();
    void update();

private:
    int m_pathIdx; // 0x0
    HuVecF m_pos; // 0x4
    HuVecF m_target; // 0x10
    HuVecF m_vel; // 0x1C
    float m_rotY; // 0x28
    float m_targetRotY; // 0x2C
    // member object whose destructor is inlined (the original deletes through the member)
    struct ModelSlot {
        ~ModelSlot() { delete m_ptr; }
        CModel *m_ptr;
    } m_model; // 0x30
    HuVecF *m_path; // 0x34
    int m_pathNum; // 0x38
};

// ---------------------------------------------------------------------------------------
// Radial particle burst (effect.cpp)
class CBurstEffect : public CLinkNode<CBurstEffect> {
public:
    CBurstEffect(HuVecF *pos);
    ~CBurstEffect();
    void initParticles(HU3DPARTICLE *particle);
    void update(Mtx mtx);
    static void HookFunc(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);

    HU3DMODELID m_model; // 0x8
    ANIMDATA *m_anim; // 0xC
    HU3DPARTICLE *m_particle; // 0x10
    u8 m_done; // 0x14
};

// ---------------------------------------------------------------------------------------
// Owning pointer to a CHeiho (man_map.cpp)
class CModelPtr {
public:
    CModelPtr(CModel *ptr = 0) { m_ptr = ptr; }
    ~CModelPtr() { delete m_ptr; }
    void reset(CModel *ptr)
    {
        if (m_ptr != ptr) {
            delete m_ptr;
            m_ptr = ptr;
        }
    }
    CModel *operator->() const { return m_ptr; }
    operator CModel *() const { return m_ptr; }
    CModel *get() const { return m_ptr; }
    CModel *m_ptr;
};

class CHeihoPtr {
public:
    CHeihoPtr(CHeiho *ptr = 0); // out of line, defined after ~CMapMan (fn_1_C748)
    ~CHeihoPtr() { delete m_ptr; }
    void reset(CHeiho *ptr)
    {
        if (m_ptr != ptr) {
            delete m_ptr;
            m_ptr = ptr;
        }
    }
    CHeiho *operator->() const { return m_ptr; }

private:
    CHeiho *m_ptr;
};

// Linear fade value (man_map.cpp)
class CFader {
public:
    void setup(float to, int time);
    void setup(int time, float from, float to);
    float update();

private:
    int m_time; // 0x0
    int m_count; // 0x4
    float m_cur; // 0x8
    float m_from; // 0xC
    float m_to; // 0x10
};

// Map / scenery manager (man_map.cpp)
class CMapMan : private CGameObject, public CSingleton<CMapMan> {
public:
    CMapMan();
    ~CMapMan();
    virtual void set_phase(int phase);
    virtual void on_update();
    void idle();

private:
    CModelPtr m_shadowModel; // 0x10
    CModelPtr m_lightModel; // 0x14
    CHeihoPtr m_heiho[2]; // 0x18
    void (CMapMan::*m_phaseFunc)(); // 0x20
    int m_sprGrp; // 0x2C
    CFader m_fade; // 0x30
};

// ---------------------------------------------------------------------------------------
// Slot-machine drum (drum.cpp)

class CDrum : public CLinkNode<CDrum> {
public:
    CDrum(CModel *parent, const char *objName, int camIdx);
    ~CDrum() {}
    void update();   // spin and animate
    void start();    // begin spinning
    void stop();     // stop at a random slot
    void flash();    // start the "hit" flash timer
    void hitEffect();
    void killModel();
    bool isStopped();
    int getSymbol(); // 0..2 = symbol, 3 = no model, 4 = still spinning

    float m_rot;           // 0x8
    float m_speed;         // 0xC
    int m_state;           // 0x10: 0 idle, 1 spinning, 2 stopped, 3 flashing
    u8 m_pad14[0x10];      // 0x14
    CModelPtr m_model;     // 0x24 (drum)
    CModelPtr m_lampA;     // 0x28
    CModelPtr m_lampB;     // 0x2C
    int m_flashTimer;      // 0x30
};

// Three symbols of the same kind pay out (drum.cpp)
class CPayout {
public:
    void reset();
    int add(int a, int b, int c);

    int m_unk0;  // 0x0 (never touched)
    int m_total; // 0x4
};

// Tree node of the model cache (std::map<u32, CModel *> of the original)
struct CModelNode {
    CModelNode *left;      // 0x0
    CModelNode *right;     // 0x4
    u32 parentColor;       // 0x8: parent pointer, bit 0 = red
    u32 key;               // 0xC
    CModel *value;         // 0x10

    CModelNode *parent() { return (CModelNode *)(parentColor & ~1u); }
    bool isRed() { return (parentColor & 1) != 0; }
    void setRed() { parentColor |= 1; }
    void setBlack() { parentColor &= ~1u; }
};

struct CModelPair {
    u32 key;
    CModel *value;
};

class CModelTree {
public:
    CModelTree() {}
    CModelTree(const u8 &a, const u8 &b); // fn_1_7AD0 (two bool flags in the original, passed by reference)
    ~CModelTree();
    CModelNode *header() { return (CModelNode *)&m_root; }
    CModelNode *lowerBound(const u32 &key);
    CModelNode *insert(const CModelPair &pair, bool *inserted);
    CModelNode *insertNode(CModelNode *parent, bool left, bool leftmost, const CModelPair &pair);
    void erase(CModelNode *node);
    static void rebalance(CModelNode *node, CModelNode *root);
    static void rotateRight(CModelNode *node, CModelNode **root);
    static void rotateLeft(CModelNode *node, CModelNode **root);

    u32 m_count;           // 0x0
    CModelNode *m_root;    // 0x4 (header.left)
    CModelNode *m_leftmost; // 0x8 (header.right)
};

// Model cache singleton (drum.cpp)
class CModelCache : public CSingleton<CModelCache> {
public:
    CModelCache();
    ~CModelCache();
    CModel *get(u32 fileId);
    CModelTree m_tree;
};

// ---------------------------------------------------------------------------------------
// Camera object (camera.cpp)
class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void proc_B3C0(); // idle
    void proc_B3C4(); // zoom out from the quad view to the full screen
    using CGameObject::m_phaseBit;

    CCamera m_camera0;  // 0x10
    CCamera m_camera1;  // 0x34
    int m_frame;        // 0x58
    CameraProc m_proc;  // 0x5C
    int m_unk68;        // 0x68 (never touched, but the original allocates 0x6C bytes)
};

// ---------------------------------------------------------------------------------------
// Floating score pop-ups (scorespr.cpp)
class CScoreSpr : public CLinkNode<CScoreSpr> {
public:
    typedef void (CScoreSpr::*SprProc)();

    CScoreSpr(HuVecF *pos, int value, int type);
    ~CScoreSpr();
    void procRise(); // fn_1_F5C4: rises and grows
    void procFade(); // fn_1_F744: fades out, then deletes itself

    HuVecF m_pos;       // 0x8
    int m_value;        // 0x14
    int m_frame;        // 0x18
    MGSCORE *m_score;   // 0x1C
    SprProc m_proc;     // 0x20
};

class CScoreSprMan : private CGameObject, public CSingleton<CScoreSprMan> {
public:
    CScoreSprMan();
    ~CScoreSprMan();
    virtual void set_phase(int phase);
    virtual void on_update();
};

// ---------------------------------------------------------------------------------------
// One player's slot machine (score.cpp)
class CDrumPtr {
public:
    CDrumPtr(CDrum *ptr = 0); // defined last in score.cpp (fn_1_11030)
    // ORIGINAL BUG: the original destructor only frees the memory (CDrum was an incomplete type there),
    // so the drum's models are not released here.
    ~CDrumPtr() { operator delete(m_ptr); }
    void reset(CDrum *ptr)
    {
        if (m_ptr != ptr) {
            delete m_ptr;
            m_ptr = ptr;
        }
    }
    CDrum *get() const { return m_ptr; }
    CDrum *m_ptr;
};

class CScore;

class CScoreList : public CLinkList<CScore>, public CASet<CScoreList> {
public:
    CScoreList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0xD); sm_ptr = this; }
    ~CScoreList();
};

class CScore : public CLinkNode<CScore> {
public:
    typedef void (CScore::*ScoreProc)();

    CScore(int index);
    ~CScore() {}
    // the original's CLinkNode::next() goes through CLinkNodeBase::getNextNode() (two inline levels)
    CScore *nextNode() { return (CScore *)((CLinkNodeBase *)this)->getNextNode(); }
    void hitHead();       // fn_1_10400
    void jackpotStart();  // fn_1_1044C
    void jackpotEnd();    // fn_1_104A8
    void spawnBurst();    // fn_1_10504
    void update();        // fn_1_105F4
    void startDrums();    // fn_1_10A90
    void flashDrums();    // fn_1_10B58
    void stopNextDrum();  // fn_1_10BE8
    int checkLine(int line); // fn_1_10CEC
    static bool allDone(); // fn_1_10E64
    void updateLever();   // fn_1_10F14
    void setDigit(int idx, float value); // fn_1_FC08
    int getStopped() { return m_stopped; }
    int getScore() { return m_score; }
    HuVecF &getHeadPos() { return m_headPos; }
    HuVecF &getHeadVel() { return m_headVel; }

    int m_index;                 // 0x8
    u8 m_pad0C[0x10];            // 0xC
    CModelPtr m_body;            // 0x1C
    CModelPtr m_arm;             // 0x20
    CDrumPtr m_drum[3][3];       // 0x24
    CModelPtr m_lever;           // 0x48
    CModelPtr m_head;            // 0x4C
    CModelPtr m_digit[3];        // 0x50
    HuVecF m_headPos;            // 0x5C
    HuVecF m_headPrev;           // 0x68
    HuVecF m_headVel;            // 0x74
    float m_leverAngle;          // 0x80
    CFader m_leverFade;          // 0x84
    CFader m_counter;            // 0x98
    int m_stopped;               // 0xAC (number of stopped drums)
    int m_score;                 // 0xB0
    std::auto_ptr_raw<CScoreSpr> m_pop; // 0xB4 (original: not zeroed by a member initializer)
    int m_unkB8;                 // 0xB8
    int m_sndHandle;             // 0xBC
    int m_lastValue;             // 0xC0
    int m_tick;                  // 0xC4
};

inline CScoreList::~CScoreList()
{
    while (!IsEmpty()) {
        delete Last();
    }
}

// ---------------------------------------------------------------------------------------
// Player character (player.cpp)
// Minimal std::vector<u16> (capacity, size, data) used for the motion ids
// The original destructor is a three level class chain (fn_1_D498 / D52C / D5B8); the innermost one calls two
// empty hooks that only show up as calls when the destructor is expanded deeply (fn_1_86A4 / 86A8)
class CMotVecBase {
public:
    ~CMotVecBase()
    {
        if (dataRef()) {
            destroyRange();
            s16 *data = dataRef();
            freeHook();
            operator delete(data);
        }
    }
    s16 *&dataRef() { return m_data; }
    void freeHook() {}      // fn_1_86A4
    void destroyRange() {}  // fn_1_86A8

    u32 m_cap;
    u32 m_size;
    s16 *m_data;
};

class CMotVecMid : public CMotVecBase {
public:
    ~CMotVecMid() {}
};

class CMotVec : public CMotVecMid {
public:
    CMotVec();
    ~CMotVec() {}
    s16 &at(u32 idx);
    void reserve(u32 n);
    void insert(s16 *pos, u32 n, const s16 &val);
    s16 *end() { return dataRef() + m_size; }
};

inline CMotVec::CMotVec()
{
    m_cap = 0;
    m_size = 0;
    m_data = 0;
}

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int index, CScore *score);
    ~CPlayer() {}
    CPlayer *nextNode() { return (CPlayer *)((CLinkNodeBase *)this)->getNextNode(); }
    void update();    // fn_1_D788
    void win();       // fn_1_E114
    void lose();      // fn_1_E224
    void addMotion(u32 id);          // fn_1_D710
    void setMotion(int idx, bool loop); // fn_1_D8A0
    void physics();                  // fn_1_D9E4
    void setState(int state);        // fn_1_DAF0
    void stateIdle();                // fn_1_DEDC (state 0)
    void stateJump();                // fn_1_DF6C (state 1)
    void stateFall();                // fn_1_E008 (state 2)
    void stateLand();                // fn_1_E07C (state 3)
    void proc_E304();                // empty
    void proc_E308();                // intro: placed on the stage
    void proc_E394();                // intro: waits, then jumps
    void proc_E554();                // jump to the machine
    void proc_E6C0();                // hanging on the machine
    void proc_E864();                // spins down
    void proc_E940();                // waits, then hands control to the pad
    void proc_E9EC();                // play: dispatch on the state
    static CInput *createInput(int index); // fn_1_D010

    std::auto_ptr<CInput> m_input; // 0x8
    PlayerProc m_proc;             // 0xC
    int m_index;                   // 0x18
    int m_charNo;                  // 0x1C
    float m_height;                // 0x20
    HuVecF m_pos;                  // 0x24
    int m_unk30;                   // 0x30
    int m_motion;                  // 0x34
    int m_unk38;                   // 0x38
    CMotVec m_motId;               // 0x3C (std::vector<u16> m_mot_id)
    CModelPtr m_model;             // 0x48
    HuVecF m_vel;                  // 0x4C
    HuVecF m_acc;                  // 0x58
    float m_rotY;                  // 0x64
    u8 m_flag68;                   // 0x68
    int m_timer;                   // 0x6C
    CScore *m_score;               // 0x70
};

class CPlayerList : public CLinkList<CPlayer>, public CASet<CPlayerList> {
public:
    CPlayerList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0xD); sm_ptr = this; }
    ~CPlayerList() { while (!IsEmpty()) { delete Last(); } }
};

// Both object sets live in one allocation (0x10 bytes)
class CObjListHolder {
public:
    CObjListHolder() {}
    ~CObjListHolder() {}

    CPlayerList m_players; // 0x0
    CScoreList m_scores;   // 0x8
};

// ---------------------------------------------------------------------------------------
// Game flow (game_master.cpp)
struct CRankEntry {
    CRankEntry()
    {
        m_index = 0;
        m_score = 0;
    }
    int m_index; // 0x0 player index
    int m_score; // 0x4
};

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_exec(u32 code);
    int rankPlayers(); // fn_1_8E10: orders the players, plays win/lose poses; false if nobody scored

    CTimer m_timer;           // 0x358
    CPlayer *m_player[4];     // 0x35C
    std::auto_ptr<CObjListHolder> m_objs; // 0x36C
    CScore *m_scoreObj[4];    // 0x370
};

} // namespace m539

#endif

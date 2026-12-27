#ifndef M521DLL_H
#define M521DLL_H

// Mario Party 5 minigame m521 (clock minigame), C++ module. All symbols of this module are stripped (fn_1_XXX).
// Shared engine helper classes come from include/REL/mg_cpp; m501's corrected singleton header is reused.
// Use src/REL/m521Dll/chk.py (not check.py) to compare: it renames mangled C++ symbols to fn_1_XXX by size/order.

#include "REL/m501/m501_math.h"
#include <string.h>
#include <stdio.h>
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
extern "C" {
#include "game/gamework.h"
}
#include "REL/m501/m501_singleton.h"

void operator delete(void *);

// TODO(shared header): mg_cpp/game_object.h does not match the original CGameObject (see m501_gameobj.h).
#define MGCPP_GAME_OBJECT_H
#include "REL/mg_cpp/assert.h"
#include "REL/mg_cpp/linknode.h"

class CGameObject : protected CLinkNode<CGameObject> {
public:
    CGameObject()
    {
        m_phaseBit = 0;
        s_objectList.InsertBack(this);
    }
    virtual ~CGameObject() {}

public:
    enum ObjPhase {
        PHASE_INIT,
        PHASE_START,
        PHASE_GAME,
        PHASE_FINISH,
        PHASE_CLOSE
    };
    virtual void set_phase(int phase) = 0;
    virtual void on_update(); // out of line (key function): the vtable/dtor are emitted in the library unit only

public:
    static void SetGlobalPhase(ObjPhase phase);
    static bool IsAllStop();
    static void UpdateAll();
    static void Close();
    static ObjPhase GetGlobalPhase();

protected:
    int m_phaseBit;

public:
    static CLinkList<CGameObject> s_objectList;
    static ObjPhase s_phase;
};

#ifdef TARGET_PC
// GCC: the original's weak empty CGameObject::on_update (key function) has no source here; an inline definition makes the vtable/typeinfo be emitted in every unit that needs them
inline void CGameObject::on_update() {}
#endif

// NOTE: ~CGameObject is declared out of line (defined weak in m521.cpp via mg_cpp/game_object.h). The original
// inlines it into every derived dtor without emitting a weak copy per unit; no way found to reproduce that, so
// derived destructors here call it (a few bytes smaller than the original, same behaviour).

#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/camera.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/m511Dll/random.h"
#include "game/audio.h"

namespace m521 {

// Owning pointer element used for arrays inside CClock (ctor clears, dtor deletes the pointee).
template <class T>
class CAutoPtr {
public:
    CAutoPtr() { set(0); }
    ~CAutoPtr() { delete m_ptr; }
    void set(T *p); // out of line (not inlined in the original)
    CAutoPtr &operator=(T *p)
    {
        if (m_ptr != p) {
            delete m_ptr;
            m_ptr = p;
        }
        return *this;
    }
    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }

    T *m_ptr;
};

template <class T>
void CAutoPtr<T>::set(T *p)
{
    m_ptr = p;
}

// Owning pointer member, fully inline (stage.cpp and others); CAutoPtr above keeps its ctor/set out of line (clock.cpp).
template <class T>
class COwnPtr {
public:
    COwnPtr() { m_ptr = 0; }
    ~COwnPtr() { delete m_ptr; }
    COwnPtr &operator=(T *p)
    {
        if (m_ptr != p) {
            delete m_ptr;
            m_ptr = p;
        }
        return *this;
    }
    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }

    T *m_ptr;
};

// Owning pointer member without constructor and with a plain assignment (stage.cpp models)
template <class T>
class CModelPtr {
public:
    CModelPtr() {}
    CModelPtr(T *p) { m_ptr = p; }
    ~CModelPtr() { delete m_ptr; }
    CModelPtr &operator=(T *p)
    {
        m_ptr = p;
        return *this;
    }
    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }

    T *m_ptr;
};

struct CClockInt {
    CClockInt() { m_val = 0; }
    int m_val;
};

// clock_hand.cpp: a clock hand model that rotates around Y relative to a base matrix. size 0x68
class CClockHand {
public:
    CClockHand(unsigned int fileId, Mtx base);
    ~CClockHand();
    void setAngle(float angle);
    float (*getMtx())[4] { return m_cur; }

    CModel m_model; // 0x00

    Mtx m_base;    // 0x04
    Mtx m_cur;     // 0x34
    float m_angle; // 0x64
};

// clock.cpp: one clock (id 0, 1 or 2) with two hands and two face models. size 0x74
class CClock {
public:
    CClock(int id, HuVecF *pos);
    ~CClock();
    bool IsReady();
    void getHandDir(HuVecF *out, int hand);
    void getHandPoint(HuVecF *out, int hand, float a, float b);
    void start();
    bool isIdle();
    void setAngleA(int a, int b);
    void setAngleB(int a, int b);
    void copyAngleB();
    void enable();
    void disable();
    bool checkHand(HuVecF *pos, int hand);
    void playSe(int hand);
    void stopSe(int hand);
    void update();
    void updateState();
    u8 isEnabled(int hand);
    int rotate(int hand, float delta);
    int pushOut(HuVecF *pos);
    int checkPush(HuVecF *pos, HuVecF *dir, float *depth);
    int checkSegment(HuVecF *a, HuVecF *b);
    int whichFree(int hand);
    bool fixHand(int hand);
    bool checkSpan(float angle);
    bool canSwap(int hand, int dir);
    bool checkOverlap(float angle);
    bool checkNear(float angle);
    int swapDir(int hand);
    float arcDist(int hand);
    int checkStuck();

    int m_id;                       // 0x00
    HuVecF m_pos;                   // 0x04
    float m_time;                   // 0x10
    u8 m_enable[2];                 // 0x14
    int m_lag[2];                   // 0x18
    int m_state;                    // 0x20
    float m_timer;                  // 0x24
    float m_angle[2];               // 0x28
    float m_moved[2];               // 0x30
    float m_target[2];              // 0x38
    float m_target2[2];             // 0x40
    int m_tick;                     // 0x48
    int m_se[2];                    // 0x4C
    CClockInt m_cnt[2];             // 0x54
    int m_lastTick[2];              // 0x5C
    CAutoPtr<CClockHand> m_hand[2]; // 0x64
    CAutoPtr<CModel> m_face[2];     // 0x6C
};

// debug_line.cpp: a debug line drawn through a model hook. size 0x20
class CDebugLine {
public:
    CDebugLine();
    ~CDebugLine();
    void draw(Mtx *mtx);

    s16 m_mdlId;   // 0x00
    HuVecF m_p1;   // 0x04
    HuVecF m_p2;   // 0x10
    u8 m_color[4]; // 0x1C
};

// camera.cpp. size 0x80
class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void setFocus(int side);
    void proc_wait();
    void proc_null();
    void proc_lerp();

    CCamera m_camera;      // 0x10
    CCameraView m_viewCur; // 0x34
    CCameraView m_viewTo;  // 0x50
    int m_timer;           // 0x6C
    CameraProc m_proc;     // 0x70
    HU3DMODELID m_motionMdl; // 0x7C

    void setProc(CameraProc proc) { m_proc = proc; }
};

// score.cpp: score display (two sides, each a sprite group with three digit/pip slots). size 0x4C
class CScore : private CGameObject, public CSingleton<CScore> {
public:
    struct Side {
        s16 m_grp;      // 0x00 sprite group
        int m_count;    // 0x04 points shown
        int m_slot[3];  // 0x08 pip animation counters (0x12 = hidden)
        float m_x;      // 0x14
        float m_y;      // 0x18
    };

    CScore();
    ~CScore();
    virtual void set_phase(int phase);
    virtual void on_update();

    void initSide(int idx);
    void setCount(int idx, int count);

    u8 m_active;     // 0x10
    Side m_side[2];  // 0x14
};

// stage.cpp: the arena with its three clocks. size 0x30
class CStage : private CGameObject, public CSingleton<CStage> {
public:
    typedef void (CStage::*StageProc)();

    CStage();
    ~CStage();
    virtual void set_phase(int phase);
    virtual void on_update();

    void proc_null(); // fn_1_15080
    void setProc(StageProc proc) { m_proc = proc; }

    COwnPtr<CClock> m_clock0; // 0x10
    COwnPtr<CClock> m_clock2; // 0x14
    COwnPtr<CClock> m_clock1; // 0x18
    CModelPtr<CModel> m_stage; // 0x1C
    CModelPtr<CModel> m_fence; // 0x20
    StageProc m_proc;          // 0x24
};

// player.cpp: MSL vector<s16> layout (capacity, size, data) used for the motion ids
class CVecS16Pod {
public:
    u32 m_cap;   // 0x00
    u32 m_size;  // 0x04
    s16 *m_data; // 0x08
    CVecS16Pod()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~CVecS16Pod()
    {
        s16 **pd2;
        s16 **pd = &m_data;
        if (*pd) {
            pd2 = &m_data;
            s16 *p = *pd2;
            ::operator delete(p);
        }
    }
    u32 size() { return m_size; }
};

class CVecS16Imp : public CVecS16Pod {
public:
    ~CVecS16Imp() {}
};

class CVecS16;
} // namespace m521
extern "C" s16 *fn_1_179F4(m521::CVecS16 *vec, int idx);
namespace m521 {

class CVecS16 : public CVecS16Imp {
public:
    ~CVecS16() {}
    s16 *at(int idx) { return fn_1_179F4(this, idx); }
};

class CPlayer;
class CGameMaster;

// driver.cpp: produces the stick/button input of one player (pad or AI)
class CDriver {
public:
    struct INFO {
        float m_lv;  // 0x00 AI level 0..1 (set by CPlayer, read by the AI)
        float m_x;   // 0x04 stick x
        float m_y;   // 0x08 stick y
        float m_mag; // 0x0C stick magnitude
        bool m_btn;  // 0x10 button
    };

    CDriver()
    {
        m_info.m_x = 0.0f;
        m_info.m_y = 0.0f;
        m_info.m_mag = 0.0f;
        m_info.m_btn = 0;
    }
    virtual ~CDriver() {}
    virtual void ctrl(INFO &info) = 0;
    void update(); // fn_1_AF00

    INFO m_info; // 0x04
};

class CDriverAsPad : public CDriver {
public:
    CDriverAsPad(int playerNo);
    ~CDriverAsPad() {}
    virtual void ctrl(INFO &info);

    int m_player; // 0x18
    int m_padNo;  // 0x1C
};

// One queued AI step: a member function of the driver. The original keeps these in an MSL deque used as a stack;
// this is a plain growable array with the same behaviour (NONMATCHING container).
class CDriverAsAI;
typedef void (CDriverAsAI::*CDriverProc)(CDriver::INFO &);

struct CDriverStep {
    CDriverAsAI *m_obj; // 0x00
    CDriverProc m_proc; // 0x04
};

class CDriverStack {
public:
    CDriverStack()
    {
        m_size = 0;
        m_cap = 0;
        m_buf = 0;
        m_pad[0] = 0;
        m_pad[1] = 0;
        m_pad[2] = 0;
        m_pad[3] = 0;
    }
    ~CDriverStack()
    {
        if (m_buf) {
            ::operator delete(m_buf);
        }
    }
    u32 size() { return m_size; }
    CDriverStep *back() { return &m_buf[m_size - 1]; }
    void push_back(CDriverStep *step);
    void pop_back(); // out of line (original: MSL deque pop_back fn_1_DDEC)

    u32 m_size;         // 0x00
    u32 m_cap;          // 0x04
    CDriverStep *m_buf; // 0x08
    u32 m_pad[4];       // 0x0C (the original MSL deque is 0x1C bytes)
};

class CDriverAsAI : public CDriver {
public:
    CDriverAsAI(CPlayer *player);
    ~CDriverAsAI();
    virtual void ctrl(INFO &info);

    void proc00(INFO &info);
    void proc01(INFO &info);
    void proc02(INFO &info);
    void proc03(INFO &info); // fn_1_C51C (number guessed)
    void proc04(INFO &info); // fn_1_C790 (number guessed)
    void proc05(INFO &info); // fn_1_C9C8 (number guessed)
    void proc0e(INFO &info);
    void proc0f(INFO &info);

    void setNextHand();                         // fn_1_C060
    bool isOtherHand();                         // fn_1_C164
    void approach(INFO &info, int dist, float len); // fn_1_CDDC
    void replaceStep(CDriverProc proc);         // fn_1_D0F0
    void pushStep(CDriverProc proc);            // fn_1_D1F8
    void popStep();                             // fn_1_D26C
    void draw(Mtx mtx);                         // fn_1_D2B0 (debug draw)
    void trace(int line, const char *name);     // fn_1_D298

    CModel m_dbgModel;     // 0x18
    CDriverStack m_steps;  // 0x1C
    CPlayer *m_player;     // 0x38
    int m_hand;            // 0x3C
    int m_hit;             // 0x40
    HuVecF m_hitDir;       // 0x44
    float m_hitDepth;      // 0x50
    HuVecF m_dir;          // 0x54
    int m_timer;           // 0x60
    int m_wait;            // 0x64
    int m_timer2;          // 0x68
    int m_frames;          // 0x6C
    float m_angle;         // 0x70
    bool m_hard;           // 0x74
    HuVecF m_target;       // 0x78
    int m_pad84;           // 0x84
    int m_pad88;           // 0x88
    int m_pad8C;           // 0x8C
    int m_trace;           // 0x90
};

// player.cpp: owning pointer to a driver (virtual destructor), no constructor
class CDriverPtr {
public:
    CDriverPtr(CDriver *p) { m_ptr = p; }
    ~CDriverPtr() { delete m_ptr; }
    CDriverPtr &operator=(CDriver *p)
    {
        m_ptr = p;
        return *this;
    }
    CDriver *operator->() const { return m_ptr; }
    operator CDriver *() const { return m_ptr; }

    CDriver *m_ptr;
};

// The list head of all players (a_set.h): heap allocated, found through sm_ptr
class CPlayerSet : public CLinkList<CPlayer> {
public:
    CPlayerSet()
    {
        ((sm_ptr == 0) ? ((void)0) : (void)(__assert_fail("sm_ptr == NULL", "a_set.h", 0x11)));
        sm_ptr = this;
    }
    ~CPlayerSet();

    static CPlayerSet *sm_ptr;
};

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int no, int slot);
    ~CPlayer() {}

    void update();                         // fn_1_15F04 (PTMF target of the game master)
    void proc_start();                     // fn_1_16648
    void proc_main();                      // fn_1_1763C
    void rumble(int kind);                 // fn_1_1644C
    CClock *getClock();                    // fn_1_1650C
    void setMotion(int motion, u8 loop);   // fn_1_1654C
    void movePos();                        // fn_1_168C0
    void limitPos();                       // fn_1_16720
    float getClockDist();                  // fn_1_16BD0
    void setState(int state);              // fn_1_16C54
    void state_idle();                     // fn_1_16F98
    void state_walk();                     // fn_1_170F8
    bool readInput();                      // fn_1_17218
    void state_push();                     // fn_1_173B8
    void state_fall();                     // fn_1_173EC
    void state_land();                     // fn_1_1743C
    void state_stun();                     // fn_1_174B0
    void getFacing(HuVecF *out);           // fn_1_17578
    bool isBusy();                         // fn_1_17760
    void reqWin();                         // fn_1_17788
    void reqLose();                        // fn_1_17794
    void state_end();                      // fn_1_177A0
    void reset();                          // fn_1_17840
    void setWin();                         // fn_1_17884
    void setLose();                        // fn_1_17920
    void setHide();                        // fn_1_179E8
    bool isCPU();                          // fn_1_15D68
    CPlayer *getPartner() { return m_partner; }
    void setPartner(CPlayer *p) { m_partner = p; }    void addMotion(u32 fileId);            // fn_1_15DF0
    void setProc(PlayerProc proc) { m_proc = proc; }

    CDriverPtr m_driver;          // 0x08
    PlayerProc m_proc;            // 0x0C
    int m_no;                     // 0x18
    int m_slot;                   // 0x1C
    int m_charNo;                 // 0x20
    int m_motion;                 // 0x24
    HuVecF m_pos;                 // 0x28
    float m_f34;                  // 0x34
    int m_i38;                    // 0x38
    int m_cooldown;               // 0x3C
    int m_timer40;                // 0x40
    int m_timer44;                // 0x44
    int m_timer48;                // 0x48
    CPlayer *m_partner;           // 0x4C
    u8 m_u50;                     // 0x50
    u8 m_hide;                    // 0x51
    int m_event;                  // 0x54
    int m_frame;                  // 0x58
    int m_hit;                    // 0x5C
    float m_angle;                // 0x60
    float m_angleTo;              // 0x64
    HuVecF m_vel;                 // 0x68
    HuVecF m_acc;                 // 0x74
    int m_state;                  // 0x80
    CVecS16 m_motIds;             // 0x84
    CModelPtr<CModel> m_model;    // 0x90
};

// game_master.cpp
class CGameMaster : public CMinigameCore, public CSubThread {
public:
    struct Door {
        u8 m_busy;                  // 0x00
        int m_se;                   // 0x04
        int m_seTime;               // 0x08
        CModel *m_model;            // 0x0C (door model of this side)
        Door() { m_seTime = 0; }
    };

    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_exec(u32 code);

    int pollPress();                 // fn_1_1204C
    int getPressMask();              // fn_1_1214C
    void startPress(int mask);       // fn_1_122C4
    void openDoor(int idx);          // fn_1_12448
    void playRound();                // fn_1_12640

    CTimer m_timer;                  // 0x358
    int m_score[2];                  // 0x35C
    int m_pno[2][2];                 // 0x364
    int m_lastPress;                 // 0x374
    CPlayer *m_player[2][2];         // 0x378
    CModelPtr<CPlayerSet> m_set;     // 0x388 (plain owning pointer: assignment stores without the delete guard)
    Door m_door[2];                  // 0x38C
};

} // namespace m521

extern m521::CClock *lbl_1_bss_A50;
extern m521::CClock *lbl_1_bss_A54;
extern m521::CClock *lbl_1_bss_A58;

#endif

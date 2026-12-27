#ifndef M512DLL_H
#define M512DLL_H

// Mario Party 5 minigame m512, C++ module.
// Shared engine helper classes come from include/REL/mg_cpp; m501's corrected singleton header is reused.

#ifndef M511_REAL_MATH
#include "REL/m501/m501_math.h"
#endif
#include <string.h>
#include <stdio.h>
#include "game/hu3d.h"
#include "REL/m501/m501_singleton.h"

void operator delete(void *);

// TODO(shared header): game/gamework.h lacks extern "C" for these (the original calls them unmangled)
extern "C" {
u32 GWMgRecordGet(s32 id);
void GWMgRecordSet(s32 id, u32 value);
}


// TODO(shared header): mg_cpp/game_object.h does not match the original CGameObject (see m501_gameobj.h).
// This copy keeps on_update() inline (m511 emits it as a weak function in the boat unit).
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
    virtual void on_update() {}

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

#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/camera.h"

namespace m512 {

// 16-bit element vector (MSL std::vector<s16> layout: capacity, size, data). Helper functions
// (fn_1_CA88 at, fn_1_CBC0 insert, fn_1_CF70 reserve, fn_1_9818 deleting dtor) live in player.cpp.
class CVecS16Pod {
public:
    u32 m_cap;  // +0
    u32 m_size; // +4
    s16 *m_data; // +8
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
    void clear()
    {
        m_size = 0;
    }
    u32 size() { return m_size; }
};

class CVecS16Imp : public CVecS16Pod {
public:
    ~CVecS16Imp() {}
};

class CVecS16;
} // namespace m512
extern "C" s16 *fn_1_CA88(m512::CVecS16 *vec, int idx);
namespace m512 {

class CVecS16 : public CVecS16Imp {
public:
    ~CVecS16() {}
    s16 *at(int idx) { return fn_1_CA88(this, idx); }
};

class CStage;
class CCameraObj;
class CMgStatus;
class CStopwatch;
class CPlayer;
class CDustMan;
class CZako2;
class CZakoMan;
class CZako;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_init();
    virtual void thread_exec(u32 code);

private:
    void finishGame();
    bool updateTime();
    bool updateRecord();

public:
    CTimer m_timer;          // 0x358
    CStopwatch *m_stopwatch; // 0x35C
    int m_frame;             // 0x360
    int m_record;            // 0x364
    bool m_timeAttack;       // 0x368
};

class CStage : private CGameObject, public CSingleton<CStage> {
public:
    CStage();
    ~CStage();
    virtual void on_update();
    virtual void set_phase(int phase);

    CModel m_mdl0; // 0x10
    CModel m_mdl1; // 0x12
    CModel m_mdl2; // 0x14
    CModel m_mdl3; // 0x16
    CModel m_mdl4; // 0x18
    CModel m_mdl5; // 0x1A
    CModel m_mdl6; // 0x1C
    CModel m_mdl7; // 0x1E
};

// TEMP STUBS (replaced as units are decompiled)

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int no);
    ~CPlayer();
    static void shuffleOrder();

    // PTMF targets (original names unknown)
    void proc_A(); // fn_1_AF04
    void proc_B(); // fn_1_B030
    void setMotion(int motion, u8 loop); // fn_1_ADEC
    void setMotionI(int motion, u8 loop);

    void setProc(PlayerProc proc)
    {
        m_proc = proc;
    }
    u8 &hit() { return m_hit; }

    u8 m_pad8;           // 0x08
    u8 m_hit;            // 0x09
    PlayerProc m_proc;   // 0x0C
    int m_no;            // 0x18
    int m_charNo;        // 0x1C
    int m_padNo;         // 0x20
    int m_motion;        // 0x24
    int m_dif;           // 0x28
    float m_angle;       // 0x2C
    float m_turn;        // 0x30
    float m_speed;       // 0x34
    int m_bump;          // 0x38
    int m_zero3C;        // 0x3C
    HuVecF m_pos;        // 0x40
    HuVecF m_prevPos;    // 0x4C
    HuVecF m_vel;        // 0x58
    float m_velMag;      // 0x64
    int m_score;         // 0x68
    float m_polar;       // 0x6C
    int m_rank;          // 0x70
    float m_radius;      // 0x74
    CModel m_model;      // 0x78
    CModel m_itemModel;  // 0x7A
    u8 m_out;            // 0x7C
    u8 m_winner;         // 0x7D
    float m_outScore;    // 0x80
    u8 m_flag84;         // 0x84
    int m_lap;           // 0x88
    s16 m_mirror;        // 0x8C
    s16 m_hook[4];       // 0x8E
    int m_timer;         // 0x98
    u8 m_foot;           // 0x9C
    int m_zeroA0;        // 0xA0
    CVecS16 m_motIds;    // 0xA4
};

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    // PTMF targets: the original member functions have no recovered names (fn_1_6C98 etc.),
    // so these forward to the extern "C" functions that carry the code.
    void proc_follow();   // fn_1_6C98
    void proc_fixed();    // fn_1_6F0C
    void proc_motion();   // fn_1_7130
    void proc_winner();   // fn_1_7214

    void setProc(CameraProc proc)
    {
        m_proc = proc;
    }

    using CGameObject::m_phaseBit;

    struct CamVecs {
        HuVecF pos;    // 0x10
        HuVecF up;     // 0x1C
        HuVecF target; // 0x28
    } m_v;             // CCamera-compatible layout (CCamera members are private)
    int m_timer;            // 0x34
    CameraProc m_proc;      // 0x38
    HU3DMODELID m_motionMdl; // 0x44
};

#ifdef TARGET_PC
class CDust;
#endif
class CDustMan : private CGameObject, public CSingleton<CDustMan> {
public:
    CDustMan();
    ~CDustMan();
    virtual void set_phase(int phase);
    virtual void on_update();

#ifdef TARGET_PC
    // list of CDust; typed CDustMan in the original, whose cast to CEffect-like (vptr) types moves the node by 4 on GCC
    static CLinkList<CDust> s_dustList;
#else
    static CLinkList<CDustMan> s_dustList;
#endif
};

// One dust puff (particle model). The list node is the object itself.
class CDust : public CLinkNode<CDust> {
public:
    CDust(HuVecF *pos);
    ~CDust();

    HU3DMODELID m_model; // 0x8
    int m_pad;           // 0xC
};

class CStopwatch : private CGameObject, public CSingleton<CStopwatch> {
public:
    CStopwatch(unsigned long record, bool timeAttack);
    ~CStopwatch();
    virtual void set_phase(int phase);

    MGTIMER *m_timer;       // 0x10
    u32 m_record;           // 0x14
    u8 m_created;           // 0x18
    u8 m_timeAttack;        // 0x19
};

// per-player score window (0x38 bytes)
struct CMgStatusEntry {
    s16 m_scoreWin;  // 0x00
    s16 m_sprGrp;    // 0x02
    int m_charNo;    // 0x04
    int m_player;    // 0x08
    int m_count;     // 0x0C
    int m_anim[5];   // 0x10
    u32 m_param;     // 0x24
    float m_x;       // 0x28
    float m_y;       // 0x2C
    u8 m_timerOn;    // 0x30
    MGTIMER *m_timer; // 0x34
};

class CMgStatus : private CGameObject, public CSingleton<CMgStatus> {
public:
    CMgStatus(bool timeAttack);
    ~CMgStatus();
    virtual void set_phase(int phase);
    virtual void on_update();

    u8 m_enabled;        // 0x10
    bool m_timeAttack;   // 0x11
    CMgStatusEntry m_entry[4]; // 0x14
};

class CZako2 : private CGameObject, public CSingleton<CZako2> {
public:
    typedef void (CZako2::*Zako2Proc)();

    CZako2();
    ~CZako2();
    virtual void set_phase(int phase);
    virtual void on_update();

    // PTMF targets (original member names unknown: fn_1_10B6C / fn_1_10AD0)
    void proc_idle(); // fn_1_10B6C
    void proc_run();  // fn_1_10AD0

    void setProc(Zako2Proc proc)
    {
        m_proc = proc;
    }

    Zako2Proc m_proc;  // 0x10
    CModel m_model;    // 0x1C
    CModel m_itemModel; // 0x1E
    int m_motion;      // 0x20
    CVecS16 m_motIds;  // 0x24
    u8 m_sePlayed;     // 0x30
    int m_timer;       // 0x34
};

class CZakoMan : private CGameObject, public CSingleton<CZakoMan> {
public:
    CZakoMan();
    ~CZakoMan();
    virtual void set_phase(int phase);
    virtual void on_update();

    CVecS16 m_motIds; // 0x10 (3 motions)
    CModel m_model;   // 0x1C

    s16 *motAt(int idx) { return fn_1_CA88(&m_motIds, idx); }

    static CLinkList<CZako> s_zakoList;
};

class CZako : public CLinkNode<CZako> {
public:
    typedef void (CZako::*ZakoProc)();

    CZako(HuVecF *pos);
    ~CZako() {}

    // PTMF targets (original names unknown)
    void proc_init(); // fn_1_F4F0
    void proc_walk(); // fn_1_F534
    void proc_run();  // fn_1_F7CC
    void proc_turn(); // fn_1_F968
    void setMotion(int motion, u8 loop); // fn_1_F3F0
    void setMotionI(int motion, u8 loop);
    u8 &hit() { return m_hit; }

    void setProc(ZakoProc proc)
    {
        m_proc = proc;
    }

    u8 m_pad8;          // 0x8
    u8 m_hit;           // 0x9
    ZakoProc m_proc;    // 0xC
    int m_motion;       // 0x18
    float m_angle;      // 0x1C
    float m_turn;       // 0x20
    float m_turnTarget; // 0x24
    float m_speed;      // 0x28
    int m_bump;         // 0x2C
    int m_zero30;       // 0x30
    HuVecF m_pos;       // 0x34
    float m_f40;
    float m_f44;
    float m_f48;
    float m_f4C;
    int m_timer;        // 0x50
    int m_f54;
    float m_radius;     // 0x58
    CModel m_model;     // 0x5C
};

} // namespace m512

#endif

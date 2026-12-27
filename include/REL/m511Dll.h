#ifndef M511DLL_H
#define M511DLL_H

// Mario Party 5 minigame m511 (boat / star collecting minigame), C++ module.
// Shared engine helper classes come from include/REL/mg_cpp; m501's corrected singleton header is reused.

// The original m511 code sees Hu3DHookFuncCreate/Hu3DParticleCreate returning int (an s16 return gives an
// extsh on assignment that the original does not have). Rename the shared prototypes and redeclare below.
#define Hu3DHookFuncCreate Hu3DHookFuncCreate_s16
#define Hu3DParticleCreate Hu3DParticleCreate_s16
#ifndef M511_REAL_MATH
#include "REL/m501/m501_math.h"
#endif
#include <string.h>
#include <stdio.h>
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
extern "C" {
#include "game/gamework.h"
}
#include "REL/m501/m501_singleton.h"
#undef Hu3DHookFuncCreate
#undef Hu3DParticleCreate
extern "C" {
int Hu3DHookFuncCreate(HU3DMODELHOOK hookFunc);
int Hu3DParticleCreate(ANIMDATA *anim, s16 maxCnt);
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
#include "REL/mg_cpp/camera.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/m511Dll/random.h"
#include "game/audio.h"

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
private:
    T *m_ptr;
};

// TODO(shared header): minimal POD std::vector for 2-byte elements (the original is an MSL template).
// Layout: +0 capacity, +4 size, +8 data pointer.
template <class T> class __vec_pod {
public:
    unsigned long m_cap;
    unsigned long m_size;
    T *m_data;
    __vec_pod()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~__vec_pod()
    {
        T **pd2;
        T **pd = &m_data;
        if (*pd) {
            pd2 = &m_data;
            T *p = *pd2;
            ::operator delete(p);
        }
    }
    void reserve(unsigned long n);
    T &at(unsigned long idx);
    void insert(T *pos, unsigned long n, const T &val);
    static unsigned long max_size1() { return 0x7FFFFFFFUL; }
    unsigned long max_size() const { return max_size1(); }
};

template <class T> class __vec_imp : public __vec_pod<T> {
public:
    ~__vec_imp() {}
};

template <class T> class vector : public __vec_imp<T> {
public:
    unsigned long size() const { return this->m_size; }
    ~vector() {}
};
}; // namespace std

namespace m511 {

class CBoat;
class CStage;
class CWater;
class CPlayer;

class CBoatMan : private CGameObject, public CSingleton<CBoatMan> {
public:
    CBoatMan();
    ~CBoatMan();
    virtual void set_phase(int phase);
    virtual void on_update();

    static CLinkList<CBoat> s_boatList;
};

class CBoat : public CLinkNode<CBoat> {
public:
    CBoat(unsigned int fileId, int id);

    CModel m_model;  // 0x8
    int m_id;        // 0xC
    HuVecF m_pos;    // 0x10
    HuVecF m_rot;    // 0x1C
    int m_frame;     // 0x28
};


class CSun : private CGameObject, public CSingleton<CSun> {
public:
    CSun();
    ~CSun();
    virtual void set_phase(int phase);
    virtual void on_update();

    ANIMDATA *m_anim[4]; // 0x10
    HuVecF m_pos;        // 0x20
};

// ---- Placeholder layouts (sizes from the allocation sizes in CGameMaster::on_setup); refined per unit ----
class CEffect : private CGameObject, public CSingleton<CEffect> {
public:
    CEffect();
    ~CEffect();
    virtual void set_phase(int phase);
    virtual void on_update();
    ANIMDATA *GetAnim() { return m_anim[0]; }
    ANIMDATA *GetAnim(int i) { return m_anim[i]; }
    ANIMDATA *m_anim[5]; // 0x10
};

class CBoatShadow {
public:
    CBoatShadow();
    ~CBoatShadow();
    ANIMDATA *m_anim; // 0
    s16 m_model;      // 4
    HuVecF m_pos;     // 8
    HuVecF m_rot;     // 0x14
};

class CWaterDeep : private CGameObject {
public:
    CWaterDeep();
    ~CWaterDeep();
    virtual void set_phase(int phase);
    virtual void on_update();
    ANIMDATA *m_anim0;  // 0x10
    ANIMDATA *m_anim1;  // 0x14
    s16 m_model;        // 0x18
    float m_time;       // 0x1C
    float m_scrollX;    // 0x20
    float m_scrollY;    // 0x24
    float m_scrollZ;    // 0x28
    HuVecF m_ring[80];  // 0x2C
};

// Water ripple sprite ring (vtable in .data has no symbol name)
class CWaterRing : private CGameObject {
public:
    CWaterRing(HuVecF *pos);
    ~CWaterRing();
    virtual void set_phase(int phase);
    virtual void on_update();
    ANIMDATA *m_anim0;  // 0x10
    ANIMDATA *m_anim1;  // 0x14
    s16 m_model;        // 0x18
    float m_time;       // 0x1C
    float m_scrollX;    // 0x20
    float m_scrollY;    // 0x24
    float m_scrollZ;    // 0x28
    HuVecF m_ring[32];  // 0x2C
    HuVecF m_pos;       // 0x1AC
};

class CWater : private CGameObject, public CSingleton<CWater> {
public:
    CWater();
    ~CWater();
    virtual void set_phase(int phase);
    virtual void on_update();
    ANIMDATA *m_anim0;  // 0x10
    ANIMDATA *m_anim1;  // 0x14
    s16 m_model;        // 0x18
    float m_time;       // 0x1C
    int m_frame;        // 0x20
    int m_unk24;        // 0x24 (unused)
    HuVecF m_pos[256];  // 0x28
    HuVecF m_uv[256];   // 0xC28
    float m_vel[256];   // 0x1828
    float m_tmp[256];   // 0x1C28
    u8 m_col[256][4];   // 0x2028
    float m_scrollX;    // 0x2428
    float m_scrollY;    // 0x242C
    float m_scrollZ;    // 0x2430
};

class CStage : private CGameObject, public CSingleton<CStage> {
public:
    CStage();
    ~CStage();
    virtual void set_phase(int phase);
    virtual void on_update();
    CModel m_sea;    // 0x10
    CModel m_wall0;  // 0x12
    CModel m_wall1;  // 0x14
    CModel m_buoy;   // 0x16 (template for CStageBuoy)
    CModel m_front;  // 0x18
    CModel m_back;   // 0x1A
    CModel m_top;    // 0x1C
};

class CStageBuoy : public CLinkNode<CStageBuoy> {
public:
    HuVecF m_pos;    // 0x8
    HuVecF m_rot;    // 0x14
    CModel m_model;  // 0x20
    int m_unk24;     // 0x24
    CWater *m_water; // 0x28
    CStageBuoy(const CModel &model, const HuVecF &pos);
};


// Raw view of CCamera's private members (pos, up, target at 0x0, 0xC, 0x18)
struct CCameraRaw {
    HuVecF pos;
    HuVecF up;
    HuVecF target;
};

struct CCamViewport {
    CCamera m_camera;  // 0x00
    float m_x;         // 0x24
    float m_y;         // 0x28
    float m_unk2C;     // 0x2C
    float m_w;         // 0x30
    float m_h;         // 0x34
    float m_unk38;     // 0x38
    float m_unk3C;     // 0x3C
    u8 m_enabled;      // 0x40
};

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void proc_fn_A278();
    void proc_fn_A3B4();
    void proc_fn_A580();
    void proc_fn_AD04();
    void proc_fn_ABA8();
    void proc_fn_A4F0();

    void clearPhaseBit(int mask) { m_phaseBit &= ~mask; }
    void setSplit(float splitX, float splitY);

    float m_splitX;               // 0x10
    float m_splitY;                // 0x14
    int m_unk18;                   // 0x18
    CCamViewport m_view[4];        // 0x1C
    CCamera m_debugCamera;         // 0x12C
    int m_timer;                   // 0x150
    CameraProc m_proc;             // 0x154
    s16 m_motionModel;             // 0x160
    int m_focusPlayer;             // 0x164
};

// Per-player score status (0x3C bytes each)
struct CMgStatusEntry {
    s16 m_scoreWin;      // 0x00
    s16 m_sprGrp;        // 0x02
    int m_unk4;          // 0x04
    int m_playerNo;      // 0x08
    int m_count;         // 0x0C
    int m_anim[5];       // 0x10
    int m_value;         // 0x24
    float m_x;           // 0x28
    float m_y;           // 0x2C
    float m_alpha;       // 0x30
    u8 m_timerMade;      // 0x34
    MGTIMER *m_timer;    // 0x38
};

class CMgStatus : private CGameObject, public CSingleton<CMgStatus> {
public:
    CMgStatus(bool isRecord);
    ~CMgStatus()
    {
        for (int i = 0; i < 4; i++) {
            CMgStatusEntry *e = &m_entry[i];
            if (e->m_timerMade) {
                MgTimerKill(e->m_timer);
            }
            HuSprGrpKill(e->m_sprGrp);
        }
    }
    virtual void set_phase(int phase);
    virtual void on_update();

    u8 m_active;                // 0x10
    bool m_isRecord;            // 0x11
    u8 m_show;                  // 0x12
    CMgStatusEntry m_entry[4];  // 0x14
};

class CStopwatch : private CGameObject, public CSingleton<CStopwatch> {
public:
    CStopwatch(unsigned long record, bool isRecord);
    ~CStopwatch()
    {
        if (m_created) {
            MgTimerKill(m_mgTimer);
        }
    }
    virtual void set_phase(int phase);
    MGTIMER *m_mgTimer;  // 0x10
    unsigned long m_record;  // 0x14
    u8 m_created;        // 0x18
    bool m_isRecord;     // 0x19
};

class CStarYaji : public CLinkNode<CStarYaji> {
public:
    CStarYaji(int player, int arg2);
    ~CStarYaji();

    u8 m_active;       // 0x8
    u8 m_visible;      // 0x9
    float m_rotY;      // 0xC
    float m_pitch;     // 0x10
    HuVecF m_pos;      // 0x14
    float m_alpha;     // 0x20
    int m_target;      // 0x24
    s16 m_model;       // 0x28
    int m_frame;       // 0x2C
    int m_player;      // 0x30
    int m_arg2;        // 0x34
    ANIMDATA *m_anim;  // 0x38
};

class CStarYajiMan : private CGameObject, public CSingleton<CStarYajiMan> {
public:
    CStarYajiMan();
    ~CStarYajiMan();
    virtual void set_phase(int phase);
    virtual void on_update();

    static CLinkList<CStarYaji> yajiList;
};


class CStarGlow {
public:
    CStarGlow(HuVecF *pos);
    ~CStarGlow();

    s16 m_model;             // 0x0
    HU3DPARTICLE *m_particle; // 0x4
    HuVecF m_pos;            // 0x8
    HuVecF m_dir;            // 0x14
    int m_unk20;             // 0x20
    int m_unk24;             // 0x24
};

class CStarLight {
public:
    CStarLight();
    ~CStarLight();

    s16 m_model;       // 0x0
    ANIMDATA *m_anim;  // 0x4
    HuVecF m_pos;      // 0x8
    float m_scaleY;    // 0x14
    u8 m_alpha[0x30];  // 0x18
    HuVecF m_vtx[0x30]; // 0x48
    float m_time;      // 0x288
};

class CStarMan : private CGameObject, public CSingleton<CStarMan> {
public:
    CStarMan();
    ~CStarMan();
    virtual void set_phase(int phase);
    // NOTE: the original symbol is on_update__Q24m5118CStarManFi (an int parameter that is never used)
    virtual void on_update();

    int m_bounce[5];                       // 0x10
    int m_spin[5];                         // 0x24
    int m_scale[5];                        // 0x38
    CModel m_star;                         // 0x4C
    s16 m_starId[5];                       // 0x4E
    CModel m_glowMdl0;                     // 0x58
    CModel m_glowMdl1;                     // 0x5A
    CModel m_glowMdl2;                     // 0x5C
    CModel m_glowMdl3;                     // 0x5E
    CModel m_glowMdl4;                     // 0x60
    std::auto_ptr<CStarLight> m_light[5];  // 0x64
    s16 m_glowId[5];                       // 0x78
    int m_frame;                           // 0x84
    float m_rot;                           // 0x88
    std::auto_ptr<CStarGlow> m_glow[5];    // 0x8C
};

class CKibakoSplash {
public:
    CKibakoSplash();
    ~CKibakoSplash();

    s16 m_model;              // 0x0
    HU3DPARTICLE *m_particle; // 0x4
    u8 m_done;                // 0x8
    u8 m_active;              // 0x9
};

class CBoatSplash {
public:
    CBoatSplash();
    ~CBoatSplash();

    s16 m_model;              // 0x0
    HU3DPARTICLE *m_particle; // 0x4
    HuVecF m_pos;             // 0x8
    HuVecF m_rot;             // 0x14
    HuVecF m_spawn;           // 0x20
    u8 m_emit;                // 0x2C
    float m_speed;            // 0x30
};

class CBoatTrail {
public:
    CBoatTrail();
    ~CBoatTrail();

    s16 m_model;       // 0x0
    ANIMDATA *m_anim;  // 0x4
    HuVecF m_pos;      // 0x8
    u8 m_active;       // 0x14
    float m_time;      // 0x18
    float m_speed;     // 0x1C
};

class CKibako : public CLinkNode<CKibako> {
public:
    CKibako(CModel *unused, Vec *pos);

    u8 m_active;                           // 0x8
    CModel m_model;                        // 0xA
    HuVecF m_pos;                          // 0xC
    HuVecF m_rot;                          // 0x18
    int m_frame;                           // 0x24
    u8 m_splashed;                         // 0x28
    int m_player;                          // 0x2C
    CWater *m_water;                       // 0x30
    std::auto_ptr<CKibakoSplash> m_splash; // 0x34
};

class CKibakoMan : private CGameObject, public CSingleton<CKibakoMan> {
public:
    CKibakoMan();
    ~CKibakoMan();
    virtual void set_phase(int phase);
    virtual void on_update();
    void createKibako();
    CModel m_model; // 0x10

    static CLinkList<CKibako> s_kibakoList;
};

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int no);
    ~CPlayer();
    HU3DMODELID boatMdl() { return m_boatModel; }
    HU3DMODELID charMdl() { return m_charModel; }
    HuVecF GetPos() const { return m_pos; }
    double GetRotYd0() const { return m_rotY; }
    double GetRotYd1() const { return GetRotYd0(); }
    double GetRotYd2() const { return GetRotYd1(); }
    double GetRotY() const { return GetRotYd2(); }
    static void shuffleOrder();
    static void GetStartPos(HuVecF *pos, int no);

    short createMotion(unsigned int fileId);
    void setMotion(int motNo, unsigned char loop);
    void proc_start();
    void proc_win();
    void proc_sail();
    void updateSteer();
    void updateSpeed();
    void updateMove();
    void updateModel();
    void updateGoal();
    float calcAiSteer();
    float calcAiReturn();
    int checkWall();
    void collidePlayers();
    bool calcPush(HuVecF *a, HuVecF *b, HuVecF *outA, HuVecF *outB);
    static void deleteAll();
    static void updateAll();
    static unsigned char checkFinish(bool isRecord);
    static void winnerVoice();
    static unsigned char setScores(bool isRecord);
    static void loseVoice();
    static void winnerVoice2();
    static unsigned long getBestScore();
    static void focusWinner();
    static void getCameraA(int playerNo, HuVecF *target, HuVecF *pos);
    static void getCameraB(int playerNo, HuVecF *target, HuVecF *pos);
    static void s_savePos(CPlayer *p);
    static void s_rank();
    static void s_move(CPlayer *p);
    static void s_collide(CPlayer *p);
    static void s_goal(CPlayer *p);

    u8 m_pad8[0x50 - 0x8];
    PlayerProc m_proc;      // 0x50
    int m_no;               // 0x5C
    int m_charNo;           // 0x60
    int m_padNo;            // 0x64
    int m_motNo;            // 0x68
    int m_dif;              // 0x6C
    float m_rotY;           // 0x70
    float m_rotVel;         // 0x74
    int m_hitTimer;         // 0x78
    float m_boost;          // 0x7C
    int m_unk80;            // 0x80
    u8 m_wall;              // 0x84
    u8 m_accel;             // 0x85
    u8 m_brake;             // 0x86
    HuVecF m_pos;           // 0x88
    HuVecF m_oldPos;        // 0x94
    HuVecF m_vel;           // 0xA0
    float m_speed;          // 0xAC
    float m_speedKmh;       // 0xB0
    int m_score;            // 0xB4
    int m_rank;             // 0xB8
    float m_steer;          // 0xBC
    float m_unkC0;          // 0xC0
    CModel m_boatModel;     // 0xC4
    CModel m_charModel;     // 0xC6
    u8 m_inWater;           // 0xC8
    u8 m_dead;              // 0xC9
    float m_deadPos;        // 0xCC
    u8 m_escape;            // 0xD0
    int m_starNum;          // 0xD4
    int m_hitCooldown;      // 0xD8
    int m_vibTimer;         // 0xDC
    int m_seHandle0;        // 0xE0
    int m_seHandle1;        // 0xE4
    std::auto_ptr<CBoatSplash> m_splash;  // 0xE8
    std::auto_ptr<CBoatShadow> m_shadow;  // 0xEC
    std::vector<short> m_mot_id;          // 0xF0
    std::auto_ptr<CBoatTrail> m_trail[4]; // 0xFC
    unsigned int m_trailTimer; // 0x10C
    int m_trailIdx;         // 0x110

    static CLinkList<CPlayer> playerList;
};

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_init();
    virtual void thread_exec(u32 code);

    CTimer m_timer;           // 0x358
    CStopwatch *m_stopwatch;  // 0x35C
    int m_frame;              // 0x360
    unsigned int m_record;    // 0x364
    bool m_isRecord; // 0x368
};

class CPlayer;
class CGlow : private CGameObject {
public:
    CGlow(CPlayer *player);
    ~CGlow();
    virtual void set_phase(int phase);
    virtual void on_update();

    s16 m_model;           // 0x10
    HU3DPARTICLE *m_particle; // 0x14
    HuVecF m_pos;          // 0x18
    HuVecF m_rot;          // 0x24
    CPlayer *m_player;     // 0x30
    float m_time;          // 0x34
    u8 m_done;             // 0x38
    int m_count;           // 0x3C
    int m_num;             // 0x40
};

} // namespace m511

#endif

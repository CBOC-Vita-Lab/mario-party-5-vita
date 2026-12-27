#ifndef M532DLL_H
#define M532DLL_H

// m532Dll class declarations (C++ minigame built on the shared mg_cpp library).
// CGameObject/CSingleton come from the m501 corrected copies (the shared mg_cpp ones do not
// match how the original inlines their constructors).
#include "REL/m532Dll/gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/camera.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/handle.h"
#include "REL/mg_cpp/model.h"
#include "humath.h"
#include "REL/m501/stdvec.h"
#include "game/hu3d.h"
extern "C" {
#include "game/sprite.h"
}

// The original copies whole Vec structs with word loads/stores (lwz/stw), which MWCC only does for a
// struct holding an array. VEC_COPY reproduces that; the PC port uses a plain struct assignment.
struct CVecWords {
    float v[3];
};
#ifdef TARGET_PC
#define VEC_COPY(dst, src) ((dst) = (src))
#else
#define VEC_COPY(dst, src) (*(CVecWords *)&(dst) = *(CVecWords *)&(src))
#endif

// TODO(shared header): m501/stdvec.h has no 2-byte POD vector (m517Dll/stdvec.h does); declared locally.
namespace std {
// 2-byte POD storage; same layout as the generic __vector_pod, plus the const at() the original instantiates.
template <> class __vector_pod<short, allocator<short> > {
public:
    unsigned long m_cap;
    unsigned long m_size;
    short *m_data;
    __vector_pod()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~__vector_pod()
    {
        short **pd2;
        short **pd = &m_data;
        if (*pd) {
            pd2 = &m_data;
            short *p = *pd2;
            ::operator delete(p);
        }
    }
    void clear() { m_size = 0; }
    void insert(short *pos, unsigned long n, const short &val);
    short &at(unsigned long idx);
    const short &at(unsigned long idx) const;
};

template <class A> class __vector_imp<short, A, 1> : public __vector_pod<short, allocator<short> > {
public:
    ~__vector_imp() {}
};

template <class A> class vector<short, A> : public __vector_imp<short, A, 1> {
public:
    unsigned long size() const { return this->m_size; }
    short &at(unsigned long idx) { return __vector_pod<short, allocator<short> >::at(idx); }
    const short &at(unsigned long idx) const { return __vector_pod<short, allocator<short> >::at(idx); }
    void push_back(const short &x)
    {
        short **pd = &this->m_data;
        short *e = *pd + this->m_size;
        this->insert(e, 1, x);
    }
    short *end()
    {
        short **pd = &this->m_data;
        return *pd + this->m_size;
    }
    ~vector() {}
};
}

namespace m532 {

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
private:
    typedef void (CCameraObj::*CameraProc)();

public:
    CCameraObj();
    ~CCameraObj();

    virtual void set_phase(int phase);
    virtual void on_update();

private:
    void proc_motion();
    void proc_idle();
    void motion_start(); // defined in man_map.cpp (address 0x9B9C)
    void motion_kill();  // defined in man_map.cpp (address 0x9C00)
    void debug_update(); // defined in man_map.cpp (address 0x9C38); never called

    void setProc(CameraProc proc)
    {
        m_proc = proc;
    }

private:
    CCamera m_camera;        // 0x10
    CameraProc m_proc;       // 0x34
    s16 m_motionMdl;         // 0x40
    int m_timer;             // 0x44
    CCameraView m_viewCur;   // 0x48
    CCameraView m_viewTo;    // 0x64
    bool m_debugOn;          // 0x80
    bool m_debugFlag;        // 0x81
    CCamera m_debugCam;      // 0x84
};

// Actor base (unk.cpp, 0xE54C..): a hook-drawn object with a handle, and its manager game object.
class CActor : public CLinkNode<CActor>, public CModel {
public:
    CActor();
    virtual ~CActor();
    virtual void update() {}
    virtual void draw(Mtx *mtx) {}
    virtual void finish() {}

    CHandle getHandle();
    static CActor *GetPtr(CHandle handle);
    static void UpdateAll();
    static void FinishAll();
    static void Close();
    static void UpdateOne(CActor *actor);
    static void FinishOne(CActor *actor);
    static void DrawHook(HU3DMODEL *modelP, Mtx *mtx);

private:
    CHandle m_handle; // 0x10
};

class CActorMan : private CGameObject, public CSingleton<CActorMan> {
public:
    CActorMan(CHandleMan *handleMan);
    ~CActorMan();

    virtual void set_phase(int phase);
    virtual void on_update();

private:
    CHandleMan *m_handleMan; // 0x10
};

// Owning pointer element (the array constructor thunk calls the out-of-line ctor with p = 0).
template <class T>
class CAutoPtr {
public:
    CAutoPtr(T *p = 0) { m_ptr = p; }
    ~CAutoPtr() { delete m_ptr; }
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

// ball.cpp: holds the four template ball models and the line texture. size 0x28
class CBallModelMan : private CGameObject, public CSingleton<CBallModelMan> {
public:
    CBallModelMan();
    ~CBallModelMan();

    virtual void set_phase(int phase) { m_phaseBit &= ~(1 << phase); }

    static CModel *GetModel(int idx);
    static s16 GetMotion();
    static void LoadTex();

private:
    CAutoPtr<CModel> m_model[4]; // 0x10
    s16 m_motion;                // 0x20
    ANIMDATA *m_spr;             // 0x24
};

// Ball that orbits around the player ring (ball.cpp). size 0x5C
class CBallOrbit : public CActor {
public:
    CBallOrbit(int idx, float angle);
    virtual ~CBallOrbit();
    virtual void update();
    virtual void draw(Mtx *mtx);

    CHandle shoot(HuVecF *target);
    HuVecF *getPos();
    u8 isThrown();

private:
    void calcAnchor();
    void move();
    void orient();

    CModel m_model;    // 0x14
    float m_angle;     // 0x18
    int m_idx;         // 0x1C
    u8 m_thrown;       // 0x20
    HuVecF m_anchor;   // 0x24
    HuVecF m_lineEnd;  // 0x30
    HuVecF m_pos;      // 0x3C
    HuVecF m_vel;      // 0x48
    float *m_starRotY; // 0x54
    float m_starRot;   // 0x58
};

// Ball thrown at a target (ball.cpp). size 0x60
class CBallShot : public CActor {
public:
    typedef bool (CBallShot::*Proc)();

    CBallShot(HuVecF *start, HuVecF *target, float starRot, int idx);
    virtual ~CBallShot();
    virtual void update();

    u8 isDone();
    HuVecF *getPos();
    HuVecF *predictPos(HuVecF *out, float t);
    void reset(HuVecF *pos);
    void aimAt(HuVecF *target);

private:
    bool proc_idle();
    bool proc_fly();
    void onHit();
    bool proc_wait();
    bool proc_fall();
    u8 checkLand();
    void setProc(Proc proc) { m_proc = proc; }

    Proc m_proc;       // 0x14
    CModel m_model;    // 0x20
    u8 m_done;         // 0x22
    HuVecF m_pos;      // 0x24
    HuVecF m_target;   // 0x30
    HuVecF m_vel;      // 0x3C
    HuVecF m_accel;    // 0x48
    HuVecF &accel() { return m_accel; }
    float *m_starRotY; // 0x54
    float m_starRot;   // 0x58
    float m_dist;      // 0x5C
};

// man_map.cpp: the stage (models, sun, fog, shadow camera) and the ring of 16 orbiting balls.
struct CFogParam {
    GXFogType type;
    float start;
    float end;
    GXColor color;
};

class CMapMan : private CGameObject, public CSingleton<CMapMan>, public CModel {
public:
    CMapMan();
    ~CMapMan();
    virtual void set_phase(int phase);
    virtual void on_update();

    void startSun();      // fn_1_A518
    void stopSun();       // fn_1_A55C
    float getRot();       // fn_1_A59C
    bool isBallNear(float x); // fn_1_A5A4
    CHandle shootNearest(HuVecF *target); // fn_1_A6C0
    void applyFog();      // fn_1_A9E0

private:
    void initFog(); // fn_1_A874

    CModel m_bgModel;             // 0x12
    CModel m_floorModel;          // 0x14
    CModel m_stageModel;          // 0x16
    std::vector<unsigned int> m_balls; // 0x18 (cap, size, data): handles of the 16 CBallOrbit
    float *m_sunRotY;             // 0x24
    float *m_sunRotYb;            // 0x28
    float m_rot;                  // 0x2C
    float m_rotSpeed;             // 0x30
    int m_seHandle;               // 0x34
    CFogParam m_fog;              // 0x38
};

// player.cpp
s16 GetVoicePan(HuVecF *pos); // fn_1_EE18
void PlaySe3D(int seId, HuVecF *pos); // fn_1_EEB8

// rumble_warn.cpp: the "rumble" warning icon shown over a player. size 0x48
class CRumbleWarn : public CActor {
public:
    typedef bool (CRumbleWarn::*Proc)();

    CRumbleWarn(HuVecF *pos);
    virtual ~CRumbleWarn();
    virtual void update();
    virtual void draw(Mtx *mtx);

private:
    bool proc_grow(); // fn_1_8380 (never selected by the original code)
    bool proc_wait(); // fn_1_8418
    bool proc_fade(); // fn_1_8480
    bool proc_hold(); // fn_1_84D8
    void setProc(Proc proc) { m_proc = proc; }

    Proc m_proc;       // 0x14
    ANIMDATA *m_animA; // 0x20
    ANIMDATA *m_animB; // 0x24
    float m_width;     // 0x28
    float m_height;    // 0x2C
    HuVecF m_pos;      // 0x30
    float m_scale;     // 0x3C
    float m_alpha;     // 0x40
    int m_timer;       // 0x44
};

// Growable array of 16-bit motion ids (layout of the MSL vector: cap, size, data).
// The original is an inlined std::vector<short>; this one behaves the same (memmove based insert).
typedef std::vector<short> CMotionVec;

// man_referee.cpp: the referee on the stairs who judges the thrown balls. size 0x64
class CRefereeMan : private CGameObject, public CSingleton<CRefereeMan>, public CModel {
public:
    typedef void (CRefereeMan::*Proc)();

    CRefereeMan();
    ~CRefereeMan();

    bool isIdleWait();               // fn_1_B59C
    void startThrow();               // fn_1_B600
    bool canAct();                   // fn_1_B670
    void cheer(int kind);            // fn_1_B6CC
    float getThrowTime() const;      // fn_1_B7A8
    virtual void set_phase(int phase);
    virtual void on_update();
    void resetIdle();                // fn_1_B914
    void jumpTo(HuVecF *goal);       // fn_1_BC50

private:
    void proc_idle();                // fn_1_B984
    void startPhase0();              // fn_1_B988
    void proc_waitBall();            // fn_1_BAAC
    void proc_afterCatch();          // fn_1_BB58
    void proc_timer();               // fn_1_BBDC
    void proc_jump();                // fn_1_C070
    void proc_throwWait();           // fn_1_C154
    void loadMotions();              // fn_1_C1D8
    void addMotion(int fileId);      // fn_1_C2B8
    void setMotion(int idx, u8 loop); // fn_1_C358
    u8 isMotionEnd();                // fn_1_C46C
    float getMotionTime();           // fn_1_C4E4
    void updateSe();                 // fn_1_C570
    void setProc(Proc proc) { m_proc = proc; }

    Proc m_proc;            // 0x14
    CModel m_itemR;         // 0x20
    CModel m_itemL;         // 0x22
    CHandle m_targetBall;   // 0x24
    HuVecF m_pos;           // 0x28
    HuVecF m_goal;          // 0x34
    HuVecF m_vel;           // 0x40
    int m_timer;            // 0x4C
    CMotionVec m_motion_id; // 0x50
    int m_motion;           // 0x5C
    float m_prevTime;       // 0x60
};

// Wrapping angle in degrees (player.cpp). size 0x10
class CAngle {
public:
    CAngle(float a, float b, float val);          // fn_1_12AD4
    void set(float val);                          // fn_1_12884
    float diffTo(float to);                       // fn_1_128C0
    void approach(float to, double rate);         // fn_1_128FC
    float wrap(float val);                        // fn_1_12970
    float get();                                  // fn_1_12A0C
    float diff(float from, float to);             // fn_1_13390

    float m_min;   // 0x0
    float m_max;   // 0x4
    float m_range; // 0x8
    float m_val;   // 0xC
};

// A thrower on one of the two sides (player.cpp). size 0x80. Players are kept in two lists (one
// per side, bss 0xAA0 / 0xAB4); the first one of a list is the active thrower.
class CPlayer : public CLinkNode<CPlayer>, public CModel {
public:
    typedef void (CPlayer::*Proc)();

    CPlayer(int no);            // fn_1_FE8C
    ~CPlayer();                 // fn_1_10284

    static void CreateAll();           // fn_1_EF70
    static void UpdateAll();           // fn_1_F1F8
    static void IdleAll();             // fn_1_F27C
    static void StartAll(int limit);   // fn_1_F2F8
    static int JudgeFirst(float *outX); // fn_1_F38C
    static bool IsRoundOver();         // fn_1_F514
    static void GoHome();              // fn_1_F5C4
    static void Decide(int winner);    // fn_1_F6E0
    static void ShowResult();          // fn_1_F9C8
    static bool IsAllIdle();           // fn_1_FA78
    static void SetResult(int winner); // fn_1_FB08
    static void Close();               // fn_1_FD80

private:
    static void SwapTeam(CLinkList<CPlayer> *list, int side); // fn_1_FA04
    static void InitTeam(CLinkList<CPlayer> *list, int side); // fn_1_F03C
    static void UpdatePlayer(CPlayer *player);    // fn_1_F23C
    static void SetResultTeam(CLinkList<CPlayer> *list, int motion); // fn_1_FC24
    static u8 IsRumbleOn(int pad);           // fn_1_1259C
    bool AllRumbleOK();                           // fn_1_1260C (a plain member in the original; this is unused)
    static void execList(CLinkList<CPlayer> *list, void (*func)(CPlayer *)); // fn_1_12A14
    static void execList(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *)); // fn_1_12A74

    void startTurn(int limit);          // fn_1_10374
    bool isInput();             // fn_1_107FC
    void startCatch(CHandle ball);      // fn_1_10860
    void startAim(CHandle ball);        // fn_1_10FE0
    void startWatch(CHandle ball);      // fn_1_11340
    void startIntro();                  // fn_1_11430
    void startWin();                    // fn_1_1162C
    CPlayer *getOpponent();             // fn_1_1198C
    bool movePath();                    // fn_1_119F4
    void updateModel();                 // fn_1_11BFC
    int getRemain();                    // fn_1_11D00
    HuVecF *getHandPos(HuVecF *out);    // fn_1_11D20
    HuVecF *getCatchPos(HuVecF *out);   // fn_1_11DA0
    HuVecF *getCenterPos(HuVecF *out);  // fn_1_11E98
    void updateBallPos();               // fn_1_11F10
    bool moveTo(const HuVecF *target);  // fn_1_11FAC
    void showWarn();                    // fn_1_120C4
    void loadMotions();                 // fn_1_1215C
    void createMotion(u32 dataNum);     // fn_1_12254
    void setMotion(int no, bool loop);  // fn_1_122CC
    float getMotionTime();              // fn_1_123F8
    void rumble(int kind);              // fn_1_12464

    void proc_init();       // fn_1_10370
    void proc_ready();      // fn_1_106A0
    void proc_reach();      // fn_1_108A8
    void proc_catch();      // fn_1_10A88
    void proc_return();     // fn_1_10BD0
    void proc_throw();      // fn_1_10C5C
    void proc_aim();        // fn_1_11028
    void proc_pass();       // fn_1_111A4
    void proc_watch();      // fn_1_11388
    void proc_intro();      // fn_1_11518
    void proc_walk();       // fn_1_116CC
    void proc_arrive();     // fn_1_11788
    void proc_turn();       // fn_1_1180C
    void proc_turnEnd();    // fn_1_118FC
    void proc_idle();       // fn_1_11988

    void setProc(Proc proc)
    {
        m_proc = proc;
    }

private:
    int m_no;                      // 0x0C
    int m_charNo;                  // 0x10
    int m_grp;                     // 0x14
    int m_padNo;                   // 0x18 (-1 for CPU)
    int m_dif;                     // 0x1C
    int m_side;                    // 0x20 (which list)
    CHandle m_ball;                // 0x24
    int m_count;                   // 0x28
    int m_limit;                   // 0x2C
    int m_trigger;                 // 0x30
    HuVecF m_pos;                  // 0x34
    std::vector<HuVecF> m_path;    // 0x40
    CAngle m_angle;                // 0x4C
    float m_targetAngle;           // 0x5C
    int m_timer;                   // 0x60
    Proc m_proc;                   // 0x64
    CMotionVec m_motion_id;        // 0x70
    int m_curMotion;               // 0x7C
};

// Singleton at bss 0xA24 (used from game_master thread_exec; class lives in the score/referee units).
// Score display (score.cpp)
class CScoreTween {
public:
    CScoreTween(int dur, float to)
    {
        reset(to, dur);
    }
    void reset(float to, int dur);                    // fn_1_E490
    void start(float from, float to, int dur);        // fn_1_E4D4
    float update();                                   // fn_1_E3B0
    float getVal() { return m_val; }

    int m_dur;    // 0x00
    int m_cur;    // 0x04
    float m_val;  // 0x08
    float m_from; // 0x0C
    float m_to;   // 0x10
};

// One icon quad of the score window (0x1C bytes)
class CScoreIcon {
public:
    void init(ANIMDATA *anim);       // fn_1_D398
    void setPos(float x, float y);   // fn_1_D430
    void setScale(float scale);      // fn_1_D43C
    void setAlpha(float alpha);      // fn_1_D444
    void setAlphaScale(float alpha, float scale)
    {
        float a;
        if (alpha < 0.0f) {
            a = 0.0f;
        } else if (alpha > 1.0f) {
            a = 1.0f;
        } else {
            a = alpha;
        }
        m_alpha = a;
        m_scale = scale;
    }
    void draw();                     // fn_1_D4B0

    ANIMDATA *m_anim; // 0x00
    float m_x;        // 0x04
    float m_y;        // 0x08
    float m_halfW;    // 0x0C
    float m_halfH;    // 0x10
    float m_scale;    // 0x14
    float m_alpha;    // 0x18
};

class CScoreMan;

// Score window of one team: 3 "empty" slots, 3 "hit" slots (0xC8 bytes)
class CScoreTeam {
public:
    CScoreTeam() : m_tween(0, 0.0f) {}                            // fn_1_CD18 (array element ctor)
    void init(float x, float y, u8 r, u8 g, u8 b);                // fn_1_D71C
    void setAnims(ANIMDATA *empty, ANIMDATA *hit);                // fn_1_D924
    void setAlpha(float alpha);                                   // fn_1_DAA4
    void add();                                                   // fn_1_DB80
    int getCount();                                               // fn_1_DB9C
    void finish();                                                // fn_1_DBA4
    void updateFinish();                                          // fn_1_DC78
    void draw();                                                  // fn_1_DDDC

    s16 m_win;               // 0x00
    CScoreIcon m_empty[3];   // 0x04
    CScoreIcon m_hit[3];     // 0x58
    int m_count;             // 0xAC
    int m_shown;             // 0xB0
    CScoreTween m_tween;     // 0xB4
};

class CScoreMan : private CGameObject, public CSingleton<CScoreMan> {
public:
    CScoreMan();
    ~CScoreMan();

    virtual void set_phase(int phase);
    virtual void on_update();

    void addPoint(int team);       // fn_1_CEB4
    int getPoint(int team);        // fn_1_CEF0
    void finish();                 // fn_1_CF2C
    int judge(int round);          // fn_1_CF64
    void draw();                   // fn_1_D1EC

private:
    static void sprFunc(HUSPRITE *spr); // fn_1_D178
    void setupGX();                     // fn_1_D238

private:
    u8 m_active;           // 0x10
    CScoreTween m_tween;   // 0x14
    ANIMDATA *m_anim[3];   // 0x28
    CScoreTeam m_team[2];  // 0x34
};

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();

    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual bool is_timer_done();
    virtual void thread_exec(u32 code);

private:
    int run_game(); // fn_1_8F60 (0x624 bytes), returns the game result

private:
    CTimer m_timer;          // 0x358
    CHandleMan m_handleMan;  // 0x35C
};

} // namespace m532

#endif

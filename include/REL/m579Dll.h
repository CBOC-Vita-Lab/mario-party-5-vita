#ifndef M579DLL_H
#define M579DLL_H

// Mario Party 5 minigame m579 (fishing minigame), C++ module.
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
// TODO(shared header): CCamera::m_pos/m_up/m_target are private
#define private public
#include "REL/mg_cpp/camera.h"
#undef private
#include "REL/m579Dll/random.h"
// TODO(shared header): include/game/mg/score.h lacks extern "C" guards
extern "C" {
#include "game/mg/score.h"
#include "game/sprite.h"
}

namespace m579 {

class CPlayer;

// 16-bit element vector (MSL std::vector<s16> layout: capacity, size, data); helpers live in
// puku2.cpp (fn_1_7528 at) and player.cpp (fn_1_106CC insert, fn_1_10A7C reserve).
class CVecS16Pod {
public:
    u32 m_cap;   // +0
    u32 m_size;  // +4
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
} // namespace m579
extern "C" s16 *fn_1_7528(m579::CVecS16 *vec, int idx);
namespace m579 {

class CVecS16 : public CVecS16Imp {
public:
    ~CVecS16() {}
    s16 *at(int idx) { return fn_1_7528(this, idx); }
};

// u8 vector (MSL std::vector<u8> layout: capacity, size, data); fill constructor helper lives in watereff.cpp
class CVecU8Pod {
public:
    u32 m_cap;  // +0
    u32 m_size; // +4
    u8 *m_data; // +8
    CVecU8Pod()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~CVecU8Pod()
    {
        u8 **pd2;
        u8 **pd = &m_data;
        if (*pd) {
            pd2 = &m_data;
            u8 *p = *pd2;
            ::operator delete(p);
        }
    }
};

class CVecU8Imp : public CVecU8Pod {
public:
    ~CVecU8Imp() {}
};

class CVecU8;
void fn_1_159E0(CVecU8 *vec, u32 n, const u8 *fill); // watereff.cpp (static in the original)

class CVecU8 : public CVecU8Imp {
public:
    CVecU8(u32 n, const u8 &fill) { fn_1_159E0(this, n, &fill); }
    ~CVecU8() {}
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

    bool checkEnd();

    CTimer m_timer; // 0x358
};

// ---- classes of the other units (declared here so game_master can create them) ----
// TEMP STUBS (sizes from the asm; replaced by real definitions as the units are decompiled)
#define M579_STUB(NAME, SIZE) \
    class NAME : private CGameObject { \
    public: \
        NAME(); \
        ~NAME(); \
        virtual void set_phase(int phase); \
        virtual void on_update(); \
        u8 m_stub[SIZE - 0x10]; \
    }
// water.cpp (ctor fn_1_97CC): owns the three particle/ripple textures
class CWater : private CGameObject, public CSingleton<CWater> {
public:
    CWater();
    ~CWater();
    virtual void set_phase(int phase);
    virtual void on_update();

    static ANIMDATA *getAnim(int idx); // fn_1_9A70

    ANIMDATA *m_anim[3]; // 0x10
};
// stage.cpp (ctor fn_1_B2C8)
class CStage : private CGameObject, public CSingleton<CStage> {
public:
    CStage();
    ~CStage();
    virtual void on_update();
    virtual void set_phase(int phase);

    CModel m_mdl0; // 0x10 (field)
    CModel m_mdl1; // 0x12 (second model, drawn with fn_1_B5A0 hook elsewhere)
};
// effect.cpp (ctor fn_1_BA70): splash particle manager
#ifdef TARGET_PC
class CSplash;
#endif
class CEffect : private CGameObject, public CSingleton<CEffect> {
public:
    CEffect();
    ~CEffect();
    virtual void set_phase(int phase);
    virtual void on_update();

#ifdef TARGET_PC
    // The original types this list as CLinkList<CEffect> and inserts a CSplash cast to CEffect*. CEffect has a vptr
    // and CLinkNodeBase as a base, so on GCC that cast moves the node to splash+4 and the list gets corrupted.
    static CLinkList<CSplash> s_splashList;
#else
    static CLinkList<CEffect> s_splashList; // list of CSplash (node = the splash itself)
#endif
};

// One splash (particle model). The list node is the object itself.
class CSplash : public CLinkNode<CSplash> {
public:
    CSplash(HuVecF *pos, int big);
    ~CSplash();

    HU3DMODELID m_model; // 0x8
    int m_count;         // 0xC
};

// TEMP STUB: real definition belongs to water.cpp (0x24 bytes, ctor fn_1_A680)
// fishman.cpp: fishing line (rope of 30 nodes) of one player. Object size 0x79C, allocated in fishline.cpp.
// TODO: the part before 0x448 and after 0x754 belongs to fishline.cpp (not decompiled yet).
class CPuku;
class CFishMan : public CLinkNode<CFishMan> {
public:
    CFishMan(HuVecF *pos, int idx, float angle); // fn_1_11308
    ~CFishMan();                                 // fn_1_11610
    // Methods (original names unknown; they are extern "C" fn_1_xxxx taking this as first arg in fishman.cpp):
    //   fn_1_7B4C initLine, fn_1_7CD8 moveTip, fn_1_805C stepNode, fn_1_8180 constrainFwd,
    //   fn_1_826C constrainBack, fn_1_8358 constrainEnds, fn_1_84EC updateLine

    HuVecF m_pos;          // 0x08 (spot of the line, on the shore)
    int m_idx;             // 0x14
    float m_angle;         // 0x18
    u8 m_active;           // 0x1C (set by the player when it takes the line)
    u8 m_hold;             // 0x1D (line is being held by the player)
    u8 m_flag1E;           // 0x1E
    u8 m_flag1F;           // 0x1F
    u8 m_flag20;           // 0x20
    int m_tick;            // 0x24
    HuVecF m_axis;         // 0x28 (swing axis)
    float m_swayAng[20];   // 0x34
    Mtx m_mtx[20];         // 0x84 (rod joints)
    u8 m_flag444;          // 0x444
    u8 m_flag445;          // 0x445
    u8 m_pad446[2];
    HuVecF m_tip;          // 0x448
    HuVecF m_tipVel;       // 0x454
    float m_len;           // 0x460
    u8 m_flag[30];         // 0x464 (m_flag[29] = 0x481: line end is held)
    u8 m_pad482[2];
    HuVecF m_node[30];     // 0x484
    HuVecF m_nodeVel[30];  // 0x5EC
    HuVecF m_base;         // 0x754 (world position of the rod tip)
    HuVecF m_basePrev;     // 0x760
    s16 m_hook;            // 0x76C (hook model that draws the rod and line)
    u8 m_pad76E[2];
    int m_rand;            // 0x770
    int m_kind;            // 0x774 (what is on the line: <7 fish, 7 big fish, 8 nothing)
    int m_timer;           // 0x778
    int m_count;           // 0x77C
    float m_swing;         // 0x780
    float m_swingTarget;   // 0x784
    float m_x788;          // 0x788
    float m_x78C;          // 0x78C
    CPlayer *m_player;     // 0x790
    CPuku *m_fish;         // 0x794 (jumping fish shown on the line)
    float m_fishAngle;     // 0x798
};

// water.cpp: expanding ring on the water surface (ctor fn_1_A680)
class CRipple : public CLinkNode<CRipple>, public CModel { // CModel (0x8) = hook model that draws the ring
public:
    CRipple(HuVecF *pos, float radius);
    ~CRipple();

    HuVecF m_pos;   // 0xC
    float m_scale;  // 0x18 current scale
    float m_max;    // 0x1C final scale
    u8 m_alpha;     // 0x20
};

// puku2.cpp: jumping fish ("cheep"). List node = the object itself.
class CPuku : public CLinkNode<CPuku> {
public:
    typedef void (CPuku::*PukuProc)();
    CPuku(CModel &src, int big); // src = shared model (copy-constructed)
    void proc_reset();                   // fn_1_692C
    void proc_start();                   // fn_1_6990
    void proc_jump();                    // fn_1_6AD4
    void setMotion(int motion, u8 loop); // fn_1_682C
    void setJump(u8 mode);               // fn_1_7324
    void update();                       // fn_1_64E0
    void checkSplash();                  // fn_1_6534
    void updateModel();                  // fn_1_660C
    void setProc(PukuProc proc) { m_proc = proc; }

    PukuProc m_proc; // 0x08
    int m_motion;    // 0x14
    int m_x18;       // 0x18
    HuVecF m_pos;    // 0x1C
    HuVecF m_prev;   // 0x28
    HuVecF m_vel;    // 0x34
    int m_tick;      // 0x40
    int m_x44;       // 0x44
    CModel m_model;  // 0x48
    u8 m_mode;       // 0x4A
    u8 m_used;       // 0x4B
    int m_big;       // 0x4C
    CFishMan *m_owner; // 0x50 (fishing line this fish is attached to)
    HuVecF m_rot;    // 0x54
    u8 m_inWater;    // 0x60
};
CPuku *fn_1_62B4(CFishMan *owner, int big);
void fn_1_6388(void);
void fn_1_645C(void);

// zako.cpp (ctor fn_1_15AD8): small fish school + motion ids
class CZako : private CGameObject, public CSingleton<CZako> {
public:
    CZako();
    ~CZako();
    virtual void set_phase(int phase);
    virtual void on_update();
    s16 addMotion(u32 fileId); // fn_1_15FC8

    CVecS16 m_motIds; // 0x10
    CModel m_model0;  // 0x1C
    CModel m_model1;  // 0x1E
};
// camera.cpp (ctor fn_1_8B0C)
typedef CPlayer CCamTarget; // the camera follows a player (only its position at +8 is used)

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void proc_motion();  // fn_1_8DF4
    void proc_fixed();   // fn_1_8E88
    void proc_follow();  // fn_1_8EB8
    void setTarget(CCamTarget *target); // fn_1_8FCC
    void startMotion();  // fn_1_916C
    void killMotion();   // fn_1_91D4
    void debug();        // fn_1_920C

    void setProc(CameraProc proc) { m_proc = proc; }
    using CGameObject::m_phaseBit;

    CCamera m_camera;       // 0x10
    int m_count;            // 0x34
    CameraProc m_proc;      // 0x38
    s16 m_motion;           // 0x44
    CCamTarget *m_target;   // 0x48
    bool m_debugOn;         // 0x4C
    bool m_debugFixed;      // 0x4D
    CCamera m_debugCam;     // 0x50
};
// score.cpp (ctor fn_1_14208): per-player score windows
struct CScoreEntry {
    s16 m_win;       // 0x00 score window
    s16 m_sprGrp;    // 0x02
    MGSCORE *m_score; // 0x04
    float m_alpha;   // 0x08
    int m_charNo;    // 0x0C
    int m_value;     // 0x10
    float m_x;       // 0x14
    float m_y;       // 0x18
};

class CScore : private CGameObject, public CSingleton<CScore> {
public:
    CScore();
    ~CScore();
    virtual void set_phase(int phase);
    virtual void on_update();

    void setup(int idx, int charNo);          // fn_1_14460
    void setValue(int idx, int value);        // fn_1_14590
    void showEntry(CScoreEntry *entry);       // fn_1_145A0

    u8 m_show;            // 0x10
    CScoreEntry m_entry[4]; // 0x14
};
// fishline.cpp (ctor fn_1_10C84): creates the 12 fishing lines (CFishMan) around the pond
class CFishLine : private CGameObject, public CSingleton<CFishLine> {
public:
    CFishLine();
    ~CFishLine();
    virtual void set_phase(int phase);
    virtual void on_update();
};
// watereff.cpp (ctor fn_1_148AC): draws the water surface (screen copy + indirect warp) from a hook model
class CWaterEff : private CGameObject, public CSingleton<CWaterEff>, public CModel {
public:
    CWaterEff();
    ~CWaterEff();
    virtual void set_phase(int phase);
    virtual void on_update();

    GXTexObj m_texScreen; // 0x14 (copy of the frame buffer)
    GXTexObj m_texNoise;  // 0x34 (distortion texture)
    CVecU8 m_buf;         // 0x54 (texture buffer for the frame copy)
    void *m_noiseData;    // 0x60
    ANIMDATA *m_anim;     // 0x64
    Mtx m_mtx[4];         // 0x68 (0: surface, 1..3: texture scroll matrices)
    float m_scrollX;      // 0x128
    float m_scrollY;      // 0x12C
};
// zako.cpp: a small fish swimming around the pond (list node = the fish itself, size 0x54)
class CZakoFish : public CLinkNode<CZakoFish> {
public:
    typedef void (CZakoFish::*FishProc)();
    CZakoFish(CModel *src, HuVecF *pos, u8 kind); // fn_1_161F4


    void setMotion(int motion, u8 loop); // fn_1_16624
    void initTimers();                   // fn_1_16724
    void proc_swim();                    // fn_1_167B0
    int move();                          // fn_1_169E0
    int clampPos();                      // fn_1_16C68
    void updateModel();                  // fn_1_165A8
    void update();                       // fn_1_16554
    void setProc(FishProc proc) { m_proc = proc; }

    int m_x08;           // 0x08 (unused word between the link node and the proc)
    FishProc m_proc;     // 0x0C
    int m_motion;        // 0x18
    int m_x1C;           // 0x1C
    HuVecF m_pos;        // 0x20
    int m_tick;          // 0x2C
    float m_phase;       // 0x30
    CModel m_model;      // 0x34
    float m_angle;       // 0x38
    float m_speed;       // 0x3C
    float m_targetSpeed; // 0x40
    u8 m_kind;           // 0x44 (0: inner ring, 1: outer ring)
    int m_x48;           // 0x48
    int m_timer;         // 0x4C
    float m_turn;        // 0x50
};
// zako.cpp (ctor fn_1_16F3C): the fish that eats the thrown item (item hook model + line)
class CZakoMan : private CGameObject, public CSingleton<CZakoMan> {
public:
    typedef void (CZakoMan::*ZakoProc)();
    CZakoMan();
    ~CZakoMan();
    virtual void set_phase(int phase);
    virtual void on_update();
    s16 addMotion(u32 fileId);           // fn_1_17430
    void setMotion(int motion, u8 loop); // fn_1_17BD0
    void proc_enter();                   // fn_1_17768
    void proc_wait();                    // fn_1_17944
    void proc_leave();                   // fn_1_17A08
    void proc_hide();                    // fn_1_17B40
    void createHook();                   // fn_1_17C8C
    void drawLine(Mtx *mtx);                  // fn_1_17DA8
    void setProc(ZakoProc proc) { m_proc = proc; }

    CVecS16 m_motIds; // 0x10
    ZakoProc m_proc;  // 0x1C
    int m_motion;     // 0x28
    CModel m_model0;  // 0x2C (item)
    CModel m_model1;  // 0x2E (item)
    CModel m_model2;  // 0x30 (fish)
    u8 m_show;        // 0x32
    u8 m_hidden;      // 0x33
    int m_tick;       // 0x34
    HuVecF m_vel;     // 0x38
    HuVecF m_pos;     // 0x44
    float m_rotY;     // 0x50
    float m_rotX;     // 0x54
    float m_alpha;    // 0x58
    float m_yOff;     // 0x5C
    s16 m_hook;       // 0x60
    u8 m_splashed;    // 0x62
    float m_ang;      // 0x64
};
// player.cpp (ctor fn_1_CAD0): one fisherman. All players are in a static list (node = the player itself).
class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();

    CPlayer(int no);
    ~CPlayer();

    s16 addMotion(u32 fileId);               // fn_1_D244
    void setMotion(int motion, u8 loop);     // fn_1_E524
    bool move(HuVecF *dir);                  // fn_1_F8B0 (turn and walk; false = no input)
    void getInput(HuVecF *dir);              // fn_1_FC6C
    void getCpuInput(HuVecF *dir);           // fn_1_101C8
    bool limitPos();                         // fn_1_FE34 (keep the player on the ring around the pond)
    float getAngle();                        // fn_1_10100
    void collide();                          // fn_1_E15C (push players apart)
    void updateModel();                      // fn_1_E0AC

    // PTMF targets
    void proc_goHome();    // fn_1_D6A4 (walk to the pond edge, face the pond)
    void proc_goStart();   // fn_1_DA38 (walk back to the start position after the game)
    void proc_win();       // fn_1_DFBC
    void proc_lose();      // fn_1_DFEC
    void proc_wait();      // fn_1_E5E4
    void proc_move();      // fn_1_E6C8 (walk, press A to cast)
    void proc_cast();      // fn_1_EA28
    void proc_reel();      // fn_1_EEF4
    void proc_castOld();   // fn_1_F050 (unused variant of the cast)
    void castMain();       // fn_1_F3A8 (cast / reel while the line is out)
    void setMotionRest();  // fn_1_F810 (motion 5)

    void setProc(PlayerProc proc)
    {
        m_proc = proc;
    }

    HuVecF m_pos;         // 0x08
    PlayerProc m_proc;    // 0x14
    int m_no;             // 0x20
    int m_charNo;         // 0x24
    int m_padNo;          // 0x28 (-1 = CPU)
    int m_motion;         // 0x2C
    int m_dif;            // 0x30
    float m_angle;        // 0x34 facing angle (degrees)
    float m_zero38;       // 0x38
    float m_targetAngle;  // 0x3C
    float m_stickMag;     // 0x40
    int m_state;          // 0x44
    float m_dist;         // 0x48 distance from the pond centre
    CModel m_model;       // 0x4C
    u8 m_win;             // 0x4E
    int m_timer;          // 0x50
    CFishMan *m_fish;     // 0x54 line currently held
    CFishMan *m_near;     // 0x58 CPU: last seen fish line
    int m_idle;           // 0x5C CPU: frames the same fish was seen
    int m_catch;          // 0x60 caught fish value
    u8 m_free;            // 0x64 (1 while able to push other players)
    int m_tick;           // 0x68
    int m_active;         // 0x6C
    int m_phase;          // 0x70
    CVecS16 m_motIds;     // 0x74
};

} // namespace m579

// water.cpp (ctor fn_1_A084): spark particle, list node = the object itself (global namespace in the original)
class CWaterSpark : public CLinkNode<CWaterSpark> {
public:
    CWaterSpark(HuVecF *pos);
    ~CWaterSpark();

    HU3DMODELID m_model; // 0x8
    int m_count;         // 0xC
};

#endif

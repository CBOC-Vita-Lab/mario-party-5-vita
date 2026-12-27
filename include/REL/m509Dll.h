#ifndef M509DLL_H
#define M509DLL_H

// Mario Party 5 minigame m509 (C++). Shared declarations for all units of m509Dll.
// TODO(shared header): this module uses the corrected copies of the mg_cpp singleton/gameobj
// headers from REL/m501 (the originals do not match the compiled code).
// The library part of the module (new, thread, linknode, mt19937, model, camera, timer ...)
// is compiled in m509.cpp from REL/mg_cpp; the units here only use its declarations.

#ifndef M509_REAL_MATH
#include "REL/m501/m501_math.h"
#endif
#include <string.h>
#include <stdio.h>
#include <stddef.h>
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
#include "game/pad.h"
#include "game/mg/timer.h"
extern "C" {
#include "game/gamework.h"
}
#include "REL/m501/m501_singleton.h"
#include "REL/m501/m501_gameobj.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/mt19937.h"
// TODO(shared header): CCamera::m_pos/m_up/m_target are private
#define private public
#include "REL/mg_cpp/camera.h"
#undef private

// CRandom (random.cpp). TODO(shared header): mg_cpp/random.h only declares frandom.
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float min, float max);
};

namespace m509 {

class CStage : private CGameObject, public CSingleton<CStage> {
public:
    CStage();
    ~CStage();
    virtual void set_phase(int phase);
    virtual void on_update();

    CModel m_stageModel; // 0x10
    CModel m_skyModel;   // 0x12
};

class CStartSpr : private CGameObject, public CSingleton<CStartSpr> {
public:
    CStartSpr(int *charNo);
    ~CStartSpr();
    virtual void set_phase(int phase);
    virtual void on_update();

    struct Entry {
        s16 m_grp;   // 0x0
        float m_x;   // 0x4
        float m_y;   // 0x8
    };
    bool m_fadeOut;   // 0x10
    int m_frame;      // 0x14
    float m_alpha;    // 0x18
    Entry m_entry[4]; // 0x1C
};

class CInseki : private CGameObject {
public:
    CInseki();
    ~CInseki();
    virtual void set_phase(int phase);
    virtual void on_update();

    struct Item {
        int m_id;         // 0x00
        CModel *m_model;  // 0x04
        HuVecF m_pos;     // 0x08
        HuVecF m_vel;     // 0x14
        HuVecF m_rot;     // 0x20
        HuVecF m_rotVel;  // 0x2C
        float m_scale;    // 0x38
    };

    void respawn(Item *item);
    void checkRespawn(Item *item);
    void updateItem(Item *item);
    void update(Item *item);

    bool m_late;      // 0x10
    CModel m_model0;  // 0x12
    CModel m_model1;  // 0x14
    CModel m_model2;  // 0x16
    Item m_item[3];   // 0x18
};

class CEisei : private CGameObject {
public:
    CEisei();
    ~CEisei();
    virtual void set_phase(int phase);
    virtual void on_update();

    void move();

    float m_angPos;   // 0x10
    float m_angRot;   // 0x14
    HuVecF m_pos;     // 0x18
    CModel m_model;   // 0x24
};

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void proc_E560();
    void setProc_E560();
    void proc_E724();
    void proc_E86C();
    void setProc(CameraProc proc)
    {
        m_proc = proc;
    }

    CCamera m_camera;   // 0x10 (pos 0x10, up 0x1C, target 0x28)
    int m_timer;        // 0x34
    CameraProc m_proc;  // 0x38
    int m_pad44;        // 0x44 (object size is 0x48; never touched)
};


// Raw MT19937 sized storage seeded in its constructor (the original member is a CMT19937
// that is only seeded with setSeed(0x1571), not default constructed).
class CMT19937Seeded {
public:
    CMT19937Seeded(u32 seed)
    {
        ((CMT19937 *)this)->setSeed(seed);
    }
    CMT19937 *get()
    {
        return (CMT19937 *)this;
    }

private:
    u32 m_data[0x9C4 / 4];
};

class CMazeGen : public CSingleton<CMazeGen> {
public:
    void generate(int seed); // fn_1_C224
};

class CMaze : private CGameObject, public CSingleton<CMaze> {
public:
    struct Cell {
        u8 m_wall;   // 0x40: wall on +j side, 0x80: wall on +i side
        u8 m_flag;   // 0x80: lit, 0x10: marked, low nibble: player
        u8 m_bright; // brightness
        u8 m_riseJ;  // countdown: raise 0x40 wall
        u8 m_riseI;  // countdown: raise 0x80 wall
    };
    struct Walker {
        u8 m_done;
        u8 m_dir;
        u8 m_unk2;
        u8 m_i;
        u8 m_j;
    };

    CMaze();
    ~CMaze();
    virtual void set_phase(int phase);
    virtual void on_update();

    void resetGrid();                             // fn_1_63D8
    bool blockedJm(int dir, int i, int j);        // fn_1_6524
    bool blockedJp(int dir, int i, int j);        // fn_1_666C
    bool blockedIm(int dir, int i, int j);        // fn_1_67BC
    bool blockedIp(int dir, int i, int j);        // fn_1_6904
    void stepWalkers();                           // fn_1_6A58
    void updateWalls(int phase);                  // fn_1_7244
    void startReach(u8 charNo);                   // fn_1_73A4
    void setReachCell(int val, int i, int j);     // fn_1_73C8
    void updateReach();                           // fn_1_7484
    void drawBottom(int i, int j);                // fn_1_78FC
    void drawRight(int i, int j);                 // fn_1_8094
    void drawWalls();                             // fn_1_8828
    void drawTopJ(int i, int j);                  // fn_1_89C0
    void drawTopI(int i, int j);                  // fn_1_8F80
    void drawTops();                              // fn_1_9540
    void drawFrame(float x, float z, u8 r, u8 g, u8 b, u8 a); // fn_1_96E8
    void drawMarks();                             // fn_1_A100
    void drawArrow(float x, float z, u8 a);        // fn_1_A3C0
    void drawArrows();                            // fn_1_A6EC
    void drawFade(int alpha);                     // fn_1_ABC4
    void drawBg(Mtx *mtx);                        // fn_1_AEAC
    void drawFg(Mtx *mtx);                        // fn_1_AEF8
    void mirrorI();                               // fn_1_B524
    void mirrorJ();                               // fn_1_B6C8
    void loadLayout(u8 *data, int flip);          // fn_1_B86C
    float frand();                                // fn_1_BCAC
    void markCell(u8 charNo, float x, float z);    // fn_1_BD44
    u8 getWall(float x, float z);                 // fn_1_BE30
    u8 getWallBits(float x, float z);             // fn_1_BEE8
    bool checkHit(float x, float z);              // fn_1_C000

    s16 m_hookBg;       // 0x10
    s16 m_hookFg;       // 0x12
    u8 m_changed;       // 0x14
    int m_step;         // 0x18
    int m_alpha;        // 0x1C
    u8 m_reachFlag;     // 0x20
    int m_reachCnt;     // 0x24
    u8 m_reachChar;     // 0x28
    int m_frame;        // 0x2C
    int m_timer;        // 0x30
    int m_seHandle;     // 0x34
    Cell m_cell[16][12]; // 0x38
    Walker m_walker[3];  // 0x3F8
    u8 m_pad407;
    u64 m_seedSaved;    // 0x408
    u64 m_seed;         // 0x410
};

// Minimal stand-in for MSL vector<short> (layout: +0 capacity, +4 size, +8 data).
// Three-level class chain like the original (the nested destructors are emitted separately).
class ShortVecPod {
public:
    ShortVecPod() : m_cap(0), m_size(0), m_data(0) {}
    ~ShortVecPod()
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
    unsigned long size() const { return m_size; }
    short &at(unsigned long idx);
    void insert(short *pos, unsigned long n, const short &val);
    void reserve(unsigned long n);

    unsigned long m_cap;
    unsigned long m_size;
    short *m_data;
};

class ShortVecImp : public ShortVecPod {
public:
    ~ShortVecImp() {}
};

class ShortVec : public ShortVecImp {
public:
    ~ShortVec() {}
};

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();
    CPlayer(int no);
    ~CPlayer() {}
    static CLinkList<CPlayer> playerList;
    static void UpdateAll();
    static void createStartSpr();
    static void removePlayer();
    static bool CheckGoal();               // fn_1_F864
    static void StartGoal();               // fn_1_F924
    static void ResetCells();              // fn_1_FA3C
    static bool StartEnd();                // fn_1_FDB0
    static void GetCameraPos(HuVecF *out); // fn_1_FFFC

    PlayerProc m_proc;  // 0x08
    int m_no;           // 0x14
    int m_charNo;       // 0x18
    int m_padNo;        // 0x1C
    u8 m_unk20;         // 0x20
    int m_motNo;        // 0x24
    int m_dif;          // 0x28
    float m_rotY;       // 0x2C
    float m_targetRotY; // 0x30
    float m_speed;      // 0x34
    int m_hitTimer;     // 0x38
    int m_stunTimer;    // 0x3C
    int m_unk40;        // 0x40
    HuVecF m_pos;       // 0x44
    HuVecF m_prevPos;   // 0x50
    int m_cell;         // 0x5C
    u8 m_dirBits;       // 0x60
    int m_thinkTimer;   // 0x64
    CModel m_model;     // 0x68
    u8 m_reached;       // 0x6A
    u8 m_blink;         // 0x6B
    int m_frame;        // 0x6C
    ShortVec m_mot_id;  // 0x70

    void setProc(PlayerProc proc)
    {
        m_proc = proc;
    }
    s16 createMotion(int dataNum);
    void setMotion(int no, bool loop);
    void blink(bool on);
    bool move(HuVecF *dir);
    void getMoveDir(HuVecF *dir);
    void proc_start();
    void proc_goal();
    void proc_main();
    void proc_win();
    void proc_lose();
    void proc_10B34();
    static void UpdatePlayer(CPlayer *p);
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

    CTimer m_timer;       // 0x358
    CMT19937Seeded m_rng; // 0x35C
};

}; // namespace m509

#endif

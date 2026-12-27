#ifndef M537DLL_H
#define M537DLL_H

// Module header for m537Dll (C++ minigame built on the mg_cpp library, same family as m501Dll).
// Class and member names are guesses (the original has no symbols); every guessed name
// carries the address of the original function.
//
// The m501 corrected copies of CGameObject / CSingleton are reused here: the original
// constructors inline the object-list registration and the singleton registration.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/camera.h"
#include "game/hu3d.h"
#include "game/sprite.h"

void *operator new(unsigned long);
void operator delete(void *);

// Defined in m537.cpp (global Mersenne twister of the module).
class CRandom {
public:
    static void setSeed(int seed);
    static int irandom();
    static float randomMantissa();
    static float frandom(float scale);
    static float frandom(float min, float max);
};

// Smart pointer used by the module's classes for owned heap objects: assignment frees the old
// object when it differs (see CStage::initDorries, 0x96F4), the destructor deletes it.
template <class T>
class CAutoPtr {
public:
    CAutoPtr(T *p = 0)
    {
        m_ptr = p;
    }
    ~CAutoPtr()
    {
        delete m_ptr;
    }
    CAutoPtr &operator=(T *p)
    {
        if (m_ptr != p) {
            delete m_ptr;
            m_ptr = p;
        }
        return *this;
    }
    T *operator->() const
    {
        return m_ptr;
    }
    T &operator*() const
    {
        return *m_ptr;
    }
    T *get() const
    {
        return m_ptr;
    }

private:
    T *m_ptr;
};

namespace m537 {

class CGameMaster;
class CStage;
class CCameraObj;
class CCenterObj;
class CDorrie;
class CWater;
class CEffectMgr;

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();

    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual bool fn_1_881C();  // 0x881C: vtable slot, returns the game timer's checkDone()
    virtual void thread_exec(u32 code);

private:
    bool fn_1_87C4();  // 0x87C4: game over test

private:
    CTimer m_timer;  // 0x358
};

class CStage : private CGameObject, public CSingleton<CStage>, public CModel {
public:
    CStage();
    ~CStage();
    virtual void set_phase(int phase);
    CDorrie *getDorrie(int idx);  // 0x96CC

private:
    void initDorries();  // 0x96F4
    void initModels();   // 0x97C8

private:
    // CModel base (the stage model) at 0x10
    CAutoPtr<CModel> m_shadowModel;     // 0x14
    CAutoPtr<CDorrie> m_dorrie[4];      // 0x18
    CAutoPtr<CModel> m_model[3];        // 0x28
};

class CCenterObj;

class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();
    void fn_1_914C();  // 0x914C: debug camera (pad driven), not referenced by anything

private:
    void proc_motion();  // 0x8D54
    void proc_idle();    // 0x8DE8
    void proc_winner();  // 0x8E18 (called directly from set_phase, not a proc)
    void proc_lerp();    // 0x8F4C
    void startMotion();  // 0x90B0
    void stopMotion();   // 0x9114
    void setProc(CameraProc proc)
    {
        m_proc = proc;
    }

private:
    CCamera m_camera;        // 0x10
    CameraProc m_proc;       // 0x34
    HU3DMODELID m_motionMdl; // 0x40
    double m_duration;       // 0x48
    int m_timer;             // 0x50
    CCameraView m_viewFrom;  // 0x54
    CCameraView m_viewTo;    // 0x70
    bool m_debugOn;          // 0x8C
    bool m_debugFixed;       // 0x8D
    CCamera m_debugCamera;   // 0x90
};

// water.cpp, 0x13294 (size 0x14): the splash model made when the center object falls in.
class CWaterSplash : private CGameObject, public CModel {
public:
    CWaterSplash(const HuVecF &pos);
    ~CWaterSplash();
    virtual void set_phase(int phase);
    virtual void on_update();
};

// water.cpp, 0x12C80 (size 0x1C): the particle spray made when the center object falls in.
class CWaterSpray : private CGameObject {
public:
    CWaterSpray(const HuVecF &pos);
    ~CWaterSpray();
    virtual void set_phase(int phase);

private:
    static void particleHook(HU3DMODEL *model, HU3DPARTICLE *part, Mtx mtx);  // 0x12C3C
    void updateParticles(Mtx mtx);  // 0x12E7C

private:
    HU3DMODELID m_model;  // 0x10
    ANIMDATA *m_anim;     // 0x14
    HU3DPARTICLE *m_part; // 0x18
};

// One node of a rope (center_obj.cpp): verlet point, 0x24 bytes.
struct CRopeNode {
    HuVecF pos;   // 0x00
    HuVecF prev;  // 0x0C
    HuVecF vel;   // 0x18
};

// std::vector<T> as compiled by MSL, three levels (all with layout +0 capacity, +4 size, +8 data):
// CRopeVecBase = __vector_deleter (0x122CC dtor, 0x12444 clear), CRopeVecImp = __vector_imp (fill ctor body
// 0x1201C, dtor 0x10A70), CRopeVec = vector (dtor 0x10A10). Used by CRope (center_obj.cpp).
template <class T>
class CRopeVecBase {
public:
    u32 m_cap;   // +0
    u32 m_size;  // +4
    T *m_data;   // +8
    CRopeVecBase()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    ~CRopeVecBase();
    void clear();
    T *begin()
    {
        T **pd = &m_data;
        return *pd;
    }
    T *end()
    {
        T **pd = &m_data;
        return *pd + m_size;
    }
};

template <class T>
class CRopeVecImp : public CRopeVecBase<T> {
public:
    CRopeVecImp() {}
    void construct(u32 n, const T &val)
    {
        this->fill(n, val);
    }
    void init(u32 n, T val)
    {
        this->construct(n, val);
    }
    ~CRopeVecImp() {}
    void fill(u32 n, const T &val);

private:
    static u32 amax()
    {
        return 0xFFFFFFFFUL / sizeof(T);
    }
    u32 max_size() const
    {
        return amax();
    }
    void setCap(u32 n)
    {
        this->m_cap = n;
    }
};

template <class T>
class CRopeVec : public CRopeVecImp<T> {
public:
    CRopeVec(u32 n, const T &val)
    {
        this->init(n, val);
    }
    ~CRopeVec() {}
};

// A rope hanging from the center object to one of the four corners (center_obj.cpp, 0x10860..).
class CRope : public CLinkNode<CRope> {
public:
    CRope(int idx, const HuVecF &anchor);
    ~CRope();
    void update();                      // 0x10DA8
    void reset(const HuVecF &anchor);   // 0x10BB0
    static void UpdateAll();            // for_each over the rope list (0x11FBC)

private:
    void loadSprite(int idx);           // 0x10BF0
    void initNodes(const HuVecF &anchor);  // 0x111C0
    void draw(Mtx mtx);                 // 0x114E4
    void setupGX(Mtx mtx);              // 0x11524
    void drawStrip();                   // 0x11864
    static void drawHook(HU3DMODEL *model, Mtx *mtx);  // 0x10888

public:
    CModel m_model;                  // 0x08
    int m_count;                     // 0x0C
    float m_len;                     // 0x10
    CRopeVec<CRopeNode> m_nodes;     // 0x14
    HuVecF m_dir;                    // 0x20
    bool m_started;                  // 0x2C
    ANIMDATA *m_anim;                // 0x30
};

class CCenterObj : public CSingleton<CCenterObj>, public CModel {
public:
    CCenterObj();
    ~CCenterObj();
    static void UpdateAll();  // 0x10590
    void update();            // 0x1030C
    HuVecF *getPos();           // 0x102E8
    CRope *getRope(int i);      // 0x102F0
    void startFall();           // 0x10300

private:
    // inlined helpers of the constructor (pointer params give the original's r26 -> r25 -> r29 copies)
    void copyIn(const HuVecF *q)
    {
        m_smooth.x = q->x;
        m_smooth.y = q->y;
        m_smooth.z = q->z;
    }
    void setSmoothFrom(const HuVecF *p)
    {
        const HuVecF *w = p;
        copyIn(w);
    }
    bool m_falling;                  // 0x02
    HuVecF m_pos;                    // 0x04
    HuVecF m_smooth;                 // 0x10
    HuVecF m_vel;                    // 0x1C
    CAutoPtr<CRope> m_rope[4];       // 0x28
};

// MSL std::vector<s16> (layout: capacity, size, data). at()/insert() are defined in dorrie.cpp.
class CVecS16Pod {
public:
    unsigned long m_cap;   // +0 (unsigned long == u32 on MWCC; std::__vector_insert takes unsigned long &, u32 is unsigned int on TARGET_PC)
    unsigned long m_size;  // +4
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
    u32 size() const
    {
        return m_size;
    }
    s16 *at(u32 idx);
    void reserve(u32 n);  // defined in player.cpp (0xCC24)
    void insert(s16 *pos, u32 n, const s16 &val);
};

class CVecS16Imp : public CVecS16Pod {
public:
    ~CVecS16Imp() {}
};

class CVecS16 : public CVecS16Imp {
public:
    ~CVecS16() {}
};

// Angle that wraps inside [min, max) (dorrie.cpp, 0x6A58..0x6C20, 0x70BC).
class CAngleRange {
public:
    CAngleRange(double a, double b, double v);
    void set(double v);                                  // 0x6A58
    bool equals(double v);                               // 0x6A94
    bool notEquals(double v);                            // 0x6ADC
    void step(double from, double to, double t);         // 0x6B28
    double wrap(double v);                               // 0x6B8C
    double get();                                        // 0x6C18
    double delta(double a, double b);                    // 0x70BC

private:
    double m_min;    // 0x0
    double m_max;    // 0x8
    double m_range;  // 0x10
    double m_value;  // 0x18
};

typedef float (*MtxPtr)[4];

class CDorrie : public CModel {
public:
    CDorrie(int type);
    ~CDorrie();
    void update();                      // 0x6278
    MtxPtr getMtx(int which, Mtx mtx);  // 0x6558
    HuVecF *getPos(int which, HuVecF *out);  // 0x65FC
    void setTarget(double angle, double duration);  // 0x66D0
    void setPending();                  // 0x672C

private:
    void updateRot();                   // 0x6308
    void spawnRipple();                 // 0x648C
    void updateOverlay();               // 0x6738
    void initMotions();                 // 0x6808
    void loadMotion(int dataNum);       // 0x68C0
    void setOverlay(int idx, bool flag);  // 0x694C

private:
    CAngleRange m_angle;        // 0x08
    double m_cur;               // 0x28
    double m_target;            // 0x30
    double m_time;              // 0x38
    double m_duration;          // 0x40
    bool m_pending;             // 0x48
    int m_frame;                // 0x4C
    CVecS16 m_motionId;         // 0x50
    int m_shadowDelay;          // 0x5C
    CAutoPtr<CModel> m_shadow;  // 0x60
};

// player.cpp (0x9930..0xFF4C)
// Float angle that wraps inside [min, max) (0xCD4C, 0xBF8C, 0xBFE8, 0xCEB0, 0xE320).
class CAngleRangeF {
public:
    CAngleRangeF(float a, float b, float v);  // 0xCD4C
    float step(float target, double rate);    // 0xBF8C: moves the value a fraction toward target
    float wrap(float v);                      // 0xBFE8
    float deltaTo(float target);              // 0xCEB0
    float delta(float from, float to);        // 0xE320

private:
    float m_min;    // 0x0
    float m_max;    // 0x4
    float m_range;  // 0x8
    float m_value;  // 0xC
};

// MSL cdeque<u8 *>: circular buffer of block pointers (the map of the player's std::deque<u8>).
class CBlockMapPod {
public:
    CBlockMapPod()
    {
        m_cap = 0;
        m_size = 0;
        m_start = 0;
        m_data = 0;
    }
    ~CBlockMapPod()
    {
        if (m_data) {
            u8 **p = m_data;
            ::operator delete(p);
        }
    }

    u32 m_cap;    // 0x0
    u32 m_size;   // 0x4
    u32 m_start;  // 0x8
    u8 **m_data;  // 0xC
};

class CBlockMap : public CBlockMapPod {
public:
    CBlockMap() {}
    ~CBlockMap() {}
    u8 **at(u32 idx);              // 0xC084
    void popFront();               // 0xCEEC
    void pushBack(u8 **val);       // 0xCF28
    void reserve(u32 n);           // 0xD224
    void resize(u32 n, u8 **val);  // 0xD448
    static u32 maxSize();          // 0xFE0C
};

class CByteAlloc {
public:
    CByteAlloc() {}
};  // empty MSL allocator

// MSL std::deque<u8> (size 0x1C) used for the beat record of a player (exactly FPS entries).
class CByteDequePod {
public:
    CByteDequePod(const CByteAlloc &alloc = CByteAlloc());  // 0xCBCC (MSL allocator argument)
    CByteDequePod(const CByteDequePod &src);  // 0xC8A4
    ~CByteDequePod()
    {
        clear();
    }
    void clear();                       // 0xC170: frees the blocks
    void popFront();                    // 0xC420
    void pushBack(const u8 &val);       // 0xC54C
    u8 &front()
    {
        u32 idx = m_start / m_block;
        u8 **blk = m_map.at(idx);
        return (*blk)[m_start % m_block];
    }
    u32 size() const { return m_size; }

    static const u32 s_block;  // 0x200 (read from .rodata 0x520 by the original)

    u32 m_block;      // 0x00 block size in bytes (0x200)
    CBlockMap m_map;  // 0x04
    u32 m_start;      // 0x14 offset of the first element in the first block
    u32 m_size;       // 0x18 element count
};

class CByteDeque : public CByteDequePod {
public:
    CByteDeque() {}
    CByteDeque(const CByteDequePod &src)
        : CByteDequePod(src)
    {
    }
    ~CByteDeque() {}
};

class CPlayer;
typedef void (CPlayer::*CPlayerProc)();

class CPlayer : public CLinkNode<CPlayer>, public CModel {  // CLinkNode at 0, CModel at 0x08
public:
    CPlayer(int idx, CDorrie *dorrie);  // 0xA164
    ~CPlayer();                         // 0xA574

    static void fn_1_99D0();  // creates the players, called from CGameMaster::on_setup
    static void fn_1_9ACC();  // per-frame update of all players
    static void fn_1_9B64();  // game phase start
    static void fn_1_9BFC();  // finish phase start
    static void fn_1_9D74();  // close phase start
    static void fn_1_9EE4();  // close
    static HuVecF *fn_1_9F88(HuVecF *out);  // 0x9F88: average position of the alive players (*out untouched when < 2)
    static int fn_1_A0C4();   // count used by the game master (alive / winner count)
    static int fn_1_A0D4();   // winner player index (>= 0 when there is one), used by the camera

    static void fn_1_A67C(CPlayer *p);  // 0xA67C: per-player update (for_each callback)
    static void fn_1_A7E0(CPlayer *p);  // 0xA7E0: fall check (for_each callback)
    void procStart();         // 0xAE1C
    void procIdle();          // 0xAE98
    void procGame();          // 0xAED4
    void procFall();          // 0xB0F8
    void procSwim();          // 0xB2D8
    void procEnd();           // 0xB478
    void procNone();          // 0xB4DC
    void setProc(CPlayerProc proc)
    {
        m_proc = proc;
    }
    void updatePos(bool reset);  // 0xB4E0
    u8 isPressed();           // 0xB71C
    void initBeat();          // 0xB80C
    void addPower(double amount);  // 0xB8B8
    bool isUnderMax();        // 0xB9D8: power below the maximum
    void updateRope();        // 0xB9F0
    HuVecF *getHeadPos(HuVecF *out);  // 0xBA98
    void initMotions();       // 0xBB18
    void addMotion(u32 dataNum);  // 0xBC2C
    void setMotion(int idx, bool loop);  // 0xBCA4
    float getMotionTime();    // 0xBDA4
    void vibrate(int type);   // 0xBE10
    void playSe(int seId);    // 0xBED0

    static void fn_1_AB34();  // 0xAB34: sets the dorrie targets after a fall
    static void fn_1_AC88();  // 0xAC88: gives the CPUs their handicap

public:
    CPlayerProc m_proc;       // 0x0C
    int m_idx;                 // 0x18
    int m_charNo;              // 0x1C
    int m_padNo;               // 0x20 (-1: CPU)
    int m_dif;                 // 0x24
    int m_aiOffset;            // 0x28
    CTickTimer m_vibTimer;     // 0x2C
    int m_respawn;             // 0x30
    double m_maxPower;         // 0x38
    double m_basePower;        // 0x40
    double m_minPower;         // 0x48
    CDorrie *m_dorrie;         // 0x50
    CTickTimer m_stun;         // 0x54
    bool m_dead;               // 0x58
    int m_beatCount;           // 0x5C
    CByteDeque m_beatRec;      // 0x60
    HuVecF m_pos;              // 0x7C
    HuVecF m_vel;              // 0x88
    double m_power;            // 0x98
    double m_powerSm;          // 0xA0
    float m_rot;               // 0xA8
    CVecS16 m_motion;          // 0xAC
    int m_motIdx;              // 0xB8
    float m_motTime;           // 0xBC
};

// water.cpp, 0x125AC (size 0x18): the mist particles at the foot of a waterfall.
class CWaterMist : private CGameObject {
public:
    CWaterMist(const HuVecF &pos, const HuVecF &rot);
    ~CWaterMist();
    virtual void set_phase(int phase);

private:
    static void particleHook(HU3DMODEL *model, HU3DPARTICLE *part, Mtx mtx);  // 0x12770

private:
    HU3DMODELID m_model;  // 0x10
    ANIMDATA *m_anim;     // 0x14
};

// water.cpp, 0x16A3C (size 0x28): the expanding ring where something hits the water.
class CWaterRing : private CGameObject {
public:
    CWaterRing(const HuVecF &pos);
    ~CWaterRing();
    virtual void set_phase(int phase);
    virtual void on_update();

private:
    static void drawHook(HU3DMODEL *model, Mtx *mtx);  // 0x169F8
    void draw(Mtx mtx);                                  // 0x16E5C

private:
    HU3DMODELID m_model;  // 0x10
    ANIMDATA *m_anim;     // 0x14
    HuVecF m_pos;         // 0x18
    float m_time;         // 0x24
};

// water.cpp (0x13524..): the lake: a 32x32 grid of water points with a screen copy refraction,
// the three waterfalls and the ripples. Size 0xA08A0.
class CWater : private CGameObject, public CSingleton<CWater> {
public:
    enum { GRID = 32 };
    CWater(s16 lightId);
    ~CWater();
    virtual void set_phase(int phase);
    virtual void on_update();
    void addImpulse(HuVecF *pos, float amount);  // 0x14414: pushes the water around pos
    float getHeight(HuVecF *pos);                // 0x145A0: average surface height around pos
    void splash(HuVecF *pos, float amount);      // 0x14764: impulse + splash effects
    float getCellHeight(int z, int x) { return m_pos[z][x].y; }

private:
    static void drawHook(HU3DMODEL *model, Mtx *mtx);  // 0x134D8
    void bindFalls();                // 0x13A44
    void initGrid();                 // 0x13AC8
    void simulate();                 // 0x13CFC
    void updateNormalMap();          // 0x14B8C
    void drawFalls(Mtx mtx);         // 0x14DB0
    void drawFall(Mtx mtx, HSFOBJECT *obj);  // 0x14E20
    void copyScreen();               // 0x15300
    void initTexObjs();              // 0x153D4
    void setupProjTexGen(Mtx mtx);   // 0x154C8
    void draw(Mtx mtx);              // 0x15A48
    void drawSurface();              // 0x162AC

private:
    GXTexObj m_texScreen;            // 0x10
    GXTexObj m_texNormal;            // 0x30
    u8 m_pad50[0x10];                // 0x50
    u8 m_screenBuf[0x96000];         // 0x60: 640x480 RGB565 copy of the frame
    ANIMDATA *m_anim[3];             // 0x96060
    HuVecF m_scroll;                 // 0x9606C
    HSFOBJECT *m_fall[3];            // 0x96078
    s16 m_lightId;                   // 0x96084
    HU3DMODELID m_fallModel;         // 0x96086
    float m_time;                    // 0x96088
    int m_sound;                     // 0x9608C
    u8 m_pad90[0x10];                // 0x96090
    u8 m_normalMap[GRID * GRID * 2]; // 0x960A0 (IA8, tiled)
    HuVecF m_pos[GRID][GRID];        // 0x968A0
    HuVecF m_vel[GRID][GRID];        // 0x998A0
    HuVecF m_uv[GRID][GRID];         // 0x9C8A0
    u8 m_col[GRID][GRID][4];         // 0x9F8A0
};

// effect.cpp (0x7254..0x83C8, size 0x20): the sun lens flare drawn over the scene.
class CEffectMgr : private CGameObject, public CSingleton<CEffectMgr> {
public:
    CEffectMgr();
    ~CEffectMgr();
    virtual void set_phase(int phase);
    virtual void on_update();
    void loadFlareTex();  // 0x75D0

private:
    static void drawHook(HU3DMODEL *model, Mtx *mtx);  // 0x7254
    void draw(Mtx mtx);                                // 0x764C
    void drawFlare(const HuVecF *pos, u32 color, int texIdx, float intensity, float size);  // 0x7DBC
    HuVecF project(const HuVecF *pos, Mtx mtx);        // 0x81AC

private:
    ANIMDATA *m_anim[4];  // 0x10
};

}  // namespace m537

#endif

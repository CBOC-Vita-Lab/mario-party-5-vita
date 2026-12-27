#ifndef M522DLL_H
#define M522DLL_H

// m522Dll (C++ minigame). Classes are filled in unit by unit; see src/REL/m522Dll/*.cpp.
// Method names for functions whose original (mangled) names are unknown are guesses.
#include "REL/m501/m501_math.h"
#include <string.h>
#include "game/hu3d.h"
#include "REL/m501/m501_gameobj.h"
#include "REL/m501/m501_singleton.h"
#include "REL/mg_cpp/camera.h"
#include "REL/mg_cpp/handle.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/model.h"
// TODO(shared header): include/game/sprite.h lacks extern "C" guards
extern "C" {
#include "game/sprite.h"
}
#include "game/data.h"
#include "game/mg/actman.h"
#include "REL/m501/stdvec.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
#include "humath.h"

// TODO(shared header): placement new is not declared
#ifndef TARGET_PC
inline void *operator new(unsigned long, void *p) { return p; }
#else
#include <new>
#endif

namespace m522 {
    class CStage;
    class CSunFire;

    // Owning pointer (ctor clears, dtor deletes the pointee)
    template <class T>
    class CAutoPtr {
    public:
        CAutoPtr() { m_ptr = 0; }
        CAutoPtr(T *p) { m_ptr = p; }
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

    // Wrapping angle in [min, max) (float version of m537's CAngleRange): fn_1_14D04..fn_1_15430
    class CAngleRange {
    public:
        CAngleRange(float a, float b, float v);   // fn_1_14D04
        float deltaTo(float to);                  // fn_1_14DF4
        float step(float to, double t);           // fn_1_14E30
        float wrap(float v);                      // fn_1_14EA4
        float get();                              // fn_1_14F40
        float delta(float a, float b);            // fn_1_15430

    private:
        float m_min;    // 0x0
        float m_max;    // 0x4
        float m_range;  // 0x8
        float m_value;  // 0xC
    };

    // Pad emulation of the computer players (a sub object of CPlayerTeam, size 0x14)
    class CComPad {
    public:
        CComPad()
            : m_angle(-1.5707964f)
            , m_stickX(0.0f)
            , m_stickY(0.0f)
            , m_btnDown(0)
            , m_btn(0)
        {
        }
        void decay();                             // fn_1_14868 (unused)
        void pressA(bool hold);                   // fn_1_148B4
        bool moveTo(const HuVecF &dir);           // fn_1_148DC: true when no movement is left
        void apply(MGPLAYER *player);             // fn_1_14B20

    public:
        float m_angle;    // 0x0
        float m_stickX;   // 0x4
        float m_stickY;   // 0x8
        int m_btnDown;    // 0xC
        int m_btn;        // 0x10
    };

    // MSL std::vector<s16> (layout: capacity, size, data); at() is fn_1_14F48, insert() is fn_1_15080
    class CMotionIdPod {
    public:
        u32 m_cap;    // 0x0
        u32 m_size;   // 0x4
        s16 *m_data;  // 0x8
        CMotionIdPod()
        {
            m_cap = 0;
            m_size = 0;
            m_data = 0;
        }
        ~CMotionIdPod()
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
        void clear() { m_size = 0; }
    };

    class CMotionIdImp : public CMotionIdPod {
    public:
        ~CMotionIdImp() {}
    };

    // A template so that at()/insert() are instantiated at the end of the translation unit (after the vtables), like the
    // weak MSL functions of the original (this decides the order of their string literals in .data).
    template <class T>
    class CMotionIdListT : public CMotionIdImp {
    public:
        ~CMotionIdListT() {}
        T *at(u32 idx);                                    // fn_1_14F48
        void insert(T *pos, u32 n, const T &val);          // fn_1_15080
    };
    typedef CMotionIdListT<s16> CMotionIdList;

    // Base of the two kinds of player. Two players groups: grp 0 (CPlayerSolo, one player) and the others (CPlayerTeam).
    class CPlayer : public CLinkNode<CPlayer> {
    public:
        typedef void (CPlayer::*PlayerProc)();

        CPlayer(int no);                // fn_1_FB6C
        ~CPlayer();                     // fn_1_FEA8 (not virtual: Close() deletes through this type)

        static void CreateAll();        // fn_1_F604
        static void UpdateAll();        // fn_1_F6E4
        static void PhaseStart();       // fn_1_F76C
        static void PhaseGame();        // fn_1_F800
        static void PhaseFinish();      // fn_1_F894
        static void PhaseClose();       // fn_1_F904
        static void Close();            // fn_1_F974
        static int GetAliveNum();       // fn_1_FA18
        static int CheckWinner();       // fn_1_FA28: 0 nobody left, 1 only the team is left, -1 both sides are left
        static CPlayer *Find(int no);   // fn_1_FA84
        static CPlayer *FindSolo();     // fn_1_FAF8
        static int GetTeamLeftNum();    // fn_1_12984
        static s16 GetPan(HuVecF *pos); // fn_1_F564: world pos -> screen -> pan (0..127)
        static void UpdatePlayer(CPlayer *player); // fn_1_FF70
        static void execList(CLinkList<CPlayer> *list, void (*func)(CPlayer *));  // fn_1_14FC0
        static void execRange(CPlayer *begin, CLinkNodeBase *end, void (*func)(CPlayer *)); // fn_1_15020
        static int HitCallback(COL_NARROW_PARAM *a, COL_NARROW_PARAM *b); // fn_1_13A48

    protected:
        PlayerProc m_proc;              // 0x08
        virtual void proc_init();       // vtable 0x08 (fn_1_14CFC, empty)
        virtual void proc_start();      // vtable 0x0C (fn_1_14D00, empty)
        virtual void proc_game() = 0;   // vtable 0x10
        virtual void proc_close() = 0;  // vtable 0x14
        virtual void proc_finish() = 0; // vtable 0x18
        virtual void updateModel() = 0; // vtable 0x1C

        template <class T>
        void setProc(void (T::*proc)())
        {
            m_proc = (PlayerProc)proc;
        }
        void createMotion(u32 dataNum);       // fn_1_FFF8
        void setMotion(u32 no, u8 loop);      // fn_1_10070
        float getMotionTime();                // fn_1_10160
        void setDisp(u8 on);                  // fn_1_101CC
        void vibrate(int type);               // fn_1_10240

    public:
        int m_no;                       // 0x18
        int m_charNo;                   // 0x1C
        int m_group;                    // 0x20
        int m_padNo;                    // 0x24
        int m_dif;                      // 0x28
        int m_vibWait;                  // 0x2C
        int m_time;                     // 0x30
        CMotionIdList m_motId;          // 0x34
        int m_motNo;                    // 0x40
    };

    // Player of group 0
    class CPlayerSolo : public CPlayer, public CModel { // CModel base subobject at 0x44 (the player model)
    public:
        CPlayerSolo(int no);            // fn_1_10324
        ~CPlayerSolo();                 // fn_1_107E0

        int getCommand();               // fn_1_108F8

    protected:
        virtual void proc_game();       // fn_1_109A4
        virtual void proc_close();      // fn_1_11A20
        virtual void proc_finish();     // fn_1_11D60
        virtual void updateModel();     // fn_1_11E34

    private:
        int getInput();                 // fn_1_12028
        int getInputHuman();            // fn_1_12084
        int getInputCom();              // fn_1_120DC
        void createMotions();           // fn_1_12368
        void proc_wait();               // fn_1_10A00
        void proc_attack();             // fn_1_10DF8
        void proc_return();             // fn_1_1103C
        void proc_kick();               // fn_1_113BC
        void proc_down();               // fn_1_114CC
        void proc_fall();               // fn_1_11694
        void proc_float();              // fn_1_117EC
        void proc_end_a();              // fn_1_11998
        void proc_end_b();              // fn_1_119E8

    private:
        int m_cmd;                     // 0x48
        HuVecF m_pos;                   // 0x4C
        HuVecF m_vel;                   // 0x58
        float m_baseY;                  // 0x64
        float m_phase;                  // 0x68
        float m_amp;                    // 0x6C
        float m_rotY;                   // 0x70
        float m_rotX;                   // 0x74
        CAutoPtr<CModel> m_sunModel;    // 0x78
        CAutoPtr<CModel> m_sunModelB;   // 0x7C
        HU3DMOTID m_sunMot;             // 0x80
        float m_sunY;                   // 0x84
        char *m_hook;                   // 0x88
        int m_comWait;                  // 0x8C
    };

    // Players of the other group (3 players, MgPlayer based)
    class CPlayerTeam : public CPlayer {
    public:
        CPlayerTeam(int no, const HuVecF &pos); // fn_1_12530
        ~CPlayerTeam();                 // fn_1_1289C

        friend class CPlayer;
        bool isOut() { return m_out != 0; }
        u8 isHit();                     // fn_1_13A10 (the actor stands on the ground)
        void restore();                 // fn_1_137D0 (unused)

    protected:
        virtual void proc_init();       // fn_1_12A1C
        virtual void proc_start();      // fn_1_12A44
        virtual void proc_game();       // fn_1_12AE4
        virtual void proc_close();      // fn_1_13550
        virtual void proc_finish();     // fn_1_1370C
        virtual void updateModel();     // fn_1_1384C

    private:
        void createMotions();           // fn_1_13BBC
        void knockOut();                // fn_1_13698
        void startFly();                // fn_1_130D0
        void checkLand();               // fn_1_13CE8
        void updatePad();               // fn_1_13DCC
        void proc_move();               // fn_1_12B68
        void proc_check();              // fn_1_12EB0
        void proc_fly();                // fn_1_133F8
        void proc_spin();               // fn_1_133FC
        void proc_com();                // fn_1_13E18 (computer control)
        bool getNearBubble(HuVecF *out, float range); // fn_1_144D4
        bool moveToward(HuVecF *target, float speed); // fn_1_14708

    public:
        u8 m_out;                       // 0x44
        HuVecF m_startPos;              // 0x48
        int m_hitWait;                  // 0x54
        HuVecF m_pos;                   // 0x58
        HuVecF m_vel;                   // 0x64
        float m_rotY;                   // 0x70
        float m_rotX;                   // 0x74
        MGPLAYER *m_mgPlayer;           // 0x78
        u8 m_landing;                   // 0x7C
        u8 m_flying;                    // 0x7D
        PlayerProc m_savedProc;         // 0x80
        int m_comWait;                  // 0x8C
        u8 m_stageReady;                // 0x90
        u8 m_hasHint;                   // 0x91
        HuVecF m_hint;                  // 0x94
        CComPad m_pad;                  // 0xA0
    };

    class CSun;
    class CBubbleMan;
    class CProminence;

    // Effect node (sun_fire.cpp). Layout: CLinkNode 0x0, CModel (hook model) 0x8, vptr 0xC, handle 0x10.
    // Subclasses live in fire.cpp and bubble.cpp.
    class CSunEffect : public CLinkNode<CSunEffect>, public CModel {
    public:
        CSunEffect();
        virtual ~CSunEffect();
        virtual void update() {}                 // vtable 0xC
        virtual void draw(Mtx *mtx) {}           // vtable 0x10
        virtual void terminate() = 0;            // vtable 0x14

        CHandle getHandle();                     // fn_1_E5C0
        static CSunEffect *GetPtr(CHandle handle); // fn_1_E5C8
        static void UpdateAll();                 // fn_1_E270
        static void Update(CSunEffect *effect);  // fn_1_E2A0
        static void DrawHook(HU3DMODEL *model, Mtx *mtx); // fn_1_E2D8
        static void TerminateAll();              // fn_1_E320
        static void Terminate(CSunEffect *effect); // fn_1_E350
        static void CloseAll();                  // fn_1_E384

    private:
        CHandle m_handle;                        // 0x10
    };

    // Owner of the sun fire effects: loads the two effect sprites and the handle manager
    class CSunFire : protected CGameObject, public CSingleton<CSunFire> {
    public:
        CSunFire(CHandleMan *handleMan);
        ~CSunFire();
        virtual void set_phase(int phase);
        virtual void on_update();

        static void LoadTex(int idx, int texMapId, int wrapS, int wrapT, int filter); // fn_1_E11C

        static CSunFire *GetInstance() { return CSingleton<CSunFire>::GetSingletonPtr(); }

    private:
        ANIMDATA *m_sprite[2];                   // 0x10
        CHandleMan *m_handleMan;                 // 0x18
    };

    // MSL std::vector<T> as compiled by the original (weak instantiations in fire.s), three levels, all with the
    // layout +0 capacity, +4 size, +8 data: CVecBase = __vector_deleter, CVecImp = __vector_imp, CArray = vector.
    // The member functions are defined (out of line, in the original's order) at the top of fire.cpp.
    template <class T>
    class CVecBase {
    public:
        unsigned long m_cap;   // 0x0
        unsigned long m_size;  // 0x4
        T *m_data;             // 0x8
        CVecBase()
        {
            m_cap = 0;
            m_size = 0;
            m_data = 0;
        }
        ~CVecBase();
        void clear();
    };

    template <class T>
    class CVecImp : public CVecBase<T> {
    public:
        CVecImp() {}
        ~CVecImp() {}
        void construct(unsigned long n, const T &val) { this->fill(n, val); }
        void init(unsigned long n, T val) { this->construct(n, val); }
        void fill(unsigned long n, const T &val);                 // vector(n, val)
        void copy(const T *first, const T *last);                 // vector(first, last)
        void assign(unsigned long n, const T &val);
        void assign(const T *first, const T *last);
        void insert(T *pos, unsigned long n, const T &val);
        T *erase(T *pos);

    private:
        static unsigned long amax() { return 0xFFFFFFFFUL / sizeof(T); }
        unsigned long max_size() const { return amax(); }
        void setCap(unsigned long n) { this->m_cap = n; }
    };

    template <class T>
    class CArray : public CVecImp<T> {
    public:
        CArray() {}
        CArray(unsigned long n, const T &val) { this->init(n, val); }
        CArray(const CArray &o)
        {
            CArray &src = (CArray &)o;
            this->copy(src.begin(), src.end());
        }
        ~CArray() {}
        unsigned long size() const { return this->m_size; }
        T &operator[](unsigned long idx)
        {
            T **pd = &this->m_data;
            return *(*pd + idx);
        }
        T *begin()
        {
            return this->m_data;
        }
        T *end()
        {
            T **pd = &this->m_data;
            return *pd + this->m_size;
        }
        void fill(unsigned long n, const T &val) { CVecImp<T>::fill(n, val); }
        void push_back(const T &val)
        {
            this->insert(this->end(), 1, val);
        }
    };

    // One wave of the heat-haze texture of the sun (12 bytes)
    struct CSunWave {
        float m_angle;  // 0x0
        float m_step;   // 0x4
        float m_amp;    // 0x8
        float advance();  // fn_1_614
    };

    // The sun model with a heat distortion (indirect texture) made of 0x400 sine waves. Size 0x84C.
    class CSun : public CModel, public CSingleton<CSun> {
    public:
        CSun();                       // fn_1_0
        ~CSun();                      // fn_1_360
        void update();                // fn_1_428
        void fn_460();                // fn_1_460 (stop rotating)
        void fn_474();                // fn_1_474 (shadow map object "sun01")
        static CSun *GetInstance() { return CSingleton<CSun>::GetSingletonPtr(); }

    private:
        void rotate();                // fn_1_4A4
        void updateTex();             // fn_1_510
        static void MatHook(HU3DDRAWOBJ *drawObj, HSFMATERIAL *material); // fn_1_628

    private:
        float m_angle;                // 0x4
        float m_speed;                // 0x8
        GXTexObj m_texObj;            // 0xC
        char m_pad[0x14];             // 0x2C
        u8 m_tex[0x800];              // 0x40 (32x32 IA8 offsets of the indirect texture)
        CArray<CSunWave> m_waves;     // 0x840
        char m_tail[0x14];            // 0x84C (never touched by the ctor; the stage allocates 0x860 bytes)
    };

    // Bubble spawner (bubble.cpp): keeps the free spawn points and the handles of the live bubbles
    class CBubbleMan : public CSingleton<CBubbleMan> {
    public:
        CBubbleMan();                 // fn_1_4950
        ~CBubbleMan();                // fn_1_4CF8
        void spawn();                 // fn_1_4E0C
        std::vector<unsigned int> &getHandles(); // fn_1_4EFC
    private:
        int m_count;                  // 0x0
        std::vector<HuVecF> m_spawnPos; // 0x4
        std::vector<unsigned int> m_handles; // 0x10
    };

    // A rising bubble (bubble.cpp). Size 0x4C.
    class CBubble : public CSunEffect {
    private:
        typedef void (CBubble::*BubbleProc)();

    public:
        CBubble(const HuVecF &pos, int delay);  // fn_1_4FE4
        ~CBubble();                             // fn_1_526C
        virtual void update();                  // fn_1_5354
        virtual void draw(Mtx *mtx);            // fn_1_5998
        virtual void terminate();               // fn_1_5748
        HuVecF *getPos(HuVecF *out);            // fn_1_4F88

    private:
        void respawn();                         // fn_1_52FC
        void proc_move();                       // fn_1_557C
        void updateLight();                     // fn_1_577C
        void proc_pop();                        // fn_1_5824
        u8 isHit();                             // fn_1_58DC
        void createPop(int frames);             // fn_1_58FC
        void drawSetup(Mtx *mtx);               // fn_1_5A04
        void drawModel();                       // fn_1_5CF8

    private:
        BubbleProc m_proc;                      // 0x14
        HU3DLIGHTID m_light;                    // 0x20
        CAutoPtr<CModel> m_model;               // 0x24
        MGACTOR *m_actor;                       // 0x28
        HuVecF m_pos;                           // 0x2C
        u8 m_dead;                              // 0x38
        u8 m_hit;                               // 0x39
        float m_scale;                          // 0x3C
        u8 m_alpha;                             // 0x40
        int m_wait;                             // 0x44
        int m_count;                            // 0x48
    };

    // One spark of the splash: a ring buffer of 8 trail points that moves with a randomly disturbed velocity (0x24 bytes)
    class CSplashParticle {
    public:
        CSplashParticle(const HuVecF &pos, const HuVecF &vel, float range); // fn_1_1BC0
        CSplashParticle(const CSplashParticle &o)
            : m_trail(o.m_trail)
            , m_vel(o.m_vel)
            , m_lifeMax(o.m_lifeMax)
            , m_life(o.m_life)
            , m_head(o.m_head)
        {
        }
        CSplashParticle &operator=(const CSplashParticle &o)
        {
            if (&m_trail != &o.m_trail) {
                CArray<HuVecF> &src = (CArray<HuVecF> &)o.m_trail;
                m_trail.assign(src.begin(), src.end());
            }
            m_vel = o.m_vel;
            m_lifeMax = o.m_lifeMax;
            m_life = o.m_life;
            m_head = o.m_head;
            return *this;
        }
        ~CSplashParticle() {}
        bool update();                // fn_1_1D30 (false when the spark is used up)
        void draw();                  // fn_1_24FC

    private:
        CArray<HuVecF> m_trail;       // 0x0
        HuVecF m_vel;                 // 0xC
        float m_lifeMax;              // 0x18
        float m_life;                 // 0x1C
        unsigned long m_head;         // 0x20
    };

    // Spray of sparks (fire.cpp). Size 0x20
    class CSplash : public CSunEffect {
    public:
        CSplash(const HuVecF &pos, float range, float life, int num); // fn_1_17E8
        virtual ~CSplash();           // fn_1_1B38
        virtual void update();        // fn_1_1FE4
        virtual void draw(Mtx *mtx);  // fn_1_232C
        virtual void terminate() {}   // fn_1_26A4

    private:
        CArray<CSplashParticle> m_particles; // 0x14
    };

    // One animated quad (flame sprite) of the prominence model (16 bytes)
    struct CFlameQuad {
        int m_kind;     // 0x0: 0 = "fire01", 1 = "prominence"
        int m_frames;   // 0x4: last frame of the animation
        int m_frame;    // 0x8
        int m_wait;     // 0xC
        CFlameQuad() {}
        CFlameQuad(int kind);         // fn_1_B88
        CFlameQuad(const CFlameQuad &o); // fn_1_C2C
        void update();                // fn_1_C50
        void getUV(float *u0, float *v0, float *u1, float *v1); // fn_1_D50
    };

    // Sun prominences: animated sprites on the quads of the model 0x500004
    class CProminence : public CSunEffect {
    public:
        CProminence();                // fn_1_824
        virtual ~CProminence();       // fn_1_A10
        virtual void update();        // fn_1_F84
        virtual void draw(Mtx *mtx);  // fn_1_10C8
        virtual void terminate() {}   // fn_1_26A4

    private:
        void createQuads(int kind);   // fn_1_AB0
        void drawPart(int kind, Mtx *mtx, Mtx *inv, CFlameQuad **it); // fn_1_12C0

    private:
        CAutoPtr<CModel> m_model;     // 0x14
        float m_rot;                  // 0x18
        CArray<CFlameQuad> m_quads;   // 0x1C
    };

    // The stage: the sun, the stack of blocks that fall away and the shadow camera.
    class CStage : protected CGameObject, public CSingleton<CStage> {
    public:
        CStage();
        ~CStage();
        virtual void set_phase(int phase);
        virtual void on_update();
        bool isReady();               // fn_1_F194
        float getHeight();            // fn_1_F1B8
        int getWaitCount();           // fn_1_F1F8
        void dropBlock(HuVecF *srcPos); // fn_1_EF38 (srcPos is only used for the sound pan)

    private:
        void createBlocks();          // fn_1_EE24
        void updateFall();            // fn_1_F34C
        void updateRotate();          // fn_1_F4E0

    private:
        CAutoPtr<CSun> m_sun;         // 0x10
        CAutoPtr<CModel> m_mdlA;      // 0x14
        CAutoPtr<CModel> m_mdlB;      // 0x18
        CAutoPtr<CModel> m_mdlC;      // 0x1C
        CAutoPtr<CModel> m_block[2];  // 0x20
        CAutoPtr<CBubbleMan> m_bubbleMan; // 0x28
        s16 m_2C;                     // 0x2C
        int m_seNo;                   // 0x30
        int m_startCount;             // 0x34
        int m_waitCount;              // 0x38
        int m_blockIdx;               // 0x3C
        float m_fall;                 // 0x40
        float m_rot;                  // 0x44
    };

    class CCameraObj : protected CGameObject, public CSingleton<CCameraObj> {
    private:
        typedef void (CCameraObj::*CameraProc)();

    public:
        CCameraObj();
        ~CCameraObj();

        virtual void set_phase(int phase);
        virtual void on_update();

        void proc_motion();           // fn_1_D654
        void proc_write();            // fn_1_D6E8
        void setFocusDown(float dy);  // fn_1_D718
        void proc_lerp();             // fn_1_D798
        void startStageView();        // fn_1_D7F4
        void startPlayerView();       // fn_1_D980
        void proc_ease();             // fn_1_DB5C
        void createMotion();          // fn_1_DCC0
        void killMotion();            // fn_1_DD24
        void debugUpdate();           // fn_1_DD5C

    private:
        void setProc(CameraProc proc)
        {
            m_proc = proc;
        }

    private:
        CCamera m_camera;       // 0x10
        CameraProc m_proc;      // 0x34
        s16 m_motionMdl;        // 0x40
        int m_maxTime;          // 0x44
        int m_timer;            // 0x48
        CCameraView m_viewCur;  // 0x4C
        CCameraView m_viewTo;   // 0x68
        bool m_dbgOn;           // 0x84
        bool m_dbgFree;         // 0x85
        CCamera m_debugCam;     // 0x88
    };

    class CGameMaster : public CMinigameCore, public CSubThread {
    public:
        CGameMaster();
        ~CGameMaster();

        virtual void on_setup(OMOBJMAN *objMan);
        virtual void on_update();
        virtual void on_close();
        virtual bool isTimeUp();      // fn_1_D094
        virtual void thread_exec(u32 code);

    private:
        bool checkEnd();              // fn_1_CF6C

    private:
        CTimer m_timer;               // 0x358
        CHandleMan m_handleMan;       // 0x35C
    };
};

#endif

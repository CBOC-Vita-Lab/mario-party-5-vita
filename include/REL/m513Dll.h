#ifndef M513DLL_H
#define M513DLL_H

// Minigame 513 (C++). Shared declarations for all units of m513Dll.
// TODO(shared header): this module uses the corrected copies of the mg_cpp singleton/gameobj
// headers from REL/m501 (the originals do not match the compiled code).

#include <dolphin/types.h>
#include <stddef.h> // size_t for mg_cpp's operator new declarations (minigame_core.h)
#include "game/hu3d.h"
#include "game/mg/timer.h"
extern "C" {
#include "game/sprite.h"
}
#include "REL/m501/m501_singleton.h"
#include "REL/m501/m501_gameobj.h"
#include "REL/mg_cpp/model.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/subthread.h"
#include "REL/mg_cpp/timer.h"
// TODO(shared header): CCamera::m_pos/m_up/m_target are private
#define private public
#include "REL/mg_cpp/camera.h"
#undef private

namespace m513 {

// Pad input (input.cpp)
struct CInputData {
    float x;  // 0x0
    float y;  // 0x4
    float mag; // 0x8
    u32 btn;  // 0xC
};

class CInput {
public:
    virtual ~CInput() {}
    virtual void readPad(CInputData &data) = 0;
    void read();
    const CInputData &getData() const { return m_data; }

public: // (public: the player reads the fields directly)
    CInputData m_data; // 0x4
    int m_level;       // 0x14 (CInputCom: difficulty level; unused otherwise)
};

class CInputMan : public CInput {
public:
    CInputMan(int index);
    virtual ~CInputMan() {}
    virtual void readPad(CInputData &data);

protected:
    int m_index; // 0x18
    int m_pad;   // 0x1C
};

class CInputCom : public CInput {
public:
    CInputCom(int index, int level);
    virtual ~CInputCom() {}
    virtual void readPad(CInputData &data);

protected:
    int m_index;    // 0x18
    float m_base;   // 0x1C
    float m_var;    // 0x20
    int m_counter;  // 0x24
};

// ---------------------------------------------------------------------------------------
// Torch particles (taimatsu.cpp)
class CTaimatsu : private CGameObject {
public:
    CTaimatsu(HuVecF *pos);
    ~CTaimatsu();
    virtual void set_phase(int phase);
    virtual void on_update();

    HU3DMODELID m_model;       // 0x10
    HU3DPARTICLE *m_particle;  // 0x14
    float m_time;              // 0x18
    int m_tick;                // 0x1C
    int m_count;               // 0x20
};

// ---------------------------------------------------------------------------------------
// Texture projection singleton (power_ind.cpp)
class CPowerInd : private CGameObject, public CSingleton<CPowerInd> {
public:
    CPowerInd();
    ~CPowerInd();
    virtual void set_phase(int phase);
    virtual void on_update();

    u8 m_unk10[0x20];          // 0x10
    GXTexObj m_texObj;         // 0x30
    u8 m_unk50[0x10];          // 0x50
    u8 m_image[0x96000] __attribute__((aligned(32))); // 0x60 (640x480 RGB565 copy)
    float m_scroll[3];         // 0x96060
    ANIMDATA *m_anim[32];      // 0x9606C
    ANIMDATA *m_anim_960EC;    // 0x960EC
    ANIMDATA *m_anim_960F0;    // 0x960F0
    ANIMDATA *m_anim_960F4;    // 0x960F4
    ANIMDATA *m_anim_960F8;    // 0x960F8
    ANIMDATA *getTorchAnim() { return m_anim_960F4; }
    ANIMDATA *getFlowerAnim() { return m_anim_960F8; }
    GXTexObj *getTexObj() { return &m_texObj; }
    ANIMDATA *getRingAnim() { return m_anim_960EC; }
    ANIMDATA *getRingFrame(int i) { return m_anim[i]; }
};

// ---------------------------------------------------------------------------------------
// Camera (camera.cpp)
class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    // PTMF targets (the original unnamed member functions fn_1_FF9C / fn_1_FFCC / fn_1_1008C)
    void proc_FF9C();
    void proc_FFCC();
    void proc_1008C();
    void setProc(CameraProc proc) { m_proc = proc; }
    using CGameObject::m_phaseBit;

    CCamera m_camera;      // 0x10
    CameraProc m_proc;     // 0x34
    HU3DMODELID m_motion;  // 0x40
    float m_angle;         // 0x44
    HuVecF m_toPos;        // 0x48
    HuVecF m_toTarget;     // 0x54
};

// ---------------------------------------------------------------------------------------
// Stage (stage.cpp)
class CStage : private CGameObject, public CSingleton<CStage> {
public:
    CStage();
    ~CStage();
    virtual void on_update();
    virtual void set_phase(int phase);

    CModel m_stageModel;   // 0x10
    CModel m_shadowModel;  // 0x12
    CModel m_cameraModel;  // 0x14
};

// Double precision vector types (misc.cpp)
struct Vec64 {
    double x;
    double y;
    double z;
};

struct Plane64 {
    Vec64 n;  // 0x0
    double d; // 0x18
};

// ---------------------------------------------------------------------------------------
// Score / timer display (score.cpp)
class CScore : private CGameObject, public CSingleton<CScore> {
public:
    CScore(u32 time, bool multi);
    ~CScore();
    virtual void set_phase(int phase);

    void init();               // fn_1_13430
    void initOnce();           // fn_1_13764
    void setupEsp(int i, int charNo, int x, int y); // fn_1_13AA4
    void startTimers();        // fn_1_13B98
    void stopTimers();         // fn_1_13C0C
    void stopTimer(int i);     // fn_1_13C78
    void startCount();         // fn_1_13CDC
    u8 isDone();            // fn_1_13D7C
    int getValue(int i);       // fn_1_13E34

    MGTIMER *m_timer;          // 0x10
    MGTIMER *m_timers[4];      // 0x14
    int m_time;                // 0x24
    u8 m_ready;                // 0x28
    bool m_multi;              // 0x29
    s16 m_esp[4];              // 0x2A
    s16 m_scoreWin[4];         // 0x32
};

// ---------------------------------------------------------------------------------------
// Helpers: auto_ptr, CASet (flower.cpp / game_master.cpp)
}; // namespace m513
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
public: // (public only for the inlined element accessors)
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
        ASSERT_FILE(sm_ptr != 0, "a_set.h", 0x2E);
        return sm_ptr;
    }
};

namespace m513 {

class CFlower;

// ---------------------------------------------------------------------------------------
// Flower petal burst (flower.cpp)
class CFlowerEff : private CGameObject {
public:
    CFlowerEff(HuVecF *pos);
    ~CFlowerEff();
    virtual void set_phase(int phase);

    void initParticle(HU3DPARTICLEDATA *data);  // fn_1_7B00
    void updateParticles(Mtx mtx);              // fn_1_7D8C

    HU3DMODELID m_model;       // 0x10
    HU3DPARTICLE *m_particle;  // 0x14
    u8 m_done;                 // 0x18
    HuVecF m_pos;              // 0x1C
};

class CFlower : public CLinkNode<CFlower> {
public:
    typedef void (CFlower::*FlowerProc)();

    CFlower(int id, HuVecF *pos, HuVecF *rot);
    ~CFlower();

    void resetAttr();                 // fn_1_8394
    void hideLeaf(int i);             // fn_1_8428
    void setLeafXForm(int i);         // fn_1_8490
    void findNullObjs();              // fn_1_8578
    void update(float step);          // fn_1_85F4
    void callProc();                  // fn_1_8E24
    void nullProc();                  // fn_1_8E6C
    float getTime() { return m_time; }
    u8 getState() { return m_state; }
    CModel *getLeaf(int idx) { return m_leaf[idx].m_ptr; }
    static HU3DMODELID getId(CModel *m) { return m->getMdlId(); }

    CModel m_model;                   // 0x8
    std::auto_ptr<CModel> m_leaf[2];  // 0xC
    float m_motEnd;                   // 0x14
    int m_unk18;                      // 0x18
    HuVecF m_pos;                     // 0x1C
    HuVecF m_rot;                     // 0x28
    u8 m_state;                       // 0x34
    int m_id;                         // 0x38
    int m_leafIdx;                    // 0x3C
    float m_time;                     // 0x40
    HSFOBJECT *m_null[2];             // 0x44
    FlowerProc m_proc;                // 0x4C
};

class CFlowerList : public CLinkList<CFlower>, public CASet<CFlowerList> {
public:
    CFlowerList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x15); sm_ptr = this; }
    ~CFlowerList() { while (!IsEmpty()) { delete Last(); } }
};

// ---------------------------------------------------------------------------------------
// Power effect (power_eff.cpp)
class CPowerEffBase : private CGameObject {
public:
    CPowerEffBase();
    ~CPowerEffBase();

    void start(HuVecF *pos);                     // fn_1_91A8
    void stop();                                 // fn_1_9240
    virtual void set_phase(int phase);
    void initParticle(HU3DPARTICLEDATA *data);   // fn_1_92B4
    void updateParticles(Mtx mtx);               // fn_1_94E4
    void setPos(HuVecF *pos);                    // fn_1_9824
    void setPos2(HuVecF *pos);                   // fn_1_9840

    HU3DMODELID m_model;       // 0x10
    HU3DPARTICLE *m_particle;  // 0x14
    HuVecF m_pos;              // 0x18
    HuVecF m_pos2;             // 0x24
    u8 m_active;               // 0x30
};

class CPowerEff : private CGameObject {
public:
    CPowerEff();
    ~CPowerEff();

    void start(HuVecF *from, HuVecF *to, float wait);  // fn_1_9FE4
    virtual void set_phase(int phase);
    virtual void on_update();
    void render(Mtx mtx);                              // fn_1_A528

    HuVecF m_pos;                              // 0x10
    HuVecF m_target;                           // 0x1C
    HU3DMODELID m_model;                       // 0x28
    u8 m_color[4];                             // 0x2A (r, g, b, a)
    float m_time;                              // 0x30
    int m_state;                               // 0x34
    float m_wait;                              // 0x38
    std::auto_ptr<CPowerEffBase> m_base;       // 0x3C
    int m_frame;                               // 0x40
    float m_scale;                             // 0x44
};

// ---------------------------------------------------------------------------------------
// Object lists / actors (game_master.cpp, heiho.cpp, kuribo.cpp, player.cpp)
class CHeiho;
class CKuribo;
class CPlayer;

// Motion id vector: MSL std::vector<s16> (layout: capacity, size, data). at/insert/reserve are
// defined in heiho.cpp (fn_1_E890 / fn_1_E908 / fn_1_ECB8).
class CVecS16Pod {
public:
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
    void clear() { m_size = 0; }
    u32 size() { return m_size; }
    u32 capacity() { return m_cap; }
    u32 max_size_imp()
    {
        u32 m = 0x7FFFFFFF;
        return m;
    }
    u32 max_size() { return max_size_imp(); }
    s16 *begin_()
    {
        s16 **pd = &m_data;
        return *pd;
    }
    s16 *end_()
    {
        s16 **pd = &m_data;
        return *pd + m_size;
    }
    s16 *at(u32 idx);
    void insert(s16 *pos, u32 n, const s16 &val);
    void reserve(u32 n);

    u32 m_cap;    // 0x0
    u32 m_size;   // 0x4
    s16 *m_data;  // 0x8
};

class CVecS16Imp : public CVecS16Pod {
public:
    ~CVecS16Imp() {}
};

class CVecS16 : public CVecS16Imp {
public:
    ~CVecS16() {}
};

// The player's motion vector uses the full MSL vector destructor (clear() + deallocate helpers,
// the two empty functions fn_1_BB6C / fn_1_BB70 in game_master.cpp). Same layout as CVecS16.
class CMotVecBase {
public:
    CMotVecBase()
    {
        m_cap = 0;
        m_size = 0;
        m_data = 0;
    }
    u32 m_cap;   // 0x0
    u32 m_size;  // 0x4
    s16 *m_data; // 0x8
};

// The empty helpers are template members so they are compiled lazily (first user calls them, later users inline them).
template <class T>
class CMotVecHelp : public CMotVecBase {
public:
    void fn_BB6C() {}  // empty MSL vector helpers (original: fn_1_BB6C / fn_1_BB70)
    void fn_BB70() {}
};

class CMotVecImp : public CMotVecHelp<s16> {
};

class CMotVec : public CMotVecImp {
public:
    ~CMotVec()
    {
        if (this != 0) {
            if (this != 0) {
                s16 *p;
                s16 **pd2;
                s16 **pd = &m_data;
                if (*pd) {
                    fn_BB70();
                    pd2 = &m_data;
                    p = *pd2;
                    fn_BB6C();
                    ::operator delete(p);
                }
            }
        }
    }
    void clear() { m_size = 0; }
    u32 size() { return m_size; }
    s16 *at(u32 idx) { return ((CVecS16Pod *)this)->at(idx); }
    void insert(s16 *pos, u32 n, const s16 &val) { ((CVecS16Pod *)this)->insert(pos, n, val); }
    void reserve(u32 n) { ((CVecS16Pod *)this)->reserve(n); }
};

class CHeihoMove : public CSingleton<CHeihoMove> {
public:
    CHeihoMove();
    ~CHeihoMove();
    bool getHook(int idx, HuVecF *pos, HuVecF *rot);  // fn_1_D934

    std::auto_ptr<CModel> m_model;  // 0x0
};

class CHeiho : public CLinkNode<CHeiho> {
public:
    typedef void (CHeiho::*HeihoProc)();
    CHeiho(int idx);
    void attachHook();         // fn_1_DF5C
    void detachHook();         // fn_1_E030
    void showFlower();         // fn_1_E084
    void nullProc();           // fn_1_E138
    void procMove();           // fn_1_E13C
    void update();             // fn_1_E5F0
    void loadMotion(int fileId);               // fn_1_E650
    void setMotion(int idx, u8 once, float shift);  // fn_1_E6D8
    void onHit();              // fn_1_E790
    int getIdx() { return m_idx; }
    ~CHeiho();

    CModel m_model;            // 0x8
    int m_motNo;               // 0xC
    CVecS16 m_motId;           // 0x10
    HuVecF m_pos;              // 0x1C
    float m_unk28;             // 0x28
    HuVecF m_rot;              // 0x2C
    int m_idx;                 // 0x38
    int m_state;               // 0x3C
    float m_time;              // 0x40
    HU3DMODELID m_hookModel;   // 0x44
    float m_unk48;             // 0x48
    int m_unk4C;               // 0x4C
    HeihoProc m_proc;          // 0x50
};

class CKuribo : public CLinkNode<CKuribo> {
public:
    typedef void (CKuribo::*KuriboProc)();
    CKuribo(HuVecF *pos, HuVecF *rot);
    void update();             // fn_1_FBA8
    ~CKuribo();
    void fn_FAE4();            // fn_1_FAE4
    void fn_FC08(int mode);    // fn_1_FC08
    void loadMotion(int fileId);                    // fn_1_F2AC
    void setMotion(int idx, u8 once, float shift);  // fn_1_F334
    void procStart();          // fn_1_F3EC (first wait, turn, then idle)
    void procIdle();           // fn_1_F698 (random idle motions)
    void procHold();           // fn_1_F9F0 (wait, then play motion 1, stay)

    CModel m_model;            // 0x8
    HuVecF m_pos;              // 0xC
    float m_unk18;             // 0x18
    HuVecF m_rot;              // 0x1C
    int m_motNo;               // 0x28
    int m_motNext;             // 0x2C (motion used by procIdle's first step)
    CVecS16 m_motId;           // 0x30
    int m_state;               // 0x3C
    float m_time;              // 0x40
    int m_dir;                 // 0x44
    float m_wait;              // 0x48
    int m_unk4C;               // 0x4C
    KuriboProc m_proc;         // 0x50
};

class CPlayer : public CLinkNode<CPlayer> {
public:
    typedef void (CPlayer::*PlayerProc)();
    CPlayer(int idx, bool multi);
    void loadMotion(unsigned int dataNum);                         // fn_1_12008
    void update();             // fn_1_12080
    void setMotion(int idx, u8 force, u8 once, float shift);       // fn_1_1212C
    void nullProc();           // fn_1_12204
    void procStart();          // fn_1_12208
    void procGame();           // fn_1_1220C
    void procInput();          // fn_1_122F8 (read pad, throw flower)
    void procFinish();         // fn_1_128AC (finished: face the camera)
    void procLose();           // fn_1_12B20 (did not finish)
    void procSettle();         // fn_1_12D94
    int fn_12E88();            // fn_1_12E88
    void fn_12E90(u8 win);     // fn_1_12E90
    void hitHeiho();           // fn_1_13080
    void fn_12FDC();           // fn_1_12FDC
    u8 fn_13050();             // fn_1_13050
    int getIdx() { return m_idx; }
    int getCharNo() { return m_charNo; }
    unsigned int getRecord() { return m_record; }

    HuVecF m_pos;              // 0x8
    float m_unk14;             // 0x14
    HuVecF m_rot;              // 0x18
    int m_state;               // 0x24
    PlayerProc m_proc;         // 0x28
    int m_charNo;              // 0x34
    int m_motNo;               // 0x38
    int m_idx;                 // 0x3C
    int m_unk40;               // 0x40
    float m_unk44;             // 0x44
    unsigned int m_record;     // 0x48
    float m_unk4C;             // 0x4C
    u8 m_unk50;                // 0x50
    bool m_unk51;              // 0x51 (multiplayer flag)
    std::auto_ptr<CPowerEff> m_eff[16];  // 0x54
    int m_unk94;               // 0x94
    CMotVec m_motId;           // 0x98
    std::auto_ptr<CModel> m_model;  // 0xA4
    std::auto_ptr<CInput> m_input;  // 0xA8
    std::auto_ptr<CFlower> m_flower; // 0xAC
};

class CPlayerList : public CLinkList<CPlayer>, public CASet<CPlayerList> {
public:
    CPlayerList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x15); sm_ptr = this; }
    ~CPlayerList() { while (!IsEmpty()) { delete Last(); } }
};

class CHeihoList : public CLinkList<CHeiho>, public CASet<CHeihoList> {
public:
    CHeihoList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x15); sm_ptr = this; }
    ~CHeihoList() { while (!IsEmpty()) { delete Last(); } }
};

class CKuriboList : public CLinkList<CKuribo>, public CASet<CKuriboList> {
public:
    CKuriboList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x15); sm_ptr = this; }
    ~CKuriboList() { while (!IsEmpty()) { delete Last(); } }
};

class CObjListHolder {
public:
    CObjListHolder() {}
    ~CObjListHolder() {}

    CPlayerList m_players;  // 0x0
    CFlowerList m_flowers;  // 0x8
    CHeihoList m_heihos;    // 0x10
    CKuriboList m_kuribos;  // 0x18
};

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_exec(u32 code);

    void fn_CA7C();            // loser voice
    bool fn_CB88();            // game end check
    void fn_CD44();            // kuribo states
    bool fn_CE9C();            // all players done
    void fn_CF4C();            // record
    void fn_D034();            // result
    void fn_D1AC();            // set player start vel (start)
    void fn_D27C();            // set player start vel (game)
    void fn_D34C();            // delete players
    void fn_D4C8();            // delete heiho
    void fn_D56C();            // delete kuribo
    void fn_D610();            // set winner states
    int getRecord() { return m_record; }

    std::auto_ptr<CObjListHolder> m_objs;     // 0x358
    std::auto_ptr<CHeihoMove> m_heihoMove;    // 0x35C
    int m_record;                             // 0x360
    bool m_multi;                             // 0x364
    int m_winner;                             // 0x368
    CTimer m_timer;                           // 0x36C
    u8 m_newRecord;                           // 0x370
};

//@@APPEND@@
}; // namespace m513

#endif

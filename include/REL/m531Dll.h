#ifndef M531DLL_H
#define M531DLL_H

// Mario Party 5 minigame m531, C++ module.
// The mg_cpp library part (camera, minigame core, om, timer) is in m531.cpp.
// Every class here is split as "non-virtual data base + virtual part", because the original places the
// vtable pointer after the data members (see the vptr offsets in the comments).

#include "REL/m501/m501_math.h"
#include <string.h>
#include <stdio.h>
#include "game/hu3d.h"
#include "game/sprite.h"
#include "game/data.h"
extern "C" {
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
}
#include "REL/mg_cpp/assert.h"
#include "REL/mg_cpp/minigame_core.h"
#include "REL/mg_cpp/timer.h"
#include "REL/mg_cpp/model.h"

// ---- audio.cpp: sound effects panned by the screen position of a world position
extern "C" int fn_1_CDF8(int seNo, HuVecF *pos); // plays the se
extern "C" void fn_1_D0C4(s16 charNo, HuVecF *pos); // pans the voice of a character
extern "C" void fn_1_D378(int se, HuVecF *pos); // pans a playing se

// ---- score_base.cpp: object-manager backed base (objman 0x0, obj 0x4, vptr 0x8)
struct CScoreBaseData {
    OMOBJMAN *m_objman; //0x0
    OMOBJ *m_obj; //0x4
};

class CScoreBase : public CScoreBaseData {
public:
    CScoreBase(OMOBJMAN *objman);
    virtual void on_update() {}
    virtual ~CScoreBase();
    static void ObjFunc(OMOBJ *obj);
};

// ---- stage.cpp: model + object (objman 0x0, model 0x4, obj 0x8, pos 0xC, rot 0x18, scale 0x24, vptr 0x30)
// model id holder: the conversion operator is inlined at every use (lha + extsh pattern)
class CModelRef {
public:
    CModelRef() {}
    CModelRef(HU3DMODELID id) { m_id = id; }
    operator HU3DMODELID() const { return m_id; }
    HU3DMODELID m_id;
};

struct CObj3DData {
    OMOBJMAN *m_objman; //0x0
    s16 m_model; //0x4
    OMOBJ *m_obj; //0x8
    HuVecF m_pos; //0xC
    HuVecF m_rot; //0x18
    HuVecF m_scale; //0x24
};

class CObj3D : public CObj3DData {
public:
    CObj3D(OMOBJMAN *objman, int dataNum, s16 layer, s16 prio, u16 camera);
    virtual void on_update() {}
    virtual ~CObj3D();
    void setShadow();
    s16 getModel() { return (int)m_model; }
    static void ObjFunc(OMOBJ *obj);
};

// ---- effect.cpp: hook function effect (objman 0x0, obj 0x4, hook model 0x8, vptr 0xC)
struct CHookEffectData {
    OMOBJMAN *m_objman; //0x0
    OMOBJ *m_obj; //0x4
    s16 m_hook; //0x8
};

class CHookEffect : public CHookEffectData {
public:
    CHookEffect(OMOBJMAN *objman, s16 layer, s16 prio, u16 camera);
    virtual void on_update() {}
    virtual void on_draw(Mtx *mtx) {}
    virtual ~CHookEffect();
    void setCamera(u16 camera);
    void show();
    void hide();
    static void ObjFunc(OMOBJ *obj);
    static void HookFunc(HU3DMODEL *model, Mtx *mtx);
};

// ---- effect.cpp: particle effect (anim 0x0, model 0x4, particle 0x8, vptr 0xC)
struct CParticleEffectData {
    ANIMDATA *m_anim; //0x0
    s16 m_model; //0x4
    HU3DPARTICLE *m_particle; //0x8
};

class CParticleEffect : public CParticleEffectData {
public:
    CParticleEffect(int dataNum, int maxCnt, u16 camera);
    virtual ~CParticleEffect();
    virtual void on_draw(Mtx mtx) {}
    s16 getModel() { return (int)m_model; }
    void setCamera(u16 camera);
    void show();
    void hide();
    static void HookFunc(HU3DMODEL *model, HU3DPARTICLE *particle, Mtx mtx);
};

// ---- game_master.cpp / object_setup.cpp: base of the main flow class (phase 0x20, obj 0x24, objman 0x28)
class CGameBase : public CMinigameCore {
public:
    CGameBase() : m_phase(0) {}
    virtual ~CGameBase();
    virtual void on_setup(OMOBJMAN *objman);
    virtual void on_phase0();
    virtual void on_phase1();
    virtual void on_phase2();
    virtual void on_phase3();
    virtual void on_phase4();
    virtual void on_phase5();
    virtual void on_phase6();
    void SetPhase(int phase);
    static void PhaseObj0(OMOBJ *obj);
    static void PhaseObj1(OMOBJ *obj);
    static void PhaseObj2(OMOBJ *obj);
    static void PhaseObj3(OMOBJ *obj);
    static void PhaseObj4(OMOBJ *obj);
    static void PhaseObj5(OMOBJ *obj);
    static void PhaseObj6(OMOBJ *obj);
public:
    int m_phase; //0x20
    OMOBJ *m_obj; //0x24
    OMOBJMAN *m_objman; //0x28
};

// ---- score.cpp: 2 two-digit sprite counters (size 0x28)
class CScore : public CScoreBase {
public:
    CScore(OMOBJMAN *objman);
    virtual void on_update();
    virtual ~CScore();
    void setValue(int idx, int value);
    void show();
    void hide();
public:
    s16 m_esp[2][3]; //0xC
    int m_unk18[2]; //0x18
    u8 m_stop; //0x20
    int m_tick; //0x24
};


// ---- object.cpp: models. All derive from CObj3D (vptr 0x30)
// CObjCloud: size 0x34, drifting cloud model
class CObjCloud : public CObj3D {
public:
    CObjCloud(OMOBJMAN *objman, HuVecF *pos);
    virtual void on_update();
    virtual ~CObjCloud();
};

// CObjGuru: size 0x38, animated model with hook model (hook model 0x34)
class CObjGuru : public CObj3D {
public:
    CObjGuru(OMOBJMAN *objman, int idx, int motIdx, HuVecF pos, HuVecF rot, u8 flag);
    virtual void on_update();
    virtual ~CObjGuru();
public:
    s16 m_hookModel; //0x34
};

// CObjStar: size 0x60, pops out when the player gets it
class CObjStar : public CObj3D {
public:
    CObjStar(OMOBJMAN *objman, int dataNum, int flag);
    virtual void on_update();
    virtual ~CObjStar();
    void applyXForm();
    void start();
    void updateState1();
    void updateState2();
public:
    int m_state; //0x34
    float m_scale3[3]; //0x38
    float m_savePos[3]; //0x44
    int m_tick; //0x50
    int m_flag; //0x54
    int m_phase; //0x58
    u8 m_sfx; //0x5C
};

// CEffect (polish.cpp, size 0x10): particle effect with a pos/rot, CObjMan: size 0x40
class CEffect : public CParticleEffect {
public:
    CEffect(int dataNum, int maxCnt, HuVecF pos, HuVecF rot);
    virtual ~CEffect();
    virtual void on_draw(Mtx mtx);
};
// ring of dust (polish.cpp)
class CDust : public CParticleEffect {
public:
    CDust(HuVecF pos);
    virtual ~CDust();
    virtual void on_draw(Mtx mtx);
};
// fading sparks (polish.cpp)
class CSpark : public CParticleEffect {
public:
    CSpark(int maxCnt, HuVecF pos, HuVecF rot);
    virtual ~CSpark();
    virtual void on_draw(Mtx mtx);
};
// twinkling particles in a box (polish.cpp, size 0x28)
class CSparkle : public CParticleEffect {
public:
    CSparkle(int maxCnt, HuVecF min, HuVecF max);
    virtual ~CSparkle();
    virtual void on_draw(Mtx mtx);
    void initParticle(HU3DPARTICLEDATA *p);
    void setMin(HuVecF *pos);
    void setMax(HuVecF *pos);
public:
    HuVecF m_min; //0x10
    HuVecF m_max; //0x1C
};
// red rectangle outline on the floor (polish.cpp, size 0x28)
class CRectLine : public CHookEffect {
public:
    CRectLine(OMOBJMAN *objman);
    virtual void on_update();
    virtual void on_draw(Mtx *mtx);
    virtual ~CRectLine();
public:
    HuVecF m_a; //0x10
    HuVecF m_b; //0x1C
};
class CObjMan {
public:
    CObjMan(OMOBJMAN *objman);
    ~CObjMan();
public:
    CObj3D *m_main; //0x0
    CObj3D *m_back; //0x4
    CEffect *m_effect; //0x8
    CObjCloud *m_cloud[8]; //0xC
    CObjGuru *m_guru[5]; //0x2C
};

// ---- clean_eff.cpp: dirt/polish field effect, one per side (size 0x144C0, vptr 0xC) and its manager (singleton, size 0x8)
// TODO(shared header): no std::vector<float> in the shared headers; layout +0 capacity, +4 size, +8 data
// (the original vector<float> is a 3 level class chain whose elements are copied as 4-byte words)
class CPodVecBase {
public:
    CPodVecBase() : m_cap(0), m_size(0), m_data(0) {}
    ~CPodVecBase()
    {
        unsigned long **pd = &m_data;
        unsigned long **pd2;
        if (*pd) {
            pd2 = &m_data;
            unsigned long *p = *pd2;
            delete p;
        }
    }
    unsigned long capacity() { return m_cap; }
    static unsigned long max_size1() { return 0x3FFFFFFFUL; } // 19 Dec review: asm is lis 0x4000; subi 1 (SIZE_MAX/4)
    unsigned long max_size() { return max_size1(); }
    unsigned long *begin_()
    {
        unsigned long **pd = &m_data;
        return *pd;
    }
    unsigned long *end_()
    {
        unsigned long **pd = &m_data;
        return *pd + m_size;
    }
    void resize(unsigned long n, const unsigned long &val); // fn_1_110C8
    unsigned long *erase(unsigned long *first, unsigned long *last); // fn_1_11178
    void insert(unsigned long *pos, unsigned long n, const unsigned long &val); // fn_1_11220
    unsigned long m_cap; //0x0
    unsigned long m_size; //0x4
    unsigned long *m_data; //0x8
};

class CPodVecImp : public CPodVecBase {
public:
    ~CPodVecImp() {}
};

class CPodVec : public CPodVecImp {
public:
    ~CPodVec() {}
    unsigned long size() { return m_size; }
    float *begin()
    {
        unsigned long **pd = &m_data;
        return (float *)*pd;
    }
};

class CClean : public CHookEffect {
public:
    CClean(OMOBJMAN *objman, float minX, float maxX, float minZ, float maxZ);
    virtual void on_update();
    virtual void on_draw(Mtx *mtx);
    virtual ~CClean();
    void initGrid(); // fn_1_E010
    void initDetail(); // fn_1_E31C
    void loadSprite(); // fn_1_E560
    void updateTexture(); // fn_1_E694
    int posToGrid(HuVecF *pos, int *gx, int *gy); // fn_1_E800
    void makeBrush(float radius); // fn_1_E9C8
    void paint(HuVecF *pos, float size, float amount); // fn_1_EE68
    void dirty(HuVecF *pos, float size); // fn_1_F624 (adds dirt)
    void wipe(HuVecF *pos, float size); // fn_1_F668 (removes dirt)
    void setCenter(HuVecF *pos); // fn_1_F6AC
    void setBlend(float val); // fn_1_F6D4
    float getRatio(); // fn_1_F744
    float getAreaRatio(HuVecF *a, HuVecF *b); // fn_1_F7BC
    void erode(); // fn_1_FDC8
    void updateUV(); // fn_1_100CC
    void seStart(); // fn_1_10294
    void seStop(); // fn_1_102E0
public:
    GXTexObj m_texObj0; //0x10
    GXTexObj m_texObj1; //0x30
    ANIMDATA *m_anim; //0x50
    float m_grid[128][128] __attribute__((aligned(32))); //0x60
    u8 m_tex0[0x4000] __attribute__((aligned(32))); //0x10060 (128x128 I8)
    u8 m_tex1[0x400] __attribute__((aligned(32))); //0x14060 (16x32 IA8)
    int m_total; //0x14460
    float m_level; //0x14464
    u8 m_dirty; //0x14468
    int m_count; //0x1446C
    float m_minX; //0x14470
    float m_maxX; //0x14474
    float m_minZ; //0x14478
    float m_maxZ; //0x1447C
    float m_centerX; //0x14480
    float m_centerY; //0x14484
    float m_centerZ; //0x14488
    float m_blend; //0x1448C
    CPodVec m_brush; //0x14490
    float m_brushR; //0x1449C
    int m_brushW; //0x144A0
    int m_brushH; //0x144A4
    float m_uvX; //0x144A8
    float m_uvY; //0x144AC
    int m_seNo; //0x144B0
    int m_seId; //0x144B4
    int m_phase; //0x144B8
    int m_tick; //0x144BC
};

// TODO(shared header): no std::auto_ptr in the shared headers; only the used part
template <typename T>
class CCleanPtr {
public:
    ~CCleanPtr() { delete m_ptr; }
    void reset(T *p)
    {
        if (m_ptr != p) {
            delete m_ptr;
            m_ptr = p;
        }
    }
    T *get() const { return m_ptr; }
    T *m_ptr;
};

class CCleanMan : public CSingleton<CCleanMan> {
public:
    CCleanMan(OMOBJMAN *objman);
    ~CCleanMan();
    int compare(u8 mode); // fn_1_DA00
    CClean *getObj(int idx); // fn_1_DAEC
public:
    CCleanPtr<CClean> m_clean0; //0x0
    CCleanPtr<CClean> m_clean1; //0x4
};

// ---- player_base.cpp: base of all characters (size 0xB4, vptr 0xB0)
struct CMotionInfo {
    u32 m_dataNum; //0x0
    u32 m_attr; //0x4
    float m_end; //0x8
};

struct CPlayerBaseData {
    OMOBJMAN *m_objman; //0x0
    s16 m_no; //0x4
    s16 m_charNo; //0x6
    s16 m_model; //0x8
    s16 m_mot[32]; //0xA
    s16 m_type; //0x4A
    s16 m_dif; //0x4C
    s8 m_padNo; //0x4E
    u32 m_curMot; //0x50
    u8 m_finished; //0x54
    u8 m_flag55; //0x55
    OMOBJ *m_obj; //0x58
    CMotionInfo *m_motTbl; //0x5C
    int m_motNum; //0x60
    float m_stickX; //0x64
    float m_stickY; //0x68
    float m_unk6C[6]; //0x6C
    HuVecF m_pos; //0x84
    HuVecF m_rot; //0x90
    HuVecF m_scale; //0x9C
    u32 m_reqMot; //0xA8
    int m_dataNum; //0xAC
};

class CPlayerBase : public CPlayerBaseData {
public:
    CPlayerBase(OMOBJMAN *objman, CMotionInfo *tbl, int count, s16 playerNo, u16 camera);
    CPlayerBase(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum, u16 camera);
    virtual void on_idle();
    virtual void on_play();
    virtual void on_finish();
    virtual void on_wait();
    virtual void on_pad();
    virtual void on_com() {}
    virtual void on_post() {}
    virtual ~CPlayerBase();
    virtual void startFinishObj();
    virtual void startPlayObj();
    void reset();
    void setReqMot(u32 mot);
    static void updateXForm(CPlayerBase *p);
    static void changeMotion(CPlayerBase *p, u32 mot);
    void finish(int result, int mot);
    static void ObjFunc0(OMOBJ *obj);
    static void ObjFunc1(OMOBJ *obj);
    static void ObjFunc2(OMOBJ *obj);
    static void ObjFunc3(OMOBJ *obj);
};

// player.cpp: model-only character (vptr 394), ctor lives in player_base.cpp
class CPlayerModel : public CPlayerBase {
public:
    CPlayerModel(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum);
    virtual void on_play();
    virtual ~CPlayerModel();
};

// player.cpp: the playable character (size 0x134, vptr 0xB0)
class CFlow;
class CPlayer : public CPlayerBase {
public:
    CPlayer(CFlow *flow, CClean *clean, CMotionInfo *tbl, int count, s16 playerNo, int idx);
    virtual void on_idle();
    virtual void on_play();
    virtual void on_finish();
    virtual void on_wait();
    virtual void on_pad();
    virtual void on_com();
    virtual void on_post();
    virtual ~CPlayer();
    virtual void startFinishObj();
    virtual void startPlayObj();
    void initHookModel(); // fn_1_9520
    void createDust(); // fn_1_95DC
    void pickTarget(); // fn_1_9FFC
    void pickOtherTarget(int col, int row); // fn_1_A2C8
    float getScore(); // fn_1_A568
    void steer(int dif); // fn_1_A714
    void clampArea(); // fn_1_ACF8
    void collide(); // fn_1_B0BC
public:
    float m_turnVel; //0xB4
    CFlow *m_flow; //0xB8
    CClean *m_clean; //0xBC
    CSparkle *m_sparkle; //0xC0
    s16 m_item; //0xC4 item hook model
    HuVecF m_front; //0xC8
    float m_timer; //0xD4
    u8 m_landed; //0xD8
    float m_fall; //0xDC
    int m_side; //0xE0
    float m_turnTarget; //0xE4
    int m_hitCnt; //0xE8
    u8 m_hit; //0xEC
    float m_thresh; //0xF0
    int m_idx; //0xF4
    u8 m_flagF8; //0xF8
    int m_se; //0xFC
    int m_tick; //0x100
    int m_dir; //0x104
    HuVecF m_cell; //0x108 (x = column, z = row)
    int m_turnAmt; //0x114
    float m_score; //0x118
    HuVecF m_aimPos; //0x11C
    HuVecF m_offset; //0x128
};

// player.cpp: the intro runner (size 0xC8, vptr 0xB0)
class CObjStar;
class CPlayerIntro : public CPlayerModel {
public:
    CPlayerIntro(OMOBJMAN *objman, CMotionInfo *tbl, int count, int dataNum);
    virtual void on_play();
    virtual ~CPlayerIntro();
public:
    int m_tick; //0xB4
    CObjStar *m_star[2]; //0xB8
    float m_vel; //0xC0
    u8 m_hit; //0xC4
};

// ---- flow.cpp: camera of the flow (size 0x4C, vptr 0x4C)
struct CFlowCameraData {
    OMOBJMAN *m_objman; //0x0
    HuVecF m_pos; //0x4
    HuVecF m_up; //0x10
    HuVecF m_target; //0x1C
    OMOBJ *m_obj; //0x28
    int m_tick; //0x2C
    HuVecF m_nextPos; //0x30
    HuVecF m_nextTarget; //0x3C
    float m_angle; //0x48
};

class CFlowCamera : public CFlowCameraData {
public:
    CFlowCamera(OMOBJMAN *objman);
    ~CFlowCamera();
    virtual void on_intro();
    virtual void on_follow();
    void calcAngle(); // fn_1_31F8
    static void ObjFunc0(OMOBJ *obj);
    static void ObjFunc1(OMOBJ *obj);
};

// ---- flow.cpp: the main minigame class (size 0x208)
class CObjMan;
class CPolish;
class CPlayerBase;

class CFlow : public CGameBase {
public:
    CFlow() : m_timer(0) {}
    virtual ~CFlow();
    virtual void on_close();
    virtual void on_phase0();
    virtual void on_phase1();
    virtual void on_phase2();
    virtual void on_phase3();
    virtual void on_phase4();
    virtual void on_phase5();
    virtual void on_phase6();
    float getScoreValue(int side, int col, int row); // fn_1_4B6C
    void setScoreValue(int side, int col, int row, float val); // fn_1_4BC0
public:
    CPlayer *m_player[4]; //0x2C
    CPlayerBase *m_intro; //0x3C
    CObjMan *m_objMan; //0x40
    CFlowCamera *m_camera; //0x44
    CCleanMan *m_cleanMan; //0x48
    CScore *m_score; //0x4C
    CTimer m_timer; //0x50
    float m_unk54[10][5]; //0x54 (side 0 score cells)
    float m_unk11C[10][5]; //0x11C (side 1 score cells)
    int m_tick; //0x1E4
    s16 m_mesStart; //0x1E8
    s16 m_unk1EA; //0x1EA
    s16 m_mesFinish; //0x1EC
    s16 m_mesResult; //0x1EE
    int m_mode; //0x1F0 (1 = ended by a full floor, 0 = time up)
    int m_step; //0x1F4
    int m_winner; //0x1F8 (-1 draw)
    float m_ratio[2]; //0x1FC
    int m_bgm; //0x204
};

#endif

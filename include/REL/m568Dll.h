#ifndef M568DLL_H
#define M568DLL_H

// Minigame 568 (C++). Shared declarations for all units of m568Dll.
// TODO(shared header): this module uses the corrected copies of the mg_cpp singleton/gameobj
// headers from REL/m501 (the originals do not match the compiled code).

#include <dolphin/types.h>
// The original .rodata has no sqrtf pool constants (0.5/3.0): block include/math.h's inline sqrt
// and declare the libm functions this module calls (math.cpp includes math.h itself: it inlines sqrt).
#ifndef _MATH_H
#define _MATH_H
extern "C" {
double sin(double);
double cos(double);
double atan2(double, double);
}
#endif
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
#include "REL/mg_cpp/sphere.h"
// TODO(shared header): CCamera::m_pos/m_up/m_target are private
#define private public
#include "REL/mg_cpp/camera.h"
#undef private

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

// "a_set.h": a list of objects whose single instance is reachable through a static pointer (sm_ptr)
// TODO(shared header): global namespace like the original (symbol CASet<...>::sm_ptr)
template <typename T>
class CASet {
public:
    static T *sm_ptr;
    static T *GetPtr()
    {
        ASSERT_FILE(sm_ptr != 0, "a_set.h", 0x3A);
        return sm_ptr;
    }
};

namespace m568 {

// math.cpp
struct Plane {
    HuVecF n; // 0x0
    float d;  // 0xC
};

// archive.cpp: a loaded data archive with a public-entry table
class CArchiveBase {
public:
    virtual void *find(const char *name) = 0;
};

class CArchive : public CArchiveBase {
public:
    CArchive(int dataNum);
    ~CArchive();
    int setup(void *data, int unused);
    void relocate();
    int GetPublicNum();
    void *getPublic(int idx);
    const char *getPublicName(int idx);
    void *findPublic(const char *name);
    virtual void *find(const char *name);

protected:
    u32 m_size;         // 0x4
    u32 m_relocSize;    // 0x8
    u32 m_relocNum;     // 0xC
    u32 m_publicNum;    // 0x10
    u32 m_nameSize;     // 0x14
    u8 m_b18;           // 0x18
    u8 m_b19;           // 0x19
    u8 m_b1A;           // 0x1A
    u8 m_b1B;           // 0x1B
    struct Pair {
        s32 v[2];
    } m_pair;           // 0x1C
    void *m_reloc;      // 0x24
    u32 *m_relocTable;  // 0x28
    struct Public {
        u32 offset;     // 0x0
        u32 nameOffset; // 0x4
    } *m_publicTable;   // 0x2C
    void *m_p30;        // 0x30
    char *m_names;      // 0x34
    u8 m_pad38[8];      // 0x38
    int m_one;          // 0x40
    void *m_src;        // 0x44
    void *m_data;       // 0x48
    u8 m_relocated;     // 0x4C
};

// heiho.cpp: the model set (body + three attached items) that stands at the end of the course
class CHeiho {
public:
    CHeiho();
#ifdef M568_HEIHO_CPP
    ~CHeiho(); // heiho.cpp holds the out-of-line copy (fn_1_9C74); other units inline it (the auto_ptr dtor)
#else
    ~CHeiho() {}
#endif

    std::auto_ptr<CModel> m_body;  // 0x0
    std::auto_ptr<CModel> m_itemL; // 0x4
    std::auto_ptr<CModel> m_itemR; // 0x8
    std::auto_ptr<CModel> m_ski;   // 0xC (ski model; hooks onto the body)
};

void setModelShadow(HU3DMODELID id);

class CPlayer;
class CMarker;
class CStage;
class CCameraObj;
class CEffectMan;

// tube.cpp: a sliding body (a character on a tube, or the big solo tube itself) with simple physics
// effect.cpp: particle effects spawned by the tubes (0x10 bytes: link node + particle model)
class CDustFx : public CLinkNode<CDustFx> {
public:
    CDustFx(HuVecF *pos, float scale); // fn_1_C0A8
    ~CDustFx();                        // fn_1_C1CC
    HU3DMODELID m_model;               // 0x8
    int m_frame;                       // 0xC
};
class CBurstFx : public CLinkNode<CBurstFx> {
public:
    CBurstFx(HuVecF *pos); // fn_1_C5F8
    ~CBurstFx();           // fn_1_C720
    HU3DMODELID m_model;   // 0x8
    int m_frame;           // 0xC
};

void projectOnGravity(HuVecF *out, HuVecF *in); // fn_1_13A30 (tube.cpp)

class CTube : public CLinkNode<CTube> {
public:
    typedef void (CTube::*TubeProc)();

    CTube(int type, int charNo); // type 0: the big solo tube (1-vs-3), else one of the team tubes
    ~CTube();
    void setPos(HuVecF *pos);               // fn_1_12448
    HuVecF *getPos() { return &m_pos; }
    float distSq(HuVecF *p)
    {
        HuVecF *self = getPos();
        return VECSquareDistance(self, p);
    }
    void setProc(TubeProc proc) { m_proc = proc; }
    float getRadius() { return m_radius; }
    void addToForce(HuVecF *f) { PSVECAdd((Vec *)f, (Vec *)&m_force, (Vec *)&m_force); }
    HuVecF *getVel() { return &m_vel; }
    u8 isSolo() { return m_solo; }
    u8 isDead() { return m_dead; }
    void getQuat(Qtrn *dst);                // fn_1_1262C
    void addForce(HuVecF *f);               // fn_1_12650
    void applyWind();                       // fn_1_1268C
    void getLocal(HuVecF *out);             // fn_1_1284C (position as -1..1 in the visible area)
    void stopProc();                        // fn_1_1289C
    void updateGameProc();                  // fn_1_1290C
    void procRun();                         // fn_1_12D10
    void procRunEnd();                      // fn_1_12D84
    void setNormal(HuVecF *n);              // fn_1_12E80
    void slide(HuVecF *n);                  // fn_1_12F28
    void move();                            // fn_1_12FD8
    float bounce(HuVecF *n, HuVecF *v);     // fn_1_133FC
    void checkSides();                      // fn_1_134D4
    void addGravity();                      // fn_1_13634
    void addDrag(float k);                  // fn_1_136CC
    int probe(HuVecF *p);                   // fn_1_1375C
    void integrate();                       // fn_1_13994
    void clampSpeed(float max);             // fn_1_13A90
    void integrate2();                      // fn_1_13B54
    void updateMtx();                       // fn_1_13DE4
    void toWorld(HuVecF *out, HuVecF *in);  // fn_1_13ECC
    static void collide(CTube *a, CTube *b);       // fn_1_13F08
    static void hitMarker(CTube *t, CMarker *m);   // fn_1_140D8
    u8 takeEvent();                     // fn_1_14208
    void knockOut();                        // fn_1_14238
    void startRollSfx();                    // fn_1_143F4
    void stopRollSfx();                     // fn_1_14448

    bool m_solo;        // 0x8 (the big solo tube of the 1-vs-3 team split)
    int m_slot;         // 0xC (player order slot)
    HuVecF m_up;        // 0x10
    HuVecF m_upTarget;  // 0x1C
    Qtrn m_quat;        // 0x28
    Mtx m_mtx;          // 0x38
    TubeProc m_proc;    // 0x68
    HuVecF m_pos;       // 0x74
    float m_radius;     // 0x80
    HuVecF m_prevPos;   // 0x84
    HuVecF m_vel;       // 0x90
    HuVecF m_acc;       // 0x9C
    HuVecF m_force;     // 0xA8
    float m_mass;       // 0xB4
    bool m_dead;        // 0xB8
    int m_event;        // 0xBC
    int m_sfxRoll;      // 0xC0
    int m_sfxSolo;      // 0xC4
    HuVecF m_dir;       // 0xC8
    CModel m_model;     // 0xD4
};

class CTubeList : public CLinkList<CTube>, public CASet<CTubeList> {
public:
    CTubeList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x1D); sm_ptr = this; }
#ifdef TARGET_PC
    ~CTubeList() { while (!IsEmpty()) { delete Last(); } sm_ptr = NULL; }
#else
    ~CTubeList() { while (!IsEmpty()) { delete Last(); } }
#endif
};

#ifdef TARGET_PC
/* at the end the list deletes all tubes, and the players' own pointers deleted theirs a second time */
inline bool tubeAlive(CTube *tube)
{
    CTubeList *list = CASet<CTubeList>::sm_ptr;
    if (list == NULL) return false;
    for (CTube *t = list->Begin(); t != list->End(); t = t->next()) {
        if (t == tube) return true;
    }
    return false;
}
#endif

// octtree.cpp: octree over the stage triangles (data comes from the archive, pointers are relocated)
struct CBox {
    float min[3]; // 0x0
    float max[3]; // 0xC

    bool contains(float x, float y, float z);
};

struct COctNode {
    s32 triStart;       // 0x0 (index into the triangle index table)
    s32 triCount;       // 0x4
    CBox box;           // 0x8
    COctNode *child[8]; // 0x20 (index in the archive, pointer after fixOctTable; NULL if none)
};

void fixOctTable(COctNode *nodes, int count);
COctNode *findOctNode(COctNode *root, float x, float y, float z);

// stage.cpp: collision interface of the stage (second base of CStage)
class CStageHit {
public:
    virtual bool hit(HuVecF *out, HuVecF *a, HuVecF *b) = 0; // does the segment a->b hit the stage?
    virtual HuVecF *getHitNormal() = 0;                      // normal of the last hit triangle
    virtual void project(HuVecF *out, HuVecF *in) = 0;       // project a point onto the last hit plane
};

// One triangle of the collision mesh (stage archive "TriangleTable")
struct CTriangle {
    u16 v[3];  // 0x0 (vertex indices)
    u16 color; // 0x6 (debug draw colour index)
};

// state of one segment test against the triangles of an octree node
struct HitCtx {
    float t;        // 0x0 (distance of the end point behind the best plane; starts at 0)
    CTriangle *tri; // 0x4 (triangle hit, NULL if none)
    HuVecF *out;    // 0x8 (hit position is written here)
    HuVecF *a;      // 0xC (segment start)
    HuVecF *b;      // 0x10 (segment end)
};

// math.cpp functions used by the stage
extern "C" {
void fn_1_ED98(Quaternion *q, HuVecF *a, HuVecF *b);
void fn_1_F424(Plane *plane, HuVecF *a, HuVecF *b, HuVecF *c);
float fn_1_F4C4(Plane *plane, HuVecF *p);
void fn_1_F518(HuVecF *out, HuVecF *a, HuVecF *b, float d0, float d1);
int fn_1_F5EC(HuVecF *a, HuVecF *b, HuVecF *c, HuVecF *p, HuVecF *normal);
}

class CStage : public CGameObject, public CSingleton<CStage>, public CStageHit {
public:
    typedef void (CStage::*StageProc)();

    CStage();
    ~CStage();
    virtual void set_phase(int phase);
    virtual void on_update();
    virtual bool hit(HuVecF *out, HuVecF *a, HuVecF *b);
    virtual void project(HuVecF *out, HuVecF *in);
    virtual HuVecF *getHitNormal();

    void setProc(StageProc proc) { m_proc = proc; }
    void nullProc();                                                // fn_1_D68C
    void createItems(int kind, HuVecF *pos, int num);               // fn_1_D7DC
    void setupArchive();                                            // fn_1_D85C
    void updateShadow();                                            // fn_1_DB20
    float getScroll();                                              // fn_1_DEC0
    void drawTriangles(COctNode *node);                             // fn_1_DF80
    bool hitNode(HuVecF *out, HuVecF *a, HuVecF *b, COctNode *node);// fn_1_E468
    void hitTriangle(HitCtx *ctx, CTriangle *tri, HuVecF *v0, HuVecF *v1, HuVecF *v2); // fn_1_E584

    std::auto_ptr<CModel> m_stageModel; // 0x14
    std::auto_ptr<CModel> m_model2;     // 0x18
    std::auto_ptr<CModel> m_model3;     // 0x1C
    std::auto_ptr<CArchive> m_archive;  // 0x20
    std::auto_ptr<CHeiho> m_heiho;      // 0x24
    CTriangle *m_triTable;              // 0x28
    int m_triCount;                     // 0x2C
    HuVecF *m_vertexTable;              // 0x30
    int m_vertexCount;                  // 0x34
    COctNode *m_octTable;               // 0x38
    u16 *m_triIdxTable;                 // 0x3C
    int m_frame;                        // 0x40
    StageProc m_proc;                   // 0x44
    Plane m_hitPlane;                   // 0x50
};

void getGravityDir(HuVecF *out);                        // fn_1_CE20 (stage.cpp)
void getGravity(HuVecF *out, float scale);              // fn_1_CE54
void clampToStage(HuVecF *pos, float radius);           // fn_1_CED4
void toStageUnit(HuVecF *out, HuVecF *pos, float radius); // fn_1_D0A0: position -> -1..1 in the visible area
void setModelShadowMap(HU3DMODELID model);              // fn_1_D21C
bool snapToGround(HuVecF *pos);            // fn_1_D690 (stage.cpp)
void playSfxAt(HuVecF *pos, int sfxHandle); // fn_1_E7C8 (stage.cpp): pan/volume from the position

// A marker sphere in the course that shows a model and plays a sound when a tube passes it
class CMarkerList;
// CSphere with the constructor the original inlines into CMarker's member initialisers
struct CSphereInit : CSphere {
    CSphereInit(HuVecF *pos, float radius)
    {
        m_pos = *pos;
        m_radius = radius;
    }
};

class CMarker : public CLinkNode<CMarker> {
public:
    CMarker(int kind, HuVecF *pos);
    void hit(CTube *tube);
    HuVecF *getPos() { return &m_sphere.m_pos; }
    u8 isPlayed() { return m_played; }
    CSphere *getSphere() { return &m_sphere; }

    CSphereInit m_sphere; // 0x8 (pos), 0x14 (radius)
    CModel m_model;     // 0x18
    HuVecF m_normal;    // 0x1C (ground normal)
    bool m_played;      // 0x28
    int m_sfx;          // 0x2C
};

class CMarkerList : public CLinkList<CMarker>, public CASet<CMarkerList> {
public:
    CMarkerList() { ASSERT_FILE(sm_ptr == NULL, "a_set.h", 0x1D); sm_ptr = this; }
    ~CMarkerList() { while (!IsEmpty()) { delete Last(); } }
};

// input.cpp: controller of one player (human pad or one of two CPU brains)
struct CInputState {
    bool m_btnB;  // 0x0 (pad bit 0x200)
    bool m_btnA;  // 0x1 (pad bit 0x100)
    float m_stick; // 0x4 (-1..1, sideways)
};

class CInput {
public:
    virtual ~CInput();                                         // fn_1_632C (input.cpp)
    virtual void read(CInputState *out, CTube *tube) = 0;      // slot 3
    void poll(CTube *tube);                                    // fn_1_628C: clear state, then read()
    float getSkill() { return m_skill; }

    CInputState m_state; // 0x4
    float m_skill;       // 0xC ((difficulty + 1) * 0.25)
};

class CInputPad : public CInput { // 0x18 bytes: a human player's pad
public:
    CInputPad(int slot);                                       // fn_1_62F4
    ~CInputPad() {}                                            // fn_1_7EB0
    virtual void read(CInputState *out, CTube *tube);          // fn_1_6384
    int m_slot;  // 0x10
    int m_pad;   // 0x14
};

class CInputRunner : public CInput { // 0x10 bytes: CPU for a team tube
public:
    CInputRunner();                                            // fn_1_6428
    ~CInputRunner() {}                                         // fn_1_7E44
    virtual void read(CInputState *out, CTube *tube);          // fn_1_69E0
    bool avoidMarker(CInputState *out, CTube *tube);           // fn_1_6E94
    void evade(CInputState *out, CTube *tube, CTube *solo);    // fn_1_7110
    void dodge(CInputState *out, CTube *a, CTube *b);          // fn_1_7500 (unused)
};

class CInputChaser : public CInput { // 0x20 bytes: CPU for the solo tube
public:
    CInputChaser();                                            // fn_1_7658
    ~CInputChaser() {}                                         // fn_1_7DD8
    virtual void read(CInputState *out, CTube *tube);          // fn_1_76BC
    void resetTimers();                                        // fn_1_7830
    CTube *findTarget(HuVecF *pos);                            // fn_1_7998
    CTube *nearestTube(HuVecF *pos);                           // fn_1_7C84
    CTube *m_target; // 0x10
    int m_rot;       // 0x14
    int m_retarget;  // 0x18
    int m_nearest;   // 0x1C
};

} // namespace m568
// CPlayer, CPlayerList (player.cpp): defined in player.h, which is read here (it needs CInput/CTube above)
#include "REL/m568Dll/player.h"
namespace m568 {

// game_master.cpp: the three lists of the game (players at 0x0, tubes at 0x8, markers at 0x10)
class CObjListHolder {
public:
    ~CObjListHolder(); // fn_1_80E8 (defined out of line in game_master.cpp)
    CPlayerList m_players;
    CTubeList m_tubes;
    CMarkerList m_markers;
};

class CGameMaster : public CMinigameCore, public CSubThread {
public:
    CGameMaster();
    ~CGameMaster();
    virtual void on_setup(OMOBJMAN *objMan);
    virtual void on_update();
    virtual void on_close();
    virtual void thread_exec(u32 code);

    std::auto_ptr<CObjListHolder> m_objs; // 0x358
    int m_unk35C;                         // 0x35C (never written by the constructor)
};

// camera.cpp
class CCameraObj : private CGameObject, public CSingleton<CCameraObj> {
public:
    typedef void (CCameraObj::*CameraProc)();

    CCameraObj();
    ~CCameraObj();
    virtual void set_phase(int phase);
    virtual void on_update();

    void setFog(float t);                                      // fn_1_9FE8
    void getViewStart(HuVecF *pos, HuVecF *target);            // fn_1_A198
    void getViewEnd(HuVecF *pos, HuVecF *target);              // fn_1_A3F8
    void proc_A664();                                          // blend start view -> end view over 150 frames
    void proc_AE00();                                          // fixed end view
    void proc_B0D0();                                          // empty
    void debugView();                                          // fn_1_B0D4
    void startMoveTo(HuVecF *to, float z);                     // fn_1_B320
    void proc_B4A0();                                          // smoothstep view lerp over 90 frames
    void setProc(CameraProc proc) { m_proc = proc; }
    using CGameObject::m_phaseBit;

    CCamera m_camera;      // 0x10
    int m_frame;           // 0x34
    CameraProc m_proc;     // 0x38
    int m_unk44;           // 0x44
    int m_unk48;           // 0x48
    int m_pad4C[2];        // 0x4C
    CCameraView m_viewFrom; // 0x54
    CCameraView m_viewTo;   // 0x70
};

// effect.cpp
// NOTE(game_master worker): minimal declaration, enough for `new CEffectMan()` (size 0x18, singleton A10).
// The effect.cpp worker may extend/replace this (vtable data_430: fn_1_B840 dtor, B9E4, BA04).
class CEffectMan : private CGameObject, public CSingleton<CEffectMan> {
public:
    CEffectMan();            // fn_1_B668
    ~CEffectMan();           // fn_1_B840
    virtual void set_phase(int phase); // fn_1_B9E4
    virtual void on_update();          // fn_1_BA04

    HU3DMODELID m_model;     // 0x10
    int m_unk14;             // 0x14
};

//@@APPEND@@
}; // namespace m568

#endif

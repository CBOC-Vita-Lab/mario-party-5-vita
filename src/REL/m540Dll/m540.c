#define HU_ORIG_frandmod_noproto // the original calls frandmod() with an implicit int return
#include "game/audio.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "game/charman.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "math.h"
#include "humath.h"
#include "REL/m540Dll.h"

// sleeps for num ticks; returns from the calling state function when the camera mode changed
#define M540_SLEEP_MODECHG(type, tick) \
do { \
    int mode; \
    int i; \
    int num; \
    num = tick; \
    for (i = 0; i < num; i++) { \
        mode = ((type *)HuPrcCurrentGet()->property)->mode; \
        HuPrcVSleep(); \
        if (mode != ((type *)HuPrcCurrentGet()->property)->mode) { \
            return; \
        } \
    } \
} while (0)

// sleeps for num ticks; returns from the calling state function when the object's state changed
#define M540_PROP ((M540Base *)HuPrcCurrentGet()->property)
#define M540_WAIT(tick) \
do { \
    int i; \
    int num; \
    num = tick; \
    for (i = 0; i < num; i++) { \
        HuPrcVSleep(); \
        if (M540_PROP->prevState != M540_PROP->state) { \
            M540_PROP->prevState = M540_PROP->state; \
            return; \
        } \
        M540_PROP->prevState = M540_PROP->state; \
    } \
} while (0)

// camera variant: also refreshes the camera position every tick
#define M540_CAM_SLEEP() \
do { \
    int mode; \
    int i; \
    int num; \
    num = 1; \
    for (i = 0; i < num; i++) { \
        mode = ((M540Cam *)HuPrcCurrentGet()->property)->mode; \
        fn_1_1432C(HuPrcCurrentGet()->property); \
        HuPrcVSleep(); \
        if (mode != ((M540Cam *)HuPrcCurrentGet()->property)->mode) { \
            return; \
        } \
    } \
} while (0)

typedef void (*VoidFunc)(void);

// base object / camera / window library
M540Base *fn_1_12F80(int prio, u32 stackSize, int numFuncs, M540StateFunc *funcs);
void fn_1_130B4(M540Base *obj);
void fn_1_130F4(void);
void fn_1_1315C(void);
M540Obj *fn_1_13174(int prio, u32 stackSize, u32 dataNum, int numMotions, u32 *motions, int numFuncs, M540StateFunc *funcs);
void fn_1_133F8(M540Obj *obj);
void fn_1_13498(M540Obj *obj, float x, float y, float z);
void fn_1_134EC(M540Obj *obj, float *x, float *y, float *z);
void fn_1_1352C(M540Obj *obj, float x, float y, float z);
void fn_1_13580(M540Obj *obj, float *x, float *y, float *z);
void fn_1_135C0(M540Obj *obj, float x, float y, float z);
void fn_1_13614(M540Obj *obj, float *x, float *y, float *z);
void fn_1_13654(M540Obj *obj, float lvl);
float fn_1_13690(M540Obj *obj);
void fn_1_13698(M540Obj *obj);
void fn_1_136D4(M540Obj *obj);
int fn_1_13710(M540Obj *obj);
void fn_1_13718(M540Obj *obj, int time);
void fn_1_13774(M540Obj *obj, int loop);
void fn_1_137EC(M540Obj *obj);
int fn_1_13824(M540Obj *obj);
void fn_1_13874(M540Obj *obj, int motion, float start, float end, u32 attr);
int fn_1_138F0(M540Obj *obj);
void fn_1_138F8(M540Obj *obj, float speed);
void fn_1_13934(M540Obj *obj);
void fn_1_13964(M540Obj *obj);
void fn_1_13994(M540Obj *obj);
void fn_1_139C4(void);
void fn_1_139C8(M540Obj *obj, char *name, M540Obj *hookObj);
void fn_1_13A10(M540Obj *obj);
M540Player *fn_1_13A40(int prio, u32 stackSize, int playerNo, int numMotions, u32 *motions, int numFuncs, M540StateFunc *funcs, s16 model);
void fn_1_13D30(M540Obj *obj);
void fn_1_13DD0(M540Player *player, char *name);
M540Cam *fn_1_13E28(s16 cameraBit);
void fn_1_14018(M540Cam *cam);
void fn_1_14050(void);
void fn_1_140B4(M540Cam *cam);
void fn_1_1432C(M540Cam *cam);
void fn_1_1439C(M540Cam *cam);
void fn_1_143A8(M540Cam *cam);
void fn_1_1445C(M540Cam *cam);
void fn_1_14468(M540Cam *cam);
int fn_1_14530(M540Cam *cam);
void fn_1_14560(M540Cam *cam, HuVecF *center, HuVecF *rot, float *zoom, int speed);
void fn_1_149A4(M540Cam *cam);
void fn_1_14CB0(M540Cam *cam, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ);
void fn_1_14D10(M540Cam *cam, float fov, float near, float far, float aspect);
void fn_1_14D60(M540Cam *cam, float scissorX, float scissorY, float scissorW, float scissorH);
void fn_1_14DF4(M540Cam *cam);
void fn_1_15270(M540Cam *cam);
void fn_1_15274(int time, int wait);
void fn_1_152D0(int time, int wait);
void fn_1_1532C(int time);
void fn_1_153B8(int time);
float fn_1_15444(float a, float b, float t);
M540Win *fn_1_15548(int w, int h);
void fn_1_155F0(M540Win *win);
void fn_1_15630(void);
void fn_1_15644(M540Win *win, float x, float y);
void fn_1_1568C(M540Win *win, float *x, float *y);
void fn_1_156A0(M540Win *win, u32 mess);
void fn_1_156D8(M540Win *win);
void fn_1_15710(M540Win *win);
void fn_1_15748(M540Win *win, int color);
void fn_1_15784(M540Win *win, s16 speed);
void fn_1_157BC(M540Win *win);
void fn_1_157EC(M540Win *win);
void fn_1_1581C(M540Win *win);
void fn_1_1584C(M540Win *win, float x, float y);

typedef void (*M540CamFunc)(M540Cam *cam);

// lbl_1_data_0: camera mode table
M540CamFunc lbl_1_data_0[3] = {
    fn_1_14468,
    fn_1_149A4,
    fn_1_143A8,
};

// ORIGINAL: the position getter copies the float bits as words (inlined at its callers)
static inline void M540PosGetRaw(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *(u32 *)x = *(u32 *)&obj->pos.x;
    }
    if (y != NULL) {
        *(u32 *)y = *(u32 *)&obj->pos.y;
    }
    if (z != NULL) {
        *(u32 *)z = *(u32 *)&obj->pos.z;
    }
}

// plain float getters (inlined by the player class)
static inline void M540PosGetF(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *x = obj->pos.x;
    }
    if (y != NULL) {
        *y = obj->pos.y;
    }
    if (z != NULL) {
        *z = obj->pos.z;
    }
}

static inline void M540RotGetF(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *x = obj->rot.x;
    }
    if (y != NULL) {
        *y = obj->rot.y;
    }
    if (z != NULL) {
        *z = obj->rot.z;
    }
}

// game classes
void fn_1_5510(int idx);
void fn_1_5588(int idx);
void fn_1_FF14(float y, float z);
void fn_1_DF80(M540Obj *obj);
void fn_1_E430(M540Obj *obj);
void fn_1_E72C(M540Obj *obj);
void fn_1_E7E0(M540Obj *obj);
void fn_1_EA90(M540Obj *obj);
void fn_1_DECC(M540Obj *obj);
void fn_1_E37C(M540Obj *obj);
void fn_1_F9F8(M540Obj *obj, float x, float y, float z);
void fn_1_10190(M540Obj *obj, float x, float y, float z);
void fn_1_D61C(M540Base *base);
void fn_1_DB50(M540Base *base);
M540Obj *fn_1_DDF8(int type);
M540Obj *fn_1_E124(int type);
void fn_1_E294(M540Obj *obj, float x, float y, float z);
M540Obj *fn_1_E5F8(void);
M540Base *fn_1_EDE4(void);
void fn_1_EF30(M540Base *obj);
void fn_1_EFE4(M540Base *obj);
M540Obj *fn_1_F53C(int type);
void fn_1_F640(M540Obj *obj);
void fn_1_F750(M540Obj *obj);
M540Obj *fn_1_F860(void);
void fn_1_F924(M540Obj *obj);
void fn_1_FCB8(M540Obj *obj);
M540Obj *fn_1_10020(void);
void fn_1_100AC(M540Obj *obj);
int fn_1_103A0(void);
void fn_1_105C0(s16 model);
void fn_1_102F4(float x, float y, float z);
void fn_1_10404(void);
void fn_1_10508(void);
void fn_1_10614(void);
M540Obj *fn_1_7C40(int type);
void fn_1_7F9C(M540Obj *obj, int idx);
void fn_1_801C(M540Obj *obj);
void fn_1_8094(M540Obj *obj, float x, float y, float z);
void fn_1_82D0(M540Obj *obj);
void fn_1_8364(M540Obj *obj);
void fn_1_83A4(M540Obj *obj);
char *fn_1_8438(M540Obj *obj);
int fn_1_8468(M540Obj *obj);
void fn_1_8484(M540Obj *obj, int owner);
int fn_1_84A0(M540Obj *obj);
void fn_1_84BC(M540Obj *obj);
void fn_1_9008(M540Obj *obj, int a, int b);
void fn_1_103B0(s16 model);
void fn_1_104B4(s16 model);
void fn_1_84C8(void);
void fn_1_8570(M540Obj *obj);
void fn_1_857C(M540Obj *obj);
void fn_1_8B64(M540Obj *obj);
void fn_1_8B70(M540Obj *obj);
void fn_1_A190(M540Obj *obj);
void fn_1_AC14(M540Obj *obj);
int fn_1_B600(M540Obj *obj);
void fn_1_FCB8(M540Obj *obj);
void fn_1_9080(M540Obj *obj);
void fn_1_A070(M540Obj *obj);
void fn_1_A19C(M540Obj *obj);
void fn_1_AA24(M540Obj *obj);
void fn_1_AA30(M540Obj *obj);
void fn_1_2C74(void);
void fn_1_3D18(M540Obj *obj);
void fn_1_4334(void);
void fn_1_4C3C(void);
void fn_1_D09C(M540Obj *obj);
M540Obj *fn_1_61C4(void);
M540Obj *fn_1_6260(int type);
void fn_1_6360(M540Obj *obj);
void fn_1_636C(M540Obj *obj);
M540Obj *fn_1_6524(void);
void fn_1_6820(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_6920(HU3DMODEL *modelP, Mtx *mtx);
void fn_1_6C3C(void);
void fn_1_707C(M540Obj *obj, float x, float y, float z);
void fn_1_73D0(M540Obj *obj);
void fn_1_73DC(M540Obj *obj);
void fn_1_7484(M540Obj *obj);
void fn_1_7490(M540Obj *obj);
void fn_1_7660(M540Obj *obj);
void fn_1_766C(M540Obj *obj);
void fn_1_78DC(M540Obj *obj, int mode);
void fn_1_7A24(M540Obj *obj, int arg);
void fn_1_7A48(M540Obj *obj);
M540Obj *fn_1_CB34(M540Player *player);
s16 fn_1_BCD4(M540Obj *obj);
M540Player *fn_1_BCF0(int playerNo);
void fn_1_BE68(void);
void fn_1_BF4C(M540Obj *obj);
void fn_1_C800(M540Obj *obj);
void fn_1_CA30(M540Player *player);
void fn_1_C2CC(M540Obj *obj);
void fn_1_C8D8(M540Obj *obj, M540Obj *item);
void fn_1_CB5C(M540Obj *obj);
void fn_1_D0A8(M540Obj *obj);
M540Obj *fn_1_D1A0(void);
void fn_1_D280(M540Obj *obj);
void fn_1_D2E8(void);
void fn_1_D390(M540Obj *obj);
void fn_1_D3F8(void);
M540Base *fn_1_D4A0(void);
void fn_1_BE5C(M540Obj *obj);
void fn_1_BF10(M540Obj *obj, Vec *target, int frames);
void fn_1_C7DC(M540Obj *obj, int slot);
void fn_1_CB50(M540Obj *obj);

// item hook names (lbl_1_data_C .. lbl_1_data_38)
char lbl_1_data_C[] = "itemhook_A";
char lbl_1_data_17[] = "itemhook_B";
char lbl_1_data_22[] = "itemhook_C";
char lbl_1_data_2D[] = "itemhook_D";
char lbl_1_data_38[12] = "itemhook_E";
// lbl_1_data_44
char *lbl_1_data_44[5] = { lbl_1_data_C, lbl_1_data_17, lbl_1_data_22, lbl_1_data_2D, lbl_1_data_38 };
// lbl_1_data_58 .. lbl_1_data_6C: debug output formats
char lbl_1_data_58[7] = "[COM]\n";
char lbl_1_data_5F[13] = "<SELECT> %d\n";
char lbl_1_data_6C[16] = "<RANDOM> %d\n";
// lbl_1_data_7C: item select camera / light parameters (users not written yet)
float lbl_1_data_7C[7] = { 11344.47f, 36.9f, -162.28f, -10.0f, 0.0f, 0.0f, 740.7f };
// lbl_1_data_98: background state functions
M540StateFunc lbl_1_data_98[1] = { (M540StateFunc)fn_1_636C };
// lbl_1_data_9C: HUD state functions
M540StateFunc lbl_1_data_9C[4] = { (M540StateFunc)fn_1_73DC, (M540StateFunc)fn_1_7490, (M540StateFunc)fn_1_766C, (M540StateFunc)fn_1_7A48 };
// lbl_1_data_AC
GXColor lbl_1_data_AC = { 0x00, 0x00, 0x00, 0xFF };
// lbl_1_data_B0: selectable item state functions
M540StateFunc lbl_1_data_B0[6] = {
    (M540StateFunc)fn_1_84C8, (M540StateFunc)fn_1_857C, (M540StateFunc)fn_1_A19C,
    (M540StateFunc)fn_1_8B70, (M540StateFunc)fn_1_9080, (M540StateFunc)fn_1_AA30,
};
char lbl_1_data_C8[16] = "[RANK] %d st\n";
// lbl_1_data_D8: player state functions
M540StateFunc lbl_1_data_D8[8] = {
    (M540StateFunc)fn_1_BE68, (M540StateFunc)fn_1_BF4C, (M540StateFunc)fn_1_C800, (M540StateFunc)fn_1_CB5C,
    (M540StateFunc)fn_1_D0A8, (M540StateFunc)fn_1_CA30, (M540StateFunc)fn_1_D2E8, (M540StateFunc)fn_1_D3F8,
};

// later classes: state functions (lbl_1_data_F8 .. lbl_1_data_150)
void fn_1_DED8(void);
void fn_1_DF8C(M540Obj *obj);
void fn_1_E388(void);
void fn_1_E43C(M540Obj *obj);
void fn_1_E738(void);
void fn_1_E7EC(M540Obj *obj);
void fn_1_EA9C(M540Obj *obj);
void fn_1_EF3C(void);
void fn_1_EFF0(void);
void fn_1_F6A8(void);
void fn_1_F7B8(void);
void fn_1_F930(M540Obj *obj);
void fn_1_FA8C(M540Obj *obj);
void fn_1_FCC4(M540Obj *obj);
void fn_1_100B8(M540Obj *obj);
void fn_1_101EC(M540Obj *obj);

// lbl_1_data_F8
M540StateFunc lbl_1_data_F8[6] = { (M540StateFunc)fn_1_DED8, (M540StateFunc)fn_1_DF8C };
// lbl_1_data_110
M540StateFunc lbl_1_data_110[2] = { (M540StateFunc)fn_1_E388, (M540StateFunc)fn_1_E43C };
// lbl_1_data_118
M540StateFunc lbl_1_data_118[3] = { (M540StateFunc)fn_1_E738, (M540StateFunc)fn_1_E7EC, (M540StateFunc)fn_1_EA9C };
// lbl_1_data_124
char lbl_1_data_124[16] = "itemhook_sao";
// lbl_1_data_134
M540StateFunc lbl_1_data_134[2] = { (M540StateFunc)fn_1_EF3C, (M540StateFunc)fn_1_EFF0 };
// lbl_1_data_13C
M540StateFunc lbl_1_data_13C[2] = { (M540StateFunc)fn_1_F6A8, (M540StateFunc)fn_1_F7B8 };
// lbl_1_data_144
M540StateFunc lbl_1_data_144[3] = { (M540StateFunc)fn_1_F930, (M540StateFunc)fn_1_FA8C, (M540StateFunc)fn_1_FCC4 };
// lbl_1_data_150
M540StateFunc lbl_1_data_150[2] = { (M540StateFunc)fn_1_100B8, (M540StateFunc)fn_1_101EC };

static const float M540SelXTbl[5] = { 40.0f, 30.0f, 20.0f, 10.0f, 0.0f }; // lbl_1_rodata_90
static const float M540SelEffZTbl[5] = { -675.0f, -225.0f, 225.0f, 675.0f, 0.0f }; // lbl_1_rodata_A4
static const float M540SelEffYTbl[5] = { 450.0f, 200.0f, -50.0f, -300.0f, -1000.0f }; // lbl_1_rodata_B8
// lbl_1_rodata_CC: light position / direction used by fn_1_1D4, then unreferenced data
static const struct {
    Vec pos;
    Vec dir;
    s32 unk18;
    float unk1C[9];
} M540LightTbl = {
    { 0.0f, 1000.0f, 3000.0f },
    { 0.0f, 0.0f, -1000.0f },
    -1,
    { -13250.0f, 3000.0f, 3000.0f, 0.0f, 1.0f, 0.0f, -13250.0f, 0.0f, -1000.0f },
};
static const int M540SelSeTbl[5] = { 0x7FC, 0x7FE, 0x7FF, 0x800, 0x801 }; // lbl_1_rodata_10C
static const u32 M540SelHighModelTbl[5] = { 0x620068, 0x620061, 0x620062, 0x620069, 0x620063 }; // lbl_1_rodata_690
static const u32 M540SelModelTbl[5] = { 0x620016, 0x620025, 0x620034, 0x620043, 0x620052 }; // lbl_1_rodata_6A4
static const float M540SelYOfsTbl[5] = { -150.0f, -90.0f, -109.0f, -10.0f, -10.0f }; // lbl_1_rodata_6B8
static const Vec M540SelOffs0Tbl[5] = { // lbl_1_rodata_6CC
    { -380.0f, -180.0f, 0.0f }, { -220.0f, -100.0f, 0.0f }, { -190.0f, 0.0f, 0.0f },
    { -180.0f, 0.0f, 0.0f }, { -150.0f, 0.0f, 0.0f },
};
static const Vec M540SelOffsTbl[5] = { // lbl_1_rodata_708
    { -50.0f, -60.0f, 120.0f }, { -150.0f, 60.0f, 0.0f }, { -100.0f, -40.0f, 0.0f },
    { 100.0f, 0.0f, 0.0f }, { -160.0f, -0.0f, 0.0f },
};

// rodata tables
static const u32 M540BgModelTbl[3] = { 0x620002, 0x620003, 0x620004 }; // lbl_1_rodata_564
static const float M540BgOfsTbl[4] = { 0.0f, -2600.0f, 0.0f, 0.0f }; // lbl_1_rodata_570
static const u32 M540HudModelTbl[0x12] = { // lbl_1_rodata_590
    0x620008, 0x62000A, 0x620009, 0x620000, 0x620001, 0x620087, 0x620088, 0x620089, 0x62008A,
    0x62008B, 0x62008C, 0x62008D, 0x62008E, 0x62008F, 0x620090, 0x620090, 0x620090, 0x620090,
};
static const Vec M540HudQuadPos[4] = { // lbl_1_rodata_5E0
    { -593.5f, 356.0f, 0.0f },
    { 593.5f, 356.0f, 0.0f },
    { 593.5f, -356.0f, 0.0f },
    { -593.5f, -356.0f, 0.0f },
};
static const HuVec2f M540HudQuadUV[4] = { // lbl_1_rodata_610
    { 0.0f, 0.0f }, { 1.0f, 0.0f }, { 1.0f, 1.0f }, { 0.0f, 1.0f },
};
static const GXColor M540HudQuadColor = { 0x00, 0x00, 0x50, 0x10 }; // lbl_1_rodata_630

// dust particles / positional sound library
M540Part *fn_1_106C8(void);
void fn_1_107B4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx);
void fn_1_10814(M540Part *part);
void fn_1_10878(M540Part *part, HU3DMODEL *modelP, HU3DPARTICLE *pp, Mtx mtx);
void fn_1_1087C(M540Part *part);
void fn_1_10C28(M540Part *part, HU3DMODEL *modelP, HU3DPARTICLE *pp, Mtx mtx);
s32 fn_1_10E90(Vec pos, f32 size);
s16 fn_1_10F44(Vec pos);
s16 fn_1_110A8(Vec pos);
int fn_1_111B8(s32 id, Vec pos);

// lbl_1_data_158
void (*lbl_1_data_158[2])(M540Part *, HU3DMODEL *, HU3DPARTICLE *, Mtx) = { fn_1_10878, fn_1_10C28 };
f32 lbl_1_data_160 = 1000.0f;
f32 lbl_1_data_164 = 1500.0f;

// bss (offset order; types of untouched slots are placeholders until their users are written)
M540Part *lbl_1_bss_0[4];
int lbl_1_bss_10;
int lbl_1_bss_14;
s16 lbl_1_bss_18;
s16 lbl_1_bss_1A;
int lbl_1_bss_1C;
int lbl_1_bss_20[4];
int lbl_1_bss_30;
float lbl_1_bss_34;
float lbl_1_bss_38;
M540Base *lbl_1_bss_3C;
M540Obj *lbl_1_bss_40;
int lbl_1_bss_44;
int lbl_1_bss_48[5];
M540Obj *lbl_1_bss_5C;
M540Obj *lbl_1_bss_60[4];
M540Obj *lbl_1_bss_70[4];
M540Obj *lbl_1_bss_80[9];
M540Obj *lbl_1_bss_A4[8];
M540Base *lbl_1_bss_C4;
M540Obj *lbl_1_bss_C8;
M540Player *lbl_1_bss_CC[4];
M540Obj *lbl_1_bss_DC;
M540Obj *lbl_1_bss_E0[5];
M540Obj *lbl_1_bss_F4;
M540Obj *lbl_1_bss_F8[3];
M540Obj *lbl_1_bss_104;
M540Obj *lbl_1_bss_108[10];
M540Cam *lbl_1_bss_130;
M540Cam *lbl_1_bss_134;
M540Cam *lbl_1_bss_138;
Vec lbl_1_bss_13C;
float lbl_1_bss_148;
float lbl_1_bss_14C;
int lbl_1_bss_150[2];
float lbl_1_bss_158[2];
float lbl_1_bss_160[2];
float lbl_1_bss_168[2];
float lbl_1_bss_170[2];
float lbl_1_bss_178[2];
float lbl_1_bss_180;
float lbl_1_bss_184;
float lbl_1_bss_188;
float lbl_1_bss_18C;
int lbl_1_bss_190[2];
float lbl_1_bss_198[10];
float lbl_1_bss_1C0;
float lbl_1_bss_1C4;
int lbl_1_bss_1C8[2];
float lbl_1_bss_1D0[2];
float lbl_1_bss_1D8[2];
float lbl_1_bss_1E0[2];
float lbl_1_bss_1E8[2];
float lbl_1_bss_1F0[2];

extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_15C(void);
void fn_1_1D4(void);
void fn_1_FFC(void);
void fn_1_2C20(void);
void fn_1_2C48(void);
void fn_1_566C(void);
void fn_1_618C(void);

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    MGSEQ_PARAM param;
    OMOBJMAN *objman;

    objman = omInitObjMan(1, 0x2000);
    omGameSysInit(objman);
    HuWinInit(0);
    param.maxTime = 0;
    param.timerPos = 0;
    param.initHook = (MGSEQ_FUNC)fn_1_1D4;
    param.fadeInHook = (MGSEQ_FUNC)fn_1_FFC;
    param.startHook = (MGSEQ_FUNC)fn_1_2C20;
    param.mainHook = (MGSEQ_FUNC)fn_1_2C48;
    param.finishHook = (MGSEQ_FUNC)fn_1_566C;
    param.preWinnerHook = (MGSEQ_FUNC)fn_1_618C;
    param.winnerHook = NULL;
    param.fadeOutHook = NULL;
    param.closeHook = NULL;
    MgSeqCreate(&param);
}

void fn_1_15C(void)
{
    while (!omSysExitReq) {
        HuPrcVSleep();
    }
    HuAudFadeOut(1000);
    WipeCreate(2, 6, 60);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

// inlined by the original at its users (copies of fn_1_15548 .. fn_1_15784)
static inline M540Win *M540WinNew(int w, int h)
{
    M540Win *win;

    win = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Win), HU_MEMNUM_OVL);
    win->proc = HuPrcChildCreate(fn_1_15630, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    win->proc->property = win;
    win->win = HuWinExCreateFrame(0.0f, 0.0f, (s16)w, (s16)h, -1, 1);
    return win;
}

static inline void M540WinPos(M540Win *win, float x, float y)
{
    HuWinPosSet(win->win, win->x = x, win->y = y);
}

static inline void M540WinOn(M540Win *win)
{
    HuWinDispOn(win->win);
    win->visible = 1;
}

static inline void M540WinMes(M540Win *win, u32 mess)
{
    HuWinMesSet(win->win, mess);
}

static inline void M540WinKill(M540Win *win)
{
    HuWinKill(win->win);
    HuPrcKill(win->proc);
    HuMemDirectFree(win);
}

// the original inlined fn_1_13498 / fn_1_1352C (position / rotation setters) here
static inline void M540PosSet(M540Obj *obj, float x, float y, float z)
{
    Hu3DModelPosSet(obj->model, obj->pos.x = x, obj->pos.y = y, obj->pos.z = z);
}

static inline void M540RotSet(M540Obj *obj, float x, float y, float z)
{
    Hu3DModelRotSet(obj->model, obj->rot.x = x, obj->rot.y = y, obj->rot.z = z);
}

// the original inlined fn_1_13874 here (motion change)
static inline void M540MotShift(M540Obj *obj, int motion, float start, float end, u32 attr)
{
    obj->motion = motion;
    if (motion == -1) {
        Hu3DMotionSet(obj->model, -1);
        return;
    }
    Hu3DMotionShiftSet(obj->model, obj->motions[motion], start, end, attr);
}

// the original inlined fn_1_140B4 / fn_1_14560 (camera view setup) here
static inline void M540CamCalc(M540Cam *cam)
{
    M540CamView *view;
    int i;

    for (i = 0; i < 3; i++) {
        view = &cam->view[i];
        view->eye.x = view->center.x + (view->zoom * (HuSin(view->rot.y) * HuCos(view->rot.x)));
        view->eye.y = view->center.y + (view->zoom * (-HuSin(view->rot.x)));
        view->eye.z = view->center.z + (view->zoom * (HuCos(view->rot.y) * HuCos(view->rot.x)));
        view->up.x = HuSin(view->rot.y) * HuSin(view->rot.x);
        view->up.y = HuCos(view->rot.x);
        view->up.z = HuCos(view->rot.y) * HuSin(view->rot.x);
    }
}

static inline void M540CamMove(M540Cam *cam, HuVecF *center, HuVecF *rot, float *zoom, int speed)
{
    M540CamView *view = &cam->view[0];
    M540CamView *view2 = &cam->view[1];
    M540CamView *view3 = &cam->view[2];

    *view2 = *view;
    *view3 = *view;
    if (center != NULL) {
        view3->center = *center;
    }
    if (rot != NULL) {
        view3->rot = *rot;
    }
    if (zoom != NULL) {
        view3->zoom = *zoom;
    }
    M540CamCalc(cam);
    cam->moveSpeed = speed;
    if (speed > 0) {
        cam->mode = 1;
        return;
    }
    *view = *view3;
    cam->mode = 0;
}

// the original inlined the camera setters and the camera constructor (fn_1_14D10, fn_1_14CB0, fn_1_14D60, fn_1_13E28) here
static inline void M540CamPersp(M540Cam *cam, float fov, float near, float far, float aspect)
{
    Hu3DCameraPerspectiveSet(cam->cameraBit, fov, near, far, aspect);
}

static inline void M540CamViewport(M540Cam *cam, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ)
{
    Hu3DCameraViewportSet(cam->cameraBit, vpX, vpY, vpW, vpH, vpNearZ, vpFarZ);
}

static inline void M540CamScissor(M540Cam *cam, float scissorX, float scissorY, float scissorW, float scissorH)
{
    Hu3DCameraScissorSet(cam->cameraBit, scissorX, scissorY, scissorW, scissorH);
}

static inline M540Cam *M540CamNew(s16 cameraBit)
{
    M540Cam *cam;
    M540CamView *view;
    int i;

    cam = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Cam), HU_MEMNUM_OVL);
    cam->cameraBit = cameraBit;
    for (i = 0; i < 3; i++) {
        view = &cam->view[i];
        view->center.x = 0.0f;
        view->center.y = 0.0f;
        view->center.z = 0.0f;
        view->rot.x = 0.0f;
        view->rot.y = 0.0f;
        view->rot.z = 0.0f;
        view->zoom = 0.0f;
    }
    cam->proc = HuPrcChildCreate(fn_1_14050, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    cam->proc->property = cam;
    cam->debug = 0;
    Hu3DCameraCreate(cameraBit);
    M540CamPersp(cam, 30.0f, 10.0f, 8000.0f, 1.2f);
    M540CamViewport(cam, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    M540CamScissor(cam, 0.0f, 0.0f, 640.0f, 480.0f);
    cam->mode = 2;
    return cam;
}

// minigame setup: cameras, actors and the random item / player assignment
void fn_1_1D4(void)
{
    int order[4];
    int i;
    int r;
    int tmp;
    u32 start;
    int n;
    int j;

    HuSprExecLayerSet(0x40, 2);
    lbl_1_bss_18 = 4;
    lbl_1_bss_138 = M540CamNew(4);
    M540CamPersp(lbl_1_bss_138, 40.0f, 20.0f, 50000.0f, 1.2f);
    M540CamViewport(lbl_1_bss_138, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    M540CamScissor(lbl_1_bss_138, 0.0f, 0.0f, 640.0f, 480.0f);
    lbl_1_bss_134 = M540CamNew(1);
    M540CamPersp(lbl_1_bss_134, 40.0f, 20.0f, 50000.0f, 1.2f);
    M540CamViewport(lbl_1_bss_134, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f, 1.0f);
    M540CamScissor(lbl_1_bss_134, 0.0f, 0.0f, 320.0f, 240.0f);
    lbl_1_bss_130 = M540CamNew(2);
    M540CamPersp(lbl_1_bss_130, 40.0f, 20.0f, 50000.0f, 1.2f);
    M540CamViewport(lbl_1_bss_130, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    M540CamScissor(lbl_1_bss_130, 0.0f, 0.0f, 640.0f, 480.0f);
    lbl_1_bss_104 = fn_1_61C4();
    for (i = 0; i < 3; i++) {
        lbl_1_bss_F8[i] = fn_1_6260(i);
    }
    lbl_1_bss_C4 = fn_1_D4A0();
    for (i = 0; i < 4; i++) {
        lbl_1_bss_0[i] = fn_1_106C8();
    }
    for (i = 0; i < 5; i++) {
        lbl_1_bss_E0[i] = fn_1_7C40(i);
        fn_1_8484(lbl_1_bss_E0[i], 4);
    }
    for (i = 0; i < 4; i++) {
        n = i;
        r = frandmod(5);
        while (1) {
            if (fn_1_84A0(lbl_1_bss_E0[r]) == 4) {
                fn_1_8484(lbl_1_bss_E0[r], n);
                break;
            }
            r = (r + 1) % 5;
        }
    }
    start = frandmod(4);
    for (i = 0; i < 5; i++) {
        j = i;
        if (fn_1_84A0(lbl_1_bss_E0[j]) == 4) {
            fn_1_8484(lbl_1_bss_E0[j], start);
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_20[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        order[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        r = _CheckFlag(FLAG_BOARD_SAVEINIT) ? GwPlayer[i].rank : frandmod(4);
        while (1) {
            if (order[r] == -1) {
                break;
            }
            r = (r + 1) % 4;
        }
        order[r] = i;
    }
    tmp = order[0];
    order[0] = order[3];
    order[3] = tmp;
    tmp = order[1];
    order[1] = order[2];
    order[2] = tmp;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_CC[i] = fn_1_BCF0(order[i]);
    }
    lbl_1_bss_F4 = fn_1_6524();
    for (i = 0; i < 8; i++) {
        lbl_1_bss_A4[i] = fn_1_DDF8(i % 4);
    }
    lbl_1_bss_80[0] = fn_1_E124(0);
    lbl_1_bss_80[1] = fn_1_E124(0);
    lbl_1_bss_80[2] = fn_1_E124(0);
    lbl_1_bss_80[3] = fn_1_E124(0);
    lbl_1_bss_80[4] = fn_1_E124(1);
    lbl_1_bss_80[5] = fn_1_E124(1);
    lbl_1_bss_80[6] = fn_1_E124(1);
    lbl_1_bss_80[7] = fn_1_E124(1);
    lbl_1_bss_80[8] = fn_1_E124(1);
    lbl_1_bss_C8 = fn_1_D1A0();
    lbl_1_bss_5C = fn_1_E5F8();
    for (i = 0; i < 4; i++) {
        lbl_1_bss_60[i] = fn_1_10020();
    }
    lbl_1_bss_3C = fn_1_EDE4();
    for (i = 0; i < 10; i++) {
        lbl_1_bss_108[i] = fn_1_F53C(i % 2);
    }
    for (i = 0; i < 4; i++) {
        lbl_1_bss_70[i] = fn_1_F860();
    }
    lbl_1_bss_1A = Hu3DGLightCreate(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    Hu3DGLightColorSet(lbl_1_bss_1A, 0xFF, 0xFF, 0xFF, 0xFF);
    Hu3DGLightStaticSet(lbl_1_bss_1A, 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_1A);
    Hu3DGLightPosSetV(lbl_1_bss_1A, (Vec *)&M540LightTbl.pos, (Vec *)&M540LightTbl.dir);
    Hu3DShadowMultiCreate(40.0f, 30.0f, 10000.0f, 4);
    Hu3DShadowMultiTPLvlSet(0.5f, 4);
    lbl_1_bss_44 = 0;
    lbl_1_bss_40 = NULL;
    MgSeqModeNext();
}

// lbl_1_rodata_2A8: start view of the cameras (center, rotation, zoom)
static const struct {
    HuVecF center;
    HuVecF rot;
    float zoom;
} M540CamStartTbl = {
    { -13250.0f, 311.7f, -224.76f },
    { 0.0f, 0.0f, 0.0f },
    1935.0f,
};

// lbl_1_rodata_2C4: shadow camera (position, up, target)
static const HuVecF M540ShadowCamTbl[3] = {
    { -13250.0f, 3000.0f, 3000.0f },
    { 0.0f, 1.0f, 0.0f },
    { -13250.0f, 0.0f, -1000.0f },
};

// the original inlined fn_1_157EC (open an extended window) here
static inline void M540WinOpen(M540Win *win)
{
    HuWinExOpen(win->win);
}

// minigame setup: start camera, actor positions, intro window
void fn_1_FFC(void)
{
    M540Win *win;
    int i;

    M540CamMove(lbl_1_bss_138, (HuVecF *)&M540CamStartTbl.center, (HuVecF *)&M540CamStartTbl.rot, (float *)&M540CamStartTbl.zoom, 1);
    M540CamMove(lbl_1_bss_134, (HuVecF *)&M540CamStartTbl.center, (HuVecF *)&M540CamStartTbl.rot, (float *)&M540CamStartTbl.zoom, 1);
    M540CamMove(lbl_1_bss_130, (HuVecF *)&M540CamStartTbl.center, (HuVecF *)&M540CamStartTbl.rot, (float *)&M540CamStartTbl.zoom, 1);
    M540PosSet(lbl_1_bss_104, 0.0f, 0.0f, 0.0f);
    M540PosSet(lbl_1_bss_F8[0], -13250.0f, 0.0f, 0.0f);
    M540PosSet(lbl_1_bss_F8[1], -15850.0f, 0.0f, 0.0f);
    M540PosSet(lbl_1_bss_F8[2], -13250.0f, 0.0f, 0.0f);
    fn_1_707C(lbl_1_bss_F4, -13250.0f, 100.0f, -500.0f);
    fn_1_73D0(lbl_1_bss_F4);
    fn_1_78DC(lbl_1_bss_F4, 1);
    for (i = 0; i < 5; i++) {
        fn_1_8094(lbl_1_bss_E0[i], -20000.0f, 0.0f, 0.0f);
    }
    for (i = 0; i < 4; i++) {
        M540PosSet((M540Obj *)lbl_1_bss_CC[i], -12450.0f + 200.0f * i, 0.0f, 600.0f);
    }
    fn_1_D280(lbl_1_bss_C8);
    M540PosSet(lbl_1_bss_C8, -13750.0f, 0.0f, 200.0f);
    M540RotSet(lbl_1_bss_C8, 0.0f, 30.0f, 0.0f);
    M540PosSet(lbl_1_bss_A4[0], -12750.0f, 500.0f, -2000.0f);
    M540PosSet(lbl_1_bss_A4[1], -15250.0f, 400.0f, -2400.0f);
    M540PosSet(lbl_1_bss_A4[2], -16850.0f, 500.0f, -4000.0f);
    M540PosSet(lbl_1_bss_A4[3], -13250.0f, 400.0f, -3000.0f);
    M540PosSet(lbl_1_bss_A4[4], -17650.0f, 400.0f, -2000.0f);
    M540PosSet(lbl_1_bss_A4[5], -18250.0f, 500.0f, -2400.0f);
    M540PosSet(lbl_1_bss_A4[6], -19250.0f, 500.0f, -3000.0f);
    M540PosSet(lbl_1_bss_A4[7], -20250.0f, 400.0f, -4000.0f);
    for (i = 0; i < 8; i++) {
        fn_1_DF80(lbl_1_bss_A4[i]);
    }
    fn_1_E294(lbl_1_bss_80[0], 900.0f, -3640.0f, -6480.0f);
    fn_1_E294(lbl_1_bss_80[1], 5410.0f, -4360.0f, -11500.0f);
    fn_1_E294(lbl_1_bss_80[2], -6200.0f, -4080.0f, -9680.0f);
    fn_1_E294(lbl_1_bss_80[3], 11600.0f, -4880.0f, -15280.0f);
    fn_1_E294(lbl_1_bss_80[4], 4980.0f, -4090.0f, -9950.0f);
    fn_1_E294(lbl_1_bss_80[5], 2010.0f, -4670.0f, -14020.0f);
    fn_1_E294(lbl_1_bss_80[6], -2020.0f, -3790.0f, -7850.0f);
    fn_1_E294(lbl_1_bss_80[7], 7990.0f, -3550.0f, -6120.0f);
    fn_1_E294(lbl_1_bss_80[8], 8310.0f, -3760.0f, -7620.0f);
    for (i = 0; i < 9; i++) {
        fn_1_E430(lbl_1_bss_80[i]);
    }
    M540PosSet(lbl_1_bss_5C, -10150.0f, 300.0f, 0.0f);
    M540RotSet(lbl_1_bss_5C, 0.0f, -30.0f, 0.0f);
    fn_1_E72C(lbl_1_bss_5C);
    M540PosSet(lbl_1_bss_108[0], -12480.0f, 70.0f, -530.0f);
    M540PosSet(lbl_1_bss_108[1], -12360.0f, 70.0f, -530.0f);
    M540PosSet(lbl_1_bss_108[3], -12480.0f, 140.0f, -650.0f);
    M540PosSet(lbl_1_bss_108[4], -12360.0f, 140.0f, -650.0f);
    M540PosSet(lbl_1_bss_108[2], -12240.0f, 140.0f, -650.0f);
    for (i = 0; i <= 4; i++) {
        M540RotSet(lbl_1_bss_108[i], 0.0f, -30.0f, 0.0f);
    }
    M540PosSet(lbl_1_bss_108[5], -14020.0f, 70.0f, -530.0f);
    M540PosSet(lbl_1_bss_108[6], -14140.0f, 70.0f, -530.0f);
    M540PosSet(lbl_1_bss_108[8], -14020.0f, 140.0f, -650.0f);
    M540PosSet(lbl_1_bss_108[9], -14140.0f, 140.0f, -650.0f);
    M540PosSet(lbl_1_bss_108[7], -14260.0f, 140.0f, -650.0f);
    for (i = 5; i <= 9; i++) {
        M540RotSet(lbl_1_bss_108[i], 0.0f, 30.0f, 0.0f);
    }
    Hu3DShadowMultiPosSet((HuVecF *)&M540ShadowCamTbl[0], (HuVecF *)&M540ShadowCamTbl[1], (HuVecF *)&M540ShadowCamTbl[2], 4);
    HuAudFXPlay(0x807);
    lbl_1_bss_10 = HuAudFXPlay(0x397);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 60);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    fn_1_D390(lbl_1_bss_C8);
    win = M540WinNew(0x170, 0x50);
    M540WinPos(win, 102.0f, 360.0f);
    M540WinOn(win);
    M540WinOpen(win);
    HuWinMesColSet(win->win, 0);
    HuWinMesSpeedSet(win->win, 1);
    M540WinMes(win, 0x400000);
    HuAudFXPlayPan(0x2D4, 0x28);
    HuPrcSleep(0x59);
    HuWinMesWait(win->win);
    HuWinExClose(win->win);
    M540WinKill(win);
    fn_1_D280(lbl_1_bss_C8);
    HuAudFXStop(lbl_1_bss_10);
    lbl_1_bss_10 = HuAudFXPlay(0x398);
    for (i = 0; i < 10; i++) {
        fn_1_F750(lbl_1_bss_108[i]);
    }
    for (i = 0; i < 4; i++) {
        fn_1_C7DC((M540Obj *)lbl_1_bss_CC[i], i);
        HuPrcSleep(9);
    }
    HuPrcSleep(0x9F);
    HuAudFXStop(lbl_1_bss_10);
    lbl_1_bss_10 = HuAudFXPlay(0x397);
    for (i = 0; i < 10; i++) {
        fn_1_F640(lbl_1_bss_108[i]);
    }
    lbl_1_bss_14 = HuAudSStreamPlay(0x25);
    MgSeqModeNext();
}

void fn_1_2C20(void)
{
    HuPrcSleep(0xC7);
    MgSeqModeNext();
}

void fn_1_2C48(void)
{
    fn_1_2C74();
    fn_1_4334();
    fn_1_4C3C();
    MgSeqModeNext();
}

// lbl_1_rodata_3E0: swap chance (percent) of neighbouring entries in the item order
static const int M540OrderSwapTbl[4] = { 70, 60, 50, 40 };
// lbl_1_rodata_3F0: intro messages
static const u32 M540IntroMesTbl[3] = { 0x00400001, 0x00400011, 0x00400002 };
static const HuVecF M540IntroCenter = { -13250.0f, 400.0f, -972.0f }; // lbl_1_rodata_3FC
static const HuVecF M540IntroRot = { 0.0f, 0.0f, 0.0f }; // lbl_1_rodata_408
static const Vec M540PlrWalkTo = { -13250.0f, 0.0f, -200.0f }; // lbl_1_rodata_414
static const Vec M540PlrWalkTo2 = { -13250.0f, 0.0f, -220.0f }; // lbl_1_rodata_420
static const float M540IntroZoom = 2000.0f; // lbl_1_rodata_42C

// the original inlined fn_1_14530 (camera is still moving) here
static inline int M540CamBusy(M540Cam *cam)
{
    int ret;

    if (cam->mode != 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

// the original inlined a state check here (object is still busy)
static inline int M540ObjBusy(M540Obj *obj)
{
    int ret;

    if (obj->state != 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

// item presentation: players walk up, the item order is decided
void fn_1_2C74(void)
{
    M540Win *win;
    HuVecF saveCenter;
    HuVecF saveRot;
    float saveZoom;
    Vec pos;
    int flags[5];
    int i;
    int j;
    int k;
    int cnt;
    int r;
    int a;
    int b;
    int tmp;
    M540Obj *plr;
    u32 mess;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_48[i] = -1;
    }
    win = M540WinNew(0x170, 0x50);
    M540WinPos(win, 102.0f, 360.0f);
    M540WinOn(win);
    HuAudFXPlayPan(0x2D4, 0x28);
    fn_1_D390(lbl_1_bss_C8);
    for (i = 0; i < 3; i++) {
        M540WinOpen(win);
        HuWinMesColSet(win->win, 0);
        HuWinMesSpeedSet(win->win, 1);
        mess = M540IntroMesTbl[i];
        M540WinMes(win, mess);
        HuPrcSleep(0x59);
        HuWinMesWait(win->win);
        HuWinExClose(win->win);
    }
    fn_1_D280(lbl_1_bss_C8);
    saveCenter = lbl_1_bss_138->view[0].center;
    saveRot = lbl_1_bss_138->view[0].rot;
    saveZoom = lbl_1_bss_138->view[0].zoom;
    M540CamMove(lbl_1_bss_138, (HuVecF *)&M540IntroCenter, (HuVecF *)&M540IntroRot, (float *)&M540IntroZoom, 0x3C);
    while (M540CamBusy(lbl_1_bss_138)) {
        HuPrcSleep(0);
    }
    HuAudFXPlay(0x7FB);
    fn_1_7A24(lbl_1_bss_F4, 1);
    HuPrcSleep(0x1F);
    fn_1_D61C(lbl_1_bss_C4);
    fn_1_7A24(lbl_1_bss_F4, 0);
    for (i = 0; i < 4; i++) {
        plr = (M540Obj *)lbl_1_bss_CC[i];
        M540PosGetF(plr, &pos.x, &pos.y, &pos.z);
        fn_1_BF10(plr, (Vec *)&M540PlrWalkTo, 0x50);
        HuPrcSleep(0x4F);
        fn_1_BF10(plr, (Vec *)&M540PlrWalkTo2, 0xA);
        fn_1_3D18((M540Obj *)lbl_1_bss_CC[i]);
        pos.z += 30.0f;
        fn_1_BF10(plr, &pos, 0x44);
        for (j = 0; j < 10; j++) {
            fn_1_F640(lbl_1_bss_108[j]);
        }
        if (i < 3) {
            fn_1_D390(lbl_1_bss_C8);
            M540WinPos(win, 102.0f, 360.0f);
            M540WinOpen(win);
            HuWinMesColSet(win->win, 0);
            HuWinMesSpeedSet(win->win, 1);
            M540WinMes(win, 0x400003);
            HuAudFXPlayPan(0x2D4, 0x28);
            HuPrcSleep(0x3F);
            HuWinMesWait(win->win);
            HuWinExClose(win->win);
            fn_1_D280(lbl_1_bss_C8);
        } else {
            HuPrcSleep(0x4F);
        }
        pos.z -= 30.0f;
        fn_1_BF10(plr, &pos, 0xA);
    }
    for (i = 0; i < 5; i++) {
        flags[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        tmp = lbl_1_bss_48[i];
        if (tmp != -1) {
            flags[tmp] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (flags[i] != 0) {
            lbl_1_bss_DC = lbl_1_bss_E0[i];
            break;
        }
    }
    cnt = 0;
    for (k = 3; k >= 0; k--) {
        for (i = 0; i < 5; i++) {
            if (lbl_1_bss_E0[i] != lbl_1_bss_DC && k == fn_1_84A0(lbl_1_bss_E0[i])) {
                lbl_1_bss_20[cnt++] = i;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        r = frandmod(100);
        if (M540OrderSwapTbl[k] < r) {
            tmp = k + 1;
            a = lbl_1_bss_20[tmp];
            lbl_1_bss_20[tmp] = lbl_1_bss_20[k];
            lbl_1_bss_20[k] = a;
        }
    }
    r = frandmod(100);
    if (r < 10) {
        a = frandmod(4);
        do {
            b = frandmod(4);
        } while (b == a);
        tmp = lbl_1_bss_20[b];
        lbl_1_bss_20[b] = lbl_1_bss_20[a];
        lbl_1_bss_20[a] = tmp;
    }
    HuAudFXPlay(0x7FB);
    fn_1_7A24(lbl_1_bss_F4, 1);
    HuPrcSleep(0x1F);
    fn_1_DB50(lbl_1_bss_C4);
    fn_1_7A24(lbl_1_bss_F4, 0);
    M540CamMove(lbl_1_bss_138, &saveCenter, &saveRot, &saveZoom, 0x3C);
    while (M540CamBusy(lbl_1_bss_138)) {
        HuPrcSleep(0);
    }
    HuPrcSleep(9);
    fn_1_D390(lbl_1_bss_C8);
    M540WinOpen(win);
    HuWinMesColSet(win->win, 0);
    HuWinMesSpeedSet(win->win, 1);
    M540WinMes(win, 0x400004);
    HuAudFXPlayPan(0x2D4, 0x28);
    HuPrcSleep(0x59);
    HuWinMesWait(win->win);
    HuWinExClose(win->win);
    fn_1_D280(lbl_1_bss_C8);
    HuAudFXStop(lbl_1_bss_10);
    lbl_1_bss_10 = HuAudFXPlay(0x398);
    for (i = 0; i < 10; i++) {
        fn_1_F750(lbl_1_bss_108[i]);
    }
    HuAudSStreamFadeOut(lbl_1_bss_14, 0x3E8);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_WHITEFADE, 40);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuAudFXStop(lbl_1_bss_10);
    for (i = 0; i < 10; i++) {
        plr = lbl_1_bss_108[i];
        plr->visible = 0;
        Hu3DModelAttrSet(plr->model, HU3D_ATTR_DISPOFF);
    }
    M540WinKill(win);
}

// lbl_1_rodata_430: CPU item pick chances per difficulty (best choice, second best)
static const int M540ComPickTbl[4][2] = { { 10, 20 }, { 30, 20 }, { 60, 20 }, { 90, 10 } };

// item choice of one player (CPU or pad)
void fn_1_3D18(M540Obj *obj)
{
    M540Player *player = (M540Player *)obj;
    M540HudSprite *hs;
    s16 markSpr;
    s16 cursorSpr;
    MGTIMER *timer;
    int flags[5];
    int pad;
    int playerNo;
    int sel;
    int cur;
    int i;
    int j;
    int k;
    int dif;
    int pctA;
    int pctB;
    int rnd;
    int up;
    int down;
    int ok;
    int gt;
    int comOk;
    int padUp;
    int padDown;
    int padOk;

    pad = player->padNo;
    playerNo = player->playerNo;
    hs = (M540HudSprite *)lbl_1_bss_C4->ext;
    markSpr = hs->spr[player->charNo + 6];
    cursorSpr = hs->spr[5];
    for (i = 0; i < 5; i++) {
        flags[i] = 1;
    }
    for (i = 0; i < 4; i++) {
        cur = lbl_1_bss_48[i];
        if (cur != -1) {
            flags[cur] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        if (flags[i] != 0) {
            cur = i;
            break;
        }
    }
    if (player->isCom != 0) {
        OSReport("[COM]\n");
        dif = player->dif;
        pctA = M540ComPickTbl[dif][0];
        pctB = M540ComPickTbl[dif][1];
        rnd = frandmod(100);
        if (rnd < pctA + pctB) {
            sel = -1;
            for (k = 0; k < 4; k++) {
                for (j = 0; j < 5; j++) {
                    if (k == fn_1_84A0(lbl_1_bss_E0[j]) && flags[j] != 0) {
                        sel = j;
                        break;
                    }
                }
                if (sel != -1) {
                    break;
                }
            }
            OSReport("<SELECT> %d\n", sel);
        } else {
            sel = frandmod(5);
            while (1) {
                if (flags[sel] != 0) {
                    break;
                }
                sel = (sel + 1) % 5;
            }
            OSReport(lbl_1_data_6C, sel);
        }
    }
    timer = MgTimerCreate(0);
    MgTimerPosSet(timer, 528.0f, 64.0f);
    MgTimerParamSet(timer, 300, 0, 0);
    MgTimerModeOnSet(timer, 1);
    espDispOn(cursorSpr);
    espPosSet(cursorSpr, 160.0f, 88.0f + 52.0f * cur);
    while (1) {
        if (player->isCom != 0) {
            HuPrcSleep(0x13);
            up = 0;
            if (sel > cur) {
                gt = 1;
            } else {
                gt = 0;
            }
            down = gt;
            if (sel == cur) {
                comOk = 1;
            } else {
                comOk = 0;
            }
            ok = comOk;
        } else {
            if ((HuPadDStkRep[pad] & 8) != 0) {
                padUp = 1;
            } else {
                padUp = 0;
            }
            up = padUp;
            if ((HuPadDStkRep[pad] & 4) != 0) {
                padDown = 1;
            } else {
                padDown = 0;
            }
            down = padDown;
            if ((HuPadBtnDown[pad] & 0x100) != 0) {
                padOk = 1;
            } else {
                padOk = 0;
            }
            ok = padOk;
        }
        if (up != 0) {
            HuAudFXPlay(0);
            do {
                cur--;
                if (cur < 0) {
                    cur = 4;
                }
            } while (flags[cur] == 0);
        }
        if (down != 0) {
            HuAudFXPlay(0);
            do {
                cur++;
                if (cur >= 5) {
                    cur = 0;
                }
            } while (flags[cur] == 0);
        }
        espPosSet(cursorSpr, 160.0f, 91.0f + 52.0f * cur);
        if (MgTimerDoneCheck(timer) != 0 || ok != 0) {
            HuAudFXPlay(2);
            espDispOff(cursorSpr);
            fn_1_105C0(markSpr);
            espDrawNoSet(markSpr, 0x40);
            espScaleSet(markSpr, 1.0f, 1.0f);
            espPosSet(markSpr, 100.0f, 91.0f + 52.0f * cur);
            lbl_1_bss_48[playerNo] = cur;
            break;
        }
        HuPrcSleep(0);
    }
    for (i = 0; i < 10; i++) {
        fn_1_F750(lbl_1_bss_108[i]);
    }
    if (MgTimerDoneCheck(timer) == 0) {
        MgTimerModeOffSet(timer);
    }
    HuPrcSleep(9);
    if (timer->stopF == 0) {
        timer->stopF = 1;
        timer->mode = 1;
    }
    while (MgTimerModeGet(timer) != 0) {
        HuPrcSleep(0);
    }
    MgTimerKill(timer);
}

// lbl_1_rodata_468: item show camera (center, rotation, zoom)
static const struct {
    HuVecF center;
    HuVecF rot;
    float zoom;
} M540ShowCamTbl = {
    { -10650.0f, 489.6f, 175.82f },
    { -10.0f, 0.0f, 0.0f },
    2380.0f,
};

// lbl_1_rodata_484: shadow camera (position, up, target)
static const HuVecF M540ShowShadowTbl[3] = {
    { -10650.0f, 3000.0f, 3000.0f },
    { 0.0f, 1.0f, 0.0f },
    { -10650.0f, 0.0f, -1000.0f },
};

// the players take their items, the stage moves to the race track
void fn_1_4334(void)
{
    M540Obj *item;
    int i;
    int slot;

    lbl_1_bss_1C = 4;
    for (i = 0; i < 4; i++) {
        slot = lbl_1_bss_48[lbl_1_bss_CC[i]->playerNo];
        fn_1_C8D8((M540Obj *)lbl_1_bss_CC[i], lbl_1_bss_E0[slot]);
    }
    for (i = 0; i < 4; i++) {
        item = fn_1_CB34(lbl_1_bss_CC[i]);
        fn_1_7F9C(item, i);
        fn_1_84BC(item);
    }
    fn_1_7F9C(lbl_1_bss_DC, 4);
    fn_1_84BC(lbl_1_bss_DC);
    fn_1_801C(lbl_1_bss_DC);
    fn_1_707C(lbl_1_bss_F4, -5250.0f, 250.0f, -1200.0f);
    M540PosSet(lbl_1_bss_5C, -9750.0f, 300.0f, 0.0f);
    M540RotSet(lbl_1_bss_5C, 0.0f, -90.0f, 0.0f);
    M540PosSet(lbl_1_bss_A4[0], -8650.0f, 500.0f, -1500.0f);
    M540PosSet(lbl_1_bss_A4[1], -10450.0f, 500.0f, -1900.0f);
    M540PosSet(lbl_1_bss_A4[2], -9650.0f, 400.0f, -2600.0f);
    M540PosSet(lbl_1_bss_A4[3], -12250.0f, 250.0f, -2500.0f);
    M540PosSet(lbl_1_bss_A4[4], -3650.0f, 500.0f, -1500.0f);
    M540PosSet(lbl_1_bss_A4[5], -6850.0f, 400.0f, -1900.0f);
    M540PosSet(lbl_1_bss_A4[6], -1750.0f, 550.0f, -3500.0f);
    M540PosSet(lbl_1_bss_A4[7], -1000.0f, 500.0f, -4000.0f);
    M540CamMove(lbl_1_bss_138, (HuVecF *)&M540ShowCamTbl.center, (HuVecF *)&M540ShowCamTbl.rot, (float *)&M540ShowCamTbl.zoom, 1);
    HuPrcSleep(9);
    Hu3DShadowMultiPosSet((HuVecF *)&M540ShowShadowTbl[0], (HuVecF *)&M540ShowShadowTbl[1], (HuVecF *)&M540ShowShadowTbl[2], 4);
    WipeColorSet(0xFF, 0xFF, 0xFF);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_PREVTYPE, 40);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    fn_1_EFE4(lbl_1_bss_3C);
    fn_1_78DC(lbl_1_bss_F4, 2);
    fn_1_7660(lbl_1_bss_F4);
    fn_1_E7E0(lbl_1_bss_5C);
    HuPrcSleep(0x59);
    lbl_1_bss_14 = HuAudSStreamPlay(0x4B);
    for (i = 0; i < 4; i++) {
        item = fn_1_CB34(lbl_1_bss_CC[i]);
        fn_1_8570(item);
    }
    fn_1_8570(lbl_1_bss_DC);
    HuPrcSleep(0x59);
}

// lbl_1_rodata_4F4: shadow camera (position, up, target)
static const HuVecF M540RaceShadowTbl[3] = {
    { 11250.0f, 3000.0f, 3000.0f },
    { 0.0f, 1.0f, 0.0f },
    { 11250.0f, 0.0f, -1000.0f },
};

void fn_1_4C3C(void)
{
    M540Obj *item;
    M540Sel *p1;
    M540Sel *p2;
    int placed1;
    int placed2;
    int turnedOff;
    int wait;
    int sel;
    int i;
    int side;

    placed1 = 0;
    placed2 = 0;
    turnedOff = 0;
    lbl_1_bss_30 = 0;
    wait = 0;
    do {
        if (lbl_1_bss_38 >= 0.0f && placed1 == 0) {
            M540PosSet(lbl_1_bss_A4[0], 2400.0f, 700.0f, -1500.0f);
            M540PosSet(lbl_1_bss_A4[1], 5300.0f, 500.0f, -1900.0f);
            M540PosSet(lbl_1_bss_A4[2], 6400.0f, 300.0f, -2600.0f);
            M540PosSet(lbl_1_bss_A4[3], 8000.0f, 250.0f, -2500.0f);
            placed1 = 1;
        }
        if (lbl_1_bss_38 >= 6400.0f && placed2 == 0) {
            M540PosSet(lbl_1_bss_A4[4], 9600.0f, 400.0f, -2000.0f);
            M540PosSet(lbl_1_bss_A4[5], 11800.0f, 450.0f, -1600.0f);
            M540PosSet(lbl_1_bss_A4[6], 12800.0f, 300.0f, -1800.0f);
            M540PosSet(lbl_1_bss_108[0], 12480.0f, 70.0f, -530.0f);
            M540PosSet(lbl_1_bss_108[1], 12360.0f, 70.0f, -530.0f);
            M540PosSet(lbl_1_bss_108[2], 12240.0f, 70.0f, -530.0f);
            M540PosSet(lbl_1_bss_108[3], 12120.0f, 70.0f, -530.0f);
            M540PosSet(lbl_1_bss_108[4], 12120.0f, 140.0f, -650.0f);
            M540PosSet(lbl_1_bss_108[5], 12240.0f, 140.0f, -650.0f);
            M540PosSet(lbl_1_bss_108[6], 12360.0f, 140.0f, -650.0f);
            M540PosSet(lbl_1_bss_108[7], 12480.0f, 140.0f, -650.0f);
            for (i = 0; i < 10; i++) {
                item = lbl_1_bss_108[i];
                item->visible = 1;
                Hu3DModelAttrReset(item->model, HU3D_ATTR_DISPOFF);
                fn_1_F750(lbl_1_bss_108[i]);
                M540RotSet(lbl_1_bss_108[i], 0.0f, -30.0f, 0.0f);
            }
            Hu3DShadowMultiPosSet((HuVecF *)&M540RaceShadowTbl[0], (HuVecF *)&M540RaceShadowTbl[1], (HuVecF *)&M540RaceShadowTbl[2], 4);
            placed2 = 1;
        }
        if (wait > 0) {
            wait--;
        }
        if (wait == 0 && lbl_1_bss_30 < 2 && frandmod(100) == 0) {
            if (frandmod(2) == 0) {
                side = 1000;
            } else {
                side = -700;
            }
            fn_1_FF14((float)(frandmod(1500) - 0x2F7), (float)side);
            wait = 120;
        }
        if (lbl_1_bss_30 == 0 && lbl_1_bss_34 >= -6250.0f) {
            sel = lbl_1_bss_20[0];
            if (frandmod(2) == 0) {
                fn_1_5510(sel);
            } else {
                fn_1_5588(sel);
                turnedOff = 1;
            }
            lbl_1_bss_30++;
        } else if (lbl_1_bss_30 == 1 && lbl_1_bss_34 >= -1250.0f) {
            sel = lbl_1_bss_20[1];
            p1 = &lbl_1_bss_E0[lbl_1_bss_20[sel]]->d.sel;
            p2 = &lbl_1_bss_E0[lbl_1_bss_20[3]]->d.sel;
            if (turnedOff != 0 || p1->unk78 == p2->unk78) {
                fn_1_5510(sel);
            } else {
                fn_1_5588(sel);
                turnedOff = 1;
            }
            lbl_1_bss_30++;
        } else if (lbl_1_bss_30 == 2) {
            if (lbl_1_bss_34 >= 4750.0f) {
                for (i = 0; i < 3; i++) {
                    fn_1_5510(lbl_1_bss_20[i]);
                }
                lbl_1_bss_30++;
            }
        }
        HuPrcSleep(0);
    } while (lbl_1_bss_44 == 0);
}

void fn_1_566C(void)
{
    M540Obj *item;
    M540Base *cur;
    int i;
    int j;
    s16 bonus;
    int plrNo;
    float z;
    float y;
    float x;

    HuAudFXPlay(0x398);
    HuAudSStreamFadeOut(lbl_1_bss_14, 0x3E8);
    M540PosSet(lbl_1_bss_A4[0], 2350.0f, 500.0f, -2000.0f);
    M540PosSet(lbl_1_bss_A4[1], 3350.0f, 500.0f, -2400.0f);
    M540PosSet(lbl_1_bss_A4[2], 3350.0f, 500.0f, -4000.0f);
    for (i = 0; i < 4; i++) {
        bonus = fn_1_BCD4(fn_1_CB34(lbl_1_bss_CC[i]));
        plrNo = lbl_1_bss_CC[i]->playerNo;
        if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
            GwPlayer[plrNo].mgCoinBonus = bonus;
        }
    }
    if (lbl_1_bss_40 != NULL) {
        item = fn_1_CB34((M540Player *)lbl_1_bss_40);
        while (M540ObjBusy(item)) {
            HuPrcSleep(0);
        }
    }
    fn_1_EF30(lbl_1_bss_3C);
    lbl_1_bss_138->mode = 0;
    fn_1_EA90(lbl_1_bss_5C);
    HuPrcSleep(0x3B);
    fn_1_CB50(lbl_1_bss_40);
    while (M540ObjBusy(lbl_1_bss_40)) {
        HuPrcSleep(0);
    }
    M540PosGetF(lbl_1_bss_40, &x, &y, &z);
    lbl_1_data_7C[0] = x;
    lbl_1_data_7C[2] = z - 400.0f;
    M540CamMove(lbl_1_bss_134, (HuVecF *)&lbl_1_data_7C[0], (HuVecF *)&lbl_1_data_7C[3], &lbl_1_data_7C[6], 1);
    M540CamMove(lbl_1_bss_130, (HuVecF *)&lbl_1_data_7C[0], (HuVecF *)&lbl_1_data_7C[3], &lbl_1_data_7C[6], 1);
    HuAudFXPlay(0x7FB);
    fn_1_7A24(lbl_1_bss_F4, 1);
    HuPrcSleep(0x1F);
    fn_1_78DC(lbl_1_bss_F4, 3);
    fn_1_7A24(lbl_1_bss_F4, 0);
    MgSeqModeNext();
}

void fn_1_5510(int idx)
{
    M540Obj *obj;
    M540Sel *sel;

    obj = lbl_1_bss_E0[idx];
    if (fn_1_8468(obj) == 0) {
        fn_1_9008(obj, 0, 1);
    } else {
        sel = &obj->d.sel;
        sel->unk10 = 1;
    }
}

void fn_1_5588(int idx)
{
    M540Obj *obj;
    M540Sel *sel;
    float x;
    float y;
    float z;

    obj = lbl_1_bss_E0[idx];
    sel = &obj->d.sel;
    if (fn_1_8468(obj) == 0) {
        M540PosGetRaw(obj, &x, &y, &z);
        fn_1_FF14(M540SelEffYTbl[sel->unk7C], M540SelEffZTbl[sel->unk78]);
    } else {
        sel->unk10 = 1;
    }
}

void fn_1_618C(void)
{
    HuAudJinglePlay(0x79);
    fn_1_D09C(lbl_1_bss_40);
    MgSeqModeNext();
}

M540Obj *fn_1_61C4(void)
{
    M540Obj *obj;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, 0x620006, 0, NULL, 1, NULL);
    Hu3DModelCameraSet(obj->model, 5);
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    return obj;
}

M540Obj *fn_1_6260(int type)
{
    M540Obj *obj;
    M540Bg *bg;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, M540BgModelTbl[type], 0, NULL, 1, lbl_1_data_98);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_NOCULL);
    Hu3DModelCameraSet(obj->model, 5);
    bg = &obj->d.bg;
    bg->type = type;
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    switch (type) {
        case 1:
        case 2:
            Hu3DModelShadowSet(obj->model);
            break;
        case 0:
            Hu3DModelShadowMapSet(obj->model);
            break;
    }
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    return obj;
}

void fn_1_6360(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_636C(M540Obj *obj)
{
    M540Bg *bg = &obj->d.bg;
    float camX;
    float x1;
    float x2;

    while (1) {
        camX = lbl_1_bss_138->view[0].center.x;
        if (camX > 0.0f) {
            x1 = 13250.0 + M540BgOfsTbl[bg->type];
            Hu3DModelPosSet(obj->model, obj->pos.x = x1, obj->pos.y = 0.0f, obj->pos.z = 0.0f);
        } else {
            x2 = -13250.0 + M540BgOfsTbl[bg->type];
            Hu3DModelPosSet(obj->model, obj->pos.x = x2, obj->pos.y = 0.0f, obj->pos.z = 0.0f);
        }
        M540_WAIT(1);
    }
}

M540Obj *fn_1_6524(void)
{
    M540Obj *obj;
    M540Hud *hud;
    HU3DMODEL *modelP;
    s16 model;
    int i;

    obj = fn_1_13174(0x1000, 0x4000, 0x620005, 0, NULL, 4, lbl_1_data_9C);
    Hu3DModelCameraSet(obj->model, 4);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_ZWRITE_OFF);
    Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_LOOP);
    hud = &obj->d.hud;
    hud->mdl = HuMemDirectMallocNum(HEAP_HEAP, 0x12 * sizeof(s16), HU_MEMNUM_OVL);
    hud->pos = HuMemDirectMallocNum(HEAP_HEAP, 0x12 * sizeof(Vec), HU_MEMNUM_OVL);
    for (i = 0; i < 0x12; i++) {
        hud->pos[i].x = 0.0f;
        hud->pos[i].y = 0.0f;
        hud->pos[i].z = 0.0f;
    }
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(obj->model);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    for (i = 0; i < 0x12; i++) {
        hud->mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(M540HudModelTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelCameraSet(hud->mdl[i], 4);
        Hu3DModelAttrSet(hud->mdl[i], HU3D_ATTR_ZWRITE_OFF);
    }
    Hu3DModelAttrSet(hud->mdl[3], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(hud->mdl[4], HU3D_ATTR_DISPOFF);
    hud->pos[0].z = 0.15f;
    hud->pos[1].z = 0.15f;
    hud->pos[2].z = 1.0f;
    hud->pos[3].z = 0.8f;
    hud->pos[4].z = 0.8f;
    hud->hookA = Hu3DHookFuncCreate(fn_1_6820);
    Hu3DModelCameraSet(hud->hookA, 2);
    modelP = &Hu3DData[hud->hookA];
    modelP->hookData = hud;
    hud->texW = 0xA0;
    hud->texH = 0x78;
    hud->texSize = GXGetTexBufferSize(hud->texW, hud->texH, GX_TF_RGB5A3, GX_FALSE, 0);
    hud->texBuf = HuMemDirectMallocNum(HEAP_MODEL, hud->texSize, modelP->mallocNo);
    hud->texReady = 0;
    hud->hookB = Hu3DHookFuncCreate(fn_1_6920);
    Hu3DModelCameraSet(hud->hookB, 4);
    Hu3DData[hud->hookB].hookData = hud;
    return obj;
}

void fn_1_6820(HU3DMODEL *modelP, Mtx *mtx)
{
    M540Hud *hud = modelP->hookData;
    HU3DCAMERA *cam = &Hu3DCamera[1];

    if (!(cam->fov <= 0.0f)) {
        GXSetTexCopySrc(0, 0, 0x140, 0xF0);
        GXSetTexCopyDst(hud->texW, hud->texH, GX_TF_RGB5A3, GX_TRUE);
        GXSetCopyClear(lbl_1_data_AC, 0xFFFFFF);
        GXCopyTex(hud->texBuf, GX_TRUE);
        DCFlushRange(hud->texBuf, hud->texSize);
        GXPixModeSync();
        hud->texReady = 1;
        fn_1_6C3C();
    }
}

void fn_1_6920(HU3DMODEL *modelP, Mtx *mtx)
{
    HU3DCAMERA *cam = &Hu3DCamera[2];
    M540Hud *hud = modelP->hookData;
    GXTexObj texObj;
    Mtx nrm;
    int i;

    if (hud->texReady != 0) {
        if (!(cam->fov <= 0.0f)) {
            GXLoadPosMtxImm(*mtx, GX_PNMTX0);
            PSMTXInvXpose(*mtx, nrm);
            GXLoadNrmMtxImm(nrm, GX_PNMTX0);
            GXSetNumTevStages(1);
            GXSetNumTexGens(1);
            GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
            GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
            GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
            GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_KONST, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetNumChans(1);
            GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
            GXInitTexObj(&texObj, hud->texBuf, hud->texW, hud->texH, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&texObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            GXLoadTexObj(&texObj, GX_TEXMAP0);
            GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
            GXSetZCompLoc(GX_FALSE);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
            GXClearVtxDesc();
            GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
            GXSetArray(GX_VA_POS, M540HudQuadPos, sizeof(Vec));
            GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
            GXSetArray(GX_VA_CLR0, &M540HudQuadColor, sizeof(GXColor));
            GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
            GXSetArray(GX_VA_TEX0, M540HudQuadUV, sizeof(HuVec2f));
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (i = 0; i < 4; i++) {
                GXPosition1x16(i);
                GXColor1x16(0);
                GXTexCoord1x16(i);
            }
        }
    }
}
void fn_1_6C3C(void)
{
    Vec up;
    Vec target;
    Vec eye;
    Mtx view;
#ifdef TARGET_PC
    Mtx44 proj; /* C_MTXPerspective writes 4x4: the decomp's Mtx (3x4) overflows the stack frame on the host (stack smashing) */
#else
    Mtx proj;
#endif
    GXColor color;
    HU3DCAMERA *cam = Hu3DCamera;

    if (!(cam->fov <= 0.0f)) {
        C_MTXPerspective(proj, cam->fov, cam->aspect, cam->near, cam->far);
        GXSetProjection(proj, GX_PERSPECTIVE);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        GXSetScissor(0, 0, 640, 480);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
        color.r = color.g = color.b = 0;
        color.a = 0xFF;
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetCullMode(GX_CULL_NONE);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
        eye.x = eye.y = eye.z = 0.0f;
        target.x = target.y = 0.0f;
        target.z = -100.0f;
        up.x = up.z = 0.0f;
        up.y = 1.0f;
        C_MTXLookAt(view, &eye, &up, &target);
        GXLoadPosMtxImm(view, GX_PNMTX0);
        eye.x = 1.2f * (80000.0 * -sin(0.5f * cam->fov));
#ifdef TARGET_PC
        eye.x *= PortWsCoverScale(); /* cover the side areas of a wide picture too */
#endif
        eye.y = 0.8333333f * (80000.0 * -sin(0.5f * cam->fov));
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-eye.x, -eye.y, -23000.0f);
        GXPosition3f32(eye.x, -eye.y, -23000.0f);
        GXPosition3f32(eye.x, eye.y, -23000.0f);
        GXPosition3f32(-eye.x, eye.y, -23000.0f);
    }
}

void fn_1_707C(M540Obj *obj, float x, float y, float z)
{
    M540Hud *hud = &obj->d.hud;
    M540Obj *item;
    M540Sel *sel;
    M540Player *player;
    Vec *p;
    float px;
    float py;
    float pz;
    float scale;
    s16 idx;
    int i;

    for (i = 0; i < 4; i++) {
        item = fn_1_CB34(lbl_1_bss_CC[i]);
        if (item != NULL) {
            M540PosGetRaw(item, &px, &py, &pz);
            player = lbl_1_bss_CC[i];
            idx = player->charNo + 5;
            p = &hud->pos[idx];
            p->x = -45.0f + ((905.0f * px) / 21700.0f);
            p->y = 560.0f - (110.0f * (float)i);
            p->z = 35.0f;
            sel = &item->d.sel;
            if (sel->unk10 != 0) {
                scale = 1.4f + (0.002f * py);
            } else {
                scale = 1.4f;
            }
            if (scale > 1.4f) {
                scale = 1.4f;
            }
            if (scale < 0.0f) {
                scale = 0.0f;
            }
            Hu3DModelScaleSet(hud->mdl[idx], scale, scale, 1.0f);
        }
    }
    obj->pos.x = x;
    obj->pos.y = y;
    obj->pos.z = z;
    Hu3DModelPosSet(obj->model, x, y, z);
    for (i = 0; i < 0x12; i++) {
        Hu3DModelPosSet(hud->mdl[i], x + hud->pos[i].x, y + hud->pos[i].y, z + hud->pos[i].z);
    }
    if (hud->mode == 3) {
        Hu3DModelPosSet(hud->hookB, x, 400.0f + y, 30.5f + z);
        return;
    }
    Hu3DModelPosSet(hud->hookB, x, 400.0f + y, 9000.5f + z);
}

void fn_1_73D0(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_73DC(M540Obj *obj)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_7484(M540Obj *obj)
{
    obj->state = 1;
}

void fn_1_7490(M540Obj *obj)
{
    float x;
    float y;
    float z;
    float t;

    M540PosGetRaw(obj, &x, &y, &z);
    t = 0.0f;
    while (1) {
        fn_1_707C(obj, x, y + 10.0 * HuSin(360.0f * t), z);
        t += 0.008333334f;
        if (t >= 1.0f) {
            t = 0.0f;
        }
        M540_WAIT(1);
    }
}

void fn_1_7660(M540Obj *obj)
{
    obj->state = 2;
}

void fn_1_766C(M540Obj *obj)
{
    float z;
    float y;
    float x;
    float t;
    float y0;
    float yy;
    float step;

    M540PosGetF(obj, &x, &y, &z);
    y0 = y;
    step = 0.008333334f;
    t = 0.0f;
    while (1) {
        M540PosGetF(obj, &x, &y, &z);
        yy = y0 + 18.0 * HuSin(360.0f * t);
        t += step;
        if (t >= 1.0f) {
            t = 0.0f;
        }
        if (x < 300.0f + lbl_1_bss_34) {
            x = 300.0f + lbl_1_bss_34;
        }
        fn_1_707C(obj, x, yy, z);
        M540_WAIT(1);
    }
}

void fn_1_78DC(M540Obj *obj, int mode)
{
    M540Hud *hud = &obj->d.hud;
    Vec pos;
    int i;

    for (i = 0; i < 0x12; i++) {
        if (i != 3 && i != 4) {
            Hu3DModelAttrSet(hud->mdl[i], HU3D_ATTR_DISPOFF);
        }
    }
    Hu3DModelAttrReset(hud->mdl[2], HU3D_ATTR_DISPOFF);
    switch (hud->mode = mode) {
        case 0:
            break;
        case 1:
            Hu3DModelAttrReset(hud->mdl[0], HU3D_ATTR_DISPOFF);
            break;
        case 2:
            Hu3DModelAttrReset(hud->mdl[1], HU3D_ATTR_DISPOFF);
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrReset(hud->mdl[lbl_1_bss_CC[i]->charNo + 5], HU3D_ATTR_DISPOFF);
            }
            break;
        case 3:
            break;
    }
    pos.x = obj->pos.x;
    pos.y = obj->pos.y;
    pos.z = obj->pos.z;
    fn_1_707C(obj, pos.x, pos.y, pos.z);
}

static const u32 M540SelMotTbl[5][14] = { // lbl_1_rodata_744
    { 0x620017, 0x620018, 0x620019, 0x62001A, 0x62001B, 0x62001C, 0x62001D, 0x62001E, 0x62001F, 0x620020, 0x620021, 0x620022, 0x620023, 0x620024 },
    { 0x620026, 0x620027, 0x620028, 0x620029, 0x62002A, 0x62002B, 0x62002C, 0x62002D, 0x62002E, 0x62002F, 0x620030, 0x620031, 0x620032, 0x620033 },
    { 0x620035, 0x620036, 0x620037, 0x620038, 0x620039, 0x62003A, 0x62003B, 0x62003C, 0x62003D, 0x62003E, 0x62003F, 0x620040, 0x620041, 0x620042 },
    { 0x620044, 0x620045, 0x620046, 0x620047, 0x620048, 0x620049, 0x62004A, 0x62004B, 0x62004C, 0x62004D, 0x62004E, 0x62004F, 0x620050, 0x620051 },
    { 0x620053, 0x620054, 0x620055, 0x620056, 0x620057, 0x620058, 0x620059, 0x62005A, 0x62005B, 0x62005C, 0x62005D, 0x62005E, 0x62005F, 0x620060 },
};

M540Obj *fn_1_7C40(int type)
{
    M540Obj *obj;
    M540Sel *sel;
    s16 model;
    s16 mdl;
    int i;

    obj = fn_1_13174(0x1000, 0x4000, M540SelModelTbl[type], 0xE, (u32 *)M540SelMotTbl[type], 6, lbl_1_data_B0);
    Hu3DModelCameraSet(obj->model, 5);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_ZWRITE_OFF);
    sel = &obj->d.sel;
    sel->unk0 = 0;
    sel->unk4 = 0;
    sel->yOfs = M540SelYOfsTbl[type];
    sel->type = type;
    sel->unk20.x = 0.0f;
    sel->unk20.y = 0.0f;
    sel->unk20.z = 0.0f;
    sel->owner = 0;
    sel->unk8 = 0;
    sel->unkC = 0;
    sel->unk10 = 0;
    sel->unk8C = 0;
    sel->unk90 = -1;
    sel->unk94 = 0;
    for (i = 0; i < 4; i++) {
        sel->mdl[i] = -1;
        sel->offs[i].x = 0.0f;
        sel->offs[i].y = 0.0f;
        sel->offs[i].z = 0.0f;
    }
    sel->offs[0] = M540SelOffs0Tbl[type];
    for (i = 0; i < 3; i++) {
        sel->offs[i + 1] = M540SelOffsTbl[type];
    }
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(obj->model);
    obj->motion = 1;
    Hu3DMotionShiftSet(obj->model, obj->motions[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    sel->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(M540SelHighModelTbl[type], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(sel->mdl[0], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrSet(sel->mdl[0], HU3D_ATTR_DISPOFF);
    for (i = 0; i < 3; i++) {
        mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x620066, HU_MEMNUM_OVL, HEAP_MODEL));
        sel->mdl[i + 1] = mdl;
        Hu3DModelCameraSet(mdl, 5);
        Hu3DModelAttrSet(mdl, HU3D_MOTATTR_LOOP);
        Hu3DModelAttrSet(mdl, HU3D_ATTR_DISPOFF);
        Hu3DMotionTimeSet(mdl, i * 0xF);
    }
    return obj;
}

void fn_1_7F9C(M540Obj *obj, int idx)
{
    M540Sel *sel = &obj->d.sel;

    sel->unk7C = 1;
    sel->unk78 = idx;
    fn_1_8094(obj, -11250.0f, 0.0f, M540SelEffZTbl[idx]);
}

void fn_1_801C(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    int i;

    obj->visible = 0;
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(sel->mdl[i], HU3D_ATTR_DISPOFF);
    }
}

void fn_1_8094(M540Obj *obj, float x, float y, float z)
{
    M540Sel *sel = &obj->d.sel;
    Mtx mtx;
    float px;
    float py;
    float pz;
    float rot;
    int i;

    obj->pos.x = x;
    obj->pos.y = y;
    obj->pos.z = z;
    Hu3DModelPosSet(obj->model, x, y - sel->yOfs, z);
    Hu3DModelObjMtxGet(obj->model, fn_1_8438(obj), mtx);
    px = mtx[0][3];
    py = mtx[1][3];
    pz = mtx[2][3];
    Hu3DModelPosSet(sel->mdl[0], px + sel->offs[0].x, (py + sel->offs[0].y) - sel->yOfs, pz + sel->offs[0].z);
    rot = 3.0f * sel->unk20.x;
    for (i = 0; i < 3; i++) {
        Hu3DModelPosSet(sel->mdl[i + 1], px + sel->offs[i + 1].x, py + sel->offs[i + 1].y + (float)(i * 8), (pz + sel->offs[i + 1].z) - (float)(i * 4));
        Hu3DModelRotSet(sel->mdl[i + 1], 0.0f, 0.0f, rot);
    }
    if (lbl_1_bss_DC == obj) {
        lbl_1_bss_34 = x;
    }
}

void fn_1_82D0(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    int i;

    if (lbl_1_bss_DC != obj) {
        fn_1_104B4(sel->mdl[0]);
        sel->unk8 = 1;
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrSet(sel->mdl[i + 1], HU3D_ATTR_DISPOFF);
        }
        sel->unkC = 0;
    }
}

void fn_1_8364(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    fn_1_103B0(sel->mdl[0]);
    sel->unk8 = 0;
}

void fn_1_83A4(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    int i;

    if (lbl_1_bss_DC != obj) {
        for (i = 0; i < 3; i++) {
            Hu3DModelAttrReset(sel->mdl[i + 1], HU3D_ATTR_DISPOFF);
        }
        sel->unkC = 1;
        fn_1_103B0(sel->mdl[0]);
        sel->unk8 = 0;
    }
}

char *fn_1_8438(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    return lbl_1_data_44[sel->type];
}

int fn_1_8468(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    return sel->unk10;
}

void fn_1_8484(M540Obj *obj, int owner)
{
    M540Sel *sel = &obj->d.sel;

    sel->owner = owner;
}

int fn_1_84A0(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    return sel->owner;
}

void fn_1_84BC(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_84C8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_8570(M540Obj *obj)
{
    obj->state = 1;
}

void fn_1_857C(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    float sx;
    float sy;
    float sz;
    float cx;
    float cy;
    float cz;
    float step;
    int i;
    int cnt;

    M540PosGetRaw(obj, &sx, &sy, &sz);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 44.0f, 0.0f, 0);
    sel->unk14.x = 8.0f;
    sel->unk14.y = 4.0f;
    sel->unk14.z = 0.0f;
    cnt = 30;
    step = (30.0f - sel->unk14.x) / cnt;
    for (i = 0; i < cnt; i++) {
        sel->unk20.x = sel->unk14.x + step * i;
        sel->unk20.y = 0.0f;
        sel->unk20.z = 0.0f;
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    if (lbl_1_bss_DC != obj) {
        sel->unk90 = HuAudFXPlay(M540SelSeTbl[sel->type]);
    }
    for (i = 0; ; i++) {
        M540PosGetRaw(obj, &cx, &cy, &cz);
        if (cx - sx >= 1000.0f) {
            break;
        }
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    if (lbl_1_bss_DC != obj) {
        Vec pos;

        M540PosGetRaw(obj, &cx, &cy, &cz);
        cy += 10.0f;
        pos.x = cx;
        pos.y = cy;
        pos.z = cz;
        fn_1_10E90(pos, 100.0f);
    }
    obj->motion = 1;
    Hu3DMotionShiftSet(obj->model, obj->motions[1], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    fn_1_82D0(obj);
    cnt = 60;
    for (i = 0; i < cnt; i++) {
        sel->unk20.y = 4.0 * HuSin(180.0f * (1.0f / cnt) * i);
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    sel->unk20.y = 0.0f;
    sel->unk74 = 2;
    Hu3DModelShadowReset(obj->model);
    if (sel->unk0 != NULL) {
        Hu3DModelShadowReset(sel->unk0->model);
    }
    fn_1_8B64(obj);
}

void fn_1_8B64(M540Obj *obj)
{
    obj->state = 3;
}

void fn_1_8B70(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    float x;
    float y;
    float z;
    int tmp;
    int t88;
    int t80;
    int t84;
    int dir;
    int i;

    t88 = frandmod(60) + 20;
    t80 = frandmod(60) + 20;
    t84 = frandmod(60) + 20;
    sel->unk88 = 0;
    sel->unk80 = 0;
    sel->unk84 = 0;
    if (sel->unk0 != NULL) {
        M540Obj *rider;

        CharModelFxFlagSet(((M540Player *)sel->unk0)->charNo, 0);
        rider = sel->unk0;
        rider->motion = 6;
        Hu3DMotionShiftSet(rider->model, rider->motions[6], 0.0f, 0.0f, HU3D_MOTATTR_PAUSE);
    }
    while (1) {
        M540PosGetRaw(obj, &x, &y, &z);
        if (lbl_1_bss_DC == obj) {
            sel->unk74 = 2;
        } else {
            if (x >= 3950.0f) {
                if (lbl_1_bss_E0[lbl_1_bss_20[3]] == obj) {
                    sel->unk74 = 2;
                    sel->unk7C = 1;
                    sel->unk78 = 4;
                } else {
                    sel->unk74 = 2;
                    sel->unk7C = 2;
                    sel->unk78 = 4;
                }
            } else if (x < lbl_1_bss_34 - 900.0f) {
                sel->unk74 = 0;
            } else if (x < lbl_1_bss_34 - 250.0f) {
                sel->unk74 = 1;
            } else if (x > 300.0f + lbl_1_bss_34) {
                sel->unk74 = 3;
            } else {
                tmp = sel->unk88++;
                if (tmp > t88) {
                    tmp = frandmod(20);
                    if (tmp > 10) {
                        sel->unk74 = 2;
                    } else if (tmp % 2 == 0) {
                        sel->unk74 = 1;
                    } else {
                        sel->unk74 = 3;
                    }
                    t88 = frandmod(60) + 20;
                    sel->unk88 = 0;
                }
            }
            if (lbl_1_bss_30 < 2) {
                tmp = sel->unk84++;
                if (tmp > t84) {
                    if (frandmod(4) == 0) {
                        if (frandmod(2) == 0) {
                            dir = 1;
                        } else {
                            dir = -1;
                        }
                        sel->unk7C += dir;
                        if (sel->unk7C < 0) {
                            sel->unk7C = 0;
                        }
                        if (sel->unk7C >= 2) {
                            sel->unk7C = 2;
                        }
                    }
                    t84 = frandmod(60) + 20;
                    sel->unk84 = 0;
                }
                tmp = sel->unk80++;
                if (tmp > t80 && lbl_1_bss_30 < 2) {
                    if (frandmod(20) == 0) {
                        if (frandmod(2) == 0) {
                            dir = 1;
                        } else {
                            dir = -1;
                        }
                        sel->unk78 += dir;
                        if (sel->unk78 < 0) {
                            sel->unk78 = 0;
                        }
                        if (sel->unk78 > 4) {
                            sel->unk78 = 4;
                        }
                    }
                    t80 = frandmod(60) + 30;
                    sel->unk80 = 0;
                }
            }
        }
        fn_1_AC14(obj);
        M540_WAIT(1);
        if (x >= 7450.0f) {
            fn_1_A190(obj);
            return;
        }
    }
}

void fn_1_9008(M540Obj *obj, int a, int b)
{
    M540Sel *sel = &obj->d.sel;

    sel->unk70 = a;
    if (lbl_1_bss_E0[lbl_1_bss_20[3]] == obj) {
        b = 0;
    }
    sel->unk10 = b;
    if (b == 1) {
        lbl_1_bss_1C--;
    }
    obj->state = 4;
}

static const int M540RideSeTbl[13] = { 0x1F9, 0x1E5, 0x25D, 0x2AD, 0x285, 0x1BD, 0x299, 0x1D1, 0x271, 0x235, 0x249, 0x221, 0x20D }; // lbl_1_rodata_888

void fn_1_9080(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    Vec pos;
    int se;
    int i;
    int t;
    s16 rank;

    if (sel->unk4 == 0) {
        obj->motion = 2;
        Hu3DMotionShiftSet(obj->model, obj->motions[2], 0.0f, 0.0f, 0);
        fn_1_83A4(obj);
    }
    switch (sel->unk70) {
        case 0:
        case 1:
            M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
            se = fn_1_111B8(0x802, pos);
            sel->unk74 = 3;
            if (sel->unk0 != NULL) {
                omVibrate(((M540Player *)sel->unk0)->playerNo, 90, 6, 6);
            }
            for (i = 0; i < 90; i++) {
                M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
                HuAudFXPanning(se, fn_1_110A8(pos));
                HuAudFXVolSet(se, fn_1_10F44(pos));
                if (pos.x < lbl_1_bss_34 - 250.0f && sel->unk10 == 0) {
                    sel->unk74 = 2;
                }
                fn_1_AC14(obj);
                M540_WAIT(1);
            }
            HuAudFXStop(se);
            break;
        case 2:
            if (sel->unk0 != NULL) {
                omVibrate(((M540Player *)sel->unk0)->playerNo, 20, 4, 2);
            }
            break;
        case 3:
            if (sel->unk0 != NULL) {
                omVibrate(((M540Player *)sel->unk0)->playerNo, 20, 12, 0);
            }
            break;
    }
    if (sel->unk0 != NULL) {
        CharModelFxFlagSet(((M540Player *)sel->unk0)->charNo, 0);
        M540MotShift(sel->unk0, 6, 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
        M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
        fn_1_111B8(M540RideSeTbl[((M540Player *)sel->unk0)->charNo], pos);
    }
    switch (sel->unk70) {
        case 0:
            obj->motion = 3;
            Hu3DMotionShiftSet(obj->model, obj->motions[3], 0.0f, 0.0f, 0);
            sel->unk4 = 1;
            break;
        case 1:
            obj->motion = 5;
            Hu3DMotionShiftSet(obj->model, obj->motions[5], 0.0f, 0.0f, 0);
            break;
        case 2:
            obj->motion = 7;
            Hu3DMotionShiftSet(obj->model, obj->motions[7], 0.0f, 0.0f, 0);
            break;
        case 3:
            obj->motion = 9;
            Hu3DMotionShiftSet(obj->model, obj->motions[9], 0.0f, 0.0f, 0);
            break;
    }
    switch (sel->unk70) {
        case 0:
            t = sel->unk7C + 1;
            sel->unk7C = t;
            if (t > 3) {
                sel->unk7C = 3;
            }
            if (sel->unk0 != NULL) {
                omVibrate(((M540Player *)sel->unk0)->playerNo, 90, 4, 2);
            }
            se = HuAudFXPlay(0x804);
            for (i = 0; i < 90; i++) {
                fn_1_A070(obj);
                M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
                HuAudFXPanning(se, fn_1_110A8(pos));
                HuAudFXVolSet(se, fn_1_10F44(pos));
                M540_WAIT(1);
            }
            HuAudFXStop(se);
            if (sel->unk10 == 0) {
                obj->motion = 4;
                Hu3DMotionShiftSet(obj->model, obj->motions[4], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
                t = sel->unk7C - 1;
                sel->unk7C = t;
                if (t < 0) {
                    sel->unk7C = 0;
                }
            }
            break;
        case 1:
            t = sel->unk7C + 2;
            sel->unk7C = t;
            if (t > 3) {
                sel->unk7C = 3;
            }
            if (sel->unk0 != NULL) {
                omVibrate(((M540Player *)sel->unk0)->playerNo, 120, 4, 2);
            }
            for (i = 0; i < 120; i++) {
                fn_1_A070(obj);
                M540_WAIT(1);
            }
            if (sel->unk10 == 0) {
                obj->motion = 6;
                Hu3DMotionShiftSet(obj->model, obj->motions[6], 0.0f, 0.0f, 0);
                t = sel->unk7C - 2;
                sel->unk7C = t;
                if (t < 0) {
                    sel->unk7C = 0;
                }
                se = HuAudFXPlay(0x804);
                for (i = 0; i < 60; i++) {
                    fn_1_A070(obj);
                    M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
                    HuAudFXPanning(se, fn_1_110A8(pos));
                    HuAudFXVolSet(se, fn_1_10F44(pos));
                    M540_WAIT(1);
                }
                HuAudFXStop(se);
                obj->motion = 2;
                Hu3DMotionShiftSet(obj->model, obj->motions[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 2:
            sel->unk20.x = 0.0f;
            sel->unk74 = 4;
            for (i = 0; i < 90; i++) {
                fn_1_A070(obj);
                M540_WAIT(1);
            }
            obj->motion = 8;
            Hu3DMotionShiftSet(obj->model, obj->motions[8], 0.0f, 0.0f, 0);
            if (sel->unk10 == 0) {
                for (i = 0; i < 60; i++) {
                    if (i == 20 && sel->unk0 != NULL) {
                        omVibrate(((M540Player *)sel->unk0)->playerNo, 40, 4, 2);
                    }
                    fn_1_A070(obj);
                    M540_WAIT(1);
                }
                t = sel->unk7C - 2;
                sel->unk7C = t;
                if (t < 0) {
                    sel->unk7C = 0;
                }
                obj->motion = 2;
                Hu3DMotionShiftSet(obj->model, obj->motions[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            }
            break;
        case 3:
            sel->unk20.x *= 0.25f;
            sel->unk74 = 4;
            for (i = 0; i < 90; i++) {
                if (i == 20 && sel->unk0 != NULL) {
                    omVibrate(((M540Player *)sel->unk0)->playerNo, 70, 4, 2);
                }
                fn_1_A070(obj);
                M540_WAIT(1);
            }
            if (sel->unk10 == 0) {
                obj->motion = 8;
                Hu3DMotionShiftSet(obj->model, obj->motions[8], 0.0f, 0.0f, 0);
                for (i = 0; i < 60; i++) {
                    fn_1_A070(obj);
                    M540_WAIT(1);
                }
                t = sel->unk7C - 2;
                sel->unk7C = t;
                if (t < 0) {
                    sel->unk7C = 0;
                }
                obj->motion = 2;
                Hu3DMotionShiftSet(obj->model, obj->motions[2], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
            }
            break;
    }
    if (sel->unk10 != 0) {
        rank = lbl_1_bss_18 - 1;
        lbl_1_bss_18 = rank;
        sel->unk8C = rank;
        OSReport(lbl_1_data_C8, sel->unk8C);
        sel->unk7C = 4;
        sel->unk74 = 3;
        for (i = 0; i < 300; i++) {
            fn_1_A070(obj);
            M540_WAIT(1);
        }
        obj->visible = 0;
        Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
        fn_1_AA24(obj);
        return;
    }
    obj->state = 3;
}


void fn_1_A070(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    float x;
    float y;
    float z;

    M540PosGetRaw(obj, &x, &y, &z);
    if (sel->unk10 == 0) {
        switch (sel->unk70) {
            case 0:
            case 1:
                if (x < lbl_1_bss_34 - 250.0f) {
                    sel->unk74 = 2;
                }
                break;
            case 2:
                if (x < lbl_1_bss_34 - 750.0f) {
                    sel->unk20.x = M540SelXTbl[2];
                    sel->unk74 = 2;
                }
                break;
        }
    }
    fn_1_AC14(obj);
}

void fn_1_A190(M540Obj *obj)
{
    obj->state = 2;
}

void fn_1_A19C(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    Vec pos;
    float step;
    int i;
    int cnt;
    int m;

    sel->unk14 = sel->unk20;
    cnt = 84;
    step = (15.0f - sel->unk14.x) / cnt;
    for (i = 0; i < cnt; i++) {
        sel->unk20.x = sel->unk14.x + step * i;
        sel->unk20.y = 0.0f;
        sel->unk20.z = 0.0f;
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    if (obj != lbl_1_bss_DC) {
        Hu3DModelShadowSet(obj->model);
        if (sel->unk0 != NULL) {
            Hu3DModelShadowSet(sel->unk0->model);
        }
    }
    switch (sel->type) {
        case 0:
        case 1:
        case 3:
        case 4:
            if (sel->unk4 != 0) {
                m = 11;
            } else {
                m = 10;
            }
            M540MotShift(obj, m, 0.0f, 0.0f, 0);
            break;
    }
    cnt = 90;
    M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
    sel->unk20.y = -pos.y / cnt;
    for (i = 0; i < cnt; i++) {
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    if (sel->unk90 != -1) {
        HuAudFXStop(sel->unk90);
        sel->unk90 = -1;
    }
    if (lbl_1_bss_DC != obj) {
        M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
        pos.y += 10.0f;
        fn_1_10E90(pos, 150.0f);
    }
    if (sel->unk0 != NULL) {
        omVibrate(((M540Player *)sel->unk0)->playerNo, 20, 4, 2);
    }
    fn_1_8364(obj);
    sel->unk14.x = sel->unk20.x;
    cnt = 60;
    step = (6.0f - sel->unk14.x) / cnt;
    for (i = 0; i < cnt; i++) {
        sel->unk20.x = sel->unk14.x + step * i;
        sel->unk20.y = 6.0 * HuSin(360.0f * (1.0f / cnt) * i);
        fn_1_AC14(obj);
        if (i == cnt / 2 && lbl_1_bss_DC != obj) {
            lbl_1_bss_44 = 1;
            if (sel->unk0 != NULL) {
                lbl_1_bss_40 = sel->unk0;
            }
        }
        M540_WAIT(1);
    }
    sel->unk20.y = 0.0f;
    if (lbl_1_bss_DC != obj) {
        M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
        pos.y += 10.0f;
        fn_1_10E90(pos, 200.0f);
    }
    if (sel->unk0 != NULL) {
        omVibrate(((M540Player *)sel->unk0)->playerNo, 60, 6, 6);
    }
    sel->unk14.x = sel->unk20.x;
    cnt = 60;
    step = -sel->unk14.x / cnt;
    for (i = 0; i < cnt; i++) {
        sel->unk20.x = sel->unk14.x + step * i;
        fn_1_AC14(obj);
        M540_WAIT(1);
    }
    sel->unk20.x = 0.0f;
    Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_PAUSE);
    fn_1_8364(obj);
    obj->state = 0;
}

void fn_1_AA24(M540Obj *obj)
{
    obj->state = 5;
}

void fn_1_AA30(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    sel->unk20.x = 0.0f;
    sel->unk20.z = 0.0f;
    sel->unk74 = 4;
    sel->unk7C = 4;
    if (sel->unk90 != -1) {
        HuAudFXStop(sel->unk90);
        sel->unk90 = -1;
    }
    while (1) {
        fn_1_A070(obj);
        M540_WAIT(1);
    }
}

void fn_1_AC14(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;
    float target;
    float t;
    int st;
    Vec pos;

    M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
    pos.x += sel->unk20.x;
    pos.y += sel->unk20.y;
    pos.z += sel->unk20.z;
    if (pos.y < -3000.0f) {
        pos.y = -3000.0f;
    }
    if (pos.x < -12000.0f) {
        pos.x = -12000.0f;
    }
    if (pos.x > 12000.0f) {
        pos.x = 12000.0f;
    }
    if (pos.z < -2000.0f) {
        pos.z = -2000.0f;
    }
    if (pos.z > 2000.0f) {
        pos.z = 2000.0f;
    }
    fn_1_8094(obj, pos.x, pos.y, pos.z);
    st = obj->state;
    switch (st) {
        case 3:
        case 4:
        if (fn_1_B600(obj) != 0) {
            if (sel->unk94 == 0) {
                fn_1_111B8(0x801, pos);
                sel->unk94 = 60;
            }
            if (sel->unk20.z > 0.0f) {
                sel->unk78++;
            } else if (sel->unk20.z < 0.0f) {
                sel->unk78--;
            } else if (sel->unk20.y > 0.0f) {
                sel->unk7C--;
            } else if (sel->unk20.y < 0.0f) {
                sel->unk7C++;
            }
            if (sel->unk78 < 0) {
                sel->unk78 = 0;
            }
            if (sel->unk78 > 4) {
                sel->unk78 = 4;
            }
            if (sel->unk7C < 0) {
                sel->unk7C = 0;
            }
            if (sel->unk7C > 4) {
                sel->unk7C = 4;
            }
            pos.x -= sel->unk20.x;
            pos.y -= sel->unk20.y;
            pos.z -= sel->unk20.z;
            if (lbl_1_bss_30 < 1 || lbl_1_bss_E0[lbl_1_bss_20[3]] != obj) {
                sel->unk20.x *= 0.25f;
                sel->unk20.y *= 0.25f;
                sel->unk20.z *= 0.25f;
            }
            fn_1_8094(obj, pos.x, pos.y, pos.z);
        }
        target = M540SelXTbl[sel->unk74];
        if (target < sel->unk20.x) {
            t = sel->unk20.x - 0.2f;
            sel->unk20.x = t;
            if (t < target) {
                sel->unk20.x = target;
            }
        }
        if (target > sel->unk20.x) {
            t = sel->unk20.x + 0.2f;
            sel->unk20.x = t;
            if (t > target) {
                sel->unk20.x = target;
            }
        }
        sel->unk20.y = 0.0f;
        target = M540SelEffYTbl[sel->unk7C];
        if (pos.y - 6.0f >= target) {
            sel->unk20.y = -6.0f;
        }
        if (6.0f + pos.y <= target) {
            sel->unk20.y = 6.0f;
        }
        sel->unk20.z = 0.0f;
        target = M540SelEffZTbl[sel->unk78];
        if (pos.z - 4.0f >= target) {
            sel->unk20.z = -4.0f;
        }
        if (4.0f + pos.z <= target) {
            sel->unk20.z = 4.0f;
        }
        break;
    }
    if (sel->unk94 > 0) {
        sel->unk94--;
    }
    if (sel->unk90 != -1) {
        HuAudFXPanning(sel->unk90, fn_1_110A8(pos));
        HuAudFXVolSet(sel->unk90, fn_1_10F44(pos));
    }
}

static const int M540SelRadOfsTbl[5] = { -20, 0, 0, 0, 0 }; // lbl_1_rodata_8F0

// same body as fn_1_124C4; the original inlined the sphere test here
static inline BOOL M540SphereHit(MathSphere *a, MathSphere *b)
{
    float dx = a->center.x - b->center.x;
    float dy = a->center.y - b->center.y;
    float dz = a->center.z - b->center.z;
    float r = a->radius + b->radius;
    return ((dx * dx) + (dy * dy) + (dz * dz) < (r * r)) ? TRUE : FALSE;
}

int fn_1_B600(M540Obj *obj)
{
    MathSphere a;
    MathSphere b;
    Mtx mtx;
    int ret;
    M540Obj *item;
    M540Obj *o;
    int i;
    M540Sel *sel;

    ret = 0;
    if (lbl_1_bss_DC == obj) {
        return 0;
    }
    Hu3DModelObjMtxGet(obj->model, fn_1_8438(obj), mtx);
    sel = &obj->d.sel;
    a.center.x = mtx[0][3] + (float)M540SelRadOfsTbl[sel->type];
    a.center.y = mtx[1][3];
    a.center.z = mtx[2][3];
    a.radius = 140.0f;
    if (!(a.center.x > lbl_1_bss_34 - 1500.0f) || !(a.center.x < 1500.0f + lbl_1_bss_34)) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        item = fn_1_CB34(lbl_1_bss_CC[i]);
        if (item != obj) {
            Hu3DModelObjMtxGet(item->model, fn_1_8438(item), mtx);
            sel = &obj->d.sel;
            b.center.x = mtx[0][3] + (float)M540SelRadOfsTbl[sel->type];
            b.center.y = mtx[1][3];
            b.center.z = mtx[2][3];
            b.radius = 140.0f;
            if (M540SphereHit(&a, &b)) {
                if (b.center.y > a.center.y) {
                    if (sel->unk7C < 4) {
                        sel->unk84 = 100;
                        sel->unk7C++;
                    }
                } else if (b.center.y < a.center.y && sel->unk7C > 0) {
                    sel->unk84 = 100;
                    sel->unk7C--;
                }
                if (obj->state == 3) {
                    if (lbl_1_bss_E0[lbl_1_bss_20[3]] != obj) {
                        fn_1_9008(obj, 1, 0);
                    } else if (lbl_1_bss_30 < 1) {
                        fn_1_9008(obj, 0, 0);
                    }
                }
                return 1;
            }
        }
    }
    b.radius = 50.0f;
    for (i = 0; i < 4; i++) {
        o = lbl_1_bss_70[i];
        if (o->state == 1) {
            M540PosGetF(o, &b.center.x, &b.center.y, &b.center.z);
            if (M540SphereHit(&a, &b)) {
                if (obj->state == 3) {
                    if (lbl_1_bss_E0[lbl_1_bss_20[3]] == obj) {
                        fn_1_9008(obj, 3, 0);
                    } else {
                        fn_1_9008(obj, 3, 1);
                    }
                }
                fn_1_FCB8(o);
                ret = 1;
            }
        }
    }
    return ret;
}

s16 fn_1_BCD4(M540Obj *obj)
{
    M540Sel *sel = &obj->d.sel;

    return sel->unk8C;
}

static const u32 M540PlrMotTbl[13][7] = { // lbl_1_rodata_120
    {0x008C0000, 0x008C0001, 0x008C0002, 0x008C0003, 0x008C0004, 0x008C0030, 0x008C0052 },
    {0x00330000, 0x00330001, 0x00330002, 0x00330003, 0x00330004, 0x00330030, 0x00330052 },
    {0x00B70000, 0x00B70001, 0x00B70002, 0x00B70003, 0x00B70004, 0x00B70030, 0x00B70052 },
    {0x00ED0000, 0x00ED0001, 0x00ED0002, 0x00ED0003, 0x00ED0004, 0x00ED0030, 0x00ED0052 },
    {0x00E60000, 0x00E60001, 0x00E60002, 0x00E60003, 0x00E60004, 0x00E60030, 0x00E60052 },
    {0x00170000, 0x00170001, 0x00170002, 0x00170003, 0x00170004, 0x00170030, 0x00170052 },
    {0x00E00000, 0x00E00001, 0x00E00002, 0x00E00003, 0x00E00004, 0x00E00030, 0x00E00052 },
    {0x002D0000, 0x002D0001, 0x002D0002, 0x002D0003, 0x002D0004, 0x002D0030, 0x002D0052 },
    {0x00C90000, 0x00C90001, 0x00C90002, 0x00C90003, 0x00C90004, 0x00C90030, 0x00C90052 },
    {0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B00030, 0x00B00052 },
    {0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B00030, 0x00B00052 },
    {0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B00030, 0x00B00052 },
    {0x00B00000, 0x00B00001, 0x00B00002, 0x00B00003, 0x00B00004, 0x00B00030, 0x00B00052 },
};

M540Player *fn_1_BCF0(int playerNo)
{
    M540Player *player;
    M540PlrData *plr;
    s16 model;

    player = fn_1_13A40(0x1001, 0x2000, playerNo, 7, (u32 *)M540PlrMotTbl, 6, lbl_1_data_D8, 8);
    Hu3DModelCameraSet(player->obj.model, 5);
    CharEffectLayerSet(1);
    CharMotionUpdateSet(player->charNo, ((u32 *)M540PlrMotTbl)[player->charNo * 7 + 6], 0);
    player->obj.visible = 1;
    Hu3DModelAttrReset(player->obj.model, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(player->obj.model);
    model = player->obj.model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    plr = &player->obj.d.plr;
    plr->vel.x = 0.0f;
    plr->vel.y = 0.0f;
    plr->vel.z = 0.0f;
    plr->item = NULL;
    player->obj.motion = 0;
    Hu3DMotionShiftSet(player->obj.model, player->obj.motions[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    player->obj.state = 0;
    return player;
}

void fn_1_BE5C(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_BE68(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_BF10(M540Obj *obj, Vec *target, int frames)
{
    M540PlrData *plr = &obj->d.plr;

    plr->target = *target;
    plr->frames = frames;
    obj->state = 1;
}

// the original inlined the 2D circle test here (same body as fn_1_11868)
static inline BOOL M540CircleHit(MathCircle *a, MathCircle *b)
{
    float dx = a->center.x - b->center.x;
    float dy = a->center.y - b->center.y;
    float r = a->radius + b->radius;
    return ((dx * dx) + (dy * dy) < (r * r)) ? TRUE : FALSE;
}

void fn_1_BF4C(M540Obj *obj)
{
    M540PlrData *plr = &obj->d.plr;
    MathCircle a;
    MathCircle b;
    float x;
    float y;
    float z;

    M540PosGetF(obj, &x, &y, &z);
    plr->vel.x = (plr->target.x - x) / plr->frames;
    plr->vel.z = (plr->target.z - z) / plr->frames;
    plr->vel.y = 0.0f;
    while (1) {
        fn_1_C2CC(obj);
        M540PosGetF(obj, &x, &y, &z);
        a.center.x = plr->target.x;
        a.center.y = plr->target.z;
        a.radius = 10.0f;
        b.center.x = x;
        b.center.y = z;
        if (plr->vel.x > plr->vel.z) {
            b.radius = plr->vel.x;
        } else {
            b.radius = plr->vel.z;
        }
        if (M540CircleHit(&a, &b)) {
            break;
        }
        M540_WAIT(1);
    }
    plr->vel.x = 0.0f;
    plr->vel.y = 0.0f;
    plr->vel.z = 0.0f;
    x = plr->target.x;
    y = plr->target.y;
    z = plr->target.z;
    obj->pos.x = x;
    obj->pos.y = y;
    obj->pos.z = z;
    Hu3DModelPosSet(obj->model, x, y, z);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    if (obj->state == 1) {
        obj->state = 0;
    }
}

// the original inlined the angle interpolation here (same body as fn_1_15444)
static inline float M540AngLerp(float a, float b, float t)
{
    float diff;
    float res;

    diff = fmod(b - a, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    res = fmod(a + (diff * t), 360.0);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

void fn_1_C2CC(M540Obj *obj)
{
    Vec pos;
    float rx;
    float ry;
    float rz;
    float len;
    int mot;
    int old;
    M540PlrData *plr = &obj->d.plr;

    M540PosGetF(obj, &pos.x, &pos.y, &pos.z);
    M540RotGetF(obj, &rx, &ry, &rz);
    mot = 0;
    len = sqrtf(plr->vel.x * plr->vel.x + plr->vel.z * plr->vel.z);
    if (len >= 0.4f) {
        if (len >= 10.0f) {
            plr->vel.x /= len;
            plr->vel.z /= len;
            len = 10.0f;
            plr->vel.x *= len;
            plr->vel.z *= len;
        }
        ry = M540AngLerp(ry, HuAtan(plr->vel.x, plr->vel.z), 0.4f);
        if (len >= 8.0f) {
            mot = 2;
        } else {
            mot = 1;
        }
    }
    pos.x += plr->vel.x;
    pos.z += plr->vel.z;
    pos.y += plr->vel.y;
    M540PosSet(obj, pos.x, pos.y, pos.z);
    M540RotSet(obj, rx, ry, rz);
    old = obj->motion;
    if (mot != old) {
        M540MotShift(obj, mot, 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    }
    CharModelVoicePanSet(((M540Player *)obj)->charNo, fn_1_110A8(pos));
}

void fn_1_C7DC(M540Obj *obj, int slot)
{
    M540PlrData *plr = &obj->d.plr;

    plr->slot = slot;
    obj->state = 2;
}

void fn_1_C800(M540Obj *obj)
{
    M540PlrData *plr = &obj->d.plr;

    plr->target.x = -13550.0f + 200.0f * plr->slot;
    plr->target.y = 0.0f;
    plr->target.z = 500.0f;
    plr->frames = 120;
    fn_1_BF4C(obj);
    plr->target.z = 470.0f;
    plr->frames = 10;
    fn_1_BF4C(obj);
    obj->state = 0;
}

void fn_1_C8D8(M540Obj *obj, M540Obj *item)
{
    M540Player *player = (M540Player *)obj;
    M540PlrData *plr = &obj->d.plr;
    M540Sel *sel = &item->d.sel;

    Hu3DModelPosSet(obj->model, obj->pos.x = 0.0f, obj->pos.y = 0.0f, obj->pos.z = 0.0f);
    plr->item = item;
    sel->unk0 = obj;
    CharMotionVoiceOnSet(player->charNo, ((u32 *)M540PlrMotTbl)[player->charNo * 7 + 6], 0);
    obj->motion = 6;
    Hu3DMotionShiftSet(obj->model, obj->motions[6], 0.0f, 0.0f, HU3D_MOTATTR_PAUSE);
    Hu3DModelHookSet(item->model, fn_1_8438(item), obj->model);
    Hu3DModelRotSet(obj->model, obj->rot.x = 0.0f, obj->rot.y = 90.0f, obj->rot.z = 0.0f);
    obj->state = 5;
}

void fn_1_CA30(M540Player *player)
{
    float rot;
    M540Obj *item;
    float unused;

    rot = 0.0f;
    unused = 90.0f;
    if (player->charNo == 8) {
        rot = 20.0f;
    }
    item = fn_1_CB34(player);
    while (1) {
        M540_WAIT(1);
    }
}

M540Obj *fn_1_CB34(M540Player *player)
{
    M540PlrData *plr = &player->obj.d.plr;

    return plr->item;
}

void fn_1_CB50(M540Obj *obj)
{
    obj->state = 3;
}

void fn_1_CB5C(M540Obj *obj)
{
    M540Player *player = (M540Player *)obj;
    M540PlrData *plr = &obj->d.plr;
    M540Obj *item;
    Mtx mtx;
    Vec cur;
    Vec start;
    Vec end;
    float rotStart;
    float rotEnd;
    float rot;
    float s;
    float t;

    CharModelFxFlagSet(player->charNo, 1);
    item = plr->item;
    Hu3DModelObjMtxGet(item->model, fn_1_8438(item), mtx);
    cur.x = mtx[0][3];
    cur.y = mtx[1][3];
    cur.z = mtx[2][3];
    Hu3DModelHookReset(item->model);
    Hu3DModelPosSet(obj->model, obj->pos.x = cur.x, obj->pos.y = cur.y, obj->pos.z = cur.z);
    end.x = lbl_1_bss_38;
    end.z = 220.0f + mtx[2][3];
    end.y = 0.0f;
    rotEnd = 0.0f;
    obj->motion = 3;
    Hu3DMotionShiftSet(obj->model, obj->motions[3], 0.0f, 8.0f, 0);
    Hu3DModelRotSet(obj->model, obj->rot.x = 0.0f, obj->rot.y = 45.0f, obj->rot.z = 0.0f);
    t = 0.0f;
    start.x = cur.x;
    start.y = cur.y;
    start.z = cur.z;
    rotStart = 45.0f;
    while (1) {
        s = HuSin(180.0f * t);
        s = s * s;
        cur.x = start.x + t * (end.x - start.x);
        cur.z = start.z + t * (end.z - start.z);
        cur.y = start.y + 180.0f * s;
        rot = rotStart + t * (rotEnd - rotStart);
        if (t < 0.5f && cur.y < start.y) {
            cur.y = start.y;
        }
        Hu3DModelRotSet(obj->model, obj->rot.x = 0.0f, obj->rot.y = rot, obj->rot.z = 0.0f);
        Hu3DModelPosSet(obj->model, obj->pos.x = cur.x, obj->pos.y = cur.y, obj->pos.z = cur.z);
        t += 0.04f;
        if (t >= 1.0f) {
            break;
        }
        M540_WAIT(1);
    }
    cur.y = 0.0f;
    Hu3DModelPosSet(obj->model, obj->pos.x = cur.x, obj->pos.y = cur.y, obj->pos.z = cur.z);
    obj->motion = 4;
    Hu3DMotionShiftSet(obj->model, obj->motions[4], 0.0f, 8.0f, 0);
    M540_WAIT(20);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 8.0f, 0);
    obj->state = 0;
}

void fn_1_D09C(M540Obj *obj)
{
    obj->state = 4;
}

void fn_1_D0A8(M540Obj *obj)
{
    M540Player *player = (M540Player *)obj;

    CharModelFxFlagSet(player->charNo, 1);
    obj->motion = 5;
    Hu3DMotionShiftSet(obj->model, obj->motions[5], 0.0f, 8.0f, 0);
    while (1) {
        M540_WAIT(1);
    }
}

static const u32 M540RailMotTbl[3] = { 0x62000D, 0x62000E, 0x62000F }; // lbl_1_rodata_924

M540Obj *fn_1_D1A0(void)
{
    M540Obj *obj;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, 0x62000C, 3, (u32 *)M540RailMotTbl, 1, NULL);
    Hu3DModelCameraSet(obj->model, 4);
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    Hu3DModelShadowSet(obj->model);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    return obj;
}

void fn_1_D280(M540Obj *obj)
{
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->state = 0;
}

void fn_1_D2E8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_D390(M540Obj *obj)
{
    obj->motion = 2;
    Hu3DMotionShiftSet(obj->model, obj->motions[2], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->state = 1;
}

void fn_1_D3F8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

static const u32 M540HudSprTbl[19] = { // lbl_1_rodata_930
    0x00620075, 0x00620076, 0x00620077, 0x00620078, 0x00620079, 0x00620074, 0x0096000E, 0x0096000F, 0x00960010,
    0x00960011, 0x00960012, 0x00960014, 0x00960015, 0x00960016, 0x00960017, 0x00960018, 0x00960019, 0x0096001A,
    0x0096001B,
};

// the original inlined the fn_1_12F80 constructor here
static inline M540Base *M540BaseNew(int prio, u32 stackSize, int numFuncs, M540StateFunc *funcs)
{
    M540Base *obj;
    int i;

    obj = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Base), HU_MEMNUM_OVL);
    obj->state = 0;
    obj->prevState = 0;
    obj->numFuncs = numFuncs;
    obj->unkC = 0;
    obj->funcs = HuMemDirectMallocNum(HEAP_HEAP, numFuncs * 4, HU_MEMNUM_OVL);
    for (i = 0; i < numFuncs; i++) {
        obj->funcs[i] = (M540StateFunc)fn_1_1315C;
    }
    obj->proc = HuPrcChildCreate(fn_1_130F4, (u16)prio, stackSize, 0, HuPrcCurrentGet());
    obj->proc->property = obj;
    if (funcs != NULL) {
        for (i = 0; i < numFuncs; i++) {
            if (funcs[i] != NULL) {
                obj->funcs[i] = funcs[i];
            }
        }
    }
    return obj;
}

M540Base *fn_1_D4A0(void)
{
    M540Base *obj;
    s16 *spr;
    int i;

    obj = M540BaseNew(0x1000, 0x2000, 1, NULL);
    spr = (s16 *)obj->ext;
    for (i = 0; i < 19; i++) {
        spr[i] = espEntry(M540HudSprTbl[i], 0, 0);
        espDispOff(spr[i]);
        espDrawNoSet(spr[i], 0x40);
    }
    return obj;
}

void fn_1_7A24(M540Obj *obj, int arg)
{
    M540Hud *hud = &obj->d.hud;

    hud->unk8 = arg;
    obj->state = 3;
}

void fn_1_7A48(M540Obj *obj)
{
    M540Hud *hud = &obj->d.hud;
    s16 model;
    int i;

    switch (hud->unk8) {
        case 0:
            Hu3DModelAttrSet(hud->mdl[4], HU3D_ATTR_DISPOFF);
            model = hud->mdl[3];
            Hu3DMotionTimeSet(model, 0.0f);
            Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
            M540_WAIT(0x1E);
            break;
        case 1:
            for (i = 0; i < 0xD; i++) {
                Hu3DModelAttrSet(hud->mdl[i + 5], HU3D_ATTR_DISPOFF);
            }
            Hu3DModelAttrSet(hud->mdl[3], HU3D_ATTR_DISPOFF);
            model = hud->mdl[4];
            Hu3DMotionTimeSet(model, 0.0f);
            Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
            M540_WAIT(0x1E);
            break;
    }
    obj->state = 0;
}

static const u32 M540HudMesTbl[4][3] = { // lbl_1_rodata_97C
    { 0x00400005, 0x00400006, 0x00400007 },
    { 0x00400008, 0x00400009, 0x0040000A },
    { 0x0040000B, 0x0040000C, 0x0040000D },
    { 0x0040000E, 0x0040000F, 0x00400010 },
};

void fn_1_D61C(M540Base *base)
{
    M540Hud *hud = &lbl_1_bss_F4->d.hud;
    M540Win *win;
    int j;
    M540HudSprite *hs;
    int i;
    s16 id;
    int type;
    int rnd;
    u32 mess;
    int flags[4][3];

    Hu3DModelLayerSet(hud->mdl[0], 1);
    Hu3DModelLayerSet(hud->mdl[1], 1);
    Hu3DModelLayerSet(hud->mdl[2], 5);
    Hu3DModelLayerSet(hud->mdl[3], 4);
    Hu3DModelLayerSet(hud->mdl[4], 4);
    Hu3DModelLayerSet(hud->mdl[5], 3);
    Hu3DModelLayerSet(hud->mdl[6], 3);
    Hu3DModelLayerSet(hud->mdl[7], 3);
    Hu3DModelLayerSet(hud->mdl[8], 3);
    Hu3DModelLayerSet(hud->mdl[9], 3);
    Hu3DModelLayerSet(hud->mdl[10], 3);
    Hu3DModelLayerSet(hud->mdl[11], 3);
    Hu3DModelLayerSet(hud->mdl[12], 3);
    Hu3DModelLayerSet(hud->mdl[13], 3);
    Hu3DModelLayerSet(hud->mdl[14], 3);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            flags[i][j] = 1;
        }
    }
    hs = (M540HudSprite *)base->ext;
    for (j = 0; j < 5; j++) {
        id = hs->spr[j];
        espPosSet(id, 160.0f, 91.0f + 52.0f * j);
        espDispOn(id);
        espScaleSet(id, 1.0f, 1.0f);
    }
    for (j = 0; j < 5; j++) {
        type = fn_1_84A0(lbl_1_bss_E0[j]);
        do {
            rnd = frandmod(3);
        } while (flags[type][rnd] == 0);
        flags[type][rnd] = 0;
        hs->win[j] = M540WinNew(0x170, 0x28);
        win = hs->win[j];
        HuWinBGTPLvlSet(win->win, 0.0f);
        HuWinDrawNoSet(win->win, 0x40);
        M540WinPos(win, 200.0f, 71.0f + 52.0f * j);
        M540WinOn(win);
        HuWinMesSpeedSet(win->win, 0);
        HuWinMesColSet(win->win, 0);
        mess = M540HudMesTbl[type][rnd];
        M540WinMes(win, mess);
        HuWinScaleSet(win->win, 1.0f, 1.0f);
    }
    fn_1_78DC(lbl_1_bss_F4, 0);
}

void fn_1_DB50(M540Base *base)
{
    M540HudSprite *hs;
    M540Hud *hud;
    int i;

    hs = (M540HudSprite *)base->ext;
    for (i = 0; i < 0x13; i++) {
        espDispOff(hs->spr[i]);
    }
    for (i = 0; i < 5; i++) {
        M540WinKill(hs->win[i]);
    }
    hud = &lbl_1_bss_F4->d.hud;
    Hu3DModelLayerSet(hud->mdl[0], 0);
    Hu3DModelLayerSet(hud->mdl[1], 0);
    Hu3DModelLayerSet(hud->mdl[2], 0);
    Hu3DModelLayerSet(hud->mdl[3], 0);
    Hu3DModelLayerSet(hud->mdl[4], 0);
    Hu3DModelLayerSet(hud->mdl[5], 0);
    Hu3DModelLayerSet(hud->mdl[6], 0);
    Hu3DModelLayerSet(hud->mdl[7], 0);
    Hu3DModelLayerSet(hud->mdl[8], 0);
    Hu3DModelLayerSet(hud->mdl[9], 0);
    Hu3DModelLayerSet(hud->mdl[10], 0);
    Hu3DModelLayerSet(hud->mdl[11], 0);
    Hu3DModelLayerSet(hud->mdl[12], 0);
    Hu3DModelLayerSet(hud->mdl[13], 0);
    Hu3DModelLayerSet(hud->mdl[14], 0);
    fn_1_78DC(lbl_1_bss_F4, 1);
}

static const u32 M540DecoModelTbl[4] = { 0x0062006B, 0x0062006C, 0x0062006D, 0x0062006E }; M540Obj *fn_1_DDF8(int type)
{
    M540Obj *obj;
    s16 model;
    M540Deco *deco;

    obj = fn_1_13174(0x1000, 0x2000, M540DecoModelTbl[type], 0, NULL, 2, lbl_1_data_F8);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_NOCULL);
    Hu3DModelCameraSet(obj->model, 4);
    deco = &obj->d.deco;
    deco->type = type;
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    return obj;
}

void fn_1_DECC(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_DED8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_DF80(M540Obj *obj)
{
    obj->state = 1;
}

void fn_1_DF8C(M540Obj *obj)
{
    float z;
    float y;
    float x;
    int rnd;

    rnd = frandmod(0x50);
    Hu3DMotionTimeSet(obj->model, rnd);
    while (1) {
        M540PosGetF(obj, &x, &y, &z);
        x += 1.0f;
        M540PosSet(obj, x, y, z);
        M540_WAIT(1);
    }
}

static const u32 M540Deco2ModelTbl[2] = { 0x0062006F, 0x00620070 }; // lbl_1_rodata_9C0
static const u32 M540Deco2SubTbl[2] = { 0x00620064, 0x00620065 }; // lbl_1_rodata_9C8

M540Obj *fn_1_E124(int type)
{
    M540Obj *obj;
    M540Deco *deco;
    s16 model;
    int i;

    obj = fn_1_13174(0x1000, 0x2000, M540Deco2ModelTbl[type], 0, NULL, 2, lbl_1_data_110);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_ZWRITE_OFF);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_NOCULL);
    Hu3DModelCameraSet(obj->model, 4);
    deco = &obj->d.deco;
    deco->type = type;
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    if (type == 0) {
        for (i = 0; i < 2; i++) {
            deco->mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(M540Deco2SubTbl[i], HU_MEMNUM_OVL, HEAP_MODEL));
            Hu3DModelCameraSet(deco->mdl[i], 4);
            Hu3DModelAttrSet(deco->mdl[i], HU3D_ATTR_NOCULL);
            Hu3DModelAttrSet(deco->mdl[i], HU3D_MOTATTR_LOOP);
        }
        Hu3DMotionSpeedSet(deco->mdl[0], 0.2f);
    }
    return obj;
}

void fn_1_E294(M540Obj *obj, float x, float y, float z)
{
    M540Deco *deco = &obj->d.deco;

    Hu3DModelPosSet(obj->model, obj->pos.x = x, obj->pos.y = y, obj->pos.z = z);
    if (deco->type == 0) {
        Hu3DModelPosSet(deco->mdl[0], x, 90.0f + y, z);
        Hu3DModelPosSet(deco->mdl[1], x - 500.0f, 900.0f + y, z);
    }
}

void fn_1_E37C(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_E388(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_E430(M540Obj *obj)
{
    obj->state = 1;
}

void fn_1_E43C(M540Obj *obj)
{
    float z;
    float y;
    float x;

    while (1) {
        M540PosGetF(obj, &x, &y, &z);
        x += 2.0f;
        fn_1_E294(obj, x, y, z);
        M540_WAIT(1);
    }
}

static const u32 M540SaoMotTbl[1] = { 0x00620072 }; // lbl_1_rodata_9D4

M540Obj *fn_1_E5F8(void)
{
    M540Obj *obj;
    M540HookHolder *holder;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, 0x620071, 1, (u32 *)M540SaoMotTbl, 3, lbl_1_data_118);
    Hu3DModelCameraSet(obj->model, 4);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_NOCULL);
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    Hu3DModelShadowSet(obj->model);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    holder = &obj->d.holder;
    holder->mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0x620073, HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelShadowSet(holder->mdl);
    Hu3DModelHookSet(obj->model, lbl_1_data_124, holder->mdl);
    return obj;
}

void fn_1_E72C(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_E738(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_E7E0(M540Obj *obj)
{
    obj->state = 1;
}

void fn_1_E7EC(M540Obj *obj)
{
    float z;
    float y;
    float x;
    float baseY;
    float newY;
    float dt;
    float t;

    M540PosGetF(obj, &x, &y, &z);
    baseY = y;
    dt = 0.008333334f;
    t = 0.0f;
    while (1) {
        M540PosGetF(obj, &x, &y, &z);
        newY = baseY + 40.0 * HuSin(360.0f * t);
        t += dt;
        if (t >= 1.0f) {
            t = 0.0f;
        }
        if (x < 1200.0f + lbl_1_bss_34) {
            x = 1200.0f + lbl_1_bss_34;
        }
        M540PosSet(obj, x, newY, z);
        M540_WAIT(1);
    }
}

void fn_1_EA90(M540Obj *obj)
{
    obj->state = 2;
}

void fn_1_EA9C(M540Obj *obj)
{
    Vec cur;
    Vec to;
    Vec pos;
    Vec rot;
    Vec rotTo;
    Vec rotNew;
    float dt;
    float t;

    M540PosGetF(obj, &cur.x, &cur.y, &cur.z);
    M540RotGetF(obj, &rot.x, &rot.y, &rot.z);
    to.x = 100.0f + lbl_1_bss_38;
    to.y = 800.0f + cur.y;
    to.z = 2400.0f;
    rotTo.y = -170.0f;
    dt = 0.01f;
    t = 0.0f;
    while (1) {
        pos.x = cur.x + t * (to.x - cur.x);
        pos.y = cur.y + t * (to.y - cur.y);
        pos.y = pos.y - 400.0 * HuSin(180.0f * t);
        pos.z = cur.z + t * (to.z - cur.z);
        rotNew.y = rot.y + t * (rotTo.y - rot.y);
        t += dt;
        if (t >= 1.0f) {
            break;
        }
        M540RotSet(obj, 0.0f, rotNew.y, 0.0f);
        M540PosSet(obj, pos.x, pos.y, pos.z);
        M540_WAIT(1);
    }
    obj->state = 0;
}

// camera controller object (2 states)
M540Base *fn_1_EDE4(void)
{
    return M540BaseNew(0x1000, 0x2000, 2, lbl_1_data_134);
}

void fn_1_EF30(M540Base *obj)
{
    obj->state = 0;
}

void fn_1_EF3C(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_EFE4(M540Base *obj)
{
    obj->state = 1;
}

void fn_1_EFF0(void)
{
    HuVecF center;
    HuVecF rot;
    float z;
    float y;
    float x;
    float zoom;

    while (1) {
        center = lbl_1_bss_138->view[0].center;
        rot = lbl_1_bss_138->view[0].rot;
        zoom = lbl_1_bss_138->view[0].zoom;
        M540PosGetF(lbl_1_bss_DC, &x, &y, &z);
        if (center.x < 300.0f + x) {
            center.x = 300.0f + x;
            lbl_1_bss_38 = 300.0f + x;
        }
        M540CamMove(lbl_1_bss_138, &center, &rot, &zoom, 1);
        M540_WAIT(1);
    }
}

static const u32 M540TrainModelTbl[2] = { 0x00620013, 0x0062000C }; // lbl_1_rodata_9F8
static const u32 M540TrainMotTbl[2][2] = { { 0x00620014, 0x00620015 }, { 0x00620011, 0x00620012 } }; // lbl_1_rodata_A00

M540Obj *fn_1_F53C(int type)
{
    M540Obj *obj;
    s16 model;
    M540Deco *deco;

    obj = fn_1_13174(0x1000, 0x2000, M540TrainModelTbl[type], 2, (u32 *)M540TrainMotTbl[type], 2, lbl_1_data_13C);
    Hu3DModelCameraSet(obj->model, 4);
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_NOCULL);
    deco = &obj->d.deco;
    deco->type = type;
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 0.0f, HU3D_MOTATTR_LOOP);
    return obj;
}

void fn_1_F640(M540Obj *obj)
{
    obj->motion = 0;
    Hu3DMotionShiftSet(obj->model, obj->motions[0], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->state = 0;
}

void fn_1_F6A8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_F750(M540Obj *obj)
{
    obj->motion = 1;
    Hu3DMotionShiftSet(obj->model, obj->motions[1], 0.0f, 8.0f, HU3D_MOTATTR_LOOP);
    obj->state = 1;
}

void fn_1_F7B8(void)
{
    while (1) {
        M540_WAIT(1);
    }
}

M540Obj *fn_1_F860(void)
{
    M540Obj *obj;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, 0x620091, 0, NULL, 3, lbl_1_data_144);
    Hu3DModelCameraSet(obj->model, 4);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    Hu3DModelScaleSet(obj->model, obj->scale.x = 0.4f, obj->scale.y = 0.4f, obj->scale.z = 0.4f);
    return obj;
}

void fn_1_F924(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_F930(M540Obj *obj)
{
    obj->visible = 0;
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_F9F8(M540Obj *obj, float x, float y, float z)
{
    &x;
    &y;
    &z;
    Hu3DModelPosSet(obj->model, obj->pos.x = x, obj->pos.y = y, obj->pos.z = z);
    Hu3DModelRotSet(obj->model, obj->rot.x = 0.0f, obj->rot.y = -90.0f, obj->rot.z = 0.0f);
    obj->state = 1;
}

void fn_1_FA8C(M540Obj *obj)
{
    Vec pan;
    Vec vol;
    float z;
    float y;
    float x;
    int se;

    se = HuAudFXPlay(0x806);
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    while (1) {
        M540PosGetF(obj, &x, &y, &z);
        x -= 16.0f;
        M540PosSet(obj, x, y, z);
        if (x < lbl_1_bss_38 - 2000.0f) {
            break;
        }
        pan.x = x;
        pan.y = y;
        pan.z = z;
        HuAudFXPanning(se, fn_1_110A8(pan));
        vol.x = x;
        vol.y = y;
        vol.z = z;
        HuAudFXVolSet(se, fn_1_10F44(vol));
        M540_WAIT(1);
    }
    HuAudFXStop(se);
    obj->visible = 0;
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
    obj->state = 0;
}

void fn_1_FCB8(M540Obj *obj)
{
    obj->state = 2;
}

void fn_1_FCC4(M540Obj *obj)
{
    Vec pos;
    float z;
    float y;
    float x;
    int i;

    M540PosGetF(obj, &x, &y, &z);
    fn_1_102F4(x - 80.0f, 20.0f + y, 200.0f + z);
    pos.x = x;
    pos.y = y;
    pos.z = z;
    fn_1_111B8(0x805, pos);
    for (i = 0; i < 0x5A; i++) {
        M540PosGetF(obj, &x, &y, &z);
        y -= 40.0f;
        if (y < -3000.0f) {
            y = -3000.0f;
        }
        M540PosSet(obj, x, y, z);
        M540_WAIT(1);
    }
    obj->state = 0;
}

void fn_1_FF14(float y, float z)
{
    float x;
    int i;

    &y;
    &z;
    x = 2000.0f + lbl_1_bss_38;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_70[i]->state == 0) {
            fn_1_F9F8(lbl_1_bss_70[i], x, y, z);
            return;
        }
    }
}

M540Obj *fn_1_10020(void)
{
    M540Obj *obj;
    s16 model;

    obj = fn_1_13174(0x1000, 0x2000, 0x620067, 0, NULL, 2, lbl_1_data_150);
    Hu3DModelCameraSet(obj->model, 4);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    return obj;
}

void fn_1_100AC(M540Obj *obj)
{
    obj->state = 0;
}

void fn_1_100B8(M540Obj *obj)
{
    obj->visible = 0;
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_PAUSE);
    while (1) {
        M540_WAIT(1);
    }
}

void fn_1_10190(M540Obj *obj, float x, float y, float z)
{
    // the original keeps the float parameters in memory (their address is taken)
    &x;
    &y;
    &z;
    Hu3DModelPosSet(obj->model, obj->pos.x = x, obj->pos.y = y, obj->pos.z = z);
    obj->state = 1;
}

void fn_1_101EC(M540Obj *obj)
{
    s16 model;
    int i;

    Hu3DMotionTimeSet(obj->model, 0.0f);
    model = obj->model;
    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
    for (i = 0; i < 0x3C; i++) {
        M540_WAIT(1);
    }
    obj->state = 0;
}

void fn_1_102F4(float x, float y, float z)
{
    int i;

    &x;
    &y;
    &z;
    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_60[i]->state == 0) {
            fn_1_10190(lbl_1_bss_60[i], x, y, z);
            return;
        }
    }
}

int fn_1_103A0(void)
{
    return lbl_1_bss_1C;
}

void fn_1_103B0(s16 model)
{
    s16 mdl;
    HUPROCESS *proc;

    mdl = model;
    proc = HuPrcChildCreate(fn_1_10404, 0xFF0, 0x1000, 0, HuPrcCurrentGet());
    proc->property = (void *)(int)mdl;
}

void fn_1_10404(void)
{
    float t;
    float dt;
    s16 model;

    t = 0.0f;
    dt = 0.011111111f;
    model = (s16)(int)HuPrcCurrentGet()->property;
    do {
        Hu3DModelTPLvlSet(model, 1.0f - t);
        HuPrcVSleep();
        t += dt;
    } while (!(t >= 1.0f));
    Hu3DModelAttrSet(model, HU3D_ATTR_DISPOFF);
    HuPrcEnd();
}

void fn_1_104B4(s16 model)
{
    s16 mdl;

    mdl = model;
    HuPrcChildCreate(fn_1_10508, 0xFF0, 0x1000, 0, HuPrcCurrentGet())->property = (void *)mdl;
}

void fn_1_10508(void)
{
    float t;
    float dt;
    s16 model;

    t = 0.0f;
    dt = 0.016666668f;
    model = (s16)(int)HuPrcCurrentGet()->property;
    Hu3DModelAttrReset(model, HU3D_ATTR_DISPOFF);
    do {
        Hu3DModelTPLvlSet(model, t);
        HuPrcVSleep();
        t += dt;
    } while (!(t >= 1.0f));
    Hu3DModelTPLvlSet(model, 1.0f);
    HuPrcEnd();
}

void fn_1_105C0(s16 model)
{
    s16 mdl;

    mdl = model;
    HuPrcChildCreate(fn_1_10614, 0xFF0, 0x1000, 0, HuPrcCurrentGet())->property = (void *)mdl;
}

void fn_1_10614(void)
{
    float t;
    float dt;
    s16 spr;

    t = 0.0f;
    dt = 0.016666668f;
    spr = (s16)(int)HuPrcCurrentGet()->property;
    espDispOn(spr);
    do {
        espTPLvlSet(spr, t);
        HuPrcVSleep();
        t += dt;
    } while (!(t >= 1.0f));
    espTPLvlSet(spr, 1.0f);
    HuPrcEnd();
}

M540Part *fn_1_106C8(void)
{
    M540Part *part;
    HU3DMODEL *m;
    HU3DPARTICLE *pp;

    part = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Part), HU_MEMNUM_OVL);
    part->active = 0;
    part->anim = HuSprAnimRead(HuDataSelHeapReadNum(0x210002, HU_MEMNUM_OVL, HEAP_MODEL));
    part->mdl = Hu3DParticleCreate(part->anim, 0x20);
    Hu3DParticleBlendModeSet(part->mdl, 0);
    Hu3DModelScaleSet(part->mdl, 1.0f, 1.0f, 1.0f);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    pp->work = part;
    Hu3DParticleHookSet(part->mdl, fn_1_107B4);
    fn_1_10814(part);
    return part;
}

void fn_1_107B4(HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
    lbl_1_data_158[particleP->dataCnt](particleP->work, modelP, particleP, mtx);
}

void fn_1_10814(M540Part *part)
{
    HU3DPARTICLE *pp;
    HU3DMODEL *m;

    Hu3DModelAttrSet(part->mdl, 1);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    pp->dataCnt = 0;
}

void fn_1_10878(M540Part *part, HU3DMODEL *modelP, HU3DPARTICLE *particleP, Mtx mtx)
{
}

void fn_1_1087C(M540Part *part)
{
    HU3DMODEL *m;
    HU3DPARTICLE *pp;
    HU3DPARTICLEDATA *d;
    f32 ang;
    f32 rad;
    s32 i;

    Hu3DModelAttrReset(part->mdl, 1);
    Hu3DModelPosSet(part->mdl, part->pos.x, part->pos.y, part->pos.z);
    Hu3DModelLayerSet(part->mdl, 3);
    Hu3DModelScaleSet(part->mdl, 1.0f, 1.0f, 1.0f);
    Hu3DParticleColSet(part->mdl, 0xFF, 0xFF, 0xFF);
    Hu3DParticleScaleSet(part->mdl, 0.0f);
    m = &Hu3DData[part->mdl];
    pp = m->hookData;
    d = pp->data;
    pp->emitCnt = 0;
    for (i = 0, d = pp->data; i < pp->maxCnt; i++, d++) {
        d->accel.x = 0.0f;
        d->scale = 0.0f;
        ang = (360.0f / (f32)pp->maxCnt) * (f32)i;
        rad = part->size + (f32)frandmod((u32)(s32)(part->size * 0.25f));
        d->pos.x = rad * HuSin(ang);
        d->pos.z = rad * HuCos(ang);
        d->pos.y = (f32)frandmod(0x19);
        d->vel.x = 8.0 * HuSin(ang);
        d->vel.y = 2.0f + (f32)frandmod(2);
        d->vel.z = 8.0 * HuCos(ang);
        d->accel.x = 30.0f;
        d->accel.y = 15.0f;
        d->accel.z = 17.0f;
        d->scale = 80.0f + (f32)frandmod(0x14);
        d->color.a = 200;
    }
    pp->dataCnt = 1;
}

void fn_1_10C28(M540Part *part, HU3DMODEL *modelP, HU3DPARTICLE *pp, Mtx mtx)
{
    HU3DPARTICLEDATA *d;
    HU3DMODEL *m;
    HU3DPARTICLE *pp2;
    s32 i;
    s32 a;

    d = pp->data;
    for (i = 0; i < pp->maxCnt; i++, d++) {
        if (d->accel.x != 0.0f) {
            d->pos.x += d->vel.x;
            d->pos.y += d->vel.y;
            d->pos.z += d->vel.z;
            d->vel.x *= 0.95f;
            d->vel.z *= 0.95f;
            if (d->vel.y > 0.1f) {
                d->vel.y -= 0.2f;
            }
            if (d->vel.y < 0.0f) {
                d->vel.y = 0.0f;
            }
            d->scale += d->accel.y;
            if (d->accel.y > 2.0f) {
                d->accel.y -= 1.5f;
            }
            a = d->color.a;
            a = (s32)((f32)a - d->accel.z);
            if (d->accel.z > 3.0f) {
                d->accel.z -= 1.0f;
            }
            if (a < 0) {
                a = 0;
                d->accel.x = 0.0f;
            }
            d->color.a = a;
            if (d->accel.x == 0.0f) {
                d->scale = 0.0f;
            }
        }
    }
    if (pp->emitCnt++ > 0x3C) {
        part->active = 0;
        Hu3DModelAttrSet(part->mdl, 1);
        m = &Hu3DData[part->mdl];
        pp2 = m->hookData;
        pp2->dataCnt = 0;
    }
}

s32 fn_1_10E90(Vec pos, f32 size)
{
    M540Part *part;
    s32 i;

    for (i = 0; i < 4; i++) {
        part = lbl_1_bss_0[i];
        if (part->active == 0) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    part->active = 1;
    part->pos = pos;
    part->size = size;
    fn_1_1087C(part);
    return 1;
}

s16 fn_1_10F44(Vec pos)
{
    f32 z;
    f32 az;
    s32 vol;
    s32 r;
    s16 res;

    z = pos.z;
    if (z < 0.0f) {
        az = -z;
    } else {
        az = z;
    }
    if (az < lbl_1_data_160) {
        vol = (s16)((15.0f / lbl_1_data_160) * z) + 0x6E;
    } else {
        if (z > 0.0f) {
            r = 0x7F;
        } else {
            r = 0x60;
        }
        vol = r;
    }
    res = vol;
    if (res > 0x7F) {
        res = 0x7F;
    }
    if (res < 0x60) {
        res = 0x60;
    }
    pos.x -= lbl_1_bss_138->view[0].eye.x;
    if (pos.x < -1800.0f || pos.x > 1800.0f || pos.y < -800.0f) {
        res = 0;
    }
    return res;
}

s16 fn_1_110A8(Vec pos)
{
    f32 x;
    f32 ax;
    s32 pan;
    s32 r;
    s16 res;

    x = pos.x - lbl_1_bss_138->view[0].eye.x;
    if (x < 0.0f) {
        ax = -x;
    } else {
        ax = x;
    }
    if (ax < lbl_1_data_164) {
        pan = (s16)((32.0f / lbl_1_data_164) * x) + 0x40;
    } else {
        if (x > 0.0f) {
            r = 0x60;
        } else {
            r = 0x20;
        }
        pan = r;
    }
    res = pan;
    if (res > 0x60) {
        res = 0x60;
    }
    if (res < 0x20) {
        res = 0x20;
    }
    return res;
}

int fn_1_111B8(s32 id, Vec pos)
{
    return HuAudFXPlayVolPan(id, fn_1_10F44(pos), fn_1_110A8(pos));
}

static float fn_1_11458(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->x)+(a->y*b->y);
}

static float fn_1_11478(HuVec2f *a, HuVec2f *b)
{
    return (a->x*b->y)-(a->y*b->x);
}

static float fn_1_11498(HuVec2f *a)
{
    return sqrt(HuSquare(a->x)+HuSquare(a->y));
}

static void fn_1_11618(HuVec2f *a, HuVec2f *b)
{
    float scale = 1/fn_1_11498(b);
    a->x = b->x*scale;
    a->y = b->y*scale;
}

static BOOL fn_1_117E0(HuVec2f *point, MathCircle *circle)
{
    float dx = point->x-circle->center.x;
    float dy = point->y-circle->center.y;
    float r = circle->radius;
    return ((dx*dx)+(dy*dy) > (r*r)) ? FALSE : TRUE;
}

static BOOL fn_1_11868(MathCircle *a, MathCircle *b)
{
    float dx = a->center.x-b->center.x;
    float dy = a->center.y-b->center.y;
    float r = a->radius+b->radius;
    return ((dx*dx)+(dy*dy) < (r*r)) ? TRUE : FALSE;
}

static BOOL fn_1_118F8(MathBBox *a, MathBBox *b)
{
    if(a->min.x > b->max.x) {
        return FALSE;
    }
    if(a->max.x < b->min.x) {
        return FALSE;
    }
    if(a->min.y > b->max.y) {
        return FALSE;
    }
    if(a->max.y < b->min.y) {
        return FALSE;
    }
    return TRUE;
}

static BOOL fn_1_11960(HuVec2f *point, MathPolygon *poly)
{
    int outNum;
    int pointNum;
    int dir;
    int i;
    
    outNum = 0;
    dir = 0;
    pointNum = poly->pointNum-1;
    for(i=0; i<pointNum; i++) {
        HuVec2f *a = &poly->point[i];
        HuVec2f *b = &poly->point[i+1];
        dir = ((point->x-a->x)*(point->y-b->y))-((point->y-a->y)*(point->x-b->x));
        if(dir < 0) {
            outNum++;
        }
    }
    return (outNum == 0 || outNum == pointNum) ? TRUE : FALSE;
}

static BOOL fn_1_11A50(MathCircle *circle, MathBBox *bbox)
{
    static HuVec2f size;
    static HuVec2f centerOfs;
    static HuVec2f dir;
    static HuVec2f dirNorm;
    static HuVec2f offset;
    static HuVec2f result;
    static float cross;
    static float radius;
    
    if(fn_1_117E0(&bbox->min, circle)) {
        return TRUE;
    }
    if(fn_1_117E0(&bbox->max, circle)) {
        return TRUE;
    }
    size.x = bbox->max.x-bbox->min.x;
    size.y = bbox->max.y-bbox->min.y;
    centerOfs.x = circle->center.x-bbox->min.x;
    centerOfs.y = circle->center.y-bbox->min.y;
    cross = fn_1_11478(&size, &centerOfs);
    if(cross == 0) {
        result = circle->center;
    } else {
        dir.x = size.y*cross;
        dir.y = -(size.x*cross);
        fn_1_11618(&dirNorm, &dir);
        offset.x = bbox->min.x-circle->center.x;
        offset.y = bbox->min.y-circle->center.y;
        radius = fn_1_11458(&dirNorm, &offset);
        if(radius > circle->radius) {
            return FALSE;
        }
        result.x = circle->center.x+(dirNorm.x*radius);
        result.y = circle->center.y+(dirNorm.y*radius);
    }
    if(bbox->min.x < result.x && result.x < bbox->max.x) {
        return TRUE;
    }
    if(bbox->max.x < result.x && result.x < bbox->min.x) {
        return TRUE;
    }
    if(bbox->min.y < result.y && result.y < bbox->max.y) {
        return TRUE;
    }
    if(bbox->max.y < result.y && result.y < bbox->min.y) {
        return TRUE;
    }
    return FALSE;
}

static BOOL fn_1_1209C(MathCircle *circle, MathPolygon *poly)
{
    int i;
    int max;
    if(fn_1_11960(&circle->center, poly)) {
        return TRUE;
    }
    max = poly->pointNum-1;
    for(i=0; i<max; i++) {
        MathBBox bbox;
        bbox.min.x = poly->point[i].x;
        bbox.min.y = poly->point[i].y;
        bbox.max.x = poly->point[i+1].x;
        bbox.max.x = poly->point[i+1].y;
        if(fn_1_11A50(circle, &bbox)) {
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL fn_1_1222C(MathBBox *bbox, MathCircle *circle)
{
    static HuVec2f point[5];
    static MathPolygon poly;
    
    point[0].x = bbox->min.x;
    point[0].y = bbox->min.y;
    point[1].x = bbox->max.x;
    point[1].y = bbox->min.y;
    point[2].x = bbox->max.x;
    point[2].y = bbox->max.y;
    point[3].x = bbox->min.x;
    point[3].y = bbox->max.y;
    point[4].x = bbox->min.x;
    point[4].y = bbox->min.y;
    poly.pointNum = 5;
    poly.point = point;
    return fn_1_1209C(circle, &poly);
}

static BOOL fn_1_124C4(MathSphere *a, MathSphere *b)
{
    float dx = a->center.x-b->center.x;
    float dy = a->center.y-b->center.y;
    float dz = a->center.z-b->center.z;
    float r = a->radius+b->radius;
    return ((dx*dx)+(dy*dy)+(dz*dz) < (r*r)) ? TRUE : FALSE;
}

static BOOL fn_1_12578(MathCircle *a, MathCircle *b)
{
    static float dx;
    static float dy;
    static float r;
    static float mag;
    dx = a->center.x-b->center.x;
    dy = a->center.y-b->center.y;
    r = a->radius+b->radius;
    mag = sqrtf((dx*dx)+(dy*dy));
    if(mag < r) {
        if(0.0f == mag) {
            dx = 0;
            dy = -1;
        } else {
            dx /= mag;
            dy /= mag;
        }
        a->center.x = b->center.x+(dx*r);
        a->center.y = b->center.y+(dy*r);
        return TRUE;
    }
    return FALSE;
}

static BOOL fn_1_12818(MathCircle *circle, MathBBox *bbox)
{
    static HuVec2f size;
    static HuVec2f centerOfs;
    static HuVec2f dir;
    static HuVec2f dirNorm;
    static HuVec2f offset;
    static HuVec2f result;
    static float cross;
    static float radius;
    static MathCircle outCircle;
    
    size.x = bbox->max.x-bbox->min.x;
    size.y = bbox->max.y-bbox->min.y;
    centerOfs.x = circle->center.x-bbox->min.x;
    centerOfs.y = circle->center.y-bbox->min.y;
    cross = fn_1_11478(&size, &centerOfs);
    if(cross == 0) {
        result = circle->center;
    } else {
        dir.x = size.y*cross;
        dir.y = -(size.x*cross);
        fn_1_11618(&dirNorm, &dir);
        offset.x = bbox->min.x-circle->center.x;
        offset.y = bbox->min.y-circle->center.y;
        radius = fn_1_11458(&dirNorm, &offset);
        if(radius > circle->radius) {
            return FALSE;
        }
        result.x = circle->center.x+(dirNorm.x*radius);
        result.y = circle->center.y+(dirNorm.y*radius);
    }
    outCircle.center.x = result.x;
    outCircle.center.y = result.y;
    outCircle.radius = 1;
    return fn_1_12578(circle, &outCircle);
    
}

M540Base *fn_1_12F80(int prio, u32 stackSize, int numFuncs, M540StateFunc *funcs)
{
    M540Base *obj;
    int i;

    obj = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Base), HU_MEMNUM_OVL);
    obj->state = 0;
    obj->prevState = 0;
    obj->numFuncs = numFuncs;
    obj->unkC = 0;
    obj->funcs = HuMemDirectMallocNum(HEAP_HEAP, numFuncs * 4, HU_MEMNUM_OVL);
    for (i = 0; i < numFuncs; i++) {
        obj->funcs[i] = (M540StateFunc)fn_1_1315C;
    }
    obj->proc = HuPrcChildCreate(fn_1_130F4, (u16)prio, stackSize, 0, HuPrcCurrentGet());
    obj->proc->property = obj;
    if (funcs != NULL) {
        for (i = 0; i < numFuncs; i++) {
            if (funcs[i] != NULL) {
                obj->funcs[i] = funcs[i];
            }
        }
    }
    return obj;
}

void fn_1_130B4(M540Base *obj)
{
    HuMemDirectFree(obj->funcs);
    HuPrcKill(obj->proc);
    HuMemDirectFree(obj);
}

void fn_1_130F4(void)
{
    M540Base *obj = HuPrcCurrentGet()->property;
    while (obj->state < obj->numFuncs) {
        obj->funcs[obj->state](obj);
        obj->prevState = obj->state;
    }
    HuPrcEnd();
}

void fn_1_1315C(void)
{
    while (1) {
        HuPrcSleep(0);
    }
}

M540Obj *fn_1_13174(int prio, u32 stackSize, u32 dataNum, int numMotions, u32 *motions, int numFuncs, M540StateFunc *funcs)
{
    M540Obj *obj;
    int i;

    obj = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Obj), HU_MEMNUM_OVL);
    obj->state = 0;
    obj->prevState = 0;
    obj->numFuncs = numFuncs;
    obj->visible = 1;
    obj->pos.x = 0.0f;
    obj->pos.y = 0.0f;
    obj->pos.z = 0.0f;
    obj->rot.x = 0.0f;
    obj->rot.y = 0.0f;
    obj->rot.z = 0.0f;
    obj->scale.x = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.z = 1.0f;
    obj->model = -1;
    obj->unkC = 0;
    obj->numMotions = numMotions;
    obj->motions = HuMemDirectMallocNum(HEAP_HEAP, numMotions * 2, HU_MEMNUM_OVL);
    for (i = 0; i < numMotions; i++) {
        obj->motions[i] = -1;
    }
    obj->funcs = HuMemDirectMallocNum(HEAP_HEAP, numFuncs * 4, HU_MEMNUM_OVL);
    for (i = 0; i < numFuncs; i++) {
        obj->funcs[i] = (M540StateFunc)fn_1_1315C;
    }
    obj->proc = HuPrcChildCreate(fn_1_130F4, (u16)prio, stackSize, 0, HuPrcCurrentGet());
    obj->proc->property = obj;
    if (dataNum != -1) {
        obj->model = Hu3DModelCreate(HuDataSelHeapReadNum(dataNum, HU_MEMNUM_OVL, HEAP_MODEL));
    }
    for (i = 0; i < numMotions; i++) {
        if (motions[i] != -1) {
            obj->motions[i] = Hu3DJointMotion(obj->model, HuDataSelHeapReadNum(motions[i], HU_MEMNUM_OVL, HEAP_MODEL));
        }
    }
    if (funcs != NULL) {
        for (i = 0; i < numFuncs; i++) {
            if (funcs[i] != NULL) {
                obj->funcs[i] = funcs[i];
            }
        }
    }
    return obj;
}

void fn_1_133F8(M540Obj *obj)
{
    int i;

    for (i = 0; i < obj->numMotions; i++) {
        if (obj->motions[i] != -1) {
            Hu3DMotionKill(obj->motions[i]);
        }
    }
    HuMemDirectFree(obj->motions);
    if (obj->model != -1) {
        Hu3DModelKill(obj->model);
    }
    HuMemDirectFree(obj->funcs);
    HuPrcKill(obj->proc);
    HuMemDirectFree(obj);
}

void fn_1_13498(M540Obj *obj, float x, float y, float z)
{
    Hu3DModelPosSet(obj->model, obj->pos.x = x, obj->pos.y = y, obj->pos.z = z);
}

void fn_1_134EC(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *x = obj->pos.x;
    }
    if (y != NULL) {
        *y = obj->pos.y;
    }
    if (z != NULL) {
        *z = obj->pos.z;
    }
}

void fn_1_1352C(M540Obj *obj, float x, float y, float z)
{
    Hu3DModelRotSet(obj->model, obj->rot.x = x, obj->rot.y = y, obj->rot.z = z);
}

void fn_1_13580(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *x = obj->rot.x;
    }
    if (y != NULL) {
        *y = obj->rot.y;
    }
    if (z != NULL) {
        *z = obj->rot.z;
    }
}

void fn_1_135C0(M540Obj *obj, float x, float y, float z)
{
    Hu3DModelScaleSet(obj->model, obj->scale.x = x, obj->scale.y = y, obj->scale.z = z);
}

void fn_1_13614(M540Obj *obj, float *x, float *y, float *z)
{
    if (x != NULL) {
        *x = obj->scale.x;
    }
    if (y != NULL) {
        *y = obj->scale.y;
    }
    if (z != NULL) {
        *z = obj->scale.z;
    }
}

void fn_1_13654(M540Obj *obj, float lvl)
{
    Hu3DModelTPLvlSet(obj->model, obj->tpLvl = lvl);
}

float fn_1_13690(M540Obj *obj)
{
    return obj->tpLvl;
}

void fn_1_13698(M540Obj *obj)
{
    obj->visible = 1;
    Hu3DModelAttrReset(obj->model, HU3D_ATTR_DISPOFF);
}

void fn_1_136D4(M540Obj *obj)
{
    obj->visible = 0;
    Hu3DModelAttrSet(obj->model, HU3D_ATTR_DISPOFF);
}

int fn_1_13710(M540Obj *obj)
{
    return obj->visible;
}

void fn_1_13718(M540Obj *obj, int time)
{
    Hu3DMotionTimeSet(obj->model, time);
}

void fn_1_13774(M540Obj *obj, int loop)
{
    s16 model = obj->model;

    Hu3DModelAttrReset(model, HU3D_MOTATTR_PAUSE);
    if (loop != 0) {
        Hu3DModelAttrSet(model, HU3D_MOTATTR_LOOP);
    } else {
        Hu3DModelAttrReset(model, HU3D_MOTATTR_LOOP);
    }
}

void fn_1_137EC(M540Obj *obj)
{
    Hu3DModelAttrSet(obj->model, HU3D_MOTATTR_PAUSE);
}

int fn_1_13824(M540Obj *obj)
{
    int ret;

    if (Hu3DMotionEndCheck(obj->model) == 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void fn_1_13874(M540Obj *obj, int motion, float start, float end, u32 attr)
{
    obj->motion = motion;
    if (motion == -1) {
        Hu3DMotionSet(obj->model, -1);
        return;
    }
    Hu3DMotionShiftSet(obj->model, obj->motions[motion], start, end, attr);
}

int fn_1_138F0(M540Obj *obj)
{
    return obj->motion;
}

void fn_1_138F8(M540Obj *obj, float speed)
{
    Hu3DMotionSpeedSet(obj->model, obj->speed = speed);
}

void fn_1_13934(M540Obj *obj)
{
    Hu3DModelShadowSet(obj->model);
}

void fn_1_13964(M540Obj *obj)
{
    Hu3DModelShadowReset(obj->model);
}

void fn_1_13994(M540Obj *obj)
{
    Hu3DModelShadowMapSet(obj->model);
}

void fn_1_139C4(void)
{
}

void fn_1_139C8(M540Obj *obj, char *name, M540Obj *hookObj)
{
    Hu3DModelHookSet(obj->model, name, hookObj->model);
}

void fn_1_13A10(M540Obj *obj)
{
    Hu3DModelHookReset(obj->model);
}

M540Player *fn_1_13A40(int prio, u32 stackSize, int playerNo, int numMotions, u32 *motions, int numFuncs, M540StateFunc *funcs, s16 model)
{
    M540Player *player;
    int i;

    player = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Player), HU_MEMNUM_OVL);
    player->obj.state = 0;
    player->obj.prevState = 0;
    player->obj.numFuncs = numFuncs;
    player->obj.visible = 1;
    player->obj.pos.x = 0.0f;
    player->obj.pos.y = 0.0f;
    player->obj.pos.z = 0.0f;
    player->obj.rot.x = 0.0f;
    player->obj.rot.y = 0.0f;
    player->obj.rot.z = 0.0f;
    player->obj.scale.x = 1.0f;
    player->obj.scale.y = 1.0f;
    player->obj.scale.z = 1.0f;
    player->obj.model = -1;
    player->isCom = (GwPlayerConf[playerNo].type != 0) ? 1 : 0;
    player->charNo = GwPlayerConf[playerNo].charNo;
    player->padNo = GwPlayerConf[playerNo].padNo;
    player->dif = GwPlayerConf[playerNo].dif;
    player->playerNo = playerNo;
    player->obj.unkC = 0;
    player->obj.numMotions = numMotions;
    player->obj.motions = HuMemDirectMallocNum(HEAP_HEAP, numMotions * 2, HU_MEMNUM_OVL);
    for (i = 0; i < numMotions; i++) {
        player->obj.motions[i] = -1;
    }
    player->obj.funcs = HuMemDirectMallocNum(HEAP_HEAP, numFuncs * 4, HU_MEMNUM_OVL);
    for (i = 0; i < numFuncs; i++) {
        player->obj.funcs[i] = (M540StateFunc)fn_1_1315C;
    }
    player->obj.proc = HuPrcChildCreate(fn_1_130F4, (u16)prio, stackSize, 0, HuPrcCurrentGet());
    player->obj.proc->property = player;
    player->obj.model = CharModelCreate(player->charNo, model);
    for (i = 0; i < numMotions; i++) {
        // ORIGINAL BUG: the -1 check indexes the table by character, the create call does not
        if (motions[i + player->charNo * 13] != -1) {
            player->obj.motions[i] = CharMotionCreate(player->charNo, motions[i]);
        }
    }
    CharMotionDataClose(player->charNo);
    for (i = 0; i < numFuncs; i++) {
        if (funcs[i] != NULL) {
            player->obj.funcs[i] = funcs[i];
        }
    }
    return player;
}

void fn_1_13D30(M540Obj *obj)
{
    int i;

    for (i = 0; i < obj->numMotions; i++) {
        if (obj->motions[i] != -1) {
            Hu3DMotionKill(obj->motions[i]);
        }
    }
    HuMemDirectFree(obj->motions);
    if (obj->model != -1) {
        Hu3DModelKill(obj->model);
    }
    HuMemDirectFree(obj->funcs);
    HuPrcKill(obj->proc);
    HuMemDirectFree(obj);
}

void fn_1_13DD0(M540Player *player, char *name)
{
    if ((player->charNo = 0) != 0) {
        CharModelHookDustCreate(player->charNo, name);
        return;
    }
    Hu3DModelHookReset(player->obj.model);
}

M540Cam *fn_1_13E28(s16 cameraBit)
{
    M540Cam *cam;
    M540CamView *view;
    int i;

    cam = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Cam), HU_MEMNUM_OVL);
    cam->cameraBit = cameraBit;
    for (i = 0; i < 3; i++) {
        view = &cam->view[i];
        view->center.x = 0.0f;
        view->center.y = 0.0f;
        view->center.z = 0.0f;
        view->rot.x = 0.0f;
        view->rot.y = 0.0f;
        view->rot.z = 0.0f;
        view->zoom = 0.0f;
    }
    cam->proc = HuPrcChildCreate(fn_1_14050, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    cam->proc->property = cam;
    cam->debug = 0;
    Hu3DCameraCreate(cameraBit);
    fn_1_14D10(cam, 30.0f, 10.0f, 8000.0f, 1.2f);
    fn_1_14CB0(cam, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_1_14D60(cam, 0.0f, 0.0f, 640.0f, 480.0f);
    cam->mode = 2;
    return cam;
}

void fn_1_14018(M540Cam *cam)
{
    HuPrcKill(cam->proc);
    HuMemDirectFree(cam);
}

void fn_1_14050(void)
{
    M540Cam *cam = HuPrcCurrentGet()->property;

    while (cam->mode != 3) {
        lbl_1_data_0[cam->mode](cam);
    }
    HuPrcEnd();
}

void fn_1_140B4(M540Cam *cam)
{
    M540CamView *view;
    int i;

    for (i = 0; i < 3; i++) {
        view = &cam->view[i];
        view->eye.x = view->center.x + (view->zoom * (HuSin(view->rot.y) * HuCos(view->rot.x)));
        view->eye.y = view->center.y + (view->zoom * (-HuSin(view->rot.x)));
        view->eye.z = view->center.z + (view->zoom * (HuCos(view->rot.y) * HuCos(view->rot.x)));
        view->up.x = HuSin(view->rot.y) * HuSin(view->rot.x);
        view->up.y = HuCos(view->rot.x);
        view->up.z = HuCos(view->rot.y) * HuSin(view->rot.x);
    }
}

void fn_1_1432C(M540Cam *cam)
{
    M540CamView *view;

    if (cam->mode != 2) {
        view = &cam->view[0];
        Hu3DCameraPosSet(cam->cameraBit,
            view->eye.x, view->eye.y, view->eye.z,
            view->up.x, view->up.y, view->up.z,
            view->center.x, view->center.y, view->center.z);
    }
}

void fn_1_1439C(M540Cam *cam)
{
    cam->mode = 2;
}

void fn_1_143A8(M540Cam *cam)
{
    while (1) {
        M540_CAM_SLEEP();
    }
}

void fn_1_1445C(M540Cam *cam)
{
    cam->mode = 0;
}

void fn_1_14468(M540Cam *cam)
{
    while (1) {
        fn_1_14DF4(cam);
        fn_1_15270(cam);
        M540_CAM_SLEEP();
    }
}

int fn_1_14530(M540Cam *cam)
{
    int ret;

    if (cam->mode != 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

void fn_1_14560(M540Cam *cam, HuVecF *center, HuVecF *rot, float *zoom, int speed)
{
    M540CamView *view = &cam->view[0];
    M540CamView *view2 = &cam->view[1];
    M540CamView *view3 = &cam->view[2];

    *view2 = *view;
    *view3 = *view;
    if (center != NULL) {
        view3->center = *center;
    }
    if (rot != NULL) {
        view3->rot = *rot;
    }
    if (zoom != NULL) {
        view3->zoom = *zoom;
    }
    fn_1_140B4(cam);
    cam->moveSpeed = speed;
    if (speed > 0) {
        cam->mode = 1;
        return;
    }
    *view = *view3;
    cam->mode = 0;
}

void fn_1_149A4(M540Cam *cam)
{
    M540CamView *view = &cam->view[0];
    M540CamView *view2 = &cam->view[1];
    M540CamView *view3 = &cam->view[2];
    float step = 1.0f / cam->moveSpeed;
    float t = 0.0f;
    float s;

    while (1) {
        s = HuSin(90.0f * t);
        s = s * s;
        view->center.x = view2->center.x + (s * (view3->center.x - view2->center.x));
        view->center.y = view2->center.y + (s * (view3->center.y - view2->center.y));
        view->center.z = view2->center.z + (s * (view3->center.z - view2->center.z));
        view->eye.x = view2->eye.x + (s * (view3->eye.x - view2->eye.x));
        view->eye.y = view2->eye.y + (s * (view3->eye.y - view2->eye.y));
        view->eye.z = view2->eye.z + (s * (view3->eye.z - view2->eye.z));
        view->up.x = view2->up.x + (s * (view3->up.x - view2->up.x));
        view->up.y = view2->up.y + (s * (view3->up.y - view2->up.y));
        view->up.z = view2->up.z + (s * (view3->up.z - view2->up.z));
        fn_1_14DF4(cam);
        fn_1_15270(cam);
        t += step;
        if (t >= 1.0f) {
            break;
        }
        M540_CAM_SLEEP();
    }
    *view = *view3;
    cam->mode = 0;
}

void fn_1_14CB0(M540Cam *cam, float vpX, float vpY, float vpW, float vpH, float vpNearZ, float vpFarZ)
{
    Hu3DCameraViewportSet(cam->cameraBit, vpX, vpY, vpW, vpH, vpNearZ, vpFarZ);
}

void fn_1_14D10(M540Cam *cam, float fov, float near, float far, float aspect)
{
    Hu3DCameraPerspectiveSet(cam->cameraBit, fov, near, far, aspect);
}

void fn_1_14D60(M540Cam *cam, float scissorX, float scissorY, float scissorW, float scissorH)
{
    Hu3DCameraScissorSet(cam->cameraBit, scissorX, scissorY, scissorW, scissorH);
}

void fn_1_14DF4(M540Cam *cam)
{
    M540CamView *view0;
    M540CamView *view;
    int i;

    if (cam->debug != 0 && (HuPadBtn[0] & 0x800) != 0) {
        view0 = &cam->view[0];
        view0->center.x += 0.1f * HuPadSubStkX[0];
        view0->center.z -= 0.02f * HuPadSubStkY[0];
        view0->rot.y -= 0.1f * HuPadStkX[0];
        view0->rot.x += 0.1f * HuPadStkY[0];
        view0->zoom += 0.1f * HuPadTrigL[0];
        view0->zoom -= 0.1f * HuPadTrigR[0];
        for (i = 0; i < 3; i++) {
            view = &cam->view[i];
            view->eye.x = view->center.x + (view->zoom * (HuSin(view->rot.y) * HuCos(view->rot.x)));
            view->eye.y = view->center.y + (view->zoom * (-HuSin(view->rot.x)));
            view->eye.z = view->center.z + (view->zoom * (HuCos(view->rot.y) * HuCos(view->rot.x)));
            view->up.x = HuSin(view->rot.y) * HuSin(view->rot.x);
            view->up.y = HuCos(view->rot.x);
            view->up.z = HuCos(view->rot.y) * HuSin(view->rot.x);
        }
    }
}

void fn_1_15270(M540Cam *cam)
{
}

void fn_1_15274(int time, int wait)
{
    WipeCreate(1, 5, (s16)time);
    while (wait != 0 && WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_152D0(int time, int wait)
{
    WipeCreate(2, 6, (s16)time);
    while (wait != 0 && WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_1532C(int time)
{
    s16 mes = GameMesCreate(2, 0);
    int i;

    if (time == -1) {
        while (GameMesStatGet(mes) != 0) {
            HuPrcVSleep();
        }
        return;
    }
    for (i = 0; i < time; i++) {
        HuPrcVSleep();
    }
}

void fn_1_153B8(int time)
{
    s16 mes = GameMesCreate(2, 1);
    int i;

    if (time == -1) {
        while (GameMesStatGet(mes) != 0) {
            HuPrcVSleep();
        }
        return;
    }
    for (i = 0; i < time; i++) {
        HuPrcVSleep();
    }
}

float fn_1_15444(float a, float b, float t)
{
    float diff;
    float res;

    diff = fmod(b - a, 360.0);
    if (diff < 0.0f) {
        diff += 360.0f;
    }
    if (diff > 180.0f) {
        diff -= 360.0f;
    }
    res = fmod(a + (diff * t), 360.0);
    if (res < 0.0f) {
        res += 360.0f;
    }
    return res;
}

M540Win *fn_1_15548(int w, int h)
{
    M540Win *win;

    win = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M540Win), HU_MEMNUM_OVL);
    win->proc = HuPrcChildCreate(fn_1_15630, 0x1000, 0x2000, 0, HuPrcCurrentGet());
    win->proc->property = win;
    win->win = HuWinExCreateFrame(0.0f, 0.0f, (s16)w, (s16)h, -1, 1);
    return win;
}

void fn_1_155F0(M540Win *win)
{
    HuWinKill(win->win);
    HuPrcKill(win->proc);
    HuMemDirectFree(win);
}

void fn_1_15630(void)
{
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_15644(M540Win *win, float x, float y)
{
    HuWinPosSet(win->win, win->x = x, win->y = y);
}

void fn_1_1568C(M540Win *win, float *x, float *y)
{
    *x = win->x;
    *y = win->y;
}

void fn_1_156A0(M540Win *win, u32 mess)
{
    HuWinMesSet(win->win, mess);
}

void fn_1_156D8(M540Win *win)
{
    HuWinDispOn(win->win);
    win->visible = 1;
}

void fn_1_15710(M540Win *win)
{
    HuWinDispOff(win->win);
    win->visible = 0;
}

void fn_1_15748(M540Win *win, int color)
{
    HuWinMesColSet(win->win, (u8)color);
}

void fn_1_15784(M540Win *win, s16 speed)
{
    HuWinMesSpeedSet(win->win, speed);
}

void fn_1_157BC(M540Win *win)
{
    HuWinMesWait(win->win);
}

void fn_1_157EC(M540Win *win)
{
    HuWinExOpen(win->win);
}

void fn_1_1581C(M540Win *win)
{
    HuWinExClose(win->win);
}

void fn_1_1584C(M540Win *win, float x, float y)
{
    HuWinScaleSet(win->win, x, y);
}

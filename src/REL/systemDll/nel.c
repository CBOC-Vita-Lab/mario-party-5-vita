// Nel (systemDll) -- PS Vita port decompilation
#include "game/audio.h"
#include "game/charman.h"
#include "game/gamework.h"
#include "game/saveload.h"
#include "game/board/main.h"
#include "game/data.h"
#include "game/disp.h"
#include "game/flag.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/printfunc.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"

#include "REL/systemDll.h"

#define M_PI 3.141592653589793
double cos(double x);
double sin(double x);
double atan2(double y, double x);

typedef void (*NEL_FLOWFUNC)(SYS *sys);
typedef int (*NEL_PROCFUNC)(SYS *sys);

// ---- functions defined in this unit ----
void ObjectSetup(void);
void MdMain(void);
void MdInit(SYS *sys);
void MdClose(SYS *sys);
void NelGuideBillboardUpdate(SYS *sys, int no);
void fn_1_196B4(SYS *sys, int no);
void MdCopyWarpFilter(s16 layerNo);
void MdDebugFontPrint(const char *str, ...);
void MdMathClamp(float *val, float min, float max);
void MdSpriteDebug(SYS *sys);
int fn_1_19A68(int posNo, int camNo);
void Hu3D3Dto2D(HuVecF *pos3D, u16 cameraBit, HuVecF *pos2D);
void MdLayer1Hook(s16 layerNo);
void MdBlendDebugMain(void);
void MdSpriteDebugMain(void);
void fn_1_F94(SYS *sys, float angle);
void fn_1_1108(SYS *sys);
void fn_1_15EC(SYS *sys);
void fn_1_1BC8(SYS *sys);
void fn_1_2390(SYS *sys);
void fn_1_2C88(SYS *sys);
void fn_1_46F4(SYS *sys);
void fn_1_5B18(SYS *sys);
void fn_1_716C(SYS *sys);
void fn_1_7C88(SYS *sys);
void fn_1_8F18(SYS *sys);
void fn_1_17354(SYS *sys);
void fn_1_974C(SYS *sys);
int fn_1_A4D4(SYS *sys);
int fn_1_A554(SYS *sys);
int fn_1_A61C(SYS *sys);
int fn_1_A6FC(SYS *sys);
int fn_1_A898(SYS *sys);
int fn_1_A9D8(SYS *sys);
int fn_1_ADE8(SYS *sys);
int fn_1_AF84(SYS *sys);
int fn_1_B120(SYS *sys);
int fn_1_B534(SYS *sys);
int fn_1_B6D0(SYS *sys);
int fn_1_B86C(SYS *sys);
int fn_1_BC80(SYS *sys);
int fn_1_BDF4(SYS *sys);
int fn_1_BF68(SYS *sys);
int fn_1_C36C(SYS *sys);
int fn_1_C4E0(SYS *sys);
int fn_1_C654(SYS *sys);
int fn_1_CAA0(SYS *sys);
int fn_1_CF8C(SYS *sys);
int fn_1_D478(SYS *sys);
int fn_1_DF0C(SYS *sys);
int fn_1_E130(SYS *sys);
int fn_1_E354(SYS *sys);
int fn_1_E7C0(SYS *sys);
int fn_1_E9E4(SYS *sys);
int fn_1_EC08(SYS *sys);
int fn_1_F074(SYS *sys);
int fn_1_F120(SYS *sys);
int fn_1_F19C(SYS *sys);
int fn_1_F378(SYS *sys);
int fn_1_F518(SYS *sys);
int fn_1_F614(SYS *sys);
int fn_1_F710(SYS *sys);
int fn_1_F924(SYS *sys);
int fn_1_FB38(SYS *sys);
int fn_1_FC50(SYS *sys);
int fn_1_FDE0(SYS *sys);
int fn_1_FF08(SYS *sys);
int fn_1_100A8(SYS *sys);
int fn_1_10220(SYS *sys);
int fn_1_104C0(SYS *sys);
int fn_1_10760(SYS *sys);
int fn_1_108A0(SYS *sys);
int fn_1_10B30(SYS *sys);
int fn_1_10C70(SYS *sys);
int fn_1_11188(SYS *sys);
int fn_1_11874(SYS *sys);
int fn_1_1199C(SYS *sys);
int fn_1_11B4C(SYS *sys);
int fn_1_11C6C(SYS *sys);
int fn_1_11F70(SYS *sys);
int fn_1_12268(SYS *sys);
int fn_1_124D8(SYS *sys);
int fn_1_12704(SYS *sys);
int fn_1_129D0(SYS *sys);
int fn_1_12C94(SYS *sys);
int fn_1_12F74(SYS *sys);
int fn_1_13254(SYS *sys);
int fn_1_13558(SYS *sys);
int fn_1_13880(SYS *sys);
int fn_1_13AB0(SYS *sys);
int fn_1_13DAC(SYS *sys);
int fn_1_13EBC(SYS *sys);
int fn_1_1417C(SYS *sys);
int fn_1_1443C(SYS *sys);
int fn_1_145C8(SYS *sys);
int fn_1_1472C(SYS *sys);
int fn_1_147DC(SYS *sys);
int fn_1_1488C(SYS *sys);
int fn_1_14A2C(SYS *sys);
int fn_1_14BBC(SYS *sys);
int fn_1_14C80(SYS *sys);
int fn_1_14D44(SYS *sys);
int fn_1_14F24(SYS *sys);
int fn_1_150F4(SYS *sys);
int fn_1_151A4(SYS *sys);
int fn_1_15254(SYS *sys);
int fn_1_153F4(SYS *sys);
int fn_1_15584(SYS *sys);
int fn_1_15CE4(SYS *sys);
int fn_1_16444(SYS *sys);
int fn_1_1664C(SYS *sys);
int fn_1_167D0(SYS *sys);
int fn_1_168C8(SYS *sys);
int fn_1_169C0(SYS *sys);
int fn_1_16AB8(SYS *sys);
int fn_1_16BB0(SYS *sys);
int fn_1_16CB0(SYS *sys);
int fn_1_16DB0(SYS *sys);
int fn_1_17010(SYS *sys);

// ---- helpers defined in other units of systemDll (K&R: original passes doubles) ----
extern void MdObjDebugFontCreate(OMOBJ *obj);
extern void MdObjPadMain(OMOBJ *obj);
extern void MdObjCameraCreate(OMOBJ *obj);
extern void MdObjLightCreate(OMOBJ *obj);
extern void MdMathStdCurveInit();
extern void MdMessProc(void);
extern void MdMathAngleClamp();
#ifdef TARGET_PC
void MdCameraPosSet(MDCAMERA *, float, float, float, float, float, float); /* kr_audit */
#else
extern void MdCameraPosSet(); // KR-FLOAT: MdCameraPosSet // ORIGINAL BUG: unprototyped, callers pass doubles to float params (real signature in camera.c); give it the prototype for the Vita
#endif
extern void MdCameraUpdate();
extern void MdSpriteDispSet();
extern void MdMessDlgMesSet();
extern void MdMessWinKill();
extern void MdMessKill();
extern void fn_1_196B4(SYS *sys, int);
extern int fn_1_1835C(SYS *sys, int, int);
extern void fn_1_181A4(SYS *sys);
extern void fn_1_17BD8(SYS *sys);
extern void fn_1_17CE4(SYS *sys);
extern void fn_1_18910();
extern void fn_1_18BA0(SYS *sys);
extern void fn_1_18084(SYS *sys);
extern void fn_1_1923C(SYS *sys);
extern void fn_1_18BD8(SYS *sys);
extern void fn_1_18C68(SYS *sys, int);
extern void fn_1_18834(SYS *sys);
extern void fn_1_17FC4(SYS *sys, int, int);
extern void fn_1_17DA4(SYS *sys);
extern void fn_1_17EBC(SYS *sys);
extern void fn_1_19818(SYS *sys);
extern void MdFukiGrpSet(SYS *sys, int, int);
extern void MdFukiMemberNoSet(SYS *sys, int, int);
extern void MdFukiHookSet(SYS *sys, int, void (*)(SYS *, int));
extern void MdFukiModeSet(SYS *sys, int, int);
extern void MdRingOfsSet(SYS *sys, int, float, float, float);
extern void MdRingMdlSet(SYS *sys, int, int);
extern HuVec2f *MdSpriteScaleGet(int, int);
extern void MdToueiLayerHook(s16 layerNo);
extern void fn_1_19C10(SYS *sys, int);
extern void fn_1_19C00(SYS *sys, int);
extern void fn_1_19C70(SYS *sys, int);
extern void MdMessDlgInsertMesReset(void);
extern void MdMessDlgInsertMesAdd(int, int);
extern void fn_1_17A2C(SYS *sys);
extern void fn_1_19780(SYS *sys);
extern void MdMessWinMesSet(int, int);
extern void MdMessWinPosSet(int, float, float);
extern void MdMessWinSpeedSet(int, int);
extern void fn_1_28F74(int);
extern void fn_1_28FAC(int, int);
extern void fn_1_17930(SYS *sys);
extern void MdRingModeSet(SYS *sys, int, int);
extern void MdRingMain();
extern void MdFukiMain();
extern void fn_1_19CCC(void);
extern void fn_1_19B10(int);
extern void fn_1_198E0(s16 model, float f);
extern void MBPartySaveInit(int boardNo);
extern void MBPlayerSaveInit(BOOL teamF, BOOL bonusStarF, int mgPack, int turnMax, int handicapP1, int handicapP2, int handicapP3, int handicapP4);
extern void fn_1_193FC(SYS *sys, int);
extern void fn_1_19904(int);
extern void MdRingDispSet(SYS *sys, int no, int);

// ---- data ----
static HU3DPARMANPARAM ParticleDot1 = {
    30, 0, 50, 10, 180,
    { 0, -0.05f, 0 },
    20, 0.8f, 10, 1, 2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x40, 0xFF },
    },
    {
        { 0xFF, 0x80, 0x80, 0x00 },
        { 0xFF, 0x40, 0x20, 0x00 },
    }
};
static HU3DPARMANPARAM ParticleDot2 = {
    40, 0, 50, 0, 90,
    { 0, -0.05f, 0 },
    35, 0.88f, 25, 0.99f, 1,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
    },
    {
        { 0xFF, 0x80, 0x80, 0x00 },
    }
};
static HU3DPARMANPARAM ParticleDot3 = {
    30, 0, 30, 60, 180,
    { 0, 0, 0 },
    0.2f, 1.0f, 100, 1.0f, 2,
    {
        { 0xFF, 0xFF, 0xFF, 0x20 },
    },
    {
        { 0x40, 0x20, 0x20, 0x00 },
    }
};
static HU3DPARMANPARAM ParticleGlow = {
    50, 0, 2, 30, 180,
    { 0, -0.2f, 0 },
    1, 0.8f, 30, 0.95f, 3,
    {
        { 128, 192, 255, 255 },
        { 255, 255, 64, 255 },
        { 255, 96, 128, 255 },
    },
    {
        { 128, 192, 255, 0 },
        { 255, 64, 32, 0 },
        { 128, 16, 16, 0 },
    }
};

static s32 lbl_1_data_140[7] = {
    118, 120, 122, 124, 126, 128, 130
};

static s32 lbl_1_data_15C[7] = {
    0x00CB0000, 0x00CD0000, 0x00CF0000, 0x00D10000, 0x00D30000, 0x00D50000, 0x00D70000
};

// TODO: untyped float table (camera / sprite / model layout constants), 0x51C bytes
static Vec lbl_1_data_178[109] = {
    0.0f, 0.0f, 1000.0f, 0.0f, -65.0f, 650.0f, -380.0f, -110.0f,
    450.0f, -380.0f, -110.0f, 450.0f, -380.0f, -130.0f, 450.0f, 88.0f,
    24.0f, 1.5f, 64.0f, 24.0f, 1.5f, -46.0f, -25.0f, 43.0f,
    64.0f, 0.0f, 0.0f, 192.0f, 0.0f, 0.0f, 96.0f, 0.0f,
    0.0f, 64.0f, 72.0f, 64.0f, 0.7f, 1.0f, 0.0f, 0.0f,
    -18.0f, 0.0f, 140.0f, 0.0f, 0.0f, -150.0f, 250.0f, 0.0f,
    150.0f, 250.0f, 0.0f, -525.0f, 365.0f, -50.0f, 0.0f, 0.0f,
    -1000.0f, 0.8f, 0.75f, 1.25f, -435.0f, 330.0f, 0.0f, -345.0f,
    200.0f, 0.0f, -115.0f, 200.0f, 0.0f, 115.0f, 200.0f, 0.0f,
    345.0f, 200.0f, 0.0f, 0.0f, 400.0f, -400.0f, 0.0f, 0.0f,
    -1000.0f, 0.0f, -400.0f, -2000.0f, 2.0f, 2.5f, 0.1f, -300.0f,
    0.0f, 300.0f, -150.0f, 0.0f, 300.0f, 0.0f, 0.0f, 300.0f,
    150.0f, 0.0f, 300.0f, 300.0f, 0.0f, 300.0f, -300.0f, -250.0f,
    300.0f, -150.0f, -250.0f, 300.0f, 0.0f, -250.0f, 300.0f, 150.0f,
    -250.0f, 300.0f, 300.0f, -250.0f, 300.0f, -440.0f, 400.0f, -600.0f,
    -220.0f, 400.0f, -600.0f, 0.0f, 400.0f, -600.0f, 220.0f, 400.0f,
    -600.0f, 440.0f, 400.0f, -600.0f, -440.0f, 130.0f, -600.0f, -220.0f,
    130.0f, -600.0f, 0.0f, 130.0f, -600.0f, 220.0f, 130.0f, -600.0f,
    440.0f, 130.0f, -600.0f, 0.0f, 0.0f, -1000.0f, -360.0f, -160.0f,
    -600.0f, -120.0f, -160.0f, -600.0f, 120.0f, -160.0f, -600.0f, 360.0f,
    -160.0f, -600.0f, -360.0f, 100.0f, -600.0f, -120.0f, 100.0f, -600.0f,
    120.0f, 100.0f, -600.0f, 360.0f, 100.0f, -600.0f, -360.0f, -160.0f,
    -600.0f, -120.0f, -160.0f, -600.0f, 120.0f, -160.0f, -600.0f, 360.0f,
    -160.0f, -600.0f, -460.0f, -80.0f, -600.0f, -220.0f, -80.0f, -600.0f,
    220.0f, -80.0f, -600.0f, 460.0f, -80.0f, -600.0f, -460.0f, -160.0f,
    -600.0f, -220.0f, -160.0f, -600.0f, 220.0f, -160.0f, -600.0f, 460.0f,
    -160.0f, -600.0f, -460.0f, 100.0f, -600.0f, -220.0f, 100.0f, -600.0f,
    220.0f, 100.0f, -600.0f, 460.0f, 100.0f, -600.0f, -460.0f, -160.0f,
    -600.0f, -220.0f, -160.0f, -600.0f, 220.0f, -160.0f, -600.0f, 460.0f,
    -160.0f, -600.0f, 0.0f, 180.0f, -200.0f, 1.5f, 0.5f, 2.0f,
    50.0f, 300.0f, 0.0f, 0.0f, 145.0f, 400.0f, 525.0f, 365.0f,
    -50.0f, 435.0f, 330.0f, 0.0f, 0.0f, 145.0f, 400.0f, -525.0f,
    180.0f, -50.0f, -315.0f, 125.0f, 0.0f, 0.0f, 145.0f, 400.0f,
    525.0f, 180.0f, -50.0f, 315.0f, 125.0f, 0.0f, 0.8f, 1.0f,
    0.0f, -315.0f, 0.0f, 300.0f, -105.0f, 0.0f, 300.0f, -105.0f,
    0.0f, 300.0f, 315.0f, 0.0f, 300.0f, -150.0f, 200.0f, 200.0f,
    -50.0f, 200.0f, 200.0f, 50.0f, 200.0f, 200.0f, 150.0f, 200.0f,
    200.0f, 0.0f, 150.0f, 500.0f, 0.0f, -50.0f, 0.0f, 0.0f,
    150.0f, -500.0f, 0.0f, -120.0f, 0.0f, 0.0f, 75.0f, 0.0f,
    0.0f, -120.0f, 0.0f, 60.0f, 0.0f, 270.0f, 0.0f, 0.0f,
    0.0f, 0.0f, -270.0f, 0.0f, 3.0f, 1.0f, 0.0f
};

static f32 lbl_1_data_694[4] = {
    250.0f, 500.0f, 750.0f, 1000.0f
};

NEL_FLOWFUNC MdFlowTbl[13] = {
    MdInit, MdClose, fn_1_1108, fn_1_15EC,
    fn_1_1BC8, fn_1_2390, fn_1_2C88, fn_1_46F4,
    fn_1_5B18, fn_1_716C, fn_1_7C88, fn_1_8F18,
    fn_1_974C
};

NEL_PROCFUNC MdProcTbl[91] = {
    fn_1_A4D4, fn_1_A554, fn_1_A61C, fn_1_A6FC,
    fn_1_A898, fn_1_A9D8, fn_1_ADE8, fn_1_AF84,
    fn_1_B120, fn_1_B534, fn_1_B6D0, fn_1_B86C,
    fn_1_BC80, fn_1_BDF4, fn_1_BF68, fn_1_C36C,
    fn_1_C4E0, fn_1_C654, fn_1_CAA0, fn_1_CF8C,
    fn_1_D478, fn_1_DF0C, fn_1_E130, fn_1_E354,
    fn_1_E7C0, fn_1_E9E4, fn_1_EC08, fn_1_F074,
    fn_1_F120, fn_1_F19C, fn_1_F378, fn_1_F518,
    fn_1_F614, fn_1_F710, fn_1_F924, fn_1_FB38,
    fn_1_FC50, fn_1_FDE0, fn_1_FF08, fn_1_100A8,
    fn_1_10220, fn_1_104C0, fn_1_10760, fn_1_108A0,
    fn_1_10B30, fn_1_10C70, fn_1_11188, fn_1_11874,
    fn_1_1199C, fn_1_11B4C, fn_1_11C6C, fn_1_11F70,
    fn_1_12268, fn_1_124D8, fn_1_12704, fn_1_129D0,
    fn_1_12C94, fn_1_12F74, fn_1_13254, fn_1_13558,
    fn_1_13880, fn_1_13AB0, fn_1_13DAC, fn_1_13EBC,
    fn_1_1417C, fn_1_1443C, fn_1_145C8, fn_1_1472C,
    fn_1_147DC, fn_1_1488C, fn_1_14A2C, fn_1_14BBC,
    fn_1_14C80, fn_1_14D44, fn_1_14F24, fn_1_150F4,
    fn_1_151A4, fn_1_15254, fn_1_153F4, fn_1_15584,
    fn_1_15CE4, fn_1_16444, fn_1_1664C, fn_1_167D0,
    fn_1_168C8, fn_1_169C0, fn_1_16AB8, fn_1_16BB0,
    fn_1_16CB0, fn_1_16DB0, fn_1_17010
};


typedef struct NelMark_s {
    s8 unk0;
    s8 unk1;
} NELMARK;

// TODO: bss objects below 0x84 and the rest belong in this order before these
static float lbl_1_bss_0;
static int lbl_1_bss_4;
static s16 lbl_1_bss_28;
static s8 lbl_1_bss_2A[4];
static float lbl_1_bss_30[2];
static float lbl_1_bss_38[4];
static float lbl_1_bss_48[4];
static s8 lbl_1_bss_58[4];
static float lbl_1_bss_5C[2];
static float lbl_1_bss_64[4];
static float lbl_1_bss_74[4];
static HuVecF lbl_1_bss_84[4];
static float lbl_1_bss_B4;
static float lbl_1_bss_B8;
static NELMARK lbl_1_bss_BC[4];
static NELMARK lbl_1_bss_C4[4];

SYS sysWork;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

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
    SYS *sys = &sysWork;
    sys->mode = -1;
    sys->unk23D = 0;
    sys->subMode = 0;
    sys->unk4 = 0;
    _ClearFlag(FLAG_BOARD_TUTORIAL);
    fn_1_19CCC();
    sys->objman = omInitObjMan(512, 8192);
    sys->ovlHis = omOvlHisGet(0);
    sys->evtNo = sys->ovlHis->evtno;
    omGameSysInit(sys->objman);
    sys->obj[0] = omAddObjEx(sys->objman, 100, 0, 0, -1, MdObjDebugFontCreate);
    sys->obj[0]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[0]->data) {
        OSReport("sys->obj[NEL_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[0]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[1] = omAddObjEx(sys->objman, 101, 0, 0, -1, MdObjPadMain);
    sys->obj[2] = omAddObjEx(sys->objman, 102, 0, 0, -1, MdObjCameraCreate);
    sys->obj[2]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[2]->data) {
        OSReport("sys->obj[NEL_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[2]->data;
    sys->camera->createF = FALSE;
    sys->obj[3] = omAddObjEx(sys->objman, 103, 0, 0, -1, MdObjLightCreate);
    sys->obj[3]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT), HU_MEMNUM_OVL);
    if (!sys->obj[3]->data) {
        OSReport("sys->obj[NEL_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[3]->data;
    sys->light->createF = FALSE;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, 0xF4, HU_MEMNUM_OVL);
    if (!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if (!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    sys->texbuf = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDTEXBUF_WORK), HU_MEMNUM_OVL); // 0x214 on the console: GXTexObj is larger here
    if (!sys->texbuf) {
        OSReport("sys->texbuf = NULL...\n");
    }
    sys->particle = HuMemDirectMallocNum(HEAP_HEAP, 0xA870, HU_MEMNUM_OVL);
    if (!sys->particle) {
        OSReport("sys->particle = NULL...\n");
    }
    sys->ring = HuMemDirectMallocNum(HEAP_HEAP, 0x2F0, HU_MEMNUM_OVL);
    if (!sys->ring) {
        OSReport("sys->ring = NULL...\n");
    }
    sys->fuki = HuMemDirectMallocNum(HEAP_HEAP, 0x80, HU_MEMNUM_OVL);
    if (!sys->fuki) {
        OSReport("sys->fuki = NULL...\n");
    }
    sys->mess = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
    if (!sys->mess) {
        OSReport("sys->mess = NULL...\n");
    }
    sys->mess->createF = 0;
    MdMathStdCurveInit();
    sys->messProc = HuPrcChildCreate(MdMessProc, 106, 12288, 0, sys->objman);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(FALSE);
    while (1) {
        if (sys->debugFont->createF == 1 && sys->camera->createF == 1 && sys->light->createF == 1 && sys->mess->createF == 1) {
            break;
        }
        HuPrcVSleep();
    }
    sys->mainProc = HuPrcChildCreate(MdMain, 104, 12288, 0, sys->objman);
    sys->mode = 0;
}

void MdMain(void)
{
    SYS *sys = &sysWork;
    sys->unk4 = 0;
    sys->flowTime = 0;
    sys->subMode = 0;
    sys->flowMode = 2;
    sys->exitF = 0;
    sys->unk23F = 1;
    sys->unk240 = 0;
    sys->unk288 = 0;
    sys->unk224 = 0;
    sys->unk228 = 112;
    if (sys->evtNo == 1) {
        omOvlReturnEx(1, 1);
        HuPrcEnd();
        while (1) {
            HuPrcVSleep();
        }
    }
    MdProcTbl[0](sys);
    while (!omSysExitReq && !sys->exitF) {
        MdFlowTbl[sys->flowMode](sys);
        MdRingMain(sys);
        MdFukiMain(sys);
        NelGuideBillboardUpdate(sys, 59);
        NelGuideBillboardUpdate(sys, sys->unk281 + 60);
        NelGuideBillboardUpdate(sys, 65);
        NelGuideBillboardUpdate(sys, 50);
        NelGuideBillboardUpdate(sys, 51);
        sys->flowTime++;
        HuPrcVSleep();
    }
    MdProcTbl[1](sys);
}

void fn_1_638(void)
{
    SYS *sys = &sysWork;
    u8 *work = (u8 *)sys + 0x1A4;
    sys->unk4 = 0;
    sys->subMode = 0;
    MdProcTbl[0](sys);
    WipeCreate(1, 0, 60);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    while (!omSysExitReq) {
        MdBlendDebugMain();
        MdSpriteDebugMain();
        HuPrcVSleep();
    }
    MdProcTbl[1](sys);
}

static void LoadProc(void)
{
    SYS *sys;
    OSTick tick;
    while (1) {
        sys = &sysWork;
        switch (sys->loadState) {
            case 0:
                break;
            case 1:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = 2;
                break;
            case 2:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

void MdInit(SYS *sys)
{
    void *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    int i;
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->unkC = 90.0f + 60.0f * (s8)sys->unk23D;
    MdMathAngleClamp(&sys->unkC);
    MdCameraPosSet(&camera->camera[2], 90.0, 0.0, 1920.0, 0.0, 0.0, 0.0);
    MdCameraUpdate(camera);
    Hu3DModelAttrSet(model->mdlId[0], 1);
    Hu3DModelAttrSet(model->mdlId[1], 1);
    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 2], 1);
    }
    Hu3DModelAttrReset(model->mdlId[12], 1);
    Hu3DModelAttrSet(model->mdlId[15], 1);
    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 16], 1);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrReset(model->mdlId[i + 26], 1);
    }
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 32], 1);
    }
    for (i = 0; i < 11; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 39], 1);
    }
    Hu3DModelAttrSet(model->mdlId[50], 1);
    Hu3DModelAttrSet(model->mdlId[51], 1);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 52], 1);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 56], 1);
    }
    Hu3DModelAttrSet(model->mdlId[59], 1);
    for (i = 0; i < 2; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 60], 1);
    }
    Hu3DModelAttrSet(model->mdlId[65], 1);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 66], 1);
    }
    Hu3DModelAttrReset(model->mdlId[13], 1);
    Hu3DModelAttrSet(model->mdlId[74], 1);
    fn_1_F94(sys, sys->unkC);
    MdSpriteDispSet(1, 0);
    MdSpriteDispSet(2, 0);
    MdSpriteDispSet(3, 0);
    MdSpriteDispSet(4, 0);
    MdSpriteDispSet(5, 0);
    MdSpriteDispSet(6, 0);
    MdSpriteDispSet(7, 0);
    for (i = 0; i < 6; i++) {
        Hu3DModelLayerSet(model->mdlId[i + 26], 3);
    }
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(9, NULL);
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(2, NULL);
    Hu3DLayerHookSet(3, MdLayer1Hook);
    Hu3DLayerHookSet(2, NULL);
    Hu3DLayerHookSet(10, NULL);
    Hu3DLayerHookSet(7, MdLayer1Hook);
    MdMessDlgMesSet(0, -1);
    MdMessWinKill(2);
    if (sys->unk23F == 0) {
        WipeColorSet(0, 0, 0);
    }
    else if (sys->unk23F == 1) {
        WipeColorSet(255, 255, 255);
    }
    WipeCreate(1, 5, 30);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    sys->subMode = 0;
    sys->flowMode = 1;
}

void MdClose(SYS *sys)
{
    int ret;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    switch (sys->subMode) {
        case 0:
            MdMessDlgMesSet(0, -1);
            MdMessDlgMesSet(1, 0x40000);
            sys->subMode = 1;
            break;
        case 1:
            if ((int)mess->mode == 5) {
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk23D + 0x40002);
                sys->subMode = 2;
            }
            break;
        case 2:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                MdMessDlgMesSet(0, -1);
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->subMode = 4;
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->subMode = 5;
                }
            }
            else if ((*HuPadBtnDown & 0x200) != 0) {
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(2, 0x40001);
                sys->subMode = 3;
            }
            else if ((*HuPadBtnDown & 0x100) != 0 && sys->unk23D == 0) {
                sys->subMode = 6;
            }
            break;
        case 3:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, sys->unk23D + 0x40002);
                    sys->subMode = 2;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 7;
                }
            }
            break;
        case 4:
        case 5:
            if ((ret = MdProcTbl[sys->subMode + 29](sys)) == 1) {
                MdProcTbl[2](sys);
                if (sys->subMode == 4) {
                    if (--sys->unk23D == -1) {
                        sys->unk23D = 5;
                    }
                }
                else if (sys->subMode == 5) {
                    sys->unk23D = ++sys->unk23D % 6;
                }
                MdMathAngleClamp(&sys->unkC);
                MdMessDlgMesSet(1, sys->unk23D + 0x40002);
                sys->subMode = 2;
            }
            break;
        case 6:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            sys->subMode = 0;
            sys->flowMode = 2;
            break;
        case 7:
            sys->unk224 = 2;
            sys->unk228 = 97;
            sys->exitF = 1;
            break;
    }
}

void fn_1_F94(SYS *sys, float angle)
{
    float radius = 200.0f;
    float y = -200.0f;
    float a = 0.0f;
    MDMODEL_WORK *model = sys->model;
    int i;
    for (i = 0; i < 6; i++) {
        a = angle + 60.0f * i;
        Hu3DModelPosSet(model->mdlId[i + 26], radius * cos(M_PI * a / 180.0), y, 400.0 + radius * sin(M_PI * a / 180.0));
    }
}

void fn_1_1108(SYS *sys)
{
    void *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    int i;
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->unkC = 0.0f;
    sys->unk280 = 2;
    sys->unk281 = 0;
    sys->unk282 = 0;
    for (i = 0; i < 4; i++) {
        sys->unk283[i] = 0;
    }
    MdProcTbl[2](sys);
    MdCameraPosSet(&camera->camera[2], 90.0, 0.0, 1920.0, 0.0, 0.0, 0.0);
    MdCameraUpdate(camera);
    Hu3DModelAttrSet(model->mdlId[0], 1);
    Hu3DModelAttrSet(model->mdlId[1], 1);
    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 2], 1);
    }
    Hu3DModelAttrSet(model->mdlId[15], 1);
    for (i = 0; i < 10; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 16], 1);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 26], 1);
    }
    for (i = 0; i < 7; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 32], 1);
    }
    Hu3DModelAttrSet(model->mdlId[50], 1);
    Hu3DModelAttrSet(model->mdlId[51], 1);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 52], 1);
    }
    for (i = 0; i < 3; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 56], 1);
    }
    Hu3DModelAttrSet(model->mdlId[59], 1);
    for (i = 0; i < 5; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 60], 1);
    }
    Hu3DModelAttrSet(model->mdlId[65], 1);
    Hu3DModelAttrReset(model->mdlId[12], 1);
    Hu3DModelAttrReset(model->mdlId[26], 1);
    Hu3DModelAttrReset(model->mdlId[74], 1);
    Hu3DModelAttrSet(model->mdlId[12], 1);
    Hu3DModelAttrSet(model->mdlId[13], 1);
    Hu3DModelPosSet(model->mdlId[26], lbl_1_data_178[0].x, lbl_1_data_178[0].y, lbl_1_data_178[0].z);
    fn_1_19B10(0);
    for (i = 0; i < 2; i++) {
        fn_1_198E0(model->mdlId[i + 50], 1.0f);
    }
    for (i = 0; i < 7; i++) {
        fn_1_198E0(model->mdlId[i + 32], 1.0f);
    }
    fn_1_198E0(model->mdlId[59], 1.0f);
    for (i = 0; i < 5; i++) {
        fn_1_198E0(model->mdlId[i + 60], 1.0f);
    }
    fn_1_198E0(model->mdlId[65], 1.0f);
    MdSpriteDispSet(1, 0);
    MdSpriteDispSet(2, 0);
    MdSpriteDispSet(3, 0);
    MdSpriteDispSet(4, 0);
    MdSpriteDispSet(5, 0);
    MdSpriteDispSet(6, 0);
    MdSpriteDispSet(7, 0);
    for (i = 0; i < 11; i++) {
        MdRingDispSet(sys, i, 0);
    }
    Hu3DModelLayerSet(model->mdlId[26], 7);
    fn_1_193FC(sys, 0);
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(9, NULL);
    Hu3DLayerHookSet(8, NULL);
    Hu3DLayerHookSet(2, NULL);
    Hu3DLayerHookSet(3, NULL);
    Hu3DLayerHookSet(2, NULL);
    Hu3DLayerHookSet(10, MdLayer1Hook);
    MdMessDlgMesSet(0, -1);
    MdMessWinKill(2);
    WipeColorSet(255, 255, 255);
    WipeCreate(1, 0, 30);
    fn_1_19904(0);
    sys->flowMode = 3;
}

void fn_1_15EC(SYS *sys)
{
    int ret;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    switch (sys->subMode) {
        case 0:
            if (!WipeCheckEnd()) {
                sys->subMode = 1;
            }
            break;
        case 1:
            if (++sys->unk4 >= 120) {
                MdMessDlgMesSet(1, 0x60000);
                fn_1_19904(9);
                fn_1_19B10(1);
                sys->unk4 = 0;
                sys->subMode = 2;
            }
            break;
        case 2:
            if ((int)mess->mode == 5) {
                if (GwCommon.partyContinue == 1) {
                    sys->subMode = 3;
                }
                else {
                    sys->subMode = 8;
                }
            }
            break;
        case 3:
            MdMessDlgMesSet(0, -1);
            MdMessDlgMesSet(2, 0x60001);
            sys->subMode = 4;
            break;
        case 4:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(2, 0x60003);
                    sys->subMode = 6;
                }
                else if (mess->choice == 0) {
                    SLBoardLoad();
                    sys->subMode = 5;
                }
                else if (mess->choice == 1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x60002);
                    sys->subMode = 8;
                }
            }
            break;
        case 5:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            fn_1_19904(1);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            CharDataClose(-1);
            CharMotionInit(GwPlayerConf[0].charNo);
            CharMotionInit(GwPlayerConf[1].charNo);
            CharMotionInit(GwPlayerConf[2].charNo);
            CharMotionInit(GwPlayerConf[3].charNo);
            omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
            sys->unk224 = 1;
            sys->unk228 = lbl_1_data_140[GwSystem.boardNo];
            sys->unk240 = 1;
            sys->exitF = 1;
            break;
        case 6:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    sys->subMode = 3;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 7;
                }
            }
            break;
        case 7:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            fn_1_19904(1);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
            sys->unk224 = 2;
            sys->unk228 = 97;
            sys->unk240 = 1;
            sys->exitF = 1;
            break;
        case 8:
            if ((int)mess->mode == 5) {
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(2, 0x60004);
                sys->subMode = 9;
            }
            break;
        case 9:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(2, 0x60003);
                    sys->subMode = 11;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 10;
                }
                else if (mess->choice == 1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x60005);
                    sys->subMode = 12;
                }
            }
            break;
        case 10:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            fn_1_19904(1);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            CharDataClose(-1);
            CharMotionInit(3);
            CharMotionInit(0);
            CharMotionInit(2);
            CharMotionInit(4);
            MBPartySaveInit(7);
            omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
            _SetFlag(0x1000E);
            GwSystem.teamF = 0;
            sys->unk224 = 1;
            sys->unk228 = 132;
            sys->unk240 = 1;
            sys->exitF = 1;
            break;
        case 11:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    sys->subMode = 8;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 7;
                }
            }
            break;
        case 12:
            if ((int)mess->mode == 5) {
                MdMessDlgMesSet(7, -1);
                sys->subMode = 14;
            }
            break;
        case 14:
            fn_1_19B10(2);
            sys->subMode = 13;
            break;
        case 13:
            if ((ret = MdProcTbl[36](sys)) == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                sys->subMode = 0;
                sys->flowMode = 4;
            }
            break;
    }
}

// NONMATCHING: local register assignment (ret/mess/grp swap r27-r29); logic verified
void fn_1_1BC8(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int i;
    int ret;
    s16 grp;
    switch (sys->subMode) {
        case 0:
            Hu3DModelAttrReset(model->mdlId[50], 1);
            Hu3DModelAttrReset(model->mdlId[51], 1);
            Hu3DModelPosSet(model->mdlId[50], lbl_1_data_178[15].x, lbl_1_data_178[15].y, lbl_1_data_178[15].z);
            Hu3DModelPosSet(model->mdlId[51], lbl_1_data_178[16].x, lbl_1_data_178[16].y, lbl_1_data_178[16].z);
            Hu3DModelScaleSet(model->mdlId[50], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(model->mdlId[51], 0.0f, 0.0f, 0.0f);
            grp = sprite->grpId[1];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprAttrSet(grp, 2, 4);
            HuSprAttrSet(grp, 3, 4);
            HuSprGrpPosSet(grp, 288.0f, 240.0f);
            HuSprPosSet(grp, 0, -300.0f, 0.0f);
            HuSprScaleSet(grp, 0, 1.0f, 1.0f);
            HuSprPosSet(grp, 1, 300.0f, 0.0f);
            HuSprScaleSet(grp, 1, 1.0f, 1.0f);
            Hu3DLayerHookSet(9, NULL);
            MdMessWinMesSet(2, 0x20004);
            MdMessWinPosSet(2, 78.0f, 340.0f);
            MdMessWinSpeedSet(2, 0);
            fn_1_28F74(2);
            for (i = 0; i < 7; i++) {
                MdRingModeSet(sys, i, 15);
            }
            MdMessDlgMesSet(8, -1);
            sys->subMode = 11;
            break;
        case 11:
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[38](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                fn_1_19B10(1);
                MdMessDlgMesSet(0, -1);
                if (sys->unk23E == 0) {
                    MdMessDlgMesSet(1, 0x60007);
                }
                else if (sys->unk23E == 1) {
                    MdMessDlgMesSet(1, 0x60008);
                }
                fn_1_28FAC(2, 0x20004);
                sys->subMode = 2;
            }
            break;
        case 2:
            ret = MdProcTbl[3](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 3;
            }
            break;
        case 3:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk23E == -1) {
                        sys->unk23E = 1;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk23E = ++sys->unk23E % 2;
                }
                fn_1_19904(2);
                MdMessDlgMesSet(0, -1);
                if (sys->unk23E == 0) {
                    MdMessDlgMesSet(1, 0x60007);
                    sys->subMode = 4;
                }
                else if (sys->unk23E == 1) {
                    MdMessDlgMesSet(1, 0x60008);
                    sys->subMode = 5;
                }
            }
            else if ((*HuPadBtnDown & 0x100) != 0) {
                MdProcTbl[2](sys);
                fn_1_17930(sys);
                fn_1_19904(3);
                sys->subMode = 9;
                MdMessDlgMesSet(9, -1);
                fn_1_28F74(2);
            }
            else if ((*HuPadBtnDown & 0x200) != 0) {
                MdProcTbl[2](sys);
                fn_1_19904(5);
                fn_1_28F74(2);
                sys->subMode = 6;
            }
            break;
        case 4:
        case 5:
            ret = MdProcTbl[39](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 3;
            }
            break;
        case 6:
            ret = MdProcTbl[4](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(2, 0x60003);
                sys->subMode = 7;
            }
            break;
        case 7:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    MdMessDlgMesSet(0, -1);
                    if (sys->unk23E == 0) {
                        MdMessDlgMesSet(1, 0x60007);
                    }
                    else if (sys->unk23E == 1) {
                        MdMessDlgMesSet(1, 0x60008);
                    }
                    fn_1_28FAC(2, 0x20004);
                    sys->subMode = 2;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 8;
                }
            }
            break;
        case 8:
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 30);
            fn_1_19904(1);
            while (WipeCheckEnd()) {
                HuPrcVSleep();
            }
            omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
            sys->unk240 = 1;
            sys->unk224 = 2;
            sys->unk228 = 97;
            sys->exitF = 1;
            break;
        case 9:
            ret = MdProcTbl[4](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 10;
            }
            break;
        case 10:
            ret = MdProcTbl[40](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 5;
            }
            break;
    }
}

void fn_1_2390(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int i;
    int ret;
    s16 grp;
    switch (sys->subMode) {
        case 0:
            for (i = 0; i < 4; i++) {
                Hu3DModelPosSet(model->mdlId[i + 52], lbl_1_data_178[i + 21].x, lbl_1_data_178[i + 21].y, lbl_1_data_178[i + 21].z);
                Hu3DModelScaleSet(model->mdlId[i + 52], 0.0f, 0.0f, 0.0f);
                if (i <= sys->unk241) {
                    Hu3DModelAttrReset(model->mdlId[i + 52], 1);
                }
                else {
                    Hu3DModelAttrSet(model->mdlId[i + 52], 1);
                }
            }
            for (i = 0; i < 3; i++) {
                Hu3DModelPosSet(model->mdlId[i + 56], lbl_1_data_178[i + 22].x, lbl_1_data_178[i + 22].y, lbl_1_data_178[i + 22].z);
                Hu3DModelScaleSet(model->mdlId[i + 56], 0.0f, 0.0f, 0.0f);
                if (i >= sys->unk241) {
                    Hu3DModelAttrReset(model->mdlId[i + 56], 1);
                }
                else {
                    Hu3DModelAttrSet(model->mdlId[i + 56], 1);
                }
            }
            for (i = 0; i < 7; i++) {
                NelGuideBillboardUpdate(sys, i + 52);
            }
            if (sys->unk242 > 1) {
                grp = sprite->grpId[1];
                HuSprAttrReset(grp, 0, 4);
                HuSprAttrReset(grp, 1, 4);
                HuSprGrpPosSet(grp, 288.0f, 240.0f);
                HuSprPosSet(grp, 0, -300.0f, 0.0f);
                HuSprScaleSet(grp, 0, 1.0f, 1.0f);
                HuSprPosSet(grp, 1, 300.0f, 0.0f);
                HuSprScaleSet(grp, 1, 1.0f, 1.0f);
            }
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[43](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                if (sys->unk241 == 3) {
                    MdMessDlgMesSet(1, 0x6000E);
                }
                else {
                    MdMessDlgMesSet(3, 0x6000A);
                    MdMessDlgInsertMesReset();
                    MdMessDlgInsertMesAdd(sys->unk241 + 0x6000B, 0);
                    MdMessDlgInsertMesAdd(0x6000D - sys->unk241, 1);
                }
                fn_1_28FAC(2, 0x20004);
                if (sys->unk242 == 1) {
                    sys->subMode = 3;
                }
                else {
                    sys->subMode = 2;
                }
            }
            break;
        case 2:
            ret = MdProcTbl[6](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 3;
            }
            break;
        case 3:
            sys->unk10 = 0;
            sys->unk4 = 0;
            sys->subMode = 4;
            break;
        case 4:
            if (sys->unk242 > 1 && ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0)) {
                sys->unk24 = sys->unk241;
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk241 == -1) {
                        sys->unk241 = sys->unk242 - 1;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk241 = ++sys->unk241 % sys->unk242;
                }
                fn_1_19904(2);
                sys->unk10 = 1;
                MdMessDlgMesSet(0, -1);
                if (sys->unk241 == 3) {
                    MdMessDlgMesSet(1, 0x6000E);
                }
                else {
                    MdMessDlgMesSet(3, 0x6000A);
                    MdMessDlgInsertMesReset();
                    MdMessDlgInsertMesAdd(sys->unk241 + 0x6000B, 0);
                    MdMessDlgInsertMesAdd(0x6000D - sys->unk241, 1);
                }
                for (i = 0; i < 7; i++) {
                    NelGuideBillboardUpdate(sys, i + 52);
                }
                sys->subMode = 10;
            }
            else if ((*HuPadBtnDown & 0x100) != 0) {
                fn_1_28F74(2);
                fn_1_19904(3);
                fn_1_17A2C(sys);
                fn_1_19780(sys);
                if (sys->unk242 == 1) {
                    sys->subMode = 9;
                }
                else {
                    sys->subMode = 8;
                }
            }
            else if ((*HuPadBtnDown & 0x200) != 0) {
                fn_1_28F74(2);
                fn_1_19904(5);
                if (sys->unk242 == 1) {
                    sys->subMode = 6;
                }
                else {
                    sys->subMode = 5;
                }
            }
            break;
        case 10:
            ret = MdProcTbl[46](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 5:
            ret = MdProcTbl[7](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[44](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                Hu3DModelAttrReset(model->mdlId[50], 1);
                Hu3DModelAttrReset(model->mdlId[51], 1);
                sys->subMode = 7;
            }
            break;
        case 7:
            ret = MdProcTbl[41](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                MdMessDlgMesSet(0, -1);
                if (sys->unk23E == 0) {
                    MdMessDlgMesSet(1, 0x60007);
                }
                else if (sys->unk23E == 1) {
                    MdMessDlgMesSet(1, 0x60008);
                }
                fn_1_28FAC(2, 0x20004);
                sys->subMode = 2;
                sys->flowMode = 4;
            }
            break;
        case 8:
            ret = MdProcTbl[7](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 9;
            }
            break;
        case 9:
            ret = MdProcTbl[44](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 6;
            }
            break;
    }
}

// NONMATCHING: temp register allocation differs (scratch regs, unmatched mr r0 after some MdProcTbl[2] calls); logic follows the asm
void fn_1_2C88(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int i;
    HuVec2f *scale;
    int num;
    int ret;
    switch (sys->subMode) {
        case 0:
            Hu3DModelAttrReset(model->mdlId[1], 1);
            for (i = 0; i < 10; i++) {
                Hu3DModelAttrReset(model->mdlId[i + 2], 1);
            }
            for (i = 0; i < 10; i++) {
                Hu3DModelAttrReset(model->mdlId[i + 16], 1);
            }
            Hu3DModelPosSet(model->mdlId[1], lbl_1_data_178[27].x, lbl_1_data_178[27].y, lbl_1_data_178[27].z);
            Hu3DModelScaleSet(model->mdlId[1], lbl_1_data_178[28].x, lbl_1_data_178[28].y, lbl_1_data_178[28].z);
            for (i = 0; i < 10; i++) {
                fn_1_196B4(sys, i + 2);
            }
            for (i = 0; i < 10; i++) {
                Hu3DModelPosSet(model->mdlId[i + 16], lbl_1_data_178[i + 39].x, lbl_1_data_178[i + 39].y, lbl_1_data_178[i + 39].z);
                Hu3DModelScaleSet(model->mdlId[i + 16], 0.0f, 0.0f, 0.0f);
            }
            MdSpriteDispSet(1, 0);
            MdSpriteDispSet(2, 0);
            MdSpriteDispSet(3, 0);
            MdSpriteDispSet(4, 0);
            HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[2], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[3], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[4], 0.0f, 0.0f);
            Hu3DLayerHookSet(9, MdToueiLayerHook);
            MdMessDlgMesSet(0, -1);
            MdMessDlgMesSet(1, 0x6000F);
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[48](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                fn_1_28FAC(2, 0x20004);
                sys->subMode = 2;
            }
            break;
        case 2:
            ret = MdProcTbl[27](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 3;
            }
            break;
        case 3:
            if (sys->unk24F[0] == 0 && sys->fuki->fuki[0].mode == 0 && (*HuPadBtnDown & 0x200) != 0) {
                fn_1_28F74(2);
                fn_1_19904(5);
                sys->subMode = 4;
            }
            else {
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] != 1 && (sys->fuki->fuki[i].mode == 0 || sys->fuki->fuki[i].mode == 3)) {
                        if (fn_1_1835C(sys, i, 0) == 1) {
                            fn_1_19904(2);
                            fn_1_17BD8(sys);
                        }
                        else if ((HuPadBtnDown[i] & 0x200) != 0 && sys->unk24F[i] == 2 && sys->fuki->fuki[i].mode == 3) {
                            MdFukiGrpSet(sys, i, 3);
                            MdFukiMemberNoSet(sys, i, i);
                            MdFukiHookSet(sys, i, fn_1_19C10);
                            MdFukiModeSet(sys, i, 4);
                            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                            fn_1_19904(5);
                            MdRingModeSet(sys, i, 4);
                        }
                        else if ((HuPadBtnDown[i] & 0x100) != 0 && sys->unk24F[i] == 0 && sys->fuki->fuki[i].mode == 0) {
                            MdFukiGrpSet(sys, i, 3);
                            MdFukiMemberNoSet(sys, i, i);
                            MdFukiHookSet(sys, i, fn_1_19C00);
                            MdFukiModeSet(sys, i, 1);
                            Hu3DModelAttrSet(model->mdlId[i + 66], 1);
                            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2 + 1], 0.0f, 8.0f, 0);
                            fn_1_19904(4);
                            MdRingModeSet(sys, i, 1);
                            MdRingOfsSet(sys, i, 0.0f, 0.0f, 0.0f);
                            MdRingMdlSet(sys, i, sys->unk24B[i] + 16);
                        }
                    }
                }
                if (((sys->unk24F[0] == 2 && sys->fuki->fuki[0].mode == 3) || sys->unk24F[0] == 1)
                    && ((sys->unk24F[1] == 2 && sys->fuki->fuki[1].mode == 3) || sys->unk24F[1] == 1)
                    && ((sys->unk24F[2] == 2 && sys->fuki->fuki[2].mode == 3) || sys->unk24F[2] == 1)
                    && ((sys->unk24F[3] == 2 && sys->fuki->fuki[3].mode == 3) || sys->unk24F[3] == 1)) {
                    if (sys->unk241 == 3) {
                        fn_1_28F74(2);
                        if (sys->unk23E == 0) {
                            sys->subMode = 9;
                        }
                        else if (sys->unk23E == 1) {
                            sys->subMode = 0;
                            sys->flowMode = 8;
                        }
                    }
                    else {
                        sys->unk25E = 0;
                        fn_1_18834(sys);
                        fn_1_17CE4(sys);
                        Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                        MdMessDlgMesSet(0, -1);
                        MdMessDlgMesSet(3, 0x60010);
                        MdMessDlgInsertMesReset();
                        MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                        sys->subMode = 6;
                    }
                }
            }
            break;
        case 4:
            ret = MdProcTbl[28](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 5;
            }
            break;
        case 5:
            ret = MdProcTbl[49](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 5;
            }
            break;
        case 14:
            if (sys->fuki->fuki[0].mode == 0) {
                sys->subMode = 2;
            }
            break;
        case 6:
            if (sys->unk25E == 0 && (*HuPadBtnDown & 0x200) != 0) {
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 2 || sys->unk24F[i] == 3) {
                        Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                        MdRingModeSet(sys, i, 4);
                        MdFukiHookSet(sys, i, fn_1_19C70);
                        MdFukiModeSet(sys, i, 4);
                    }
                }
                Hu3DModelAttrSet(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x6000F);
                fn_1_19904(5);
                sys->subMode = 14;
            }
            else if (fn_1_1835C(sys, sys->unk25B[sys->unk25E], 1) == 1) {
                fn_1_19904(2);
                fn_1_17CE4(sys);
            }
            else if ((*HuPadBtnDown & 0x200) != 0 && sys->unk25E > 0) {
                Hu3DModelAttrSet(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                sys->unk25E--;
                Hu3DMotionShiftSet(model->mdlId[sys->unk24B[sys->unk25B[sys->unk25E]] + 2], model->motId[sys->unk24B[sys->unk25B[sys->unk25E]] * 2], 0.0f, 16.0f, 0x40000001);
                fn_1_19904(5);
                MdRingModeSet(sys, sys->unk25E + 4, 4);
                if (sys->unk23E == 0) {
                    MdFukiGrpSet(sys, sys->unk25B[sys->unk25E], 4);
                    MdFukiMemberNoSet(sys, sys->unk25B[sys->unk25E], sys->unk25E);
                }
                else if (sys->unk23E == 1) {
                    MdFukiGrpSet(sys, sys->unk25B[sys->unk25E], 3);
                    MdFukiMemberNoSet(sys, sys->unk25B[sys->unk25E], sys->unk25E + 4);
                }
                MdFukiHookSet(sys, sys->unk25B[sys->unk25E], NULL);
                MdFukiModeSet(sys, sys->unk25B[sys->unk25E], 4);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60010);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                sys->subMode = 17;
            }
            else if ((*HuPadBtnDown & 0x100) != 0) {
                if (sys->unk23E == 0) {
                    MdFukiGrpSet(sys, sys->unk25B[sys->unk25E], 3);
                    MdFukiMemberNoSet(sys, sys->unk25B[sys->unk25E], sys->unk25E + 4);
                    MdFukiHookSet(sys, sys->unk25B[sys->unk25E], NULL);
                    MdFukiModeSet(sys, sys->unk25B[sys->unk25E], 1);
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x60011);
                    Hu3DModelAttrSet(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                    HuSprAttrReset(sprite->grpId[1], 0, 4);
                    HuSprAttrReset(sprite->grpId[1], 1, 4);
                    HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
                    HuSprPosSet(sprite->grpId[1], 0, -100.0f, 0.0f);
                    HuSprPosSet(sprite->grpId[1], 1, -100.0f, 0.0f);
                    Hu3DMotionShiftSet(model->mdlId[sys->unk24B[sys->unk25B[sys->unk25E]] + 2], model->motId[sys->unk24B[sys->unk25B[sys->unk25E]] * 2 + 1], 0.0f, 8.0f, 0);
                    MdRingModeSet(sys, sys->unk25E + 4, 1);
                    MdRingOfsSet(sys, sys->unk25E + 4, 0.0f, 0.0f, 0.0f);
                    MdRingMdlSet(sys, sys->unk25E + 4, sys->unk24B[sys->unk25B[sys->unk25E]] + 16);
                    fn_1_19904(4);
                    sys->subMode = 15;
                }
                else if (sys->unk23E == 1) {
                    MdFukiGrpSet(sys, sys->unk25B[sys->unk25E], 3);
                    MdFukiMemberNoSet(sys, sys->unk25B[sys->unk25E], sys->unk25E + 4);
                    MdFukiHookSet(sys, sys->unk25B[sys->unk25E], NULL);
                    MdFukiModeSet(sys, sys->unk25B[sys->unk25E], 1);
                    Hu3DModelAttrSet(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                    Hu3DMotionShiftSet(model->mdlId[sys->unk24B[sys->unk25B[sys->unk25E]] + 2], model->motId[sys->unk24B[sys->unk25B[sys->unk25E]] * 2 + 1], 0.0f, 8.0f, 0);
                    MdRingModeSet(sys, sys->unk25E + 4, 1);
                    MdRingOfsSet(sys, sys->unk25E + 4, 0.0f, 0.0f, 0.0f);
                    MdRingMdlSet(sys, sys->unk25E + 4, sys->unk24B[sys->unk25B[sys->unk25E]] + 16);
                    if (sys->unk25E >= 2 - sys->unk241) {
                        fn_1_28F74(2);
                        fn_1_19904(3);
                    }
                    else {
                        fn_1_19904(4);
                    }
                    sys->subMode = 16;
                }
            }
            break;
        case 15:
            if (sys->fuki->fuki[sys->unk25B[sys->unk25E]].mode == 3) {
                scale = MdSpriteScaleGet(4, sys->unk25E);
                scale->x = 1.0f;
                scale->y = 1.0f;
                sys->subMode = 10;
            }
            break;
        case 16:
            if (sys->fuki->fuki[sys->unk25B[sys->unk25E]].mode == 3) {
                sys->unk24F[sys->unk25B[sys->unk25E]] = 3;
                sys->unk25E++;
                if (sys->unk25E < 3 - sys->unk241) {
                    fn_1_18834(sys);
                    fn_1_17CE4(sys);
                    Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                }
                if (sys->unk25E >= 3 - sys->unk241) {
                    sys->subMode = 0;
                    sys->flowMode = 8;
                }
                else {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(3, 0x60010);
                    MdMessDlgInsertMesReset();
                    MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                    sys->subMode = 6;
                }
            }
            break;
        case 17:
            if (sys->fuki->fuki[sys->unk25B[sys->unk25E]].mode == 0) {
                Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                sys->unk24F[sys->unk25B[sys->unk25E]] = 1;
                fn_1_17CE4(sys);
                sys->subMode = 6;
            }
            break;
        case 10:
            ret = MdProcTbl[21](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrSet(sprite->grpId[3], sys->unk25E + 4, 4);
                HuSprAttrReset(sprite->grpId[4], sys->unk25E, 4);
                fn_1_17FC4(sys, sys->unk25B[sys->unk25E], sys->unk25E);
                sys->subMode = 8;
            }
            break;
        case 11:
            ret = MdProcTbl[23](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 8;
            }
            break;
        case 12:
            ret = MdProcTbl[22](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                sys->subMode = 6;
            }
            break;
        case 13:
            ret = MdProcTbl[22](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->unk25E++;
                if (sys->unk25E < 3 - sys->unk241) {
                    fn_1_18834(sys);
                    fn_1_17CE4(sys);
                    Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 66], 1);
                    sys->subMode = 6;
                }
                else if (sys->unk25E >= 3 - sys->unk241) {
                    sys->subMode = 9;
                }
            }
            break;
        case 7:
            if ((int)mess->mode == 5) {
                HuSprAttrSet(sprite->grpId[3], sys->unk25E + 4, 4);
                HuSprAttrReset(sprite->grpId[4], sys->unk25E, 4);
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                fn_1_17FC4(sys, sys->unk25B[sys->unk25E], sys->unk25E);
                sys->subMode = 8;
            }
            break;
        case 8:
            if (GW_UNLOCKED(GwCommon.veryHardUnlock) == 1) {
                num = 4;
            }
            else {
                num = 3;
            }
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk253[sys->unk25B[sys->unk25E]] == -1) {
                        sys->unk253[sys->unk25B[sys->unk25E]] = num - 1;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk253[sys->unk25B[sys->unk25E]] = ++sys->unk253[sys->unk25B[sys->unk25E]] % num;
                }
                fn_1_19904(2);
                fn_1_17FC4(sys, sys->unk25B[sys->unk25E], sys->unk25E);
                sys->subMode = 11;
            }
            else if ((*HuPadBtnDown & 0x200) != 0) {
                MdFukiGrpSet(sys, sys->unk25B[sys->unk25E], 4);
                MdFukiMemberNoSet(sys, sys->unk25B[sys->unk25E], sys->unk25E);
                MdFukiHookSet(sys, sys->unk25B[sys->unk25E], NULL);
                MdFukiModeSet(sys, sys->unk25B[sys->unk25E], 4);
                Hu3DMotionShiftSet(model->mdlId[sys->unk24B[sys->unk25B[sys->unk25E]] + 2], model->motId[sys->unk24B[sys->unk25B[sys->unk25E]] * 2], 0.0f, 16.0f, 0x40000001);
                MdRingModeSet(sys, sys->unk25E + 4, 4);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60010);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                fn_1_19904(5);
                sys->subMode = 12;
            }
            else if ((*HuPadBtnDown & 0x100) != 0) {
                sys->unk24F[sys->unk25B[sys->unk25E]] = 3;
                if (sys->unk25E + 1 < 3 - sys->unk241) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(3, 0x60010);
                    MdMessDlgInsertMesReset();
                    MdMessDlgInsertMesAdd(0x6000C - sys->unk241 - sys->unk25E, 0);
                }
                if (sys->unk25E >= 2 - sys->unk241) {
                    fn_1_28F74(2);
                    fn_1_19904(3);
                }
                else {
                    fn_1_19904(4);
                }
                sys->subMode = 13;
            }
            break;
        case 9:
            ret = MdProcTbl[50](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 9;
            }
            break;
    }
    fn_1_19818(sys);
}

// NONMATCHING: temp register allocation differs (r0/r4/r5/r28 scratch usage, mr after MdProcTbl[2]); logic follows the asm
void fn_1_46F4(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    s16 grp;
    int ret;
    int i;

    switch (sys->subMode) {
        case 0:
            sys->unk25F = 0;
            fn_1_18910(sys);
            fn_1_18BA0(sys);
            MdSpriteDispSet(1, 0);
            MdSpriteDispSet(4, 0);
            MdSpriteDispSet(5, 0);
            MdSpriteDispSet(6, 0);
            MdSpriteDispSet(7, 0);
            grp = sprite->grpId[1];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprGrpPosSet(sprite->grpId[3], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[4], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[1], 288.0f, 240.0f);
            HuSprGrpPosSet(sprite->grpId[5], 288.0f, 160.0f);
            grp = sprite->grpId[5];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprPosSet(grp, 0, -400.0f, 0.0f);
            HuSprPosSet(grp, 1, 400.0f, 0.0f);
            grp = sprite->grpId[1];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprAttrSet(grp, 2, 4);
            HuSprAttrSet(grp, 3, 4);
            HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
            HuSprPosSet(grp, 0, -100.0f, 0.0f);
            HuSprPosSet(grp, 1, -100.0f, 0.0f);
            MdMessWinKill(0);
            MdMessWinKill(1);
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[0x3A](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, i, 9);
                        }
                        else {
                            MdRingModeSet(sys, i, 0xB);
                        }
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 9);
                        }
                        else {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 0xB);
                        }
                    }
                }
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60012);
                sys->subMode = 2;
            }
            break;
        case 2:
            if ((int)mess->mode == 5) {
                sys->subMode = 3;
            }
            break;
        case 3:
            ret = MdProcTbl[9](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 4:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk25F == -1) {
                        sys->unk25F = 2;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk25F = ++sys->unk25F % 3;
                }
                fn_1_18BA0(sys);
                fn_1_18910(sys);
                sys->subMode = 7;
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 5;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                if (sys->unk241 == 3) {
                    MdMessWinMesSet(0, sys->unk26C[0] + 0x80000);
                    MdMessWinMesSet(1, sys->unk26C[1] + 0x80000);
                    sys->subMode = 11;
                    break;
                }
                sys->unk25E = 0;
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60011);
                sys->subMode = 8;
                break;
            }
            break;
        case 5:
            ret = MdProcTbl[10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        MdRingModeSet(sys, i, 0xD);
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        MdRingModeSet(sys, sys->unk257[i] + 4, 0xD);
                    }
                }
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[0x3B](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                if (sys->unk241 == 3) {
                    for (i = 0; i < 4; i++) {
                        if (sys->unk24F[i] == 2 || sys->unk24F[i] == 3) {
                            if (sys->unk24F[i] == 2) {
                                sys->unk24F[i] = 0;
                            }
                            else if (sys->unk24F[i] == 3) {
                                sys->unk24F[i] = 1;
                            }
                            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                            MdRingModeSet(sys, i, 4);
                        }
                    }
                    sys->subMode = 2;
                    sys->flowMode = 6;
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 3) {
                        sys->unk24F[i] = 1;
                        Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                        MdRingModeSet(sys, sys->unk257[i] + 4, 4);
                        HuSprAttrSet(sprite->grpId[3], sys->unk257[i] + 4, 4);
                    }
                }
                sys->unk25E = 0;
                fn_1_18834(sys);
                fn_1_17CE4(sys);
                Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 0x42], 1);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60010);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                sys->subMode = 6;
                sys->flowMode = 6;
            }
            break;
        case 7:
            ret = MdProcTbl[0x3C](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, i, 9);
                        }
                        else {
                            MdRingModeSet(sys, i, 0xB);
                        }
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 9);
                        }
                        else {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 0xB);
                        }
                    }
                }
                sys->subMode = 4;
            }
            break;
        case 8:
            if ((int)mess->mode == 5) {
                sys->subMode = 9;
            }
            break;
        case 9:
            ret = MdProcTbl[10](sys);
            if (ret == 1) {
                HuSprAttrSet(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
                HuSprPosSet(sprite->grpId[1], 0, -100.0f, 0.0f);
                HuSprPosSet(sprite->grpId[1], 1, -100.0f, 0.0f);
                fn_1_18084(sys);
                MdProcTbl[2](sys);
                sys->subMode = 16;
            }
            break;
        case 16:
            ret = MdProcTbl[0x18](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 10;
            }
            break;
        case 17:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 2;
            }
            break;
        case 18:
            ret = MdProcTbl[0x1A](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 10;
            }
            break;
        case 19:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->unk25E++;
                if (sys->unk25E < 3 - sys->unk241) {
                    HuSprAttrSet(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                    HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                    fn_1_18084(sys);
                    sys->subMode = 16;
                    break;
                }
                if (sys->unk25E >= 3 - sys->unk241) {
                    HuSprAttrSet(sprite->grpId[1], 0, 4);
                    HuSprAttrSet(sprite->grpId[1], 1, 4);
                    MdMessWinMesSet(0, sys->unk26C[0] + 0x80000);
                    MdMessWinMesSet(1, sys->unk26C[1] + 0x80000);
                    sys->subMode = 11;
                    break;
                }
            }
            break;
        case 20:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrReset(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrSet(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                sys->unk25E--;
                fn_1_18084(sys);
                sys->subMode = 16;
            }
            break;
        case 10:
            if (sys->unk25E == 0 && (*HuPadBtnDown & 0x200) != 0) {
                HuSprAttrReset(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrSet(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60012);
                sys->subMode = 17;
                break;
            }
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk253[sys->unk26E[sys->unk25E]] == -1) {
                        sys->unk253[sys->unk26E[sys->unk25E]] = 3;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk253[sys->unk26E[sys->unk25E]] = ++sys->unk253[sys->unk26E[sys->unk25E]] % 4;
                }
                fn_1_18084(sys);
                sys->subMode = 18;
                break;
            }
            if (sys->unk25E > 0 && (*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 20;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                sys->subMode = 19;
                break;
            }
            break;
        case 11:
            ret = MdProcTbl[0x1F](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(4, 0x60013);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(sys->unk26C[0] + 0x80000, 0);
                MdMessDlgInsertMesAdd(sys->unk26C[1] + 0x80000, 1);
                sys->subMode = 12;
            }
            break;
        case 12:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    sys->subMode = 13;
                }
                else if (mess->choice == 0) {
                    sys->subMode = 14;
                }
            }
            break;
        case 13:
            ret = MdProcTbl[0x20](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinKill(0);
                MdMessWinKill(1);
                if (sys->unk241 == 3) {
                    for (i = 0; i < 3 - sys->unk241; i++) {
                        HuSprAttrSet(sprite->grpId[4], i, 4);
                        HuSprAttrReset(sprite->grpId[3], i + 4, 4);
                    }
                    HuSprAttrReset(sprite->grpId[1], 0, 4);
                    HuSprAttrReset(sprite->grpId[1], 1, 4);
                    HuSprGrpPosSet(sprite->grpId[1], 288.0f, 240.0f);
                    HuSprPosSet(sprite->grpId[1], 0, -300.0f, 0.0f);
                    HuSprPosSet(sprite->grpId[1], 1, 300.0f, 0.0f);
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x60012);
                    sys->subMode = 2;
                    break;
                }
                for (i = 0; i < 3 - sys->unk241; i++) {
                    HuSprAttrSet(sprite->grpId[4], i, 4);
                    HuSprAttrReset(sprite->grpId[3], i + 4, 4);
                }
                sys->unk25E = 0;
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60011);
                sys->subMode = 8;
            }
            break;
        case 14:
            ret = MdProcTbl[0x20](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinKill(0);
                MdMessWinKill(1);
                sys->subMode = 15;
            }
            break;
        case 15:
            ret = MdProcTbl[0x34](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 9;
            }
            break;
    }
}

// NONMATCHING: temp register allocation differs (ret lifetime / scratch regs after MdProcTbl[2]); logic follows the asm
void fn_1_5B18(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    s16 grp;
    int ret;
    int i;
    int num;

    switch (sys->subMode) {
        case 0:
            sys->unk25F = 0;
            fn_1_18910(sys);
            fn_1_18BA0(sys);
            MdSpriteDispSet(1, 0);
            MdSpriteDispSet(4, 0);
            MdSpriteDispSet(5, 0);
            MdSpriteDispSet(6, 0);
            MdSpriteDispSet(7, 0);
            grp = sprite->grpId[1];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprGrpPosSet(sprite->grpId[3], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[4], 0.0f, 0.0f);
            HuSprGrpPosSet(sprite->grpId[1], 288.0f, 240.0f);
            HuSprGrpPosSet(sprite->grpId[5], 288.0f, 160.0f);
            grp = sprite->grpId[5];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprPosSet(grp, 0, -500.0f, 0.0f);
            HuSprPosSet(grp, 1, 500.0f, 0.0f);
            grp = sprite->grpId[1];
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprAttrSet(grp, 2, 4);
            HuSprAttrSet(grp, 3, 4);
            HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
            HuSprPosSet(grp, 0, -100.0f, 0.0f);
            HuSprPosSet(grp, 1, -100.0f, 0.0f);
            MdMessWinKill(0);
            MdMessWinKill(1);
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[0x3A](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, i, 9);
                        }
                        else {
                            MdRingModeSet(sys, i, 0xB);
                        }
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 9);
                        }
                        else {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 0xB);
                        }
                    }
                }
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60012);
                fn_1_28FAC(2, 0x20004);
                sys->unk20 = 0;
                sys->subMode = 2;
            }
            break;
        case 2:
            ret = MdProcTbl[9](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinMesSet(0, 0x8002D);
                MdMessWinMesSet(1, 0x8002D);
                sys->subMode = 3;
            }
            break;
        case 3:
            ret = MdProcTbl[0x1F](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 4:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk25F == -1) {
                        sys->unk25F = 2;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk25F = ++sys->unk25F % 3;
                }
                fn_1_19904(2);
                fn_1_18BA0(sys);
                fn_1_18910(sys);
                sys->subMode = 7;
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                fn_1_19904(5);
                fn_1_28F74(2);
                sys->unk20 = 0;
                sys->subMode = 5;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                if (sys->unk241 == 3) {
                    MdMessWinKill(0);
                    MdMessWinKill(1);
                    MdMessWinMesSet(0, sys->unk26C[0] + 0x80000);
                    MdMessWinMesSet(1, sys->unk26C[1] + 0x80000);
                    fn_1_1923C(sys);
                    fn_1_19904(3);
                    sys->subMode = 17;
                    break;
                }
                sys->unk25E = 0;
                MdMessWinKill(0);
                MdMessWinKill(1);
                MdMessWinMesSet(0, sys->unk26C[0] + 0x80000);
                MdMessWinMesSet(1, sys->unk26C[1] + 0x80000);
                fn_1_1923C(sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60011);
                fn_1_19904(3);
                sys->subMode = 9;
                break;
            }
            break;
        case 5:
            ret = MdProcTbl[0x20](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinKill(0);
                MdMessWinKill(1);
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        MdRingModeSet(sys, i, 0xD);
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        MdRingModeSet(sys, sys->unk257[i] + 4, 0xD);
                    }
                }
                sys->subMode = 8;
            }
            break;
        case 7:
            ret = MdProcTbl[0x3C](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, i, 9);
                        }
                        else {
                            MdRingModeSet(sys, i, 0xB);
                        }
                    }
                    else if (sys->unk24F[i] == 1 || sys->unk24F[i] == 3) {
                        if (sys->unk264[i] < 2) {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 9);
                        }
                        else {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 0xB);
                        }
                    }
                }
                sys->subMode = 4;
            }
            break;
        case 8:
            ret = MdProcTbl[0x3B](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                if (sys->unk241 == 3) {
                    for (i = 0; i < 4; i++) {
                        if (sys->unk24F[i] == 2 || sys->unk24F[i] == 3) {
                            if (sys->unk24F[i] == 2) {
                                sys->unk24F[i] = 0;
                            }
                            else if (sys->unk24F[i] == 3) {
                                sys->unk24F[i] = 1;
                            }
                            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                            MdRingModeSet(sys, i, 4);
                        }
                    }
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x6000F);
                    fn_1_28FAC(2, 0x20004);
                    sys->subMode = 2;
                    sys->flowMode = 6;
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 3) {
                        sys->unk24F[i] = 1;
                        Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                        MdRingModeSet(sys, sys->unk257[i] + 4, 4);
                        HuSprAttrSet(sprite->grpId[3], sys->unk257[i] + 4, 4);
                    }
                }
                sys->unk25E = 0;
                fn_1_18834(sys);
                fn_1_17CE4(sys);
                Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 0x42], 1);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60010);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                sys->subMode = 6;
                sys->flowMode = 6;
            }
            break;
        case 9:
            ret = MdProcTbl[10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrSet(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
                HuSprPosSet(sprite->grpId[1], 0, -100.0f, 0.0f);
                HuSprPosSet(sprite->grpId[1], 1, -100.0f, 0.0f);
                fn_1_18084(sys);
                sys->subMode = 10;
            }
            break;
        case 10:
            ret = MdProcTbl[0x18](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 11;
            }
            break;
        case 11:
            if (sys->unk25E == 0 && (*HuPadBtnDown & 0x200) != 0) {
                HuSprAttrReset(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrSet(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60012);
                fn_1_19904(5);
                sys->subMode = 12;
                break;
            }
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if (GW_UNLOCKED(GwCommon.veryHardUnlock) == 1) {
                    num = 4;
                }
                else {
                    num = 3;
                }
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk253[sys->unk26E[sys->unk25E]] == -1) {
                        sys->unk253[sys->unk26E[sys->unk25E]] = num - 1;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk253[sys->unk26E[sys->unk25E]] = ++sys->unk253[sys->unk26E[sys->unk25E]] % num;
                }
                fn_1_18084(sys);
                fn_1_19904(2);
                sys->subMode = 14;
                break;
            }
            if (sys->unk25E > 0 && (*HuPadBtnDown & 0x200) != 0) {
                fn_1_19904(5);
                sys->subMode = 15;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                if (sys->unk25E >= 2 - sys->unk241) {
                    fn_1_19904(3);
                }
                else {
                    fn_1_19904(4);
                }
                sys->subMode = 16;
                break;
            }
            break;
        case 12:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 13;
            }
            break;
        case 13:
            ret = MdProcTbl[9](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinKill(0);
                MdMessWinKill(1);
                MdMessWinMesSet(0, 0x8002D);
                MdMessWinMesSet(1, 0x8002D);
                fn_1_1923C(sys);
                sys->subMode = 4;
            }
            break;
        case 14:
            ret = MdProcTbl[0x1A](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 11;
            }
            break;
        case 15:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrReset(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                HuSprAttrSet(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                sys->unk25E--;
                fn_1_18084(sys);
                sys->subMode = 10;
            }
            break;
        case 16:
            ret = MdProcTbl[0x19](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->unk25E++;
                if (sys->unk25E < 3 - sys->unk241) {
                    HuSprAttrSet(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                    HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                    fn_1_18084(sys);
                    sys->subMode = 10;
                    break;
                }
                if (sys->unk25E >= 3 - sys->unk241) {
                    HuSprAttrSet(sprite->grpId[1], 0, 4);
                    HuSprAttrSet(sprite->grpId[1], 1, 4);
                    sys->subMode = 17;
                    break;
                }
            }
            break;
        case 17:
            MdMessDlgMesSet(0, -1);
            MdMessDlgMesSet(4, 0x60013);
            MdMessDlgInsertMesReset();
            MdMessDlgInsertMesAdd(sys->unk26C[0] + 0x80000, 0);
            MdMessDlgInsertMesAdd(sys->unk26C[1] + 0x80000, 1);
            sys->subMode = 18;
            break;
        case 18:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    if (sys->unk241 == 3) {
                        for (i = 0; i < 3 - sys->unk241; i++) {
                            HuSprAttrSet(sprite->grpId[4], i, 4);
                            HuSprAttrReset(sprite->grpId[3], i + 4, 4);
                        }
                        HuSprAttrReset(sprite->grpId[1], 0, 4);
                        HuSprAttrReset(sprite->grpId[1], 1, 4);
                        HuSprGrpPosSet(sprite->grpId[1], 288.0f, 240.0f);
                        HuSprPosSet(sprite->grpId[1], 0, -300.0f, 0.0f);
                        HuSprPosSet(sprite->grpId[1], 1, 300.0f, 0.0f);
                        MdMessDlgMesSet(0, -1);
                        MdMessDlgMesSet(1, 0x60012);
                        MdMessWinKill(0);
                        MdMessWinKill(1);
                        MdMessWinMesSet(0, 0x8002D);
                        MdMessWinMesSet(1, 0x8002D);
                        fn_1_1923C(sys);
                        sys->subMode = 2;
                        break;
                    }
                    for (i = 0; i < 3 - sys->unk241; i++) {
                        HuSprAttrSet(sprite->grpId[4], i, 4);
                        HuSprAttrReset(sprite->grpId[3], i + 4, 4);
                    }
                    sys->unk25E = 0;
                    HuSprAttrSet(sprite->grpId[3], sys->unk257[sys->unk26E[sys->unk25E]] + 4, 4);
                    HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], 4);
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x60011);
                    sys->subMode = 9;
                    break;
                }
                else if (mess->choice == 0) {
                    sys->unk20 = 1;
                    sys->subMode = 19;
                    break;
                }
            }
            break;
        case 19:
            ret = MdProcTbl[0x20](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessWinKill(0);
                MdMessWinKill(1);
                sys->subMode = 20;
            }
            break;
        case 20:
            ret = MdProcTbl[0x34](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 9;
            }
            break;
    }
}

// NONMATCHING: temp register allocation differs; logic follows the asm
void fn_1_716C(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int ret;
    s16 grp;
    HuVecF *scale;
    HuVecF *pos;
    int i;

    switch (sys->subMode) {
        case 0:
            sys->unk271 = 0;
            sys->unk27C = lbl_1_data_178[80].y;
            sys->unk274 = 90.0f + 51.42857f * sys->unk271;
            for (i = 0; i < 7; i++) {
                Hu3DModelAttrReset(model->mdlId[i + 32], 1);
            }
            for (i = 0; i < 7; i++) {
                scale = model->scaleP[i + 32];
                pos = model->posP[i + 32];
                pos->x = lbl_1_data_178[78].x + sys->unk27C * cos(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
                pos->z = lbl_1_data_178[78].z + sys->unk27C * sin(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
                pos->y = lbl_1_data_178[78].y;
                scale->x = 0.0f;
                scale->y = 0.0f;
                scale->z = 0.0f;
            }
            grp = sprite->grpId[1];
            HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprAttrSet(grp, 2, 4);
            HuSprAttrSet(grp, 3, 4);
            HuSprPosSet(grp, 0, -100.0f, 0.0f);
            HuSprPosSet(grp, 1, -100.0f, 0.0f);
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[0x3D](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                fn_1_18BD8(sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk271 * 2 + 0x70001);
                sys->subMode = 2;
            }
            break;
        case 2:
            sys->unk10 = 0;
            sys->unk4 = 0;
            sys->subMode = 3;
            break;
        case 3:
            ret = MdProcTbl[0xC](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 4:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                sys->unk272 = sys->unk271;
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    sys->unk271 = ++sys->unk271 % 7;
                    sys->subMode = 9;
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    if (--sys->unk271 == -1) {
                        sys->unk271 = 6;
                    }
                    sys->subMode = 10;
                }
                fn_1_19904(2);
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                fn_1_19904(3);
                sys->subMode = 11;
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 5;
                fn_1_19904(5);
                break;
            }
            break;
        case 5:
            ret = MdProcTbl[0xD](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[0x3E](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrSet(sprite->grpId[6], sys->unk271, 4);
                if (sys->unk23E == 0) {
                    sys->subMode = 7;
                }
                else if (sys->unk23E == 1) {
                    sys->subMode = 8;
                }
            }
            break;
        case 7:
            ret = MdProcTbl[0x33](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                if (sys->unk241 == 3) {
                    for (i = 0; i < 4; i++) {
                        if (sys->unk24F[i] == 2 || sys->unk24F[i] == 3) {
                            if (sys->unk24F[i] == 2) {
                                sys->unk24F[i] = 0;
                            }
                            else if (sys->unk24F[i] == 3) {
                                sys->unk24F[i] = 1;
                            }
                            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                            MdRingModeSet(sys, i, 4);
                        }
                    }
                    for (i = 0; i < 3 - sys->unk241; i++) {
                        HuSprAttrSet(sprite->grpId[3], i + 4, 4);
                        HuSprAttrSet(sprite->grpId[4], i, 4);
                    }
                    for (i = 0; i < 4; i++) {
                        HuSprAttrSet(sprite->grpId[3], i, 4);
                    }
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x6000F);
                    sys->subMode = 2;
                    sys->flowMode = 6;
                    break;
                }
                for (i = 0; i < 4; i++) {
                    if (sys->unk24F[i] == 3) {
                        sys->unk24F[i] = 1;
                        Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
                        MdRingModeSet(sys, sys->unk257[i] + 4, 4);
                    }
                }
                for (i = 0; i < 3 - sys->unk241; i++) {
                    HuSprAttrSet(sprite->grpId[4], i, 4);
                }
                sys->unk25E = 0;
                fn_1_18834(sys);
                fn_1_17CE4(sys);
                Hu3DModelAttrReset(model->mdlId[sys->unk25B[sys->unk25E] + 0x42], 1);
                fn_1_19818(sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60010);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(0x6000D - sys->unk241 - sys->unk25E, 0);
                sys->subMode = 6;
                sys->flowMode = 6;
            }
            break;
        case 8:
            ret = MdProcTbl[0x35](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, 0x60012);
                for (i = 0; i < 3 - sys->unk241; i++) {
                    HuSprAttrReset(sprite->grpId[3], i + 4, 4);
                    HuSprAttrSet(sprite->grpId[4], i, 4);
                }
                sys->unk20 = 1;
                sys->subMode = 2;
                sys->flowMode = 8;
            }
            break;
        case 9:
        case 10:
            ret = MdProcTbl[sys->subMode + 0x36](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                fn_1_18BD8(sys);
                sys->unk10 = 1;
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk271 * 2 + 0x70001);
                sys->subMode = 4;
            }
            break;
        case 11:
            ret = MdProcTbl[0xD](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 12;
            }
            break;
        case 12:
            ret = MdProcTbl[0x41](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 10;
            }
            break;
    }
}

// NONMATCHING: temp register allocation differs; logic follows the asm
void fn_1_7C88(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int ret;
    s16 grp;
    int i;

    switch (sys->subMode) {
        case 0:
            Hu3DModelAttrReset(model->mdlId[59], 1);
            for (i = 0; i < 5; i++) {
                if (i == sys->unk281) {
                    Hu3DModelAttrReset(model->mdlId[i + 60], 1);
                }
                else {
                    Hu3DModelAttrSet(model->mdlId[i + 60], 1);
                }
            }
            Hu3DModelAttrReset(model->mdlId[65], 1);
            Hu3DAnmNoSet(model->animId[0], sys->unk280);
            Hu3DAnmNoSet(model->animId[2], sys->unk282);
            *model->posP[59] = lbl_1_data_178[81];
            for (i = 0; i < 5; i++) {
                *model->posP[i + 60] = lbl_1_data_178[84];
            }
            *model->posP[65] = lbl_1_data_178[87];
            model->scaleP[59]->x = 0.0f;
            model->scaleP[59]->y = 0.0f;
            model->scaleP[59]->z = 0.0f;
            for (i = 0; i < 5; i++) {
                model->scaleP[i + 60]->x = 0.0f;
                model->scaleP[i + 60]->y = 0.0f;
                model->scaleP[i + 60]->z = 0.0f;
            }
            model->scaleP[65]->x = 0.0f;
            model->scaleP[65]->y = 0.0f;
            model->scaleP[65]->z = 0.0f;
            grp = sprite->grpId[1];
            HuSprGrpPosSet(sprite->grpId[1], 288.0f, 240.0f);
            HuSprAttrReset(grp, 0, 4);
            HuSprAttrReset(grp, 1, 4);
            HuSprPosSet(grp, 0, -300.0f, 0.0f);
            HuSprPosSet(grp, 1, 300.0f, 0.0f);
            if (sys->unk280 == 0) {
                HuSprAttrSet(sprite->grpId[1], 0, 4);
            }
            else if (sys->unk280 == 8) {
                HuSprAttrSet(sprite->grpId[1], 1, 4);
            }
            else {
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
            }
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[0x43](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60016);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(sys->unk280 + 0x60017, 0);
                sys->subMode = 2;
            }
            break;
        case 2:
            if ((int)mess->mode == 5) {
                sys->unk10 = 0;
                sys->unk4 = 0;
                sys->subMode = 3;
            }
            break;
        case 3:
            ret = MdProcTbl[0xF](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 4:
            if (((sys->pad.DStkDown[0] & 1) != 0 && sys->unk280 != 0)
                || ((sys->pad.DStkDown[0] & 2) != 0 && sys->unk280 != 8)
                || ((*HuPadBtnDown & 0x40) != 0 && sys->unk280 != 0)
                || ((*HuPadBtnDown & 0x20) != 0 && sys->unk280 != 8)) {
                if ((*HuPadBtnDown & 0x40) != 0) {
                    sys->unk20 = 0;
                    sys->unk280 = 0;
                }
                else if ((*HuPadBtnDown & 0x20) != 0) {
                    sys->unk20 = 1;
                    sys->unk280 = 8;
                }
                else if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk280 == -1) {
                        sys->unk280 = 0;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    if (++sys->unk280 == 9) {
                        sys->unk280 = 8;
                    }
                }
                Hu3DAnmNoSet(model->animId[0], sys->unk280);
                if (sys->unk280 == 0) {
                    HuSprAttrSet(sprite->grpId[1], 0, 4);
                    HuSprAttrReset(sprite->grpId[1], 1, 4);
                }
                else if (sys->unk280 == 8) {
                    HuSprAttrSet(sprite->grpId[1], 1, 4);
                    HuSprAttrReset(sprite->grpId[1], 0, 4);
                }
                else {
                    HuSprAttrReset(sprite->grpId[1], 0, 4);
                    HuSprAttrReset(sprite->grpId[1], 1, 4);
                }
                sys->unk10 = 1;
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60016);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(sys->unk280 + 0x60017, 0);
                fn_1_19904(2);
                sys->unk24 = 1;
                sys->subMode = 28;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                fn_1_19904(3);
                sys->subMode = 8;
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 5;
                fn_1_19904(5);
                break;
            }
            break;
        case 28:
            ret = MdProcTbl[0x11](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 4;
            }
            break;
        case 5:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[0x44](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 7;
            }
            break;
        case 7:
            ret = MdProcTbl[0x42](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk271 * 2 + 0x70001);
                sys->subMode = 2;
                sys->flowMode = 9;
            }
            break;
        case 8:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 9;
            }
            break;
        case 9:
            ret = MdProcTbl[0x45](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk281 + 0x60020);
                sys->subMode = 10;
            }
            break;
        case 10:
            ret = MdProcTbl[0x47](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 11;
            }
            break;
        case 11:
            if ((int)mess->mode == 5) {
                HuSprAttrReset(sprite->grpId[1], 0, 4);
                HuSprAttrReset(sprite->grpId[1], 1, 4);
                sys->subMode = 12;
            }
            break;
        case 12:
            ret = MdProcTbl[0xF](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 13;
            }
            break;
        case 13:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk281 == -1) {
                        sys->unk281 = 4;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk281 = ++sys->unk281 % 5;
                }
                fn_1_19904(2);
                for (i = 0; i < 5; i++) {
                    if (i == sys->unk281) {
                        Hu3DModelAttrReset(model->mdlId[i + 60], 1);
                        model->scaleP[i + 60]->x = 1.0f;
                        model->scaleP[i + 60]->y = 1.0f;
                        model->scaleP[i + 60]->z = 1.0f;
                    }
                    else {
                        Hu3DModelAttrSet(model->mdlId[i + 60], 1);
                        model->scaleP[i + 60]->x = 0.0f;
                        model->scaleP[i + 60]->y = 0.0f;
                        model->scaleP[i + 60]->z = 0.0f;
                    }
                }
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk281 + 0x60020);
                sys->unk24 = 0;
                sys->subMode = 29;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                sys->subMode = 17;
                fn_1_19904(3);
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 14;
                fn_1_19904(5);
                break;
            }
            break;
        case 29:
            ret = MdProcTbl[0x11](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 13;
            }
            break;
        case 14:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 15;
            }
            break;
        case 15:
            ret = MdProcTbl[0x48](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60016);
                MdMessDlgInsertMesReset();
                MdMessDlgInsertMesAdd(sys->unk280 + 0x60017, 0);
                sys->subMode = 16;
            }
            break;
        case 16:
            ret = MdProcTbl[0x46](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                if (sys->unk280 == 0) {
                    HuSprAttrSet(sprite->grpId[1], 0, 4);
                }
                else if (sys->unk280 == 8) {
                    HuSprAttrSet(sprite->grpId[1], 1, 4);
                }
                else {
                    HuSprAttrReset(sprite->grpId[1], 0, 4);
                    HuSprAttrReset(sprite->grpId[1], 1, 4);
                }
                sys->subMode = 3;
            }
            break;
        case 17:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 18;
            }
            break;
        case 18:
            ret = MdProcTbl[0x49](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk282 + 0x60025);
                sys->subMode = 19;
            }
            break;
        case 19:
            ret = MdProcTbl[0x4B](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 20;
            }
            break;
        case 20:
            if ((int)mess->mode == 5) {
                sys->subMode = 21;
            }
            break;
        case 21:
            ret = MdProcTbl[0xF](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 22;
            }
            break;
        case 22:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if ((sys->pad.DStkDown[0] & 1) != 0) {
                    sys->unk20 = 0;
                    if (--sys->unk282 == -1) {
                        sys->unk282 = 1;
                    }
                }
                else if ((sys->pad.DStkDown[0] & 2) != 0) {
                    sys->unk20 = 1;
                    sys->unk282 = ++sys->unk282 % 2;
                }
                Hu3DAnmNoSet(model->animId[2], sys->unk282);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk282 + 0x60025);
                fn_1_19904(2);
                sys->unk24 = 0;
                sys->subMode = 30;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                sys->subMode = 26;
                fn_1_19904(3);
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                sys->subMode = 23;
                fn_1_19904(5);
                break;
            }
            break;
        case 30:
            ret = MdProcTbl[0x11](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 22;
            }
            break;
        case 23:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 24;
            }
            break;
        case 24:
            ret = MdProcTbl[0x4C](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk281 + 0x60020);
                sys->subMode = 25;
            }
            break;
        case 25:
            ret = MdProcTbl[0x4A](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 11;
            }
            break;
        case 26:
            ret = MdProcTbl[0x10](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 27;
            }
            break;
        case 27:
            ret = MdProcTbl[0x4D](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 11;
            }
            break;
    }
}

// NONMATCHING: temp register allocation differs; logic follows the asm
void fn_1_8F18(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    s16 grp;
    int i;
    int ret;

    switch (sys->subMode) {
        case 0:
            sys->unk287 = 0;
            MdSpriteDispSet(1, 1);
            MdSpriteDispSet(7, 1);
            grp = sprite->grpId[1];
            HuSprGrpPosSet(grp, 0.0f, 0.0f);
            for (i = 0; i < 8; i++) {
                HuSprAttrReset(grp, i, 4);
                HuSprPosSet(grp, i, -100.0f, -100.0f);
            }
            grp = sprite->grpId[7];
            HuSprGrpPosSet(grp, 0.0f, 0.0f);
            for (i = 0; i < 8; i++) {
                HuSprAttrReset(grp, i, 4);
                HuSprPosSet(grp, i, -100.0f, -100.0f);
            }
            sys->subMode = 1;
            break;
        case 1:
            ret = MdProcTbl[0x36](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 2;
            }
            break;
        case 2:
            ret = MdProcTbl[0x12](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60027);
                MdMessDlgInsertMesReset();
                if (sys->unk23E == 0) {
                    MdMessDlgInsertMesAdd(sys->unk24B[sys->unk287], 0);
                }
                else if (sys->unk23E == 1) {
                    MdMessDlgInsertMesAdd(sys->unk26C[sys->unk287] + 0x80000, 0);
                }
                fn_1_18C68(sys, 0);
                sys->subMode = 3;
            }
            break;
        case 3:
            if ((sys->pad.DStkDown[0] & 1) != 0 || (sys->pad.DStkDown[0] & 2) != 0) {
                if (sys->unk23E == 0) {
                    if ((sys->pad.DStkDown[0] & 1) != 0) {
                        sys->unk20 = 0;
                        if (--sys->unk287 == -1) {
                            sys->unk287 = 3;
                        }
                    }
                    else if ((sys->pad.DStkDown[0] & 2) != 0) {
                        sys->unk20 = 1;
                        sys->unk287 = ++sys->unk287 % 4;
                    }
                }
                else if (sys->unk23E == 1) {
                    if ((sys->pad.DStkDown[0] & 1) != 0) {
                        sys->unk20 = 0;
                        if (--sys->unk287 == -1) {
                            sys->unk287 = 1;
                        }
                    }
                    else if ((sys->pad.DStkDown[0] & 2) != 0) {
                        sys->unk20 = 1;
                        sys->unk287 = ++sys->unk287 % 2;
                    }
                }
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(3, 0x60027);
                MdMessDlgInsertMesReset();
                if (sys->unk23E == 0) {
                    MdMessDlgInsertMesAdd(sys->unk24B[sys->unk287], 0);
                }
                else if (sys->unk23E == 1) {
                    MdMessDlgInsertMesAdd(sys->unk26C[sys->unk287] + 0x80000, 0);
                }
                fn_1_18C68(sys, 0);
                fn_1_19904(2);
                sys->subMode = 4;
                break;
            }
            if ((sys->pad.DStkDown[0] & 8) != 0 || (sys->pad.DStkDown[0] & 4) != 0) {
                if ((sys->pad.DStkDown[0] & 8) != 0) {
                    sys->unk20 = 2;
                    sys->unk283[sys->unk287] = ++sys->unk283[sys->unk287] % 10;
                }
                else if ((sys->pad.DStkDown[0] & 4) != 0) {
                    sys->unk20 = 3;
                    if (--sys->unk283[sys->unk287] == -1) {
                        sys->unk283[sys->unk287] = 9;
                    }
                }
                fn_1_18C68(sys, 0);
                fn_1_19904(2);
                sys->subMode = 4;
                break;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                sys->subMode = 8;
                fn_1_19904(3);
                break;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                grp = sprite->grpId[7];
                for (i = 0; i < 8; i++) {
                    HuSprPosSet(grp, i, -100.0f, -100.0f);
                }
                fn_1_19904(5);
                sys->subMode = 5;
                break;
            }
            break;
        case 4:
            ret = MdProcTbl[0x14](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 3;
            }
            break;
        case 5:
            ret = MdProcTbl[0x13](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 6;
            }
            break;
        case 6:
            ret = MdProcTbl[0x37](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 7;
            }
            break;
        case 7:
            ret = MdProcTbl[0x4E](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                MdMessDlgMesSet(0, -1);
                MdMessDlgMesSet(1, sys->unk282 + 0x60025);
                grp = sprite->grpId[1];
                HuSprGrpPosSet(grp, 288.0f, 240.0f);
                for (i = 0; i < 8; i++) {
                    HuSprPosSet(grp, i, -350.0f, 0.0f);
                }
                sys->subMode = 20;
                sys->flowMode = 10;
            }
            break;
        case 8:
            ret = MdProcTbl[0x13](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 9;
            }
            break;
        case 9:
            ret = MdProcTbl[0x38](sys);
            if (ret == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 0;
                sys->flowMode = 12;
            }
            break;
    }
}

typedef struct NelEffect_s {
    int parManId[3];
} NELEFFECT;

static inline NELEFFECT *ParticleDotCreateInl(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    NELEFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(NELEFFECT), HU_MEMNUM_OVL);
    
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot1);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[1] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot2);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDANGLE|HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED90|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, (s32)frandmod(40)+70, 0, (s32)frandmod(80)-40);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[2] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot3);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static inline void ParticleDotPosSetInl(NELEFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[1], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[1], 2);
    Hu3DParManAttrReset(effectP->parManId[1], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[2], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[2], 5);
    Hu3DParManAttrReset(effectP->parManId[2], HU3D_PARMAN_ATTR_TIMEUP);
}

static inline NELEFFECT *ParticleGlowCreateInl(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    NELEFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(NELEFFECT), HU_MEMNUM_OVL);
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &ParticleGlow);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static inline void ParticleGlowPosSetInl(NELEFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
}

typedef struct NelEffectPair_s {
    NELEFFECT *dot;
    NELEFFECT *glow;
} NELEFFECT_PAIR;

static NELEFFECT_PAIR lbl_1_bss_CC[4];

void fn_1_974C(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int i;
    int ret;

    switch (sys->subMode) {
        case 0:
            MdMessDlgMesSet(0, -1);
            MdMessDlgMesSet(2, 0x60028);
            fn_1_19904(10);
            sys->subMode = 1;
            break;
        case 1:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(2, 0x60029);
                    sys->subMode = 2;
                }
                else if (mess->choice == 0) {
                    MdMessDlgMesSet(0, -1);
                    MdMessDlgMesSet(1, 0x6002A);
                    fn_1_19B10(1);
                    sys->subMode = 4;
                }
            }
            break;
        case 9:
            if ((ret = MdProcTbl[0x39](sys)) == 1) {
                MdProcTbl[2](sys);
                sys->subMode = 2;
                sys->flowMode = 11;
            }
            break;
        case 2:
            if ((int)mess->mode == 5) {
                if (mess->choice == -1 || mess->choice == 1) {
                    sys->subMode = 9;
                }
                else if (mess->choice == 0) {
                    MdSpriteDispSet(3, 0);
                    MdSpriteDispSet(4, 0);
                    MdSpriteDispSet(6, 0);
                    MdSpriteDispSet(7, 0);
                    for (i = 0; i < 4; i++) {
                        if (sys->unk24F[i] == 2) {
                            MdRingModeSet(sys, i, 4);
                        }
                        else if (sys->unk24F[i] == 3) {
                            MdRingModeSet(sys, sys->unk257[i] + 4, 4);
                        }
                    }
                    sys->subMode = 3;
                }
            }
            break;
        case 3:
            if ((ret = MdProcTbl[0x5A](sys)) == 1) {
                MdProcTbl[2](sys);
                HuSprAttrSet(sprite->grpId[1], 4, 4);
                HuSprAttrSet(sprite->grpId[1], 5, 4);
                HuSprAttrSet(sprite->grpId[1], 6, 4);
                HuSprAttrSet(sprite->grpId[1], 7, 4);
                for (i = 0; i < 11; i++) {
                    MdRingDispSet(sys, i, 1);
                }
                Hu3DModelAttrSet(model->mdlId[1], 1);
                for (i = 0; i < 10; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 2], 1);
                }
                Hu3DLayerHookSet(9, NULL);
                MdFukiInit(sys);
                sys->subMode = 0;
                sys->flowMode = 4;
            }
            break;
        case 4:
            Hu3DModelAttrSet(model->mdlId[1], 1);
            for (i = 0; i < 10; i++) {
                Hu3DModelAttrSet(model->mdlId[i + 2], 1);
            }
            for (i = 0; i < 10; i++) {
                Hu3DModelAttrSet(model->mdlId[i + 16], 1);
            }
            for (i = 0; i < 4; i++) {
                Hu3DModelAttrReset(model->mdlId[sys->unk24B[i] + 2], 1);
                Hu3DModelLayerSet(model->mdlId[sys->unk24B[i] + 2], 5);
                Hu3DModelCameraSet(model->mdlId[sys->unk24B[i] + 2], sys->camera->camera[2].bit);
                Hu3DModelPosSet(model->mdlId[sys->unk24B[i] + 2], lbl_1_data_178[i + 0x5B].x, lbl_1_data_178[i + 0x5B].y, lbl_1_data_178[i + 0x5B].z);
            }
            Hu3DLayerHookSet(9, NULL);
            for (i = 0; i < 4; i++) {
                lbl_1_bss_CC[i].dot = ParticleDotCreateInl(sprite->animP[29], 5, sys->camera->camera[2].bit);
                ParticleDotPosSetInl(lbl_1_bss_CC[i].dot, model->posP[sys->unk24B[i] + 2]);
                lbl_1_bss_CC[i].glow = ParticleGlowCreateInl(sprite->animP[27], 5, sys->camera->camera[2].bit);
                ParticleGlowPosSetInl(lbl_1_bss_CC[i].glow, model->posP[sys->unk24B[i] + 2]);
            }
            fn_1_19904(7);
            MdSpriteDispSet(3, 0);
            MdSpriteDispSet(4, 0);
            MdSpriteDispSet(7, 0);
            for (i = 0; i < 4; i++) {
                if (sys->unk24F[i] == 2) {
                    MdRingModeSet(sys, i, 4);
                }
                else if (sys->unk24F[i] == 3) {
                    MdRingModeSet(sys, sys->unk257[i] + 4, 4);
                }
            }
            MdMessWinKill(2);
            sys->subMode = 5;
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                ParticleGlowPosSetInl(lbl_1_bss_CC[i].glow, model->posP[sys->unk24B[i] + 2]);
            }
            WipeColorSet(255, 255, 255);
            WipeCreate(2, 0, 60);
            fn_1_19904(1);
            sys->subMode = 6;
            break;
        case 7:
            if ((ret = MdProcTbl[0x59](sys)) == 1) {
                WipeColorSet(255, 255, 255);
                WipeCreate(2, 0, 60);
                fn_1_19904(1);
                MdProcTbl[2](sys);
                sys->subMode = 6;
            }
            for (i = 0; i < 4; i++) {
                ParticleGlowPosSetInl(lbl_1_bss_CC[i].glow, model->posP[sys->unk24B[i] + 2]);
            }
            break;
        case 6:
            MdProcTbl[0x59](sys);
            for (i = 0; i < 4; i++) {
                ParticleGlowPosSetInl(lbl_1_bss_CC[i].glow, model->posP[sys->unk24B[i] + 2]);
            }
            if (WipeCheckEnd() == 0) {
                MdProcTbl[2](sys);
                fn_1_17354(sys);
                CharDataClose(-1);
                CharMotionInit(GwPlayerConf[0].charNo);
                CharMotionInit(GwPlayerConf[1].charNo);
                CharMotionInit(GwPlayerConf[2].charNo);
                CharMotionInit(GwPlayerConf[3].charNo);
                omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                sys->unk224 = 1;
                sys->unk228 = lbl_1_data_140[sys->unk271];
                sys->unk240 = 1;
                sys->exitF = 1;
            }
            break;
        case 8:
            if (sys->loadState == 2) {
                CharDataClose(-1);
                CharMotionInit(GwPlayerConf[0].charNo);
                CharMotionInit(GwPlayerConf[1].charNo);
                CharMotionInit(GwPlayerConf[2].charNo);
                CharMotionInit(GwPlayerConf[3].charNo);
                omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                sys->unk224 = 1;
                sys->unk228 = lbl_1_data_140[sys->unk271];
                sys->unk240 = 1;
                sys->exitF = 1;
            }
            break;
    }
}

int fn_1_A4D4(SYS *sys)
{
    MDCTRL *ctrl = &sys->ctrl;

    MdSpriteCreate(sys);
    HuPrcVSleep();
    MdRingCreate(sys);
    MdModelCreate(sys);
    MdToueiTexBufInit(sys);
    HuPrcVSleep();
    MdParticleCreate(sys);
    MdToueiMdlInit(sys);
    MdFukiInit(sys);
    HuPrcVSleep();
    HuDataDirClose(0xC30000);
    return 0;
}

int fn_1_A554(SYS *sys)
{
    if (sys->unk240 == 0) {
        WipeCreate(2, 0, 60);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
    }
    fn_1_19904(11);
    MdMessKill(sys->mess); // ORIGINAL BUG: callee takes no argument
    if (sys->unk224 == 0) {
        omOvlGotoEx(sys->unk228, 1, 0, 0);
    }
    else if (sys->unk224 == 1) {
        omOvlCallEx(sys->unk228, 1, 0, 0);
    }
    else if (sys->unk224 == 2) {
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

int fn_1_A61C(SYS *sys)
{
    sys->unk14 = 0;
    sys->unk18 = 0;
    sys->unk1C = 0;
    sys->unk2C[0] = 0.0f;
    sys->unk2C[1] = 0.0f;
    sys->unk2C[2] = 0.0f;
    sys->unk2C[3] = 0.0f;
    sys->unk2C[4] = 0.0f;
    sys->unk40[0] = 0.0f;
    sys->unk40[1] = 0.0f;
    sys->unk40[2] = 0.0f;
    sys->unk40[3] = 0.0f;
    sys->unk40[4] = 0.0f;
    sys->unk134 = 0.0f;
    sys->unk138 = 0.0f;
    return 0;
}

int fn_1_A6FC(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[15], 2, &pos);
        sys->unk54[0] = pos.x - lbl_1_data_178[5].x;
        sys->unk54[1] = pos.y;
        MdMathPoint3Dto2D(&lbl_1_data_178[16], 2, &pos);
        sys->unk54[3] = pos.x + lbl_1_data_178[5].x;
        sys->unk54[4] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[3], sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_A898(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;

    if (sys->unk14 == 0) {
        p = MdSpritePosGet(1, 0);
        sys->unk54[0] = p->x;
        sys->unk54[1] = p->y;
        p = MdSpritePosGet(1, 1);
        sys->unk54[3] = p->x;
        sys->unk54[4] = p->y;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[3], 588.0f, sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_A9D8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[sys->unk20 + 15], 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = pos.x - lbl_1_data_178[5].x;
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        }
        else if (sys->unk20 == 1) {
            sys->unk84 = pos.x + lbl_1_data_178[5].x;
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[5].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[5].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    }
    else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[5].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[5].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[5].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        }
        else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}

int fn_1_ADE8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x15], 2, &pos);
        sys->unk54[0] = (pos.x - lbl_1_data_178[6].x);
        sys->unk54[1] = pos.y;
        MdMathPoint3Dto2D(&lbl_1_data_178[0x18], 2, &pos);
        sys->unk54[3] = (pos.x + lbl_1_data_178[6].x);
        sys->unk54[4] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[3], sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_AF84(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x15], 2, &pos);
        sys->unk54[0] = (pos.x - lbl_1_data_178[6].x);
        sys->unk54[1] = pos.y;
        MdMathPoint3Dto2D(&lbl_1_data_178[0x18], 2, &pos);
        sys->unk54[3] = (pos.x + lbl_1_data_178[6].x);
        sys->unk54[4] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[3], 588.0f, sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_B120(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[(sys->unk20 * 3) + 0x15], 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = (pos.x - lbl_1_data_178[6].x);
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        } else if (sys->unk20 == 1) {
            sys->unk84 = (pos.x + lbl_1_data_178[6].x);
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    } else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        } else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}



int fn_1_B534(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x3E], 2, &pos);
        sys->unk54[0] = (pos.x - lbl_1_data_178[8].x);
        sys->unk54[1] = pos.y;
        MdMathPoint3Dto2D(&lbl_1_data_178[0x41], 2, &pos);
        sys->unk54[3] = (pos.x + lbl_1_data_178[8].x);
        sys->unk54[4] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[3], sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_B6D0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x3E], 2, &pos);
        sys->unk54[0] = (pos.x - lbl_1_data_178[8].x);
        sys->unk54[1] = pos.y;
        MdMathPoint3Dto2D(&lbl_1_data_178[0x41], 2, &pos);
        sys->unk54[3] = (pos.x + lbl_1_data_178[8].x);
        sys->unk54[4] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[3], 588.0f, sys->unk40[0]);
    p->y = sys->unk54[4];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_B86C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[(sys->unk20 * 3) + 0x3E], 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = (pos.x - lbl_1_data_178[8].x);
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        } else if (sys->unk20 == 1) {
            sys->unk84 = (pos.x + lbl_1_data_178[8].x);
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    } else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        } else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}



int fn_1_BC80(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x4E], 2, &pos);
        sys->unk54[0] = pos.x;
        sys->unk54[1] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0] - lbl_1_data_178[9].x, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[0] + lbl_1_data_178[9].x, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_BDF4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x4E], 2, &pos);
        sys->unk54[0] = pos.x;
        sys->unk54[1] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0] - lbl_1_data_178[9].x, -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[0] + lbl_1_data_178[9].x, 588.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_BF68(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x4E], 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = (pos.x - lbl_1_data_178[9].x);
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        } else if (sys->unk20 == 1) {
            sys->unk84 = (pos.x + lbl_1_data_178[9].x);
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    } else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        } else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}



int fn_1_C36C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x51], 2, &pos);
        sys->unk54[0] = pos.x;
        sys->unk54[1] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0] - lbl_1_data_178[0xA].x, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[0] + lbl_1_data_178[0xA].x, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_C4E0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x51], 2, &pos);
        sys->unk54[0] = pos.x;
        sys->unk54[1] = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0] - lbl_1_data_178[0xA].x, -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[0] + lbl_1_data_178[0xA].x, 588.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}



int fn_1_C654(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathPoint3Dto2D(&lbl_1_data_178[0x51], 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = pos.x - lbl_1_data_178[10].x;
            if (sys->unk24 != 1 || sys->unk280 != 0) {
                HuSprAttrReset(sprite->grpId[1], 4, 4);
            }
        }
        else if (sys->unk20 == 1) {
            sys->unk84 = pos.x + lbl_1_data_178[10].x;
            if (sys->unk24 != 1 || sys->unk280 != 8) {
                HuSprAttrReset(sprite->grpId[1], 5, 4);
            }
        }
        sys->unk88 = pos.y;
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    } else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        } else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}



int fn_1_CAA0(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos[4];
    int i;

    if (sys->unk14 == 0) {
        if (sys->unk23E == 0) {
            for (i = 0; i < 4; i++) {
                MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos[i]);
            }
            sys->unk54[0] = pos[0].x - lbl_1_data_178[11].x;
            sys->unk54[1] = pos[0].y;
            sys->unk54[3] = pos[3].x + lbl_1_data_178[11].x;
            sys->unk54[4] = pos[3].y;
            sys->unk6C = pos[sys->unk287].x;
            sys->unk70 = pos[sys->unk287].y - lbl_1_data_178[11].y;
            sys->unk78 = pos[sys->unk287].x;
            sys->unk7C = lbl_1_data_178[11].z + pos[sys->unk287].y;
        }
        else if (sys->unk23E == 1) {
            for (i = 0; i < 2; i++) {
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][0]] + 16, 2, &pos[i * 2]);
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][1]] + 16, 2, &pos[i * 2 + 1]);
            }
            sys->unk54[0] = pos[0].x - lbl_1_data_178[11].x;
            sys->unk54[1] = pos[0].y;
            sys->unk54[3] = pos[3].x + lbl_1_data_178[11].x;
            sys->unk54[4] = pos[3].y;
            sys->unk6C = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            sys->unk70 = (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2 - lbl_1_data_178[11].y;
            sys->unk78 = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            sys->unk7C = lbl_1_data_178[11].z + (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2;
        }
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk54[1], sys->unk54[1], sys->unk40[0]);
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[3], sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk54[4], sys->unk54[4], sys->unk40[0]);
    p = MdSpritePosGet(1, 2);
    MdMathLerp(&p->x, sys->unk6C, sys->unk6C, sys->unk40[0]);
    MdMathLerp(&p->y, -60.0f, sys->unk70, sys->unk40[0]);
    p = MdSpritePosGet(1, 3);
    MdMathLerp(&p->x, sys->unk6C, sys->unk78, sys->unk40[0]);
    MdMathLerp(&p->y, 540.0f, sys->unk7C, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_CF8C(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos[4];
    int i;

    if (sys->unk14 == 0) {
        if (sys->unk23E == 0) {
            for (i = 0; i < 4; i++) {
                MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos[i]);
            }
            sys->unk54[0] = pos[0].x - lbl_1_data_178[11].x;
            sys->unk54[1] = pos[0].y;
            sys->unk54[3] = pos[3].x + lbl_1_data_178[11].x;
            sys->unk54[4] = pos[3].y;
            sys->unk6C = pos[sys->unk287].x;
            sys->unk70 = pos[sys->unk287].y - lbl_1_data_178[11].y;
            sys->unk78 = pos[sys->unk287].x;
            sys->unk7C = lbl_1_data_178[11].z + pos[sys->unk287].y;
        }
        else if (sys->unk23E == 1) {
            for (i = 0; i < 2; i++) {
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][0]] + 16, 2, &pos[i * 2]);
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][1]] + 16, 2, &pos[i * 2 + 1]);
            }
            sys->unk54[0] = pos[0].x - lbl_1_data_178[11].x;
            sys->unk54[1] = pos[0].y;
            sys->unk54[3] = pos[3].x + lbl_1_data_178[11].x;
            sys->unk54[4] = pos[3].y;
            sys->unk6C = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            sys->unk70 = (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2 - lbl_1_data_178[11].y;
            sys->unk78 = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            sys->unk7C = lbl_1_data_178[11].z + (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2;
        }
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk54[1], sys->unk54[1], sys->unk40[0]);
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[3], 588.0f, sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk54[4], sys->unk54[4], sys->unk40[0]);
    p = MdSpritePosGet(1, 2);
    MdMathLerp(&p->x, sys->unk6C, sys->unk6C, sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk70, -60.0f, sys->unk40[0]);
    p = MdSpritePosGet(1, 3);
    MdMathLerp(&p->x, sys->unk78, sys->unk6C, sys->unk40[0]);
    MdMathLerp(&p->y, sys->unk7C, 540.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_DF0C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk25B[sys->unk25E]] + 16, 2, &pos);
        sys->unk54[0] = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
        sys->unk54[1] = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        sys->unk54[2] = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sc = MdSpriteScaleGet(1, 0);
        sc->x = sc->y = lbl_1_data_178[12].x;
        sc = MdSpriteScaleGet(1, 1);
        sc->x = sc->y = lbl_1_data_178[12].x;
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[2], sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_E130(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk25B[sys->unk25E]] + 16, 2, &pos);
        sys->unk54[0] = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
        sys->unk54[1] = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        sys->unk54[2] = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[2], 588.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        sc = MdSpriteScaleGet(1, 0);
        sc->x = sc->y = 1.0f;
        sc = MdSpriteScaleGet(1, 1);
        sc->x = sc->y = 1.0f;
        return 1;
    }
    return 0;
}

int fn_1_E7C0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk26E[sys->unk25E]] + 16, 2, &pos);
        sys->unk54[0] = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
        sys->unk54[1] = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        sys->unk54[2] = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sc = MdSpriteScaleGet(1, 0);
        sc->x = sc->y = lbl_1_data_178[12].x;
        sc = MdSpriteScaleGet(1, 1);
        sc->x = sc->y = lbl_1_data_178[12].x;
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, -12.0f, sys->unk54[0], sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, 588.0f, sys->unk54[2], sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_E9E4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk14 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk26E[sys->unk25E]] + 16, 2, &pos);
        sys->unk54[0] = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
        sys->unk54[1] = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        sys->unk54[2] = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    p = MdSpritePosGet(1, 0);
    MdMathLerp(&p->x, sys->unk54[0], -12.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    p = MdSpritePosGet(1, 1);
    MdMathLerp(&p->x, sys->unk54[2], 588.0f, sys->unk40[0]);
    p->y = sys->unk54[1];
    if (sys->unk2C[0] >= 1.0f) {
        sc = MdSpriteScaleGet(1, 0);
        sc->x = sc->y = 1.0f;
        sc = MdSpriteScaleGet(1, 1);
        sc->x = sc->y = 1.0f;
        return 1;
    }
    return 0;
}

int fn_1_E354(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk25B[sys->unk25E]] + 16, 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        }
        else if (sys->unk20 == 1) {
            sys->unk84 = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    }
    else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        }
        else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}

int fn_1_EC08(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;

    if (sys->unk18 == 0) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk26E[sys->unk25E]] + 16, 2, &pos);
        if (sys->unk20 == 0) {
            sys->unk84 = lbl_1_data_178[7].x + (pos.x + lbl_1_data_178[13].x);
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        }
        else if (sys->unk20 == 1) {
            sys->unk84 = lbl_1_data_178[7].z + (pos.x + lbl_1_data_178[13].x);
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        sys->unk88 = lbl_1_data_178[7].y + (pos.y + lbl_1_data_178[13].y);
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    }
    else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        MdMathLerp(&sc->y, lbl_1_data_178[12].x, lbl_1_data_178[12].y, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        }
        else {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        return 1;
    }
    return 0;
}

int fn_1_D478(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos[4];
    int i;

    if (sys->unk18 == 0) {
        if (sys->unk23E == 0) {
            for (i = 0; i < 4; i++) {
                MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos[i]);
            }
            if (sys->unk20 == 0) {
                sys->unk84 = pos[0].x - lbl_1_data_178[11].x;
                sys->unk88 = pos[0].y;
            }
            else if (sys->unk20 == 1) {
                sys->unk84 = pos[3].x + lbl_1_data_178[11].x;
                sys->unk88 = pos[3].y;
            }
            else if (sys->unk20 == 2) {
                sys->unk84 = pos[sys->unk287].x;
                sys->unk88 = pos[sys->unk287].y - lbl_1_data_178[11].y;
            }
            else if (sys->unk20 == 3) {
                sys->unk84 = pos[sys->unk287].x;
                sys->unk88 = lbl_1_data_178[11].z + pos[sys->unk287].y;
            }
        }
        else if (sys->unk23E == 1) {
            for (i = 0; i < 2; i++) {
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][0]] + 16, 2, &pos[i * 2]);
                MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][1]] + 16, 2, &pos[i * 2 + 1]);
            }
            if (sys->unk20 == 0) {
                sys->unk84 = pos[0].x - lbl_1_data_178[11].x;
                sys->unk88 = pos[0].y;
            }
            else if (sys->unk20 == 1) {
                sys->unk84 = pos[3].x + lbl_1_data_178[11].x;
                sys->unk88 = pos[3].y;
            }
            else if (sys->unk20 == 2) {
                sys->unk84 = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
                sys->unk88 = (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2 - lbl_1_data_178[11].y;
            }
            else if (sys->unk20 == 3) {
                sys->unk84 = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
                sys->unk88 = lbl_1_data_178[11].z + (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2;
            }
        }
        if (sys->unk20 == 0) {
            HuSprAttrReset(sprite->grpId[1], 4, 4);
        }
        else if (sys->unk20 == 1) {
            HuSprAttrReset(sprite->grpId[1], 5, 4);
        }
        else if (sys->unk20 == 2) {
            HuSprAttrReset(sprite->grpId[1], 6, 4);
        }
        else if (sys->unk20 == 3) {
            HuSprAttrReset(sprite->grpId[1], 7, 4);
        }
        HuSprGrpPosSet(sprite->grpId[1], 0.0f, 0.0f);
        sys->unk18 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(3, &sys->unk2C[3], &sys->unk40[3], sys->unk28);
    if (sys->unk20 == 0) {
        p = MdSpritePosGet(1, 0);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 4);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 - lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 0);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 4);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 4, sys->unk40[3]);
    }
    else if (sys->unk20 == 1) {
        p = MdSpritePosGet(1, 1);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        p = MdSpritePosGet(1, 5);
        MdMathLerp(&p->x, sys->unk84, sys->unk84 + lbl_1_data_178[6].y, sys->unk40[3]);
        p->y = sys->unk88;
        sc = MdSpriteScaleGet(1, 1);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 5);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 5, sys->unk40[3]);
    }
    else if (sys->unk20 == 2) {
        p = MdSpritePosGet(1, 2);
        p->x = sys->unk84;
        MdMathLerp(&p->y, sys->unk88, sys->unk88 - lbl_1_data_178[6].y, sys->unk40[3]);
        p = MdSpritePosGet(1, 6);
        p->x = sys->unk84;
        MdMathLerp(&p->y, sys->unk88, sys->unk88 - lbl_1_data_178[6].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 2);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 6);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 6, sys->unk40[3]);
    }
    else if (sys->unk20 == 3) {
        p = MdSpritePosGet(1, 3);
        p->x = sys->unk84;
        MdMathLerp(&p->y, sys->unk88, sys->unk88 + lbl_1_data_178[6].y, sys->unk40[3]);
        p = MdSpritePosGet(1, 7);
        p->x = sys->unk84;
        MdMathLerp(&p->y, sys->unk88, sys->unk88 + lbl_1_data_178[6].y, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 3);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        sc = MdSpriteScaleGet(1, 7);
        MdMathLerp(&sc->x, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        MdMathLerp(&sc->y, 1.0f, lbl_1_data_178[6].z, sys->unk40[3]);
        HuSprTPLvlSet(1, 7, sys->unk40[3]);
    }
    if (sys->unk2C[3] >= 1.0f) {
        if (sys->unk20 == 0) {
            HuSprAttrSet(sprite->grpId[1], 4, 4);
        }
        else if (sys->unk20 == 1) {
            HuSprAttrSet(sprite->grpId[1], 5, 4);
        }
        else if (sys->unk20 == 2) {
            HuSprAttrSet(sprite->grpId[1], 6, 4);
        }
        else if (sys->unk20 == 3) {
            HuSprAttrSet(sprite->grpId[1], 7, 4);
        }
        return 1;
    }
    return 0;
}

int fn_1_F074(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    int i;

    MdSpriteDispSet(3, 0);
    fn_1_17BD8(sys);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 66], 1);
        if (sys->unk24F[i] != 1) {
            Hu3DModelAttrReset(model->mdlId[i + 66], 1);
        }
    }
    return 1;
}

int fn_1_F120(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    int i;

    MdSpriteDispSet(3, 0);
    for (i = 0; i < 4; i++) {
        Hu3DModelAttrSet(model->mdlId[i + 66], 1);
    }
    return 1;
}

int fn_1_F19C(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    s16 grp = sprite->grpId[3];
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            MdMathModel3Dto2D(i + 16, 2, &pos);
            HuSprAttrReset(grp, i, 4);
            p = MdSpritePosGet(3, i);
            p->x = pos.x + lbl_1_data_178[13].x;
            p->y = pos.y + lbl_1_data_178[13].y;
        }
        HuSprGrpPosSet(grp, 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        sc = MdSpriteScaleGet(3, i);
        MdMathLerpOfs(&sc->x, 0.0f, 1.0f, sys->unk40[0], 0.5f * sys->unk40[1]);
        MdMathLerpOfs(&sc->y, 0.0f, 1.0f, sys->unk40[0], 0.5f * sys->unk40[1]);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_F378(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    s16 grp = sprite->grpId[3];
    HuVec2f *p;
    HuVec2f *sc;
    HuVecF pos;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            MdMathModel3Dto2D(i + 16, 2, &pos);
            HuSprAttrReset(grp, i, 4);
            p = MdSpritePosGet(3, i);
            p->x = pos.x + lbl_1_data_178[13].x;
            p->y = pos.y + lbl_1_data_178[13].y;
        }
        HuSprGrpPosSet(grp, 0.0f, 0.0f);
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        sc = MdSpriteScaleGet(3, i);
        MdMathLerp(&sc->x, 1.0f, 0.0f, sys->unk40[0]);
        MdMathLerp(&sc->y, 1.0f, 0.0f, sys->unk40[0]);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_F518(SYS *sys)
{
    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&MdSpritePosGet(5, 0)->x, -450.0f, -lbl_1_data_178[14].x, sys->unk40[0]);
    MdMathLerp(&MdSpritePosGet(5, 1)->x, 450.0f, lbl_1_data_178[14].x, sys->unk40[0]);
    fn_1_1923C(sys);
    if (sys->unk20 != 1) {
        MdProcTbl[0x51](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_F614(SYS *sys)
{
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&MdSpritePosGet(5, 0)->x, -lbl_1_data_178[14].x, -450.0f, sys->unk40[0]);
    MdMathLerp(&MdSpritePosGet(5, 1)->x, lbl_1_data_178[14].x, 450.0f, sys->unk40[0]);
    fn_1_1923C(sys);
    if (sys->unk20 != 1) {
        MdProcTbl[0x52](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_F710(SYS *sys)
{

    if (sys->unk14 == 0) {
        sys->unk54[0] = sys->unkC;
        sys->unk54[1] = 60.0f;
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&sys->unkC, sys->unk54[0], sys->unk54[0] + sys->unk54[1], sys->unk40[0]);
    {
        float angle = sys->unkC;
        float radius = 200.0f;
        float y = -200.0f;
        float a = 0.0f;
        MDMODEL_WORK *model = sys->model;
        int i;
        for (i = 0; i < 6; i++) {
            a = angle + 60.0f * i;
            Hu3DModelPosSet(model->mdlId[i + 26], radius * cos(M_PI * a / 180.0), y, 400.0 + radius * sin(M_PI * a / 180.0));
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_F924(SYS *sys)
{

    if (sys->unk14 == 0) {
        sys->unk54[0] = sys->unkC;
        sys->unk54[1] = 60.0f;
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&sys->unkC, sys->unk54[0], sys->unk54[0] - sys->unk54[1], sys->unk40[0]);
    {
        float angle = sys->unkC;
        float radius = 200.0f;
        float y = -200.0f;
        float a = 0.0f;
        MDMODEL_WORK *model = sys->model;
        int i;
        for (i = 0; i < 6; i++) {
            a = angle + 60.0f * i;
            Hu3DModelPosSet(model->mdlId[i + 26], radius * cos(M_PI * a / 180.0), y, 400.0 + radius * sin(M_PI * a / 180.0));
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_FB38(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *rot;

    sys->unk28 = 60.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[26];
    rot = model->rotP[26];
    MdMathLerp(&pos->x, lbl_1_data_178[0].x, 30.0f, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[0].z, lbl_1_data_178[1].z, sys->unk40[0]);
    MdMathLerp(&rot->y, 0.0f, 360.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

static f32 lbl_1_data_C24[5] = { 0.0f, 16.0f, 64.0f, 32.0f, -65.0f };

int fn_1_FC50(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *rot;

    if (sys->unk14 == 0) {
        lbl_1_data_C24[4] = lbl_1_data_178[1].y;
        MdMathCurveInit(5, sys->unkB4, lbl_1_data_C24, sys->unkD4);
        sys->unk14 = 1;
    }
    sys->unk28 = 60.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathOscillate(0, &sys->unk2C[2], &sys->unk40[2], sys->unk28);
    pos = model->posP[26];
    rot = model->rotP[26];
    MdMathLerp(&pos->x, lbl_1_data_178[0].x, 30.0f, sys->unk40[1]);
    MdMathCurveGet(&pos->y, 5, sys->unkB4, lbl_1_data_C24, sys->unkD4, sys->unk40[2]);
    MdMathLerp(&pos->z, lbl_1_data_178[0].z, lbl_1_data_178[1].z, sys->unk40[0]);
    MdMathLerp(&rot->y, 0.0f, 360.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_FDE0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 2; i++) {
        scale = model->scaleP[i + 50];
        if (i == sys->unk23E) {
            MdMathLerpScaleOfs(scale, 0.0f, lbl_1_data_178[19].z, sys->unk40[0], sys->unk40[1]);
        }
        else {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[19].y, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_FF08(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 2; i++) {
        pos = model->posP[i + 50];
        scale = model->scaleP[i + 50];
        MdMathLerp(&pos->x, lbl_1_data_178[18].x, lbl_1_data_178[i + 15].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[18].y, lbl_1_data_178[i + 15].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[18].z, lbl_1_data_178[i + 15].z, sys->unk40[0]);
        if (i == sys->unk23E) {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[19].z, sys->unk40[0]);
        }
        else {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[19].y, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_100A8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *rot;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathOscillate(6, &sys->unk2C[2], &sys->unk40[2], sys->unk28);
    for (i = 0; i < 2; i++) {
        rot = model->rotP[i + 50];
        scale = model->scaleP[i + 50];
        if (i != sys->unk23E) {
            MdMathLerpScale(scale, lbl_1_data_178[19].z, lbl_1_data_178[19].y, sys->unk40[0]);
        }
        else {
            MdMathLerpScaleOfs(scale, lbl_1_data_178[19].y, lbl_1_data_178[19].z, sys->unk40[0], 1.5f * sys->unk40[1]);
        }
    }
    MdProcTbl[5](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_10220(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 2; i++) {
        pos = model->posP[i + 50];
        scale = model->scaleP[i + 50];
        if (i == sys->unk23E) {
            MdMathLerpScale(scale, lbl_1_data_178[19].z, lbl_1_data_178[19].x, sys->unk40[0]);
            if (i == 0) {
                MdMathLerp(&pos->x, lbl_1_data_178[15].x, lbl_1_data_178[17].x, sys->unk40[0]);
                MdMathLerp(&pos->y, lbl_1_data_178[15].y, lbl_1_data_178[17].y, sys->unk40[0]);
                MdMathLerpOfs(&pos->z, lbl_1_data_178[15].z, lbl_1_data_178[17].z, sys->unk40[0], -8.0f * sys->unk40[1]);
            }
            else if (i == 1) {
                MdMathLerp(&pos->x, lbl_1_data_178[16].x, lbl_1_data_178[17].x, sys->unk40[0]);
                MdMathLerp(&pos->y, lbl_1_data_178[16].y, lbl_1_data_178[17].y, sys->unk40[0]);
                MdMathLerpOfs(&pos->z, lbl_1_data_178[16].z, lbl_1_data_178[17].z, sys->unk40[0], -8.0f * sys->unk40[1]);
            }
        }
        else {
            MdMathLerpScale(scale, lbl_1_data_178[19].y, 0.0f, sys->unk40[0]);
        }
    }
    NelGuideBillboardUpdate(sys, sys->unk23E + 50);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk23E + 50], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_104C0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 2; i++) {
        pos = model->posP[i + 50];
        scale = model->scaleP[i + 50];
        if (i == sys->unk23E) {
            MdMathLerpScale(scale, lbl_1_data_178[19].x, lbl_1_data_178[19].z, sys->unk40[0]);
            if (i == 0) {
                MdMathLerp(&pos->x, lbl_1_data_178[17].x, lbl_1_data_178[15].x, sys->unk40[0]);
                MdMathLerp(&pos->y, lbl_1_data_178[17].y, lbl_1_data_178[15].y, sys->unk40[0]);
                MdMathLerpOfs(&pos->z, lbl_1_data_178[17].z, lbl_1_data_178[15].z, sys->unk40[0], 8.0f * sys->unk40[1]);
            }
            else if (i == 1) {
                MdMathLerp(&pos->x, lbl_1_data_178[17].x, lbl_1_data_178[16].x, sys->unk40[0]);
                MdMathLerp(&pos->y, lbl_1_data_178[17].y, lbl_1_data_178[16].y, sys->unk40[0]);
                MdMathLerpOfs(&pos->z, lbl_1_data_178[17].z, lbl_1_data_178[16].z, sys->unk40[0], 8.0f * sys->unk40[1]);
            }
        }
        else {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[19].y, sys->unk40[0]);
        }
    }
    NelGuideBillboardUpdate(sys, sys->unk23E + 50);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk23E + 50], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_10760(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        scale = model->scaleP[i + 52];
        if (i <= sys->unk241) {
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
        }
    }
    for (i = 0; i < 3; i++) {
        scale = model->scaleP[i + 56];
        if (i >= sys->unk241) {
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_108A0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[i + 52];
        scale = model->scaleP[i + 52];
        if (i <= sys->unk241) {
            MdMathLerp(&pos->x, lbl_1_data_178[26].x, lbl_1_data_178[i + 21].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[26].y, lbl_1_data_178[i + 21].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[26].z, lbl_1_data_178[i + 21].z, sys->unk40[0]);
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
        }
    }
    for (i = 0; i < 3; i++) {
        pos = model->posP[i + 56];
        scale = model->scaleP[i + 56];
        if (i >= sys->unk241) {
            MdMathLerp(&pos->x, lbl_1_data_178[26].x, lbl_1_data_178[i + 22].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[26].y, lbl_1_data_178[i + 22].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[26].z, lbl_1_data_178[i + 22].z, sys->unk40[0]);
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
        }
    }
    for (i = 0; i < 7; i++) {
        NelGuideBillboardUpdate(sys, i + 52);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_10B30(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        scale = model->scaleP[i + 52];
        if (i <= sys->unk241) {
            MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
        }
    }
    for (i = 0; i < 3; i++) {
        scale = model->scaleP[i + 56];
        if (i >= sys->unk241) {
            MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_10C70(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            if (i >= sys->unk242) {
                lbl_1_bss_C4[i].unk0 = 1;
                lbl_1_bss_C4[i].unk1 = 1;
            }
            else {
                if (i <= sys->unk24) {
                    lbl_1_bss_C4[i].unk0 = 0;
                }
                else {
                    lbl_1_bss_C4[i].unk0 = 1;
                }
                if (i <= sys->unk241) {
                    lbl_1_bss_C4[i].unk1 = 0;
                }
                else {
                    lbl_1_bss_C4[i].unk1 = 1;
                }
            }
        }
        for (i = 1; i < sys->unk242; i++) {
            if (lbl_1_bss_C4[i].unk0 != lbl_1_bss_C4[i].unk1) {
                Hu3DModelAttrReset(model->mdlId[i + 52], 1);
                Hu3DModelAttrReset(model->mdlId[i + 55], 1);
                sys->ring->scale = 0.5f;
                MdRingModeSet(sys, i + 7, 6);
                MdRingOfsSet(sys, i + 7, 0.0f, 0.0f, -100.0f);
                if (lbl_1_bss_C4[i].unk1 == 0) {
                    MdRingMdlSet(sys, i + 7, i + 52);
                }
                else if (lbl_1_bss_C4[i].unk1 == 1) {
                    MdRingMdlSet(sys, i + 7, i + 55);
                }
            }
        }
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 1; i < sys->unk242; i++) {
        if (lbl_1_bss_C4[i].unk0 != lbl_1_bss_C4[i].unk1) {
            if (lbl_1_bss_C4[i].unk0 == 0) {
                pos = model->posP[i + 52];
                scale = model->scaleP[i + 52];
            }
            else {
                pos = model->posP[i + 55];
                scale = model->scaleP[i + 55];
            }
            MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[21].z, lbl_1_data_178[25].z, sys->unk40[0]);
            if (lbl_1_bss_C4[i].unk1 == 0) {
                pos = model->posP[i + 52];
                scale = model->scaleP[i + 52];
            }
            else {
                pos = model->posP[i + 55];
                scale = model->scaleP[i + 55];
            }
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[25].y, lbl_1_data_178[21].y, sys->unk40[0]);
            pos->z = lbl_1_data_178[21].z;
        }
    }
    MdProcTbl[8](sys);
    if (sys->unk2C[0] >= 1.0f) {
        for (i = 1; i < sys->unk242; i++) {
            if (lbl_1_bss_C4[i].unk0 != lbl_1_bss_C4[i].unk1) {
                if (lbl_1_bss_C4[i].unk0 == 0) {
                    Hu3DModelAttrSet(model->mdlId[i + 52], 1);
                }
                else {
                    Hu3DModelAttrSet(model->mdlId[i + 55], 1);
                }
            }
        }
        return 1;
    }
    return 0;
}

int fn_1_11188(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            if (i >= sys->unk242) {
                lbl_1_bss_BC[i].unk0 = 1;
                lbl_1_bss_BC[i].unk1 = 1;
            }
            else {
                if (i <= sys->unk24) {
                    lbl_1_bss_BC[i].unk0 = 0;
                }
                else {
                    lbl_1_bss_BC[i].unk0 = 1;
                }
                if (i <= sys->unk241) {
                    lbl_1_bss_BC[i].unk1 = 0;
                }
                else {
                    lbl_1_bss_BC[i].unk1 = 1;
                }
            }
        }
        for (i = 1; i < sys->unk242; i++) {
            if (lbl_1_bss_BC[i].unk0 != lbl_1_bss_BC[i].unk1) {
                Hu3DModelAttrReset(model->mdlId[i + 52], 1);
                Hu3DModelAttrReset(model->mdlId[i + 55], 1);
            }
        }
        lbl_1_bss_B8 = 200.0f;
        lbl_1_bss_B4 = 90.0f;
        for (i = 0; i < 4; i++) {
            lbl_1_bss_84[i] = lbl_1_data_178[i + 21];
            lbl_1_bss_84[i].z -= lbl_1_bss_B8;
        }
        sys->unk14 = 1;
    }
    sys->unk28 = 20.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    if (sys->unk20 == 0) {
        MdMathLerp(&lbl_1_bss_B4, 90.0f, 270.0f, sys->unk40[0]);
    }
    else if (sys->unk20 == 1) {
        MdMathLerp(&lbl_1_bss_B4, 90.0f, -90.0f, sys->unk40[0]);
    }
    for (i = 1; i < sys->unk242; i++) {
        if (lbl_1_bss_BC[i].unk0 != lbl_1_bss_BC[i].unk1) {
            if (lbl_1_bss_BC[i].unk0 == 0) {
                pos = model->posP[i + 52];
                scale = model->scaleP[i + 52];
            }
            else {
                pos = model->posP[i + 55];
                scale = model->scaleP[i + 55];
            }
            MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
            pos->x = lbl_1_bss_84[i].x + lbl_1_bss_B8 * cos(M_PI * lbl_1_bss_B4 / 180.0);
            pos->y = lbl_1_bss_84[i].y;
            pos->z = lbl_1_bss_84[i].z + lbl_1_bss_B8 * sin(M_PI * lbl_1_bss_B4 / 180.0);
            if (lbl_1_bss_BC[i].unk1 == 0) {
                pos = model->posP[i + 52];
                scale = model->scaleP[i + 52];
            }
            else {
                pos = model->posP[i + 55];
                scale = model->scaleP[i + 55];
            }
            MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
            pos->x = lbl_1_bss_84[i].x + lbl_1_bss_B8 * cos(M_PI * (180.0f + lbl_1_bss_B4) / 180.0);
            pos->y = lbl_1_bss_84[i].y;
            pos->z = lbl_1_bss_84[i].z + lbl_1_bss_B8 * sin(M_PI * (180.0f + lbl_1_bss_B4) / 180.0);
        }
    }
    MdProcTbl[8](sys);
    if (sys->unk2C[0] >= 1.0f) {
        for (i = 1; i < sys->unk242; i++) {
            if (lbl_1_bss_BC[i].unk0 != lbl_1_bss_BC[i].unk1) {
                if (lbl_1_bss_BC[i].unk0 == 0) {
                    Hu3DModelAttrSet(model->mdlId[i + 52], 1);
                }
                else {
                    Hu3DModelAttrSet(model->mdlId[i + 55], 1);
                }
            }
        }
        return 1;
    }
    return 0;
}

int fn_1_11874(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], 15.0f);
    for (i = 0; i < 10; i++) {
        scale = model->scaleP[i + 16];
        MdMathLerp(&scale->x, 0.0f, 1.0f, sys->unk40[0]);
        MdMathLerp(&scale->y, 0.0f, 1.0f, sys->unk40[0]);
        MdMathLerp(&scale->z, 0.0f, 0.1f, sys->unk40[0]);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1199C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 10; i++) {
        pos = model->posP[i + 16];
        scale = model->scaleP[i + 16];
        MdMathLerp(&pos->x, lbl_1_data_178[49].x, lbl_1_data_178[i + 39].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[49].y, lbl_1_data_178[i + 39].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[49].z, lbl_1_data_178[i + 39].z, sys->unk40[0]);
        MdMathLerp(&scale->x, 0.0f, 1.0f, sys->unk40[0]);
        MdMathLerp(&scale->y, 0.0f, 1.0f, sys->unk40[0]);
        MdMathLerp(&scale->z, 0.0f, 0.1f, sys->unk40[0]);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_11B4C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 10; i++) {
        scale = model->scaleP[i + 16];
        MdMathLerp(&scale->x, 1.0f, 0.0f, sys->unk40[0]);
        MdMathLerp(&scale->y, 1.0f, 0.0f, sys->unk40[0]);
        MdMathLerp(&scale->z, 0.1f, 0.0f, sys->unk40[0]);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_11C6C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        *(HuVecF *)&sys->unk84 = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, lbl_1_data_178[sys->unk24B[i] + 39].x, lbl_1_data_178[i + 50].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[sys->unk24B[i] + 39].y, lbl_1_data_178[i + 50].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[sys->unk24B[i] + 39].z, lbl_1_data_694[i], sys->unk40[1]);
    }
    for (i = 0; i < 10; i++) {
        if (i != sys->unk24B[0] && i != sys->unk24B[1] && i != sys->unk24B[2] && i != sys->unk24B[3]) {
            scale = model->scaleP[i + 16];
            MdMathLerp(&scale->x, 1.0f, 0.0f, sys->unk40[0]);
            MdMathLerp(&scale->y, 1.0f, 0.0f, sys->unk40[0]);
            MdMathLerp(&scale->z, 0.1f, 0.0f, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk84, lbl_1_data_178[2].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk88, lbl_1_data_178[2].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk8C, lbl_1_data_178[2].z, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 26);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_11F70(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        *(HuVecF *)&sys->unk84 = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, lbl_1_data_178[i + 50].x, lbl_1_data_178[sys->unk24B[i] + 39].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[i + 50].y, lbl_1_data_178[sys->unk24B[i] + 39].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[i + 50].z, lbl_1_data_694[i], sys->unk40[1]);
    }
    for (i = 0; i < 10; i++) {
        if (i != sys->unk24B[0] && i != sys->unk24B[1] && i != sys->unk24B[2] && i != sys->unk24B[3]) {
            scale = model->scaleP[i + 16];
            MdMathLerp(&scale->x, 0.0f, 1.0f, sys->unk40[0]);
            MdMathLerp(&scale->y, 0.0f, 1.0f, sys->unk40[0]);
            MdMathLerp(&scale->z, 0.0f, 0.1f, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk84, lbl_1_data_178[1].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk88, lbl_1_data_178[1].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk8C, lbl_1_data_178[1].z, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 26);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_12268(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            *(HuVecF *)((char *)sys + i * 12 + 0x54) = *model->posP[sys->unk24B[i] + 16];
        }
        *(HuVecF *)&sys->unk84 = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, *(float *)((char *)sys + i * 12 + 0x54), lbl_1_data_178[sys->unk264[i] + 66].x, sys->unk40[0]);
        MdMathLerp(&pos->y, *(float *)((char *)sys + i * 12 + 0x58), lbl_1_data_178[sys->unk264[i] + 66].y, sys->unk40[0]);
        MdMathLerp(&pos->z, *(float *)((char *)sys + i * 12 + 0x5c), lbl_1_data_178[sys->unk264[i] + 66].z, sys->unk40[0]);
    }
    fn_1_181A4(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk84, lbl_1_data_178[4].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk88, lbl_1_data_178[4].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk8C, lbl_1_data_178[4].z, sys->unk40[0]);
    MdProcTbl[0x53](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_124D8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVecF *pos;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            *(HuVecF *)((char *)sys + i * 12 + 0x54) = *model->posP[sys->unk24B[i] + 16];
        }
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, *(float *)((char *)sys + i * 12 + 0x54), lbl_1_data_178[sys->unk264[i] + 62].x, sys->unk40[0]);
        MdMathLerp(&pos->y, *(float *)((char *)sys + i * 12 + 0x58), lbl_1_data_178[sys->unk264[i] + 62].y, sys->unk40[0]);
        MdMathLerp(&pos->z, *(float *)((char *)sys + i * 12 + 0x5C), lbl_1_data_178[sys->unk264[i] + 62].z, sys->unk40[0]);
    }
    fn_1_181A4(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->y, lbl_1_data_178[4].y, lbl_1_data_178[3].y, sys->unk40[0]);
    MdProcTbl[0x54](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_12704(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], 30.0f);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        if (sys->unk23E == 0) {
            MdMathLerp(&pos->x, lbl_1_data_178[i + 50].x, lbl_1_data_178[i + 54].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[i + 50].y, lbl_1_data_178[i + 54].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[i + 50].z, lbl_1_data_178[i + 54].z, sys->unk40[0]);
        } else if (sys->unk23E == 1) {
            MdMathLerp(&pos->x, lbl_1_data_178[sys->unk264[i] + 66].x, lbl_1_data_178[sys->unk264[i] + 70].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[sys->unk264[i] + 66].y, lbl_1_data_178[sys->unk264[i] + 70].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[sys->unk264[i] + 66].z, lbl_1_data_178[sys->unk264[i] + 70].z, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    if (sys->unk23E == 1) {
        MdProcTbl[85](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_129D0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    sys->unk28 = 30.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        if (sys->unk23E == 0) {
            MdMathLerp(&pos->x, lbl_1_data_178[i + 54].x, lbl_1_data_178[i + 50].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[i + 54].y, lbl_1_data_178[i + 50].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[i + 54].z, lbl_1_data_178[i + 50].z, sys->unk40[0]);
        } else if (sys->unk23E == 1) {
            MdMathLerp(&pos->x, lbl_1_data_178[sys->unk264[i] + 70].x, lbl_1_data_178[sys->unk264[i] + 66].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[sys->unk264[i] + 70].y, lbl_1_data_178[sys->unk264[i] + 66].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[sys->unk264[i] + 70].z, lbl_1_data_178[sys->unk264[i] + 66].z, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    if (sys->unk23E == 1) {
        MdProcTbl[86](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_12C94(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], 30.0f);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        if (sys->unk23E == 0) {
            MdMathLerp(&pos->x, lbl_1_data_178[i + 54].x, lbl_1_data_178[i + 58].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[i + 54].y, lbl_1_data_178[i + 58].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[i + 54].z, lbl_1_data_178[i + 58].z, sys->unk40[0]);
        } else if (sys->unk23E == 1) {
            MdMathLerp(&pos->x, lbl_1_data_178[sys->unk264[i] + 70].x, lbl_1_data_178[sys->unk264[i] + 74].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[sys->unk264[i] + 70].y, lbl_1_data_178[sys->unk264[i] + 74].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[sys->unk264[i] + 70].z, lbl_1_data_178[sys->unk264[i] + 74].z, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    fn_1_18C68(sys, 1);
    MdProcTbl[79](sys);
    if (sys->unk23E == 1) {
        MdProcTbl[87](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_12F74(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], 30.0f);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        if (sys->unk23E == 0) {
            MdMathLerp(&pos->x, lbl_1_data_178[i + 58].x, lbl_1_data_178[i + 54].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[i + 58].y, lbl_1_data_178[i + 54].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[i + 58].z, lbl_1_data_178[i + 54].z, sys->unk40[0]);
        } else if (sys->unk23E == 1) {
            MdMathLerp(&pos->x, lbl_1_data_178[sys->unk264[i] + 74].x, lbl_1_data_178[sys->unk264[i] + 70].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[sys->unk264[i] + 74].y, lbl_1_data_178[sys->unk264[i] + 70].y, sys->unk40[0]);
            MdMathLerp(&pos->z, lbl_1_data_178[sys->unk264[i] + 74].z, lbl_1_data_178[sys->unk264[i] + 70].z, sys->unk40[0]);
        }
    }
    fn_1_17EBC(sys);
    fn_1_18C68(sys, 1);
    MdProcTbl[80](sys);
    if (sys->unk23E == 1) {
        MdProcTbl[88](sys);
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_13254(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        *(HuVecF *)&sys->unk54[0] = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, lbl_1_data_178[sys->unk24B[i] + 39].x, lbl_1_data_178[i + 62].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[sys->unk24B[i] + 39].y, lbl_1_data_178[i + 62].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[sys->unk24B[i] + 39].z, lbl_1_data_694[i], sys->unk40[1]);
    }
    for (i = 0; i < 10; i++) {
        if (i != sys->unk24B[0] && i != sys->unk24B[1] && i != sys->unk24B[2] && i != sys->unk24B[3]) {
            scale = model->scaleP[i + 16];
            MdMathLerp(&scale->x, 1.0f, 0.0f, sys->unk40[0]);
            MdMathLerp(&scale->y, 1.0f, 0.0f, sys->unk40[0]);
            MdMathLerp(&scale->z, 0.1f, 0.0f, sys->unk40[0]);
        }
    }
    fn_1_17DA4(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk54[0], lbl_1_data_178[3].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk54[1], lbl_1_data_178[3].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk54[2], lbl_1_data_178[3].z, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 26);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_13558(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            *(HuVecF *)((char *)sys + i * 12 + 0x54) = *model->posP[sys->unk24B[i] + 16];
        }
        *(HuVecF *)&sys->unk84 = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 30.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 16];
        MdMathLerp(&pos->x, *(float *)((char *)sys + i * 12 + 0x54), lbl_1_data_178[sys->unk24B[i] + 39].x, sys->unk40[0]);
        MdMathLerp(&pos->y, *(float *)((char *)sys + i * 12 + 0x58), lbl_1_data_178[sys->unk24B[i] + 39].y, sys->unk40[0]);
        MdMathLerp(&pos->z, *(float *)((char *)sys + i * 12 + 0x5C), lbl_1_data_694[i], sys->unk40[1]);
    }
    for (i = 0; i < 10; i++) {
        if (i != sys->unk24B[0] && i != sys->unk24B[1] && i != sys->unk24B[2] && i != sys->unk24B[3]) {
            scale = model->scaleP[i + 16];
            MdMathLerp(&scale->x, 0.0f, 1.0f, sys->unk40[0]);
            MdMathLerp(&scale->y, 0.0f, 1.0f, sys->unk40[0]);
            MdMathLerp(&scale->z, 0.0f, 0.1f, sys->unk40[0]);
        }
    }
    fn_1_17DA4(sys);
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk84, lbl_1_data_178[1].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk88, lbl_1_data_178[1].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk8C, lbl_1_data_178[1].z, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 26);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

static float lbl_1_data_C38[4][2] = { { -130.0f, -900.0f }, { 130.0f, -1100.0f }, { -30.0f, 900.0f }, { 80.0f, 1100.0f } };

int fn_1_13880(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 4; i++) {
        if (sys->unk264[i] != sys->unk268[i]) {
            pos = model->posP[sys->unk24B[i] + 16];
            scale = model->scaleP[sys->unk24B[i] + 16];
            MdMathLerp(&pos->x, lbl_1_data_178[sys->unk268[i] + 62].x, lbl_1_data_178[sys->unk264[i] + 62].x, sys->unk40[0]);
            MdMathLerp(&pos->y, lbl_1_data_178[sys->unk268[i] + 62].y, lbl_1_data_C38[sys->unk264[i]][0], sys->unk40[1]);
            MdMathLerp(&pos->z, lbl_1_data_178[sys->unk268[i] + 62].z, lbl_1_data_C38[sys->unk264[i]][1], sys->unk40[1]);
        }
    }
    fn_1_17DA4(sys);
    MdProcTbl[11](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_13AB0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    sys->unk28 = 60.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&sys->unk274, 450.0f + 51.42857f * sys->unk271, 90.0f + 51.42857f * sys->unk271, sys->unk40[0]);
    MdMathLerp(&sys->unk27C, lbl_1_data_178[80].x, lbl_1_data_178[80].y, sys->unk40[0]);
    for (i = 0; i < 7; i++) {
        pos = model->posP[i + 32];
        pos->x = lbl_1_data_178[78].x + sys->unk27C * cos(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
        pos->y = lbl_1_data_178[78].y;
        pos->z = lbl_1_data_178[78].z + sys->unk27C * sin(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
    }
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk271) {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[79].x, sys->unk40[0]);
        } else {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[79].y, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_13DAC(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk271) {
            MdMathLerpScale(scale, lbl_1_data_178[79].x, 0.0f, sys->unk40[0]);
        } else {
            MdMathLerpScale(scale, lbl_1_data_178[79].y, 0.0f, sys->unk40[0]);
        }
    }
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_13EBC(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        sys->unk54[0] = sys->unk274;
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&sys->unk274, sys->unk54[0], sys->unk54[0] + 51.42857f, sys->unk40[0]);
    for (i = 0; i < 7; i++) {
        pos = model->posP[i + 32];
        pos->x = lbl_1_data_178[78].x + sys->unk27C * cos(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
        pos->z = lbl_1_data_178[78].z + sys->unk27C * sin(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
    }
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk272) {
            MdMathLerpScale(scale, lbl_1_data_178[79].x, lbl_1_data_178[79].y, sys->unk40[0]);
        } else if (i == sys->unk271) {
            MdMathLerpScale(scale, lbl_1_data_178[79].y, lbl_1_data_178[79].x, sys->unk40[0]);
        } else {
            scale->x = lbl_1_data_178[79].y;
            scale->y = lbl_1_data_178[79].y;
            scale->z = lbl_1_data_178[79].y;
        }
    }
    MdProcTbl[14](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1417C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        sys->unk54[0] = sys->unk274;
        sys->unk14 = 1;
    }
    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathLerp(&sys->unk274, sys->unk54[0], sys->unk54[0] - 51.42857f, sys->unk40[0]);
    for (i = 0; i < 7; i++) {
        pos = model->posP[i + 32];
        pos->x = lbl_1_data_178[78].x + sys->unk27C * cos(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
        pos->z = lbl_1_data_178[78].z + sys->unk27C * sin(M_PI * (sys->unk274 - 51.42857f * i) / 180.0);
    }
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk272) {
            MdMathLerpScale(scale, lbl_1_data_178[79].x, lbl_1_data_178[79].y, sys->unk40[0]);
        } else if (i == sys->unk271) {
            MdMathLerpScale(scale, lbl_1_data_178[79].y, lbl_1_data_178[79].x, sys->unk40[0]);
        } else {
            scale->x = lbl_1_data_178[79].y;
            scale->y = lbl_1_data_178[79].y;
            scale->z = lbl_1_data_178[79].y;
        }
    }
    MdProcTbl[14](sys);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1443C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk271) {
            MdMathLerpScaleOfs(scale, lbl_1_data_178[79].x, lbl_1_data_178[79].z, sys->unk40[0], 4.0f * sys->unk40[1]);
        } else {
            MdMathLerpScale(scale, lbl_1_data_178[79].y, 0.0f, sys->unk40[0]);
        }
    }
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk271 + 32], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_145C8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    int i;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 7; i++) {
        scale = model->scaleP[i + 32];
        if (i == sys->unk271) {
            MdMathLerpScale(scale, lbl_1_data_178[79].z, lbl_1_data_178[79].x, sys->unk40[0]);
        } else {
            MdMathLerpScale(scale, 0.0f, lbl_1_data_178[79].y, sys->unk40[0]);
        }
    }
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk271 + 32], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1472C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[59];
    MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_147DC(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[59];
    MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1488C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *pos;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[59];
    MdMathLerp(&pos->x, lbl_1_data_178[81].x, lbl_1_data_178[82].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[81].y, lbl_1_data_178[82].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[81].z, lbl_1_data_178[82].z, sys->unk40[0], -1.0f * sys->unk40[1]);
    scale = model->scaleP[59];
    MdMathLerpScale(scale, 1.0f, lbl_1_data_178[90].x, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 59);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[59], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_14A2C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[59];
    MdMathLerp(&pos->x, lbl_1_data_178[82].x, lbl_1_data_178[81].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[82].y, lbl_1_data_178[81].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[82].z, lbl_1_data_178[81].z, sys->unk40[0], sys->unk40[1]);
    scale = model->scaleP[59];
    MdMathLerpScale(scale, lbl_1_data_178[90].x, 1.0f, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 59);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[59], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_14BBC(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[sys->unk281 + 60];
    MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_14C80(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[sys->unk281 + 60];
    MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_14D44(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[sys->unk281 + 60];
    MdMathLerp(&pos->x, lbl_1_data_178[84].x, lbl_1_data_178[85].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[84].y, lbl_1_data_178[85].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[84].z, lbl_1_data_178[85].z, sys->unk40[0], -1.0f * sys->unk40[1]);
    scale = model->scaleP[sys->unk281 + 60];
    MdMathLerpScale(scale, 1.0f, lbl_1_data_178[90].x, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, sys->unk281 + 60);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk281 + 60], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_14F24(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[sys->unk281 + 60];
    MdMathLerp(&pos->x, lbl_1_data_178[85].x, lbl_1_data_178[84].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[85].y, lbl_1_data_178[84].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[85].z, lbl_1_data_178[84].z, sys->unk40[0], sys->unk40[1]);
    scale = model->scaleP[sys->unk281 + 60];
    MdMathLerpScale(scale, lbl_1_data_178[90].x, 1.0f, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, sys->unk281 + 60);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk281 + 60], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_150F4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[65];
    MdMathLerpScale(scale, 0.0f, 1.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_151A4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    scale = model->scaleP[65];
    MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_15254(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[65];
    MdMathLerp(&pos->x, lbl_1_data_178[87].x, lbl_1_data_178[88].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[87].y, lbl_1_data_178[88].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[87].z, lbl_1_data_178[88].z, sys->unk40[0], -1.0f * sys->unk40[1]);
    scale = model->scaleP[65];
    MdMathLerpScale(scale, 1.0f, lbl_1_data_178[90].x, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 65);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[65], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_153F4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;

    sys->unk28 = 15.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    MdMathOscillate(3, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    pos = model->posP[65];
    MdMathLerp(&pos->x, lbl_1_data_178[88].x, lbl_1_data_178[87].x, sys->unk40[0]);
    MdMathLerp(&pos->y, lbl_1_data_178[88].y, lbl_1_data_178[87].y, sys->unk40[0]);
    MdMathLerpOfs(&pos->z, lbl_1_data_178[88].z, lbl_1_data_178[87].z, sys->unk40[0], sys->unk40[1]);
    scale = model->scaleP[65];
    MdMathLerpScale(scale, lbl_1_data_178[90].x, 1.0f, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 65);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[65], sys->unk13C);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_15584(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_74[i] = 0.0f;
            lbl_1_bss_64[i] = 0.0f;
            lbl_1_bss_58[i] = 0;
        }
        sys->unk1C = 0;
        sys->unk14 = 1;
    }
    sys->unk1C++;
    if (sys->unk1C >= 0) {
        lbl_1_bss_58[0] = 1;
    }
    if (sys->unk1C >= 2) {
        lbl_1_bss_58[1] = 1;
    }
    if (sys->unk1C >= 4) {
        lbl_1_bss_58[2] = 1;
    }
    if (sys->unk1C >= 6) {
        lbl_1_bss_58[3] = 1;
    }
    sys->unk28 = 20.0f;
    if (lbl_1_bss_58[0] != 0) {
        MdMathOscillate(1, &lbl_1_bss_74[0], &lbl_1_bss_5C[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_64[0], &lbl_1_bss_5C[1], sys->unk28);
        pos = model->posP[sys->unk23E + 50];
        scale = model->scaleP[sys->unk23E + 50];
        MdMathLerp(&pos->x, lbl_1_data_178[17].x, lbl_1_data_178[20].x, lbl_1_bss_5C[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[17].y, lbl_1_data_178[20].y, lbl_1_bss_5C[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[17].z, lbl_1_data_178[20].z, lbl_1_bss_5C[0], 2.0f * lbl_1_bss_5C[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].x, lbl_1_data_178[90].y, lbl_1_bss_5C[0]);
    }
    if (lbl_1_bss_58[1] != 0) {
        MdMathOscillate(1, &lbl_1_bss_74[1], &lbl_1_bss_5C[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_64[1], &lbl_1_bss_5C[1], sys->unk28);
        pos = model->posP[59];
        scale = model->scaleP[59];
        MdMathLerp(&pos->x, lbl_1_data_178[82].x, lbl_1_data_178[83].x, lbl_1_bss_5C[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[82].y, lbl_1_data_178[83].y, lbl_1_bss_5C[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[82].z, lbl_1_data_178[83].z, lbl_1_bss_5C[0], 2.0f * lbl_1_bss_5C[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].x, lbl_1_data_178[90].y, lbl_1_bss_5C[0]);
    }
    if (lbl_1_bss_58[2] != 0) {
        MdMathOscillate(1, &lbl_1_bss_74[2], &lbl_1_bss_5C[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_64[2], &lbl_1_bss_5C[1], sys->unk28);
        pos = model->posP[sys->unk281 + 60];
        scale = model->scaleP[sys->unk281 + 60];
        MdMathLerp(&pos->x, lbl_1_data_178[85].x, lbl_1_data_178[86].x, lbl_1_bss_5C[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[85].y, lbl_1_data_178[86].y, lbl_1_bss_5C[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[85].z, lbl_1_data_178[86].z, lbl_1_bss_5C[0], 2.0f * lbl_1_bss_5C[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].x, lbl_1_data_178[90].y, lbl_1_bss_5C[0]);
    }
    if (lbl_1_bss_58[3] != 0) {
        MdMathOscillate(1, &lbl_1_bss_74[3], &lbl_1_bss_5C[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_64[3], &lbl_1_bss_5C[1], sys->unk28);
        pos = model->posP[65];
        scale = model->scaleP[65];
        MdMathLerp(&pos->x, lbl_1_data_178[88].x, lbl_1_data_178[89].x, lbl_1_bss_5C[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[88].y, lbl_1_data_178[89].y, lbl_1_bss_5C[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[88].z, lbl_1_data_178[89].z, lbl_1_bss_5C[0], 2.0f * lbl_1_bss_5C[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].x, lbl_1_data_178[90].y, lbl_1_bss_5C[0]);
    }
    NelGuideBillboardUpdate(sys, sys->unk23E + 50);
    NelGuideBillboardUpdate(sys, 59);
    NelGuideBillboardUpdate(sys, sys->unk281 + 60);
    NelGuideBillboardUpdate(sys, 65);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 0.5f, 1.0f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk23E + 50], sys->unk13C);
    fn_1_198E0(model->mdlId[sys->unk271 + 32], sys->unk13C);
    fn_1_198E0(model->mdlId[59], sys->unk13C);
    fn_1_198E0(model->mdlId[sys->unk281 + 60], sys->unk13C);
    fn_1_198E0(model->mdlId[65], sys->unk13C);
    if (lbl_1_bss_74[3] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_15CE4(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            lbl_1_bss_48[i] = 0.0f;
            lbl_1_bss_38[i] = 0.0f;
            lbl_1_bss_2A[i] = 0;
        }
        sys->unk1C = 0;
        sys->unk14 = 1;
    }
    sys->unk1C++;
    if (sys->unk1C >= 6) {
        lbl_1_bss_2A[0] = 1;
    }
    if (sys->unk1C >= 4) {
        lbl_1_bss_2A[1] = 1;
    }
    if (sys->unk1C >= 2) {
        lbl_1_bss_2A[2] = 1;
    }
    if (sys->unk1C >= 0) {
        lbl_1_bss_2A[3] = 1;
    }
    sys->unk28 = 20.0f;
    if (lbl_1_bss_2A[0] != 0) {
        MdMathOscillate(1, &lbl_1_bss_48[0], &lbl_1_bss_30[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_38[0], &lbl_1_bss_30[1], sys->unk28);
        pos = model->posP[sys->unk23E + 50];
        scale = model->scaleP[sys->unk23E + 50];
        MdMathLerp(&pos->x, lbl_1_data_178[20].x, lbl_1_data_178[17].x, lbl_1_bss_30[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[20].y, lbl_1_data_178[17].y, lbl_1_bss_30[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[20].z, lbl_1_data_178[17].z, lbl_1_bss_30[0], -2.0f * lbl_1_bss_30[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].y, lbl_1_data_178[90].x, lbl_1_bss_30[0]);
    }
    if (lbl_1_bss_2A[1] != 0) {
        MdMathOscillate(1, &lbl_1_bss_48[1], &lbl_1_bss_30[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_38[1], &lbl_1_bss_30[1], sys->unk28);
        pos = model->posP[59];
        scale = model->scaleP[59];
        MdMathLerp(&pos->x, lbl_1_data_178[83].x, lbl_1_data_178[82].x, lbl_1_bss_30[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[83].y, lbl_1_data_178[82].y, lbl_1_bss_30[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[83].z, lbl_1_data_178[82].z, lbl_1_bss_30[0], -2.0f * lbl_1_bss_30[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].y, lbl_1_data_178[90].x, lbl_1_bss_30[0]);
    }
    if (lbl_1_bss_2A[2] != 0) {
        MdMathOscillate(1, &lbl_1_bss_48[2], &lbl_1_bss_30[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_38[2], &lbl_1_bss_30[1], sys->unk28);
        pos = model->posP[sys->unk281 + 60];
        scale = model->scaleP[sys->unk281 + 60];
        MdMathLerp(&pos->x, lbl_1_data_178[86].x, lbl_1_data_178[85].x, lbl_1_bss_30[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[86].y, lbl_1_data_178[85].y, lbl_1_bss_30[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[86].z, lbl_1_data_178[85].z, lbl_1_bss_30[0], -2.0f * lbl_1_bss_30[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].y, lbl_1_data_178[90].x, lbl_1_bss_30[0]);
    }
    if (lbl_1_bss_2A[3] != 0) {
        MdMathOscillate(1, &lbl_1_bss_48[3], &lbl_1_bss_30[0], sys->unk28);
        MdMathOscillate(3, &lbl_1_bss_38[3], &lbl_1_bss_30[1], sys->unk28);
        pos = model->posP[65];
        scale = model->scaleP[65];
        MdMathLerp(&pos->x, lbl_1_data_178[89].x, lbl_1_data_178[88].x, lbl_1_bss_30[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[89].y, lbl_1_data_178[88].y, lbl_1_bss_30[0]);
        MdMathLerpOfs(&pos->z, lbl_1_data_178[89].z, lbl_1_data_178[88].z, lbl_1_bss_30[0], -2.0f * lbl_1_bss_30[1]);
        MdMathLerpScale(scale, lbl_1_data_178[90].y, lbl_1_data_178[90].x, lbl_1_bss_30[0]);
    }
    NelGuideBillboardUpdate(sys, sys->unk23E + 50);
    NelGuideBillboardUpdate(sys, 59);
    NelGuideBillboardUpdate(sys, sys->unk281 + 60);
    NelGuideBillboardUpdate(sys, 65);
    MdMathOscillate(0, &sys->unk134, &sys->unk138, sys->unk28);
    MdMathLerp(&sys->unk13C, 1.0f, 0.5f, sys->unk138);
    fn_1_198E0(model->mdlId[sys->unk23E + 50], sys->unk13C);
    fn_1_198E0(model->mdlId[sys->unk271 + 32], sys->unk13C);
    fn_1_198E0(model->mdlId[59], sys->unk13C);
    fn_1_198E0(model->mdlId[sys->unk281 + 60], sys->unk13C);
    fn_1_198E0(model->mdlId[65], sys->unk13C);
    if (lbl_1_bss_48[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_16444(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[70];
    HuVecF *rot = model->rotP[70];
    HuVecF *scale = model->scaleP[70];

    if (sys->unk14 == 0) {
        Hu3DModelAttrReset(model->mdlId[70], 1);
        *pos = lbl_1_data_178[99];
        *rot = lbl_1_data_178[105];
        scale->x = lbl_1_data_178[108].x;
        scale->y = lbl_1_data_178[108].x;
        scale->z = lbl_1_data_178[108].x;
        sys->unk14 = 1;
    }
    MdMathOscillate(1, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[99].x, lbl_1_data_178[100].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[99].y, lbl_1_data_178[100].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[99].z, lbl_1_data_178[100].z, sys->unk40[1]);
    MdMathLerp(&rot->x, lbl_1_data_178[105].x, lbl_1_data_178[106].x, sys->unk40[1]);
    MdMathLerp(&rot->y, lbl_1_data_178[105].y, lbl_1_data_178[106].y, sys->unk40[1]);
    MdMathLerp(&rot->z, lbl_1_data_178[105].z, lbl_1_data_178[106].z, sys->unk40[1]);
    MdMathLerpScale(scale, lbl_1_data_178[108].x, lbl_1_data_178[108].y, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_1664C(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[70];
    HuVecF *rot = model->rotP[70];
    HuVecF *scale = model->scaleP[70];

    MdMathOscillate(2, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[100].x, lbl_1_data_178[101].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[100].y, lbl_1_data_178[101].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[100].z, lbl_1_data_178[101].z, sys->unk40[1]);
    MdMathLerp(&rot->x, lbl_1_data_178[106].x, lbl_1_data_178[107].x, sys->unk40[1]);
    MdMathLerp(&rot->y, lbl_1_data_178[106].y, lbl_1_data_178[107].y, sys->unk40[1]);
    MdMathLerp(&rot->z, lbl_1_data_178[106].z, lbl_1_data_178[107].z, sys->unk40[1]);
    MdMathLerpScale(scale, lbl_1_data_178[108].y, lbl_1_data_178[108].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        Hu3DModelAttrSet(model->mdlId[70], 1);
        return 1;
    }
    return 0;
}

int fn_1_167D0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];

    MdMathOscillate(2, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[100].x, lbl_1_data_178[102].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[100].y, lbl_1_data_178[102].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[100].z, lbl_1_data_178[102].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_168C8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];

    MdMathOscillate(2, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[102].x, lbl_1_data_178[100].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[102].y, lbl_1_data_178[100].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[102].z, lbl_1_data_178[100].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_169C0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];
    MdMathOscillate(1, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[102].x, lbl_1_data_178[103].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[102].y, lbl_1_data_178[103].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[102].z, lbl_1_data_178[103].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_16AB8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];
    MdMathOscillate(1, &sys->unk2C[1], &sys->unk40[1], sys->unk28);
    MdMathLerp(&pos->x, lbl_1_data_178[103].x, lbl_1_data_178[102].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[103].y, lbl_1_data_178[102].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[103].z, lbl_1_data_178[102].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_16BB0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];
    MdMathOscillate(1, &sys->unk2C[1], &sys->unk40[1], 30.0f);
    MdMathLerp(&pos->x, lbl_1_data_178[103].x, lbl_1_data_178[104].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[103].y, lbl_1_data_178[104].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[103].z, lbl_1_data_178[104].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_16CB0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *scale;
    HuVecF *rot;
    HuVecF *pos = model->posP[70];

    rot = model->rotP[70];
    scale = model->scaleP[70];
    MdMathOscillate(1, &sys->unk2C[1], &sys->unk40[1], 30.0f);
    MdMathLerp(&pos->x, lbl_1_data_178[104].x, lbl_1_data_178[103].x, sys->unk40[1]);
    MdMathLerp(&pos->y, lbl_1_data_178[104].y, lbl_1_data_178[103].y, sys->unk40[1]);
    MdMathLerp(&pos->z, lbl_1_data_178[104].z, lbl_1_data_178[103].z, sys->unk40[1]);
    if (sys->unk2C[1] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_16DB0(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    HuVecF *rot;
    int i;

    if (sys->unk14 == 0) {
        fn_1_19904(8);
        sys->unk14 = 1;
    }
    sys->unk28 = 60.0f;
    MdMathOscillate(1, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 4; i++) {
        pos = model->posP[sys->unk24B[i] + 2];
        rot = model->rotP[sys->unk24B[i] + 2];
        MdMathLerp(&pos->x, lbl_1_data_178[i + 91].x, lbl_1_data_178[i + 95].x, sys->unk40[0]);
        MdMathLerp(&pos->y, lbl_1_data_178[i + 91].y, lbl_1_data_178[i + 95].y, sys->unk40[0]);
        MdMathLerp(&pos->z, lbl_1_data_178[i + 91].z, lbl_1_data_178[i + 95].z, sys->unk40[0]);
        MdMathLerp(&rot->x, 0.0f, 90.0f, sys->unk40[0]);
        if (i < 2) {
            MdMathLerp(&rot->y, 0.0f, 180.0f, sys->unk40[0]);
        } else {
            MdMathLerp(&rot->y, 0.0f, -180.0f, sys->unk40[0]);
        }
    }
    scale = model->scaleP[sys->unk271 + 32];
    MdMathLerpScale(scale, lbl_1_data_178[79].z, 2.0f + lbl_1_data_178[79].z, sys->unk40[0]);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

int fn_1_17010(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    HuVecF *scale;
    int i;

    if (sys->unk14 == 0) {
        for (i = 0; i < 4; i++) {
            Hu3DMotionShiftSet(model->mdlId[sys->unk24B[i] + 2], model->motId[sys->unk24B[i] * 2], 0.0f, 16.0f, 0x40000001);
        }
        *(HuVecF *)&sys->unk54[0] = *model->posP[26];
        sys->unk14 = 1;
    }
    sys->unk28 = 60.0f;
    MdMathOscillate(2, &sys->unk2C[0], &sys->unk40[0], sys->unk28);
    for (i = 0; i < 10; i++) {
        scale = model->scaleP[i + 16];
        if (i == sys->unk24B[0] || i == sys->unk24B[1] || i == sys->unk24B[2] || i == sys->unk24B[3]) {
            MdMathLerpScale(scale, 1.0f, 0.0f, sys->unk40[0]);
        }
    }
    scale = model->scaleP[sys->unk271 + 32];
    MdMathLerpScale(scale, lbl_1_data_178[79].z, 0.0f, sys->unk40[0]);
    scale = model->scaleP[sys->unk23E + 50];
    MdMathLerpScale(scale, lbl_1_data_178[19].x, 0.0f, sys->unk40[0]);
    scale = model->scaleP[59];
    MdMathLerpScale(scale, lbl_1_data_178[19].x, 0.0f, sys->unk40[0]);
    scale = model->scaleP[sys->unk281 + 60];
    MdMathLerpScale(scale, lbl_1_data_178[19].x, 0.0f, sys->unk40[0]);
    scale = model->scaleP[65];
    MdMathLerpScale(scale, lbl_1_data_178[19].x, 0.0f, sys->unk40[0]);
    if (sys->unk23E == 1) {
        scale = model->scaleP[70];
        MdMathLerpScale(scale, lbl_1_data_178[19].x, 0.0f, sys->unk40[0]);
    }
    pos = model->posP[26];
    MdMathLerp(&pos->x, sys->unk54[0], lbl_1_data_178[1].x, sys->unk40[0]);
    MdMathLerp(&pos->y, sys->unk54[1], lbl_1_data_178[1].y, sys->unk40[0]);
    MdMathLerp(&pos->z, sys->unk54[2], lbl_1_data_178[1].z, sys->unk40[0]);
    NelGuideBillboardUpdate(sys, 26);
    if (sys->unk2C[0] >= 1.0f) {
        return 1;
    }
    return 0;
}

void fn_1_17354(SYS *sys)
{
    int i;

    GWPartyFSet(TRUE);
    if (sys->unk23E == 0) {
        GWTeamFSet(FALSE);
    } else if (sys->unk23E == 1) {
        GWTeamFSet(TRUE);
    }
    if (sys->unk282 == 0) {
        GWBonusStarFSet(TRUE);
    } else if (sys->unk282 == 1) {
        GWBonusStarFSet(FALSE);
    }
    if (sys->unk281 == 0) {
        GWMgPackSet(0);
    } else if (sys->unk281 == 1) {
        GWMgPackSet(1);
    } else if (sys->unk281 == 2) {
        GWMgPackSet(2);
    } else if (sys->unk281 == 3) {
        GWMgPackSet(3);
    } else if (sys->unk281 == 4) {
        GWMgPackSet(4);
    }
    GwSystem.turnNo = 1;
    GwSystem.turnMax = sys->unk280 * 5 + 10;
    GwSystem.boardNo = sys->unk271;
    for (i = 0; i < 4; i++) {
        if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
            GwPlayer[i].comF = 0;
        } else {
            GwPlayer[i].comF = 1;
        }
        GwPlayer[i].charNo = sys->unk24B[i];
        GwPlayer[i].dif = sys->unk253[i];
        if (sys->unk264[i] <= 1) {
            GwPlayer[i].grp = 0;
        } else {
            GwPlayer[i].grp = 1;
        }
        if (sys->unk23E == 0) {
            GwPlayer[i].handicap = sys->unk283[i];
        } else if (sys->unk23E == 1) {
            if (GwPlayer[i].grp == 0) {
                GwPlayer[i].handicap = sys->unk283[0];
            } else if (GwPlayer[i].grp == 1) {
                GwPlayer[i].handicap = sys->unk283[1];
            }
        }
        if (sys->unk247[i] != -1) {
            GwPlayer[i].padNo = sys->unk247[i];
        } else {
            GwPlayer[i].padNo = -1;
        }
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo = i;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
    MBPartySaveInit(GwSystem.boardNo);
    MBPlayerSaveInit(GwSystem.teamF, GwSystem.bonusStarF, GwSystem.mgPack, GwSystem.turnMax, GwPlayer[0].handicap, GwPlayer[1].handicap, GwPlayer[2].handicap, GwPlayer[3].handicap);
}

void fn_1_17930(SYS *sys)
{
    u8 unused[4] = { 0, 0, 0, 0 };
    int i;
    u16 stat;

    sys->unk242 = 0;
    for (i = 0; i < 4; i++) {
        sys->unk247[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        stat = HuPadStatGet(i);
        if (stat == 0) {
            sys->unk247[sys->unk242] = i;
            sys->unk243[i] = 1;
            sys->unk242++;
        } else {
            sys->unk243[i] = 0;
        }
    }
    sys->unk241 = sys->unk242 - 1;
}

void fn_1_17A2C(SYS *sys)
{
    int k = 0;
    int i;

    for (i = 0; i < 4; i++) {
        sys->unk24B[i] = i;
        sys->unk24F[i] = 1;
        sys->unk253[i] = 1;
        sys->unk257[i] = -1;
        sys->unk25B[i] = -1; // unk25B really has 4 entries, the last overlaps unk25E
    }
    sys->unk25E = 0;
    for (i = 0; i < sys->unk241 + 1; i++) {
        sys->unk24F[sys->unk247[i]] = 0;
    }
    for (i = 0; i < 4; i++) {
        if (sys->unk24F[i] == 1) {
            sys->unk257[i] = k;
            sys->unk25B[k] = i;
            k++;
        }
    }
}

void fn_1_17B20(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;

    lbl_1_bss_0 += 2.0f;
    model->posP[26]->y = lbl_1_data_178[0].y + 16.0 * sin(M_PI * lbl_1_bss_0 / 180.0);
}

void fn_1_17BD8(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;
    int i;

    for (i = 0; i < 4; i++) {
        MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos);
        pos.x += lbl_1_data_178[13].x;
        pos.y += lbl_1_data_178[13].y;
        if (sys->unk24F[i] == 0 || sys->unk24F[i] == 2) {
            p = MdSpritePosGet(3, i);
            p->x = pos.x;
            p->y = pos.y;
        } else {
            p = MdSpritePosGet(3, i + 4);
            p->x = pos.x;
            p->y = pos.y;
        }
    }
}

void fn_1_17CE4(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    MdMathModel3Dto2D(sys->unk24B[sys->unk25B[sys->unk25E]] + 16, 2, &pos);
    pos.x += lbl_1_data_178[13].x;
    pos.y += lbl_1_data_178[13].y;
    p = MdSpritePosGet(3, sys->unk25E + 4);
    p->x = pos.x;
    p->y = pos.y;
}

void fn_1_17DA4(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVecF pos;
    int j = 0;
    int i;
    HuVec2f *p;

    for (i = 0; i < 4; i++) {
        MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos);
        pos.x += lbl_1_data_178[13].x;
        pos.y += lbl_1_data_178[13].y;
        if (sys->unk24F[i] == 2) {
            HuSprAttrReset(sprite->grpId[3], i, 4);
            p = MdSpritePosGet(3, i);
            p->x = pos.x;
            p->y = pos.y;
        } else {
            HuSprAttrReset(sprite->grpId[3], j + 4, 4);
            p = MdSpritePosGet(3, j + 4);
            p->x = pos.x;
            p->y = pos.y;
            j++;
        }
    }
}

void fn_1_17EBC(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;
    int j = 0;
    int i;

    for (i = 0; i < 4; i++) {
        MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos);
        pos.x += lbl_1_data_178[13].x;
        pos.y += lbl_1_data_178[13].y;
        if (sys->unk24F[i] == 2) {
            p = MdSpritePosGet(3, i);
            p->x = pos.x;
            p->y = pos.y;
        } else {
            p = MdSpritePosGet(4, j);
            p->x = pos.x;
            p->y = pos.y;
            j++;
        }
    }
}

void fn_1_17FC4(SYS *sys, int player, int spr)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    MdMathModel3Dto2D(sys->unk24B[player] + 16, 2, &pos);
    pos.x += lbl_1_data_178[13].x;
    pos.y += lbl_1_data_178[13].y;
    p = MdSpritePosGet(4, spr);
    p->x = pos.x;
    p->y = pos.y;
    HuSprBankSet(sprite->grpId[4], spr, sys->unk253[player]);
}

void fn_1_18084(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;

    MdMathModel3Dto2D(sys->unk24B[sys->unk26E[sys->unk25E]] + 16, 2, &pos);
    pos.x += lbl_1_data_178[13].x;
    pos.y += lbl_1_data_178[13].y;
    p = MdSpritePosGet(4, sys->unk257[sys->unk26E[sys->unk25E]]);
    p->x = pos.x;
    p->y = pos.y;
    HuSprBankSet(sprite->grpId[4], sys->unk257[sys->unk26E[sys->unk25E]], sys->unk253[sys->unk26E[sys->unk25E]]);
}

void fn_1_181A4(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    HuVecF pos;
    int i;

    for (i = 0; i < 4; i++) {
        MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos);
        pos.x += lbl_1_data_178[13].x;
        pos.y += lbl_1_data_178[13].y;
        if (sys->unk24F[i] == 2) {
            HuSprAttrReset(sprite->grpId[3], i, 4);
            p = MdSpritePosGet(3, i);
            p->x = pos.x;
            p->y = pos.y;
        }
    }
    for (i = 0; i < 3 - sys->unk241; i++) {
        MdMathModel3Dto2D(sys->unk24B[sys->unk26E[i]] + 16, 2, &pos);
        pos.x += lbl_1_data_178[13].x;
        pos.y += lbl_1_data_178[13].y;
        HuSprAttrReset(sprite->grpId[4], sys->unk257[sys->unk26E[i]], 4);
        p = MdSpritePosGet(4, sys->unk257[sys->unk26E[i]]);
        p->x = pos.x;
        p->y = pos.y;
    }
}

static s8 lbl_1_data_C58[5][4] = { { 0, 4, 1, 3 }, { 1, 0, 2, 4 }, { 2, 1, 3, 0 }, { 3, 2, 4, 1 }, { 4, 3, 0, 2 } };
static s8 lbl_1_data_C6C[5][4] = { { 0, 1, 4, 2 }, { 1, 2, 0, 3 }, { 2, 3, 1, 4 }, { 3, 4, 2, 0 }, { 4, 0, 3, 1 } };

int fn_1_1835C(SYS *sys, int player, int type)
{
    int padNo;
    s8 used[10];
    int i;

    if ((type == 0 && sys->unk24F[player] == 2) || (type == 1 && sys->unk24F[player] == 3)) {
        return 0;
    }
    if (type == 0) {
        padNo = player;
    } else if (type == 1) {
        padNo = 0;
    }
    if ((sys->pad.DStkDown[padNo] & 1) != 0 || (sys->pad.DStkDown[padNo] & 2) != 0 || (sys->pad.DStkDown[padNo] & 8) != 0 || (sys->pad.DStkDown[padNo] & 4) != 0) {
        for (i = 0; i < 10; i++) {
            used[i] = -1;
        }
        for (i = 0; i < 4; i++) {
            if (i != player && sys->unk24F[i] != 1) {
                used[sys->unk24B[i]] = 0;
            }
        }
        if ((sys->pad.DStkDown[padNo] & 1) != 0) {
            for (i = 0; i < 4; i++) {
                if (--sys->unk24B[player] == -1) {
                    sys->unk24B[player] = 9;
                }
                if (used[sys->unk24B[player]] == -1) {
                    break;
                }
            }
        } else if ((sys->pad.DStkDown[padNo] & 2) != 0) {
            for (i = 0; i < 4; i++) {
                sys->unk24B[player] = ++sys->unk24B[player] % 10;
                if (used[sys->unk24B[player]] == -1) {
                    break;
                }
            }
        } else if ((sys->pad.DStkDown[padNo] & 8) != 0) {
            if (sys->unk24B[player] < 5) {
                for (i = 0; i < 4; i++) {
                    if (used[lbl_1_data_C58[sys->unk24B[player]][i] + 5] == -1) {
                        sys->unk24B[player] = lbl_1_data_C58[sys->unk24B[player]][i] + 5;
                        break;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (used[lbl_1_data_C58[sys->unk24B[player] - 5][i]] == -1) {
                        sys->unk24B[player] = lbl_1_data_C58[sys->unk24B[player] - 5][i];
                        break;
                    }
                }
            }
        } else if ((sys->pad.DStkDown[padNo] & 4) != 0) {
            if (sys->unk24B[player] < 5) {
                for (i = 0; i < 4; i++) {
                    if (used[lbl_1_data_C6C[sys->unk24B[player]][i] + 5] == -1) {
                        sys->unk24B[player] = lbl_1_data_C6C[sys->unk24B[player]][i] + 5;
                        break;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (used[lbl_1_data_C6C[sys->unk24B[player] - 5][i]] == -1) {
                        sys->unk24B[player] = lbl_1_data_C6C[sys->unk24B[player] - 5][i];
                        break;
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

void fn_1_18834(SYS *sys)
{
    s8 used[10];
    int i;
    int j = 0;

    for (i = 0; i < 10; i++) {
        used[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (sys->unk24F[i] == 2 || sys->unk24F[i] == 3) {
            used[sys->unk24B[i]] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (used[i] == -1) {
            sys->unk24B[sys->unk25B[sys->unk25E]] = i;
            return;
        }
    }
}

static s8 lbl_1_data_C80[3][4] = { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
static s8 lbl_1_data_C8C[3][4] = { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 2, 3, 1 } };
static NELMARK lbl_1_data_C98[46] = { // 45 pairs + 2 bytes of zero padding in the original
    { 0, 1 },
    { 0, 2 },
    { 0, 3 },
    { 0, 4 },
    { 0, 5 },
    { 0, 6 },
    { 0, 7 },
    { 0, 8 },
    { 0, 9 },
    { 1, 2 },
    { 1, 3 },
    { 1, 4 },
    { 1, 5 },
    { 1, 6 },
    { 1, 7 },
    { 1, 8 },
    { 1, 9 },
    { 2, 3 },
    { 2, 4 },
    { 2, 5 },
    { 2, 6 },
    { 2, 7 },
    { 2, 8 },
    { 2, 9 },
    { 3, 4 },
    { 3, 5 },
    { 3, 6 },
    { 3, 7 },
    { 3, 8 },
    { 3, 9 },
    { 4, 5 },
    { 4, 6 },
    { 4, 7 },
    { 4, 8 },
    { 4, 9 },
    { 5, 6 },
    { 5, 7 },
    { 5, 8 },
    { 5, 9 },
    { 6, 7 },
    { 6, 8 },
    { 6, 9 },
    { 7, 8 },
    { 7, 9 },
    { 8, 9 },
};

void fn_1_18910(SYS *sys)
{
    int k = 0;
    int i;
    int j;

    for (i = 0; i < 2; i++) {
        sys->unk260[0][i] = lbl_1_data_C80[sys->unk25F][i];
        sys->unk260[1][i] = lbl_1_data_C80[sys->unk25F][i + 2];
    }
    for (i = 0; i < 4; i++) {
        sys->unk264[i] = lbl_1_data_C8C[sys->unk25F][i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 45; j++) {
            if ((sys->unk24B[sys->unk260[i][0]] == lbl_1_data_C98[j].unk0 && sys->unk24B[sys->unk260[i][1]] == lbl_1_data_C98[j].unk1)
                || (sys->unk24B[sys->unk260[i][1]] == lbl_1_data_C98[j].unk0 && sys->unk24B[sys->unk260[i][0]] == lbl_1_data_C98[j].unk1)) {
                sys->unk26C[i] = j;
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        sys->unk26E[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (sys->unk24F[lbl_1_data_C80[sys->unk25F][i]] == 3) {
            sys->unk26E[k] = lbl_1_data_C80[sys->unk25F][i];
            k++;
            if (k >= 3) {
                break;
            }
        }
    }
}

void fn_1_18BA0(SYS *sys)
{
    int i;

    for (i = 0; i < 4; i++) {
        sys->unk268[i] = sys->unk264[i];
    }
}

void fn_1_18BD8(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    s16 grp = sprite->grpId[6];
    int i;

    for (i = 0; i < 7; i++) {
        if (i == sys->unk271) {
            HuSprAttrReset(grp, i, 4);
        } else {
            HuSprAttrSet(grp, i, 4);
        }
    }
}

void fn_1_18C68(SYS *sys, int flag)
{
    HuVecF pos[4];
    HuVecF tmp;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVec2f *p;
    s16 grp;
    int i;

    if (sys->unk23E == 0) {
        for (i = 0; i < 4; i++) {
            MdMathModel3Dto2D(sys->unk24B[i] + 16, 2, &pos[i]);
        }
    } else if (sys->unk23E == 1) {
        for (i = 0; i < 2; i++) {
            MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][0]] + 16, 2, &pos[i * 2]);
            MdMathModel3Dto2D(sys->unk24B[sys->unk260[i][1]] + 16, 2, &pos[i * 2 + 1]);
        }
    }
    grp = sprite->grpId[7];
    if (sys->unk23E == 0) {
        for (i = 0; i < 4; i++) {
            tmp = pos[i];
            tmp.y += 36.0f;
            p = MdSpritePosGet(7, i);
            p->x = tmp.x;
            p->y = tmp.y;
            p = MdSpritePosGet(7, i + 4);
            p->x = 16.0f + tmp.x;
            p->y = tmp.y;
            HuSprBankSet(grp, i + 4, sys->unk283[i]);
        }
    } else if (sys->unk23E == 1) {
        for (i = 0; i < 2; i++) {
            tmp.x = (pos[i * 2].x + pos[i * 2 + 1].x) / 2;
            tmp.y = (pos[i * 2].y + pos[i * 2 + 1].y) / 2;
            tmp.y += 32.0f;
            p = MdSpritePosGet(7, i);
            p->x = tmp.x;
            p->y = tmp.y;
            p = MdSpritePosGet(7, i + 4);
            p->x = 16.0f + tmp.x;
            p->y = tmp.y;
            HuSprBankSet(grp, i + 4, sys->unk283[i]);
        }
    }
    if (flag != 1) {
        grp = sprite->grpId[1];
        p = MdSpritePosGet(1, 0);
        p->x = pos[0].x - 64.0f;
        p->y = pos[0].y;
        p = MdSpritePosGet(1, 1);
        p->x = 64.0f + pos[3].x;
        p->y = pos[3].y;
        if (sys->unk23E == 0) {
            p = MdSpritePosGet(1, 3);
            p->x = pos[sys->unk287].x;
            p->y = pos[sys->unk287].y - 72.0f;
            p = MdSpritePosGet(1, 3);
            p->x = pos[sys->unk287].x;
            p->y = 64.0f + pos[sys->unk287].y;
        } else if (sys->unk23E == 1) {
            p = MdSpritePosGet(1, 2);
            p->x = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            p->y = (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2 - 72.0f;
            p = MdSpritePosGet(1, 3);
            p->x = (pos[sys->unk287 * 2].x + pos[sys->unk287 * 2 + 1].x) / 2;
            p->y = 64.0f + (pos[sys->unk287 * 2].y + pos[sys->unk287 * 2 + 1].y) / 2;
        }
    }
}

void fn_1_1923C(SYS *sys)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRP *grp = &HuSprGrpData[5];
    HuVecF pos;
    HuVec2f *p;

    p = MdSpritePosGet(5, 0);
    pos.x = 288.0f + p->x - 115.0f;
    pos.y = 160.0f + p->y - 6.0f;
    MdMessWinPosSet(0, pos.x, pos.y);
    p = MdSpritePosGet(5, 1);
    pos.x = 288.0f + p->x - 115.0f;
    pos.y = 160.0f + p->y - 6.0f;
    MdMessWinPosSet(1, pos.x, pos.y);
}

void fn_1_19364(SYS *sys)
{
    MDCTRL *ctrl = &sys->ctrl;
    MDMODEL_WORK *model = sys->model;

    if ((*HuPadBtnDown & 8) != 0) {
        sys->unk288 = ++sys->unk288 % 5;
        fn_1_193FC(sys, sys->unk288);
    }
}

void fn_1_193FC(SYS *sys, int mode)
{
    MDCTRL *ctrl = &sys->ctrl;
    MDMODEL_WORK *model = sys->model;

    sys->unk288 = mode;
    if (sys->unk288 == 0) {
        ctrl->filterF = 0;
        Hu3DModelAttrSet(model->mdlId[0], 1);
        Hu3DModelAttrSet(model->mdlId[15], 1);
        Hu3DLayerHookSet(8, NULL);
        return;
    }
    ctrl->filterF = 2;
    Hu3DModelAttrReset(model->mdlId[0], 1);
    Hu3DModelAttrReset(model->mdlId[15], 1);
    Hu3DLayerHookSet(8, MdCopyWarpFilter);
    if (sys->unk288 == 1) {
        ctrl->blendType = 2;
        ctrl->blendSrc = 0;
        ctrl->blendDst = 0;
        ctrl->blendOp = 12;
        ctrl->color.r = 255;
        ctrl->color.g = 255;
        ctrl->color.b = 255;
    } else if (sys->unk288 == 2) {
        ctrl->blendType = 1;
        ctrl->blendSrc = 2;
        ctrl->blendDst = 5;
        ctrl->blendOp = 12;
        ctrl->color.r = 255;
        ctrl->color.g = 255;
        ctrl->color.b = 255;
    } else if (sys->unk288 == 3) {
        ctrl->blendType = 3;
        ctrl->blendSrc = 0;
        ctrl->blendDst = 0;
        ctrl->blendOp = 12;
        ctrl->color.r = 64;
        ctrl->color.g = 32;
        ctrl->color.b = 160;
    } else if (sys->unk288 == 4) {
        ctrl->blendType = 3;
        ctrl->blendSrc = 0;
        ctrl->blendDst = 0;
        ctrl->blendOp = 12;
        ctrl->color.r = 255;
        ctrl->color.g = 255;
        ctrl->color.b = 255;
    }

}

void NelGuideBillboardUpdate(SYS *sys, int no)
{
    HuVecF d;
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[2];
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[no];
    HuVecF *rot = model->rotP[no];
    float rotY;

    d.x = camera->pos.x - pos->x;
    d.y = camera->pos.y - pos->y;
    d.z = camera->pos.z - pos->z;
    rotY = 180.0 * (atan2(d.x, d.z) / M_PI);
    rot->y = rotY;
}

void fn_1_196B4(SYS *sys, int no)
{
    HuVecF d;
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[1];
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[no];
    HuVecF *rot = model->rotP[no];
    float rotY;

    d.x = camera->pos.x - pos->x;
    d.y = camera->pos.y - pos->y;
    d.z = camera->pos.z - pos->z;
    rotY = 180.0 * (atan2(d.x, d.z) / M_PI);
    rot->y = rotY;
}

void fn_1_19780(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    int i;

    for (i = 0; i < 4; i++) {
        if (sys->unk24F[i] == 0) {
            Hu3DAnmNoSet(model->animId[i + 3], i);
        } else {
            Hu3DAnmNoSet(model->animId[i + 3], 4);
        }
    }
}

void fn_1_19818(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;
    int i;

    for (i = 0; i < 4; i++) {
        pos = model->posP[i + 66];
        *pos = *model->posP[sys->unk24B[i] + 16];
        pos->x -= 60.0f;
        pos->y += 105.0f;
        pos->z += 30.0f;
    }
}

void fn_1_198E0(s16 mdlNo, float alpha)
{
    SYS *sys = &sysWork;
    MDMODEL_WORK *model = sys->model;
}

void fn_1_19904(int no)
{
    int pan;

    switch (no) {
        case 0:
            lbl_1_bss_28 = HuAudBGMPlay(4);
            break;
        case 1:
            HuAudSStreamFadeOut(lbl_1_bss_28, 1000);
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            if (no == 2) {
                HuAudFXPlay(0);
            } else if (no == 3) {
                HuAudFXPlay(2);
            } else if (no == 4) {
                HuAudFXPlay(1);
            } else if (no == 5) {
                HuAudFXPlay(3);
            } else if (no == 6) {
                HuAudFXPlay(0x3E1);
            } else if (no == 7) {
                HuAudFXPlay(0x3E2);
            } else if (no == 8) {
                HuAudFXPlay(0x3E3);
            }
            break;
        case 9:
        case 10:
            pan = fn_1_19A68(26, 2);
            if (no == 9) {
                HuAudFXPlayPan(0x2EE, pan);
            } else if (no == 10) {
                HuAudFXPlayPan(0x2EF, pan);
            }
            break;
        case 11:
            HuAudAllStop();
            break;
    }
}

int fn_1_19A68(int posNo, int camNo)
{
    HuVecF pos;
    SYS *sys = &sysWork;
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[camNo];
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[posNo];

    int ret;

    Hu3D3Dto2D(posP, camera->bit, &pos);
    ret = 32.0f + 0.11111111f * pos.x;
    return ret;
}

void fn_1_19B10(int no)
{
    SYS *sys = &sysWork;
    MDMODEL_WORK *model = sys->model;

    switch (no) {
        case 0:
            Hu3DModelAttrSet(model->mdlId[26], 0x40000001);
            Hu3DModelAttrReset(model->mdlId[26], 0x40000002);
            Hu3DMotionSet(model->mdlId[26], model->motId[20]);
            break;
        case 1:
            Hu3DMotionShiftSet(model->mdlId[26], model->motId[21], 0.0f, 32.0f, 0x40000001);
            break;
        case 2:
            Hu3DMotionShiftSet(model->mdlId[26], model->motId[20], 0.0f, 32.0f, 0x40000001);
            break;
    }
}

void fn_1_19C00(SYS *sys, int player)
{
    sys->unk24F[player] = 2;
}

void fn_1_19C10(SYS *sys, int player)
{
    MDMODEL_WORK *model = sys->model;

    sys->unk24F[player] = 0;
    Hu3DModelAttrReset(model->mdlId[player + 66], 1);
}

void fn_1_19C70(SYS *sys, int player)
{
    if (sys->unk24F[player] == 2) {
        sys->unk24F[player] = 0;
        return;
    }
    if (sys->unk24F[player] == 3) {
        sys->unk24F[player] = 1;
    }
}

void fn_1_19CB8(SYS *sys)
{
    MDMODEL_WORK *model = sys->model;
}

void fn_1_19CCC(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;

    ctrl->sel = 1;
    ctrl->filterF = 0;
    ctrl->color.r = 255;
    ctrl->color.g = 255;
    ctrl->color.b = 255;
    ctrl->color.a = 255;
    ctrl->blendType = 3;
    ctrl->blendSrc = 0;
    ctrl->blendDst = 0;
    ctrl->blendOp = 12;
    ((MDCTRL *)((char *)ctrl + 0x64))->color.r = 255;
    ((MDCTRL *)((char *)ctrl + 0x64))->color.g = 255;
    ((MDCTRL *)((char *)ctrl + 0x64))->color.b = 255;
    ((MDCTRL *)((char *)ctrl + 0x64))->color.a = 255;
    ((MDCTRL *)((char *)ctrl + 0x64))->blendType = 3;
    ((MDCTRL *)((char *)ctrl + 0x64))->blendSrc = 0;
    ((MDCTRL *)((char *)ctrl + 0x64))->blendDst = 0;
    ((MDCTRL *)((char *)ctrl + 0x64))->blendOp = 12;
}

void fn_1_19D84(void)
{
    SYS *sys = &sysWork;
    MDPARTICLE_WORK *particle = sys->particle;
    MDPARTICLE_BUFFER *buffer = &particle->buffer[1];

    if ((*HuPadBtn & 0x200) != 0) {
        buffer->pauseF = 1;
        return;
    }
    buffer->pauseF = 0;
}

void fn_1_19DE8(void)
{
    SYS *sys = &sysWork;
    MDMODEL_WORK *model = sys->model;
    int i;

    if ((*HuPadBtnDown & 0x800) != 0) {
        for (i = 0; i < 10; i++) {
            Hu3DMotionShiftSet(model->mdlId[i + 2], model->motId[i * 2 + 1], 0.0f, 8.0f, 0);
        }
        HuPrcSleep(180);
        for (i = 0; i < 10; i++) {
            Hu3DMotionShiftSet(model->mdlId[i + 2], model->motId[i * 2], 0.0f, 8.0f, 0x40000001);
        }
        HuPrcSleep(10);
    }
}

#define CTRL2(c) ((MDCTRL *)((char *)(c) + 0x64))

void MdBlendDebugMain(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    MDMODEL_WORK *model = sys->model;
    static int lastType = -1;
    static char *typeTbl[4] = { "GX_BM_NONE", "GX_BM_BLEND", "GX_BM_LOGIC", "GX_BM_SUBTRACT" };
    static char *logicTbl[16] = { "GX_LO_CLEAR", "GX_LO_AND", "GX_LO_REVAND", "GX_LO_COPY", "GX_LO_INVAND", "GX_LO_NOOP", "GX_LO_XOR", "GX_LO_OR", "GX_LO_NOR", "GX_LO_EQUIV", "GX_LO_INV", "GX_LO_REVOR", "GX_LO_INVCOPY", "GX_LO_INVOR", "GX_LO_NAND", "GX_LO_SET" };
    static char *blendTbl[8] = { "GX_BL_ZERO", "GX_BL_ONE", "GX_BL_SRCCLR", "GX_BL_INVSRCCLR", "GX_BL_SRCALPHA", "GX_BL_INVSRCALPHA", "GX_BL_DSTALPHA", "GX_BL_INVDSTALPHA" };

    if (ctrl->sel == 3) {
        if ((*HuPadBtnDown & 0x20) != 0) {
            ctrl->filterF = ++ctrl->filterF % 3;
        }
        if (ctrl->filterF == 1 && ctrl->filterF != lastType) {
            Hu3DModelAttrSet(model->mdlId[12], 1);
        } else if (ctrl->filterF == 2 && ctrl->filterF != lastType) {
            Hu3DModelAttrReset(model->mdlId[12], 1);
        }
        lastType = ctrl->filterF;
        if (*HuPadTrigL > 75) {
            if (HuPadSubStkX[0] <= -29) {
                ctrl->color.r--;
            }
            if (HuPadSubStkY[0] >= 29) {
                ctrl->color.g--;
            }
            if (HuPadSubStkX[0] >= 29) {
                ctrl->color.b--;
            }
            if (HuPadSubStkY[0] <= -29) {
                ctrl->color.a--;
            }
            if ((*HuPadBtnDown & 8) != 0) {
                if (--ctrl->blendType == -1) {
                    ctrl->blendType = 3;
                }
            }
            if ((*HuPadBtnDown & 4) != 0) {
                if (--ctrl->blendOp == -1) {
                    ctrl->blendOp = 15;
                }
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                if (--ctrl->blendSrc == -1) {
                    ctrl->blendSrc = 7;
                }
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                if (--ctrl->blendDst == -1) {
                    ctrl->blendDst = 7;
                }
            }
        } else {
            if (HuPadSubStkX[0] <= -29) {
                ctrl->color.r++;
            }
            if (HuPadSubStkY[0] >= 29) {
                ctrl->color.g++;
            }
            if (HuPadSubStkX[0] >= 29) {
                ctrl->color.b++;
            }
            if (HuPadSubStkY[0] <= -29) {
                ctrl->color.a++;
            }
            if ((*HuPadBtnDown & 8) != 0) {
                ctrl->blendType = ++ctrl->blendType % 4;
            }
            if ((*HuPadBtnDown & 4) != 0) {
                ctrl->blendOp = ++ctrl->blendOp % 16;
            }
            if ((*HuPadBtnDown & 0x100) != 0) {
                ctrl->blendSrc = ++ctrl->blendSrc % 8;
            }
            if ((*HuPadBtnDown & 0x200) != 0) {
                ctrl->blendDst = ++ctrl->blendDst % 8;
            }
        }
        MdDebugFontPrint("col(%d / %d / %d / %d)", ctrl->color.r, ctrl->color.g, ctrl->color.b, ctrl->color.a);
        MdDebugFontPrint("type(%s)", typeTbl[ctrl->blendType]);
        MdDebugFontPrint("src(%s)", blendTbl[ctrl->blendSrc]);
        MdDebugFontPrint("dst(%s)", blendTbl[ctrl->blendDst]);
        MdDebugFontPrint("logic(%s)", logicTbl[ctrl->blendOp]);
    }
}

void MdSpriteDebugMain(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;

    if (ctrl->sel == 2) {
        MdSpriteDebug(sys);
    }
}

void fn_1_1A404(void)
{
    SYS *sys = &sysWork;
    MDMODEL_WORK *model = sys->model;
    s16 mdl = model->mdlId[32];
}

void MdDebugPointMove(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos;

    if (sys->mode != 0 || ctrl->sel != 0) {
        return;
    }
    pos = model->posP[sys->unk24B[0] + 2];
    if (*HuPadTrigL <= 75) {
        if (HuPadSubStkX[0] <= -29) {
            pos->x -= 5.0f;
        } else if (HuPadSubStkX[0] >= 29) {
            pos->x += 5.0f;
        }
        if (HuPadStkY[0] <= -36) {
            pos->y -= 5.0f;
        } else if (HuPadStkY[0] >= 36) {
            pos->y += 5.0f;
        }
        if (HuPadSubStkY[0] <= -29) {
            pos->z += 5.0f;
        } else if (HuPadSubStkY[0] >= 29) {
            pos->z -= 5.0f;
        }
    } else {
        if (HuPadSubStkX[0] <= -29) {
            pos->x -= 1.0f;
        } else if (HuPadSubStkX[0] >= 29) {
            pos->x += 1.0f;
        }
        if (HuPadStkY[0] <= -36) {
            pos->y -= 1.0f;
        } else if (HuPadStkY[0] >= 36) {
            pos->y += 1.0f;
        }
        if (HuPadSubStkY[0] <= -29) {
            pos->z += 1.0f;
        } else if (HuPadSubStkY[0] >= 29) {
            pos->z -= 1.0f;
        }
    }
    MdDebugFontPrint("XYZ(%.1f / %.1f / %.1f)", pos->x, pos->y, pos->z);
}

void MdTPDebug(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;

    if (sys->mode != 0 || ctrl->sel != 0) {
        return;
    }
    if (lbl_1_bss_4 == 0) {
        sys->unk1F0 = -12.0f;
        sys->unk1F4 = -12.0f;
        sys->unk1F8 = 44.0f;
        sys->unk1FC = -22.0f;
        lbl_1_bss_4 = 1;
    }
    if (*HuPadTrigL <= 75) {
        if (HuPadSubStkX[0] <= -29) {
            sys->unk1F0 -= 1.0f;
        } else if (HuPadSubStkX[0] >= 29) {
            sys->unk1F0 += 1.0f;
        }
        if (HuPadSubStkY[0] <= -29) {
            sys->unk1F4 -= 1.0f;
        } else if (HuPadSubStkY[0] >= 29) {
            sys->unk1F4 += 1.0f;
        }
    } else {
        if (HuPadSubStkX[0] <= -29) {
            sys->unk1F8 -= 1.0f;
        } else if (HuPadSubStkX[0] >= 29) {
            sys->unk1F8 += 1.0f;
        }
        if (HuPadSubStkY[0] <= -29) {
            sys->unk1FC -= 1.0f;
        } else if (HuPadSubStkY[0] >= 29) {
            sys->unk1FC += 1.0f;
        }
    }
    MdMathClamp(&sys->unk1F0, -32.0f, 32.0f);
    MdMathClamp(&sys->unk1F4, -32.0f, 32.0f);
    MdMathClamp(&sys->unk1F8, -64.0f, 64.0f);
    MdMathClamp(&sys->unk1FC, -32.0f, 32.0f);
    MdDebugFontPrint("TP0(%.2f)", sys->unk1F0);
    MdDebugFontPrint("TP1(%.2f)", sys->unk1F4);
    MdDebugFontPrint("TP2(%.2f)", sys->unk1F8);
    MdDebugFontPrint("TP3(%.2f)", sys->unk1FC);
    lbl_1_data_178[13].x = sys->unk1F0;
    lbl_1_data_178[13].y = sys->unk1F4;
    lbl_1_data_178[7].x = -sys->unk1F8 - 13.0f;
    lbl_1_data_178[7].y = sys->unk1FC;
    lbl_1_data_178[7].z = sys->unk1F8 - 11.0f;
}

void MdDebugBlendColor(void)
{
    SYS *sys = &sysWork;
    MDCTRL *ctrl = &sys->ctrl;
    MDMODEL_WORK *model = sys->model;
    static int lastType = -1;
    static char *typeTbl[4] = { "GX_BM_NONE", "GX_BM_BLEND", "GX_BM_LOGIC", "GX_BM_SUBTRACT" };
    static char *logicTbl[16] = { "GX_LO_CLEAR", "GX_LO_AND", "GX_LO_REVAND", "GX_LO_COPY", "GX_LO_INVAND", "GX_LO_NOOP", "GX_LO_XOR", "GX_LO_OR", "GX_LO_NOR", "GX_LO_EQUIV", "GX_LO_INV", "GX_LO_REVOR", "GX_LO_INVCOPY", "GX_LO_INVOR", "GX_LO_NAND", "GX_LO_SET" };
    static char *blendTbl[8] = { "GX_BL_ZERO", "GX_BL_ONE", "GX_BL_SRCCLR", "GX_BL_INVSRCCLR", "GX_BL_SRCALPHA", "GX_BL_INVSRCALPHA", "GX_BL_DSTALPHA", "GX_BL_INVDSTALPHA" };

    if (sys->mode != 0 || ctrl->sel != 0) {
        return;
    }
    if (*HuPadTrigL > 75) {
        if (HuPadSubStkX[0] <= -29) {
            CTRL2(ctrl)->color.r--;
        }
        if (HuPadSubStkY[0] >= 29) {
            CTRL2(ctrl)->color.g--;
        }
        if (HuPadSubStkX[0] >= 29) {
            CTRL2(ctrl)->color.b--;
        }
        if (HuPadSubStkY[0] <= -29) {
            CTRL2(ctrl)->color.a--;
        }
        if ((*HuPadBtnDown & 8) != 0) {
            if (--CTRL2(ctrl)->blendType == -1) {
                CTRL2(ctrl)->blendType = 3;
            }
        }
        if ((*HuPadBtnDown & 4) != 0) {
            if (--CTRL2(ctrl)->blendOp == -1) {
                CTRL2(ctrl)->blendOp = 15;
            }
        }
        if ((*HuPadBtnDown & 0x100) != 0) {
            if (--CTRL2(ctrl)->blendSrc == -1) {
                CTRL2(ctrl)->blendSrc = 7;
            }
        }
        if ((*HuPadBtnDown & 0x200) != 0) {
            if (--CTRL2(ctrl)->blendDst == -1) {
                CTRL2(ctrl)->blendDst = 7;
            }
        }
    } else {
        if (HuPadSubStkX[0] <= -29) {
            CTRL2(ctrl)->color.r++;
        }
        if (HuPadSubStkY[0] >= 29) {
            CTRL2(ctrl)->color.g++;
        }
        if (HuPadSubStkX[0] >= 29) {
            CTRL2(ctrl)->color.b++;
        }
        if (HuPadSubStkY[0] <= -29) {
            CTRL2(ctrl)->color.a++;
        }
        if ((*HuPadBtnDown & 8) != 0) {
            CTRL2(ctrl)->blendType = ++CTRL2(ctrl)->blendType % 4;
        }
        if ((*HuPadBtnDown & 4) != 0) {
            CTRL2(ctrl)->blendOp = ++CTRL2(ctrl)->blendOp % 16;
        }
        if ((*HuPadBtnDown & 0x100) != 0) {
            CTRL2(ctrl)->blendSrc = ++CTRL2(ctrl)->blendSrc % 8;
        }
        if ((*HuPadBtnDown & 0x200) != 0) {
            CTRL2(ctrl)->blendDst = ++CTRL2(ctrl)->blendDst % 8;
        }
    }
    MdDebugFontPrint("col(%d / %d / %d / %d)", CTRL2(ctrl)->color.r, CTRL2(ctrl)->color.g, CTRL2(ctrl)->color.b, CTRL2(ctrl)->color.a);
    MdDebugFontPrint("type(%s)", typeTbl[CTRL2(ctrl)->blendType]);
    MdDebugFontPrint("src(%s)", blendTbl[CTRL2(ctrl)->blendSrc]);
    MdDebugFontPrint("dst(%s)", blendTbl[CTRL2(ctrl)->blendDst]);
    MdDebugFontPrint("logic(%s)", logicTbl[CTRL2(ctrl)->blendOp]);
}

typedef struct MdModelDebugInfo_s {
    const char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_DEBUG_INFO;

void MdPosAdjustMode(SYS *sys)
{
    HuVecF *pos; //r31
    HuVecF *rot; //r30
    HuVecF *scale; //r29
    MDMODEL_WORK *model; //r27
    HUSPRGRPID grpId; //r26
    HuVec2f *p; //r25
    int k; //r24
    int i; //r23
    u32 attr; //r22
    int j; //r20
    MDCTRL *ctrl; //r21
    MDSPRITE_WORK *sprite; //r19
    MDSPRITE_WORK *sprTmp; //sp+0x8 (assigned, never read)
    HuVecF pos2D; //sp+0x18
    HuVecF markPos; //sp+0xC
    
    static MDMODEL_DEBUG_INFO mdlInfo[MDMODEL_MAX] = {
        { "WARP", 0 },
        { "CHRWORLD", 1 },
        { "CHR00", 1 },
        { "CHR01", 1 },
        { "CHR02", 1 },
        { "CHR03", 1 },
        { "CHR04", 1 },
        { "CHR05", 1 },
        { "CHR06", 1 },
        { "CHR07", 1 },
        { "CHR08", 1 },
        { "CHR09", 1 },
        { "NELTYA", 2 },
        { "PARTICLE00", 2 },
        { "PARTICLE01", 2 },
        { "WARPFILTER", 2 },
        { "MIRROR00", 2 },
        { "MIRROR01", 2 },
        { "MIRROR02", 2 },
        { "MIRROR03", 2 },
        { "MIRROR04", 2 },
        { "MIRROR05", 2 },
        { "MIRROR06", 2 },
        { "MIRROR07", 2 },
        { "MIRROR08", 2 },
        { "MIRROR09", 2 },
        { "STAR00", 2 },
        { "STAR01", 2 },
        { "STAR02", 2 },
        { "STAR03", 2 },
        { "STAR04", 2 },
        { "STAR05", 2 },
        { "MAPCAPSULE00", 2 },
        { "MAPCAPSULE01", 2 },
        { "MAPCAPSULE02", 2 },
        { "MAPCAPSULE03", 2 },
        { "MAPCAPSULE04", 2 },
        { "MAPCAPSULE05", 2 },
        { "MAPCAPSULE06", 2 },
        { "RING1P", 2 },
        { "RING2P", 2 },
        { "RING3P", 2 },
        { "RING4P", 2 },
        { "RINGCOM0", 2 },
        { "RINGCOM1", 2 },
        { "RINGCOM2", 2 },
        { "RINGEFF0", 2 },
        { "RINGEFF1", 2 },
        { "RINGEFF2", 2 },
        { "RINGEFF3", 2 },
        { "BROYALCAPSULE", 2 },
        { "TMATCHCAPSULE", 2 },
        { "MAN00CAPSULE", 2 },
        { "MAN01CAPSULE", 2 },
        { "MAN02CAPSULE", 2 },
        { "MAN03CAPSULE", 2 },
        { "COM00CAPSULE", 2 },
        { "COM01CAPSULE", 2 },
        { "COM02CAPSULE", 2 },
        { "TURNSETCAPSULE", 2 },
        { "MINISETCAPSULE_0", 2 },
        { "MINISETCAPSULE_1", 2 },
        { "MINISETCAPSULE_2", 2 },
        { "MINISETCAPSULE_3", 2 },
        { "MINISETCAPSULE_4", 2 },
        { "BONUSSETCAPSULE", 2 },
        { "FINGER00", 2 },
        { "FINGER01", 2 },
        { "FINGER02", 2 },
        { "FINGER03", 2 },
        { "VS", 2 },
        { "DECIDECAPSULE", 2 },
        { "REDCAPSULE", 2 },
        { "BLUECAPSULE", 2 },
        { "BG", 2 },
        { "TONEDOWNFILTER", 2 },
        { "FONTBGFILTER", 2 },
    };
    
    static MDMODEL_DEBUG_INFO *mdlInfoP;
    static HuVec2f sprPos;
    static float sprRot;
    static int menuSel;
    static int mdlSel;
    static int dispTimer;
    static BOOL showF;
    
    ctrl = &sys->ctrl;
    sprite = sys->sprite;
    model = sys->model;
    grpId = sprite->grpId[9];
    if(sys->mode != 0 || ctrl->sel != 0) {
        return;
    }
    {
        if(showF == FALSE) {
            if(HuPadBtn[0] & 0x400) {
                if(++dispTimer >= 120) {
                    MdSpriteDispSet(9, TRUE);
                    dispTimer = 0;
                    showF = TRUE;
                }
            } else {
                dispTimer = 0;
            }
        } else if(showF == TRUE) {
            while(1) {
                if(HuPadBtn[0] & 0x400) {
                    if(++dispTimer >= 120) {
                        MdSpriteDispSet(9, FALSE);
                        dispTimer = 0;
                        showF = FALSE;
                        break;
                    }
                } else {
                    dispTimer = 0;
                }
                if(sys->pad.DStkDown[0] & 1) {
                    for(i=0; i<MDMODEL_MAX; i++) {
                        if(--mdlSel == -1) {
                            mdlSel = MDMODEL_MAX-1;
                        }
                        attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                        if(!(attr & 1)) {
                            break;
                        }
                    }
                } else if(sys->pad.DStkDown[0] & 2) {
                    for(i=0; i<MDMODEL_MAX; i++) {
                        mdlSel = ++mdlSel % MDMODEL_MAX;
                        attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                        if(!(attr & 1)) {
                            break;
                        }
                    }
                }
                if(HuPadBtnDown[0] & 4) {
                    menuSel = ++menuSel % 3;
                }
                mdlInfoP = &mdlInfo[mdlSel];
                pos = model->posP[mdlSel];
                rot = model->rotP[mdlSel];
                scale = model->scaleP[mdlSel];
                attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                if(menuSel == 0) {
                    if(HuPadTrigL[0] <= 75) {
                        if(HuPadSubStkX[0] <= -29) {
                            pos->x -= 5;
                        } else if(HuPadSubStkX[0] >= 29) {
                            pos->x += 5;
                        }
                        if(HuPadStkY[0] <= -36) {
                            pos->y -= 5;
                        } else if(HuPadStkY[0] >= 36) {
                            pos->y += 5;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            pos->z += 5;
                        } else if(HuPadSubStkY[0] >= 29) {
                            pos->z -= 5;
                        }
                    } else if(HuPadBtn[0] & 0x40) {
                        if(HuPadSubStkX[0] <= -29) {
                            pos->x -= 0.5f;
                        } else if(HuPadSubStkX[0] >= 29) {
                            pos->x += 0.5f;
                        }
                        if(HuPadStkY[0] <= -36) {
                            pos->y -= 0.5f;
                        } else if(HuPadStkY[0] >= 36) {
                            pos->y += 0.5f;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            pos->z += 0.5f;
                        } else if(HuPadSubStkY[0] >= 29) {
                            pos->z -= 0.5f;
                        }
                    } else {
                        if(HuPadSubStkX[0] <= -29) {
                            pos->x -= 1.0f;
                        } else if(HuPadSubStkX[0] >= 29) {
                            pos->x += 1.0f;
                        }
                        if(HuPadStkY[0] <= -36) {
                            pos->y -= 1.0f;
                        } else if(HuPadStkY[0] >= 36) {
                            pos->y += 1.0f;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            pos->z += 1.0f;
                        } else if(HuPadSubStkY[0] >= 29) {
                            pos->z -= 1.0f;
                        }
                    }
                } else if(menuSel == 1) {
                    if(HuPadTrigL[0] <= 75) {
                        if(HuPadSubStkX[0] <= -29) {
                            rot->x -= 10;
                        } else if(HuPadSubStkX[0] >= 29) {
                            rot->x += 10;
                        }
                        if(HuPadStkY[0] <= -36) {
                            rot->y -= 10;
                        } else if(HuPadStkY[0] >= 36) {
                            rot->y += 10;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            rot->z += 10;
                        } else if(HuPadSubStkY[0] >= 29) {
                            rot->z -= 10;
                        }
                    } else if(HuPadBtn[0] & 0x40) {
                        if(HuPadSubStkX[0] <= -29) {
                            rot->x -= 1;
                        } else if(HuPadSubStkX[0] >= 29) {
                            rot->x += 1;
                        }
                        if(HuPadStkY[0] <= -36) {
                            rot->y -= 1;
                        } else if(HuPadStkY[0] >= 36) {
                            rot->y += 1;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            rot->z += 1;
                        } else if(HuPadSubStkY[0] >= 29) {
                            rot->z -= 1;
                        }
                    } else {
                        if(HuPadSubStkX[0] <= -29) {
                            rot->x -= 5;
                        } else if(HuPadSubStkX[0] >= 29) {
                            rot->x += 5;
                        }
                        if(HuPadStkY[0] <= -36) {
                            rot->y -= 5;
                        } else if(HuPadStkY[0] >= 36) {
                            rot->y += 5;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            rot->z += 5;
                        } else if(HuPadSubStkY[0] >= 29) {
                            rot->z -= 5;
                        }
                    }
                } else if(menuSel == 2) {
                    if(HuPadTrigL[0] <= 75) {
                        if(HuPadSubStkX[0] <= -29) {
                            scale->x -= 0.05f;
                            scale->y -= 0.05f;
                            scale->z -= 0.05f;
                        } else if(HuPadSubStkX[0] >= 29) {
                            scale->x += 0.05f;
                            scale->y += 0.05f;
                            scale->z += 0.05f;
                        }
                    } else if(HuPadBtn[0] & 0x40) {
                        if(HuPadSubStkX[0] <= -29) {
                            scale->x -= 0.01f;
                        } else if(HuPadSubStkX[0] >= 29) {
                            scale->x += 0.01f;
                        }
                        if(HuPadStkY[0] <= -36) {
                            scale->y -= 0.01f;
                        } else if(HuPadStkY[0] >= 36) {
                            scale->y += 0.01f;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            scale->z += 0.01f;
                        } else if(HuPadSubStkY[0] >= 29) {
                            scale->z -= 0.01f;
                        }
                    } else {
                        if(HuPadSubStkX[0] <= -29) {
                            scale->x -= 0.1f;
                        } else if(HuPadSubStkX[0] >= 29) {
                            scale->x += 0.1f;
                        }
                        if(HuPadStkY[0] <= -36) {
                            scale->y -= 0.1f;
                        } else if(HuPadStkY[0] >= 36) {
                            scale->y += 0.1f;
                        }
                        if(HuPadSubStkY[0] <= -29) {
                            scale->z += 0.1f;
                        } else if(HuPadSubStkY[0] >= 29) {
                            scale->z -= 0.1f;
                        }
                    }
                }
                HuSprPosSet(grpId, 0, 32, 0);
                HuSprPosSet(grpId, 1, -32, 0);
                sprRot += 2;
                MdMathAngleClamp(&sprRot);
                HuSprGrpZRotSet(grpId, sprRot);
                MdMathPoint3Dto2D(pos, mdlInfoP->cameraNo, &pos2D);
                HuSprGrpPosSet(grpId, pos2D.x, pos2D.y);
                if(attr & 1) {
                    HuSprAttrSet(grpId, 0, HUSPR_ATTR_ADDCOL);
                    HuSprAttrSet(grpId, 1, HUSPR_ATTR_ADDCOL);
                    HuSprGrpTPLvlSet(grpId, 0.4f);
                } else {
                    HuSprAttrReset(grpId, 0, HUSPR_ATTR_ADDCOL);
                    HuSprAttrReset(grpId, 1, HUSPR_ATTR_ADDCOL);
                    HuSprGrpTPLvlSet(grpId, 1.0f);
                }
                MdDebugFontPrint("POS-ADJUST-MODE(%2d / %2d) -> %s", mdlSel, MDMODEL_MAX, mdlInfoP->name);
                if(ctrl->sel == 0) {
                    if(menuSel == 0) {
                        MdDebugFontPrint("*  POS(%.1f / %.1f / %.1f)", pos->x, pos->y, pos->z);
                    } else {
                        MdDebugFontPrint("   POS(%.1f / %.1f / %.1f)", pos->x, pos->y, pos->z);
                    }
                    if(menuSel == 1) {
                        MdDebugFontPrint("*  ROT(%.1f / %.1f / %.1f)", rot->x, rot->y, rot->z);
                    } else {
                        MdDebugFontPrint("   ROT(%.1f / %.1f / %.1f)", rot->x, rot->y, rot->z);
                    }
                    if(menuSel == 2) {
                        MdDebugFontPrint("*SCALE(%.2f / %.2f / %.2f)", scale->x, scale->y, scale->z);
                    } else {
                        MdDebugFontPrint(" SCALE(%.2f / %.2f / %.2f)", scale->x, scale->y, scale->z);
                    }
                }
                sprTmp = sys->sprite;
                for(j=0, k=0; k<4; k++) {
                    MdMathModel3Dto2D(sys->unk24B[k]+MDMDL_TOUEI, 2, &markPos);
                    markPos.x += lbl_1_data_178[13].x;
                    markPos.y += lbl_1_data_178[13].y;
                    if(sys->unk24F[k] == 2) {
                        p = MdSpritePosGet(3, k);
                        p->x = markPos.x;
                        p->y = markPos.y;
                    } else {
                        p = MdSpritePosGet(4, j);
                        p->x = markPos.x;
                        p->y = markPos.y;
                        j++;
                    }
                }
                fn_1_18C68(sys, 1);
                HuPrcVSleep();
            }
        }
    }
}

static NELEFFECT *ParticleDotCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    NELEFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(NELEFFECT), HU_MEMNUM_OVL);
    
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot1);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[1] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot2);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDANGLE|HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED90|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, (s32)frandmod(40)+70, 0, (s32)frandmod(80)-40);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[2] = parManId = Hu3DParManCreate(animP, 100, &ParticleDot3);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleDotPosSet(NELEFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[1], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[1], 2);
    Hu3DParManAttrReset(effectP->parManId[1], HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParManPosSet(effectP->parManId[2], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[2], 5);
    Hu3DParManAttrReset(effectP->parManId[2], HU3D_PARMAN_ATTR_TIMEUP);
}

static void ParticleDotKill(NELEFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
    Hu3DParManKill(effectP->parManId[1]);
    Hu3DParManKill(effectP->parManId[2]);
}

static NELEFFECT *ParticleGlowCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    NELEFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(NELEFFECT), HU_MEMNUM_OVL);
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &ParticleGlow);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleGlowPosSet(NELEFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
}

static void ParticleGlowKill(NELEFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
}

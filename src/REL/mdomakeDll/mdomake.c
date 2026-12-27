#define HU_ORIG_frandmod_noproto // the original calls frandmod() with an implicit int return
#ifdef TARGET_PC
#include "port/touch_ui.h"
#endif
#include "REL/mdomakeDll.h"

#include "game/wipe.h"
#include "game/thpmain.h"
#include "game/mgdata.h"
#include "game/charman.h"
#include "game/armem.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/frand.h"
#include "datadir_enum.h"
// The original sees no prototype for Hu3D2Dto3D (implicit int return, no argument conversion).
#define Hu3D2Dto3D Hu3D2Dto3D__proto
#define Hu3D3Dto2D Hu3D3Dto2D__proto
#include "game/hsfex.h"
#undef Hu3D2Dto3D
#undef Hu3D3Dto2D
int Hu3D2Dto3D();
int Hu3D3Dto2D();

// Bonus mode: movie viewer (mdomake)

static void LoadProc(void);
void ObjectSetup(void);
static void fn_1_938(void);
static void fn_1_1078(void);
static void fn_1_1314(void);
static void fn_1_1358(void);
static void fn_1_1700(void);
static void fn_1_192C(void);
static BOOL fn_1_28BC(int param);
static BOOL fn_1_2A78(int param);
static BOOL fn_1_2BF8(int param);
static BOOL fn_1_34F0(int param);
static BOOL fn_1_3C24(int param);
static BOOL fn_1_4F34(int param);
static BOOL fn_1_54F0(int param);
static void fn_1_5778(int a, int b);
static void fn_1_5868(int no);
static int fn_1_5988(int a, int b);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// file data
static HU3DPARMANPARAM param1_270 = {
    30,
    0,
    50.0f,
    10.0f,
    180.0f,
    { 0.0f, -0.05f, 0.0f },
    20.0f,
    0.8f,
    10.0f,
    1.0f,
    2,
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x40, 0xFF },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0xFF, 0x80, 0x80, 0 },
        { 0xFF, 0x40, 0x20, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
    },
};
static HU3DPARMANPARAM param2_271 = {
    40,
    0,
    50.0f,
    0.0f,
    90.0f,
    { 0.0f, -0.05f, 0.0f },
    35.0f,
    0.88f,
    25.0f,
    0.99f,
    1,
    { { 0xFF, 0xFF, 0xFF, 0xFF }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0xFF, 0x80, 0x80, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
static HU3DPARMANPARAM param3_272 = {
    30,
    0,
    30.0f,
    60.0f,
    180.0f,
    { 0.0f, 0.0f, 0.0f },
    0.2f,
    1.0f,
    100.0f,
    1.0f,
    2,
    { { 0xFF, 0xFF, 0xFF, 0x20 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0x40, 0x20, 0x20, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
static HU3DPARMANPARAM param_290 = {
    50,
    0,
    2.0f,
    30.0f,
    180.0f,
    { 0.0f, -0.2f, 0.0f },
    1.0f,
    0.8f,
    30.0f,
    0.95f,
    3,
    {
        { 0x80, 0xC0, 0xFF, 0xFF },
        { 0xFF, 0xFF, 0x40, 0xFF },
        { 0xFF, 0x60, 0x80, 0xFF },
        { 0, 0, 0, 0 },
    },
    {
        { 0x80, 0xC0, 0xFF, 0 },
        { 0xFF, 0x40, 0x20, 0 },
        { 0x80, 0x10, 0x10, 0 },
        { 0, 0, 0, 0 },
    },
};

typedef struct MdOmakeEffect_s {
    int parManId[3];
} MDOMAKE_EFFECT;

// Cap model (movie screen) state
typedef struct MdOmakeCap_s {
    s16 mode; //0x00
    s16 wait; //0x02
    float time[2]; //0x04
    float t[2]; //0x0C
    float radius; //0x14
    float ang; //0x18
    float angBase; //0x1C
    float radiusY; //0x20
    float angY; //0x24
    float angYBase; //0x28
    float scale; //0x2C
    HuVecF startPos; //0x30
    HuVecF center; //0x3C
} MDOMAKE_CAP;

typedef struct MdOmakeCamParam_s {
    MDCAMERA_PARAM start;
    MDCAMERA_PARAM end;
    int oscType; //0x30
    float time; //0x34
} MDOMAKE_CAMPARAM;

// Effects are inlined by the compiler (emitted last in the original).
static MDOMAKE_EFFECT *ParticleDotCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    MDOMAKE_EFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDOMAKE_EFFECT), HU_MEMNUM_OVL);
    parManId = Hu3DParManCreate(animP, 100, &param1_270);
    effectP->parManId[0] = parManId;
    Hu3DParManAttrSet(parManId, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    parManId = Hu3DParManCreate(animP, 100, &param2_271);
    effectP->parManId[1] = parManId;
    Hu3DParManAttrSet(parManId, 0x163);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManRotSet(parManId, frandmod(40)+70, 0, frandmod(80)-40);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    parManId = Hu3DParManCreate(animP, 100, &param3_272);
    effectP->parManId[2] = parManId;
    Hu3DParManAttrSet(parManId, 0x21);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManRotSet(parManId, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleDotPosSet(MDOMAKE_EFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], 1);
    Hu3DParManPosSet(effectP->parManId[1], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[1], 2);
    Hu3DParManAttrReset(effectP->parManId[1], 1);
    Hu3DParManPosSet(effectP->parManId[2], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[2], 5);
    Hu3DParManAttrReset(effectP->parManId[2], 1);
}

static void ParticleDotKill(MDOMAKE_EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
    Hu3DParManKill(effectP->parManId[1]);
    Hu3DParManKill(effectP->parManId[2]);
}

static MDOMAKE_EFFECT *ParticleGlowCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    HU3DPARMANID parManId;
    MDOMAKE_EFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDOMAKE_EFFECT), HU_MEMNUM_OVL);
    parManId = Hu3DParManCreate(animP, 100, &param_290);
    effectP->parManId[0] = parManId;
    Hu3DParManAttrSet(parManId, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), 1);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleGlowPosSet(MDOMAKE_EFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], 1);
}

static void ParticleGlowKill(MDOMAKE_EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
}

static int lbl_1_bss_20;
static HuVecF lbl_1_bss_24[2];
static HuVecF lbl_1_bss_3C[2];
static HuVecF lbl_1_bss_54[2];
static s16 lbl_1_bss_6C;
static HuVecF lbl_1_bss_70[3];
static HuVecF lbl_1_bss_94;
static MDOMAKE_CAP lbl_1_bss_A0[3];
static int lbl_1_bss_178;
static float lbl_1_bss_17C;
static float lbl_1_bss_180;
static float lbl_1_bss_184;
static int lbl_1_bss_188;
static HuVecF lbl_1_bss_18C[4];
static float lbl_1_bss_1BC;
static float lbl_1_bss_1C0;
static float lbl_1_bss_1C4;
static float lbl_1_bss_1C8;
static HuVecF lbl_1_bss_1CC[2];
static HuVecF lbl_1_bss_1E4[2];
static MDOMAKE_EFFECT *lbl_1_bss_1FC;

char *lbl_1_data_144 = "26";
OMOVL lbl_1_data_148[3] = { DLL_mdcarddll, DLL_mdbeachdll, DLL_mdbeachdll };
unsigned int lbl_1_data_154[3] = { DATA_mdcard, DATA_mdbeach, DATA_mdbeach };
char *lbl_1_data_198[3] = { "movie/ys_cp_0.thp", "movie/ys578_0.thp", "movie/ys580_0.thp" };

MD_FUNC MdFlowTbl[2] = { fn_1_1700, fn_1_192C };
MD_PROC MdProcTbl[7] = { fn_1_28BC, fn_1_2A78, fn_1_2BF8, fn_1_34F0, fn_1_3C24, fn_1_4F34, fn_1_54F0 };

SYS sysWork;
SYS *sys;
SYS *sysP;

static s16 lbl_1_data_314[4];
static MDOMAKE_CAMPARAM lbl_1_data_31C[1];
static float lbl_1_data_354[3];
static float lbl_1_data_360[3];
static HuVecF lbl_1_data_36C[3];
static s16 lbl_1_data_390[4];
static float lbl_1_data_398[3];
static float lbl_1_data_3A4[3];
static HuVecF lbl_1_data_3B0[2];

int _prolog(void) {
    const VoidFunc *ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc *dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    sys = &sysWork;
    sysP = sys;
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->flowTime = 0;
    sys->flowMode = 0;
    sys->ovlCallMode = MD_OVLCALL_RETURN;
    sys->nextDll = DLL_selmenuDLL;
    sys->exitF = FALSE;
    sys->skipWipeF = FALSE;
    sys->objman = omInitObjMan(512, 8192);
    sys->ovlHis = omOvlHisGet(0);
    sys->evtNo = sys->ovlHis->evtno;
    if(sys->evtNo == 2) {
        HuARDirFree(DATA_m433);
    } else if(sys->evtNo == 3) {
        HuARDirFree(DATA_m580);
    }
    CharDataClose(-1);
    omGameSysInit(sys->objman);
    sys->obj[MDOMAKE_OBJ_DEBUGFONT] = omAddObj(sys->objman, 100, 0, 0, MdObjDebugFontCreate);
    sys->obj[MDOMAKE_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDOMAKE_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDOMAKE_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDOMAKE_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDOMAKE_OBJ_PAD] = omAddObj(sys->objman, 101, 0, 0, MdObjPadMain);
    sys->obj[MDOMAKE_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDOMAKE_OBJ_PAD]->data) {
        OSReport("sys->obj[MDOMAKE_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDOMAKE_OBJ_PAD]->data;
    sys->obj[MDOMAKE_OBJ_CAMERA] = omAddObj(sys->objman, 102, 0, 0, MdObjCameraCreate);
    sys->obj[MDOMAKE_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDOMAKE_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDOMAKE_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDOMAKE_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDOMAKE_OBJ_LIGHT] = omAddObj(sys->objman, 103, 0, 0, MdObjLightCreate);
    sys->obj[MDOMAKE_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDOMAKE_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDOMAKE_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDOMAKE_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if(!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if(!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    sys->star = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDOMAKE_STAR), HU_MEMNUM_OVL);
    if(!sys->star) {
        OSReport("sys->star = NULL...\n");
    }
    sys->mess = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
    if(!sys->mess) {
        OSReport("sys->mess = NULL...\n");
    }
    MdMessCreate(sys->mess);
    MdMathStdCurveInit();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(FALSE);
    while(1) {
        if(sys->debugFont->createF == TRUE && sys->camera->createF == TRUE && sys->light->createF == TRUE) {
            break;
        }
        HuPrcVSleep();
    }
    sys->mainProc = HuPrcChildCreate(MdMain, 104, 12288, 0, sys->objman);
}

void MdMain(void)
{
    MdInit();
    while(!omSysExitReq && !sys->exitF) {
        MdFlowTbl[sys->flowMode]();
        if(++sys->flowTime > 36000) {
            sys->flowTime = 0;
        }
        HuPrcVSleep();
    }
    MdClose();
}

static void LoadProc(void)
{
    OSTick tick;

    while(1) {
        switch(sys->loadState) {
            case 0:
                break;

            case 1:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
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

// Star process
static void fn_1_938(void)
{
    MDMODEL_WORK *model;
    MDOMAKE_STAR *star;
    int i;
    HuVecF *posP;
    MDCAMERA_WORK *camera;
    MDMESS_WORK *mess;
    HuVecF *rotP;
    HuVecF *scaleP;

    model = sys->model;
    camera = sys->camera;
    mess = sys->mess;
    star = sys->star;
    posP = model->posP[MDMODEL_STAR];
    rotP = model->rotP[MDMODEL_STAR];
    scaleP = model->scaleP[MDMODEL_STAR];
    star->mode = 0;
    star->motNext = 1;
    lbl_1_bss_1E4[0].x = 288.0f;
    lbl_1_bss_1E4[0].y = 240.0f;
    lbl_1_bss_1E4[0].z = 750.0f;
    Hu3D2Dto3D(&lbl_1_bss_1E4[0], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_1CC[0]);
    *posP = lbl_1_bss_1CC[0];
    while(1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        star = sys->star;
        posP = model->posP[MDMODEL_STAR];
        rotP = model->rotP[MDMODEL_STAR];
        scaleP = model->scaleP[MDMODEL_STAR];
    switch(star->mode) {
            case 0:
                break;

            case 1:
                lbl_1_bss_1C8 = 0;
                lbl_1_bss_1C4 = 0;
                lbl_1_bss_1C0 = 0;
                lbl_1_bss_1BC = 0;
                lbl_1_bss_1E4[0].x = 288.0f;
                lbl_1_bss_1E4[0].y = 240.0f;
                lbl_1_bss_1E4[0].z = 750.0f;
                lbl_1_bss_1E4[1].x = 64.0f;
                lbl_1_bss_1E4[1].y = 300.0f;
                lbl_1_bss_1E4[1].z = 1000.0f;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_1E4[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_1CC[i]);
                }
                star->mode = 2;
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_1C8, &lbl_1_bss_1C0, 30.0f);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_1C4, &lbl_1_bss_1BC, 30.0f);
                MdMathLerp(&posP->x, lbl_1_bss_1CC[0].x, lbl_1_bss_1CC[1].x, lbl_1_bss_1C0);
                MdMathLerp(&posP->y, lbl_1_bss_1CC[0].y, lbl_1_bss_1CC[1].y, lbl_1_bss_1C0);
                MdMathLerpOfs(&posP->z, lbl_1_bss_1CC[0].z, lbl_1_bss_1CC[1].z, lbl_1_bss_1C0, -1.0f*lbl_1_bss_1BC);
                if(lbl_1_bss_1C8 >= 1.0f) {
                    star->mode = 3;
                }
                break;

            case 4:
                lbl_1_bss_1E4[1].x = 64.0f;
                lbl_1_bss_1E4[1].y = 300.0f;
                lbl_1_bss_1E4[1].z = 1000.0f;
                Hu3D2Dto3D(&lbl_1_bss_1E4[1], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_1CC[1]);
                *posP = lbl_1_bss_1CC[1];
                star->mode = 3;
                break;

            case 5:
                lbl_1_bss_1C8 = 0;
                lbl_1_bss_1C4 = 0;
                lbl_1_bss_1C0 = 0;
                lbl_1_bss_1BC = 0;
                lbl_1_bss_1E4[0].x = 64.0f;
                lbl_1_bss_1E4[0].y = 320.0f;
                lbl_1_bss_1E4[0].z = 1000.0f;
                lbl_1_bss_1E4[1].x = 288.0f;
                lbl_1_bss_1E4[1].y = 240.0f;
                lbl_1_bss_1E4[1].z = 1000.0f;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_1E4[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_1CC[i]);
                }
                star->mode = 6;
                break;

            case 6:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_1C8, &lbl_1_bss_1C0, 30.0f);
                MdMathLerp(&posP->x, lbl_1_bss_1CC[0].x, lbl_1_bss_1CC[1].x, lbl_1_bss_1C0);
                MdMathLerp(&posP->y, lbl_1_bss_1CC[0].y, lbl_1_bss_1CC[1].y, lbl_1_bss_1C0);
                MdMathLerp(&posP->z, lbl_1_bss_1CC[0].z, lbl_1_bss_1CC[1].z, lbl_1_bss_1C0);
                if(lbl_1_bss_1C8 >= 1.0f) {
                    star->mode = 7;
                }
                break;

            case 7:
            case 8:
                break;
        }
        switch(star->motNext) {
            case 0:
                break;

            case 1:
                Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSet(model->mdlId[MDMODEL_STAR], model->motId[MDMODEL_MOT_STAR_0]);
                star->motNext = 0;
                break;

            case 2:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[MDMODEL_MOT_STAR_1], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;

            case 3:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[MDMODEL_MOT_STAR_0], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;
        }
        if(star->mode != 8) {
            fn_1_5778(0, 1);
        }
        HuPrcVSleep();
    }
}

// Movie process
static void fn_1_1078(void)
{
    MDMODEL_WORK *model = sys->model;
    MGDATA *mgData;

    sys->movieState = 0;
    while(1) {
        model = sys->model;
        switch(sys->movieState) {
            case 0:
                break;

            case 1:
                if(sys->movieSel == 0) {
                    HuTHPSprCreateVol(lbl_1_data_198[0], 1, 100, 0.0f);
                } else {
                    mgData = &mgDataTbl[lbl_1_data_314[sys->movieSel]];
                    HuTHPSprCreateVol(mgData->movie[0], 1, 100, 0.0f);
                }
                while(HuTHPStartCheck()) {
                    HuPrcVSleep();
                }
                Hu3DModelMatHookSet(model->mdlId[MDMODEL_CAP_CARD+sys->movieSel], HuTHPMatHook);
                sys->movieState = 0;
                break;

            case 2:
                HuTHPClose();
                while(HuTHPProcCheck()) {
                    HuPrcVSleep();
                }
                Hu3DModelMatHookSet(model->mdlId[MDMODEL_CAP_CARD+sys->movieSelPrev], NULL);
                if(sys->movieSel == 0) {
                    HuTHPSprCreateVol(lbl_1_data_198[0], 1, 100, 0.0f);
                } else {
                    mgData = &mgDataTbl[lbl_1_data_314[sys->movieSel]];
                    HuTHPSprCreateVol(mgData->movie[0], 1, 100, 0.0f);
                }
                while(HuTHPStartCheck()) {
                    HuPrcVSleep();
                }
                Hu3DModelMatHookSet(model->mdlId[MDMODEL_CAP_CARD+sys->movieSel], HuTHPMatHook);
                sys->movieState = 0;
                break;
        }
        HuPrcVSleep();
    }
}

static void fn_1_1314(void)
{
    MDMESS_WORK *mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, 0);
        HuPrcVSleep();
    }
}

static void fn_1_1358(void)
{
    MDMESS_WORK *mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, 1);
        HuPrcVSleep();
    }
}

void MdInit(void)
{
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdModelCreate(sys->model, sys->camera);
    HuPrcVSleep();
    HuDataDirClose(DATA_mdomake);
    HuPrcVSleep();
    MdToueiMdlInit();
    sys->starProc = HuPrcChildCreate(fn_1_938, 106, 12288, 0, sys->objman);
    sys->movieProc = HuPrcChildCreate(fn_1_1078, 107, 4096, 0, sys->objman);
    sys->mainWinProc = HuPrcChildCreate(fn_1_1314, 108, 4096, 0, sys->objman);
    sys->textWinProc = HuPrcChildCreate(fn_1_1358, 109, 4096, 0, sys->objman);
    sys->loadState = 0;
    sys->loadAsyncStat = 0;
    sys->loadDir = DATA_mdsel;
    sys->loadProc = HuPrcChildCreate(LoadProc, 105, 12288, 0, sys->objman);
    HuPrcVSleep();
}

void MdClose(void)
{
    if(!sys->skipWipeF) {
        WipeCreate(2, 0, 60);
        while(WipeCheckEnd()) {
            HuPrcVSleep();
        }
    }
    HuTHPClose();
    while(HuTHPProcCheck()) {
        HuPrcVSleep();
    }
    HuAudAllStop();
    MdMessKill(sys->mess);
    if(sys->ovlCallMode == 0) {
        omOvlGotoEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == 1) {
        omOvlCallEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == 2) {
        omOvlReturnEx(1, 1);
    } else if(sys->ovlCallMode == 3) {
        omOvlCallEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == 4) {
        omOvlCallEx(sys->nextDll, TRUE, 1, 0);
    }
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

// Flow mode 0: init
static void fn_1_1700(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int i;

    MdSpriteDispSet(sprite, 0, FALSE);
    MdSpriteDispSet(sprite, 1, FALSE);
    MdSpriteDispSet(sprite, 2, FALSE);
    MdSpriteDispSet(sprite, 3, FALSE);
    Hu3DModelDispOn(model->mdlId[MDMODEL_STAR]);
    Hu3DModelDispOn(model->mdlId[MDMODEL_STAGE]);
    for(i=0; i<3; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_CAP_CARD+i]);
    }
    Hu3DModelDispOn(model->mdlId[MDMODEL_FONTBGFILTER]);
    lbl_1_bss_1FC = ParticleGlowCreate(sprite->animP[4], 0, camera->camera[MDCAMERA_MAIN].bit);
    MdProcCall(0, 0);
    HuPrcVSleep();
    if(sys->evtNo == 0) {
        sys->subMode = 0;
    } else {
        sys->subMode = 10;
    }
    sys->flowMode = 1;
}


// Flow mode 1: main
static void fn_1_192C(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MDOMAKE_STAR *star = sys->star;
    int choice;

    switch(sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->movieSel = 0;
            sys->movieState = 1;
            sys->subMode = 1;
            break;

        case 1:
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 0, 30);
            fn_1_5868(0);
            while(WipeCheckEnd()) {
                HuPrcVSleep();
            }
            MdProcWait(6, 0);
            MdProcCall(0, 0);
            MdProcWait(3, 0);
            MdProcCall(0, 0);
            star->motNext = 2;
            MdMessWinOpen(mess, 0, 1, 0, 0, 0, 32, 372, 512, 64, 0);
            MdMessWinOpen(mess, 0, 1, 0, 0, 0, 56, 376, 464, 64, 0);
            MdMessWinOpen(mess, 1, 1, 0, 0, 1, 64, 340, 448, 32, 0);
            MdMessWinSpeedSet(mess, 1, 0);
            MdMessWinAttrSet(mess, 0, 0x800);
            MdMessWinAttrSet(mess, 1, 0x800);
            MdMessWinPad1Set(mess, 0);
            MdMessWinMesSet(mess, 0, FALSE, 0x160000, MDMESS_WIN_LIST_END);
            fn_1_5868(7);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            MdMessWinHomeClear(mess, 0);
            MdProcWait(6, 1);
            MdProcCall(0, 0);
            star->mode = 1;
            star->motNext = 3;
            while(star->mode != 3) {
                HuPrcVSleep();
            }
            MdProcWait(4, 0);
            MdProcCall(0, 0);
            star->motNext = 3;
            MdMessWinMesSet(mess, 0, FALSE, 0x160003+sys->movieSel, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 1, FALSE, 0x20004, MDMESS_WIN_LIST_END);
            MdProcWait(2, 0);
            MdProcCall(0, 0);
            sys->subMode = 2;
            break;

        case 2:
#ifdef TARGET_PC
            {
                extern void host_test_note(const char *key, int val);   /* test scripts: the bonus list reads input */
                host_test_note("omake", sys->movieSel);
            }
#endif
#ifdef TARGET_PC
            {   /* Vita port: tap a bubble; here left is the next one */
                HuVecF *capPos[3];
                int i;
                for(i=0; i<3; i++) {
                    capPos[i] = sys->model->posP[MDMODEL_CAP_CARD+2-i];
                }
                PortTouchPick3D(PORT_TOUCH_ID_LIST, 2-sys->movieSel, capPos, 3, -3, 0, 80, 80, sys->camera->camera[MDCAMERA_MAIN].bit, PORT_TOUCH_CONFIRM);
            }
#endif
            if((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                sys->movieSelPrev = sys->movieSel;
                if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    if(--sys->movieSel == -1) {
                        sys->movieSel = 2;
                    }
                    sys->cursorDir = 0;
                } else if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    sys->movieSel = ++sys->movieSel % 3;
                    sys->cursorDir = 1;
                }
                fn_1_5868(2);
                MdMessWinMesSet(mess, 0, FALSE, 0x160003+sys->movieSel, MDMESS_WIN_LIST_END);
                sys->movieState = 2;
                MdProcWait(4, 1);
                MdProcCall(0, 0);
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_5868(4);
                MdMessWinMesSet(mess, 0, TRUE, 0x160002, MDMESS_WIN_LIST_END);
                MdMessWinHomeClear(mess, 1);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, 0);
                {
                    if(choice == -1 || choice == 1) {
                        MdMessWinMesSet(mess, 0, FALSE, 0x160003+sys->movieSel, MDMESS_WIN_LIST_END);
                        MdMessWinMesSet(mess, 1, FALSE, 0x20004, MDMESS_WIN_LIST_END);
                    } else if(choice == 0) {
                        sys->loadState = 1;
                        sys->loadDir = DATA_mdsel;
                        star->motNext = 3;
                        MdMessWinHomeClear(mess, 0);
                        MdProcWait(2, 1);
                        MdProcCall(0, 0);
                        MdProcWait(3, 1);
                        MdProcCall(0, 0);
                        WipeColorSet(255, 255, 255);
                        WipeCreate(2, 0, 30);
                        fn_1_5868(1);
                        while(WipeCheckEnd()) {
                            HuPrcVSleep();
                        }
                        while(sys->loadState == 1) {
                            HuPrcVSleep();
                        }
                        omOvlHisChg(0, sys->ovlHis->ovl, 0,sys->ovlHis->stat);
                        sys->ovlCallMode = MD_OVLCALL_RETURN;
                        sys->nextDll = DLL_mdseldll;
                        sys->skipWipeF = TRUE;
                        sys->exitF = TRUE;
                    }
                }
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_5868(3);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 0, FALSE, 0x160006+sys->movieSel, MDMESS_WIN_LIST_END);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                sys->loadState = 1;
                sys->loadDir = lbl_1_data_154[sys->movieSel];
                MdProcWait(2, 1);
                MdProcCall(0, 0);
                MdProcWait(4, 2);
                MdProcCall(0, 0);
                MdProcWait(5, 0);
                WipeColorSet(255, 255, 255);
                WipeCreate(2, 0, 60);
                fn_1_5868(1);
                HuPrcVSleep();
                while(WipeCheckEnd()) {
                    MdProcCall(5, 0);
                    HuPrcVSleep();
                }
                while(sys->loadState == 1) {
                    HuPrcVSleep();
                }
                if(sys->movieSel == 0) {
                    omOvlHisChg(0, sys->ovlHis->ovl, 1,sys->ovlHis->stat);
                    sys->ovlCallMode = 1;
                } else if(sys->movieSel == 1) {
                    omOvlHisChg(0, sys->ovlHis->ovl, 2,sys->ovlHis->stat);
                    sys->ovlCallMode = 3;
                } else if(sys->movieSel == 2) {
                    omOvlHisChg(0, sys->ovlHis->ovl, 3,sys->ovlHis->stat);
                    sys->ovlCallMode = 4;
                }
                sys->nextDll = lbl_1_data_148[sys->movieSel];
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;

        case 10:
            MdProcCall(0, 0);
            sys->movieSel = 0;
            star->mode = 4;
            while(star->mode != 3) {
                HuPrcVSleep();
            }
            MdProcWait(4, 3);
            MdProcCall(0, 0);
            sys->movieState = 1;
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 0, 30);
            fn_1_5868(0);
            while(WipeCheckEnd()) {
                HuPrcVSleep();
            }
            MdProcWait(3, 0);
            MdProcCall(0, 0);
            MdMessWinOpen(mess, 0, 1, 0, 0, 0, 32, 372, 512, 64, 0);
            MdMessWinOpen(mess, 0, 1, 0, 0, 0, 56, 376, 464, 64, 0);
            MdMessWinOpen(mess, 1, 1, 0, 0, 1, 64, 340, 448, 32, 0);
            MdMessWinSpeedSet(mess, 1, 0);
            MdMessWinAttrSet(mess, 0, 0x800);
            MdMessWinAttrSet(mess, 1, 0x800);
            MdMessWinPad1Set(mess, 0);
            star->motNext = 3;
            MdMessWinMesSet(mess, 0, FALSE, 0x160003+sys->movieSel, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 1, FALSE, 0x20004, MDMESS_WIN_LIST_END);
            MdProcWait(2, 0);
            MdProcCall(0, 0);
            sys->subMode = 2;
            break;
    }
}

static BOOL fn_1_28BC(int param)
{
    sys->procInit[0] = 0;
    sys->procInit[1] = 0;
    sys->procInit[2] = 0;
    sys->procInit[3] = 0;
    sys->procInit[4] = 0;
    sys->procTime[0] = 0;
    sys->procTime[1] = 0;
    sys->procTime[2] = 0;
    sys->procTime[3] = 0;
    sys->procTime[4] = 0;
    sys->procTime[5] = 0;
    sys->procT[0] = 0;
    sys->procT[1] = 0;
    sys->procT[2] = 0;
    sys->procT[3] = 0;
    sys->procT[4] = 0;
    sys->procT[5] = 0;
    return FALSE;
}

// Camera move
static BOOL fn_1_2A78(int param)
{
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[MDCAMERA_BG];
    MDOMAKE_CAMPARAM *info = &lbl_1_data_31C[param];
    MdMathOscillate(info->oscType, &sys->procTime[4], &sys->procT[4], info->time);
    MdMathLerp(&camera->hvr.x, info->start.hvr.x, info->end.hvr.x, sys->procT[4]);
    MdMathLerp(&camera->hvr.y, info->start.hvr.y, info->end.hvr.y, sys->procT[4]);
    MdMathLerp(&camera->hvr.z, info->start.hvr.z, info->end.hvr.z, sys->procT[4]);
    MdMathLerp(&camera->center.x, info->start.center.x, info->end.center.x, sys->procT[4]);
    MdMathLerp(&camera->center.y, info->start.center.y, info->end.center.y, sys->procT[4]);
    MdMathLerp(&camera->center.z, info->start.center.z, info->end.center.z, sys->procT[4]);
    if(sys->procTime[0] >= 1.0f) {
        return TRUE;
    }
    return FALSE;
}

// Window frame cursors
static BOOL fn_1_2BF8(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_CURSOR_UDLR];
    HuVec2f *posP;
    HuVec2f *scaleP;

    if(sys->procInit[2] == 0) {
        lbl_1_bss_18C[0].x = -64;
        lbl_1_bss_18C[0].y = 208;
        lbl_1_bss_18C[0].z = 0;
        lbl_1_bss_18C[1].x = 144;
        lbl_1_bss_18C[1].y = 208;
        lbl_1_bss_18C[1].z = 0;
        lbl_1_bss_18C[2].x = 640;
        lbl_1_bss_18C[2].y = 208;
        lbl_1_bss_18C[2].z = 0;
        lbl_1_bss_18C[3].x = 432;
        lbl_1_bss_18C[3].y = 208;
        lbl_1_bss_18C[3].z = 0;
        if(param == 0) {
            HuSprGrpPosSet(grpId, 0, 0);
            posP = MdSpritePosGet(sprite, 2, 0);
            posP->x = lbl_1_bss_18C[0].x;
            posP->y = lbl_1_bss_18C[0].y;
            HuSprDispOn(grpId, 0);
            posP = MdSpritePosGet(sprite, 2, 1);
            posP->x = lbl_1_bss_18C[2].x;
            posP->y = lbl_1_bss_18C[2].y;
            HuSprDispOn(grpId, 1);
        } else if(param == 2) {
            posP = MdSpritePosGet(sprite, 2, 4);
            posP->x = lbl_1_bss_18C[1].x;
            posP->y = lbl_1_bss_18C[1].y;
            HuSprTPLvlSet(grpId, 4, 0);
            HuSprDispOn(grpId, 4);
        } else if(param == 3) {
            posP = MdSpritePosGet(sprite, 2, 5);
            posP->x = lbl_1_bss_18C[3].x;
            posP->y = lbl_1_bss_18C[3].y;
            HuSprTPLvlSet(grpId, 5, 0);
            HuSprDispOn(grpId, 5);
        }
        sys->procInit[2] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 15);
        posP = MdSpritePosGet(sprite, 2, 0);
        MdMathLerp(&posP->x, lbl_1_bss_18C[0].x, lbl_1_bss_18C[1].x, sys->procT[4]);
        posP = MdSpritePosGet(sprite, 2, 1);
        MdMathLerp(&posP->x, lbl_1_bss_18C[2].x, lbl_1_bss_18C[3].x, sys->procT[4]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 15);
        posP = MdSpritePosGet(sprite, 2, 0);
        MdMathLerp(&posP->x, lbl_1_bss_18C[1].x, lbl_1_bss_18C[0].x, sys->procT[4]);
        posP = MdSpritePosGet(sprite, 2, 1);
        MdMathLerp(&posP->x, lbl_1_bss_18C[3].x, lbl_1_bss_18C[2].x, sys->procT[4]);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_180, &sys->procTime[4], &sys->procT[4], 20);
        posP = MdSpritePosGet(sprite, 2, 0);
        scaleP = MdSpriteScaleGet(sprite, 2, 0);
        MdMathLerp(&posP->x, lbl_1_bss_18C[1].x, lbl_1_bss_18C[1].x-24.0f, sys->procT[4]);
        MdMathLerp(&scaleP->x, 1.0f, 1.5f, sys->procT[4]);
        MdMathLerp(&scaleP->y, 1.0f, 1.5f, sys->procT[4]);
        posP = MdSpritePosGet(sprite, 2, 4);
        scaleP = MdSpriteScaleGet(sprite, 2, 4);
        MdMathLerp(&posP->x, lbl_1_bss_18C[1].x, lbl_1_bss_18C[1].x-24.0f, sys->procT[4]);
        MdMathLerp(&scaleP->x, 1.0f, 1.5f, sys->procT[4]);
        MdMathLerp(&scaleP->y, 1.0f, 1.5f, sys->procT[4]);
        HuSprTPLvlSet(grpId, 4, sys->procT[4]);
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_180, &sys->procTime[4], &sys->procT[4], 20);
        posP = MdSpritePosGet(sprite, 2, 1);
        scaleP = MdSpriteScaleGet(sprite, 2, 1);
        MdMathLerp(&posP->x, lbl_1_bss_18C[3].x, 24.0f+lbl_1_bss_18C[3].x, sys->procT[4]);
        MdMathLerp(&scaleP->x, 1.0f, 1.5f, sys->procT[4]);
        MdMathLerp(&scaleP->y, 1.0f, 1.5f, sys->procT[4]);
        posP = MdSpritePosGet(sprite, 2, 5);
        scaleP = MdSpriteScaleGet(sprite, 2, 5);
        MdMathLerp(&posP->x, lbl_1_bss_18C[3].x, 24.0f+lbl_1_bss_18C[3].x, sys->procT[4]);
        MdMathLerp(&scaleP->x, 1.0f, 1.5f, sys->procT[4]);
        MdMathLerp(&scaleP->y, 1.0f, 1.5f, sys->procT[4]);
        HuSprTPLvlSet(grpId, 5, sys->procT[4]);
    }
    if(sys->procTime[4] >= 1.0f) {
        if(param == 1) {
            MdSpriteDispSet(sprite, 2, FALSE);
        } else if(param == 2) {
            HuSprDispOff(grpId, 4);
        } else if(param == 3) {
            HuSprDispOff(grpId, 5);
        }
        return TRUE;
    }
    return FALSE;
}

// Window frame
static BOOL fn_1_34F0(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_WIN];
    HuVec2f *pos0 = MdSpritePosGet(sprite, 0, 0);
    HuVec2f *pos1 = MdSpritePosGet(sprite, 0, 1);
    HuVec2f *pos2 = MdSpritePosGet(sprite, 0, 2);
    HuVec2f *scale0 = MdSpriteScaleGet(sprite, 0, 0);
    HuVec2f *scale1 = MdSpriteScaleGet(sprite, 0, 1);
    HuVec2f *scale2 = MdSpriteScaleGet(sprite, 0, 2);

    if(sys->procInit[0] == 0) {
        lbl_1_bss_188 = 0;
        lbl_1_bss_184 = pos0->y;
        lbl_1_bss_180 = pos1->y;
        lbl_1_bss_17C = scale2->y;
        if(param == 0) {
            pos0->y = 0;
            pos1->y = 0;
            scale0->x = 0;
            scale1->x = 0;
            scale2->x = 0;
            scale2->y = 0;
            MdSpriteDispSet(sprite, 0, TRUE);
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        if(lbl_1_bss_188 == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[3], &sys->procT[3], 12);
            MdMathLerp(&pos0->y, 0, -2, sys->procT[3]);
            MdMathLerp(&pos1->y, 0, 2, sys->procT[3]);
            MdMathLerp(&scale0->x, 0, 72, sys->procT[3]);
            MdMathLerp(&scale1->x, 0, 72, sys->procT[3]);
            MdMathLerp(&scale2->x, 0, 1, sys->procT[3]);
            if(sys->procTime[3] >= 1.0f) {
                sys->procTime[3] = 0;
                lbl_1_bss_188 = 1;
            }
        } else if(lbl_1_bss_188 == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[3], &sys->procT[3], 15);
            MdMathLerp(&pos0->y, -2, -28, sys->procT[3]);
            MdMathLerp(&pos1->y, 2, 32, sys->procT[3]);
            MdMathLerp(&scale2->y, 0, 8, sys->procT[3]);
            if(sys->procTime[3] >= 1.0f) {
                lbl_1_bss_188 = 2;
            }
        }
    } else if(param == 1) {
        if(lbl_1_bss_188 == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[3], &sys->procT[3], 15);
            MdMathLerp(&pos0->y, lbl_1_bss_184, -2, sys->procT[3]);
            MdMathLerp(&pos1->y, lbl_1_bss_180, 2, sys->procT[3]);
            MdMathLerp(&scale2->y, lbl_1_bss_17C, 0, sys->procT[3]);
            if(sys->procTime[3] >= 1.0f) {
                sys->procTime[3] = 0;
                lbl_1_bss_188 = 1;
            }
        } else if(lbl_1_bss_188 == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[3], &sys->procT[3], 12);
            MdMathLerp(&pos0->y, -2, 0, sys->procT[3]);
            MdMathLerp(&pos1->y, 2, 0, sys->procT[3]);
            MdMathLerp(&scale0->x, 72, 0, sys->procT[3]);
            MdMathLerp(&scale1->x, 72, 0, sys->procT[3]);
            MdMathLerp(&scale2->x, 1, 0, sys->procT[3]);
            if(sys->procTime[3] >= 1.0f) {
                lbl_1_bss_188 = 2;
            }
        }
    }
    if(lbl_1_bss_188 == 2) {
        if(param == 1) {
            MdSpriteDispSet(sprite, 0, FALSE);
        }
        return TRUE;
    }
    return FALSE;
}

// Cap models (movie screens)
static BOOL fn_1_3C24(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDOMAKE_CAP *cap;
    HuVecF *posP;
    HuVecF *rotP;
    HuVecF *scaleP;
    int i;

    if(sys->procInit[1] == 0) {
        if(param == 0) {
            lbl_1_bss_94.x = 0;
            lbl_1_bss_94.y = 225;
            lbl_1_bss_94.z = 0;
            cap = lbl_1_bss_A0;
            for(i=0; i<3; i++, cap++) {
                posP = model->posP[MDMODEL_CAP_CARD+i];
                rotP = model->rotP[MDMODEL_CAP_CARD+i];
                scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
                rotP->x = 0;
                rotP->y = 0;
                rotP->z = 0;
                scaleP->x = 0;
                scaleP->y = 0;
                scaleP->z = 0;
                cap->mode = 0;
                cap->wait = lbl_1_data_390[i];
                cap->time[0] = 0;
                cap->time[1] = 0;
                cap->t[0] = 0;
                cap->t[1] = 0;
                cap->radius = 250;
                cap->ang = lbl_1_data_354[i];
                cap->angBase = 0;
                cap->radiusY = 150;
                cap->angY = lbl_1_data_360[i];
                cap->angYBase = 0;
                posP->x = lbl_1_bss_94.x+cap->radius*cos(3.141592653589793*cap->ang/180.0);
                posP->y = lbl_1_bss_94.y+cap->radiusY*sin(3.141592653589793*cap->angY/180.0);
                posP->z = lbl_1_bss_94.z+cap->radius*sin(3.141592653589793*cap->ang/180.0);
                cap->center.x = posP->x;
                cap->center.y = posP->y;
                cap->center.z = posP->z;
                cap->radius = 1000;
                cap->ang = lbl_1_data_398[i];
                cap->angBase = lbl_1_data_398[i];
                cap->angYBase = lbl_1_data_3A4[i];
                posP->x = cap->center.x+cap->radius*cos(3.141592653589793*cap->ang/180.0);
                posP->y = cap->center.y+cap->radius*sin(3.141592653589793*cap->ang/180.0);
                posP->z = cap->center.z;
            }
            fn_1_5868(5);
        } else if(param == 1) {
            cap = lbl_1_bss_A0;
            for(i=0; i<3; i++, cap++) {
                cap->mode = 0;
                cap->wait = 0;
                cap->time[0] = 0;
                cap->time[1] = 0;
                cap->t[0] = 0;
                cap->t[1] = 0;
                cap->angBase = cap->ang;
                cap->angYBase = cap->angY;
            }
        } else if(param == 2) {
            for(i=0; i<3; i++) {
                Hu3D2Dto3D(&lbl_1_data_36C[i], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_70[i]);
            }
            cap = lbl_1_bss_A0;
            for(i=0; i<3; i++, cap++) {
                posP = model->posP[MDMODEL_CAP_CARD+i];
                rotP = model->rotP[MDMODEL_CAP_CARD+i];
                scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
                cap->mode = 0;
                cap->wait = 0;
                cap->time[0] = 0;
                cap->time[1] = 0;
                cap->t[0] = 0;
                cap->t[1] = 0;
                cap->startPos.x = posP->x;
                cap->startPos.y = posP->y;
                cap->startPos.z = posP->z;
                if(cap->ang >= 89.0f && cap->ang <= 91.0f) {
                    cap->center.x = lbl_1_bss_70[0].x;
                    cap->center.y = lbl_1_bss_70[0].y;
                    cap->center.z = lbl_1_bss_70[0].z;
                } else if(cap->ang <= -149.0f && cap->ang >= -151.0f) {
                    cap->center.x = lbl_1_bss_70[1].x;
                    cap->center.y = lbl_1_bss_70[1].y;
                    cap->center.z = lbl_1_bss_70[1].z;
                } else if(cap->ang <= -29.0f && cap->ang >= -31.0f) {
                    cap->center.x = lbl_1_bss_70[2].x;
                    cap->center.y = lbl_1_bss_70[2].y;
                    cap->center.z = lbl_1_bss_70[2].z;
                }
            }
            fn_1_5868(5);
        } else if(param == 3) {
            lbl_1_bss_94.x = 0;
            lbl_1_bss_94.y = 225;
            lbl_1_bss_94.z = 0;
            cap = lbl_1_bss_A0;
            for(i=0; i<3; i++, cap++) {
                posP = model->posP[MDMODEL_CAP_CARD+i];
                rotP = model->rotP[MDMODEL_CAP_CARD+i];
                scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
                rotP->x = 0;
                rotP->y = 0;
                rotP->z = 0;
                if(i == sys->movieSel) {
                    scaleP->x = 2.0f;
                    scaleP->y = 2.0f;
                    scaleP->z = 2.0f;
                } else {
                    scaleP->x = 0.75f;
                    scaleP->y = 0.75f;
                    scaleP->z = 0.75f;
                }
                Hu3DModelDispOn(model->mdlId[MDMODEL_CAP_CARD+i]);
                cap->mode = 0;
                cap->wait = lbl_1_data_390[i];
                cap->time[0] = 0;
                cap->time[1] = 0;
                cap->t[0] = 0;
                cap->t[1] = 0;
                cap->radius = 250;
                cap->ang = lbl_1_data_354[i];
                cap->angBase = 0;
                cap->radiusY = 150;
                cap->angY = lbl_1_data_360[i];
                cap->angYBase = 0;
                MdMathAngleClamp(&cap->ang);
                MdMathAngleClamp(&cap->angY);
                posP->x = lbl_1_bss_94.x+cap->radius*cos(3.141592653589793*cap->ang/180.0);
                posP->y = lbl_1_bss_94.y+cap->radiusY*sin(3.141592653589793*cap->angY/180.0);
                posP->z = lbl_1_bss_94.z+cap->radius*sin(3.141592653589793*cap->ang/180.0);
                cap->center.x = posP->x;
                cap->center.y = posP->y;
                cap->center.z = posP->z;
            }
        }
        lbl_1_bss_178 = 0;
        sys->procInit[1] = 1;
    }
    if(param == 0) {
        cap = lbl_1_bss_A0;
        for(i=0; i<3; i++, cap++) {
            posP = model->posP[MDMODEL_CAP_CARD+i];
            rotP = model->rotP[MDMODEL_CAP_CARD+i];
            scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
            switch(cap->mode) {
                case 0:
                    if(--cap->wait <= 0) {
                        Hu3DModelDispOn(model->mdlId[MDMODEL_CAP_CARD+i]);
                        cap->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &cap->time[0], &cap->t[0], 60);
                    MdMathOscillate(MDMATH_OSC_180, &cap->time[1], &cap->t[1], 60);
                    MdMathLerp(&cap->radius, 1000, 0, cap->t[0]);
                    MdMathLerp(&cap->ang, cap->angBase, cap->angYBase, cap->t[0]);
                    posP->x = cap->center.x+cap->radius*cos(3.141592653589793*cap->ang/180.0);
                    posP->y = cap->center.y+cap->radius*sin(3.141592653589793*cap->ang/180.0);
                    MdMathLerp(&posP->z, -3000, cap->center.z, cap->t[0]);
                    if(i == sys->movieSel) {
                        MdMathLerpScale(scaleP, 0, 2.0f, cap->t[0]);
                    } else {
                        MdMathLerpScale(scaleP, 0, 0.75f, cap->t[0]);
                    }
                    if(cap->time[0] >= 1.0f) {
                        cap->radius = 250;
                        cap->radiusY = 150;
                        cap->ang = lbl_1_data_354[i];
                        cap->angY = lbl_1_data_360[i];
                        MdMathAngleClamp(&cap->ang);
                        MdMathAngleClamp(&cap->angY);
                        cap->mode++;
                    }
                    break;

                case 2:
                    break;
            }
        }
    } else if(param == 1) {
        cap = lbl_1_bss_A0;
        for(i=0; i<3; i++, cap++) {
            posP = model->posP[MDMODEL_CAP_CARD+i];
            rotP = model->rotP[MDMODEL_CAP_CARD+i];
            scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
            switch(cap->mode) {
                case 1:
                    break;

                case 0:
                    MdMathOscillate(MDMATH_OSC_90, &cap->time[0], &cap->t[0], 20);
                    MdMathOscillate(MDMATH_OSC_180, &cap->time[1], &cap->t[1], 20);
                    if(sys->cursorDir == 0) {
                        MdMathLerp(&cap->ang, cap->angBase, 120.0f+cap->angBase, cap->t[0]);
                        MdMathLerp(&cap->angY, cap->angYBase, cap->angYBase-120.0f, cap->t[0]);
                    } else if(sys->cursorDir == 1) {
                        MdMathLerp(&cap->ang, cap->angBase, cap->angBase-120.0f, cap->t[0]);
                        MdMathLerp(&cap->angY, cap->angYBase, 120.0f+cap->angYBase, cap->t[0]);
                    }
                    posP->x = lbl_1_bss_94.x+cap->radius*cos(3.141592653589793*cap->ang/180.0);
                    posP->y = lbl_1_bss_94.y+cap->radiusY*sin(3.141592653589793*cap->angY/180.0);
                    posP->z = lbl_1_bss_94.z+cap->radius*sin(3.141592653589793*cap->ang/180.0);
                    if(i == sys->movieSel) {
                        MdMathLerpOfs(&cap->scale, 0.75f, 2.0f, cap->t[0], cap->t[1]);
                    } else if(i == sys->movieSelPrev) {
                        MdMathLerp(&cap->scale, 2.0f, 0.75f, cap->t[0]);
                    } else {
                        cap->scale = 0.75f;
                    }
                    scaleP->x = cap->scale;
                    scaleP->y = cap->scale;
                    scaleP->z = cap->scale;
                    if(cap->time[0] >= 1.0f) {
                        MdMathAngleClamp(&cap->ang);
                        MdMathAngleClamp(&cap->angY);
                        cap->mode++;
                    }
                    break;
            }
        }
        if(sys->cursorDir == 0) {
            MdProcTbl[2](3);
        } else if(sys->cursorDir == 1) {
            MdProcTbl[2](2);
        }
    } else if(param == 2) {
        cap = lbl_1_bss_A0;
        for(i=0; i<3; i++, cap++) {
            posP = model->posP[MDMODEL_CAP_CARD+i];
            rotP = model->rotP[MDMODEL_CAP_CARD+i];
            scaleP = model->scaleP[MDMODEL_CAP_CARD+i];
            switch(cap->mode) {
                case 1:
                    break;

                case 0:
                    if(i == sys->movieSel) {
                        MdMathOscillate(MDMATH_OSC_90, &cap->time[0], &cap->t[0], 30);
                        MdMathOscillate(MDMATH_OSC_180, &cap->time[1], &cap->t[1], 30);
                        MdMathLerp(&posP->x, cap->startPos.x, cap->center.x, cap->t[0]);
                        MdMathLerpOfs(&posP->y, cap->startPos.y, cap->center.y, cap->t[0], -10.0f*cap->t[1]);
                        MdMathLerp(&posP->z, cap->startPos.z, cap->center.z, cap->t[0]);
                    } else {
                        MdMathOscillate(MDMATH_OSC_90_REV, &cap->time[0], &cap->t[0], 30);
                        MdMathOscillate(MDMATH_OSC_180, &cap->time[1], &cap->t[1], 30);
                        MdMathLerp(&posP->x, cap->startPos.x, cap->center.x, cap->t[0]);
                        MdMathLerp(&posP->y, cap->startPos.y, cap->center.y, cap->t[0]);
                        MdMathLerpOfs(&posP->z, cap->startPos.z, cap->center.z, cap->t[0], cap->t[1]);
                    }
                    if(cap->time[0] >= 1.0f) {
                        if(i != sys->movieSel) {
                            Hu3DModelDispOff(model->mdlId[MDMODEL_CAP_CARD+i]);
                        }
                        cap->mode++;
                    }
                    break;
            }
        }
    } else {
        param == 3;
    }
    if(param == 0) {
        if(lbl_1_bss_A0[0].mode == 2) {
            return TRUE;
        }
    } else if(param == 1) {
        if(lbl_1_bss_A0[0].mode == 1) {
            return TRUE;
        }
    } else if(param == 2) {
        if(lbl_1_bss_A0[0].mode == 1) {
            return TRUE;
        }
    } else if(param == 3) {
        return TRUE;
    }
    return FALSE;
}

// Star move to the movie
static BOOL fn_1_4F34(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    HuVecF *posP = model->posP[MDMODEL_STAR];
    HuVecF *rotP = model->rotP[MDMODEL_STAR];
    HuVecF *scaleP = model->scaleP[MDMODEL_STAR];
    MDOMAKE_EFFECT *effectP;

    if(sys->procInit[1] == 0) {
        lbl_1_bss_54[0].x = 64;
        lbl_1_bss_54[0].y = 300;
        lbl_1_bss_54[0].z = 1000;
        Hu3D2Dto3D(&lbl_1_bss_54[0], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_3C[0]);
        *posP = lbl_1_bss_3C[0];
        lbl_1_bss_54[1].x = 288;
        lbl_1_bss_54[1].y = 200;
        lbl_1_bss_54[1].z = 1200;
        Hu3D2Dto3D(&lbl_1_bss_54[1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_3C[1]);
        Hu3D3Dto2D(&lbl_1_bss_3C[1], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_54[1]);
        lbl_1_bss_54[1].z = 2000;
        Hu3D2Dto3D(&lbl_1_bss_54[1], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_3C[1]);
        fn_1_5778(0, 1);
        rotP->z = 0;
        lbl_1_bss_24[0] = *rotP;
        lbl_1_bss_24[1].x = 0;
        lbl_1_bss_24[1].y = -180;
        lbl_1_bss_24[1].z = 16;
        fn_1_5868(6);
        lbl_1_bss_6C = 0;
        sys->procInit[1] = 1;
    }
    switch(lbl_1_bss_6C) {
      case 0:
      case 1:
        {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 90);
        MdMathOscillate(MDMATH_OSC_180, &sys->procTime[1], &sys->procT[1], 90);
        MdMathLerpOfs(&posP->x, lbl_1_bss_3C[0].x, lbl_1_bss_3C[1].x, sys->procT[0], 1.5f*sys->procT[1]);
        MdMathLerpOfs(&posP->y, lbl_1_bss_3C[0].y, lbl_1_bss_3C[1].y, sys->procT[0], 1.5f*sys->procT[1]);
        MdMathLerpOfs(&posP->z, lbl_1_bss_3C[0].z, lbl_1_bss_3C[1].z, sys->procT[0], 0);
        MdMathLerp(&rotP->x, lbl_1_bss_24[0].x, lbl_1_bss_24[1].x, sys->procT[0]);
        MdMathLerp(&rotP->y, lbl_1_bss_24[0].y, lbl_1_bss_24[1].y, sys->procT[0]);
        MdMathLerpOfs(&rotP->z, lbl_1_bss_24[0].z, lbl_1_bss_24[1].z, sys->procT[0], 3.0f*sys->procT[1]);
        effectP = lbl_1_bss_1FC;
        Hu3DParManPosSet(effectP->parManId[0], posP->x, posP->y, posP->z);
        Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
        Hu3DParManAttrReset(effectP->parManId[0], 1);
        if(sys->procTime[0] >= 0.3f) {
            MdProcTbl[3](1);
            MdProcTbl[1](0);
        }
        if(lbl_1_bss_6C == 0) {
            if(sys->procTime[0] >= 0.3f) {
                MdMessWinHomeClear(mess, 0);
                lbl_1_bss_6C++;
            }
        }
        }
        break;
    }
    if(lbl_1_bss_6C == 1) {
        return TRUE;
    }
    return FALSE;
}

// Sprite slide
static BOOL fn_1_54F0(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_13];
    HuVec2f *posP;

    if(sys->procInit[3] == 0) {
        if(param == 0) {
            HuSprGrpPosSet(grpId, 0, 0);
            HuSprPosSet(grpId, 0, lbl_1_data_3B0[1].x, lbl_1_data_3B0[1].y);
            HuSprDispOn(grpId, 0);
        } else {
            param == 1;
        }
        sys->procInit[3] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[5], &sys->procT[5], 15);
        posP = MdSpritePosGet(sprite, 3, 0);
        MdMathLerp(&posP->x, lbl_1_data_3B0[0].x, lbl_1_data_3B0[1].x, sys->procT[5]);
        MdMathLerp(&posP->y, lbl_1_data_3B0[0].y, lbl_1_data_3B0[1].y, sys->procT[5]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[5], &sys->procT[5], 15);
        posP = MdSpritePosGet(sprite, 3, 0);
        MdMathLerp(&posP->x, lbl_1_data_3B0[1].x, lbl_1_data_3B0[0].x, sys->procT[5]);
        MdMathLerp(&posP->y, lbl_1_data_3B0[1].y, lbl_1_data_3B0[0].y, sys->procT[5]);
    }
    if(sys->procTime[5] >= 1.0f) {
        return TRUE;
    }
    return FALSE;
}

static void fn_1_5778(int a, int b)
{
    HuVecF dir;
    MDCAMERA_WORK *camera = sys->camera;
    MDCAMERA *cam = &camera->camera[b];
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[a];
    HuVecF *rotP = model->rotP[a];
    float ang;
    dir.x = cam->pos.x-posP->x;
    dir.y = cam->pos.y-posP->y;
    dir.z = cam->pos.z-posP->z;
    ang = 180.0*(atan2(dir.x, dir.z)/3.141592653589793);
    rotP->y = ang;
}

static void fn_1_5868(int no)
{
    int pan;
    switch(no) {
        case 0:
            lbl_1_bss_20 = HuAudBGMPlay(4);
            return;

        case 1:
            HuAudSStreamFadeOut(lbl_1_bss_20, 1000);
            return;

        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if(no == 2) {
                HuAudFXPlay(0);
                return;
            }
            if(no == 3) {
                HuAudFXPlay(2);
                return;
            }
            if(no == 4) {
                HuAudFXPlay(3);
                return;
            }
            if(no == 5) {
                HuAudFXPlay(0x3E1);
                return;
            }
            if(no == 6) {
                HuAudFXPlay(0x3E3);
                return;
            }
            break;

        case 7:
            pan = fn_1_5988(0, 1);
            if(no == 7) {
                HuAudFXPlayPan(0x2F2, pan);
                return;
            }
            break;

        case 8:
            HuAudAllStop();
            break;
    }
}

static int fn_1_5988(int a, int b)
{
    HuVecF pos;
    MDCAMERA_WORK *camera = sys->camera;
    MDCAMERA *cam = &camera->camera[b];
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[a];
    int ret;
    Hu3D3Dto2D(posP, cam->bit, &pos);
    ret = 32.0f+0.11111111f*pos.x;
    return ret;
}

static s16 lbl_1_data_314[4] = { 1, 0x4D, 0x4F, 0 };
static MDOMAKE_CAMPARAM lbl_1_data_31C[1] = {
    { { { 90, 0, 2000 }, { 0, 0, 0 } }, { { 90, 0, 1200 }, { 0, 50, 0 } }, MDMATH_OSC_90_REV, 60 }
};
static float lbl_1_data_354[3] = { 90, 210, -30 };
static float lbl_1_data_360[3] = { -90, -210, 30 };
static HuVecF lbl_1_data_36C[3] = {
    { 288, 200, 1200 },
    { -64, -32, 4000 },
    { 640, -32, 4000 }
};
static s16 lbl_1_data_390[4] = { 8, 0, 4, 0 };
static float lbl_1_data_398[3] = { 270, 90, 180 };
static float lbl_1_data_3A4[3] = { 630, -270, -180 };
static HuVecF lbl_1_data_3B0[2] = {
    { 288, -128, 0 },
    { 288, 64, 0 }
};

void MdPosAdjustMode(void)
{
    HuVecF *pos; //r31
    HuVecF *rot; //r30
    HuVecF *scale; //r29
    MDDEBUGFONT_WORK *debugFont; //r28
    MDMODEL_WORK *model; //r27
    HUSPRGRPID grpId; //r26
    int i; //r25
    u32 attr; //r24
    MDSPRITE_WORK *sprite; //r23
    MDCAMERA_WORK *camera; //r22
    
    HuVecF pos2D; //sp+0x8
    
    static MDMODEL_DEBUG_INFO mdlInfo[MDMODEL_MAX] = {
        { "STAR", MDCAMERA_MAIN },
        { "STAGE", MDCAMERA_BG },
        { "CAP_CARD", MDCAMERA_BG },
        { "CAP_VOLLEY", MDCAMERA_BG },
        { "CAP_HOCKEY", MDCAMERA_BG },
        { "FONTBGFILTER", MDCAMERA_MAIN },
    };
    
    static MDMODEL_DEBUG_INFO *mdlInfoP;
    static HuVec2f sprPos;
    static float sprRot;
    static int menuSel;
    static int mdlSel;
    static int dispTimer;
    static BOOL showF;
    
    debugFont = sys->debugFont;
    camera = sys->camera;
    sprite = sys->sprite;
    model = sys->model;
    grpId = sprite->grpId[MDSPR_GRP_CURSOR_LR];
    if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
        if(showF == FALSE) {
            if(HuPadBtn[0] & PAD_BUTTON_X) {
                if(++dispTimer >= 60) {
                    MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_LR, TRUE);
                    dispTimer = 0;
                    showF = TRUE;
                }
            } else {
                dispTimer = 0;
            }
        } else if(showF == TRUE) {
            while(1) {
                if(HuPadBtn[0] & PAD_BUTTON_X) {
                    if(++dispTimer >= 60) {
                        MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_LR, FALSE);
                        dispTimer = 0;
                        showF = FALSE;
                        break;
                    }
                } else {
                    dispTimer = 0;
                }
                if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
                    if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                        for(i=0; i<MDMODEL_MAX; i++) {
                            if(--mdlSel == -1) {
                                mdlSel = MDMODEL_MAX-1;
                            }
                            attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                            if(!(attr & HU3D_ATTR_DISPOFF)) {
                                break;
                            }
                        }
                    } else if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                        for(i=0; i<MDMODEL_MAX; i++) {
                            mdlSel = ++mdlSel % MDMODEL_MAX;
                            attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                            if(!(attr & HU3D_ATTR_DISPOFF)) {
                                break;
                            }
                        }
                    }
                    if(HuPadBtnDown[0] & PAD_BUTTON_DOWN) {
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
                        } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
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
                        } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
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
                        } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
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
                }
                HuSprPosSet(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_R), 32, 0);
                HuSprPosSet(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_L), -32, 0);
                sprRot += 2;
                MdMathAngleClamp(&sprRot);
                HuSprGrpZRotSet(grpId, sprRot);
                Hu3D3Dto2D(pos, camera->camera[mdlInfoP->cameraNo].bit, &pos2D);
                HuSprGrpPosSet(grpId, pos2D.x, pos2D.y);
                if(attr & HU3D_ATTR_DISPOFF) {
                    HuSprAttrSet(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_R), HUSPR_ATTR_ADDCOL);
                    HuSprAttrSet(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_L), HUSPR_ATTR_ADDCOL);
                    HuSprGrpTPLvlSet(grpId, 0.4f);
                } else {
                    HuSprAttrReset(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_R), HUSPR_ATTR_ADDCOL);
                    HuSprAttrReset(grpId, MDSPR_GRP_MEMBERNO(MDSPR_GRP_CURSOR_LR, MDSPR_CURSOR_LR_L), HUSPR_ATTR_ADDCOL);
                    HuSprGrpTPLvlSet(grpId, 1.0f);
                }
                MdDebugFontPrint(debugFont, "POS-ADJUST-MODE(%2d / %2d) -> %s", mdlSel, MDMODEL_MAX, mdlInfoP->name);
                if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
                    if(menuSel == 0) {
                        MdDebugFontPrint(debugFont, "*  POS(%.1f / %.1f / %.1f)", pos->x, pos->y, pos->z);
                    } else {
                        MdDebugFontPrint(debugFont, "   POS(%.1f / %.1f / %.1f)", pos->x, pos->y, pos->z);
                    }
                    if(menuSel == 1) {
                        MdDebugFontPrint(debugFont, "*  ROT(%.1f / %.1f / %.1f)", rot->x, rot->y, rot->z);
                    } else {
                        MdDebugFontPrint(debugFont, "   ROT(%.1f / %.1f / %.1f)", rot->x, rot->y, rot->z);
                    }
                    if(menuSel == 2) {
                        MdDebugFontPrint(debugFont, "*SCALE(%.2f / %.2f / %.2f)", scale->x, scale->y, scale->z);
                    } else {
                        MdDebugFontPrint(debugFont, " SCALE(%.2f / %.2f / %.2f)", scale->x, scale->y, scale->z);
                    }
                }
                HuPrcVSleep();
            }
        }
    }
}

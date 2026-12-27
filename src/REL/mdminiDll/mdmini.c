#include "REL/mdminiDll.h"

#ifdef TARGET_PC
#include "port/touch_ui.h"
#endif
#include "game/saveload.h"
#include "game/wipe.h"
#include "game/gamework.h"
#include "game/flag.h"
#include "game/mgdata.h"
#include "game/armem.h"
#include "game/charman.h"
#include "messnum/syshelp.h"
#include "messnum/mgmode_sys.h"
#include "datanum/mdmini.h"

#ifndef _MDMINI_EFFECT_H
#define _MDMINI_EFFECT_H

#include "game/hu3d.h"

typedef struct MdMiniEffect_s {
    int parManId[3];
} MDMINI_EFFECT;

static MDMINI_EFFECT *ParticleDotCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    static HU3DPARMANPARAM param1 = {
        30,
        0,
        50,
        10,
        180,
        { 0, -0.05f, 0 },
        20,
        0.8f,
        10,
        1,
        2,
        {
            { 0xFF, 0xFF, 0xFF, 0xFF },
            { 0xFF, 0xFF, 0x40, 0xFF },
        },
        {
            { 0xFF, 0x80, 0x80, 0x00 },
            { 0xFF, 0x40, 0x20, 0x00 },
        }
    };
    static HU3DPARMANPARAM param2 = {
        40,
        0,
        50,
        0,
        90,
        { 0, -0.05f, 0 },
        35,
        0.88f,
        25,
        0.99f,
        1,
        {
            { 0xFF, 0xFF, 0xFF, 0xFF },
        },
        {
            { 0xFF, 0x80, 0x80, 0x00 },
        }
    };
    static HU3DPARMANPARAM param3 = {
        30,
        0,
        30,
        60,
        180,
        { 0, 0, 0 },
        0.2f,
        1.0f,
        100,
        1.0f,
        2,
        {
            { 0xFF, 0xFF, 0xFF, 0x20 },
        },
        {
            { 0x40, 0x20, 0x20, 0x00 },
        }
    };
    HU3DPARMANID parManId;
    MDMINI_EFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMINI_EFFECT), HU_MEMNUM_OVL);
    
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &param1);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[1] = parManId = Hu3DParManCreate(animP, 100, &param2);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDANGLE|HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED90|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, frandmod(40)+70, 0, frandmod(80)-40);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    effectP->parManId[2] = parManId = Hu3DParManCreate(animP, 100, &param3);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleDotPosSet(MDMINI_EFFECT *effectP, HuVecF *pos)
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

static void ParticleDotKill(MDMINI_EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
    Hu3DParManKill(effectP->parManId[1]);
    Hu3DParManKill(effectP->parManId[2]);
}

static MDMINI_EFFECT *ParticleGlowCreate(ANIMDATA *animP, s16 layer, s16 cameraBit)
{
    static HU3DPARMANPARAM param = {
        50,
        0,
        2,
        30,
        180,
        { 0, -0.2f, 0 },
        1,
        0.8f,
        30,
        0.95f,
        3,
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
    HU3DPARMANID parManId;
    MDMINI_EFFECT *effectP;
    effectP = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMINI_EFFECT), HU_MEMNUM_OVL);
    effectP->parManId[0] = parManId = Hu3DParManCreate(animP, 100, &param);
    Hu3DParManAttrSet(parManId, HU3D_PARMAN_ATTR_SCALEJITTER|HU3D_PARMAN_ATTR_RANDSCALE70|HU3D_PARMAN_ATTR_RANDSPEED70|HU3D_PARMAN_ATTR_TIMEUP);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(parManId), HU3D_PARTICLE_BLEND_ADDCOL);
    Hu3DParManRotSet(parManId, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(parManId), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(parManId), cameraBit);
    return effectP;
}

static void ParticleGlowPosSet(MDMINI_EFFECT *effectP, HuVecF *pos)
{
    Hu3DParManPosSet(effectP->parManId[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(effectP->parManId[0], 2);
    Hu3DParManAttrReset(effectP->parManId[0], HU3D_PARMAN_ATTR_TIMEUP);
}

static void ParticleGlowKill(MDMINI_EFFECT *effectP)
{
    Hu3DParManKill(effectP->parManId[0]);
}

#endif
typedef struct MdMiniPosPair_s {
    HuVecF a;
    HuVecF b;
} MDMINI_POSPAIR;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// ORIGINAL BUG: MdRingScaleSet is defined as (int no, float scale) in stage.c but the original code calls it
// without a prototype, so the scale is passed as a double and the (unused) result is read as int.
#ifndef TARGET_PC
int MdRingScaleSet(); // KR-FLOAT: MdRingScaleSet (real: void MdRingScaleSet(int no, float scale); called with a double)
#endif

void MBPartySaveInit(int boardNo); // TODO(shared header): include/game/board/main.h

void ObjectSetup(void);
void fn_1_8CC(void);
void fn_1_C4C(void);
void fn_1_15CF8(s32 mdlNo, s32 cameraNo);
void fn_1_14C2C(void);
void fn_1_14FD0(void);
void fn_1_14E24(void);
void fn_1_16358(void);
void fn_1_16978(void);
void fn_1_15DE8(void);
void fn_1_16168(void);
void fn_1_161B8(void);
void fn_1_16308(void);
void fn_1_152D4(void);
void fn_1_153D0(void);
BOOL fn_1_15590(int playerNo, BOOL comSelF);
void fn_1_15BF4(void);
int fn_1_171B4(int mdlNo, int cameraNo);
void MdPosAdjustMode(void);
void fn_1_17008(int cmd);
void fn_1_1804(void);
void fn_1_1C04(void);
void fn_1_2000(void);
void fn_1_2018(void);
void fn_1_205C(void);
void fn_1_20A0(void);
void fn_1_22C8(void);
void fn_1_23D8(void);
void fn_1_27F8(void);
void fn_1_35A0(void);
void fn_1_5558(void);
void fn_1_6FB8(void);
void fn_1_7638(void);
void fn_1_81E0(void);

char *lbl_1_data_144 = "26";

s32 lbl_1_data_148[6] = { DLL_mgfreedll, DLL_mgmatchdll, DLL_w20dll, DLL_decathlondll, DLL_mgwarsdll, DLL_mgtourdll };
s32 lbl_1_data_160[6] = { DATA_mgfree, DATA_mgmatch, DATA_w20, DATA_decathlon, DATA_mgwars, DATA_mgtour };

MDMINI_POSPAIR lbl_1_data_178[10] = {
    { { -250.0f, 0.0f, 0.0f }, { -250.0f, 0.0f, 0.0f } },
    { { -125.0f, 0.0f, 0.0f }, { -125.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 125.0f, 0.0f, 0.0f }, { 139.0f, 17.5f, -500.0f } },
    { { 275.0f, 9.0f, -300.0f }, { 266.0f, 2.0f, -200.0f } },
    { { -250.0f, -250.0f, 0.0f }, { -250.0f, -250.0f, 0.0f } },
    { { -125.0f, -250.0f, 0.0f }, { -140.5f, -270.0f, -400.0f } },
    { { 0.0f, -270.0f, -300.0f }, { -8.5f, -290.5f, -629.0f } },
    { { 125.0f, -250.0f, -1800.0f }, { 122.0f, -261.0f, -1800.0f } },
    { { 250.0f, -250.0f, -1000.0f }, { 245.5f, -254.0f, -1000.0f } },
};

MDMINI_POSPAIR lbl_1_data_268[10] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 10.0f, -2.0f, 0.0f }, { 10.0f, -4.0f, 0.0f } },
    { { 0.0f, -3.0f, 0.0f }, { 0.0f, -6.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { { 0.0f, -4.0f, 0.0f }, { 0.0f, -2.0f, 0.0f } },
};

VoidFunc lbl_1_data_358[7] = { fn_1_23D8, fn_1_27F8, fn_1_35A0, fn_1_5558, fn_1_6FB8, fn_1_7638, fn_1_81E0 };

BOOL fn_1_9714(int param);
BOOL fn_1_991C(int param);
BOOL fn_1_9AC8(int param);
BOOL fn_1_AF34(int param);
BOOL fn_1_B668(int param);
BOOL fn_1_C8B4(int param);
BOOL fn_1_E44C(int param);
BOOL fn_1_F6C4(int param);
BOOL fn_1_FC94(int param);
BOOL fn_1_10264(int param);
BOOL fn_1_106D4(int param);
BOOL fn_1_10B0C(int param);
BOOL fn_1_113D8(int param);
BOOL fn_1_11658(int param);
BOOL fn_1_149A4(int param);

MD_PROC lbl_1_data_374[15] = {
    fn_1_9714, fn_1_991C, fn_1_9AC8, fn_1_AF34, fn_1_B668, fn_1_C8B4, fn_1_E44C, fn_1_F6C4,
    fn_1_FC94, fn_1_10264, fn_1_106D4, fn_1_10B0C, fn_1_113D8, fn_1_11658, fn_1_149A4,
};
#define MdProcTbl lbl_1_data_374

typedef struct MdMiniLerpData_s {
    HuVecF hvrA;
    HuVecF centerA;
    HuVecF hvrB;
    HuVecF centerB;
    int type;
    float step;
} MDMINI_LERP_DATA;

typedef struct MdMiniGenre_s {
    s16 mode; //0x00
    s16 wait; //0x02
    float radius; //0x04
    float angle; //0x08
    float angleA; //0x0C
    float angleB; //0x10
    float timeA; //0x14
    float timeB; //0x18
    float timeC; //0x1C
    float timeD; //0x20
    float tA; //0x24
    float tB; //0x28
    float tC; //0x2C
    float tD; //0x30
} MDMINI_GENRE;

// File-scope state (original names were stripped; labels kept).
// bss is laid out in reverse declaration order, so the highest address is declared first.
SYS sysWork;
SYS *sys;
SYS *sysP;
HuVecF lbl_1_bss_3CC[2]; // 2D (screen) positions with depth z
HuVecF lbl_1_bss_3B4[2];
float lbl_1_bss_3B0;
float lbl_1_bss_3AC;
float lbl_1_bss_3A8;
float lbl_1_bss_3A4;
float lbl_1_bss_3A0;
float lbl_1_bss_39C;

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
    sys = &sysWork;
    sysP = sys;
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->flowTime = 0;
    sys->flowMode = 0;
    sys->ovlCallMode = MD_OVLCALL_GOTO;
    sys->nextDll = DLL_selmenuDLL;
    sys->exitF = FALSE;
    sys->skipWipeF = FALSE;
    GwSystem.subGameNo = 0;
    _SetFlag(FLAG_INST_MGMODE);
    mgPauseExitF = FALSE;
    HuDataDirClose(DATA_board);
    HuARDirFree(DATA_board);
    HuDataDirClose(DATA_w20);
    HuARDirFree(DATA_w20);
    sys->objman = omInitObjMan(512, 8192);
    sys->ovlHis = omOvlHisGet(0);
    sys->evtNo = sys->ovlHis->evtno;
    omGameSysInit(sys->objman);
    sys->obj[MDMINI_OBJ_DEBUGFONT] = omAddObj(sys->objman, 100, 0, 0, MdObjDebugFontCreate);
    sys->obj[MDMINI_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDMINI_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDMINI_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDMINI_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDMINI_OBJ_PAD] = omAddObj(sys->objman, 101, 0, 0, MdObjPadMain);
    sys->obj[MDMINI_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDMINI_OBJ_PAD]->data) {
        OSReport("sys->obj[MDMINI_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDMINI_OBJ_PAD]->data;
    sys->obj[MDMINI_OBJ_CAMERA] = omAddObj(sys->objman, 102, 0, 0, MdObjCameraCreate);
    sys->obj[MDMINI_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDMINI_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDMINI_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDMINI_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDMINI_OBJ_LIGHT] = omAddObj(sys->objman, 103, 0, 0, MdObjLightCreate);
    sys->obj[MDMINI_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDMINI_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDMINI_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDMINI_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if (!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if (!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    sys->texbuf = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDTEXBUF_WORK), HU_MEMNUM_OVL);
    if (!sys->texbuf) {
        OSReport("sys->texbuf = NULL...\n");
    }
    sys->ring = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDRING_WORK), HU_MEMNUM_OVL);
    if (!sys->ring) {
        OSReport("sys->ring = NULL...\n");
    }
    sys->star = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMINI_STAR), HU_MEMNUM_OVL);
    if (!sys->star) {
        OSReport("sys->star = NULL...\n");
    }
    sys->mess = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
    if (!sys->mess) {
        OSReport("sys->mess = NULL...\n");
    }
    MdMessCreate(sys->mess);
    MdMathStdCurveInit();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(FALSE);
    while (1) {
        if (sys->debugFont->createF == TRUE && sys->camera->createF == TRUE && sys->light->createF == TRUE) {
            break;
        }
        HuPrcVSleep();
    }
    sys->mainProc = HuPrcChildCreate(MdMain, 105, 12288, 0, sys->objman);
}

void MdMain(void)
{
    fn_1_20A0();
    while (!omSysExitReq && !sys->exitF) {
        lbl_1_data_358[sys->flowMode]();
        if (++sys->flowTime > 36000) {
            sys->flowTime = 0;
        }
        HuPrcVSleep();
    }
    fn_1_22C8();
}

void fn_1_8CC(void)
{
    OSTick tick;
    int i;
    s16 charNo;

    while (1) {
        switch (sys->loadState) {
            case 0:
                break;

            case 1:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_mdsel);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = 4;
                break;

            case 2:
                CharDataClose(-1);
                for (i = 0; i < 4; i++) {
                    charNo = GwPlayerConf[i].charNo;
                    CharMotionInitAsync(charNo);
                }
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = 4;
                break;

            case 3:
                CharDataClose(-1);
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_board);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                HuAR_MRAMtoARAM(DATA_board);
                while (HuARDMACheck())
                    ;
                HuDataDirClose(DATA_board);
                for (i = 0; i < 4; i++) {
                    charNo = GwPlayerConf[i].charNo;
                    CharMotionInitAsync(charNo);
                }
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_w20);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = 4;
                break;

            case 4:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

float lbl_1_data_500[5] = { 0.0f, 16.0f, 64.0f, 32.0f, -65.0f };

void fn_1_C4C(void)
{
    MDMINI_STAR *star; //r31
    MDMODEL_WORK *model; //r30
    HuVecF *posP; //r29
    MDCAMERA_WORK *camera; //r28
    int i; //r27
    HuVecF *rotP; //r26
    MDMESS_WORK *mess; //r25
    HuVecF *scaleP; //r24

    model = sys->model;
    camera = sys->camera;
    mess = sys->mess;
    star = sys->star;
    posP = model->posP[MDMODEL_STAR];
    rotP = model->rotP[MDMODEL_STAR];
    scaleP = model->scaleP[MDMODEL_STAR];
    star->mode = 0;
    star->motNext = 1;
    posP->x = 0;
    posP->y = 0;
    posP->z = 1800;
    fn_1_15CF8(MDMODEL_STAR, MDCAMERA_FG);
    while (1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        star = sys->star;
        posP = model->posP[MDMODEL_STAR];
        rotP = model->rotP[MDMODEL_STAR];
        scaleP = model->scaleP[MDMODEL_STAR];
        switch (star->mode) {
            case 1:
                lbl_1_bss_3B0 = 0;
                lbl_1_bss_3AC = 0;
                lbl_1_bss_3A8 = 0;
                lbl_1_bss_3A4 = 0;
                lbl_1_bss_3A0 = 0;
                lbl_1_bss_39C = 0;
                MdMathCurveInit(5, sys->curveTime, lbl_1_data_500, sys->curveSlope);
                star->mode = 2;
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90_REV, &lbl_1_bss_3B0, &lbl_1_bss_3A4, 60);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_3AC, &lbl_1_bss_3A0, 60);
                MdMathOscillate(MDMATH_OSC_0, &lbl_1_bss_3A8, &lbl_1_bss_39C, 60);
                MdMathLerp(&posP->x, 0, 45, lbl_1_bss_3A0);
                MdMathCurveGet(&posP->y, 5, sys->curveTime, lbl_1_data_500, sys->curveSlope, lbl_1_bss_39C);
                MdMathLerp(&posP->z, 1800, 1300, lbl_1_bss_3A4);
                MdMathLerp(&rotP->y, 0, 360, lbl_1_bss_3A4);
                if (lbl_1_bss_3B0 >= 1) {
                    star->mode = 3;
                }
                break;

            case 4:
                lbl_1_bss_3B0 = 0;
                lbl_1_bss_3AC = 0;
                lbl_1_bss_3A4 = 0;
                lbl_1_bss_3A0 = 0;
                lbl_1_bss_3CC[0].x = 64;
                lbl_1_bss_3CC[0].y = 320;
                lbl_1_bss_3CC[0].z = 1000;
                lbl_1_bss_3CC[1].x = 288;
                lbl_1_bss_3CC[1].y = 240;
                lbl_1_bss_3CC[1].z = 1000;
                for (i = 0; i < 2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_3CC[i], camera->camera[MDCAMERA_FG].bit, &lbl_1_bss_3B4[i]);
                }
                star->mode = 5;
                break;

            case 5:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_3B0, &lbl_1_bss_3A4, 30);
                MdMathLerp(&posP->x, lbl_1_bss_3B4[0].x, lbl_1_bss_3B4[1].x, lbl_1_bss_3A4);
                MdMathLerp(&posP->y, lbl_1_bss_3B4[0].y, lbl_1_bss_3B4[1].y, lbl_1_bss_3A4);
                MdMathLerp(&posP->z, lbl_1_bss_3B4[0].z, lbl_1_bss_3B4[1].z, lbl_1_bss_3A4);
                if (lbl_1_bss_3B0 >= 1) {
                    star->mode = 6;
                }
                break;

            case 7:
                lbl_1_bss_3B0 = 0;
                lbl_1_bss_3AC = 0;
                lbl_1_bss_3A8 = 0;
                lbl_1_bss_3A4 = 0;
                lbl_1_bss_3A0 = 0;
                lbl_1_bss_39C = 0;
                lbl_1_bss_3B4[0].x = 0;
                lbl_1_bss_3B4[0].y = -65;
                lbl_1_bss_3B4[0].z = 1300;
                lbl_1_bss_3CC[1].x = 64;
                lbl_1_bss_3CC[1].y = 300;
                lbl_1_bss_3CC[1].z = 1000;
                Hu3D2Dto3D(&lbl_1_bss_3CC[1], camera->camera[MDCAMERA_FG].bit, &lbl_1_bss_3B4[1]);
                star->mode = 8;
                break;

            case 8:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_3B0, &lbl_1_bss_3A4, 30);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_3AC, &lbl_1_bss_3A0, 30);
                MdMathLerp(&posP->x, lbl_1_bss_3B4[0].x, lbl_1_bss_3B4[1].x, lbl_1_bss_3A4);
                MdMathLerp(&posP->y, lbl_1_bss_3B4[0].y, lbl_1_bss_3B4[1].y, lbl_1_bss_3A4);
                MdMathLerpOfs(&posP->z, lbl_1_bss_3B4[0].z, lbl_1_bss_3B4[1].z, lbl_1_bss_3A4, -1.0f * lbl_1_bss_3A0);
                if (lbl_1_bss_3B0 >= 1) {
                    star->mode = 9;
                }
                fn_1_15CF8(MDMODEL_STAR, MDCAMERA_FG);
                break;

            case 10:
                lbl_1_bss_3CC[1].x = 64;
                lbl_1_bss_3CC[1].y = 300;
                lbl_1_bss_3CC[1].z = 1000;
                Hu3D2Dto3D(&lbl_1_bss_3CC[1], camera->camera[MDCAMERA_FG].bit, &lbl_1_bss_3B4[1]);
                *posP = lbl_1_bss_3B4[1];
                fn_1_15CF8(MDMODEL_STAR, MDCAMERA_FG);
                star->mode = 9;
                break;

            case 11:
                lbl_1_bss_3B0 = 0;
                lbl_1_bss_3AC = 0;
                lbl_1_bss_3A8 = 0;
                lbl_1_bss_3A4 = 0;
                lbl_1_bss_3A0 = 0;
                lbl_1_bss_39C = 0;
                lbl_1_bss_3B4[0].x = 0;
                lbl_1_bss_3B4[0].y = -65;
                lbl_1_bss_3B4[0].z = 1300;
                lbl_1_bss_3CC[1].x = 64;
                lbl_1_bss_3CC[1].y = 300;
                lbl_1_bss_3CC[1].z = 1000;
                Hu3D2Dto3D(&lbl_1_bss_3CC[1], camera->camera[MDCAMERA_FG].bit, &lbl_1_bss_3B4[1]);
                star->mode = 12;
                break;

            case 12:
                MdMathOscillate(MDMATH_OSC_90_REV, &lbl_1_bss_3B0, &lbl_1_bss_3A4, 30);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_3AC, &lbl_1_bss_3A0, 30);
                MdMathLerp(&posP->x, lbl_1_bss_3B4[1].x, lbl_1_bss_3B4[0].x, lbl_1_bss_3A4);
                MdMathLerp(&posP->y, lbl_1_bss_3B4[1].y, lbl_1_bss_3B4[0].y, lbl_1_bss_3A4);
                MdMathLerpOfs(&posP->z, lbl_1_bss_3B4[1].z, lbl_1_bss_3B4[0].z, lbl_1_bss_3A4, -1.0f * lbl_1_bss_3A0);
                if (lbl_1_bss_3B0 >= 1) {
                    star->mode = 13;
                }
                fn_1_15CF8(MDMODEL_STAR, MDCAMERA_FG);
                break;

            case 13:
                break;
        }
        switch (star->motNext) {
            case 0:
                break;

            case 1:
                Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSet(model->mdlId[MDMODEL_STAR], model->motId[0]);
                star->motNext = 0;
                break;

            case 2:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[1], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;

            case 3:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[0], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;
        }
        HuPrcVSleep();
    }
}

void fn_1_1804(void)
{
    MDMINI_PLAYERSPR *playerSpr; //r31
    HuVec2f *playerNoScale; //r30
    HuVec2f *comDifScale; //r29
    int i; //r28
    MDSPRITE_WORK *sprite; //r27
    HUSPRGRPID playerNoGrpId; //r26
    HUSPRGRPID comDifGrpId; //r25
    MDCAMERA_WORK *camera; //r24
    MDMODEL_WORK *model; //r23

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    playerNoGrpId = sprite->grpId[MDSPR_GRP_3];
    comDifGrpId = sprite->grpId[MDSPR_GRP_4];
    for (playerSpr = &sys->playerSpr[0], i = 0; i < 4; i++, playerSpr++) {
        playerSpr->mode = MDMINI_PLAYERSPR_NONE;
    }
    while (1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        playerNoGrpId = sprite->grpId[MDSPR_GRP_3];
        comDifGrpId = sprite->grpId[MDSPR_GRP_4];
        HuSprGrpPosSet(playerNoGrpId, 0, 0);
        HuSprGrpPosSet(comDifGrpId, 0, 0);
        for (playerSpr = &sys->playerSpr[0], i = 0; i < 4; i++, playerSpr++) {
            playerNoScale = MdSpriteScaleGet(sprite, MDSPR_GRP_3, i);
            comDifScale = MdSpriteScaleGet(sprite, MDSPR_GRP_4, i);
            switch (playerSpr->mode) {
                case MDMINI_PLAYERSPR_NONE:
                    break;

                case MDMINI_PLAYERSPR_GROW_START:
                    HuSprDispOn(playerNoGrpId, i);
                    HuSprDispOn(comDifGrpId, i);
                    playerNoScale->x = 0;
                    playerNoScale->y = 0;
                    comDifScale->x = 0;
                    comDifScale->y = 0;
                    playerSpr->time = 0;
                    playerSpr->ofsTime = 0;
                    playerSpr->t = 0;
                    playerSpr->ofsT = 0;
                    playerSpr->mode = MDMINI_PLAYERSPR_GROW;
                    break;

                case MDMINI_PLAYERSPR_GROW:
                    MdMathOscillate(MDMATH_OSC_90, &playerSpr->time, &playerSpr->t, 15);
                    MdMathOscillate(MDMATH_OSC_180, &playerSpr->ofsTime, &playerSpr->ofsT, 15);
                    MdMathLerpOfs(&playerNoScale->x, 0, 1, playerSpr->t, 0.5f * playerSpr->ofsT);
                    playerNoScale->y = playerNoScale->x;
                    MdMathLerpOfs(&comDifScale->x, 0, 1, playerSpr->t, 0.5f * playerSpr->ofsT);
                    comDifScale->y = comDifScale->x;
                    if (playerSpr->time >= 1) {
                        playerSpr->mode = MDMINI_PLAYERSPR_GROW_END;
                    }
                    break;

                case MDMINI_PLAYERSPR_GROW_END:
                    break;

                case MDMINI_PLAYERSPR_SHRINK_START:
                    playerSpr->time = 0;
                    playerSpr->ofsTime = 0;
                    playerSpr->t = 0;
                    playerSpr->ofsT = 0;
                    playerSpr->mode = MDMINI_PLAYERSPR_SHRINK;
                    break;

                case MDMINI_PLAYERSPR_SHRINK:
                    MdMathOscillate(MDMATH_OSC_90, &playerSpr->time, &playerSpr->t, 15);
                    MdMathLerp(&playerNoScale->x, 1, 0, playerSpr->t);
                    playerNoScale->y = playerNoScale->x;
                    MdMathLerp(&comDifScale->x, 1, 0, playerSpr->t);
                    comDifScale->y = comDifScale->x;
                    if (playerSpr->time >= 1) {
                        HuSprDispOff(playerNoGrpId, i);
                        HuSprDispOff(comDifGrpId, i);
                        playerSpr->mode = MDMINI_PLAYERSPR_SHRINK_END;
                    }
                    break;

                case MDMINI_PLAYERSPR_SHRINK_END:
                    break;
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_1C04(void)
{
    MDMINI_CHR *chr; //r31
    int i; //r30
    MDMODEL_WORK *model; //r29
    HuVecF *posP; //r28
    HuVecF *rotP; //r27
    MDCAMERA_WORK *camera; //r26
    MDSPRITE_WORK *sprite; //r25

    HuVecF *scaleP; //sp+0x8
    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    for (chr = &sys->chr[0], i = 0; i < 10; i++, chr++) {
        chr->mode = MDMINI_CHR_NONE;
    }
    while (1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        for (chr = &sys->chr[0], i = 0; i < 10; i++, chr++) {
            if (i != 0 && i != 1 && i != 2 && i != 5) {
                posP = model->posP[i + MDMODEL_CHAR_START];
                rotP = model->rotP[i + MDMODEL_CHAR_START];
                scaleP = model->scaleP[i + MDMODEL_CHAR_START];
                switch (chr->mode) {
                    case MDMINI_CHR_NONE:
                        break;

                    case MDMINI_CHR_INIT:
                        *posP = lbl_1_data_178[i].a;
                        *rotP = lbl_1_data_268[i].a;
                        chr->mode = MDMINI_CHR_NONE;
                        break;

                    case MDMINI_CHR_SELECT:
                    case MDMINI_CHR_SELECT_WAIT:
                        chr->pos = *posP;
                        chr->rot = *rotP;
                        if (chr->mode == MDMINI_CHR_SELECT) {
                            chr->dstPos = lbl_1_data_178[i].b;
                            chr->dstRot = lbl_1_data_268[i].b;
                        } else if (chr->mode == MDMINI_CHR_SELECT_WAIT) {
                            chr->dstPos = lbl_1_data_178[i].a;
                            chr->dstRot = lbl_1_data_268[i].a;
                        }
                        chr->time = 0;
                        chr->ofsTime = 0;
                        chr->t = 0;
                        chr->ofsT = 0;
                        if (chr->mode == MDMINI_CHR_SELECT) {
                            chr->mode = MDMINI_CHR_SELECT_MOVE;
                        } else if (chr->mode == MDMINI_CHR_SELECT_WAIT) {
                            chr->mode = MDMINI_CHR_SELECT_MOVE_WAIT;
                        }
                        break;

                    case MDMINI_CHR_SELECT_MOVE:
                    case MDMINI_CHR_SELECT_MOVE_WAIT:
                        if (chr->mode == MDMINI_CHR_SELECT_MOVE) {
                            MdMathOscillate(MDMATH_OSC_0, &chr->time, &chr->t, 15);
                        } else if (chr->mode == MDMINI_CHR_SELECT_MOVE_WAIT) {
                            MdMathOscillate(MDMATH_OSC_0, &chr->time, &chr->t, 15);
                        }
                        MdMathLerp(&posP->x, chr->pos.x, chr->dstPos.x, chr->t);
                        MdMathLerp(&posP->y, chr->pos.y, chr->dstPos.y, chr->t);
                        MdMathLerp(&posP->z, chr->pos.z, chr->dstPos.z, chr->t);
                        MdMathLerp(&rotP->x, chr->rot.x, chr->dstRot.x, chr->t);
                        MdMathLerp(&rotP->y, chr->rot.y, chr->dstRot.y, chr->t);
                        MdMathLerp(&rotP->z, chr->rot.z, chr->dstRot.z, chr->t);
                        if (chr->time >= 1) {
                            chr->mode = MDMINI_CHR_NONE;
                        }
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}

void fn_1_2000(void)
{
    while (1) {
        MdRingMain();
        HuPrcVSleep();
    }
}

void fn_1_2018(void)
{
    MDMESS_WORK *mess;

    mess = sys->mess;
    while (1) {
        mess = sys->mess;
        MdMessMain(mess, MDMESS_WIN_MAIN);
        HuPrcVSleep();
    }
}

void fn_1_205C(void)
{
    MDMESS_WORK *mess;

    mess = sys->mess;
    while (1) {
        mess = sys->mess;
        MdMessMain(mess, MDMESS_WIN_HELP);
        HuPrcVSleep();
    }
}

void fn_1_20A0(void)
{
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdRingCreate();
    MdModelCreate(sys->model, sys->camera);
    MdToueiTexBufInit();
    HuPrcVSleep();
    HuDataDirClose(DATA_mdmini);
    HuPrcVSleep();
    if (sys->evtNo == 1) {
        SLSaveModeExec(FALSE);
    }
    HuPrcVSleep();
    MdToueiMdlInit();
    sys->starProc = HuPrcChildCreate(fn_1_C4C, 107, 12288, 0, sys->objman);
    sys->playerSprProc = HuPrcChildCreate(fn_1_1804, 108, 12288, 0, sys->objman);
    sys->chrProc = HuPrcChildCreate(fn_1_1C04, 109, 12288, 0, sys->objman);
    sys->mainWinProc = HuPrcChildCreate(fn_1_2018, 110, 4096, 0, sys->objman);
    sys->helpWinProc = HuPrcChildCreate(fn_1_205C, 111, 4096, 0, sys->objman);
    sys->loadState = MD_LOAD_STATE_NONE;
    sys->loadAsyncStat = 0;
    sys->loadDir = DATA_rescard;
    sys->loadProc = HuPrcChildCreate(fn_1_8CC, 106, 12288, 0, sys->objman);
    HuPrcVSleep();
}

void fn_1_22C8(void)
{
    if (!sys->skipWipeF) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        WipeWait();
    }
    HuAudAllStop();
    MdMessKill(sys->mess);
    if (sys->ovlCallMode == MD_OVLCALL_GOTO) {
        omOvlGoto(sys->nextDll, 0, 0);
    } else if (sys->ovlCallMode == MD_OVLCALL_CALL) {
        omOvlCall(sys->nextDll, 0, 0);
    } else if (sys->ovlCallMode == MD_OVLCALL_RETURN) {
        omOvlReturn(1);
    }
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_23D8(void)
{
    int i; //r31
    MDMODEL_WORK *model; //r30
    MDSPRITE_WORK *sprite; //r29
    MDMINI_CHR *chr; //r28

    MDCAMERA_WORK *camera; //sp+0xC
    MDMESS_WORK *mess; //sp+0x8

    camera = sys->camera;
    sprite = sys->sprite;
    model = sys->model;
    mess = sys->mess;
    chr = &sys->chr[0];
    MdSpriteDispSet(sprite, MDSPR_GRP_WIN, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_LR, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_UDLR, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_3, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_4, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_5, FALSE);
    Hu3DModelDispOn(model->mdlId[MDMODEL_STAR]);
    Hu3DModelDispOn(model->mdlId[MDMODEL_UNK1F]);
    Hu3DModelDispOff(model->mdlId[MDMODEL_STAGE]);
    for (i = 0; i < 10; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_CHAR_START]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_CAP_A_START]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_CAP_B_START]);
    }
    for (i = 0; i < 10; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_TOUEI_START]);
    }
    for (i = 0; i < 6; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_CAPMODE_START]);
    }
    Hu3DModelDispOff(model->mdlId[MDMODEL_UNK37]);
    Hu3DModelDispOff(model->mdlId[MDMODEL_UNK38]);
    Hu3DModelDispOff(model->mdlId[MDMODEL_UNK47]);
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_RINGBASE_START]);
    }
    for (i = 0; i < 4; i++) {
        Hu3DModelDispOff(model->mdlId[i + MDMODEL_RING_START]);
    }
    Hu3DModelDispOn(model->mdlId[MDMODEL_FONTBG]);
    CharMotionVoiceOnSet(0, 47, 0);
    CharMotionVoiceOnSet(1, 6, 0);
    CharMotionVoiceOnSet(2, 6, 0);
    CharMotionVoiceOnSet(3, 6, 0);
    CharMotionVoiceOnSet(4, 6, 0);
    CharMotionVoiceOnSet(5, 6, 0);
    CharMotionVoiceOnSet(6, 6, 0);
    CharMotionVoiceOnSet(7, 6, 0);
    CharMotionVoiceOnSet(8, 6, 0);
    CharMotionVoiceOnSet(9, 6, 0);
    for (i = 0; i < 4; i++) {
        MdRingDispSet(i, FALSE);
    }
    sys->ringProc = HuPrcChildCreate(fn_1_2000, 104, 12288, 0, sys->objman);
    for (i = 0; i < 10; i++) {
        chr[i].mode = MDMINI_CHR_INIT;
    }
    HuPrcSleep(2);
    MdProcCall(0, 0);
    HuPrcVSleep();
    if (sys->evtNo == 0) {
        sys->subMode = 0;
        sys->flowMode = 1;
        return;
    }
    if (sys->evtNo == 1) {
        sys->subMode = 50;
        sys->flowMode = 3;
    }
}

void fn_1_27F8(void)
{
    MDMESS_WORK *mess; //r31
    int choice; //r30
    MDMINI_STAR *star; //r29

    MDMODEL_WORK *model; //sp+0xC
    MDMINI_CHR *chr; //sp+0x8

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            fn_1_14C2C();
            sys->prevPlayerNum = sys->playerNum;
            fn_1_17008(0);
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            sys->subMode = 1;
            return;

        case 1:
            choice = WipeCheckEnd();
            if (choice == 0) {
                MdProcWait(14, 0);
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
        default:
            break;

        case 2:
            choice = MdProcCall(3, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                MdMessWinOpen(mess, MDMESS_WIN_MAIN, MDMESS_WIN_NOSPEAKER, 0, 0, 0, 32, 372, 512, 64, 0);
                MdMessWinOpen(mess, MDMESS_WIN_HELP, MDMESS_WIN_NOSPEAKER, 0, 0, 1, 32, 340, 512, 32, 0);
                MdMessWinSpeedSet(mess, MDMESS_WIN_HELP, 0);
                MdMessWinAttrSet(mess, MDMESS_WIN_MAIN, HUWIN_ATTR_ALIGN_CENTER);
                MdMessWinAttrSet(mess, MDMESS_WIN_HELP, HUWIN_ATTR_ALIGN_CENTER);
                MdMessWinPad1Set(mess, MDMESS_WIN_MAIN);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_ENTER, MDMESS_WIN_LIST_END);
                fn_1_17008(11);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if (choice == TRUE) {
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_PLAYER_NUM_START, MDMESS_WIN_LIST_END);
                while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                MdProcWait(14, 1);
                MdProcCall(0, 0);
                star->mode = 1;
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                sys->subMode = 4;
                return;
            }
            break;

        case 4:
            if (star->mode == 3) {
                sys->subMode = 6;
                return;
            }
            break;

        case 5:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if (choice == TRUE) {
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                star->motNext = 3;
                sys->subMode = 6;
                return;
            }
            break;

        case 6:
            choice = MdProcCall(4, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                if (sys->playerNum == 3) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_PLAYER_NUM_4, MDMESS_WIN_LIST_END);
                } else {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                        MESS_MGMODE_SYS_PLAYER_NUM,
                        MESS_MGMODE_SYS_PLAYER_NUM_1 + sys->playerNum,
                        (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum,
                        MDMESS_WIN_LIST_END);
                }
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                star->motNext = 2;
                if (sys->maxPlayerNum == 1) {
                    sys->subMode = 8;
                    return;
                }
                sys->subMode = 7;
                return;
            }
            break;

        case 7:
            choice = MdProcCall(2, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 8;
                return;
            }
            break;

        case 8:
#ifdef TARGET_PC
            PortTouchPick3D(PORT_TOUCH_ID_LIST, sys->playerNum, &sys->model->posP[MDMODEL_CAP_A_START], sys->maxPlayerNum, 0, 0, 64, 64, sys->camera->camera[MDCAMERA_MAIN].bit, PORT_TOUCH_CONFIRM);
#endif
            if (sys->maxPlayerNum > 1 && ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT))) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    sys->prevPlayerNum = sys->playerNum;
                    if (--sys->playerNum == -1) {
                        sys->playerNum = sys->maxPlayerNum - 1;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->prevPlayerNum = sys->playerNum;
                    sys->playerNum = (++sys->playerNum) % sys->maxPlayerNum;
                    sys->cursorDir = 1;
                }
                if (sys->playerNum == 3) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_PLAYER_NUM_4, MDMESS_WIN_LIST_END);
                } else {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                        MESS_MGMODE_SYS_PLAYER_NUM,
                        MESS_MGMODE_SYS_PLAYER_NUM_1 + sys->playerNum,
                        (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum,
                        MDMESS_WIN_LIST_END);
                }
                fn_1_17008(2);
                sys->subMode = 9;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_QUIT, MDMESS_WIN_LIST_END);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                fn_1_17008(5);
                sys->subMode = 10;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_14FD0();
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 3;
                fn_1_17008(3);
                if (sys->maxPlayerNum == 1) {
                    sys->subMode = 15;
                    return;
                }
                sys->subMode = 14;
                return;
            }
            break;

        case 9:
            choice = MdProcCall(4, sys->cursorDir + 2);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 8;
                return;
            }
            break;

        case 10:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if (choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    if (sys->playerNum == 3) {
                        MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_PLAYER_NUM_4, MDMESS_WIN_LIST_END);
                    } else {
                        MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                            MESS_MGMODE_SYS_PLAYER_NUM,
                            MESS_MGMODE_SYS_PLAYER_NUM_1 + sys->playerNum,
                            (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum,
                            MDMESS_WIN_LIST_END);
                    }
                    MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                    sys->subMode = 8;
                    return;
                } else if (choice == 0) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                    sys->subMode = 11;
                    return;
                }
            }
            break;

        case 11:
            choice = MdProcCall(3, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                if (sys->maxPlayerNum == 1) {
                    sys->subMode = 13;
                    return;
                }
                sys->subMode = 12;
                return;
            }
            break;

        case 12:
            choice = MdProcCall(2, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 13;
                return;
            }
            break;

        case 13:
            choice = MdProcCall(4, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->loadState = MD_LOAD_STATE_BOARD_LOAD;
                sys->loadDir = DATA_mdsel;
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                fn_1_17008(1);
                WipeWait();
                while (sys->loadState != MD_LOAD_STATE_LOAD) {
                    HuPrcVSleep();
                }
                omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
                sys->ovlCallMode = MD_OVLCALL_RETURN;
                sys->nextDll = DLL_mdseldll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
                return;
            }
            break;

        case 14:
            choice = MdProcCall(2, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 15;
                return;
            }
            break;

        case 15:
            choice = MdProcCall(4, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 2;
            }
            break;
    }
}

void fn_1_35A0(void)
{
    int i; //r31
    int choice; //r25
    MDMODEL_WORK *model; //r30
    MDMINI_PLAYERSPR *playerSpr; //r29
    MDMESS_WORK *mess; //r28
    MDMINI_CHR *chr; //r27
    MDSPRITE_WORK *sprite; //r26
    MDMINI_STAR *star; //r24
    int difMax; //r23

    model = sys->model;
    sprite = sys->sprite;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            for (i = 0; i < 4; i++) {
                if (sys->padEnable[i] == FALSE) {
                    sys->chrSel[i] = 0;
                } else {
                    sys->chrSel[i] = i;
                }
                sys->chrSelEnd[i] = FALSE;
                sys->comDif[i] = 1;
                HuSprBankSet(sprite->grpId[MDSPR_GRP_COMDIF], (int)i, sys->comDif[i]);
            }
            sys->subMode = 1;
            return;

        case 1:
                        choice = MdProcCall(5, 0);
                        if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_CHR_SEL_MAN, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 2;
            }
        default:
            break;

        case 2:
                        choice = MdProcCall(12, 0);
                        if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
            if (sys->chrSelEnd[0] == FALSE && (playerSpr[0].mode == MDMINI_PLAYERSPR_NONE || playerSpr[0].mode == MDMINI_PLAYERSPR_SHRINK_END) && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                for (i = 0; i < 4; i++) {
                    Hu3DModelDispOff(model->mdlId[i + MDMODEL_FINGER_1P]);
                }
                for (i = 0; i < 4; i++) {
                    playerSpr[i].mode = MDMINI_PLAYERSPR_NONE;
                }
                MdSpriteDispSet(sprite, MDSPR_GRP_PLAYERNO, FALSE);
                MdSpriteDispSet(sprite, MDSPR_GRP_COMDIF, FALSE);
                for (i = 0; i < 4; i++) {
                    if (sys->chrSelEnd[i] == TRUE) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                    }
                }
                for (i = 0; i < 4; i++) {
                    MdRingDispSet(i, FALSE);
                }
                sys->subMode = 4;
                return;
            }
            for (i = 0; i < 4; i++) {
                if (sys->padEnable[i] == FALSE) {
                    continue;
                }
                if (playerSpr[i].mode == MDMINI_PLAYERSPR_NONE || playerSpr[i].mode == MDMINI_PLAYERSPR_GROW_END || playerSpr[i].mode == MDMINI_PLAYERSPR_SHRINK_END) {
                                        choice = fn_1_15590(i, FALSE);
                                        if (choice == TRUE) {
                        fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                        fn_1_153D0();
                    } else if ((HuPadBtnDown[i] & PAD_BUTTON_B) && sys->chrSelEnd[i] == TRUE) {
                        sys->chrSelEnd[i] = FALSE;
                        Hu3DModelDispOn(model->mdlId[i + MDMODEL_FINGER_1P]);
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                        MdRingModeSet(i, 4);
                    } else if ((HuPadBtnDown[i] & PAD_BUTTON_A) && sys->chrSelEnd[i] == FALSE) {
                        sys->chrSelEnd[i] = TRUE;
                        Hu3DModelDispOff(model->mdlId[i + MDMODEL_FINGER_1P]);
                        playerSpr[i].mode = MDMINI_PLAYERSPR_GROW_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_WIN], 0, 8, HU3D_MOTATTR_NONE);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT;
                        fn_1_17008(MDMINI_AUD_SE_CMN_CHRSEL);
                        fn_1_17008(sys->chrSel[i] + MDMINI_AUD_SE_CHR_MARIO);
                        MdRingModeSet(i, 1);
                        MdRingOfsSet(i, 0, 0, 0);
                        MdRingMdlSet(i, sys->chrSel[i] + MDMODEL_CAP_CHR_00);
                        MdRingScaleSet(i, 1.0);
                    }
                }
            }
            if (((sys->chrSelEnd[0] == TRUE && playerSpr[0].mode == MDMINI_PLAYERSPR_GROW_END) || sys->padEnable[0] == FALSE)
                && ((sys->chrSelEnd[1] == TRUE && playerSpr[1].mode == MDMINI_PLAYERSPR_GROW_END) || sys->padEnable[1] == FALSE)
                && ((sys->chrSelEnd[2] == TRUE && playerSpr[2].mode == MDMINI_PLAYERSPR_GROW_END) || sys->padEnable[2] == FALSE)
                && ((sys->chrSelEnd[3] == TRUE && playerSpr[3].mode == MDMINI_PLAYERSPR_GROW_END) || sys->padEnable[3] == FALSE)) {
                if (sys->playerNum == 3) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                    sys->subMode = 14;
                    return;
                }
                sys->selComNo = 0;
                fn_1_15BF4();
                fn_1_153D0();
                Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->x = 4;
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->y = 4;
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->z = 4;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                    MESS_MGMODE_SYS_CHR_SEL_COM,
                    (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum + sys->selComNo,
                    MDMESS_WIN_LIST_END);
                sys->subMode = 6;
                return;
            }
            break;

        case 4:
            for (i = 0; i < 4; i++) {
                Hu3DModelDispOff(model->mdlId[i + MDMODEL_FINGER_1P]);
            }
            MdSpriteDispSet(sprite, MDSPR_GRP_PLAYERNO, FALSE);
            sys->subMode = 5;
            return;

        case 5:
                        choice = MdProcCall(5, 1);
                        if (choice == TRUE) {
                MdProcCall(0, 0);
                fn_1_14C2C();
                sys->prevPlayerNum = sys->playerNum;
                sys->subMode = 6;
                sys->flowMode = 1;
                return;
            }
            break;

        case 6:
            if (sys->selComNo == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                for (i = 0; i < 4; i++) {
                    if (sys->chrSelEnd[i] == TRUE) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(i, 4);
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        sys->chrSelEnd[i] = FALSE;
                    }
                }
                Hu3DModelDispOff(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_CHR_SEL_MAN, MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                sys->subMode = 7;
                return;
            }
                        choice = fn_1_15590(sys->comPlayerNo[sys->selComNo], TRUE);
                        if (choice == TRUE) {
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                fn_1_153D0();
                return;
            }
            if ((HuPadBtnDown[0] & PAD_BUTTON_B) && sys->selComNo > 0) {
                Hu3DModelDispOff(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                sys->selComNo--;
                Hu3DMotionShiftSet(model->mdlId[sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMODEL_MARIO], model->motId[(sys->chrSel[sys->comPlayerNo[sys->selComNo]] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                chr[sys->chrSel[sys->comPlayerNo[sys->selComNo]]].mode = MDMINI_CHR_SELECT_WAIT;
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                MdRingModeSet(sys->comPlayerNo[sys->selComNo], 4);
                playerSpr[sys->comPlayerNo[sys->selComNo]].mode = MDMINI_PLAYERSPR_SHRINK_START;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                    MESS_MGMODE_SYS_CHR_SEL_COM,
                    (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum - sys->selComNo,
                    MDMESS_WIN_LIST_END);
                sys->subMode = 15;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                playerSpr[sys->comPlayerNo[sys->selComNo]].mode = MDMINI_PLAYERSPR_GROW_START;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_DIF_SEL, MDMESS_WIN_LIST_END);
                Hu3DModelDispOff(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                Hu3DMotionShiftSet(model->mdlId[sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMODEL_MARIO],
                    model->motId[(sys->chrSel[sys->comPlayerNo[sys->selComNo]] * 2) + MDMODEL_MOT_MARIO_WIN],
                    0,
                    8,
                    HU3D_MOTATTR_NONE);
                chr[sys->chrSel[sys->comPlayerNo[sys->selComNo]]].mode = MDMINI_CHR_SELECT;
                MdRingModeSet(sys->comPlayerNo[sys->selComNo], 1);
                MdRingOfsSet(sys->comPlayerNo[sys->selComNo], 0, 0, 0);
                MdRingMdlSet(sys->comPlayerNo[sys->selComNo], sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMODEL_CAP_CHR_00);
                MdRingScaleSet(sys->comPlayerNo[sys->selComNo], 1.0);
                fn_1_17008(MDMINI_AUD_SE_CMN_CHRSEL);
                fn_1_17008(sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMINI_AUD_SE_CHR_MARIO);
                sys->subMode = 8;
                return;
            }
            break;

        case 7:
            if (playerSpr[0].mode == MDMINI_PLAYERSPR_SHRINK_END) {
                sys->subMode = 2;
                return;
            }
            break;

        case 8:
            if (playerSpr[sys->comPlayerNo[sys->selComNo]].mode == MDMINI_PLAYERSPR_GROW_END) {
                sys->subMode = 9;
                return;
            }
            break;

        case 9:
                        if (MdProcCall(2, 4) == TRUE) {
                MdProcCall(0, 0);
                HuSprAttrSet(sprite->grpId[MDSPR_GRP_PLAYERNO], (int)sys->comPlayerNo[sys->selComNo], HUSPR_ATTR_DISPOFF);
                HuSprAttrReset(sprite->grpId[MDSPR_GRP_COMDIF], (int)sys->comPlayerNo[sys->selComNo], HUSPR_ATTR_DISPOFF);
                fn_1_153D0();
                sys->subMode = 10;
                return;
            }
            break;

        case 10:
            if (GW_UNLOCKED(GwCommon.veryHardUnlock) == TRUE) {
                difMax = 4;
            } else {
                difMax = 3;
            }
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->comDif[sys->comPlayerNo[sys->selComNo]] == -1) {
                        sys->comDif[sys->comPlayerNo[sys->selComNo]] = difMax - 1;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->comDif[sys->comPlayerNo[sys->selComNo]] = ++sys->comDif[sys->comPlayerNo[sys->selComNo]] % difMax;
                    sys->cursorDir = 1;
                }
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                fn_1_153D0();
                HuSprBankSet(sprite->grpId[MDSPR_GRP_COMDIF], (int)sys->comPlayerNo[sys->selComNo], sys->comDif[sys->comPlayerNo[sys->selComNo]]);
                sys->subMode = 11;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                playerSpr[sys->comPlayerNo[sys->selComNo]].mode = MDMINI_PLAYERSPR_SHRINK_START;
                Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                Hu3DMotionShiftSet(model->mdlId[sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMODEL_MARIO], model->motId[(sys->chrSel[sys->comPlayerNo[sys->selComNo]] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                chr[sys->chrSel[sys->comPlayerNo[sys->selComNo]]].mode = MDMINI_CHR_SELECT_WAIT;
                MdRingModeSet(sys->comPlayerNo[sys->selComNo], 4);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                    MESS_MGMODE_SYS_CHR_SEL_COM,
                    (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum - sys->selComNo,
                    MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                sys->subMode = 12;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                sys->chrSelEnd[sys->comPlayerNo[sys->selComNo]] = TRUE;
                if (sys->selComNo + 1 < (3 - sys->playerNum)) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                        MESS_MGMODE_SYS_CHR_SEL_COM,
                        (MESS_MGMODE_SYS_PLAYER_NUM_1 + 1) - sys->playerNum - sys->selComNo,
                        MDMESS_WIN_LIST_END);
                    fn_1_17008(MDMINI_AUD_SE_CMN_CHRSEL);
                } else {
                    fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                    star->motNext = 3;
                }
                sys->subMode = 13;
                return;
            }
            break;

        case 11:
                        if (MdProcCall(2, sys->cursorDir + 6) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 10;
                return;
            }
            break;

        case 12:
                        if (MdProcCall(2, 5) == TRUE) {
                MdProcCall(0, 0);
                Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                sys->subMode = 6;
                return;
            }
            break;

        case 13:
                        if (MdProcCall(2, 5) == TRUE) {
                MdProcCall(0, 0);
                sys->selComNo++;
                if (sys->selComNo < 3 - sys->playerNum) {
                    fn_1_15BF4();
                    fn_1_153D0();
                    Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                    model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->x = 4;
                    model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->y = 4;
                    model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->z = 4;
                    sys->subMode = 6;
                    return;
                } else if (sys->selComNo >= 3 - sys->playerNum) {
                    sys->subMode = 14;
                    return;
                }
            }
            break;

        case 14:
                        if (MdProcCall(5, 2) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 3;
                return;
            }
            break;

        case 15:
            if (playerSpr[sys->comPlayerNo[sys->selComNo]].mode == MDMINI_PLAYERSPR_SHRINK_END) {
                Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                sys->chrSelEnd[sys->comPlayerNo[sys->selComNo]] = FALSE;
                fn_1_153D0();
                sys->subMode = 6;
            }
            break;
    }
}

void fn_1_5558(void)
{
    int i; //r31
    MDMESS_WORK *mess; //r30
    MDMODEL_WORK *model; //r29
    int choice; //r28
    MDMINI_STAR *star; //r27
    MDSPRITE_WORK *sprite; //r26
    HuVec2f *scale; //r25
    MDMINI_PLAYERSPR *playerSpr; //r24
    MDMINI_CHR *chr; //r23
    float motTime; //f31

    model = sys->model;
    sprite = sys->sprite;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->selGenre = 0;
            fn_1_16358();
            sys->subMode = 1;
            return;

        case 1:
            choice = MdProcCall(6, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
        default:
            break;

        case 2:
            choice = MdProcCall(2, 8);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selGenre + MESS_MGMODE_SYS_MGFREE, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_OPTION_ENTER, MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
#ifdef TARGET_PC
            {
                extern void host_test_note(const char *key, int val);   /* test scripts: the list of ways to play reads input */
                host_test_note("minisel", sys->selGenre);
            }
            PortTouchPick3D(PORT_TOUCH_ID_LIST, sys->selGenre, &sys->model->posP[MDMODEL_CAPMODE_START], 6, -6, 0, 80, 80, sys->camera->camera[MDCAMERA_MAIN].bit, PORT_TOUCH_CONFIRM);
#endif
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                sys->prevSelGenre = sys->selGenre;
                if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->selGenre = (++sys->selGenre) % 6;
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->selGenre == -1) {
                        sys->selGenre = 5;
                    }
                    sys->cursorDir = 1;
                }
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selGenre + MESS_MGMODE_SYS_MGFREE, MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                sys->subMode = 4;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                sys->subMode = 5;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                if (sys->genreEnable[sys->selGenre] == TRUE) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                    fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                    sys->subMode = 8;
                    return;
                }
                fn_1_17008(MDMINI_AUD_SE_MENU_MOVE);
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_X) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_QUIT, MDMESS_WIN_LIST_END);
                while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selGenre + MESS_MGMODE_SYS_MGFREE, MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_OPTION_ENTER, MDMESS_WIN_LIST_END);
                    return;
                } else if (choice == 0) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                    MdProcWait(2, 9);
                    MdProcCall(0, 0);
                    MdProcWait(3, 1);
                    MdProcCall(0, 0);
                    sys->loadState = MD_LOAD_STATE_BOARD_LOAD;
                    sys->loadDir = DATA_mdsel;
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    fn_1_17008(MDMINI_AUD_MUS_STOP);
                    WipeWait();
                    while (sys->loadState != MD_LOAD_STATE_LOAD) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_RETURN;
                    sys->nextDll = DLL_mdseldll;
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                    return;
                }
            }
            break;

        case 4:
            choice = MdProcCall(6, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 5:
            choice = MdProcCall(2, 9);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 6;
                return;
            }
            break;

        case 6:
            choice = MdProcCall(6, 2);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 7;
                return;
            }
            break;

        case 7:
            choice = MdProcCall(5, 3);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                if (sys->playerNum == 3) {
                    sys->selComNo = 0;
                    for (i = 0; i < 4; i++) {
                        sys->chrSelEnd[i] = FALSE;
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(i, 4);
                    }
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_CHR_SEL_MAN, MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                    sys->subMode = 2;
                    sys->flowMode = 2;
                    return;
                }
                sys->selComNo = 0;
                for (i = 0; i < 3; i++) {
                    if (sys->comPlayerNo[i] != -1) {
                        sys->chrSelEnd[sys->comPlayerNo[i]] = FALSE;
                        playerSpr[sys->comPlayerNo[i]].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[sys->comPlayerNo[i]] + MDMODEL_MARIO], model->motId[(sys->chrSel[sys->comPlayerNo[i]] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[sys->comPlayerNo[i]]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(sys->comPlayerNo[i], 4);
                    }
                }
                fn_1_15BF4();
                fn_1_153D0();
                Hu3DModelDispOn(model->mdlId[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]);
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->x = 4;
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->y = 4;
                model->scaleP[sys->comPlayerNo[sys->selComNo] + MDMODEL_FINGER_1P]->z = 4;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE,
                    MESS_MGMODE_SYS_CHR_SEL_COM,
                    (MESS_MGMODE_SYS_PLAYER_NUM_1 + 2) - sys->playerNum + sys->selComNo,
                    MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 6;
                sys->flowMode = 2;
                return;
            }
            break;

        case 8:
            choice = MdProcCall(2, 9);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 9;
                return;
            }
            break;

        case 9:
            choice = MdProcCall(6, 3);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                if (sys->selGenre == 1) {
                    sys->subMode = 0;
                    sys->flowMode = 4;
                    return;
                }
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_CONFIRM, MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_STAR_CONFIRM);
                sys->subMode = 10;
                return;
            }
            break;

        case 10:
            if (MdMessWinCheck(mess, MDMESS_WIN_MAIN) == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_RESET, MDMESS_WIN_LIST_END);
                    sys->subMode = 11;
                    return;
                } else if (choice == 0) {
                    MdProcCall(0, 0);
                    fn_1_16978();
                    if (sys->selGenre == 2) {
                        _SetFlag(FLAG_MG_CIRCUIT);
                        MBPartySaveInit(8);
                    }
                    if (sys->selGenre == 2) {
                        sys->loadState = MD_LOAD_STATE_CHAR_LOAD;
                    } else {
                        sys->loadState = MD_LOAD_STATE_WAIT;
                        sys->loadDir = lbl_1_data_160[sys->selGenre];
                    }
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_MG_START, MDMESS_WIN_LIST_END);
                    while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                        HuPrcVSleep();
                    }
                    MdProcWait(13, 1);
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 55);
                    fn_1_17008(MDMINI_AUD_MUS_STOP);
                    fn_1_17008(MDMINI_AUD_UNK10);
                    while (WipeCheckEnd()) {
                        MdProcCall(13, 1);
                        HuPrcVSleep();
                    }
                    while (sys->loadState != MD_LOAD_STATE_LOAD) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_CALL;
                    sys->nextDll = lbl_1_data_148[sys->selGenre];
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                    return;
                }
            }
            break;

        case 11:
            if (MdMessWinCheck(mess, MDMESS_WIN_MAIN) == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    star->motNext = 3;
                    sys->subMode = 12;
                    return;
                } else if (choice == 0) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    star->mode = 11;
                    star->motNext = 3;
                    for (i = 0; i < 4; i++) {
                        sys->chrSelEnd[i] = FALSE;
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(i, 4);
                    }
                    sys->subMode = 13;
                    return;
                }
            }
            break;

        case 12:
            choice = MdProcCall(6, 4);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
                return;
            }
            break;

        case 13:
            choice = MdProcCall(10, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                fn_1_14C2C();
                sys->prevPlayerNum = sys->playerNum;
                sys->subMode = 6;
                sys->flowMode = 1;
                return;
            }
            break;

        case 50:
            MdProcCall(0, 0);
            fn_1_14E24();
            fn_1_14FD0();
            fn_1_152D4();
            MdProcCall(5, 4);
            MdProcCall(0, 0);
            for (i = 0; i < 4; i++) {
                motTime = Hu3DMotionMotionMaxTimeGet(model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_WIN]);
                Hu3DModelAttrReset(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSpeedSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], 1.0f);
                Hu3DMotionSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_WIN]);
                Hu3DMotionTimeSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], motTime);
                chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT;
            }
            for (i = 0; i < 4; i++) {
                MdRingModeSet(i, 1);
                MdRingOfsSet(i, 0, 0, 0);
                MdRingMdlSet(i, sys->chrSel[i] + MDMODEL_CAP_CHR_00);
                MdRingScaleSet(i, 1.0);
            }
            for (i = 0; i < 4; i++) {
                playerSpr[i].mode = MDMINI_PLAYERSPR_GROW_END;
                HuSprAttrReset(sprite->grpId[MDSPR_GRP_PLAYERNO], i, HUSPR_ATTR_DISPOFF);
                scale = MdSpriteScaleGet(sprite, MDSPR_GRP_PLAYERNO, i);
                scale->x = scale->y = 1;
            }
            for (i = 0; i < 3; i++) {
                if (sys->comPlayerNo[i] != -1) {
                    HuSprAttrSet(sprite->grpId[MDSPR_GRP_PLAYERNO], (int)sys->comPlayerNo[i], HUSPR_ATTR_DISPOFF);
                    HuSprAttrReset(sprite->grpId[MDSPR_GRP_COMDIF], (int)sys->comPlayerNo[i], HUSPR_ATTR_DISPOFF);
                    scale = MdSpriteScaleGet(sprite, MDSPR_GRP_COMDIF, (int)sys->comPlayerNo[i]);
                    scale->x = scale->y = 1;
                    HuSprBankSet(sprite->grpId[MDSPR_GRP_COMDIF], (int)sys->comPlayerNo[i], sys->comDif[sys->comPlayerNo[i]]);
                }
            }
            fn_1_153D0();
            star->mode = 10;
            star->motNext = 1;
            fn_1_17008(MDMINI_AUD_MUS_START);
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            sys->subMode = 51;
            return;

        case 51:
            choice = WipeCheckEnd();
            if (choice == 0) {
                sys->subMode = 52;
                return;
            }
            break;

        case 52:
            choice = MdProcCall(3, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                MdMessWinOpen(mess, MDMESS_WIN_MAIN, MDMESS_WIN_NOSPEAKER, 0, 0, 0, 32, 372, 512, 64, 0);
                MdMessWinOpen(mess, MDMESS_WIN_HELP, MDMESS_WIN_NOSPEAKER, 0, 0, 1, 32, 340, 512, 32, 0);
                MdMessWinSpeedSet(mess, MDMESS_WIN_HELP, 0);
                MdMessWinAttrSet(mess, MDMESS_WIN_MAIN, HUWIN_ATTR_ALIGN_CENTER);
                MdMessWinAttrSet(mess, MDMESS_WIN_HELP, HUWIN_ATTR_ALIGN_CENTER);
                MdMessWinPad1Set(mess, MDMESS_WIN_MAIN);
                sys->selGenre = 0;
                fn_1_16358();
                sys->subMode = 53;
                return;
            }
            break;

        case 53:
            choice = MdProcCall(6, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 54;
                return;
            }
            break;

        case 54:
            choice = MdProcCall(2, 8);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selGenre + MESS_MGMODE_SYS_MGFREE, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_OPTION_ENTER, MDMESS_WIN_LIST_END);
                star->motNext = 2;
                sys->subMode = 3;
            }
            break;
    }
}

void fn_1_6FB8(void)
{
    MDMODEL_WORK *model; //r28
    MDMESS_WORK *mess; //r30
    MDMINI_STAR *star; //r29
    int choice; //r27

    MDMINI_CHR *chr; //sp+0x8

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->selMatchMode = 0;
            Hu3DAnmNoSet(model->animId[4], sys->selMatchMode);
            sys->subMode = 1;
            return;

        case 1:
            choice = MdProcCall(7, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
        default:
            break;

        case 2:
            choice = MdProcCall(2, 12);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selMatchMode + MESS_MGMODE_SYS_MGMATCH_MODE_3, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->selMatchMode == -1) {
                        sys->selMatchMode = 2;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->selMatchMode = (++sys->selMatchMode) % 3;
                    sys->cursorDir = 1;
                }
                Hu3DAnmNoSet(model->animId[4], sys->selMatchMode);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, sys->selMatchMode + MESS_MGMODE_SYS_MGMATCH_MODE_3, MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                sys->subMode = 4;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                sys->subMode = 5;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                sys->subMode = 8;
                return;
            }
            break;

        case 4:
            choice = MdProcCall(7, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 5:
            choice = MdProcCall(2, 13);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 6;
                return;
            }
            break;

        case 6:
            choice = MdProcCall(7, 2);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 7;
                return;
            }
            break;

        case 7:
            choice = MdProcCall(6, 4);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
                sys->flowMode = 3;
                return;
            }
            break;

        case 8:
            choice = MdProcCall(2, 13);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 9;
                return;
            }
            break;

        case 9:
            choice = MdProcCall(7, 3);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 5;
            }
            break;
    }
}

void fn_1_7638(void)
{
    int choice; //r31
    int i; //r28
    MDMESS_WORK *mess; //r30
    MDMINI_STAR *star; //r29
    MDMODEL_WORK *model; //r27
    MDMINI_PLAYERSPR *playerSpr; //r26
    MDMINI_CHR *chr; //r25

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->selTourMode = 0;
            Hu3DAnmNoSet(model->animId[5], sys->selTourMode);
            sys->subMode = 1;
            return;

        case 1:
            choice = MdProcCall(8, 0);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
        default:
            break;

        case 2:
            choice = MdProcCall(2, 16);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_GENRE_SEL, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->selTourMode == -1) {
                        sys->selTourMode = 2;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->selTourMode = (++sys->selTourMode) % 3;
                    sys->cursorDir = 1;
                }
                Hu3DAnmNoSet(model->animId[5], sys->selTourMode);
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                sys->subMode = 4;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                sys->subMode = 5;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 2;
                MdProcWait(2, 17);
                MdProcCall(0, 0);
                MdProcWait(8, 3);
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 6;
                return;
            }
            break;

        case 4:
            choice = MdProcCall(8, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 5:
            choice = MdProcCall(2, 17);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 6;
                return;
            }
            break;

        case 6:
            choice = MdProcCall(8, 2);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 7;
                return;
            }
            break;

        case 7:
            choice = MdProcCall(7, 4);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
                sys->flowMode = 4;
                return;
            }
            break;

        case 8:
            choice = MdProcCall(2, 17);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 9;
                return;
            }
            break;

        case 9:
            choice = MdProcCall(8, 3);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_CONFIRM, MDMESS_WIN_LIST_END);
                fn_1_17008(MDMINI_AUD_SE_STAR_CONFIRM);
                sys->subMode = 10;
                return;
            }
            break;

        case 10:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if (choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_RESET, MDMESS_WIN_LIST_END);
                    sys->subMode = 11;
                    return;
                } else if (choice == 0) {
                    sys->loadState = MD_LOAD_STATE_WAIT;
                    sys->loadDir = lbl_1_data_160[sys->selGenre];
                    fn_1_16978();
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_MG_START, MDMESS_WIN_LIST_END);
                    while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                        HuPrcVSleep();
                    }
                    MdProcWait(13, 0);
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 55);
                    fn_1_17008(MDMINI_AUD_MUS_STOP);
                    fn_1_17008(MDMINI_AUD_UNK10);
                    HuPrcVSleep();
                    while (WipeCheckEnd()) {
                        MdProcCall(13, 0);
                        HuPrcVSleep();
                    }
                    while (sys->loadState != MD_LOAD_STATE_LOAD) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_CALL;
                    sys->nextDll = lbl_1_data_148[sys->selGenre];
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                    return;
                }
            }
            break;

        case 11:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if (choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    star->motNext = 3;
                    sys->subMode = 13;
                    return;
                } else if (choice == 0) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    star->mode = 11;
                    star->motNext = 2;
                    for (i = 0; i < 4; i++) {
                        sys->chrSelEnd[i] = FALSE;
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(i, 4);
                    }
                    sys->subMode = 12;
                    return;
                }
            }
            break;

        case 12:
            choice = MdProcCall(10, 1);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                fn_1_14C2C();
                sys->prevPlayerNum = sys->playerNum;
                sys->subMode = 6;
                sys->flowMode = 1;
                return;
            }
            break;

        case 13:
            choice = MdProcCall(8, 4);
            if (choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
            break;
    }
}

void fn_1_81E0(void)
{
    int i; //r31
    MDMESS_WORK *mess; //r30
    MDMINI_STAR *star; //r29
    MDMODEL_WORK *model; //r28
    int choice; //r27
    MDMINI_PLAYERSPR *playerSpr; //r26
    MDMINI_CHR *chr; //r25

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch (sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            if (sys->selTourMode == 0) {
                MdProcWait(11, 0);
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            if (sys->selTourMode == 2) {
                sys->teamOrderNo = 0;
                fn_1_15DE8();
                fn_1_16168();
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_TEAM_SEL, MDMESS_WIN_LIST_END);
                for (i = 0; i < 4; i++) {
                    if (sys->teamOrder[i] < 2) {
                        MdRingModeSet(i, 9);
                    } else {
                        MdRingModeSet(i, 11);
                    }
                }
                MdProcWait(5, 5);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                MdProcWait(2, 20);
                MdProcCall(0, 0);
                sys->subMode = 1;
                return;
            }
            if (sys->selTourMode == 1) {
                sys->tourOrderNo = 0;
                fn_1_161B8();
                fn_1_16308();
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_TEAM_SEL, MDMESS_WIN_LIST_END);
                for (i = 0; i < 4; i++) {
                    if (sys->tourOrder[i] < 1) {
                        MdRingModeSet(i, 9);
                    } else {
                        MdRingModeSet(i, 11);
                    }
                }
                MdProcWait(5, 8);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                MdProcWait(2, 20);
                MdProcCall(0, 0);
                sys->subMode = 2;
                return;
            }
            break;

        case 1:
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->teamOrderNo == -1) {
                        sys->teamOrderNo = 2;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->teamOrderNo = (++sys->teamOrderNo) % 3;
                    sys->cursorDir = 1;
                }
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                fn_1_16168();
                fn_1_15DE8();
                for (i = 0; i < 4; i++) {
                    if (sys->teamOrder[i] < 2) {
                        MdRingModeSet(i, 9);
                    } else {
                        MdRingModeSet(i, 11);
                    }
                }
                MdProcWait(5, 7);
                MdProcCall(0, 0);
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 3;
                MdProcWait(2, 21);
                MdProcCall(0, 0);
                for (i = 0; i < 4; i++) {
                    MdRingModeSet(i, 13);
                }
                MdProcWait(5, 6);
                MdProcCall(0, 0);
                Hu3DAnmNoSet(model->animId[5], sys->selTourMode);
                MdProcWait(8, 4);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_GENRE_SEL, MDMESS_WIN_LIST_END);
                star->motNext = 2;
                MdProcWait(2, 16);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                sys->flowMode = 5;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 3;
                MdProcWait(2, 21);
                MdProcCall(0, 0);
                MdProcWait(11, 0);
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 2:
            if ((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if (sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if (--sys->tourOrderNo == -1) {
                        sys->tourOrderNo = 3;
                    }
                    sys->cursorDir = 0;
                } else if (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->tourOrderNo = (++sys->tourOrderNo) % 4;
                    sys->cursorDir = 1;
                }
                fn_1_17008(MDMINI_AUD_SE_CMN_MOVE);
                fn_1_16308();
                fn_1_161B8();
                for (i = 0; i < 4; i++) {
                    if (sys->tourOrder[i] < 1) {
                        MdRingModeSet(i, 9);
                    } else {
                        MdRingModeSet(i, 11);
                    }
                }
                MdProcWait(5, 10);
                MdProcCall(0, 0);
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CANCEL);
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 3;
                MdProcWait(2, 21);
                MdProcCall(0, 0);
                for (i = 0; i < 4; i++) {
                    MdRingModeSet(i, 13);
                }
                MdProcWait(5, 9);
                MdProcCall(0, 0);
                Hu3DAnmNoSet(model->animId[5], sys->selTourMode);
                MdProcWait(8, 4);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_GENRE_SEL, MDMESS_WIN_LIST_END);
                star->motNext = 2;
                MdProcWait(2, 16);
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                sys->flowMode = 5;
                return;
            }
            if (HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_17008(MDMINI_AUD_SE_CMN_CONFIRM);
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                star->motNext = 3;
                MdProcWait(2, 21);
                MdProcCall(0, 0);
                MdProcWait(11, 0);
                MdProcCall(0, 0);
                sys->subMode = 3;
                return;
            }
            break;

        case 3:
            star->motNext = 2;
            MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_CONFIRM, MDMESS_WIN_LIST_END);
            fn_1_17008(MDMINI_AUD_SE_STAR_CONFIRM);
            while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                HuPrcVSleep();
            }
            choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
            if (choice == -1 || choice == 1) {
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_MGMODE_SYS_RESET, MDMESS_WIN_LIST_END);
                while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if (choice == -1 || choice == 1) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    if (sys->selTourMode == 0) {
                        MdProcWait(11, 1);
                        MdProcCall(0, 0);
                        MdProcWait(8, 4);
                        MdProcCall(0, 0);
                        MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_GENRE_SEL, MDMESS_WIN_LIST_END);
                        star->motNext = 2;
                        MdProcWait(2, 16);
                        MdProcCall(0, 0);
                        MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                        sys->subMode = 3;
                        sys->flowMode = 5;
                        return;
                    }
                    if (sys->selTourMode == 2) {
                        MdProcWait(11, 1);
                        MdProcCall(0, 0);
                        star->motNext = 2;
                        MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_TEAM_SEL, MDMESS_WIN_LIST_END);
                        MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                        MdProcWait(2, 20);
                        MdProcCall(0, 0);
                        sys->subMode = 1;
                        return;
                    }
                    if (sys->selTourMode == 1) {
                        MdProcWait(11, 1);
                        MdProcCall(0, 0);
                        star->motNext = 2;
                        MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_TEAM_SEL, MDMESS_WIN_LIST_END);
                        MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                        MdProcWait(2, 20);
                        MdProcCall(0, 0);
                        sys->subMode = 2;
                        return;
                    }
                } else if (choice == 0) {
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    star->mode = 11;
                    star->motNext = 2;
                    for (i = 0; i < 4; i++) {
                        sys->chrSelEnd[i] = FALSE;
                        playerSpr[i].mode = MDMINI_PLAYERSPR_SHRINK_START;
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], model->motId[(sys->chrSel[i] * 2) + MDMODEL_MOT_MARIO_IDLE], 0, 16, HU3D_MOTATTR_LOOP);
                        chr[sys->chrSel[i]].mode = MDMINI_CHR_SELECT_WAIT;
                        MdRingModeSet(i, 4);
                    }
                    MdProcWait(10, 1);
                    MdProcCall(0, 0);
                    fn_1_14C2C();
                    sys->prevPlayerNum = sys->playerNum;
                    sys->subMode = 6;
                    sys->flowMode = 1;
                    return;
                }
            } else if (choice == 0) {
                sys->loadState = MD_LOAD_STATE_WAIT;
                sys->loadDir = lbl_1_data_160[sys->selGenre];
                fn_1_16978();
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_MGMODE_SYS_MG_START, MDMESS_WIN_LIST_END);
                while (!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                MdProcWait(13, 0);
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 55);
                fn_1_17008(MDMINI_AUD_MUS_STOP);
                fn_1_17008(MDMINI_AUD_UNK10);
                HuPrcVSleep();
                while (WipeCheckEnd()) {
                    MdProcCall(13, 0);
                    HuPrcVSleep();
                }
                while (sys->loadState != MD_LOAD_STATE_LOAD) {
                    HuPrcVSleep();
                }
                omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                sys->ovlCallMode = MD_OVLCALL_CALL;
                sys->nextDll = lbl_1_data_148[sys->selGenre];
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;
    }
}

BOOL fn_1_9714(int param)
{
    sys->unk3CC = FALSE;
    sys->unk3D0 = FALSE;
    sys->unk3D4 = FALSE;
    sys->unk3D8 = FALSE;
    sys->unk3DC = FALSE;
    sys->unk3E0 = FALSE;
    sys->procTime = 0.0f;
    sys->procOfsTime = 0.0f;
    sys->cameraTime = 0.0f;
    sys->cameraTotalTime = 0.0f;
    sys->time3FC = 0.0f;
    sys->time400 = 0.0f;
    sys->time404 = 0.0f;
    sys->procT = 0.0f;
    sys->procOfsT = 0.0f;
    sys->cameraT = 0.0f;
    sys->cameraTotalT = 0.0f;
    sys->t418 = 0.0f;
    sys->t41C = 0.0f;
    sys->t420 = 0.0f;
    return FALSE;
}

BOOL fn_1_991C(int param)
{
    MDMINI_LERP_DATA *lerpP;
    MDCAMERA_WORK *cameraWork;
    MDCAMERA *camera;

    static MDMINI_LERP_DATA lerpData[1] = {
        {
            { 90, 0, 1920 },
            { 0, 0, 0 },
            { 90, 0, 500 },
            { 0, 150, 0 },
            MDMATH_OSC_90,
            60
        }
    };

    cameraWork = sys->camera;
    camera = &cameraWork->camera[MDCAMERA_MAIN];
    lerpP = &lerpData[param];
    MdMathOscillate(lerpP->type, &sys->cameraTime, &sys->cameraT, lerpP->step);
    MdMathOscillate(MDMATH_OSC_180, &sys->cameraTotalTime, &sys->cameraTotalT, lerpP->step);
    MdMathLerp(&camera->hvr.x, lerpP->hvrA.x, lerpP->hvrB.x, sys->cameraT);
    MdMathLerp(&camera->hvr.y, lerpP->hvrA.y, lerpP->hvrB.y, sys->cameraT);
    MdMathLerp(&camera->hvr.z, lerpP->hvrA.z, lerpP->hvrB.z, sys->cameraT);
    MdMathLerp(&camera->center.x, lerpP->centerA.x, lerpP->centerB.x, sys->cameraT);
    MdMathLerp(&camera->center.y, lerpP->centerA.y, lerpP->centerB.y, sys->cameraT);
    MdMathLerp(&camera->center.z, lerpP->centerA.z, lerpP->centerB.z, sys->cameraT);
    // ORIGINAL BUG: tests procTime (never advanced here) instead of cameraTotalTime
    if (sys->procTime >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_9AC8(int param)
{
    HuVec2f *sprPos; //r29
    HuVec2f *sprScale; //r30
    HUSPRGRPID grpId; //r26
    MDSPRITE_WORK *sprite; //r28
    MDCAMERA_WORK *camera; //r27
    MDMODEL_WORK *model; //r25

    static HuVecF pos[4];

    HuVecF pos2D;
    HuVecF pos3D;

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_CURSOR_UDLR];
    if (!sys->unk3D0) {
        if (param >= 0 && param <= 3) {
            pos3D.x = 0;
            pos3D.y = 176.8f;
            pos3D.z = -580.0f;
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 192;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = pos2D.x + 192;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        } else if (param >= 4 && param <= 7) {
            pos3D = *model->posP[sys->chrSel[sys->comPlayerNo[sys->selComNo]] + MDMODEL_CAP_CHR_00];
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos2D.y -= 44.0f;
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 46;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = (pos2D.x + 46) - 3;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        } else if (param >= 8 && param <= 11) {
            pos3D.x = 0;
            pos3D.y = 180.0f;
            pos3D.z = -200.0f;
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 96;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = pos2D.x + 96;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        } else if (param >= 12 && param <= 15) {
            pos3D = *model->posP[MDMODEL_UNK37];
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 80;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = pos2D.x + 80;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        } else if (param >= 16 && param <= 19) {
            pos3D = *model->posP[MDMODEL_UNK38];
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 80;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = pos2D.x + 80;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        } else if (param >= 20 && param <= 23) {
            pos3D.x = -460.0f;
            pos3D.y = 120.0f;
            pos3D.z = -600.0f;
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[0].x = -64.0f;
            pos[0].y = pos2D.y;
            pos[0].z = 0;
            pos[1].x = pos2D.x - 64;
            pos[1].y = pos2D.y;
            pos[1].z = 0;
            pos3D.x = 460.0f;
            pos3D.y = 120.0f;
            pos3D.z = -600.0f;
            Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
            pos[2].x = 640.0f;
            pos[2].y = pos2D.y;
            pos[2].z = 0;
            pos[3].x = pos2D.x + 64;
            pos[3].y = pos2D.y;
            pos[3].z = 0;
        }
        if (param == 0 || param == 4 || param == 8 || param == 12 || param == 16 || param == 20) {
HuSprGrpPosSet(grpId, 0, 0);
                sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
                sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
                sprPos->x = pos[0].x;
                sprPos->y = pos[0].y;
                if (param == 4) {
                    sprScale->x = sprScale->y = 0.7f;
                } else {
                    sprScale->x = sprScale->y = 1.0f;
                }
                HuSprDispOn(grpId, 0);
                sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
                sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
                sprPos->x = pos[2].x;
                sprPos->y = pos[2].y;
                if (param == 4) {
                    sprScale->x = sprScale->y = 0.7f;
                } else {
                    sprScale->x = sprScale->y = 1.0f;
                }
                HuSprDispOn(grpId, 1);
        } else if (param == 2 || param == 6 || param == 10 || param == 14 || param == 18 || param == 22) {
sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
                sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
                sprPos->x = pos[1].x;
                sprPos->y = pos[1].y;
                if (param == 6) {
                    sprScale->x = sprScale->y = 0.7f;
                } else {
                    sprScale->x = sprScale->y = 1.0f;
                }
                HuSprTPLvlSet(grpId, 4, 0.0f);
                HuSprDispOn(grpId, 4);
        } else if (param == 3 || param == 7 || param == 11 || param == 15 || param == 19 || param == 23) {
sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
                sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
                sprPos->x = pos[3].x;
                sprPos->y = pos[3].y;
                if (param == 7) {
                    sprScale->x = sprScale->y = 0.7f;
                } else {
                    sprScale->x = sprScale->y = 1.0f;
                }
                HuSprTPLvlSet(grpId, 5, 0.0f);
                HuSprDispOn(grpId, 5);
        }
        sys->unk3D0 = TRUE;
    }
    if (param == 0 || param == 4 || param == 8 || param == 12 || param == 16 || param == 20) {
MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 15.0f);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
            MdMathLerp(&sprPos->x, pos[0].x, pos[1].x, sys->t418);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
            MdMathLerp(&sprPos->x, pos[2].x, pos[3].x, sys->t418);
    } else if (param == 1 || param == 5 || param == 9 || param == 13 || param == 17 || param == 21) {
MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 15.0f);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
            MdMathLerp(&sprPos->x, pos[1].x, pos[0].x, sys->t418);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
            MdMathLerp(&sprPos->x, pos[3].x, pos[2].x, sys->t418);
    } else if (param == 2 || param == 6 || param == 10 || param == 14 || param == 18 || param == 22) {
MdMathOscillate(MDMATH_OSC_180, &sys->time3FC, &sys->t418, 15.0f);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
            sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
            MdMathLerp(&sprPos->x, pos[1].x, pos[1].x - 24.0f, sys->t418);
            if (param == 6) {
                MdMathLerp(&sprScale->x, 0.7f, 1.0f, sys->t418);
                MdMathLerp(&sprScale->y, 0.7f, 1.0f, sys->t418);
            } else {
                MdMathLerp(&sprScale->x, 1.0f, 1.5f, sys->t418);
                MdMathLerp(&sprScale->y, 1.0f, 1.5f, sys->t418);
            }
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
            sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
            MdMathLerp(&sprPos->x, pos[1].x, pos[1].x - 24.0f, sys->t418);
            MdMathLerp(&sprScale->x, 1.0f, 1.5f, sys->t418);
            MdMathLerp(&sprScale->y, 1.0f, 1.5f, sys->t418);
            HuSprTPLvlSet(grpId, 4, sys->t418);
    } else if (param == 3 || param == 7 || param == 11 || param == 15 || param == 19 || param == 23) {
MdMathOscillate(MDMATH_OSC_180, &sys->time3FC, &sys->t418, 15.0f);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
            sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
            MdMathLerp(&sprPos->x, pos[3].x, pos[3].x + 24.0f, sys->t418);
            if (param == 7) {
                MdMathLerp(&sprScale->x, 0.7f, 1.0f, sys->t418);
                MdMathLerp(&sprScale->y, 0.7f, 1.0f, sys->t418);
            } else {
                MdMathLerp(&sprScale->x, 1.0f, 1.5f, sys->t418);
                MdMathLerp(&sprScale->y, 1.0f, 1.5f, sys->t418);
            }
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
            sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
            MdMathLerp(&sprPos->x, pos[3].x, pos[3].x + 24.0f, sys->t418);
            MdMathLerp(&sprScale->x, 1.0f, 1.5f, sys->t418);
            MdMathLerp(&sprScale->y, 1.0f, 1.5f, sys->t418);
            HuSprTPLvlSet(grpId, 5, sys->t418);
    }
    if (sys->time3FC >= 1.0f) {
        if (param == 1 || param == 5 || param == 9 || param == 13 || param == 17 || param == 21) {
MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_UDLR, FALSE);
        } else if (param == 2 || param == 6 || param == 10 || param == 14 || param == 18 || param == 22) {
HuSprDispOff(grpId, 4);
        } else if (param == 3 || param == 7 || param == 11 || param == 15 || param == 19 || param == 23) {
HuSprDispOff(grpId, 5);
        }
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_AF34(int param)
{
    MDSPRITE_WORK *sprite; //r31
    HuVec2f *bgScale; //r30
    HuVec2f *topPos; //r29
    HuVec2f *bottomPos; //r28
    HuVec2f *topScale; //r27
    HuVec2f *bottomScale; //r26
    
    HuVec2f *bgPos; //sp+0xC
    HUSPRGRPID grpId; //sp+0x8
    
    static int updateMode; //bss+0x248
    static float openY; //bss+0x244
    static float closeY; //bss+0x240
    static float bgScaleY; //bss+0x23C
    
    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_WIN];
    topPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_FRAME_TOP));
    bottomPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_FRAME_BOTTOM));
    bgPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_BG));
    topScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_FRAME_TOP));
    bottomScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_FRAME_BOTTOM));
    bgScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_GRP_MEMBERNO(MDSPR_GRP_WIN, MDSPR_WIN_BG));
    if(!sys->unk3D4) {
        updateMode = 0;
        openY = topPos->y;
        closeY = bottomPos->y;
        bgScaleY = bgScale->y;
        if(param == FALSE) {
            topPos->y = 0;
            bottomPos->y = 0;
            topScale->x = 0;
            bottomScale->x = 0;
            bgScale->x = 0;
            bgScale->y = 0;
            MdSpriteDispSet(sprite, MDSPR_GRP_WIN, TRUE);
        }
        sys->unk3D4 = TRUE;
    }
    if(param == FALSE) {
        if(updateMode == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 12);
            MdMathLerp(&topPos->y, 0, -2, sys->t418);
            MdMathLerp(&bottomPos->y, 0, 2, sys->t418);
            MdMathLerp(&topScale->x, 0, 72, sys->t418);
            MdMathLerp(&bottomScale->x, 0, 72, sys->t418);
            MdMathLerp(&bgScale->x, 0, 1, sys->t418);
            if(sys->time3FC >= 1) {
                sys->time3FC = 0;
                updateMode = 1;
            }
        } else if(updateMode == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 15);
            MdMathLerp(&topPos->y, -2, -28, sys->t418);
            MdMathLerp(&bottomPos->y, 2, 32, sys->t418);
            MdMathLerp(&bgScale->y, 0, 8, sys->t418);
            if(sys->time3FC >= 1) {
                updateMode = 2;
            }
        }
    } else if(param == TRUE) {
        if(updateMode == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 15);
            MdMathLerp(&topPos->y, openY, -2, sys->t418);
            MdMathLerp(&bottomPos->y, closeY, 2, sys->t418);
            MdMathLerp(&bgScale->y, bgScaleY, 0, sys->t418);
            if(sys->time3FC >= 1) {
                sys->time3FC = 0;
                updateMode = 1;
            }
            
        } else if(updateMode == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time3FC, &sys->t418, 12);
            MdMathLerp(&topPos->y, -2, 0, sys->t418);
            MdMathLerp(&bottomPos->y, 2, 0, sys->t418);
            MdMathLerp(&topScale->x, 72, 0, sys->t418);
            MdMathLerp(&bottomScale->x, 72, 0, sys->t418);
            MdMathLerp(&bgScale->x, 1, 0, sys->t418);
            if(sys->time3FC >= 1) {
                updateMode = 2;
            }
        }
    }
    if(updateMode == 2) {
        if(param == TRUE) {
            MdSpriteDispSet(sprite, MDSPR_GRP_WIN, FALSE);
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_B668(int param)
{
    int i; //r31
    MDMODEL_WORK *model; //r30
    MDCAMERA_WORK *camera; //r28
    
    HuVecF *posP[4][2]; //sp+0x48
    HuVecF *rotP[4][2]; //sp+0x28
    HuVecF *scaleP[4][2]; //sp+0x8
    
    static HuVecF centerPos = { 0, 0, 0 };
    static HuVecF playerPos[4] = { { 0, 0, 0 } };
    
    extern s8 lbl_1_bss_0;

    static HuVecF centerPos3D; //bss+0x230
    static HuVecF playerPos3D[4]; //bss+0x200
    static s8 playerType[4][2]; //bss+0x1F8
    static float radius; //bss+0x1F4
    static float angle; //bss+0x1F0
    static HuVecF oldPlayerPos3D[4]; //bss+0x1C0
    
    model = sys->model;
    camera = sys->camera;
    if(!lbl_1_bss_0) {
        centerPos.x = 288;
        centerPos.y = 176.64f;
        centerPos.z = 4000.0f;
        for(i=0; i<4; i++) {
            playerPos[i].x = 168.0f+(i*80.0f);
            playerPos[i].y = centerPos.y;
            playerPos[i].z = 2500;
        }
        lbl_1_bss_0 = TRUE;
    }
    for(i=0; i<4; i++) {
        posP[i][0] = model->posP[i+MDMODEL_CAP_A_START];
        posP[i][1] = model->posP[i+MDMODEL_CAP_B_START];
        
        rotP[i][0] = model->rotP[i+MDMODEL_CAP_A_START];
        rotP[i][1] = model->rotP[i+MDMODEL_CAP_B_START];
        
        scaleP[i][0] = model->scaleP[i+MDMODEL_CAP_A_START];
        scaleP[i][1] = model->scaleP[i+MDMODEL_CAP_B_START];
    }
    if(!sys->unk3CC) {
        for(i=0; i<4; i++) {
            if(i < sys->playerNum+1) {
                playerType[i][0] = 0;
            } else {
                playerType[i][0] = 1;
            }
            if(i < sys->prevPlayerNum+1) {
                playerType[i][1] = 0;
            } else {
                playerType[i][1] = 1;
            }
        }
        if(param == 0) {
            Hu3D2Dto3D(&centerPos, camera->camera[MDCAMERA_MAIN].bit, &centerPos3D);
            for(i=0; i<4; i++) {
                Hu3D2Dto3D(&playerPos[i], camera->camera[MDCAMERA_MAIN].bit, &playerPos3D[i]);
            }
            for(i=0; i<4; i++) {
                posP[i][playerType[i][0]]->x = centerPos3D.x;
                posP[i][playerType[i][0]]->y = centerPos3D.y;
                posP[i][playerType[i][0]]->z = centerPos3D.z;
                rotP[i][playerType[i][0]]->x = 0;
                rotP[i][playerType[i][0]]->y = 0;
                rotP[i][playerType[i][0]]->z = 0;
                scaleP[i][playerType[i][0]]->x = 0;
                scaleP[i][playerType[i][0]]->y = 0;
                scaleP[i][playerType[i][0]]->z = 0;
                if(playerType[i][0] == 0) {
                    Hu3DModelDispOn(model->mdlId[i+MDMODEL_CAP_A_START]);
                    Hu3DModelDispOff(model->mdlId[i+MDMODEL_CAP_B_START]);
                } else if(playerType[i][0] == 1) {
                    Hu3DModelDispOff(model->mdlId[i+MDMODEL_CAP_A_START]);
                    Hu3DModelDispOn(model->mdlId[i+MDMODEL_CAP_B_START]);
                }
            }
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if(param != 1 && (param == 2 || param == 3)) {
            for(i=0; i<4; i++) {
                if(playerType[i][0] != playerType[i][1]) {
                    posP[i][playerType[i][1]]->x = centerPos3D.x;
                    posP[i][playerType[i][1]]->y = centerPos3D.y;
                    posP[i][playerType[i][1]]->z = centerPos3D.z;
                    rotP[i][playerType[i][1]]->x = 0;
                    rotP[i][playerType[i][1]]->y = 0;
                    rotP[i][playerType[i][1]]->z = 0;
                    scaleP[i][playerType[i][1]]->x = 0;
                    scaleP[i][playerType[i][1]]->y = 0;
                    scaleP[i][playerType[i][1]]->z = 0;
                    Hu3DModelDispOn(model->mdlId[i+MDMODEL_CAP_A_START+(playerType[i][0]*4)]);
                }
            }
            radius = 200;
            angle = 90;
            for(i=0; i<4; i++) {
                oldPlayerPos3D[i] = playerPos3D[i];
                oldPlayerPos3D[i].z -= radius;
            }
        }
        sys->unk3CC = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        for(i=0; i<4; i++) {
            MdMathLerp(&posP[i][playerType[i][0]]->x, centerPos3D.x, playerPos3D[i].x, sys->procT);
            MdMathLerp(&posP[i][playerType[i][0]]->y, centerPos3D.y, playerPos3D[i].y, sys->procT);
            MdMathLerp(&posP[i][playerType[i][0]]->z, centerPos3D.z, playerPos3D[i].z, sys->procT);
            MdMathLerpScale(scaleP[i][playerType[i][0]], 0, 1, sys->procT);
        }
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        for(i=0; i<4; i++) {
            MdMathLerpScale(scaleP[i][playerType[i][0]], 1, 0, sys->procT);
        }
    } else if(param == 2 || param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 20);
        if(param == 2) {
            MdMathLerp(&angle, 90, 270, sys->procT);
        } else if(param == 3) {
            MdMathLerp(&angle, 90, -90, sys->procT);
        }
        for(i=0; i<4; i++) {
            if(playerType[i][0] != playerType[i][1]) {
                MdMathLerpScale(scaleP[i][playerType[i][1]], 1, 0, sys->procT);
                posP[i][playerType[i][1]]->x = oldPlayerPos3D[i].x+(radius*HuCos(angle));
                posP[i][playerType[i][1]]->y = oldPlayerPos3D[i].y;
                posP[i][playerType[i][1]]->z = oldPlayerPos3D[i].z+(radius*HuSin(angle));
                MdMathLerpScale(scaleP[i][playerType[i][0]], 0, 1, sys->procT);
                posP[i][playerType[i][0]]->x = oldPlayerPos3D[i].x+(radius*HuCos(180.0f+angle));
                posP[i][playerType[i][0]]->y = oldPlayerPos3D[i].y;
                posP[i][playerType[i][0]]->z = oldPlayerPos3D[i].z+(radius*HuSin(180.0f+angle));
            }
        }
        if(sys->maxPlayerNum > 1) {
            MdProcCall(2, param);
        }
    }
    for(i=0; i<4; i++) {
        fn_1_15CF8(i+MDMODEL_CAP_A_START, MDCAMERA_FG);
        fn_1_15CF8(i+MDMODEL_CAP_B_START, MDCAMERA_FG);
    }
    if(sys->procTime >= 1) {
        if(param != 0) {
            if(param == 1) {
                for(i=0; i<4; i++) {
                    Hu3DModelDispOff(model->mdlId[i+MDMODEL_CAP_A_START+(playerType[i][0]*4)]);
                }
            } else if(param == 2 || param == 3) {
                for(i=0; i<4; i++) {
                    if(playerType[i][0] != playerType[i][1]) {
                        Hu3DModelDispOff(model->mdlId[i+MDMODEL_CAP_A_START+(playerType[i][1]*4)]);
                    }
                }
            }
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_C8B4(int param)
{
    int i; //r31
    MDMODEL_WORK *model; //r30
    HuVecF *posP; //r29
    HuVecF *scaleP; //r28
    HuVecF *rotP; //r26
    MDMINI_STAR *star; //r25

    MDCAMERA_WORK *camera; //sp+0x8

    static HuVecF centerPos = { 0, 0, -1000 };
    static HuVecF chrPos[10] = {
        { -440, 400, -600 },
        { -220, 400, -600 },
        { 0, 400, -600 },
        { 220, 400, -600 },
        { 440, 400, -600 },
        { -440, 130, -600 },
        { -220, 130, -600 },
        { 0, 130, -600 },
        { 220, 130, -600 },
        { 440, 130, -600 }
    };
    static HuVecF playerPos[4] = {
        { -360, -160, 250 },
        { -120, -160, 500 },
        { 120, -160, 750 },
        { 360, -160, 1000 }
    };
    static HuVecF teamPlayerPos[4] = {
        { -460, 120, -600 },
        { -220, 120, -600 },
        { 220, 120, -600 },
        { 460, 120, -600 }
    };
    static HuVec2f cursorTeamPos[4] = {
        { -130, -900 },
        { 260, -1100 },
        { -30, 900 },
        { 80, 1100 },
    };
    static HuVecF tourPlayerPos[4] = {
        { -460, 120, -600 },
        { -20, 120, -600 },
        { 220, 120, -600 },
        { 460, 120, -600 }
    };
    camera = sys->camera;
    model = sys->model;
    star = sys->star;
    if (!sys->unk3CC) {
        if (param == 0) {
            for (i = 0; i < 10; i++) {
                posP = model->posP[i + MDMODEL_CAP_CHR_00];
                rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
                scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
                *posP = centerPos;
                scaleP->x = 0;
                scaleP->y = 0;
                scaleP->z = 0;
                Hu3DModelDispOn(model->mdlId[i + MDMODEL_CAP_CHR_00]);
                Hu3DModelDispOn(model->mdlId[i + MDMODEL_MARIO]);
            }
            Hu3DModelDispOn(model->mdlId[MDMODEL_STAGE]);
            Hu3DLayerHookSet(1 + HU3D_LAYER_HOOK_POST, MdToueiLayerHook);
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param != 1) {
        if (param == 2) {
            star->mode = 7;
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 3) {
            star->mode = 11;
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 4) {
            for (i = 0; i < 4; i++) {
                posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                *posP = playerPos[i];
                posP->z = chrPos[sys->chrSel[i]].z;
                scaleP->x = 1;
                scaleP->y = 1;
                scaleP->z = 0.1f;
                Hu3DModelDispOn(model->mdlId[sys->chrSel[i] + MDMODEL_CAP_CHR_00]);
                Hu3DModelDispOn(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO]);
            }
            for (i = 0; i < 10; i++) {
                posP = model->posP[i + MDMODEL_CAP_CHR_00];
                rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
                scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
                if (i != sys->chrSel[0] && i != sys->chrSel[1] && i != sys->chrSel[2] && i != sys->chrSel[3]) {
                    *posP = chrPos[i];
                    scaleP->x = 0;
                    scaleP->y = 0;
                    scaleP->z = 0;
                    Hu3DModelDispOn(model->mdlId[i + MDMODEL_CAP_CHR_00]);
                    Hu3DModelDispOn(model->mdlId[i + MDMODEL_MARIO]);
                }
            }
            Hu3DModelDispOn(model->mdlId[MDMODEL_STAGE]);
            Hu3DLayerHookSet(1 + HU3D_LAYER_HOOK_POST, MdToueiLayerHook);
            sys->procTime = 1.0f;
        } else if (param == 5) {
        } else if (param == 6) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 7) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 8) {
        } else if (param == 9) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 10) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        }
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        for (i = 0; i < 10; i++) {
            posP = model->posP[i + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, centerPos.x, chrPos[i].x, sys->procT);
            MdMathLerp(&posP->y, centerPos.y, chrPos[i].y, sys->procT);
            MdMathLerp(&posP->z, centerPos.z, chrPos[i].z, sys->procT);
            MdMathLerp(&scaleP->x, 0, 1, sys->procT);
            MdMathLerp(&scaleP->y, 0, 1, sys->procT);
            MdMathLerp(&scaleP->z, 0, 0.1f, sys->procT);
        }
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        for (i = 0; i < 10; i++) {
            posP = model->posP[i + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
            MdMathLerp(&scaleP->x, 1, 0, sys->procT);
            MdMathLerp(&scaleP->y, 1, 0, sys->procT);
            MdMathLerp(&scaleP->z, 0.1f, 0, sys->procT);
        }
    } else if (param == 2) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, chrPos[sys->chrSel[i]].x, playerPos[i].x, sys->procT);
            MdMathLerp(&posP->y, chrPos[sys->chrSel[i]].y, playerPos[i].y, sys->procT);
            MdMathLerp(&posP->z, chrPos[sys->chrSel[i]].z, playerPos[i].z, sys->procOfsT);
        }
        for (i = 0; i < 10; i++) {
            posP = model->posP[i + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
            if (i != sys->chrSel[0] && i != sys->chrSel[1] && i != sys->chrSel[2] && i != sys->chrSel[3]) {
                MdMathLerp(&scaleP->x, 1, 0, sys->procT);
                MdMathLerp(&scaleP->y, 1, 0, sys->procT);
                MdMathLerp(&scaleP->z, 0.1f, 0, sys->procT);
            }
        }
        fn_1_153D0();
    } else if (param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, playerPos[i].x, chrPos[sys->chrSel[i]].x, sys->procT);
            MdMathLerp(&posP->y, playerPos[i].y, chrPos[sys->chrSel[i]].y, sys->procT);
            MdMathLerp(&posP->z, chrPos[sys->chrSel[i]].z, playerPos[i].z, sys->procOfsT);
        }
        for (i = 0; i < 10; i++) {
            posP = model->posP[i + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[i + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[i + MDMODEL_CAP_CHR_00];
            if (i != sys->chrSel[0] && i != sys->chrSel[1] && i != sys->chrSel[2] && i != sys->chrSel[3]) {
                MdMathLerp(&scaleP->x, 0, 1, sys->procT);
                MdMathLerp(&scaleP->y, 0, 1, sys->procT);
                MdMathLerp(&scaleP->z, 0.0f, 0.1f, sys->procT);
            }
        }
        fn_1_153D0();
    } else if (param == 4) {
    } else if (param == 5) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, playerPos[i].x, teamPlayerPos[i].x, sys->procT);
            MdMathLerp(&posP->y, playerPos[i].y, teamPlayerPos[i].y, sys->procT);
            MdMathLerp(&posP->z, teamPlayerPos[i].z, playerPos[i].z, sys->procOfsT);
        }
        MdProcCall(9, 0);
        fn_1_153D0();
    } else if (param == 6) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, teamPlayerPos[sys->teamOrder[i]].x, playerPos[i].x, sys->procT);
            MdMathLerp(&posP->y, teamPlayerPos[sys->teamOrder[i]].y, playerPos[i].y, sys->procT);
            MdMathLerp(&posP->z, teamPlayerPos[sys->teamOrder[i]].z, playerPos[i].z, sys->procOfsT);
        }
        MdProcCall(9, 1);
        fn_1_153D0();
    } else if (param == 7) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        for (i = 0; i < 4; i++) {
            if (sys->teamOrder[i] != sys->teamOrderBackup[i]) {
                posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                MdMathLerp(&posP->x, teamPlayerPos[sys->teamOrderBackup[i]].x, teamPlayerPos[sys->teamOrder[i]].x, sys->procT);
                MdMathLerp(&posP->y, teamPlayerPos[sys->teamOrderBackup[i]].y, cursorTeamPos[sys->teamOrder[i]].x, sys->procOfsT);
                MdMathLerp(&posP->z, -600, cursorTeamPos[sys->teamOrder[i]].y, sys->procOfsT);
            }
        }
        fn_1_153D0();
        MdProcCall(2, sys->cursorDir + 22);
    } else if (param == 8) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, playerPos[i].x, tourPlayerPos[i].x, sys->procT);
            MdMathLerp(&posP->y, playerPos[i].y, tourPlayerPos[i].y, sys->procT);
            MdMathLerp(&posP->z, tourPlayerPos[i].z, playerPos[i].z, sys->procOfsT);
        }
        MdProcCall(9, 0);
        fn_1_153D0();
    } else if (param == 9) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 30);
        for (i = 0; i < 4; i++) {
            posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            rotP = model->rotP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&posP->x, tourPlayerPos[sys->tourOrder[i]].x, playerPos[i].x, sys->procT);
            MdMathLerp(&posP->y, tourPlayerPos[sys->tourOrder[i]].y, playerPos[i].y, sys->procT);
            MdMathLerp(&posP->z, tourPlayerPos[sys->tourOrder[i]].z, playerPos[i].z, sys->procOfsT);
        }
        MdProcCall(9, 1);
        fn_1_153D0();
    } else if (param == 10) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        for (i = 0; i < 4; i++) {
            if (sys->tourOrder[i] != sys->tourOrderBackup[i]) {
                posP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
                MdMathLerp(&posP->x, tourPlayerPos[sys->tourOrderBackup[i]].x, tourPlayerPos[sys->tourOrder[i]].x, sys->procT);
                MdMathLerp(&posP->y, tourPlayerPos[sys->tourOrderBackup[i]].y, cursorTeamPos[sys->tourOrder[i]].x, sys->procOfsT);
                MdMathLerp(&posP->z, -600, cursorTeamPos[sys->tourOrder[i]].y, sys->procOfsT);
            }
        }
        fn_1_153D0();
        MdProcCall(2, sys->cursorDir + 22);
    }
    if (sys->procTime >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_E44C(int param)
{
    MDMINI_GENRE *genreP; //r31
    int i; //r30
    MDMODEL_WORK *model; //r29
    HuVecF *posP; //r28
    HuVecF *scaleP; //r27
    HuVecF *rotP; //r25

    MDCAMERA_WORK *camera; //sp+0x8

    static MDMINI_GENRE genre[6];
    static HuVecF center;
    static HuVecF pos[2];
    static HuVecF selPos[2];
    static s16 waitTbl[6] = { 30, 40, 50, 0, 10, 20 };
    static float angleTbl[6] = { 90, 30, -30, 270, 210, 150 };
    static float speedTbl[6] = { 45, 40, 45, 60, 55, 50 };

    camera = sys->camera;
    model = sys->model;
    if (!sys->unk3CC) {
        if (param == 0) {
            pos[0].x = 0;
            pos[0].y = 0;
            pos[0].z = -2000;
            pos[1].x = 0;
            pos[1].y = 180;
            pos[1].z = -200;
            center = pos[0];
            genreP = genre;
            for (i = 0; i < 6; i++, genreP++) {
                posP = model->posP[i + MDMODEL_CAPMODE_START];
                rotP = model->rotP[i + MDMODEL_CAPMODE_START];
                scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
                genreP->mode = 0;
                genreP->wait = waitTbl[i];
                genreP->radius = 0;
                genreP->angle = -90;
                genreP->angleA = genreP->angle;
                genreP->angleB = angleTbl[i];
                genreP->timeA = 0;
                genreP->timeB = 0;
                genreP->timeC = 0;
                genreP->timeD = 0;
                genreP->tA = 0;
                genreP->tB = 0;
                genreP->tC = 0;
                genreP->tD = 0;
                posP->x = center.x + (genreP->radius * HuCos(genreP->angle));
                posP->y = center.y;
                posP->z = center.z + (genreP->radius * HuSin(genreP->angle));
                rotP->x = 0;
                rotP->y = 0;
                rotP->z = 0;
                scaleP->x = 0;
                scaleP->y = 0;
                scaleP->z = 0;
                Hu3DModelDispOn(model->mdlId[i + MDMODEL_CAPMODE_START]);
            }
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 1) {
            genreP = genre;
            for (i = 0; i < 6; i++, genreP++) {
                genreP->mode = 0;
                genreP->angleA = genreP->angle;
                if (sys->cursorDir == 0) {
                    genreP->angleB = 60.0f + genreP->angle;
                } else if (sys->cursorDir == 1) {
                    genreP->angleB = genreP->angle - 60.0f;
                }
                genreP->timeB = 0;
                genreP->tB = 0;
            }
        } else if (param == 2) {
            genreP = genre;
            for (i = 0; i < 6; i++, genreP++) {
                genreP->mode = 0;
                genreP->timeA = 0;
                genreP->timeB = 0;
                genreP->timeC = 0;
                genreP->timeD = 0;
                genreP->tA = 0;
                genreP->tB = 0;
                genreP->tC = 0;
                genreP->tD = 0;
            }
        } else if (param == 3) {
            genreP = genre;
            for (i = 0; i < 6; i++, genreP++) {
                genreP->mode = 0;
                genreP->timeA = 0;
                genreP->timeB = 0;
                genreP->timeC = 0;
                genreP->timeD = 0;
                genreP->tA = 0;
                genreP->tB = 0;
                genreP->tC = 0;
                genreP->tD = 0;
            }
            selPos[0] = *model->posP[sys->selGenre + MDMODEL_CAPMODE_START];
            selPos[1].x = 0;
            selPos[1].y = -50;
            selPos[1].z = 500;
        } else if (param == 4) {
            genreP = genre;
            for (i = 0; i < 6; i++, genreP++) {
                genreP->mode = 0;
                genreP->timeA = 0;
                genreP->timeB = 0;
                genreP->timeC = 0;
                genreP->timeD = 0;
                genreP->tA = 0;
                genreP->tB = 0;
                genreP->tC = 0;
                genreP->tD = 0;
                if (i != sys->selGenre) {
                    Hu3DModelDispOn(model->mdlId[i + MDMODEL_CAPMODE_START]);
                }
            }
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        MdMathLerp((float *)&center, pos[0].x, pos[1].x, sys->procT);
        MdMathLerp(&center.y, pos[0].y, pos[1].y, sys->procT);
        MdMathLerp(&center.z, pos[0].z, pos[1].z, sys->procT);
        genreP = genre;
        for (i = 0; i < 6; i++, genreP++) {
            posP = model->posP[i + MDMODEL_CAPMODE_START];
            rotP = model->rotP[i + MDMODEL_CAPMODE_START];
            scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
            switch (genreP->mode) {
                case 0:
                    if (--genreP->wait <= 0) {
                        genreP->wait = 0;
                        genreP->mode = 1;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &genreP->timeA, &genreP->tA, speedTbl[i]);
                    MdMathLerp(&genreP->radius, 0, 300, genreP->tA);
                    MdMathOscillate(MDMATH_OSC_90, &genreP->timeB, &genreP->tB, speedTbl[i]);
                    MdMathLerp(&genreP->angle, genreP->angleA, genreP->angleB, genreP->tB);
                    posP->x = center.x + (genreP->radius * HuCos(genreP->angle));
                    posP->y = center.y;
                    posP->z = center.z + (genreP->radius * HuSin(genreP->angle));
                    MdMathOscillate(MDMATH_OSC_90, &genreP->timeD, &genreP->tD, speedTbl[i]);
                    if (i == sys->selGenre) {
                        MdMathLerpScale(scaleP, 0.0f, 1.5f, genreP->tD);
                    } else {
                        MdMathLerpScale(scaleP, 0.0f, 0.5f, genreP->tD);
                    }
                    if (genreP->timeB >= 1.0f) {
                        MdMathAngleClamp(&genreP->angle);
                        genreP->mode++;
                    }
                    break;

                case 2:
                    break;
            }
        }
    } else if (param == 1) {
        genreP = genre;
        for (i = 0; i < 6; i++, genreP++) {
            posP = model->posP[i + MDMODEL_CAPMODE_START];
            rotP = model->rotP[i + MDMODEL_CAPMODE_START];
            scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
            switch (genreP->mode) {
                case 1:
                    break;

                case 0:
                    MdMathOscillate(MDMATH_OSC_90, &genreP->timeB, &genreP->tB, 15);
                    MdMathLerp(&genreP->angle, genreP->angleA, genreP->angleB, genreP->tB);
                    posP->x = center.x + (genreP->radius * HuCos(genreP->angle));
                    posP->y = center.y;
                    posP->z = center.z + (genreP->radius * HuSin(genreP->angle));
                    if (i == sys->selGenre) {
                        MdMathLerpScale(scaleP, 0.5f, 1.5f, genreP->tB);
                    } else if (i == sys->prevSelGenre) {
                        MdMathLerpScale(scaleP, 1.5f, 0.5f, genreP->tB);
                    }
                    if (genreP->timeB >= 1.0f) {
                        MdMathAngleClamp(&genreP->angle);
                        genreP->mode++;
                    }
                    break;
            }
        }
        if (sys->cursorDir == 0) {
            MdProcCall(2, 11);
        } else if (sys->cursorDir == 1) {
            MdProcCall(2, 10);
        }
    } else if (param == 2) {
        genreP = genre;
        for (i = 0; i < 6; i++, genreP++) {
            posP = model->posP[i + MDMODEL_CAPMODE_START];
            rotP = model->rotP[i + MDMODEL_CAPMODE_START];
            scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
            switch (genreP->mode) {
                case 1:
                    break;

                case 0:
                    MdMathOscillate(MDMATH_OSC_90, &genreP->timeD, &genreP->tD, 15);
                    MdMathLerpScale(scaleP, 1.0f, 0.0f, genreP->tD);
                    if (genreP->timeD >= 1.0f) {
                        genreP->mode++;
                    }
                    break;
            }
        }
    } else if (param == 3) {
        genreP = genre;
        for (i = 0; i < 6; i++, genreP++) {
            posP = model->posP[i + MDMODEL_CAPMODE_START];
            rotP = model->rotP[i + MDMODEL_CAPMODE_START];
            scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
            if (i == sys->selGenre) {
                switch (genreP->mode) {
                    case 1:
                        break;

                    case 0:
                        MdMathOscillate(MDMATH_OSC_90, &genreP->timeA, &genreP->tA, 15);
                        MdMathOscillate(MDMATH_OSC_180, &genreP->timeB, &genreP->tB, 15);
                        MdMathLerpScaleOfs(scaleP, 1.5f, 2.0f, genreP->tA, 2.0f * genreP->tB);
                        if (genreP->timeA >= 1.0f) {
                            genreP->mode++;
                        }
                        break;
                }
            } else {
                switch (genreP->mode) {
                    case 1:
                        break;

                    case 0:
                        MdMathOscillate(MDMATH_OSC_90, &genreP->timeA, &genreP->tA, 15);
                        MdMathLerpScale(scaleP, 0.5f, 0.0f, genreP->tA);
                        if (genreP->timeA >= 1.0f) {
                            genreP->mode++;
                        }
                        break;
                }
            }
        }
    } else if (param == 4) {
        genreP = genre;
        for (i = 0; i < 6; i++, genreP++) {
            posP = model->posP[i + MDMODEL_CAPMODE_START];
            rotP = model->rotP[i + MDMODEL_CAPMODE_START];
            scaleP = model->scaleP[i + MDMODEL_CAPMODE_START];
            if (i == sys->selGenre) {
                switch (genreP->mode) {
                    case 1:
                        break;

                    case 0:
                        MdMathOscillate(MDMATH_OSC_90, &genreP->timeA, &genreP->tA, 15);
                        MdMathLerpScale(scaleP, 2.0f, 1.5f, genreP->tA);
                        if (genreP->timeA >= 1.0f) {
                            genreP->mode++;
                        }
                        break;
                }
            } else {
                switch (genreP->mode) {
                    case 1:
                        break;

                    case 0:
                        MdMathOscillate(MDMATH_OSC_90, &genreP->timeA, &genreP->tA, 15);
                        MdMathLerpScale(scaleP, 0.0f, 0.5f, genreP->tA);
                        if (genreP->timeA >= 1.0f) {
                            genreP->mode++;
                        }
                        break;
                }
            }
        }
    }
    if (param == 0) {
        if (genre[2].mode == 2) {
            return TRUE;
        } else {
            return FALSE;
        }
    } else if (param == 1) {
        if (genre[5].mode == 1) {
            return TRUE;
        } else {
            return FALSE;
        }
    } else if (param == 2) {
        if (genre[5].mode == 1) {
            return TRUE;
        } else {
            return FALSE;
        }
    } else if (param == 3) {
        if (genre[sys->selGenre].mode == 1) {
            for (i = 0; i < 6; i++) {
                if (i != sys->selGenre) {
                    Hu3DModelDispOff(model->mdlId[i + MDMODEL_CAPMODE_START]);
                }
            }
            return TRUE;
        } else {
            return FALSE;
        }
    } else if (param == 4) {
        if (genre[sys->selGenre].mode == 1) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

BOOL fn_1_F6C4(int param)
{
    HuVecF *posP; //r31
    HuVecF *scaleP; //r30
    MDMODEL_WORK *model; //r28
    MDCAMERA_WORK *camera; //sp+0xC
    HuVecF *rotP; //sp+0x8

    static HuVecF pos[2];

    camera = sys->camera;
    model = sys->model;
    posP = model->posP[MDMODEL_UNK37];
    rotP = model->rotP[MDMODEL_UNK37];
    scaleP = model->scaleP[MDMODEL_UNK37];
    if (!sys->unk3CC) {
        if (param == 0) {
            posP->x = 0;
            posP->y = 145;
            posP->z = 400;
            scaleP->x = 0;
            scaleP->y = 0;
            scaleP->z = 0;
            Hu3DModelDispOn(model->mdlId[MDMODEL_UNK37]);
        } else if (param == 1) {
        } else if (param == 2) {
        } else if (param == 3) {
            pos[0] = *posP;
            pos[1].x = -525;
            pos[1].y = 365;
            pos[1].z = -50;
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 4) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathLerpScale(scaleP, 0, 1, sys->procT);
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdProcCall(2, sys->cursorDir + 14);
    } else if (param == 2) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 15);
        MdMathLerpScale(scaleP, 1, 0, sys->procT);
    } else if (param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        MdMathLerp(&posP->x, pos[0].x, pos[1].x, sys->procT);
        MdMathLerp(&posP->y, pos[0].y, pos[1].y, sys->procT);
        MdMathLerpOfs(&posP->z, pos[0].z, pos[1].z, sys->procT, -1.0f * sys->procOfsT);
        MdMathLerpScale(scaleP, 1, 0.8f, sys->procT);
    } else if (param == 4) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        MdMathLerp(&posP->x, pos[1].x, pos[0].x, sys->procT);
        MdMathLerp(&posP->y, pos[1].y, pos[0].y, sys->procT);
        MdMathLerpOfs(&posP->z, pos[1].z, pos[0].z, sys->procT, sys->procOfsT);
        MdMathLerpScale(scaleP, 0.8f, 1, sys->procT);
    }
    fn_1_15CF8(MDMODEL_UNK37, MDCAMERA_MAIN);
    if (sys->procTime >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_FC94(int param)
{
    HuVecF *posP; //r31
    HuVecF *scaleP; //r30
    MDMODEL_WORK *model; //r28
    MDCAMERA_WORK *camera; //sp+0xC
    HuVecF *rotP; //sp+0x8

    static HuVecF pos[2];

    camera = sys->camera;
    model = sys->model;
    posP = model->posP[MDMODEL_UNK38];
    rotP = model->rotP[MDMODEL_UNK38];
    scaleP = model->scaleP[MDMODEL_UNK38];
    if (!sys->unk3CC) {
        if (param == 0) {
            posP->x = 0;
            posP->y = 145;
            posP->z = 400;
            scaleP->x = 0;
            scaleP->y = 0;
            scaleP->z = 0;
            Hu3DModelDispOn(model->mdlId[MDMODEL_UNK38]);
        } else if (param == 1) {
        } else if (param == 2) {
        } else if (param == 3) {
            pos[0] = *posP;
            pos[1].x = 525;
            pos[1].y = 365;
            pos[1].z = -50;
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        } else if (param == 4) {
            fn_1_17008(MDMINI_AUD_SE_BOARD_START);
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathLerpScale(scaleP, 0, 1, sys->procT);
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdProcCall(2, sys->cursorDir + 18);
    } else if (param == 2) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 15);
        MdMathLerpScale(scaleP, 1, 0, sys->procT);
    } else if (param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        MdMathLerp(&posP->x, pos[0].x, pos[1].x, sys->procT);
        MdMathLerp(&posP->y, pos[0].y, pos[1].y, sys->procT);
        MdMathLerpOfs(&posP->z, pos[0].z, pos[1].z, sys->procT, -1.0f * sys->procOfsT);
        MdMathLerpScale(scaleP, 1, 0.8f, sys->procT);
    } else if (param == 4) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 15);
        MdMathLerp(&posP->x, pos[1].x, pos[0].x, sys->procT);
        MdMathLerp(&posP->y, pos[1].y, pos[0].y, sys->procT);
        MdMathLerpOfs(&posP->z, pos[1].z, pos[0].z, sys->procT, sys->procOfsT);
        MdMathLerpScale(scaleP, 0.8f, 1, sys->procT);
    }
    fn_1_15CF8(MDMODEL_UNK38, MDCAMERA_MAIN);
    if (sys->procTime >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_10264(int param)
{
    HuVecF *posP; //r31
    MDMODEL_WORK *model; //r30
    HuVecF *rotP; //r29
    HuVecF *scaleP; //r28
    MDCAMERA_WORK *camera; //sp+0x8

    static HuVecF pos[5] = {
        { 0, 150, 500 },
        { 0, 95, 0 },
        { 0, 150, -500 },
        { 0, -120, 0 },
        { 0, 75, 0 },
    };
    static HuVecF rot[3] = {
        { 60, 0, 270 },
        { 0, 0, 0 },
        { 0, -270, 0 },
    };

    camera = sys->camera;
    model = sys->model;
    posP = model->posP[MDMODEL_UNK47];
    rotP = model->rotP[MDMODEL_UNK47];
    scaleP = model->scaleP[MDMODEL_UNK47];
    if (!sys->unk3D8) {
        if (param == 0) {
            *posP = pos[0];
            if (sys->selTourMode == 2) {
                posP->x = -15;
            } else if (sys->selTourMode == 1) {
                posP->x = -200;
            }
            *rotP = rot[0];
            scaleP->x = 3;
            scaleP->y = 3;
            scaleP->z = 3;
            Hu3DModelDispOn(model->mdlId[MDMODEL_UNK47]);
        } else {
            param == 1;
        }
        sys->unk3D8 = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time400, &sys->t41C, 30);
        MdMathLerp(&posP->y, pos[0].y, pos[1].y, sys->t41C);
        MdMathLerp(&posP->z, pos[0].z, pos[1].z, sys->t41C);
        MdMathLerp(&rotP->x, rot[0].x, rot[1].x, sys->t41C);
        MdMathLerp(&rotP->y, rot[0].y, rot[1].y, sys->t41C);
        MdMathLerp(&rotP->z, rot[0].z, rot[1].z, sys->t41C);
        MdMathLerpScale(scaleP, 3, 1, sys->t41C);
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time400, &sys->t41C, 30);
        MdMathLerp(&posP->y, pos[1].y, pos[2].y, sys->t41C);
        MdMathLerp(&posP->z, pos[1].z, pos[2].z, sys->t41C);
        MdMathLerp(&rotP->x, rot[1].x, rot[2].x, sys->t41C);
        MdMathLerp(&rotP->y, rot[1].y, rot[2].y, sys->t41C);
        MdMathLerp(&rotP->z, rot[1].z, rot[2].z, sys->t41C);
        MdMathLerpScale(scaleP, 1, 0, sys->t41C);
    }
    if (sys->time400 >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_106D4(int param)
{
    HuVecF *scaleP; //r31
    MDMODEL_WORK *model; //r30
    int i; //r29
    MDCAMERA_WORK *camera; //sp+0x8

    camera = sys->camera;
    model = sys->model;
    if (!sys->unk3CC) {
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        scaleP = model->scaleP[sys->selGenre + MDMODEL_CAPMODE_START];
        MdMathLerpScale(scaleP, 2, 0, sys->procT);
        for (i = 0; i < 4; i++) {
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&scaleP->x, 1, 0, sys->procT);
            MdMathLerp(&scaleP->y, 1, 0, sys->procT);
            MdMathLerp(&scaleP->z, 0.1f, 0, sys->procT);
        }
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        scaleP = model->scaleP[MDMODEL_UNK37];
        MdMathLerpScale(scaleP, 1, 0, sys->procT);
        scaleP = model->scaleP[MDMODEL_UNK38];
        MdMathLerpScale(scaleP, 1, 0, sys->procT);
        scaleP = model->scaleP[sys->selGenre + MDMODEL_CAPMODE_START];
        MdMathLerpScale(scaleP, 2, 0, sys->procT);
        for (i = 0; i < 4; i++) {
            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
            MdMathLerp(&scaleP->x, 1, 0, sys->procT);
            MdMathLerp(&scaleP->y, 1, 0, sys->procT);
            MdMathLerp(&scaleP->z, 0.1f, 0, sys->procT);
        }
        if (sys->selTourMode != 0) {
            scaleP = model->scaleP[MDMODEL_UNK47];
            MdMathLerpScale(scaleP, 1, 0, sys->procT);
        }
    }
    if (sys->procTime >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

BOOL fn_1_10B0C(int param)
{
    int i; //r30
    HuVecF *posP; //r29
    HuVecF *scaleP; //r28
    MDMODEL_WORK *model; //r31
    MDCAMERA_WORK *camera; //sp+0xC
    MDSPRITE_WORK *sprite; //sp+0x8

    static float time[2];
    static float ofsTime[2];
    static float lerpT[2];
    static s8 flag[2];
    static int frame;

    camera = sys->camera;
    sprite = sys->sprite;
    model = sys->model;
    if (!sys->unk3CC) {
        if (param == 0 || param == 1) {
            for (i = 0; i < 2; i++) {
                time[i] = 0;
                ofsTime[i] = 0;
                flag[i] = 0;
            }
            frame = 0;
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        if (!sys->selTourMode) {
            for (i = 0; i < 4; i++) {
                posP = model->posP[sys->chrSel[i] + MDMODEL_TOUEI_START];
                MdMathLerp(&posP->y, -160, 120, sys->procT);
            }
            fn_1_153D0();
        }
        frame++;
        if (frame >= 4) {
            flag[0] = 1;
        }
        if (frame >= 6) {
            flag[1] = 1;
        }
        if (flag[0]) {
            MdMathOscillate(MDMATH_OSC_90, &time[0], &lerpT[0], 20);
            MdMathOscillate(MDMATH_OSC_180, &ofsTime[0], &lerpT[1], 20);
            posP = model->posP[MDMODEL_UNK37];
            scaleP = model->scaleP[MDMODEL_UNK37];
            MdMathLerp(&posP->x, -525, -380, lerpT[0]);
            MdMathLerp(&posP->y, 365, 340, lerpT[0]);
            MdMathLerpOfs(&posP->z, -50, 0, lerpT[0], 2.0f * lerpT[1]);
            MdMathLerpScale(scaleP, 0.8f, 1, lerpT[0]);
        }
        if (flag[1]) {
            MdMathOscillate(MDMATH_OSC_90, &time[1], &lerpT[0], 20);
            MdMathOscillate(MDMATH_OSC_180, &ofsTime[1], &lerpT[1], 20);
            posP = model->posP[MDMODEL_UNK38];
            scaleP = model->scaleP[MDMODEL_UNK38];
            MdMathLerp(&posP->x, 525, 380, lerpT[0]);
            MdMathLerp(&posP->y, 365, 340, lerpT[0]);
            MdMathLerpOfs(&posP->z, -50, 0, lerpT[0], 2.0f * lerpT[1]);
            MdMathLerpScale(scaleP, 0.8f, 1, lerpT[0]);
        }
        fn_1_15CF8(MDMODEL_UNK37, MDCAMERA_MAIN);
        fn_1_15CF8(MDMODEL_UNK38, MDCAMERA_MAIN);
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 30);
        if (!sys->selTourMode) {
            for (i = 0; i < 4; i++) {
                posP = model->posP[sys->chrSel[i] + MDMODEL_TOUEI_START];
                MdMathLerp(&posP->y, 120, -160, sys->procT);
            }
            fn_1_153D0();
        }
        frame++;
        if (frame >= 6) {
            flag[0] = 1;
        }
        if (frame >= 4) {
            flag[1] = 1;
        }
        if (flag[0]) {
            MdMathOscillate(MDMATH_OSC_90, &time[0], &lerpT[0], 20);
            MdMathOscillate(MDMATH_OSC_180, &ofsTime[0], &lerpT[1], 20);
            posP = model->posP[MDMODEL_UNK37];
            scaleP = model->scaleP[MDMODEL_UNK37];
            MdMathLerp(&posP->x, -380, -525, lerpT[0]);
            MdMathLerp(&posP->y, 340, 365, lerpT[0]);
            MdMathLerpOfs(&posP->z, 0, -50, lerpT[0], 2.0f * lerpT[1]);
            MdMathLerpScale(scaleP, 1, 0.8f, lerpT[0]);
        }
        if (flag[1]) {
            MdMathOscillate(MDMATH_OSC_90, &time[1], &lerpT[0], 20);
            MdMathOscillate(MDMATH_OSC_180, &ofsTime[1], &lerpT[1], 20);
            posP = model->posP[MDMODEL_UNK38];
            scaleP = model->scaleP[MDMODEL_UNK38];
            MdMathLerp(&posP->x, 380, 525, lerpT[0]);
            MdMathLerp(&posP->y, 340, 365, lerpT[0]);
            MdMathLerpOfs(&posP->z, 0, -50, lerpT[0], 2.0f * lerpT[1]);
            MdMathLerpScale(scaleP, 1, 0.8f, lerpT[0]);
        }
        fn_1_15CF8(MDMODEL_UNK37, MDCAMERA_MAIN);
        fn_1_15CF8(MDMODEL_UNK38, MDCAMERA_MAIN);
    }
    if (sys->procTime >= 1.0f) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_1_113D8(int param)
{
    HuVecF *posP[4]; //sp+0x2C
    HuVecF *rotP[4]; //sp+0x1C
    HuVecF *scaleP[4]; //sp+0xC
    MDCAMERA_WORK *camera; //sp+0x8
    MDMODEL_WORK *model; //r30
    int i; //r31

    camera = sys->camera;
    model = sys->model;
    for (i = 0; i < 4; i++) {
        posP[i] = model->posP[i + MDMODEL_RINGBASE_START];
        rotP[i] = model->rotP[i + MDMODEL_RINGBASE_START];
        scaleP[i] = model->scaleP[i + MDMODEL_RINGBASE_START];
    }
    if (!sys->unk3CC) {
        if (param == 0) {
            for (i = 0; i < 4; i++) {
                if (sys->padEnable[i]) {
                    scaleP[i]->x = 0;
                    scaleP[i]->y = 0;
                    scaleP[i]->z = 0;
                    Hu3DModelAttrReset(model->mdlId[i + MDMODEL_RINGBASE_START], 1);
                }
            }
            fn_1_153D0();
        }
        sys->unk3CC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime, &sys->procT, 15);
        for (i = 0; i < 4; i++) {
            if (sys->padEnable[i]) {
                MdMathLerpScale(scaleP[i], 0, 4, sys->procT);
            }
        }
    }
    if (param == 0) {
        if (sys->procTime >= 1.0f) {
            return TRUE;
        }
        return FALSE;
    }
}

BOOL fn_1_11658(int param)
{
    int i; //r31
    MDMODEL_WORK *model; //r30
    HuVecF *posP; //r29
    HuVecF *rotP; //r28
    MDSPRITE_WORK *sprite; //r23
    HuVecF *scaleP; //r22
    MDCAMERA_WORK *camera; //r20
    MDMINI_STAR *star; //sp+0x4C
    MDMESS_WORK *mess; //sp+0x48

    static int mode; //bss+0x118
    static MDMINI_EFFECT *effectP[4][2]; //bss+0xF8
    static HuVecF effectPos[4][2]; //bss+0x98
    static HuVecF effectRot[4][2]; //bss+0x38
    static int enterTime; //bss+0x34
    static float time; //bss+0x30
    static float t; //bss+0x2C

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    star = sys->star;
    mess = sys->mess;
    if (!sys->unk3CC) {
        if (param == 0) {
        } else {
            param == 1;
        }
        time = 0;
        t = 0;
        mode = 0;
        sys->unk3CC = TRUE;
    }
    if (param == 0 || param == 1) {
        switch (mode) {
            case 0:
                for (i = 0; i < 4; i++) {
                    HuSprAttrSet(sprite->grpId[MDSPR_GRP_3], i, HUSPR_ATTR_DISPOFF);
                    HuSprAttrSet(sprite->grpId[MDSPR_GRP_4], i, HUSPR_ATTR_DISPOFF);
                }
                for (i = 0; i < 4; i++) {
                    MdRingModeSet(i, 4);
                }
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrSet(model->mdlId[sys->chrSel[i] + MDMODEL_TOUEI_START], HU3D_ATTR_DISPOFF);
                }
                Hu3DModelAttrSet(model->mdlId[MDMODEL_STAGE], HU3D_ATTR_DISPOFF);
                for (i = 0; i < 4; i++) {
                    Hu3DModelLayerSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], 3);
                    Hu3DModelCameraSet(model->mdlId[sys->chrSel[i] + MDMODEL_MARIO], camera->camera[MDCAMERA_MAIN].bit);
                    *model->posP[sys->chrSel[i] + MDMODEL_MARIO] = *model->posP[sys->chrSel[i] + MDMODEL_TOUEI_START];
                    model->posP[sys->chrSel[i] + MDMODEL_MARIO]->z = 0;
                }
                for (i = 0; i < 4; i++) {
                    effectP[i][0] = ParticleDotCreate(sprite->animP[MDSPR_ANIM_EFFECT_DOT], 4, camera->camera[MDCAMERA_MAIN].bit);
                    ParticleDotPosSet(effectP[i][0], model->posP[sys->chrSel[i] + MDMODEL_TOUEI_START]);
                    effectP[i][1] = ParticleGlowCreate(sprite->animP[MDSPR_ANIM_EFFECT_GLOW], 4, camera->camera[MDCAMERA_MAIN].bit);
                    ParticleGlowPosSet(effectP[i][1], model->posP[sys->chrSel[i] + MDMODEL_MARIO]);
                }
                if (param == 0) {
                    if (sys->selTourMode == 0) {
                        for (i = 0; i < 4; i++) {
                            effectPos[i][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            effectRot[i][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        }
                    } else if (sys->selTourMode == 2) {
                        for (i = 0; i < 4; i++) {
                            effectPos[sys->teamOrder[i]][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            effectRot[sys->teamOrder[i]][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        }
                    } else if (sys->selTourMode == 1) {
                        for (i = 0; i < 4; i++) {
                            effectPos[sys->tourOrder[i]][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            effectRot[sys->tourOrder[i]][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        }
                    }
                } else if (param == 1) {
                    for (i = 0; i < 4; i++) {
                        effectPos[i][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        effectRot[i][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                    }
                }
                effectPos[0][1].x = -300;
                effectPos[0][1].y = 50 + effectPos[0][0].y;
                effectPos[0][1].z = 200 + effectPos[0][0].z;
                effectPos[1][1].x = -100;
                effectPos[1][1].y = 50 + effectPos[1][0].y;
                effectPos[1][1].z = 200 + effectPos[1][0].z;
                effectPos[2][1].x = 100;
                effectPos[2][1].y = 50 + effectPos[2][0].y;
                effectPos[2][1].z = 200 + effectPos[2][0].z;
                effectPos[3][1].x = 300;
                effectPos[3][1].y = 50 + effectPos[3][0].y;
                effectPos[3][1].z = 200 + effectPos[3][0].z;
                effectRot[0][1].x = 0;
                effectRot[0][1].y = 540;
                effectRot[0][1].z = 0;
                effectRot[1][1].x = 0;
                effectRot[1][1].y = 540;
                effectRot[1][1].z = 0;
                effectRot[2][1].x = 0;
                effectRot[2][1].y = -540;
                effectRot[2][1].z = 0;
                effectRot[3][1].x = 0;
                effectRot[3][1].y = -540;
                effectRot[3][1].z = 0;
                fn_1_17008(MDMINI_AUD_SE_BOARD_ENTER1);
                mode++;
                break;

            case 1:
                MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 45.0f);
                MdMathOscillate(MDMATH_OSC_180, &sys->procOfsTime, &sys->procOfsT, 45.0f);
                if (param == 0 && sys->selTourMode != 0) {
                    MdMathOscillate(MDMATH_OSC_90, &time, &t, 15);
                    MdMathLerpScale(model->scaleP[MDMODEL_UNK47], 0, 1, t);
                }
                if (param == 0) {
                    if (sys->selTourMode == 0) {
                        float ofsTbl[4] = { 4, 2, 1.5f, 3 };
                    for (i = 0; i < 4; i++) {
                        posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                        MdMathLerpOfs(&posP->x, effectPos[i][0].x, effectPos[i][1].x, sys->procT, sys->procOfsT * ofsTbl[i] * 0.2f);
                        MdMathLerpOfs(&posP->y, effectPos[i][0].y, effectPos[i][1].y, sys->procT, sys->procOfsT * ofsTbl[i] * 0.1f);
                        MdMathLerpOfs(&posP->z, effectPos[i][0].z, effectPos[i][1].z, sys->procT, sys->procOfsT * ofsTbl[i] * 0.5f);
                        MdMathLerp(&rotP->y, effectRot[i][0].y, effectRot[i][1].y, sys->procT);
                        ParticleGlowPosSet(effectP[i][1], posP);
                    }
                    } else if (sys->selTourMode == 2) {
                        float ofsTbl[4] = { 4, 2, 1.5f, 3 };
                    for (i = 0; i < 4; i++) {
                        posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                        MdMathLerpOfs(&posP->x, effectPos[sys->teamOrder[i]][0].x, effectPos[sys->teamOrder[i]][1].x, sys->procT, sys->procOfsT * ofsTbl[sys->teamOrder[i]] * 0.2f);
                        MdMathLerpOfs(&posP->y, effectPos[sys->teamOrder[i]][0].y, effectPos[sys->teamOrder[i]][1].y, sys->procT, sys->procOfsT * ofsTbl[sys->teamOrder[i]] * 0.2f);
                        MdMathLerpOfs(&posP->z, effectPos[sys->teamOrder[i]][0].z, effectPos[sys->teamOrder[i]][1].z, sys->procT, sys->procOfsT * ofsTbl[sys->teamOrder[i]] * 0.5f);
                        MdMathLerp(&rotP->y, effectRot[sys->teamOrder[i]][0].y, effectRot[sys->teamOrder[i]][1].y, sys->procT);
                        ParticleGlowPosSet(effectP[i][1], posP);
                    }
                    } else if (sys->selTourMode == 1) {
                        float ofsTbl[4] = { 4, 2, 1.5f, 3 };
                    for (i = 0; i < 4; i++) {
                        posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                        MdMathLerpOfs(&posP->x, effectPos[sys->tourOrder[i]][0].x, effectPos[sys->tourOrder[i]][1].x, sys->procT, sys->procOfsT * ofsTbl[sys->tourOrder[i]] * 0.2f);
                        MdMathLerpOfs(&posP->y, effectPos[sys->tourOrder[i]][0].y, effectPos[sys->tourOrder[i]][1].y, sys->procT, sys->procOfsT * ofsTbl[sys->tourOrder[i]] * 0.2f);
                        MdMathLerpOfs(&posP->z, effectPos[sys->tourOrder[i]][0].z, effectPos[sys->tourOrder[i]][1].z, sys->procT, sys->procOfsT * ofsTbl[sys->tourOrder[i]] * 0.5f);
                        MdMathLerp(&rotP->y, effectRot[sys->tourOrder[i]][0].y, effectRot[sys->tourOrder[i]][1].y, sys->procT);
                        ParticleGlowPosSet(effectP[i][1], posP);
                    }
                    }
                } else if (param == 1) {
                    float ofsTbl[4] = { 8, 4, 3, 6 };
                    for (i = 0; i < 4; i++) {
                        posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                        MdMathLerpOfs(&posP->x, effectPos[i][0].x, effectPos[i][1].x, sys->procT, sys->procOfsT * ofsTbl[i] * 0.2f);
                        MdMathLerpOfs(&posP->y, effectPos[i][0].y, effectPos[i][1].y, sys->procT, sys->procOfsT * ofsTbl[i] * 0.2f);
                        MdMathLerpOfs(&posP->z, effectPos[i][0].z, effectPos[i][1].z, sys->procT, sys->procOfsT * ofsTbl[i] * 0.5f);
                        MdMathLerp(&rotP->y, effectRot[i][0].y, effectRot[i][1].y, sys->procT);
                        ParticleGlowPosSet(effectP[i][1], posP);
                    }
                }
                if (sys->procTime >= 1.0f) {
                    sys->procTime = 0;
                    sys->procOfsTime = 0;
                    sys->procT = 0;
                    sys->procOfsT = 0;
                    if (param == 0) {
                        if (sys->selTourMode == 0) {
                            for (i = 0; i < 4; i++) {
                                effectPos[i][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->x);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->y);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->z);
                                effectRot[i][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            }
                        } else if (sys->selTourMode == 2) {
                            for (i = 0; i < 4; i++) {
                                effectPos[sys->teamOrder[i]][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->x);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->y);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->z);
                                effectRot[sys->teamOrder[i]][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            }
                        } else if (sys->selTourMode == 1) {
                            for (i = 0; i < 4; i++) {
                                effectPos[sys->tourOrder[i]][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->x);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->y);
                                MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->z);
                                effectRot[sys->tourOrder[i]][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            }
                        }
                    } else if (param == 1) {
                        for (i = 0; i < 4; i++) {
                            effectPos[i][0] = *model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->x);
                            MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->y);
                            MdMathAngleClamp(&model->rotP[sys->chrSel[i] + MDMODEL_MARIO]->z);
                            effectRot[i][0] = *model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        }
                    }
                    effectPos[0][1].x = -200;
                    effectPos[0][1].y = 250;
                    effectPos[0][1].z = -1000;
                    effectPos[1][1].x = -75;
                    effectPos[1][1].y = 250;
                    effectPos[1][1].z = -1000;
                    effectPos[2][1].x = 75;
                    effectPos[2][1].y = 250;
                    effectPos[2][1].z = -1000;
                    effectPos[3][1].x = 200;
                    effectPos[3][1].y = 250;
                    effectPos[3][1].z = -1000;
                    effectRot[0][1].x = 90;
                    effectRot[0][1].y = 160;
                    effectRot[0][1].z = -10;
                    effectRot[1][1].x = 90;
                    effectRot[1][1].y = 175;
                    effectRot[1][1].z = -10;
                    effectRot[2][1].x = 90;
                    effectRot[2][1].y = -175;
                    effectRot[2][1].z = 10;
                    effectRot[3][1].x = 90;
                    effectRot[3][1].y = -160;
                    effectRot[3][1].z = 10;
                    MdMessWinHomeClear(mess, 0);
                    star->motNext = 3;
                    enterTime = 0;
                    mode++;
                }
                break;

            case 2:
                if (++enterTime >= 0) {
                    fn_1_17008(MDMINI_AUD_UNK9);
                    mode++;
                }
                break;

            case 3:
                MdProcCall(1, 0);
                MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 60.0f);
                if (param == 0) {
                    if (sys->selTourMode == 0) {
                        for (i = 0; i < 4; i++) {
                            posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                            MdMathLerp(&posP->x, effectPos[i][0].x, effectPos[i][1].x, sys->procT);
                            MdMathLerp(&posP->y, effectPos[i][0].y, effectPos[i][1].y, sys->procT);
                            MdMathLerp(&posP->z, effectPos[i][0].z, effectPos[i][1].z, sys->procT);
                            MdMathLerp(&rotP->x, effectRot[i][0].x, effectRot[i][1].x, sys->procT);
                            MdMathLerp(&rotP->y, effectRot[i][0].y, effectRot[i][1].y, sys->procT);
                            MdMathLerp(&rotP->z, effectRot[i][0].z, effectRot[i][1].z, sys->procT);
                            ParticleGlowPosSet(effectP[i][1], posP);
                        }
                    } else if (sys->selTourMode == 2) {
                        for (i = 0; i < 4; i++) {
                            posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                            MdMathLerp(&posP->x, effectPos[sys->teamOrder[i]][0].x, effectPos[sys->teamOrder[i]][1].x, sys->procT);
                            MdMathLerp(&posP->y, effectPos[sys->teamOrder[i]][0].y, effectPos[sys->teamOrder[i]][1].y, sys->procT);
                            MdMathLerp(&posP->z, effectPos[sys->teamOrder[i]][0].z, effectPos[sys->teamOrder[i]][1].z, sys->procT);
                            MdMathLerp(&rotP->x, effectRot[sys->teamOrder[i]][0].x, effectRot[sys->teamOrder[i]][1].x, sys->procT);
                            MdMathLerp(&rotP->y, effectRot[sys->teamOrder[i]][0].y, effectRot[sys->teamOrder[i]][1].y, sys->procT);
                            MdMathLerp(&rotP->z, effectRot[sys->teamOrder[i]][0].z, effectRot[sys->teamOrder[i]][1].z, sys->procT);
                            ParticleGlowPosSet(effectP[i][1], posP);
                        }
                    } else if (sys->selTourMode == 1) {
                        for (i = 0; i < 4; i++) {
                            posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                            rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                            scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                            MdMathLerp(&posP->x, effectPos[sys->tourOrder[i]][0].x, effectPos[sys->tourOrder[i]][1].x, sys->procT);
                            MdMathLerp(&posP->y, effectPos[sys->tourOrder[i]][0].y, effectPos[sys->tourOrder[i]][1].y, sys->procT);
                            MdMathLerp(&posP->z, effectPos[sys->tourOrder[i]][0].z, effectPos[sys->tourOrder[i]][1].z, sys->procT);
                            MdMathLerp(&rotP->x, effectRot[sys->tourOrder[i]][0].x, effectRot[sys->tourOrder[i]][1].x, sys->procT);
                            MdMathLerp(&rotP->y, effectRot[sys->tourOrder[i]][0].y, effectRot[sys->tourOrder[i]][1].y, sys->procT);
                            MdMathLerp(&rotP->z, effectRot[sys->tourOrder[i]][0].z, effectRot[sys->tourOrder[i]][1].z, sys->procT);
                            ParticleGlowPosSet(effectP[i][1], posP);
                        }
                    }
                } else if (param == 1) {
                    for (i = 0; i < 4; i++) {
                        posP = model->posP[sys->chrSel[i] + MDMODEL_MARIO];
                        rotP = model->rotP[sys->chrSel[i] + MDMODEL_MARIO];
                        scaleP = model->scaleP[sys->chrSel[i] + MDMODEL_MARIO];
                        MdMathLerp(&posP->x, effectPos[i][0].x, effectPos[i][1].x, sys->procT);
                        MdMathLerp(&posP->y, effectPos[i][0].y, effectPos[i][1].y, sys->procT);
                        MdMathLerp(&posP->z, effectPos[i][0].z, effectPos[i][1].z, sys->procT);
                        MdMathLerp(&rotP->x, effectRot[i][0].x, effectRot[i][1].x, sys->procT);
                        MdMathLerp(&rotP->y, effectRot[i][0].y, effectRot[i][1].y, sys->procT);
                        MdMathLerp(&rotP->z, effectRot[i][0].z, effectRot[i][1].z, sys->procT);
                        ParticleGlowPosSet(effectP[i][1], posP);
                    }
                }
                if (sys->procTime >= 1.0f) {
                    sys->procTime = 0;
                    sys->procOfsTime = 0;
                    sys->procT = 0;
                    sys->procOfsT = 0;
                    mode++;
                }
                break;
        }
        if (mode >= 2) {
            MdProcCall(3, 1);
        }
    }
    if (param == 0 || param == 1) {
        if (mode == 3) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

BOOL fn_1_149A4(int param)
{
    MDSPRITE_WORK *sprite; //r30
    HUSPRGRPID grpId; //r29
    HuVec2f *posP; //r3

    static HuVecF pos[2] = {
        { 288, -128, 0 },
        { 288, 64, 0 },
    };

    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_5];
    if (!sys->unk3DC) {
        if (param == 0) {
            HuSprGrpPosSet(grpId, 0, 0);
            HuSprPosSet(grpId, 0, pos[1].x, pos[1].y);
            HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
        } else {
            param == 1;
        }
        sys->unk3DC = TRUE;
    }
    if (param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time404, &sys->t420, 15);
        posP = MdSpritePosGet(sprite, MDSPR_GRP_5, 0);
        MdMathLerp(&posP->x, pos[0].x, pos[1].x, sys->t420);
        MdMathLerp(&posP->y, pos[0].y, pos[1].y, sys->t420);
    } else if (param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time404, &sys->t420, 15);
        posP = MdSpritePosGet(sprite, MDSPR_GRP_5, 0);
        MdMathLerp(&posP->x, pos[1].x, pos[0].x, sys->t420);
        MdMathLerp(&posP->y, pos[1].y, pos[0].y, sys->t420);
    }
    if (sys->time404 >= 1.0f) {
        return TRUE;
    }
    return FALSE;
}

void fn_1_14C2C(void)
{
    int i; //r31
    u16 stat; //r30
    s8 padNo[4] = { 0, 0, 0, 0 };
    sys->maxPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        sys->padNoConnect[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        stat = HuPadStatGet(i);
        if (stat == 0) {
            sys->padNoConnect[sys->maxPlayerNum] = i;
            sys->padConnect[i] = TRUE;
            sys->maxPlayerNum++;
        } else {
            sys->padConnect[i] = FALSE;
        }
    }
    if (sys->padConnect[0] == FALSE) {
        for (i = 0; i < 4; i++) {
            sys->padNoConnect[i] = -1;
            sys->padConnect[i] = FALSE;
        }
        sys->padNoConnect[0] = 0;
        sys->padConnect[0] = TRUE;
        sys->maxPlayerNum = 1;
    }
    sys->playerNum = sys->maxPlayerNum - 1;
}

void fn_1_14E24(void)
{
    int i; //r31
    s8 padNo[4] = { 0, -1, -1, -1 };
    sys->maxPlayerNum = 0;
    for (i = 0; i < 4; i++) {
        sys->padNoConnect[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (GwPlayerConf[i].type == GW_TYPE_MAN) {
            padNo[i] = 0;
        } else if (GwPlayerConf[i].type == GW_TYPE_COM) {
            padNo[i] = -1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (padNo[i] == 0) {
            sys->padNoConnect[sys->maxPlayerNum] = i;
            sys->padConnect[i] = TRUE;
            sys->maxPlayerNum++;
        } else {
            sys->padConnect[i] = FALSE;
        }
    }
    sys->playerNum = sys->maxPlayerNum - 1;
}

void fn_1_14FD0(void)
{
    MDSPRITE_WORK *sprite = sys->sprite; //r28
    MDMODEL_WORK *model = sys->model; //r29
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_PLAYERNO];
    int comNum = 0; //r30
    s8 padNo[4] = { -1, -1, -1, -1 }; //sp+0x8
    int i; //r31
    for (i = 0; i < 4; i++) {
        sys->padNoEnable[i] = sys->padNoConnect[i];
        if (i > sys->playerNum) {
            sys->padNoEnable[i] = -1;
        }
    }
    for (i = 0; i < 3; i++) {
        sys->comPlayerNo[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (sys->padNoEnable[i] != -1) {
            padNo[sys->padNoEnable[i]] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (padNo[i] == -1) {
            sys->comPlayerNo[comNum] = i;
            comNum++;
            if (comNum >= 3) {
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        sys->padEnable[i] = FALSE;
    }
    for (i = 0; i < 4; i++) {
        if (sys->padNoEnable[i] != -1) {
            sys->padEnable[sys->padNoEnable[i]] = TRUE;
        }
    }
    for (i = 0; i < 4; i++) {
        if (sys->padEnable[i] == TRUE) {
            HuSprBankSet(grpId, (int)i, i);
        } else {
            HuSprBankSet(grpId, (int)i, 4);
        }
    }
    for (i = 0; i < 4; i++) {
        if (sys->padEnable[i] == TRUE) {
            Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_FINGER_1P + i], i);
        } else {
            Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_FINGER_1P + i], 4);
        }
    }
}

void fn_1_152D4(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        sys->chrSel[i] = GwPlayerConf[i].charNo;
        sys->comDif[i] = GwPlayerConf[i].dif;
    }
    sys->selComNo = 3 - sys->playerNum;
    for (i = 0; i < 4; i++) {
        sys->chrSelEnd[i] = TRUE;
    }
    sys->selComNo = 3 - sys->playerNum;
}

void fn_1_153D0(void)
{
    int i; //r31
    HuVecF *fingerPosP; //r30
    MDMODEL_WORK *model; //r29
    MDSPRITE_WORK *sprite; //r28
    HuVecF *chrPosP; //r27
    MDCAMERA_WORK *camera; //r26
    HUSPRGRPID playerNoGrpId; //r25
    HUSPRGRPID comDifGrpId; //r24

    HuVecF pos3D; //sp+0x14
    HuVecF pos2D; //sp+0x8

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    playerNoGrpId = sprite->grpId[MDSPR_GRP_PLAYERNO];
    comDifGrpId = sprite->grpId[MDSPR_GRP_COMDIF];
    HuSprGrpPosSet(playerNoGrpId, 0, 0);
    HuSprGrpPosSet(comDifGrpId, 0, 0);
    for (i = 0; i < 4; i++) {
        fingerPosP = model->posP[i + MDMODEL_FINGER_1P];
        chrPosP = model->posP[sys->chrSel[i] + MDMODEL_CAP_CHR_00];
        *fingerPosP = *chrPosP;
        fingerPosP->x -= 60;
        fingerPosP->y += 105;
        fingerPosP->z += 30;
        pos3D = *chrPosP;
        Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
        HuSprPosSet(playerNoGrpId, (int)i, pos2D.x, pos2D.y - 18);
        HuSprPosSet(comDifGrpId, (int)i, pos2D.x, pos2D.y - 18);
    }
}

BOOL fn_1_15590(int playerNo, BOOL comSelF)
{
    int i; //r31
    int padNo; //r30

    s8 selFlag[10]; //sp+0x8
    if (sys->chrSelEnd[playerNo] == TRUE) {
        return FALSE;
    }
    if (comSelF == FALSE) {
        padNo = playerNo;
    } else if (comSelF == TRUE) {
        padNo = 0;
    }
#ifdef TARGET_PC
    {   /* Vita port: tap a character to pick it */
        u32 taken = 0;
        for(i=0; i<4; i++) {
            if(i != playerNo && (comSelF ? sys->chrSelEnd[i] : sys->padEnable[i])) {
                taken |= 1u << sys->chrSel[i];
            }
        }
        PortTouchChars(padNo, sys->chrSel[playerNo], &sys->model->posP[MDMODEL_CAP_CHR_00], 10, 5, taken, sys->camera->camera[MDCAMERA_MAIN].bit);
    }
#endif
    if ((sys->pad->DStkDown[padNo] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_RIGHT) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_UP) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_DOWN)) {
        for (i = 0; i < 10; i++) {
            selFlag[i] = -1;
        }
        for (i = 0; i < 4; i++) {
            if (comSelF == FALSE) {
                if (i == playerNo) {
                    continue;
                }
                if (sys->padEnable[i] == FALSE) {
                    continue;
                }
            } else if (comSelF == TRUE) {
                if (i == playerNo) {
                    continue;
                }
                if (sys->chrSelEnd[i] == FALSE) {
                    continue;
                }
            }
            selFlag[sys->chrSel[i]] = 0;
        }
        if (sys->pad->DStkDown[padNo] & PAD_BUTTON_LEFT) {
            for (i = 0; i < 4; i++) {
                if (--sys->chrSel[playerNo] == -1) {
                    sys->chrSel[playerNo] = 9;
                }
                if (selFlag[sys->chrSel[playerNo]] == -1) {
                    break;
                }
            }
        } else if (sys->pad->DStkDown[padNo] & PAD_BUTTON_RIGHT) {
            for (i = 0; i < 4; i++) {
                sys->chrSel[playerNo] = ++sys->chrSel[playerNo] % 10;
                if (selFlag[sys->chrSel[playerNo]] == -1) {
                    break;
                }
            }
        } else if (sys->pad->DStkDown[padNo] & PAD_BUTTON_UP) {
            static s8 fixPos[5][4] = {
                { 0, 4, 1, 3 },
                { 1, 0, 2, 4 },
                { 2, 1, 3, 0 },
                { 3, 2, 4, 1 },
                { 4, 3, 0, 2 },
            };
            if (sys->chrSel[playerNo] < 5) {
                for (i = 0; i < 4; i++) {
                    if (selFlag[fixPos[sys->chrSel[playerNo]][i] + 5] == -1) {
                        sys->chrSel[playerNo] = fixPos[sys->chrSel[playerNo]][i] + 5;
                        break;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (selFlag[fixPos[sys->chrSel[playerNo] - 5][i]] == -1) {
                        sys->chrSel[playerNo] = fixPos[sys->chrSel[playerNo] - 5][i];
                        break;
                    }
                }
            }
        } else if (sys->pad->DStkDown[padNo] & PAD_BUTTON_DOWN) {
            static s8 fixPos[5][4] = {
                { 0, 1, 4, 2 },
                { 1, 2, 0, 3 },
                { 2, 3, 1, 4 },
                { 3, 4, 2, 0 },
                { 4, 0, 3, 1 },
            };
            if (sys->chrSel[playerNo] < 5) {
                for (i = 0; i < 4; i++) {
                    if (selFlag[fixPos[sys->chrSel[playerNo]][i] + 5] == -1) {
                        sys->chrSel[playerNo] = fixPos[sys->chrSel[playerNo]][i] + 5;
                        break;
                    }
                }
            } else {
                for (i = 0; i < 4; i++) {
                    if (selFlag[fixPos[sys->chrSel[playerNo] - 5][i]] == -1) {
                        sys->chrSel[playerNo] = fixPos[sys->chrSel[playerNo] - 5][i];
                        break;
                    }
                }
            }
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

void fn_1_15BF4(void)
{
    int i; //r31
    s8 selFlag[10];
    int temp = 0;
    for (i = 0; i < 10; i++) {
        selFlag[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (sys->chrSelEnd[i] == TRUE) {
            selFlag[sys->chrSel[i]] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (selFlag[i] == -1) {
            sys->chrSel[sys->comPlayerNo[sys->selComNo]] = i;
            break;
        }
    }
}

void fn_1_15CF8(s32 mdlNo, s32 cameraNo)
{
    MDCAMERA *camera; //r31
    HuVecF *posP; //r30
    MDMODEL_WORK *model; //r29
    HuVecF *rotP; //r28
    MDCAMERA_WORK *cameraWork; //r27

    float rotY;
    HuVecF dir;

    cameraWork = sys->camera;
    camera = &cameraWork->camera[cameraNo];
    model = sys->model;
    posP = model->posP[mdlNo];
    rotP = model->rotP[mdlNo];
    dir.x = camera->pos.x - posP->x;
    dir.y = camera->pos.y - posP->y;
    dir.z = camera->pos.z - posP->z;
    rotY = HuAtan(dir.x, dir.z);
    rotP->y = rotY;
}

void fn_1_15DE8(void)
{
    int i; //r31
    int j; //r30
    int comNum; //r29

    static s8 teamPlayer[3][4] = {
        { 0, 1, 2, 3 },
        { 0, 2, 1, 3 },
        { 0, 3, 1, 2 },
    };
    static s8 teamOrder[3][4] = {
        { 0, 1, 2, 3 },
        { 0, 2, 1, 3 },
        { 0, 2, 3, 1 },
    };
    static s8 teamChr[45][2] = {
        { 0, 1 }, { 0, 2 }, { 0, 3 }, { 0, 4 }, { 0, 5 }, { 0, 6 }, { 0, 7 }, { 0, 8 }, { 0, 9 },
        { 1, 2 }, { 1, 3 }, { 1, 4 }, { 1, 5 }, { 1, 6 }, { 1, 7 }, { 1, 8 }, { 1, 9 },
        { 2, 3 }, { 2, 4 }, { 2, 5 }, { 2, 6 }, { 2, 7 }, { 2, 8 }, { 2, 9 },
        { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 }, { 3, 8 }, { 3, 9 },
        { 4, 5 }, { 4, 6 }, { 4, 7 }, { 4, 8 }, { 4, 9 },
        { 5, 6 }, { 5, 7 }, { 5, 8 }, { 5, 9 },
        { 6, 7 }, { 6, 8 }, { 6, 9 },
        { 7, 8 }, { 7, 9 },
        { 8, 9 },
    };

    comNum = 0;
    for (i = 0; i < 2; i++) {
        sys->teamPlayer[0][i] = teamPlayer[sys->teamOrderNo][i];
        sys->teamPlayer[1][i] = teamPlayer[sys->teamOrderNo][i + 2];
    }
    for (i = 0; i < 4; i++) {
        sys->teamOrder[i] = teamOrder[sys->teamOrderNo][i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 45; j++) {
            if ((sys->chrSel[sys->teamPlayer[i][0]] == teamChr[j][0] && sys->chrSel[sys->teamPlayer[i][1]] == teamChr[j][1])
                || (sys->chrSel[sys->teamPlayer[i][1]] == teamChr[j][0] && sys->chrSel[sys->teamPlayer[i][0]] == teamChr[j][1])) {
                sys->teamNo[i] = j;
                break;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        sys->teamComPlayerNo[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (!sys->padEnable[teamPlayer[sys->teamOrderNo][i]]) {
            sys->teamComPlayerNo[comNum] = teamPlayer[sys->teamOrderNo][i];
            comNum++;
            if (comNum >= 3) {
                break;
            }
        }
    }
}

void fn_1_16168(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        sys->teamOrderBackup[i] = sys->teamOrder[i];
    }
}

void fn_1_161B8(void)
{
    int i; //r31
    int comNum; //r30

    static s8 tourPlayer[4][4] = {
        { 0, 1, 2, 3 },
        { 1, 0, 2, 3 },
        { 2, 0, 1, 3 },
        { 3, 0, 1, 2 },
    };
    static s8 tourOrder[4][4] = {
        { 0, 1, 2, 3 },
        { 1, 0, 2, 3 },
        { 1, 2, 0, 3 },
        { 1, 2, 3, 0 },
    };

    comNum = 0;
    for (i = 0; i < 4; i++) {
        sys->tourOrder[i] = tourOrder[sys->tourOrderNo][i];
    }
    for (i = 0; i < 3; i++) {
        sys->tourComPlayerNo[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (!sys->padEnable[tourPlayer[sys->tourOrderNo][i]]) {
            sys->tourComPlayerNo[comNum] = tourPlayer[sys->tourOrderNo][i];
            comNum++;
            if (comNum >= 3) {
                break;
            }
        }
    }
}

void fn_1_16308(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        sys->tourOrderBackup[i] = sys->tourOrder[i];
    }
}

void fn_1_16358(void)
{
    MGDATA *mg; //r31
    int j; //r30
    int choice; //r29
    int i; //r28
    MDMODEL_WORK *model = sys->model; //r27

    for (i = 0; i < 6; i++) {
        sys->genreEnable[i] = 0;
    }
    sys->genreEnable[0] = 1;
    {
    s8 type4[3] = { 0, 0, 0 };
    j = 0;
    mg = &mgDataTbl[j];
    do {
        if (type4[0] == 0 && mg->type == MG_TYPE_4P && (mg->flag & MG_FLAG_NOSTORY) == 0) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type4[0] = 1;
            }
        } else if (type4[1] == 0 && mg->type == MG_TYPE_1VS3 && (mg->flag & MG_FLAG_NOSTORY) == 0) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type4[1] = 1;
            }
        } else if (type4[2] == 0 && mg->type == MG_TYPE_2VS2 && (mg->flag & MG_FLAG_NOSTORY) == 0 && (choice = GWMgUnlockGet(j + 0x1F5)) == 1) {
            type4[2] = 1;
        }
        j++;
        mg++;
    } while (mg->ovl != 0xFFFF);
    if (type4[0] == 1 && type4[1] == 1 && type4[2] == 1) {
        sys->genreEnable[1] = 1;
    }
    }
    {
    s8 type6[5] = { 0, 0, 0, 0, 0 };
    j = 0;
    mg = &mgDataTbl[j];
    do {
        if (type6[0] == 0 && mg->type == MG_TYPE_4P && (mg->flag & MG_FLAG_NOSTORY) == 0) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type6[0] = 1;
            }
        } else if (type6[1] == 0 && mg->type == MG_TYPE_1VS3 && (mg->flag & MG_FLAG_NOSTORY) == 0) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type6[1] = 1;
            }
        } else if (type6[2] == 0 && mg->type == MG_TYPE_2VS2 && (mg->flag & MG_FLAG_NOSTORY) == 0) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type6[2] = 1;
            }
        } else if (type6[3] == 0 && mg->type == MG_TYPE_KUPA) {
            choice = GWMgUnlockGet(j + 0x1F5);
                if (choice == 1) {
                type6[3] = 1;
            }
        } else if (type6[4] == 0 && mg->type == MG_TYPE_KETTOU && (choice = GWMgUnlockGet(j + 0x1F5)) == 1) {
            type6[4] = 1;
        }
        j++;
        mg++;
    } while (mg->ovl != 0xFFFF);
    if (type6[0] == 1 && type6[1] == 1 && type6[2] == 1 && type6[3] == 1 && type6[4] == 1) {
        sys->genreEnable[2] = 1;
    }
    }
    {
    s16 mgList[11] = { 0x1F6, 0x1F8, 0x1FA, 0x1FB, 0x1FE, 0x1FF, 0x200, 0x201, 0x202, 0x233, -1 };
    j = 0;
    mg = &mgDataTbl[mgList[j]];
    while (1) {
        choice = GWMgUnlockGet(mgList[j]);
        if (choice == 0) {
            sys->genreEnable[3] = 0;
            break;
        }
        j++;
        if (mgList[j] == -1) {
            sys->genreEnable[3] = 1;
            break;
        }
        mg = &mgDataTbl[mgList[j]];
    }
    }
    {
    j = 0;
    mg = &mgDataTbl[j];
    while (1) {
        if (mg->type == MG_TYPE_4P && (mg->flag & MG_FLAG_NOSTORY) == 0 && (choice = GWMgUnlockGet(j + 0x1F5)) == 1) {
            sys->genreEnable[4] = 1;
            break;
        }
        j++;
        mg++;
        if (mg->ovl == 0xFFFF) {
            break;
        }
    }
    }
    {
    j = 0;
    mg = &mgDataTbl[j];
    while (1) {
        if (mg->type == MG_TYPE_KETTOU && (choice = GWMgUnlockGet(j + 0x1F5)) == 1) {
            sys->genreEnable[5] = 1;
            break;
        }
        j++;
        mg++;
        if (mg->ovl == 0xFFFF) {
            break;
        }
    }
    }
    for (i = 0; i < 6; i++) {
        if (sys->genreEnable[i] == 0) {
            Hu3DModelTPLvlSet(model->mdlId[MDMODEL_CAPMODE_START + i], 0.2f);
        }
    }
}

void fn_1_16978(void)
{
    int i; //r31
    for (i = 0; i < 4; i++) {
        sdHealthLoss[i] = 0;
    }
    if (sys->selMatchMode == 0) {
        mgMatchMaxScore = 3;
    } else if (sys->selMatchMode == 1) {
        mgMatchMaxScore = 5;
    } else if (sys->selMatchMode == 2) {
        mgMatchMaxScore = 7;
    }
    if (sys->selTourMode == 0) {
        mgMatchGameType = 0;
    } else if (sys->selTourMode == 1) {
        mgMatchGameType = 1;
    } else if (sys->selTourMode == 2) {
        mgMatchGameType = 2;
    }
    if (sys->selGenre == 1) {
        GwPlayer[0].grp = 0;
        if (sys->selTourMode == 0) {
            GwPlayer[0].grp = 0;
            GwPlayer[1].grp = 1;
            GwPlayer[2].grp = 2;
            GwPlayer[3].grp = 3;
        } else if (sys->selTourMode == 1) {
            GwPlayer[0].grp = 0;
            GwPlayer[1].grp = 1;
            GwPlayer[2].grp = 1;
            GwPlayer[3].grp = 1;
            for (i = 0; i < 4; i++) {
                if (sys->tourOrder[i] < 1) {
                    GwPlayer[i].grp = 0;
                } else {
                    GwPlayer[i].grp = 1;
                }
            }
        } else if (sys->selTourMode == 2) {
            GwPlayer[0].grp = 0;
            GwPlayer[1].grp = 0;
            GwPlayer[2].grp = 1;
            GwPlayer[3].grp = 1;
            for (i = 0; i < 4; i++) {
                if (sys->teamOrder[i] < 2) {
                    GwPlayer[i].grp = 0;
                } else {
                    GwPlayer[i].grp = 1;
                }
            }
        }
    } else {
        GwPlayer[0].grp = 0;
        GwPlayer[1].grp = 1;
        GwPlayer[2].grp = 2;
        GwPlayer[3].grp = 3;
    }
    for (i = 0; i < 4; i++) {
        if (!sys->padEnable[i]) {
            GwPlayer[i].comF = TRUE;
        } else {
            GwPlayer[i].comF = FALSE;
        }
        GwPlayer[i].charNo = sys->chrSel[i];
        GwPlayer[i].dif = sys->comDif[i];
        if (sys->padNoEnable[i] != -1) {
            GwPlayer[i].padNo = sys->padNoConnect[i];
        } else {
            GwPlayer[i].padNo = -1;
        }
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo = i;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
}

void fn_1_17008(int cmd)
{
    int pan; //r30

    static int streamNo; //bss+0x28
    static int seNo; //bss+0x24
    switch (cmd) {
        case MDMINI_AUD_MUS_START:
            streamNo = HuAudBGMPlay(MSM_STREAM_MODE);
            break;

        case MDMINI_AUD_MUS_STOP:
            HuAudSStreamFadeOut(streamNo, 1000);
            break;

        case MDMINI_AUD_SE_CMN_MOVE:
        case MDMINI_AUD_SE_CMN_CONFIRM:
        case MDMINI_AUD_SE_CMN_CHRSEL:
        case MDMINI_AUD_SE_CMN_CANCEL:
        case MDMINI_AUD_SE_MENU_MOVE:
        case MDMINI_AUD_SE_BOARD_START:
        case MDMINI_AUD_SE_BOARD_ENTER1:
        case MDMINI_AUD_UNK9:
            if (cmd == MDMINI_AUD_SE_CMN_MOVE) {
                HuAudFXPlay(MSM_SE_CMN_01);
            } else if (cmd == MDMINI_AUD_SE_CMN_CONFIRM) {
                HuAudFXPlay(MSM_SE_CMN_03);
            } else if (cmd == MDMINI_AUD_SE_CMN_CHRSEL) {
                HuAudFXPlay(MSM_SE_CMN_02);
            } else if (cmd == MDMINI_AUD_SE_CMN_CANCEL) {
                HuAudFXPlay(MSM_SE_CMN_04);
            } else if (cmd == MDMINI_AUD_SE_MENU_MOVE) {
                HuAudFXPlay(MSM_SE_CMN_05);
            } else if (cmd == MDMINI_AUD_SE_BOARD_START) {
                HuAudFXPlay(MSM_SE_MENU_27);
            } else if (cmd == MDMINI_AUD_SE_BOARD_ENTER1) {
                HuAudFXPlay(MSM_SE_MENU_28);
            } else if (cmd == MDMINI_AUD_UNK9) {
                seNo = HuAudFXPlay(MSM_SE_MENU_29);
            }
            break;

        case MDMINI_AUD_SE_STAR_ENTER:
        case MDMINI_AUD_SE_STAR_CONFIRM:
        {
            int pan = fn_1_171B4(MDMODEL_STAR, MDCAMERA_FG);
            if (cmd == MDMINI_AUD_SE_STAR_ENTER) {
                HuAudFXPlayPan(MSM_SE_GUIDE_56, pan);
            } else if (cmd == MDMINI_AUD_SE_STAR_CONFIRM) {
                HuAudFXPlayPan(MSM_SE_GUIDE_56, pan);
            }
        }

        break;

        case MDMINI_AUD_SE_CHR_MARIO:
        case MDMINI_AUD_SE_CHR_MARIO + 1:
        case MDMINI_AUD_SE_CHR_MARIO + 2:
        case MDMINI_AUD_SE_CHR_MARIO + 3:
        case MDMINI_AUD_SE_CHR_MARIO + 4:
        case MDMINI_AUD_SE_CHR_MARIO + 5:
        case MDMINI_AUD_SE_CHR_MARIO + 6:
        case MDMINI_AUD_SE_CHR_MARIO + 7:
        case MDMINI_AUD_SE_CHR_MARIO + 8:
        case MDMINI_AUD_SE_CHR_MINIKOOPA:
        {
            static int charSe[10] = {
                MSM_SE_VOICE_MARIO + 11,
                MSM_SE_VOICE_LUIGI + 11,
                MSM_SE_VOICE_PEACH + 11,
                MSM_SE_VOICE_YOSHI + 11,
                MSM_SE_VOICE_WARIO + 11,
                MSM_SE_VOICE_DAISY + 11,
                MSM_SE_VOICE_WALUIGI + 11,
                MSM_SE_VOICE_KINOPIO + 11,
                MSM_SE_VOICE_TERESA + 11,
                MSM_SE_VOICE_MINIKOOPAR + 11
            };
            int pan = fn_1_171B4((cmd - MDMINI_AUD_SE_CHR_MARIO) + MDMODEL_CAP_CHR_00, MDCAMERA_MAIN);
            HuAudFXPlayPan(charSe[cmd - MDMINI_AUD_SE_CHR_MARIO], pan);
        }
        break;

        case MDMINI_AUD_SE_ALL_STOP:
            HuAudAllStop();
            break;
    }
}

int fn_1_171B4(int mdlNo, int cameraNo)
{
    MDCAMERA *camera; //r31
    MDMODEL_WORK *model; //r30

    MDCAMERA_WORK *cameraWork; //r29
    HuVecF *posP; //r28
    int result; //r27

    HuVecF pos2D;

    cameraWork = sys->camera;
    camera = &cameraWork->camera[cameraNo];
    model = sys->model;
    posP = model->posP[mdlNo];
    Hu3D3Dto2D(posP, camera->bit, &pos2D);
    result = MSM_PAN_LEFT + ((MSM_PAN_WIDTH / HU_DISP_WIDTH) * pos2D.x);
    return result;
}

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
        { "STAR", MDCAMERA_FG },
        { "STAGE", MDCAMERA_MAIN },
        { "STAGE_CHR", MDCAMERA_MAIN },
        { "MARIO", MDCAMERA_MAIN },
        { "LUIGI", MDCAMERA_MAIN },
        { "PEACH", MDCAMERA_MAIN },
        { "YOSHI", MDCAMERA_MAIN },
        { "WARIO", MDCAMERA_MAIN },
        { "DAISY", MDCAMERA_MAIN },
        { "WALUIGI", MDCAMERA_MAIN },
        { "KINOPIO", MDCAMERA_MAIN },
        { "TERESA", MDCAMERA_MAIN },
        { "MINIKOOPA", MDCAMERA_MAIN },
        { "CAP_MAN_1P", MDCAMERA_MAIN },
        { "CAP_MAN_2P", MDCAMERA_MAIN },
        { "CAP_MAN_3P", MDCAMERA_MAIN },
        { "CAP_MAN_4P", MDCAMERA_MAIN },
        { "CAP_COM_1P", MDCAMERA_MAIN },
        { "CAP_COM_2P", MDCAMERA_MAIN },
        { "CAP_COM_3P", MDCAMERA_MAIN },
        { "CAP_COM_4P", MDCAMERA_MAIN },
        { "CAP_CHR_00", MDCAMERA_MAIN },
        { "CAP_CHR_01", MDCAMERA_MAIN },
        { "CAP_CHR_02", MDCAMERA_MAIN },
        { "CAP_CHR_03", MDCAMERA_MAIN },
        { "CAP_CHR_04", MDCAMERA_MAIN },
        { "CAP_CHR_05", MDCAMERA_MAIN },
        { "CAP_CHR_06", MDCAMERA_MAIN },
        { "CAP_CHR_07", MDCAMERA_MAIN },
        { "CAP_CHR_08", MDCAMERA_MAIN },
        { "CAP_CHR_09", MDCAMERA_MAIN },
        { "CAP_MODE_00", MDCAMERA_MAIN },
        { "CAP_MODE_01", MDCAMERA_MAIN },
        { "CAP_MODE_02", MDCAMERA_MAIN },
        { "CAP_MODE_03", MDCAMERA_MAIN },
        { "CAP_MODE_04", MDCAMERA_MAIN },
        { "CAP_MODE_05", MDCAMERA_MAIN },
        { "CAP_WIN", MDCAMERA_MAIN },
        { "CAP_GENRE", MDCAMERA_MAIN },
        { "FINGER_1P", MDCAMERA_MAIN },
        { "FINGER_2P", MDCAMERA_MAIN },
        { "FINGER_3P", MDCAMERA_MAIN },
        { "FINGER_4P", MDCAMERA_MAIN },
        { "RING_1P", MDCAMERA_MAIN },
        { "RING_2P", MDCAMERA_MAIN },
        { "RING_3P", MDCAMERA_MAIN },
        { "RING_4P", MDCAMERA_MAIN },
        { "VS", MDCAMERA_MAIN },
        { "FONTBGFILTER", MDCAMERA_FG },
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

s8 lbl_1_bss_0;

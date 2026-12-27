// The original callers saw no prototype for MdRingScaleSet (implicit declaration: double argument).
#define MdRingScaleSet MdRingScaleSet_proto
#ifdef TARGET_PC
#ifdef TARGET_PC
#include "port/touch_ui.h"
#endif
#include <stdlib.h>
#include "port/test_env.h"
#endif
#include "REL/mdstoryDll.h"
#undef MdRingScaleSet

#include "REL/mdstoryDll/effect.c"

#include "game/wipe.h"
#include "game/charman.h"
#include "messnum/syshelp.h"

#define MDSTORY_STAR_NONE 0
#define MDSTORY_STAR_MOT_NONE 0

typedef struct MdStoryCharMotInfo_s {
    float time;
    int motNo;
} MDSTORY_CHRMOTINFO;

static void fn_1_2204(void);
static void fn_1_24FC(void);
static void fn_1_2D88(void);
static void fn_1_3438(void);
static void fn_1_3C2C(void);

static BOOL fn_1_46E4(int param);
static BOOL fn_1_48EC(int param);
static BOOL fn_1_4A98(int param);
static BOOL fn_1_53D4(int param);
static BOOL fn_1_5B08(int param);
static BOOL fn_1_709C(int param);
static BOOL fn_1_766C(int param);
static BOOL fn_1_7FB4(int param);
static BOOL fn_1_81F8(int param);
static BOOL fn_1_8388(int param);

static void fn_1_8610(void);
static void fn_1_872C(void);
static void fn_1_87F4(void);
static BOOL fn_1_8948(int playerNo);
static void fn_1_8B94(int mdlNo, int cameraNo);
static void fn_1_8C84(void);
static void fn_1_9384(int cmd);
static int fn_1_9524(int mdlNo, int cameraNo);

char *lbl_1_data_144 = "26";

static OMOVL MBDll[7] = {
    DLL_w01sdll,
    DLL_w02sdll,
    DLL_w03sdll,
    DLL_w04sdll,
    DLL_w05sdll,
    DLL_w06sdll,
    DLL_w07sdll,
};

static int MBDataDir[7] = {
    DATA_w01s,
    DATA_w02s,
    DATA_w03s,
    DATA_w04s,
    DATA_w05s,
    DATA_w06s,
    DATA_w07s
};

static HuVecF CharPos[7][2] = {
    { { -250, 0, 0 }, { -250, 0, 0 } },
    { { -125, 0, 0 }, { -125, 0, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 125, 0, 0 }, { 139, 17.5f, -500 } },
    { { 275, 9, -300 }, { 266, 2, -200 } },
    { { -250, -250, 0 }, { -250, -250, 0 } },
    { { -125, -250, 0 }, { -140.5f, -270, -400 } },
};

static HuVecF CharRot[7][2] = {
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 10, -2, 0 }, { 10, -4, 0 } },
    { { 0, -3, 0 }, { 0, -6, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 } },
    { { 0, 0, 0 }, { 0, 0, 0 } },
};

MD_FUNC MdFlowTbl[5] = {
    fn_1_2204,
    fn_1_24FC,
    fn_1_2D88,
    fn_1_3438,
    fn_1_3C2C,
};

MD_PROC MdProcTbl[10] = {
    fn_1_46E4,
    fn_1_48EC,
    fn_1_4A98,
    fn_1_53D4,
    fn_1_5B08,
    fn_1_709C,
    fn_1_766C,
    fn_1_7FB4,
    fn_1_81F8,
    fn_1_8388,
};

SYS sysWork;
SYS *sys;
SYS *sysP;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

int _prolog(void) {
    const VoidFunc* ctors = _ctors;
    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void) {
    const VoidFunc* dtors = _dtors;
    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    static int closeDir[7] = {
        DATA_w01s,
        DATA_w02s,
        DATA_w03s,
        DATA_w04s,
        DATA_w05s,
        DATA_w06s,
        DATA_w07s
    };
    int i;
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
    _ClearFlag(FLAG_BOARD_TUTORIAL);
    GWPartyFSet(FALSE);
    for(i=0; i<7; i++) {
        HuDataDirClose(closeDir[i]);
    }
    sys->objman = omInitObjMan(512, 8192);
    sys->ovlHis = omOvlHisGet(0);
    sys->evtNo = sys->ovlHis->evtno;
    omGameSysInit(sys->objman);
    sys->obj[MDSTORY_OBJ_DEBUGFONT] = omAddObj(sys->objman, 100, 0, 0, MdObjDebugFontCreate);
    sys->obj[MDSTORY_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDSTORY_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDSTORY_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDSTORY_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDSTORY_OBJ_PAD] = omAddObj(sys->objman, 101, 0, 0, MdObjPadMain);
    sys->obj[MDSTORY_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDSTORY_OBJ_PAD]->data) {
        OSReport("sys->obj[MDSTORY_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDSTORY_OBJ_PAD]->data;
    sys->obj[MDSTORY_OBJ_CAMERA] = omAddObj(sys->objman, 102, 0, 0, MdObjCameraCreate);
    sys->obj[MDSTORY_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDSTORY_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDSTORY_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDSTORY_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDSTORY_OBJ_LIGHT] = omAddObj(sys->objman, 103, 0, 0, MdObjLightCreate);
    sys->obj[MDSTORY_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDSTORY_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDSTORY_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDSTORY_OBJ_LIGHT]->data;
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
    sys->texbuf = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDTEXBUF_WORK), HU_MEMNUM_OVL);
    if(!sys->texbuf) {
        OSReport("sys->texbuf = NULL...\n");
    }
    sys->ring = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDRING_WORK), HU_MEMNUM_OVL);
    if(!sys->ring) {
        OSReport("sys->ring = NULL...\n");
    }
    sys->star = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSTORY_STAR), HU_MEMNUM_OVL);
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
    sys->mainProc = HuPrcChildCreate(MdMain, 105, 12288, 0, sys->objman);
}

void MdMain(void)
{
    if(sys->evtNo == 1) {
        omOvlReturn(1);
        HuPrcEnd();
        while(1) {
            HuPrcVSleep();
        }
    }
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
    int i;
    OSTick tick;
    s16 charNo;

    while(1) {
        switch(sys->loadState) {
            case MD_LOAD_STATE_NONE:
                break;

            case 1:
                CharDataClose(-1);
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_board);
                while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
                OSReport("Finished!\n");
                HuAR_MRAMtoARAM(DATA_board);
                while(HuARDMACheck());
                HuDataDirClose(DATA_board);
                sys->loadState = 2;
                break;

            case 2:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_storymode);
                while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
                OSReport("Finished!\n");
                sys->loadProcReady = FALSE;
                sys->loadState = 3;
                break;

            case 3:
                if(sys->loadProcReady == TRUE) {
                    sys->loadState = 4;
                }
                break;

            case 4:
                for(i=0; i<4; i++) {
                    if(i == 0) {
                        charNo = GwPlayerConf[0].charNo;
                    } else {
                        charNo = i+9;
                    }
                    tick = OSGetTick();
                    sys->loadAsyncStat = HuDataDirReadAsync(charDataDirTbl[charNo][4]);
                    while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                        HuPrcVSleep();
                    }
                    OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
                    OSReport("Finished!\n");
                    CharMotionInit(charNo);
                }
                sys->loadState = 5;
                break;

            case 5:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

static void fn_1_C24(void)
{
    MDSTORY_STAR *star;
    MDMODEL_WORK *model;
    HuVecF *posP;
    MDCAMERA_WORK *camera;
    int i;
    HuVecF *rotP;
    MDMESS_WORK *mess;
    HuVecF *scaleP;

    static float curveData[5] = {
        0,
        16,
        64,
        32,
        -65
    };
    static HuVecF unkPos = { 220, 292, 1000 };

    static HuVecF pos2D[2];
    static HuVecF pos3D[2];
    static float lerpTime;
    static float lerpOfsTime;
    static float curveTime;
    static float lerpT;
    static float lerpOfsT;
    static float curveT;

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
    fn_1_8B94(MDMODEL_STAR, MDCAMERA_FG);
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
                lerpTime = 0;
                lerpOfsTime = 0;
                curveTime = 0;
                lerpT = 0;
                lerpOfsT = 0;
                curveT = 0;
                MdMathCurveInit(5, sys->curveTime, curveData, sys->curveSlope);
                star->mode = 2;
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90_REV, &lerpTime, &lerpT, 60);
                MdMathOscillate(MDMATH_OSC_180, &lerpOfsTime, &lerpOfsT, 60);
                MdMathOscillate(MDMATH_OSC_0, &curveTime, &curveT, 60);
                MdMathLerp(&posP->x, 0, 45, lerpOfsT);
                MdMathCurveGet(&posP->y, 5, sys->curveTime, curveData, sys->curveSlope, curveT);
                MdMathLerp(&posP->z, 1800, 1300, lerpT);
                MdMathLerp(&rotP->y, 0, 360, lerpT);
                if(lerpTime >= 1) {
                    star->mode = 3;
                }
                break;

            case 3:
                break;

            case 4:
                lerpTime = 0;
                lerpOfsTime = 0;
                lerpT = 0;
                lerpOfsT = 0;
                pos2D[0].x = 64;
                pos2D[0].y = 320;
                pos2D[0].z = 1000;
                pos2D[1].x = 288;
                pos2D[1].y = 240;
                pos2D[1].z = 1000;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&pos2D[i], camera->camera[MDCAMERA_FG].bit, &pos3D[i]);
                }
                star->mode = 5;
                break;

            case 5:
                MdMathOscillate(MDMATH_OSC_90, &lerpTime, &lerpT, 30);
                MdMathLerp(&posP->x, pos3D[0].x, pos3D[1].x, lerpT);
                MdMathLerp(&posP->y, pos3D[0].y, pos3D[1].y, lerpT);
                MdMathLerp(&posP->z, pos3D[0].z, pos3D[1].z, lerpT);
                if(lerpTime >= 1) {
                    star->mode = 6;
                }
                break;

            case 6:
                break;

            case 7:
                lerpTime = 0;
                lerpOfsTime = 0;
                curveTime = 0;
                lerpT = 0;
                lerpOfsT = 0;
                curveT = 0;
                pos3D[0].x = 0;
                pos3D[0].y = -65;
                pos3D[0].z = 1300;
                pos2D[1].x = 220;
                pos2D[1].y = 292;
                pos2D[1].z = 1000;
                Hu3D2Dto3D(&pos2D[1], camera->camera[MDCAMERA_FG].bit, &pos3D[1]);
                star->mode = 8;
                break;

            case 8:
                MdMathOscillate(MDMATH_OSC_90, &lerpTime, &lerpT, 30);
                MdMathOscillate(MDMATH_OSC_180, &lerpOfsTime, &lerpOfsT, 30);
                MdMathLerp(&posP->x, pos3D[0].x, pos3D[1].x, lerpT);
                MdMathLerp(&posP->y, pos3D[0].y, pos3D[1].y, lerpT);
                MdMathLerpOfs(&posP->z, pos3D[0].z, pos3D[1].z, lerpT, lerpOfsT);
                if(lerpTime >= 1) {
                    star->mode = 9;
                }
                fn_1_8B94(MDMODEL_STAR, MDCAMERA_FG);
                break;

            case 10:
                lerpTime = 0;
                lerpOfsTime = 0;
                curveTime = 0;
                lerpT = 0;
                lerpOfsT = 0;
                curveT = 0;
                pos3D[0].x = 0;
                pos3D[0].y = -65;
                pos3D[0].z = 1300;
                pos2D[1].x = 220;
                pos2D[1].y = 292;
                pos2D[1].z = 1000;
                Hu3D2Dto3D(&pos2D[1], camera->camera[MDCAMERA_FG].bit, &pos3D[1]);
                star->mode = 11;
                break;

            case 11:
                MdMathOscillate(MDMATH_OSC_90_REV, &lerpTime, &lerpT, 30);
                MdMathOscillate(MDMATH_OSC_180, &lerpOfsTime, &lerpOfsT, 30);
                MdMathLerp(&posP->x, pos3D[1].x, pos3D[0].x, lerpT);
                MdMathLerp(&posP->y, pos3D[1].y, pos3D[0].y, lerpT);
                MdMathLerpOfs(&posP->z, pos3D[1].z, pos3D[0].z, lerpT, -1.0f*lerpOfsT);
                if(lerpTime >= 1) {
                    star->mode = 12;
                }
                fn_1_8B94(MDMODEL_STAR, MDCAMERA_FG);
                break;

            case 12:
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
        HuPrcVSleep();
    }
}

static void fn_1_1728(void)
{
    MDSTORY_PLAYERSPR *playerSpr;
    HuVec2f *playerNoScale;
    int i;
    MDSPRITE_WORK *sprite;
    HUSPRGRPID playerNoGrpId;
    MDCAMERA_WORK *camera;
    MDMODEL_WORK *model;

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    playerNoGrpId = sprite->grpId[MDSPR_GRP_13];
    for(playerSpr=&sys->playerSpr[0], i=0; i<1; i++, playerSpr++) {
        playerSpr->mode = 0;
    }
    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        playerNoGrpId = sprite->grpId[MDSPR_GRP_13];
        HuSprGrpPosSet(playerNoGrpId, 0, 0);
        for(playerSpr=&sys->playerSpr[0], i=0; i<1; i++, playerSpr++) {
            playerNoScale = MdSpriteScaleGet(sprite, MDSPR_GRP_13, i);
            switch(playerSpr->mode) {
                case 0:
                case 3:
                case 6:
                    break;

                case 1:
                    HuSprDispOn(playerNoGrpId, i);
                    playerNoScale->x = 0;
                    playerNoScale->y = 0;
                    playerSpr->time = 0;
                    playerSpr->ofsTime = 0;
                    playerSpr->t = 0;
                    playerSpr->ofsT = 0;
                    playerSpr->mode = 2;
                    break;

                case 2:
                    MdMathOscillate(MDMATH_OSC_90, &playerSpr->time, &playerSpr->t, 15);
                    MdMathOscillate(MDMATH_OSC_180, &playerSpr->ofsTime, &playerSpr->ofsT, 15);
                    MdMathLerpOfs(&playerNoScale->x, 0, 1, playerSpr->t, 0.5f*playerSpr->ofsT);
                    playerNoScale->y = playerNoScale->x;
                    if(playerSpr->time >= 1) {
                        playerSpr->mode = 3;
                    }
                    break;

                case 4:
                    playerSpr->time = 0;
                    playerSpr->ofsTime = 0;
                    playerSpr->t = 0;
                    playerSpr->ofsT = 0;
                    playerSpr->mode = 5;
                    break;

                case 5:
                    MdMathOscillate(MDMATH_OSC_90, &playerSpr->time, &playerSpr->t, 15);
                    MdMathLerp(&playerNoScale->x, 1, 0, playerSpr->t);
                    playerNoScale->y = playerNoScale->x;
                    if(playerSpr->time >= 1) {
                        HuSprDispOff(playerNoGrpId, i);
                        playerSpr->mode = 6;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

static void fn_1_1A40(void)
{
    MDSTORY_CHR *chr;
    int i;
    MDMODEL_WORK *model;
    HuVecF *posP;
    HuVecF *rotP;
    MDCAMERA_WORK *camera;
    MDSPRITE_WORK *sprite;

    HuVecF *scaleP;
    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;

    for(chr=&sys->chr[0], i=0; i<7; i++, chr++) {
        chr->mode = 0;
    }
    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        for(chr=&sys->chr[0], i=0; i<7; i++, chr++) {
            if(i != 0 && i != 1 && i != 2 && i != 5) {
                posP = model->posP[i+MDMODEL_CHR0];
                rotP = model->rotP[i+MDMODEL_CHR0];
                scaleP = model->scaleP[i+MDMODEL_CHR0];
                switch(chr->mode) {
                    case 0:
                        break;

                    case 1:
                        *posP = CharPos[i][0];
                        *rotP = CharRot[i][0];
                        chr->mode = 0;
                        break;

                    case 2:
                    case 3:
                        chr->origPos = *posP;
                        chr->origRot = *rotP;
                        if(chr->mode == 2) {
                            chr->pos = CharPos[i][1];
                            chr->rot = CharRot[i][1];
                        } else if(chr->mode == 3) {
                            chr->pos = CharPos[i][0];
                            chr->rot = CharRot[i][0];
                        }
                        chr->time = 0;
                        chr->ofsTime = 0;
                        chr->t = 0;
                        chr->ofsT = 0;
                        if(chr->mode == 2) {
                            chr->mode = 4;
                        } else if(chr->mode == 3) {
                            chr->mode = 5;
                        }
                        break;

                    case 4:
                    case 5:
                        if(chr->mode == 4) {
                            MdMathOscillate(MDMATH_OSC_0, &chr->time, &chr->t, 15);
                        } else if(chr->mode == 5) {
                            MdMathOscillate(MDMATH_OSC_0, &chr->time, &chr->t, 15);
                        }
                        MdMathLerp(&posP->x, chr->origPos.x, chr->pos.x, chr->t);
                        MdMathLerp(&posP->y, chr->origPos.y, chr->pos.y, chr->t);
                        MdMathLerp(&posP->z, chr->origPos.z, chr->pos.z, chr->t);
                        MdMathLerp(&rotP->x, chr->origRot.x, chr->rot.x, chr->t);
                        MdMathLerp(&rotP->y, chr->origRot.y, chr->rot.y, chr->t);
                        MdMathLerp(&rotP->z, chr->origRot.z, chr->rot.z, chr->t);
                        if(chr->time >= 1) {
                            chr->mode = 0;
                        }
                        break;
                }
            }
        }
        HuPrcVSleep();
    }
}

static void fn_1_1E3C(void)
{
    while(1) {
        MdRingMain();
        HuPrcVSleep();
    }
}

static void fn_1_1E54(void)
{
    MDMESS_WORK *mess;

    mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, MDMESS_WIN_MAIN);
        HuPrcVSleep();
    }
}

static void fn_1_1E98(void)
{
    MDMESS_WORK *mess;

    mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, MDMESS_WIN_HELP);
        HuPrcVSleep();
    }
}

void MdInit(void)
{
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdRingCreate();
    MdModelCreate(sys->model, sys->camera);
    MdToueiTexBufInit();
    HuPrcVSleep();
    HuDataDirClose(DATA_mdstory);
    HuPrcVSleep();
    MdToueiMdlInit();
    sys->starProc = HuPrcChildCreate(fn_1_C24, 107, 12288, 0, sys->objman);
    sys->playerSprProc = HuPrcChildCreate(fn_1_1728, 108, 12288, 0, sys->objman);
    sys->chrProc = HuPrcChildCreate(fn_1_1A40, 109, 12288, 0, sys->objman);
    sys->mainWinProc = HuPrcChildCreate(fn_1_1E54, 110, 4096, 0, sys->objman);
    sys->textWinProc = HuPrcChildCreate(fn_1_1E98, 111, 4096, 0, sys->objman);
    sys->loadState = MD_LOAD_STATE_NONE;
    sys->loadAsyncStat = 0;
    sys->loadProcReady = FALSE;
    sys->loadDir = DATA_selmenu;
    sys->loadProc = HuPrcChildCreate(LoadProc, 106, 12288, 0, sys->objman);
    HuPrcVSleep();
}

void MdClose(void)
{
    if(!sys->skipWipeF) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        WipeWait();
    }
    HuAudAllStop();
    MdMessKill(sys->mess);
    if(sys->ovlCallMode == MD_OVLCALL_GOTO) {
        omOvlGoto(sys->nextDll, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_CALL) {
        omOvlCall(sys->nextDll, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_RETURN) {
        omOvlReturn(1);
    }
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

static void fn_1_2204(void)
{
    int i;
    MDMODEL_WORK *model;
    MDSPRITE_WORK *sprite;
    MDSTORY_CHR *chr;

    MDCAMERA_WORK *camera;
    MDMESS_WORK *mess;

    camera = sys->camera;
    sprite = sys->sprite;
    model = sys->model;
    mess = sys->mess;
    chr = &sys->chr[0];
    MdSpriteDispSet(sprite, MDSPR_GRP_WIN, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_LR, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_UDLR, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_13, FALSE);
    MdSpriteDispSet(sprite, MDSPR_GRP_14, FALSE);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], 1);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAGE], 1);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_STAGE_BG], 1);
    for(i=0; i<MDMODEL_CHR_MAX; i++) {
        Hu3DModelAttrSet(model->mdlId[i+MDMODEL_CHR0], 1);
    }
    for(i=0; i<MDMODEL_TOUEI_MAX; i++) {
        Hu3DModelAttrSet(model->mdlId[i+MDMODEL_TOUEI0], 1);
    }
    for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
        Hu3DModelAttrSet(model->mdlId[i+MDMODEL_TOUEI_OBJ0], 1);
    }
    Hu3DModelAttrSet(model->mdlId[MDMODEL_22], 1);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_23], 1);
    Hu3DModelAttrSet(model->mdlId[MDMODEL_RING], 1);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_FONTBGFILTER], 1);
    CharMotionVoiceOnSet(0, 47, 0);
    CharMotionVoiceOnSet(1, 6, 0);
    CharMotionVoiceOnSet(2, 6, 0);
    CharMotionVoiceOnSet(3, 6, 0);
    CharMotionVoiceOnSet(4, 6, 0);
    CharMotionVoiceOnSet(5, 6, 0);
    CharMotionVoiceOnSet(6, 6, 0);
    for(i=0; i<1; i++) {
        MdRingDispSet(i, FALSE);
    }
    sys->ringProc = HuPrcChildCreate(fn_1_1E3C, 104, 12288, 0, sys->objman);
    for(i=0; i<MDMODEL_CHR_MAX; i++) {
        chr[i].mode = 1;
    }
    HuPrcSleep(2);
    MdProcCall(0, 0);
    HuPrcVSleep();
    sys->loadState = MD_LOAD_STATE_BOARD_LOAD;
    sys->subMode = 0;
    sys->flowMode = 1;
}

static void fn_1_24FC(void)
{
    MDMESS_WORK *mess;
    int choice;
    MDSTORY_STAR *star;

    MDMODEL_WORK *model;
    MDSTORY_PLAYERSPR *playerSpr;
    MDSTORY_CHR *chr;

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch(sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->subMode = 1;
            break;

        case 1:
            WipeColorSet(255, 255, 255);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            fn_1_9384(0);
            WipeWait();
            MdProcWait(9, 0);
            MdProcCall(0, 0);
            MdProcWait(3, FALSE);
            MdProcCall(0, 0);
            MdMessWinOpen(mess, MDMESS_WIN_MAIN, MDMESS_WIN_NOSPEAKER, 0, 0, 0, 32, 372, 512, 64, 0);
            MdMessWinOpen(mess, MDMESS_WIN_MAIN, MDMESS_WIN_NOSPEAKER, 0, 0, 0, 56, 376, 464, 64, 0);
            MdMessWinOpen(mess, MDMESS_WIN_HELP, MDMESS_WIN_NOSPEAKER, 0, 0, 1, 64, 340, 448, 32, 0);
            MdMessWinSpeedSet(mess, MDMESS_WIN_HELP, 0);
            MdMessWinAttrSet(mess, MDMESS_WIN_MAIN, HUWIN_ATTR_ALIGN_CENTER);
            MdMessWinAttrSet(mess, MDMESS_WIN_HELP, HUWIN_ATTR_ALIGN_CENTER);
            MdMessWinPad1Set(mess, MDMESS_WIN_MAIN);
            star->motNext = 2;
            MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_ENTER, MDMESS_WIN_LIST_END);
            fn_1_9384(8);
            while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                HuPrcVSleep();
            }
            repeatCont:
            if(GwCommon.storyContinue == TRUE) {
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_CONTINUE, MDMESS_WIN_LIST_END);
                while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if(choice == -1) {
                    quitPrompt:
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_QUIT, MDMESS_WIN_LIST_END);
                    while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                        HuPrcVSleep();
                    }
                    choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                    if(choice == -1) {
                        goto repeatCont;
                    }
                    if(choice == 1) {
                        goto repeatCont;
                    }
                    if(choice == 0) {
                        MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                        MdProcWait(3, TRUE);
                        MdProcCall(0, 0);
                        WipeColorSet(255, 255, 255);
                        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                        fn_1_9384(1);
                        WipeWait();
                        while(sys->loadState != MD_LOAD_STATE_CHAR_LOAD) {
                            HuPrcVSleep();
                        }
                        omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
                        sys->ovlCallMode = MD_OVLCALL_RETURN;
                        sys->nextDll = DLL_mdseldll;
                        sys->skipWipeF = TRUE;
                        sys->exitF = TRUE;
                    }
                } else if(choice == 0) {
                    SLBoardLoadStory();
                    sys->loadProcReady = TRUE;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdProcWait(9, 1);
                    MdProcCall(0, 0);
                    MdProcWait(3, TRUE);
                    MdProcCall(0, 0);
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    fn_1_9384(1);
                    WipeWait();
                    while(sys->loadState != MD_LOAD_STATE_DONE) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_CALL;
                    sys->nextDll = DLL_storymodedll;
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                } else if(choice == 1) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_NEW_WARN, MDMESS_WIN_LIST_END);
                    while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                        HuPrcVSleep();
                    }
                }
            }
            sys->subMode = 2;
            break;

        case 2:
            MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_START, MDMESS_WIN_LIST_END);
            while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                HuPrcVSleep();
            }
            choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
            if(choice == -1) {
                sys->subMode = 1;
                goto quitPrompt;
            } else if(choice == 0) {
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_START_YES, MDMESS_WIN_LIST_END);
                while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                    HuPrcVSleep();
                }
                sys->subMode = 3;
            } else if(choice == 1) {
                sys->subMode = 3;
            }
            break;

        case 3:
            MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
            MdProcWait(9, 1);
            MdProcCall(0, 0);
            star->mode = 1;
            star->motNext = 3;
            while(star->mode != 3) {
                HuPrcVSleep();
            }
            sys->subMode = 0;
            sys->flowMode = 2;
            break;
    }
}

static void fn_1_2D88(void)
{
    int i;
    MDMESS_WORK *mess;
    MDMODEL_WORK *model;
    int choice;
    MDSTORY_STAR *star;
    MDSTORY_PLAYERSPR *playerSpr;
    MDSTORY_CHR *chr;

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch(sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            for(i=0; i<4; i++) {
                if(sys->unk23[i] == -1) {
                    sys->unk27[i] = 0;
                } else {
                    sys->unk27[i] = sys->unk23[i];
                }
                sys->unk2B[i] = 0;
            }
            sys->subMode = 1;
            break;

        case 1:
            choice = MdProcCall(4, 0);
            if(choice == TRUE) {
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_CHRSEL, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                star->motNext = 2;
                sys->subMode = 2;
            }
            break;

        case 2:
            choice = MdProcCall(8, 0);
            if(choice == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
            }
            break;

        case 3:
            choice = fn_1_8948(0);
            if(choice == TRUE) {
                fn_1_9384(2);
                fn_1_87F4();
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_9384(4);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_QUIT, MDMESS_WIN_LIST_END);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->subMode = 4;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_9384(3);
                fn_1_9384(sys->unk27[0]+10);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->unk2B[0] = 1;
                Hu3DModelAttrSet(model->mdlId[MDMODEL_23], 1);
                playerSpr[0].mode = 1;
                Hu3DMotionShiftSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], model->motId[sys->unk27[0]*3+MDMODEL_MOT_CHR0+1], 0, 8, 0);
                chr[sys->unk27[0]].mode = 2;
                MdRingModeSet(0, 1);
                MdRingOfsSet(0, 0, 0, 0);
                MdRingMdlSet(0, sys->unk27[0]+MDMODEL_TOUEI0);
                MdRingScaleSet(0, 0.92f);
                MdProcWait(4, 2);
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 3;
            }
            break;

        case 4:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if(choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if(choice == -1 || choice == 1) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_CHRSEL, MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                    sys->subMode = 3;
                } else if(choice == 0) {
                    star->motNext = 2;
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_23], 1);
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdProcWait(3, TRUE);
                    MdProcCall(0, 0);
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                    fn_1_9384(1);
                    WipeWait();
                    while(sys->loadState != MD_LOAD_STATE_CHAR_LOAD) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 0, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_RETURN;
                    sys->nextDll = DLL_mdseldll;
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                }
            }
            break;
    }
}

static void fn_1_3438(void)
{
    MDMODEL_WORK *model;
    MDMESS_WORK *mess;
    MDSTORY_STAR *star;
    MDSTORY_PLAYERSPR *playerSpr;
    MDSTORY_CHR *chr;

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch(sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->unk2F = 0;
            Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_TOUEI1], sys->unk2F);
            sys->subMode = 1;
            break;

        case 1:
            if(MdProcCall(5, 0) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
            break;

        case 2:
            star->motNext = 2;
            MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_DIFSEL, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
            MdProcWait(2, 0);
            MdProcCall(0, 0);
            sys->subMode = 3;
            break;

        case 3:
            if((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if(--sys->unk2F == -1) {
                        sys->unk2F = 3;
                    }
                    if(GW_UNLOCKED(GwCommon.veryHardUnlock) == FALSE && sys->unk2F == 2) {
                        sys->unk2F = 1;
                    }
                    sys->cursorMode = 0;
                } else if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->unk2F = (++sys->unk2F)%4;
                    if(GW_UNLOCKED(GwCommon.veryHardUnlock) == FALSE && sys->unk2F == 2) {
                        sys->unk2F = 3;
                    }
                    sys->cursorMode = 1;
                }
                fn_1_9384(2);
                Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_TOUEI1], sys->unk2F);
                MdProcWait(5, 1);
                MdProcCall(0, 0);
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_9384(4);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->subMode = 5;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_9384(3);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->subMode = 8;
            }
            break;

        case 4:
            if(MdProcCall(5, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
            }
            break;

        case 5:
            if(MdProcCall(2, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 6;
            }
            break;

        case 6:
            if(MdProcCall(5, 2) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 7;
            }
            break;

        case 7:
            if(MdProcCall(4, 3) == TRUE) {
                MdProcCall(0, 0);
                sys->unk2B[0] = 0;
                playerSpr[0].mode = 4;
                Hu3DMotionShiftSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], model->motId[sys->unk27[0]*3+MDMODEL_MOT_CHR0], 0, 8, 0);
                chr[sys->unk27[0]].mode = 3;
                MdRingModeSet(0, 4);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_CHRSEL, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
                sys->subMode = 2;
                sys->flowMode = 2;
            }
            break;

        case 8:
            if(MdProcCall(2, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 9;
            }
            break;

        case 9:
            if(MdProcCall(5, 3) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 0;
                sys->flowMode = 4;
            }
            break;
    }
}

static void fn_1_3C2C(void)
{
    MDMESS_WORK *mess;
    int choice;
    MDSTORY_STAR *star;
    MDMODEL_WORK *model;
    int i;
    MDSTORY_PLAYERSPR *playerSpr;
    MDSTORY_CHR *chr;

    model = sys->model;
    mess = sys->mess;
    star = sys->star;
    playerSpr = &sys->playerSpr[0];
    chr = &sys->chr[0];
    switch(sys->subMode) {
        case 0:
            MdProcCall(0, 0);
            sys->unk30 = 0;
            sys->subMode = 1;
            break;

        case 1:
            if(MdProcCall(6, 0) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
            }
            break;

        case 2:
            star->motNext = 2;
            MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_WORLD+sys->unk30, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, MDMESS_WIN_HELP, FALSE, MESS_SYSHELP_MENU_SEL, MDMESS_WIN_LIST_END);
            MdProcWait(2, 0);
            MdProcCall(0, 0);
            sys->subMode = 3;
            break;

        case 3:
            if((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT)) {
                if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                    if(--sys->unk30 == -1) {
                        sys->unk30 = 4;
                    }
                    sys->cursorMode = 0;
                } else if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                    sys->unk30 = (++sys->unk30)%5;
                    sys->cursorMode = 1;
                }
                fn_1_9384(2);
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_WORLD+sys->unk30, MDMESS_WIN_LIST_END);
                for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
                    if(i == sys->unk30) {
                        Hu3DModelAttrReset(model->mdlId[i+MDMODEL_TOUEI_OBJ0], 1);
                    } else {
                        Hu3DModelAttrSet(model->mdlId[i+MDMODEL_TOUEI_OBJ0], 1);
                    }
                }
                sys->subMode = 4;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_9384(4);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->subMode = 5;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_9384(3);
                star->motNext = 3;
                MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                MdMessWinHomeClear(mess, MDMESS_WIN_HELP);
                sys->subMode = 8;
            }
            break;

        case 4:
            if(MdProcCall(6, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 3;
            }
            break;

        case 5:
            if(MdProcCall(2, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 6;
            }
            break;

        case 6:
            if(MdProcCall(6, 2) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 7;
            }
            break;

        case 7:
            if(MdProcCall(5, 4) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 2;
                sys->flowMode = 3;
            }
            break;

        case 8:
            if(MdProcCall(2, 1) == TRUE) {
                MdProcCall(0, 0);
                sys->subMode = 9;
            }
            break;

        case 9:
            if(MdProcCall(6, 3) == TRUE) {
                MdProcCall(0, 0);
                star->motNext = 2;
                MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_WORLD_CONFIRM, MDMESS_WIN_LIST_END);
                fn_1_9384(9);
                sys->subMode = 10;
            }
            break;

        case 10:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if(choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if(choice == -1 || choice == 1) {
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, TRUE, MESS_STORYMODE_SYS_WORLD_RETRY, MDMESS_WIN_LIST_END);
                    sys->subMode = 11;
                } else if(choice == 0) {
                    MdProcCall(0, 0);
                    fn_1_8C84();
                    sys->loadProcReady = TRUE;
                    MdMessWinMesSet(mess, MDMESS_WIN_MAIN, FALSE, MESS_STORYMODE_SYS_WORLD_START, MDMESS_WIN_LIST_END);
                    while(!MdMessWinCheck(mess, MDMESS_WIN_MAIN)) {
                        HuPrcVSleep();
                    }
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    WipeColorSet(255, 255, 255);
                    WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                    fn_1_9384(1);
                    fn_1_9384(7);
                    while(WipeCheckEnd()) {
                        MdProcCall(4, 4);
                        HuPrcVSleep();
                    }
                    while(sys->loadState != MD_LOAD_STATE_DONE) {
                        HuPrcVSleep();
                    }
                    omOvlHisChg(0, sys->ovlHis->ovl, 1, sys->ovlHis->stat);
                    sys->ovlCallMode = MD_OVLCALL_CALL;
                    sys->nextDll = DLL_storymodedll;
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                }
            }
            break;

        case 11:
            choice = MdMessWinCheck(mess, MDMESS_WIN_MAIN);
            if(choice == TRUE) {
                choice = MdMessWinChoiceGet(mess, MDMESS_WIN_MAIN);
                if(choice == -1 || choice == 1) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    MdProcWait(6, 4);
                    MdProcCall(0, 0);
                    sys->subMode = 2;
                } else if(choice == 0) {
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, MDMESS_WIN_MAIN);
                    sys->unk2B[0] = 0;
                    playerSpr[0].mode = 4;
                    Hu3DMotionShiftSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], model->motId[sys->unk27[0]*3+MDMODEL_MOT_CHR0], 0, 8, 0);
                    chr[sys->unk27[0]].mode = 3;
                    MdRingModeSet(0, 4);
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_RING], 1);
                    MdProcWait(7, 0);
                    MdProcCall(0, 0);
                    sys->subMode = 1;
                    sys->flowMode = 2;
                }
            }
            break;
    }
}

typedef struct MdStoryLerpData_s {
    HuVecF hvrA;
    HuVecF centerA;
    HuVecF hvrB;
    HuVecF centerB;
    int type;
    float step;
} MDSTORY_LERP_DATA;

static BOOL fn_1_46E4(int param)
{
    sys->initF[0] = FALSE;
    sys->initF[1] = FALSE;
    sys->initF[2] = FALSE;
    sys->initF[3] = FALSE;
    sys->initF[4] = FALSE;
    sys->initF[5] = FALSE;
    sys->time[0] = 0.0f;
    sys->time[1] = 0.0f;
    sys->time[2] = 0.0f;
    sys->time[3] = 0.0f;
    sys->time[4] = 0.0f;
    sys->time[5] = 0.0f;
    sys->time[6] = 0.0f;
    sys->t[0] = 0.0f;
    sys->t[1] = 0.0f;
    sys->t[2] = 0.0f;
    sys->t[3] = 0.0f;
    sys->t[4] = 0.0f;
    sys->t[5] = 0.0f;
    sys->t[6] = 0.0f;
    return FALSE;
}

static BOOL fn_1_48EC(int param)
{
    MDSTORY_LERP_DATA *lerpP;
    MDCAMERA_WORK *cameraWork;
    MDCAMERA *camera;

    static MDSTORY_LERP_DATA lerpData[1] = {
        {
            { -90, -12, 2500 },
            { 0, 400, 1750 },
            { -90, 0, 2500 },
            { 0, 200, -250 },
            MDMATH_OSC_90_REV,
            30
        }
    };

    cameraWork = sys->camera;
    camera = &cameraWork->camera[MDCAMERA_MAIN];
    lerpP = &lerpData[param];
    MdMathOscillate(lerpP->type, &sys->time[0], &sys->t[0], lerpP->step);
    MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], lerpP->step);
    MdMathLerp(&camera->hvr.x, lerpP->hvrA.x, lerpP->hvrB.x, sys->t[0]);
    MdMathLerp(&camera->hvr.y, lerpP->hvrA.y, lerpP->hvrB.y, sys->t[0]);
    MdMathLerp(&camera->hvr.z, lerpP->hvrA.z, lerpP->hvrB.z, sys->t[0]);
    MdMathLerp(&camera->center.x, lerpP->centerA.x, lerpP->centerB.x, sys->t[0]);
    MdMathLerp(&camera->center.y, lerpP->centerA.y, lerpP->centerB.y, sys->t[0]);
    MdMathLerp(&camera->center.z, lerpP->centerA.z, lerpP->centerB.z, sys->t[0]);
    if(sys->time[0] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_4A98(int param)
{
    HuVec2f *sprPos;
    MDSPRITE_WORK *sprite;
    HUSPRGRPID grpId;
    HuVec2f *sprScale;
    MDCAMERA_WORK *camera;

    static HuVecF pos[4];

    HuVecF pos2D;
    HuVecF pos3D;

    camera = sys->camera;
    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_CURSOR_UDLR];
    if(!sys->initF[2]) {
        pos3D.x = 0;
        pos3D.y = 145;
        pos3D.z = 400;
        Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
        pos[0].x = -64.0f;
        pos[0].y = pos2D.y;
        pos[0].z = 0;
        pos[1].x = pos2D.x-80;
        pos[1].y = pos2D.y;
        pos[1].z = 0;
        pos[2].x = 640.0f;
        pos[2].y = pos2D.y;
        pos[2].z = 0;
        pos[3].x = 80+pos2D.x;
        pos[3].y = pos2D.y;
        pos[3].z = 0;
        if(param == 0) {
            HuSprGrpPosSet(grpId, 0, 0);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
            sprPos->x = pos[0].x;
            sprPos->y = pos[0].y;
            HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
            sprPos->x = pos[2].x;
            sprPos->y = pos[2].y;
            HuSprAttrReset(grpId, 1, HUSPR_ATTR_DISPOFF);
        } else if(param == 2) {
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
            sprPos->x = pos[1].x;
            sprPos->y = pos[1].y;
            HuSprTPLvlSet(grpId, 4, 0);
            HuSprAttrReset(grpId, 4, HUSPR_ATTR_DISPOFF);
        } else if(param == 3) {
            sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
            sprPos->x = pos[3].x;
            sprPos->y = pos[3].y;
            HuSprTPLvlSet(grpId, 5, 0);
            HuSprAttrReset(grpId, 5, HUSPR_ATTR_DISPOFF);
        }
        sys->initF[2] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[4], &sys->t[4], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
        MdMathLerp(&sprPos->x, pos[0].x, pos[1].x, sys->t[4]);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
        MdMathLerp(&sprPos->x, pos[2].x, pos[3].x, sys->t[4]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[4], &sys->t[4], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
        MdMathLerp(&sprPos->x, pos[1].x, pos[0].x, sys->t[4]);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
        MdMathLerp(&sprPos->x, pos[3].x, pos[2].x, sys->t[4]);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_180, &sys->time[4], &sys->t[4], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
        sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 0);
        MdMathLerp(&sprPos->x, pos[1].x, pos[1].x-24, sys->t[4]);
        MdMathLerp(&sprScale->x, 1, 1.5f, sys->t[4]);
        MdMathLerp(&sprScale->y, 1, 1.5f, sys->t[4]);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
        sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 4);
        MdMathLerp(&sprPos->x, pos[1].x, pos[1].x-24, sys->t[4]);
        MdMathLerp(&sprScale->x, 1, 1.5f, sys->t[4]);
        MdMathLerp(&sprScale->y, 1, 1.5f, sys->t[4]);
        HuSprTPLvlSet(grpId, 4, sys->t[4]);
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_180, &sys->time[4], &sys->t[4], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
        sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 1);
        MdMathLerp(&sprPos->x, pos[3].x, 24+pos[3].x, sys->t[4]);
        MdMathLerp(&sprScale->x, 1, 1.5f, sys->t[4]);
        MdMathLerp(&sprScale->y, 1, 1.5f, sys->t[4]);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
        sprScale = MdSpriteScaleGet(sprite, MDSPR_GRP_CURSOR_UDLR, 5);
        MdMathLerp(&sprPos->x, pos[3].x, 24+pos[3].x, sys->t[4]);
        MdMathLerp(&sprScale->x, 1, 1.5f, sys->t[4]);
        MdMathLerp(&sprScale->y, 1, 1.5f, sys->t[4]);
        HuSprTPLvlSet(grpId, 5, sys->t[4]);
    }
    if(sys->time[4] >= 1.0f) {
        if(param == 1) {
            MdSpriteDispSet(sprite, MDSPR_GRP_CURSOR_UDLR, FALSE);
        } else if(param == 2) {
            HuSprAttrSet(grpId, 4, HUSPR_ATTR_DISPOFF);
        } else if(param == 3) {
            HuSprAttrSet(grpId, 5, HUSPR_ATTR_DISPOFF);
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_53D4(int param)
{
    MDSPRITE_WORK *sprite;
    HuVec2f *bgScale;
    HuVec2f *topPos;
    HuVec2f *bottomPos;
    HuVec2f *topScale;
    HuVec2f *bottomScale;

    HuVec2f *bgPos;
    HUSPRGRPID grpId;

    static int updateMode;
    static float openY;
    static float closeY;
    static float bgScaleY;

    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_WIN];
    topPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_FRAME_TOP);
    bottomPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_FRAME_BOTTOM);
    bgPos = MdSpritePosGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_BG);
    topScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_FRAME_TOP);
    bottomScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_FRAME_BOTTOM);
    bgScale = MdSpriteScaleGet(sprite, MDSPR_GRP_WIN, MDSPR_WIN_BG);
    if(!sys->initF[3]) {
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
        sys->initF[3] = TRUE;
    }
    if(param == FALSE) {
        if(updateMode == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time[5], &sys->t[5], 12);
            MdMathLerp(&topPos->y, 0, -2, sys->t[5]);
            MdMathLerp(&bottomPos->y, 0, 2, sys->t[5]);
            MdMathLerp(&topScale->x, 0, 72, sys->t[5]);
            MdMathLerp(&bottomScale->x, 0, 72, sys->t[5]);
            MdMathLerp(&bgScale->x, 0, 1, sys->t[5]);
            if(sys->time[5] >= 1) {
                sys->time[5] = 0;
                updateMode = 1;
            }
        } else if(updateMode == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time[5], &sys->t[5], 15);
            MdMathLerp(&topPos->y, -2, -28, sys->t[5]);
            MdMathLerp(&bottomPos->y, 2, 32, sys->t[5]);
            MdMathLerp(&bgScale->y, 0, 8, sys->t[5]);
            if(sys->time[5] >= 1) {
                updateMode = 2;
            }
        }
    } else if(param == TRUE) {
        if(updateMode == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time[5], &sys->t[5], 15);
            MdMathLerp(&topPos->y, openY, -2, sys->t[5]);
            MdMathLerp(&bottomPos->y, closeY, 2, sys->t[5]);
            MdMathLerp(&bgScale->y, bgScaleY, 0, sys->t[5]);
            if(sys->time[5] >= 1) {
                sys->time[5] = 0;
                updateMode = 1;
            }
        } else if(updateMode == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->time[5], &sys->t[5], 12);
            MdMathLerp(&topPos->y, -2, 0, sys->t[5]);
            MdMathLerp(&bottomPos->y, 2, 0, sys->t[5]);
            MdMathLerp(&topScale->x, 72, 0, sys->t[5]);
            MdMathLerp(&bottomScale->x, 72, 0, sys->t[5]);
            MdMathLerp(&bgScale->x, 1, 0, sys->t[5]);
            if(sys->time[5] >= 1) {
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

static BOOL fn_1_5B08(int param)
{
    MDMODEL_WORK *model;
    int i;
    HuVecF *scaleP;
    HuVecF *posP;
    HuVecF *rotP;
    MDCAMERA_WORK *camera;
    MDSPRITE_WORK *sprite;
    MDSTORY_STAR *star;
    MDSTORY_EFFECT *effectDot;
    HuVecF *pos;
    MDSTORY_EFFECT *effectGlow;
    HuVecF *posGlow;

    static HuVecF initPos = { 0, 0, -1000 };
    static HuVecF startPos[7] = {
        { -330, 400, -600 },
        { -110, 400, -600 },
        { 110, 400, -600 },
        { 330, 400, -600 },
        { -220, 130, -600 },
        { 0, 130, -600 },
        { 220, 130, -600 },
    };
    static HuVecF selPos[4] = {
        { 120, -160, 750 },
        { 120, -160, 750 },
        { 120, -160, 750 },
        { 120, -160, 750 },
    };
    static MDSTORY_EFFECT *effectP[2];
    static HuVecF pos2D[2];
    static HuVecF pos3D[2];

    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    star = sys->star;
    if(!sys->initF[0]) {
        if(param == 0) {
            for(i=0; i<MDMODEL_CHR_MAX; i++) {
                posP = model->posP[i+MDMODEL_TOUEI0];
                rotP = model->rotP[i+MDMODEL_TOUEI0];
                scaleP = model->scaleP[i+MDMODEL_TOUEI0];
                *posP = initPos;
                scaleP->x = 0;
                scaleP->y = 0;
                scaleP->z = 0;
                Hu3DModelAttrReset(model->mdlId[i+MDMODEL_TOUEI0], 1);
                Hu3DModelAttrReset(model->mdlId[i+MDMODEL_CHR0], 1);
            }
            Hu3DModelAttrReset(model->mdlId[MDMODEL_STAGE_BG], 1);
            Hu3DLayerHookSet(9, MdToueiLayerHook);
            fn_1_9384(6);
        } else if(param == 2) {
            star->mode = 7;
            fn_1_9384(6);
        } else if(param == 3) {
            star->mode = 10;
            fn_1_9384(6);
        } else if(param == 4) {
            effectP[0] = ParticleDotCreate(sprite->animP[MDSPR_ANIM_7], 4, camera->camera[MDCAMERA_MAIN].bit);
            effectP[1] = ParticleGlowCreate(sprite->animP[MDSPR_ANIM_8], 4, camera->camera[MDCAMERA_MAIN].bit);
            pos = model->posP[sys->unk27[0]+MDMODEL_TOUEI0];
            effectDot = effectP[0];
            ParticleDotPosSet(effectDot, pos);
            for(i=0; i<MDMODEL_CHR_MAX; i++) {
                Hu3DModelAttrSet(model->mdlId[i+MDMODEL_TOUEI0], 1);
                Hu3DModelAttrSet(model->mdlId[i+MDMODEL_CHR0], 1);
            }
            Hu3DModelAttrSet(model->mdlId[MDMODEL_STAGE_BG], 1);
            Hu3DModelAttrSet(model->mdlId[MDMODEL_RING], 1);
            Hu3DModelAttrReset(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], 1);
            Hu3DLayerHookSet(9, NULL);
            Hu3DModelLayerSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], 1);
            Hu3DModelCameraSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], camera->camera[MDCAMERA_MAIN].bit);
            pos2D[1].x = 352;
            pos2D[1].y = 224;
            pos2D[1].z = 1500;
            Hu3D2Dto3D(&pos2D[1], camera->camera[MDCAMERA_MAIN].bit, &pos3D[1]);
            *model->posP[sys->unk27[0]+MDMODEL_CHR0] = *model->posP[sys->unk27[0]+MDMODEL_TOUEI0];
            model->posP[sys->unk27[0]+MDMODEL_CHR0]->y -= 200;
            pos3D[0] = *model->posP[sys->unk27[0]+MDMODEL_CHR0];
            model->rotP[sys->unk27[0]+MDMODEL_CHR0]->x = 0;
            model->rotP[sys->unk27[0]+MDMODEL_CHR0]->y = 0;
            model->rotP[sys->unk27[0]+MDMODEL_CHR0]->z = 0;
            model->scaleP[sys->unk27[0]+MDMODEL_CHR0]->x = 2;
            model->scaleP[sys->unk27[0]+MDMODEL_CHR0]->y = 2;
            model->scaleP[sys->unk27[0]+MDMODEL_CHR0]->z = 2;
            HuSprAttrSet(sprite->grpId[MDSPR_GRP_13], 0, HUSPR_ATTR_DISPOFF);
            Hu3DMotionSet(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], model->motId[sys->unk27[0]*3+MDMODEL_MOT_CHR0+2]);
            Hu3DModelAttrReset(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(model->mdlId[sys->unk27[0]+MDMODEL_CHR0], HU3D_MOTATTR_PAUSE);
            fn_1_9384(5);
        }
        sys->initF[0] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 30);
        for(i=0; i<MDMODEL_CHR_MAX; i++) {
            posP = model->posP[i+MDMODEL_TOUEI0];
            rotP = model->rotP[i+MDMODEL_TOUEI0];
            scaleP = model->scaleP[i+MDMODEL_TOUEI0];
            MdMathLerp(&posP->x, initPos.x, startPos[i].x, sys->t[0]);
            MdMathLerp(&posP->y, initPos.y, startPos[i].y, sys->t[0]);
            MdMathLerp(&posP->z, initPos.z, startPos[i].z, sys->t[0]);
            MdMathLerp(&scaleP->x, 0, 1, sys->t[0]);
            MdMathLerp(&scaleP->y, 0, 1, sys->t[0]);
            MdMathLerp(&scaleP->z, 0, 0.1f, sys->t[0]);
        }
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        for(i=0; i<MDMODEL_CHR_MAX; i++) {
            posP = model->posP[i+MDMODEL_TOUEI0];
            rotP = model->rotP[i+MDMODEL_TOUEI0];
            scaleP = model->scaleP[i+MDMODEL_TOUEI0];
            MdMathLerp(&scaleP->x, 1, 0, sys->t[0]);
            MdMathLerp(&scaleP->y, 1, 0, sys->t[0]);
            MdMathLerp(&scaleP->z, 0.1f, 0, sys->t[0]);
        }
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 30);
        for(i=0; i<1; i++) {
            posP = model->posP[sys->unk27[i]+MDMODEL_TOUEI0];
            rotP = model->rotP[sys->unk27[i]+MDMODEL_TOUEI0];
            scaleP = model->scaleP[sys->unk27[i]+MDMODEL_TOUEI0];
            MdMathLerp(&posP->x, startPos[sys->unk27[i]].x, selPos[i].x, sys->t[0]);
            MdMathLerp(&posP->y, startPos[sys->unk27[i]].y, selPos[i].y, sys->t[0]);
            MdMathLerp(&posP->z, startPos[sys->unk27[i]].z, selPos[i].z, sys->t[1]);
        }
        for(i=0; i<MDMODEL_CHR_MAX; i++) {
            posP = model->posP[i+MDMODEL_TOUEI0];
            rotP = model->rotP[i+MDMODEL_TOUEI0];
            scaleP = model->scaleP[i+MDMODEL_TOUEI0];
            if(i != sys->unk27[0]) {
                MdMathLerp(&scaleP->x, 1, 0, sys->t[0]);
                MdMathLerp(&scaleP->y, 1, 0, sys->t[0]);
                MdMathLerp(&scaleP->z, 0.1f, 0, sys->t[0]);
            }
        }
        fn_1_87F4();
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 30);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 30);
        for(i=0; i<1; i++) {
            posP = model->posP[sys->unk27[i]+MDMODEL_TOUEI0];
            rotP = model->rotP[sys->unk27[i]+MDMODEL_TOUEI0];
            scaleP = model->scaleP[sys->unk27[i]+MDMODEL_TOUEI0];
            MdMathLerp(&posP->x, selPos[i].x, startPos[sys->unk27[i]].x, sys->t[0]);
            MdMathLerp(&posP->y, selPos[i].y, startPos[sys->unk27[i]].y, sys->t[0]);
            MdMathLerp(&posP->z, startPos[sys->unk27[i]].z, selPos[i].z, sys->t[1]);
        }
        for(i=0; i<MDMODEL_CHR_MAX; i++) {
            posP = model->posP[i+MDMODEL_TOUEI0];
            rotP = model->rotP[i+MDMODEL_TOUEI0];
            scaleP = model->scaleP[i+MDMODEL_TOUEI0];
            if(i != sys->unk27[0]) {
                MdMathLerp(&scaleP->x, 0, 1, sys->t[0]);
                MdMathLerp(&scaleP->y, 0, 1, sys->t[0]);
                MdMathLerp(&scaleP->z, 0, 0.1f, sys->t[0]);
            }
        }
        fn_1_87F4();
    } else if(param == 4) {
        posP = model->posP[sys->unk27[0]+MDMODEL_CHR0];
        rotP = model->rotP[sys->unk27[0]+MDMODEL_CHR0];
        scaleP = model->scaleP[sys->unk27[0]+MDMODEL_CHR0];
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 60);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 60);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[2], &sys->t[2], 60);
        MdMathLerp(&posP->x, pos3D[0].x, pos3D[1].x, sys->t[0]);
        MdMathLerp(&posP->y, pos3D[0].y, pos3D[1].y, sys->t[2]);
        MdMathLerpOfs(&posP->z, pos3D[0].z, pos3D[1].z, sys->t[0], 0.2f*sys->t[1]);
        posGlow = model->posP[sys->unk27[0]+MDMODEL_CHR0];
        effectGlow = effectP[1];
        ParticleGlowPosSet(effectGlow, posGlow);
        MdProcCall(3, 1);
    }
    if(sys->time[0] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_709C(int param)
{
    HuVecF *posP;
    HuVecF *scaleP;
    MDMODEL_WORK *model;
    MDCAMERA_WORK *camera;
    HuVecF *rotP;

    static HuVecF pos[2];

    camera = sys->camera;
    model = sys->model;
    posP = model->posP[MDMODEL_22];
    rotP = model->rotP[MDMODEL_22];
    scaleP = model->scaleP[MDMODEL_22];
    if(!sys->initF[0]) {
        if(param == 0) {
            posP->x = 0;
            posP->y = 145;
            posP->z = 400;
            scaleP->x = 0;
            scaleP->y = 0;
            scaleP->z = 0;
            Hu3DModelAttrReset(model->mdlId[MDMODEL_22], 1);
        } else if(param == 1) {
        } else if(param == 2) {
        } else if(param == 3) {
            pos[0] = *posP;
            pos[1].x = 525;
            pos[1].y = 365;
            pos[1].z = -50;
            fn_1_9384(6);
        } else if(param == 4) {
            fn_1_9384(6);
        }
        sys->initF[0] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdMathLerpScale(scaleP, 0, 1, sys->t[0]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdProcCall(2, sys->cursorMode+2);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 15);
        MdMathLerpScale(scaleP, 1, 0, sys->t[0]);
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 15);
        MdMathLerp(&posP->x, pos[0].x, pos[1].x, sys->t[0]);
        MdMathLerp(&posP->y, pos[0].y, pos[1].y, sys->t[0]);
        MdMathLerpOfs(&posP->z, pos[0].z, pos[1].z, sys->t[0], -1*sys->t[1]);
        MdMathLerpScale(scaleP, 1, 0.8f, sys->t[0]);
    } else if(param == 4) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 15);
        MdMathLerp(&posP->x, pos[1].x, pos[0].x, sys->t[0]);
        MdMathLerp(&posP->y, pos[1].y, pos[0].y, sys->t[0]);
        MdMathLerpOfs(&posP->z, pos[1].z, pos[0].z, sys->t[0], sys->t[1]);
        MdMathLerpScale(scaleP, 0.8f, 1, sys->t[0]);
    }
    fn_1_8B94(MDMODEL_22, MDCAMERA_MAIN);
    if(sys->time[0] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_766C(int param)
{
    MDMODEL_WORK *model;
    int i;
    HuVecF *posP[MDMODEL_TOUEI_OBJ_MAX];
    HuVecF *rotP[MDMODEL_TOUEI_OBJ_MAX];
    HuVecF *scaleP[MDMODEL_TOUEI_OBJ_MAX];
    MDCAMERA_WORK *camera;

    static HuVecF pos[2];

    camera = sys->camera;
    model = sys->model;
    for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
        posP[i] = model->posP[i+MDMODEL_TOUEI_OBJ0];
        rotP[i] = model->rotP[i+MDMODEL_TOUEI_OBJ0];
        scaleP[i] = model->scaleP[i+MDMODEL_TOUEI_OBJ0];
    }
    if(!sys->initF[0]) {
        if(param == 0) {
            for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
                posP[i]->x = 0;
                posP[i]->y = 145;
                posP[i]->z = 400;
                scaleP[i]->x = 0;
                scaleP[i]->y = 0;
                scaleP[i]->z = 0;
            }
            for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
                if(i == sys->unk30) {
                    Hu3DModelAttrReset(model->mdlId[i+MDMODEL_TOUEI_OBJ0], 1);
                } else {
                    Hu3DModelAttrSet(model->mdlId[i+MDMODEL_TOUEI_OBJ0], 1);
                }
            }
        } else if(param == 1) {
        } else if(param == 2) {
        } else if(param == 3) {
            pos[0] = *posP[sys->unk30];
            pos[1].x = -525;
            pos[1].y = 365;
            pos[1].z = -50;
            fn_1_9384(6);
        } else if(param == 4) {
            fn_1_9384(6);
        }
        sys->initF[0] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
            MdMathLerpScale(scaleP[i], 0, 1, sys->t[0]);
        }
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdProcCall(2, sys->cursorMode+2);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 15);
        for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
            MdMathLerpScale(scaleP[i], 1, 0, sys->t[0]);
        }
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 15);
        MdMathLerp(&posP[0]->x, pos[0].x, pos[1].x, sys->t[0]);
        MdMathLerp(&posP[0]->y, pos[0].y, pos[1].y, sys->t[0]);
        MdMathLerpOfs(&posP[0]->z, pos[0].z, pos[1].z, sys->t[0], -1*sys->t[1]);
        *posP[1] = *posP[0];
        *posP[2] = *posP[0];
        *posP[3] = *posP[0];
        *posP[4] = *posP[0];
        MdMathLerpScale(scaleP[0], 1, 0.8f, sys->t[0]);
        *scaleP[1] = *scaleP[0];
        *scaleP[2] = *scaleP[0];
        *scaleP[3] = *scaleP[0];
        *scaleP[4] = *scaleP[0];
    } else if(param == 4) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->time[1], &sys->t[1], 15);
        MdMathLerp(&posP[0]->x, pos[1].x, pos[0].x, sys->t[0]);
        MdMathLerp(&posP[0]->y, pos[1].y, pos[0].y, sys->t[0]);
        MdMathLerpOfs(&posP[0]->z, pos[1].z, pos[0].z, sys->t[0], sys->t[1]);
        *posP[1] = *posP[0];
        *posP[2] = *posP[0];
        *posP[3] = *posP[0];
        *posP[4] = *posP[0];
        MdMathLerpScale(scaleP[0], 0.8f, 1, sys->t[0]);
        *scaleP[1] = *scaleP[0];
        *scaleP[2] = *scaleP[0];
        *scaleP[3] = *scaleP[0];
        *scaleP[4] = *scaleP[0];
    }
    for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
        fn_1_8B94(i+MDMODEL_TOUEI_OBJ0, MDCAMERA_MAIN);
    }
    if(sys->time[0] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_7FB4(int param)
{
    HuVecF *scaleP;
    MDMODEL_WORK *model;
    int i;
    MDSTORY_STAR *star;

    model = sys->model;
    star = sys->star;
    if(!sys->initF[0]) {
        star->mode = 10;
        sys->initF[0] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[0], &sys->t[0], 30);
        scaleP = model->scaleP[sys->unk27[0]+MDMODEL_TOUEI0];
        MdMathLerp(&scaleP->x, 1, 0, sys->t[0]);
        MdMathLerp(&scaleP->y, 1, 0, sys->t[0]);
        MdMathLerp(&scaleP->z, 0.1f, 0, sys->t[0]);
        scaleP = model->scaleP[MDMODEL_22];
        MdMathLerpScale(scaleP, 0.8f, 0, sys->t[0]);
        for(i=0; i<MDMODEL_TOUEI_OBJ_MAX; i++) {
            scaleP = model->scaleP[i+MDMODEL_TOUEI_OBJ0];
            MdMathLerpScale(scaleP, 0.8f, 0, sys->t[0]);
        }
    }
    if(sys->time[0] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_81F8(int param)
{
    MDMODEL_WORK *model;
    HuVecF *scaleP;
    int mode;
    MDCAMERA_WORK *camera;
    HuVecF *posP;
    HuVecF *rotP;

    camera = sys->camera;
    model = sys->model;
    posP = model->posP[MDMODEL_23];
    rotP = model->rotP[MDMODEL_23];
    scaleP = model->scaleP[MDMODEL_23];
    if(!sys->initF[0]) {
        if(param == 0) {
            scaleP->x = 0.0f;
            scaleP->y = 0.0f;
            scaleP->z = 0.0f;
            Hu3DModelAttrReset(model->mdlId[MDMODEL_23], 1);
            fn_1_87F4();
        }
        sys->initF[0] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[0], &sys->t[0], 15);
        MdMathLerpScale(scaleP, 0, 4, sys->t[0]);
    }
    if(param == 0) {
        if(sys->time[0] >= 1.0f) {
            return TRUE;
        } else {
            return FALSE;
        }
    }
}

static BOOL fn_1_8388(int param)
{
    MDSPRITE_WORK *sprite;
    HUSPRGRPID grpId;
    HuVec2f *sprPos;

    static HuVecF pos[2] = { { 288, -128, 0 }, { 288, 64, 0 } };

    sprite = sys->sprite;
    grpId = sprite->grpId[MDSPR_GRP_14];
    if(!sys->initF[4]) {
        if(param == 0) {
            HuSprGrpPosSet(grpId, 0, 0);
            HuSprPosSet(grpId, 0, pos[1].x, pos[1].y);
            HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
        } else if(param == 1) {
        }
        sys->initF[4] = TRUE;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->time[6], &sys->t[6], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_14, 0);
        MdMathLerp(&sprPos->x, pos[0].x, pos[1].x, sys->t[6]);
        MdMathLerp(&sprPos->y, pos[0].y, pos[1].y, sys->t[6]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->time[6], &sys->t[6], 15);
        sprPos = MdSpritePosGet(sprite, MDSPR_GRP_14, 0);
        MdMathLerp(&sprPos->x, pos[1].x, pos[0].x, sys->t[6]);
        MdMathLerp(&sprPos->y, pos[1].y, pos[0].y, sys->t[6]);
    }
    if(sys->time[6] >= 1.0f) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static void fn_1_8610(void)
{
    int i;
    s8 padNo[4] = { 0, -1, -1, -1 };
    sys->unk1A = 0;
    for(i=0; i<4; i++) {
        sys->unk1F[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(padNo[i] == 0) {
            sys->unk1F[sys->unk1A] = i;
            sys->unk1B[i] = TRUE;
            sys->unk1A++;
        } else {
            sys->unk1B[i] = FALSE;
        }
    }
}

static void fn_1_872C(void)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_13];
    int unk = 0;
    GXColor color = { 255, 255, 255, 255 };
    int i;
    for(i=0; i<4; i++) {
        if(i == 0) {
            sys->unk23[i] = 0;
        } else {
            sys->unk23[i] = -1;
        }
    }
}

static void fn_1_87F4(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HuVecF *dstP = model->posP[MDMODEL_23];
    HuVecF *srcP = model->posP[sys->unk27[0]+MDMODEL_TOUEI0];
    HUSPRGRPID grpId = sprite->grpId[MDSPR_GRP_13];
    HuVecF pos3D;
    HuVecF pos2D;
    HuSprGrpPosSet(grpId, 0, 0);
    *dstP = *srcP;
    dstP->x -= 60;
    dstP->y += 105;
    dstP->z += 30;
    pos3D = *srcP;
    Hu3D3Dto2D(&pos3D, camera->camera[MDCAMERA_MAIN].bit, &pos2D);
    HuSprPosSet(grpId, 0, pos2D.x, pos2D.y-18);
}

static BOOL fn_1_8948(int playerNo)
{
    static s8 dirTbl[4][7] = {
        { 0, 6, 5, 4, 3, 2, 1 },
        { 0, 1, 2, 3, 4, 5, 6 },
        { 0, 3, 6, 2, 5, 1, 4 },
        { 0, 4, 1, 5, 2, 6, 3 },
    };
    int padNo = 0;
    int i;
    int dir;
    int next;
    if(sys->unk2B[playerNo] == 1) {
        return FALSE;
    }
#ifdef TARGET_PC
    PortTouchChars(padNo, sys->unk27[playerNo], &sys->model->posP[MDMODEL_TOUEI0], 7, 0, 0, sys->camera->camera[MDCAMERA_MAIN].bit);   /* Vita port: tap a character */
#endif
    if((sys->pad->DStkDown[padNo] & PAD_BUTTON_LEFT) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_RIGHT) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_UP) || (sys->pad->DStkDown[padNo] & PAD_BUTTON_DOWN)) {
        if(sys->pad->DStkDown[padNo] & PAD_BUTTON_LEFT) {
            dir = 0;
        } else if(sys->pad->DStkDown[padNo] & PAD_BUTTON_RIGHT) {
            dir = 1;
        } else if(sys->pad->DStkDown[padNo] & PAD_BUTTON_UP) {
            dir = 2;
        } else if(sys->pad->DStkDown[padNo] & PAD_BUTTON_DOWN) {
            dir = 3;
        }
        for(i=0; i<7; i++) {
            if(sys->unk27[playerNo] == dirTbl[dir][i]) {
                next = i;
                next++;
                next = next % 7;
                sys->unk27[playerNo] = dirTbl[dir][next];
                break;
            }
        }
        return TRUE;
    }
    return FALSE;
}

static void fn_1_8B94(int mdlNo, int cameraNo)
{
    MDCAMERA *camera;
    HuVecF *posP;
    MDMODEL_WORK *model;
    HuVecF *rotP;
    MDCAMERA_WORK *cameraWork;

    float rotY;
    HuVecF dir;

    cameraWork = sys->camera;
    camera = &cameraWork->camera[cameraNo];
    model = sys->model;
    posP = model->posP[mdlNo];
    rotP = model->rotP[mdlNo];
    dir.x = camera->pos.x-posP->x;
    dir.y = camera->pos.y-posP->y;
    dir.z = camera->pos.z-posP->z;
    rotY = HuAtan(dir.x, dir.z);
    rotP->y = rotY;
}

static void fn_1_8C84(void)
{
    int i;
    int j;
    int rnd;
    if(sys->unk30 == 0) {
        GwSystem.mgPack = 0;
    } else if(sys->unk30 == 1) {
        GwSystem.mgPack = 1;
    } else if(sys->unk30 == 2) {
        GwSystem.mgPack = 2;
    } else if(sys->unk30 == 3) {
        GwSystem.mgPack = 3;
    } else if(sys->unk30 == 4) {
        GwSystem.mgPack = 4;
    }
    GwCommon.storyMgPack = GwSystem.mgPack;
    GwSystem.boardNo = 0;
    GwSystem.turnNo = 1;
    GwSystem.bonusStarF = TRUE;
    GwSystem.teamF = FALSE;
    if(sys->unk2F == 0) {
        GwPlayer[0].dif = 1;
        for(i=1; i<4; i++) {
            GwPlayer[i].dif = 1;
        }
    } else if(sys->unk2F == 1) {
        GwPlayer[0].dif = 2;
        for(i=1; i<4; i++) {
            GwPlayer[i].dif = 2;
        }
    } else if(sys->unk2F == 2) {
        GwPlayer[0].dif = 3;
        for(i=1; i<4; i++) {
            GwPlayer[i].dif = 3;
        }
    } else if(sys->unk2F == 3) {
        GwPlayer[0].dif = 0;
        for(i=1; i<4; i++) {
            GwPlayer[i].dif = 0;
        }
    }
    GwPlayer[0].charNo = sys->unk27[0];
#ifdef TARGET_PC
    {   /* test hook: MP5_TEST_CHARS=n picks the Story Mode character (0-6), whatever the menu chose */
        const char *e = MP5_TEST_ENV("MP5_TEST_CHARS");
        if(e && *e) {
            GwPlayer[0].charNo = atoi(e);
        }
    }
#endif
    GwPlayer[1].charNo = 10;
    GwPlayer[2].charNo = 11;
    GwPlayer[3].charNo = 12;
    GwPlayer[0].comF = FALSE;
    GwPlayer[1].comF = TRUE;
    GwPlayer[2].comF = TRUE;
    GwPlayer[3].comF = TRUE;
    for(i=0; i<4; i++) {
        GwPlayer[i].padNo = i;
        GwPlayer[i].grp = i;
        GwPlayer[i].handicap = 0;
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
    {
    int used[6] = { 0, 0, 0, 0, 0, 0 };
    for(i=0; i<4; i++) {
        rnd = frandmod(6);
        if(used[rnd] == 0) {
            used[rnd] = 1;
            GwCommon.storyBoardNo[i] = rnd;
        } else if(used[rnd] == 1) {
            for(j=0; j<5; j++) {
                rnd = (rnd+1)%6;
                if(used[rnd] == 0) {
                    used[rnd] = 1;
                    GwCommon.storyBoardNo[i] = rnd;
                    break;
                }
            }
        }
    }
    }
    GwCommon.storyBoardNo[4] = 6;
    GwCommon.storyNo = -2;
}

static void fn_1_9384(int cmd)
{
    int pan;
    int pan2;
    int pan3;

    static int charSe[7] = {
        MSM_SE_VOICE_MARIO+11,
        MSM_SE_VOICE_LUIGI+11,
        MSM_SE_VOICE_PEACH+11,
        MSM_SE_VOICE_YOSHI+11,
        MSM_SE_VOICE_WARIO+11,
        MSM_SE_VOICE_DAISY+11,
        MSM_SE_VOICE_WALUIGI+11
    };
    static int streamNo;
    static int seNo;
    switch(cmd) {
        case 0:
            streamNo = HuAudBGMPlay(MSM_STREAM_MODE);
            break;

        case 1:
            HuAudSStreamFadeOut(streamNo, 1000);
            break;

        case 2:
        case 3:
        case 4:
        case 6:
            if(cmd == 2) {
                HuAudFXPlay(MSM_SE_CMN_01);
            } else if(cmd == 3) {
                HuAudFXPlay(MSM_SE_CMN_03);
            } else if(cmd == 4) {
                HuAudFXPlay(MSM_SE_CMN_04);
            } else if(cmd == 6) {
                HuAudFXPlay(MSM_SE_MENU_27);
            }
            break;

        case 5:
            pan = fn_1_9524(sys->unk27[0]+MDMODEL_CHR0, MDCAMERA_MAIN);
            if(cmd == 5) {
                seNo = HuAudFXPlayPan(MSM_SE_MENU_28, pan);
            }
            break;

        case 8:
        case 9:
            pan2 = fn_1_9524(0, MDCAMERA_FG);
            if(cmd == 8) {
                HuAudFXPlayPan(MSM_SE_GUIDE_52, pan2);
            } else if(cmd == 9) {
                HuAudFXPlayPan(MSM_SE_GUIDE_52, pan2);
            }
            break;

        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            pan3 = fn_1_9524(cmd, MDCAMERA_MAIN);
            HuAudFXPlayPan(charSe[cmd-10], pan3);
            break;

        case 17:
            HuAudAllStop();
            break;
    }
}

static int fn_1_9524(int mdlNo, int cameraNo)
{
    MDCAMERA *camera;
    MDMODEL_WORK *model;

    MDCAMERA_WORK *cameraWork;
    HuVecF *posP;
    int result;

    HuVecF pos2D;

    cameraWork = sys->camera;
    camera = &cameraWork->camera[cameraNo];
    model = sys->model;
    posP = model->posP[mdlNo];
    Hu3D3Dto2D(posP, camera->bit, &pos2D);
    result = MSM_PAN_LEFT+((MSM_PAN_WIDTH/HU_DISP_WIDTH)*pos2D.x);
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
        { "STAGE_CHR", MDCAMERA_BG },
        { "MARIO", MDCAMERA_BG },
        { "LUIGI", MDCAMERA_BG },
        { "PEACH", MDCAMERA_BG },
        { "YOSHI", MDCAMERA_BG },
        { "WARIO", MDCAMERA_BG },
        { "DAISY", MDCAMERA_BG },
        { "WALUIGI", MDCAMERA_BG },
        { "CAP_CHR_00", MDCAMERA_MAIN },
        { "CAP_CHR_01", MDCAMERA_MAIN },
        { "CAP_CHR_02", MDCAMERA_MAIN },
        { "CAP_CHR_03", MDCAMERA_MAIN },
        { "CAP_CHR_04", MDCAMERA_MAIN },
        { "CAP_CHR_05", MDCAMERA_MAIN },
        { "CAP_CHR_06", MDCAMERA_MAIN },
        { "CAP_PACK_00", MDCAMERA_MAIN },
        { "CAP_PACK_01", MDCAMERA_MAIN },
        { "CAP_PACK_02", MDCAMERA_MAIN },
        { "CAP_PACK_03", MDCAMERA_MAIN },
        { "CAP_PACK_04", MDCAMERA_MAIN },
        { "CAP_LV", MDCAMERA_MAIN },
        { "FINGER_1P", MDCAMERA_MAIN },
        { "RING_1P", MDCAMERA_MAIN },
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
                HuSprPosSet(grpId, 0, 32, 0);
                HuSprPosSet(grpId, 1, -32, 0);
                sprRot += 2;
                MdMathAngleClamp(&sprRot);
                HuSprGrpZRotSet(grpId, sprRot);
                Hu3D3Dto2D(pos, camera->camera[mdlInfoP->cameraNo].bit, &pos2D);
                HuSprGrpPosSet(grpId, pos2D.x, pos2D.y);
                if(attr & HU3D_ATTR_DISPOFF) {
                    HuSprAttrSet(grpId, 0, HUSPR_ATTR_ADDCOL);
                    HuSprAttrSet(grpId, 1, HUSPR_ATTR_ADDCOL);
                    HuSprGrpTPLvlSet(grpId, 0.4f);
                } else {
                    HuSprAttrReset(grpId, 0, HUSPR_ATTR_ADDCOL);
                    HuSprAttrReset(grpId, 1, HUSPR_ATTR_ADDCOL);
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



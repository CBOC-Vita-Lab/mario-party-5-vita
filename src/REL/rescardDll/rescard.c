// The original has no prototype for Hu3D2Dto3D/Hu3D3Dto2D, and calls HuAudSStreamPauseFadeOut with an int stream number.
#define HU_ORIG_Hu3D_NOPROTO
#define HU_ORIG_HuAudSStreamPauseFadeOut_intarg
#include "REL/rescardDll.h"
#include "game/gamework.h"
#include "game/gamemes.h"
#include "game/wipe.h"
#include "game/frand.h"
#include "game/hsfex.h"

extern s32 lbl_1_bss_0;
extern s32 lbl_1_bss_10;
extern s16 lbl_1_bss_C;
extern s32 lbl_1_bss_8;
extern s32 lbl_1_bss_4;
typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// ---- unit prototypes ----
extern void ObjectSetup(void);
static void LoadProc(void);
int _prolog(void);
void _epilog(void);
void MdPosAdjustMode(void);
void MdInit(void);
void MdClose(void);
void ResCardFlowInit(void);
void ResCardFlowScore(void);
void ResCardFlowDraw(void);
void ResCardFlowWin(void);
int ResCardProcReset(void);
int ResCardProcDarken(void);
int ResCardProcPlayerFocus(void);
int ResCardProcStageFocus(void);
void ResCardScoreCreate(void);
void ResCardScoreUpdate(void);
void ResCardDrawStarCreate(void);
void ResCardDrawUpdate(void);
int ResCardDrawStkDirGet(void);
void ResCardDrawStarUpdate(void);
int ResCardDrawCursorModeSet(int mode);
void ResCardDrawTimerPosSet(void);
void ResCardDrawCursorReset(int mode);
void ResCardDrawCursorMove(int dir);
void ResCardSpotCreate(void);
void ResCardSpotScaleCalc(void);
void ResCardSpotAngleUpdate(int no, int mode);
void ResCardSpotUpdate(void);
void ResCardStarUpdate(void);
void ResCardPinUpdate(void);
void ResCardPinMotStart(int no);
void ResCardBillboardUpdate(int mdlNo, int cameraNo);
void ResCardAudExec(int seNo);
int ResCardFXPanGet(int mdlNo, int cameraNo);
void ResCardBGMReset(void);
void ResCardWinVoicePlay(void);

static s32 *ParticleDotCreate(ANIMDATA *anim, s16 layer, s16 cameraBit)
{
    static HU3DPARMANPARAM param1 = {
        30, 0, 50.0f, 10.0f, 180.0f, { 0.0f, -0.05f, 0.0f }, 20.0f, 0.8f, 10.0f, 1.0f, 2,
        { { 255, 255, 255, 255 }, { 255, 255, 64, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
        { { 255, 128, 128, 0 }, { 255, 64, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    };
    static HU3DPARMANPARAM param2 = {
        40, 0, 50.0f, 0.0f, 90.0f, { 0.0f, -0.05f, 0.0f }, 35.0f, 0.88f, 25.0f, 0.99f, 1,
        { { 255, 255, 255, 255 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
        { { 255, 128, 128, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    };
    static HU3DPARMANPARAM param3 = {
        30, 0, 30.0f, 60.0f, 180.0f, { 0.0f, 0.0f, 0.0f }, 0.2f, 1.0f, 100.0f, 1.0f, 2,
        { { 255, 255, 255, 32 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
        { { 64, 32, 32, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    };
    s32 *dot;
    HU3DPARMANID id;
    float rotZ;
    dot = HuMemDirectMallocNum(HEAP_HEAP, 12, HU_MEMNUM_OVL);
    id = Hu3DParManCreate(anim, 100, &param1);
    dot[0] = id;
    Hu3DParManAttrSet(id, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(id), 1);
    Hu3DParManRotSet(id, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(id), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(id), cameraBit);
    id = Hu3DParManCreate(anim, 100, &param2);
    dot[1] = id;
    Hu3DParManAttrSet(id, 0x163);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(id), 1);
    rotZ = (s32)frandmod(80)-40;
    Hu3DParManRotSet(id, (s32)frandmod(40)+70, 0, rotZ);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(id), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(id), cameraBit);
    id = Hu3DParManCreate(anim, 100, &param3);
    dot[2] = id;
    Hu3DParManAttrSet(id, 0x21);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(id), 1);
    Hu3DParManRotSet(id, 0, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(id), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(id), cameraBit);
    return dot;
}

static void ParticleDotPosSet(s32 *dot, HuVecF *pos)
{
    Hu3DParManPosSet(dot[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(dot[0], 2);
    Hu3DParManAttrReset(dot[0], 1);
    Hu3DParManPosSet(dot[1], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(dot[1], 2);
    Hu3DParManAttrReset(dot[1], 1);
    Hu3DParManPosSet(dot[2], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(dot[2], 5);
    Hu3DParManAttrReset(dot[2], 1);
}

static void ParticleDotKill(s32 *dot)
{
    Hu3DParManKill(dot[0]);
    Hu3DParManKill(dot[1]);
    Hu3DParManKill(dot[2]);
}

static s32 *ParticleGlowCreate(ANIMDATA *anim, s16 layer, s16 cameraBit)
{
    static HU3DPARMANPARAM param = {
        50, 0, 2.0f, 30.0f, 180.0f, { 0.0f, -0.2f, 0.0f }, 1.0f, 0.8f, 30.0f, 0.95f, 3,
        { { 128, 192, 255, 255 }, { 255, 255, 64, 255 }, { 255, 96, 128, 255 }, { 0, 0, 0, 0 } },
        { { 128, 192, 255, 0 }, { 255, 64, 32, 0 }, { 128, 16, 16, 0 }, { 0, 0, 0, 0 } },
    };
    s32 *glow;
    HU3DPARMANID id;
    glow = HuMemDirectMallocNum(HEAP_HEAP, 12, HU_MEMNUM_OVL);
    id = Hu3DParManCreate(anim, 100, &param);
    glow[0] = id;
    Hu3DParManAttrSet(id, 0x65);
    Hu3DParticleBlendModeSet(Hu3DParManModelIDGet(id), 1);
    Hu3DParManRotSet(id, 90, 0, 0);
    Hu3DModelLayerSet(Hu3DParManModelIDGet(id), layer);
    Hu3DModelCameraSet(Hu3DParManModelIDGet(id), cameraBit);
    return glow;
}

static void ParticleGlowPosSet(s32 *glow, HuVecF *pos)
{
    Hu3DParManPosSet(glow[0], pos->x, pos->y, pos->z);
    Hu3DParManTimeLimitSet(glow[0], 2);
    Hu3DParManAttrReset(glow[0], 1);
}

static void ParticleGlowKill(s32 *glow)
{
    Hu3DParManKill(glow[0]);
}

MD_FUNC MdFlowTbl[RESCARD_FLOW_MAX] = {
    ResCardFlowInit,
    ResCardFlowScore,
    ResCardFlowDraw,
    ResCardFlowWin
};

MD_PROC MdProcTbl[RESCARD_PROC_MAX] = {
    ResCardProcReset,
    ResCardProcDarken,
    ResCardProcPlayerFocus,
    ResCardProcStageFocus
};

SYS sysWork;
SYS *sys;
SYS *sysP;

// .bss, in reverse address order (MWCC lays out .bss in reverse order of definition)
static s8 winVoiceFlag[4];
static int lbl_1_bss_3F8; // FlowScore: first-ranked player
static RESCARD_FOCUS lbl_1_bss_3C8;
static float lbl_1_bss_3C4;
static float lbl_1_bss_3C0;
static float lbl_1_bss_3BC;
static Vec lbl_1_bss_38C[4];
static Vec lbl_1_bss_35C[4];
static HuVecF lbl_1_bss_29C[8][2];
static HuVecF lbl_1_bss_290;
static s32 *lbl_1_bss_274[7];
static float lbl_1_bss_26C[2];
static float lbl_1_bss_264[2];
static HuVecF lbl_1_bss_258;
static RESCARD_PINSTAR lbl_1_bss_CC[0x21];
static s8 lbl_1_bss_C8;
static s32 *lbl_1_bss_44[0x21];
static s32 lbl_1_bss_40;
static s16 lbl_1_bss_34[6];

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
    int i;
    sys = &sysWork;
    sysP = sys;
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->unk8 = 0;
    sys->flowTime = 0;
    sys->flowMode = RESCARD_FLOW_INIT;
    sys->ovlCallMode = MD_OVLCALL_GOTO;
    sys->nextDll = DLL_selmenuDLL;
    sys->exitF = FALSE;
    sys->skipWipeF = FALSE;
    sys->score = HuMemDirectMallocNum(HEAP_HEAP, sizeof(RESCARD_SCORE), HU_MEMNUM_OVL);
    if(!sys->score) {
        OSReport("sys->score = NULL...\n");
    }
    ResCardScoreCreate();
    sys->objman = omInitObjMan(512, 8192);
    omGameSysInit(sys->objman);
    sys->obj[RESCARD_OBJ_DEBUGFONT] = omAddObjEx(sys->objman, 100, 0, 0, -1, MdObjDebugFontCreate);
    sys->obj[RESCARD_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[RESCARD_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[RESCARD_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[RESCARD_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[RESCARD_OBJ_PAD] = omAddObjEx(sys->objman, 101, 0, 0, -1, MdObjPadMain);
    sys->obj[RESCARD_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[RESCARD_OBJ_PAD]->data) {
        OSReport("sys->obj[RESCARD_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[RESCARD_OBJ_PAD]->data;
    sys->obj[RESCARD_OBJ_CAMERA] = omAddObjEx(sys->objman, 102, 0, 0, -1, MdObjCameraCreate);
    sys->obj[RESCARD_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[RESCARD_OBJ_CAMERA]->data) {
        OSReport("sys->obj[RESCARD_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[RESCARD_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[RESCARD_OBJ_LIGHT] = omAddObjEx(sys->objman, 103, 0, 0, -1, MdObjLightCreate);
    sys->obj[RESCARD_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[RESCARD_OBJ_LIGHT]->data) {
        OSReport("sys->obj[RESCARD_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[RESCARD_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->obj[RESCARD_OBJ_MESS] = omAddObjEx(sys->objman, 104, 0, 0, -1, MdObjMessCreate);
    sys->obj[RESCARD_OBJ_MESS]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[RESCARD_OBJ_MESS]->data) {
        OSReport("sys->obj[RESCARD_OBJ_MESS]->data = NULL...\n");
    }
    sys->mess = sys->obj[RESCARD_OBJ_MESS]->data;
    sys->mess->createF = FALSE;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if(!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if(!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    for(i=0; i<MDMODEL_AMB_MAX; i++) {
        sys->model->ambMdl[i] = -1;
    }
    MdMathStdCurveInit();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(0);
    while(1) {
        if(sys->debugFont->createF == TRUE && sys->camera->createF == TRUE && sys->mess->createF == TRUE) {
            break;
        }
        HuPrcVSleep();
    }
    sys->mainProc = HuPrcChildCreate(MdMain, 105, 12288, 0, sys->objman);
    sys->loadState = MD_LOAD_STATE_NONE;
    sys->loadAsyncStat = 0;
    sys->loadDir = DATA_mdsel;
    sys->loadProc = HuPrcChildCreate(LoadProc, 110, 12288, 0, sys->objman);
}

void MdMain(void)
{
    MdInit();
    while(!omSysExitReq && !sys->exitF) {
        MdFlowTbl[sys->flowMode]();
        ResCardScoreUpdate();
        ResCardDrawUpdate();
        MdModelUpdateAmb(sys->model);
        ResCardSpotUpdate();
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
            case MD_LOAD_STATE_NONE:
                break;

            case MD_LOAD_STATE_BOARD_LOAD:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
                OSReport("Finished!\n");
                sys->loadState = MD_LOAD_STATE_WAIT;
                break;

            case MD_LOAD_STATE_WAIT:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

void MdInit(void)
{
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdModelCreate(sys->model, sys->camera);
    HuPrcVSleep();
    MdLightSetupModel(sys->light);
    HuPrcVSleep();
    sys->timer = MgTimerCreate(0);
    MgTimerDispOff(sys->timer);
    ResCardSpotCreate();
    HuPrcVSleep();
    HuDataDirClose(DATA_rescard);
    HuPrcVSleep();
    sys->score->unkE0 = 0;
    sys->score->unkE4 = 1;
    sys->starProc = HuPrcChildCreate(ResCardStarUpdate, 106, 12288, 0, sys->objman);
    sys->pinProc = HuPrcChildCreate(ResCardPinUpdate, 107, 12288, 0, sys->objman);
    sys->bgmProc = HuPrcChildCreate(ResCardBGMReset, 108, 4096, 0, sys->objman);
    sys->voiceProc = HuPrcChildCreate(ResCardWinVoicePlay, 109, 4096, 0, sys->objman);
    HuPrcVSleep();
}

void MdClose(void)
{
    if(!sys->skipWipeF) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        while(WipeCheckEnd()) {
            HuPrcVSleep();
        }
    }
    ResCardAudExec(28);
    MdMessKill(sys->mess);
    if(sys->score->gameMesId >= 0) {
        GameMesKill(sys->score->gameMesId);
    }
    MgTimerKill(sys->timer);
    if(sys->ovlCallMode == MD_OVLCALL_GOTO) {
        omOvlGotoEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_CALL) {
        omOvlCallEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_RETURN) {
        omOvlReturnEx(1, TRUE);
    }
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

void ResCardFlowInit(void)
{
    int i;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MdSpriteDispSet(sprite, 0, 0);
    MdSpriteDispSet(sprite, 1, 0);
    MdSpriteDispSet(sprite, 2, 0);
    MdSpriteDispSet(sprite, 3, 0);
    MdSpriteDispSet(sprite, 4, 0);
    MdSpriteDispSet(sprite, 5, 0);
    MdSpriteDispSet(sprite, 6, 0);
    Hu3DModelDispOn(model->mdlId[MDMODEL_STAR]);
    for(i=0; i<MDMODEL_STAGE_NUM; i++) {
        Hu3DModelDispOn(model->mdlId[MDMODEL_STAGE+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOn(model->mdlId[MDMODEL_PIN+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_CUR+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOn(model->mdlId[MDMODEL_PEDESTAL+i]);
    }
    for(i=0; i<2; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_POP_STAR+i]);
    }
    for(i=0; i<MDMODEL_WIN_STAR_NUM; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_WIN_STAR+i]);
    }
    for(i=0; i<MDMODEL_WIN_ZTAR_NUM; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_WIN_ZTAR+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_CARD_STAR+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_CARD_ZTAR+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_CARD_SZTAR+i]);
    }
    for(i=0; i<MDMODEL_DRAW_NUM; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_DRAW+i]);
    }
    Hu3DModelDispOff(model->mdlId[MDMODEL_EFF_STARFLASH]);
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_EFF_DICEFLASH+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_EFF_CARDFLASH+i]);
    }
    Hu3DModelDispOff(model->mdlId[MDMODEL_RING]);
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMODEL_SPOT+i]);
    }
    for(i=0; i<4; i++) {
        model->posP[MDMODEL_PIN+i]->x = -450.0f+(300.0f*i);
        model->posP[MDMODEL_PIN+i]->y = 100;
        model->posP[MDMODEL_PIN+i]->z = 0;
    }
    for(i=0; i<4; i++) {
        model->posP[MDMODEL_PEDESTAL+i]->x = -450.0f+(300.0f*i);
        model->posP[MDMODEL_PEDESTAL+i]->y = 0;
        model->posP[MDMODEL_PEDESTAL+i]->z = 0;
    }
    MdProcTbl[RESCARD_PROC_RESET]();
    WipeColorSet(255, 255, 255);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
    ResCardAudExec(0);
    while(WipeCheckEnd()) {
        HuPrcVSleep();
    }
    sys->subMode = 0;
    sys->unk4 = 0;
    sys->flowMode = RESCARD_FLOW_SCORE;
}


void ResCardFlowScore(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    int i;
    int num;
    switch(sys->subMode) {
        case 0:
            MdMessWinOpen(mess, 1, 48, 376, 480, 64, 1, 0);
            MdMessWinMesSet(mess, 1, RESCARD_MES(0x11));
            ResCardAudExec(25);
            sys->score->unkE4 = 2;
            lbl_1_bss_4 = 0;
            sys->subMode = 1;
            break;

        case 1:
            num = MdMessWinCheck(mess, 1);
            if(num) {
                MdProcTbl[RESCARD_PROC_RESET]();
                ResCardAudExec(1);
                MdMessWinKill(mess, 1);
                sys->score->unkE4 = 3;
                sys->subMode = 8;
            }
            break;

        case 8:
            num = MdProcTbl[RESCARD_PROC_DARKEN]();
            if(num == 1) {
                MdProcTbl[RESCARD_PROC_RESET]();
                for(i=0; i<4; i++) {
                    sys->player[i].mode = 1;
                }
                ResCardAudExec(5);
                sys->subMode = 2;
            }
            break;

        case 2:
            for(i=0; i<4; i++) {
                score->player[i].mode = 1;
            }
            sys->subMode = 3;
            break;

        case 3:
            if(score->player[0].mode == 3) {
                sys->subMode = 11;
            }
            break;

        case 11:
            if(++lbl_1_bss_4 >= 120) {
                lbl_1_bss_4 = 0;
                sys->subMode = 4;
            }
            break;

        case 12:
            if(++lbl_1_bss_4 >= 30) {
                lbl_1_bss_4 = 0;
                sys->subMode = 4;
            }
            break;

        case 4:
            num = 0;
            lbl_1_bss_3F8 = -1;
            for(i=0; i<4; i++) {
                if(score->rank[i] == score->rankMax) {
                    if(score->rank[i] != 1) {
                        ResCardPinMotStart(i);
                        sys->player[i].mode = 7;
                    } else {
                        sys->player[i].mode = 4;
                    }
                    score->player[i].mode = 4;
                    if(lbl_1_bss_3F8 == -1) {
                        lbl_1_bss_3F8 = i;
                    }
                    num++;
                }
            }
            if(score->rankMax > 1 && score->firstNum > 1) {
                score->rankMax--;
            } else if(score->rankMax > 1 && score->firstNum == 1 && num == 0) {
                score->rankMax--;
            }
            if(num != 0) {
                sys->subMode = 5;
            }
            break;

        case 5:
            if(score->player[lbl_1_bss_3F8].mode == 7) {
                if(score->rankMax == 1) {
                    sys->subMode = 6;
                } else {
                    sys->subMode = 11;
                }
                if(score->rankMax > 1 && score->firstNum == 1) {
                    score->rankMax--;
                }
                if(score->rankMax == 1 && score->firstNum == 1 && sys->subMode == 11) {
                    sys->subMode = 12;
                }
            }
            break;

        case 6:
            if(score->firstNum > 1) {
                sys->subMode = 0;
                sys->flowMode = RESCARD_FLOW_DRAW;
                break;
            }
            for(i=0; i<4; i++) {
                if(score->rank[i] == 1) {
                    draw->playerNo = i;
                    break;
                }
            }
            MdMessWinOpen(mess, 1, 48, 376, 480, 64, 1, 0);
            MdMessWinInsertMesSet(mess, 1, RESCARD_MES(0x18), score->player[draw->playerNo].charNo);
            ResCardAudExec(27);
            sys->score->unkE4 = 2;
            sys->subMode = 7;
            break;

        case 7:
            num = MdMessWinCheck(mess, 1);
            if(num) {
                for(i=0; i<4; i++) {
                    score->player[i].mode = 8;
                }
                sys->subMode = 0;
                sys->flowMode = RESCARD_FLOW_WIN;
            }
            break;
    }
}

void ResCardFlowDraw(void)
{
    MDMESS_WORK *mess = sys->mess;
    RESCARD_SCORE *score = sys->score;
    int i;
    RESCARD_DRAW *draw = &score->draw;
    int chk;
    switch(sys->subMode) {
        case 0:
            sys->subMode = 1;
            break;

        case 1:
            MdMessWinOpen(mess, 1, 48, 376, 480, 64, 1, 0);
            MdMessWinInsertMesSet(mess, 1, RESCARD_MES(0x14), score->firstNum+RESCARD_MES(0x17));
            ResCardAudExec(26);
            sys->score->unkE4 = 2;
            ResCardAudExec(2);
            sys->subMode = 2;
            break;

        case 2:
            chk = MdMessWinCheck(mess, 1);
            if(chk) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, RESCARD_MES(0x15));
                sys->subMode = 3;
            }
            break;

        case 3:
            chk = MdMessWinCheck(mess, 1);
            if(chk) {
                for(i=0; i<4; i++) {
                    score->player[i].mode = 8;
                }
                draw->mode = 1;
                sys->subMode = 4;
            }
            break;

        case 4:
            if(draw->mode == 12) {
                sys->subMode = 0;
                sys->flowMode = RESCARD_FLOW_WIN;
            }
            break;
    }
}

// NONMATCHING: logic matches; local register order differs (original: chk=r28 below score/model/draw, ours chk=r31)
void ResCardFlowWin(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    int i;
    int chk;

    switch(sys->subMode) {
        case 0:
            MdProcTbl[RESCARD_PROC_RESET]();
            Hu3DMotionSet(model->mdlId[MDMODEL_PIN+draw->playerNo], model->motId[MDMODEL_MOT_PIN_A+draw->playerNo]);
            Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN+draw->playerNo], HU3D_MOTATTR_LOOP);
            Hu3DModelAttrReset(model->mdlId[MDMODEL_PIN+draw->playerNo], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(model->mdlId[MDMODEL_PIN+draw->playerNo], 2);
            sys->subMode = 1;
            break;

        case 1:
            chk = MdProcTbl[RESCARD_PROC_PLAYER_FOCUS]();
            if(chk == 1) {
                MdProcTbl[RESCARD_PROC_RESET]();
                score->gameMesId = GameMesCreate(GAMEMES_MES_MG_WINNER, 3, score->player[draw->playerNo].charNo, -1, -1, -1);
                ResCardAudExec(4);
                score->unkEA = 1;
                sys->subMode = 2;
            }
            break;

        case 2:
            if(GameMesStatGet(score->gameMesId) == 0) {
                sys->subMode = 3;
            }
            break;

        case 3:
            chk = MdProcTbl[RESCARD_PROC_STAGE_FOCUS]();
            if(chk == 1) {
                MdProcTbl[RESCARD_PROC_RESET]();
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, RESCARD_MES(0x12));
                sys->subMode = 4;
            }
            break;

        case 4:
            chk = MdMessWinChoiceGet(mess, 1);
            if(chk == -1 || chk == 1) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, RESCARD_MES(0x13));
                sys->loadState = MD_LOAD_STATE_BOARD_LOAD;
                sys->loadDir = DATA_mdomake;
                sys->subMode = 5;
            } else if(chk == 0) {
                sys->loadState = MD_LOAD_STATE_BOARD_LOAD;
                sys->loadDir = DATA_card;
                for(i=0; i<4; i++) {
                    GwCardCommon.starNum[i] = 0;
                    GwCardCommon.ztarNum[i] = 0;
                }
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                ResCardAudExec(3);
                sys->subMode = 8;
            }
            break;

        case 5:
            chk = MdMessWinCheck(mess, 1);
            if(chk) {
                WipeColorSet(0, 0, 0);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                ResCardAudExec(3);
                sys->subMode = 6;
            }
            break;

        case 6:
            chk = WipeCheckEnd();
            if(chk == 0) {
                sys->subMode = 7;
            }
            break;

        case 7:
            if(sys->loadState == MD_LOAD_STATE_WAIT) {
                sys->ovlCallMode = MD_OVLCALL_RETURN;
                sys->nextDll = DLL_mdomakedll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;

        case 8:
            chk = WipeCheckEnd();
            if(chk == 0) {
                sys->subMode = 9;
            }
            break;

        case 9:
            if(sys->loadState == MD_LOAD_STATE_WAIT) {
                sys->ovlCallMode = MD_OVLCALL_GOTO;
                sys->nextDll = DLL_carddll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;
    }
}


int ResCardProcReset(void)
{
    sys->procState = 0;
    sys->procState2 = 0;
    sys->procTime = 0;
    sys->procTime2 = 0;
    sys->procT = 0;
    sys->procT2 = 0;
    return 0;
}

int ResCardProcDarken(void)
{
    MDMODEL_WORK *model = sys->model;
    MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 60);
    MdMathLerp(&model->ambLevel, 1, 0.45f, sys->procT);
    if(sys->procTime >= 1) {
        return 1;
    }
    return 0;
}

int ResCardProcPlayerFocus(void)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[0];
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    if(sys->procState == 0) {
        lbl_1_bss_3C8.center = camera->center;
        lbl_1_bss_3C8.hvr.x = camera->hvr.x;
        lbl_1_bss_3C8.hvr.y = camera->hvr.y;
        lbl_1_bss_3C8.hvr.z = camera->hvr.z;
        lbl_1_bss_3C8.centerEnd = *model->posP[MDMODEL_PIN+draw->playerNo];
        lbl_1_bss_3C8.centerEnd.y += 70;
        lbl_1_bss_3C8.hvrEnd.x = camera->hvr.x;
        lbl_1_bss_3C8.hvrEnd.y = camera->hvr.y;
        lbl_1_bss_3C8.hvrEnd.z = 1800;
        lbl_1_bss_3C4 = lbl_1_bss_3C0 = model->ambLevel;
        lbl_1_bss_3BC = 1;
        MdModelRemoveAmb(model, model->mdlId[MDMODEL_PIN+draw->playerNo]);
        sys->procState = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 60);
    MdMathLerp(&camera->center.x, lbl_1_bss_3C8.center.x, lbl_1_bss_3C8.centerEnd.x, sys->procT);
    MdMathLerp(&camera->center.y, lbl_1_bss_3C8.center.y, lbl_1_bss_3C8.centerEnd.y, sys->procT);
    MdMathLerp(&camera->center.z, lbl_1_bss_3C8.center.z, lbl_1_bss_3C8.centerEnd.z, sys->procT);
    MdMathLerp(&camera->hvr.x, lbl_1_bss_3C8.hvr.x, lbl_1_bss_3C8.hvrEnd.x, sys->procT);
    MdMathLerp(&camera->hvr.y, lbl_1_bss_3C8.hvr.y, lbl_1_bss_3C8.hvrEnd.y, sys->procT);
    MdMathLerp(&camera->hvr.z, lbl_1_bss_3C8.hvr.z, lbl_1_bss_3C8.hvrEnd.z, sys->procT);
    MdMathOscillate(MDMATH_OSC_90, &sys->procTime2, &sys->procT2, 30);
    MdMathLerp(&lbl_1_bss_3C0, lbl_1_bss_3C4, 0.75f, sys->procT2);
    MdMathLerp(&lbl_1_bss_3BC, 1, 0.3f, sys->procT2);
    Hu3DModelAmbSet(model->mdlId[MDMODEL_PIN+draw->playerNo], lbl_1_bss_3C0, lbl_1_bss_3C0, lbl_1_bss_3C0);
    Hu3DModelTPLvlSet(model->mdlId[MDMODEL_SPOT+draw->playerNo], lbl_1_bss_3BC);
    if(sys->procTime >= 1) {
        return 1;
    }
    return 0;
}

int ResCardProcStageFocus(void)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[0];
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    MdMathOscillate(MDMATH_OSC_90, &sys->procTime, &sys->procT, 60);
    MdMathLerp(&camera->center.x, lbl_1_bss_3C8.centerEnd.x, lbl_1_bss_3C8.center.x, sys->procT);
    MdMathLerp(&camera->center.y, lbl_1_bss_3C8.centerEnd.y, lbl_1_bss_3C8.center.y, sys->procT);
    MdMathLerp(&camera->center.z, lbl_1_bss_3C8.centerEnd.z, lbl_1_bss_3C8.center.z, sys->procT);
    MdMathLerp(&camera->hvr.x, lbl_1_bss_3C8.hvrEnd.x, lbl_1_bss_3C8.hvr.x, sys->procT);
    MdMathLerp(&camera->hvr.y, lbl_1_bss_3C8.hvrEnd.y, lbl_1_bss_3C8.hvr.y, sys->procT);
    MdMathLerp(&camera->hvr.z, lbl_1_bss_3C8.hvrEnd.z, lbl_1_bss_3C8.hvr.z, sys->procT);
    if(sys->procTime >= 1) {
        return 1;
    }
    return 0;
}

void ResCardScoreCreate(void)
{
    RESCARD_SCORE *score = sys->score;
    int *flag = &score->unkE0;
    RESCARD_SCORE_PLAYER *player;
    int i;
    int j;
    for(player=&score->player[0], i=0; i<4; i++, player++) {
        player->charNo = GwPlayerConf[i].charNo;
        player->starNum = (int)GwCardCommon.starNum[i];
        player->ztarNum = (int)GwCardCommon.ztarNum[i];
        player->type = GwPlayerConf[i].type;
        if(player->type == 1) {
            player->padNo = -1;
        } else {
            player->padNo = GwPlayerConf[i].padNo;
        }
        player->pedestalF = (int)GwCardCommon.pedestalF[i];
        score->player[i].mode = 0;
        player->unk14 = 0;
    }
    for(player=&score->player[0], i=0; i<4; i++, player++) {
        score->rank[i] = 1;
        for(j=0; j<4; j++) {
            if(score->player[j].starNum-score->player[j].ztarNum > player->starNum-player->ztarNum) {
                score->rank[i]++;
            }
        }
    }
    score->gameMesId = -1;
    score->firstNum = 0;
    score->rankMax = 1;
    for(i=0; i<4; i++) {
        if(score->rank[i] == 1) {
            score->firstNum++;
        }
        if(score->rankMax < score->rank[i]) {
            score->rankMax = score->rank[i];
        }
    }
    ResCardDrawStarCreate();
    flag[0] = 0;
    score->unkEA = 0;
}


static s8 lbl_1_data_2FC[0x18] = {
    1, 0, 2, 0, 0, 0, 3, -1,
    2, 0, 1, 1, 0, -1, 2, 0,
    1, 2, 4, -1, 2, 0, 1, 0
};

// NONMATCHING: original keeps model in r30/player in r29 and uses odd temp regs in the prologue; local declaration order not found
void ResCardScoreUpdate(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_SCORE_PLAYER *player;
    HUSPRGRPID grp[4];
    HuVecF *pinPos;
    HuVecF *szPos;
    HuVecF *szRot;
    HuVecF *szScale;
    HuVecF *dicePos;
    HuVecF *diceRot;
    HuVecF *diceScale;
    int diff;
    int i;
    float time;

    for(i=0; i<4; i++) {
        grp[i] = sprite->grpId[i+2];
    }
    for(player=&score->player[0], i=0; i<4; i++, player++) {
        pinPos = model->posP[MDMODEL_PIN+i];
        szPos = model->posP[MDMODEL_CARD_SZTAR+i];
        szRot = model->rotP[MDMODEL_CARD_SZTAR+i];
        szScale = model->scaleP[MDMODEL_CARD_SZTAR+i];
        dicePos = model->posP[MDMODEL_EFF_DICEFLASH+i];
        diceRot = model->rotP[MDMODEL_EFF_DICEFLASH+i];
        diceScale = model->scaleP[MDMODEL_EFF_DICEFLASH+i];
        switch(player->mode) {
            case 1:
                lbl_1_bss_35C[i] = *pinPos;
                lbl_1_bss_35C[i].y += 300;
                Hu3D3Dto2D(&lbl_1_bss_35C[i], camera->camera[0].bit, &lbl_1_bss_38C[i]);
                lbl_1_bss_38C[i].z = 2500;
                Hu3D2Dto3D(&lbl_1_bss_38C[i], camera->camera[1].bit, &lbl_1_bss_35C[i]);
                Hu3DModelDispOn(model->mdlId[MDMODEL_CARD_SZTAR+i]);
                Hu3DModelDispOff(model->mdlId[MDMODEL_EFF_DICEFLASH+i]);
                szPos->x = lbl_1_bss_35C[i].x;
                szPos->y = lbl_1_bss_35C[i].y;
                szPos->z = lbl_1_bss_35C[i].z;
                dicePos->x = lbl_1_bss_35C[i].x;
                dicePos->y = lbl_1_bss_35C[i].y;
                dicePos->z = lbl_1_bss_35C[i].z;
                szRot->x = 90;
                szRot->y = (s32)frandmod(360)-180;
                szRot->z = 0;
                diceRot->x = 0;
                diceRot->y = 0;
                diceRot->z = 0;
                szScale->x = 0;
                szScale->y = 0;
                szScale->z = 0;
                diceScale->x = 1;
                diceScale->y = 1;
                diceScale->z = 1;
                Hu3DMotionTimeSet(model->mdlId[MDMODEL_EFF_DICEFLASH+i], 0);
                Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_DICEFLASH+i], HU3D_MOTATTR_PAUSE);
                MdSpriteDispSet(sprite, 2, 0);
                MdSpriteDispSet(sprite, 3, 0);
                MdSpriteDispSet(sprite, 4, 0);
                MdSpriteDispSet(sprite, 5, 0);
                player->time = 0;
                player->t = 0;
                player->mode = 2;
                break;

            case 2:
                szRot->y += 16;
                MdMathAngleClamp(&szRot->y);
                MdMathOscillate(MDMATH_OSC_90, &player->time, &player->t, 60);
                MdMathLerpScale(szScale, 0, 0.5f, player->t);
                if(player->time >= 1) {
                    player->mode = 3;
                }
                break;

            case 3:
                szRot->y += 16;
                MdMathAngleClamp(&szRot->y);
                break;

            case 4:
                szRot->y += 16;
                MdMathAngleClamp(&szRot->y);
                Hu3DModelDispOn(model->mdlId[MDMODEL_EFF_DICEFLASH+i]);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_DICEFLASH+i], HU3D_MOTATTR_PAUSE);
                player->mode = 5;
                break;

            case 5:
                szRot->y += 16;
                MdMathAngleClamp(&szRot->y);
                time = Hu3DMotionTimeGet(model->mdlId[MDMODEL_EFF_DICEFLASH+i]);
                if(time >= 20) {
                    Hu3DModelDispOff(model->mdlId[MDMODEL_CARD_SZTAR+i]);
                    player->mode = 6;
                }
                break;

            case 6:
                time = Hu3DMotionTimeGet(model->mdlId[MDMODEL_EFF_DICEFLASH+i]);
                if(time >= 25) {
                    diff = player->starNum-player->ztarNum;
                    if(diff < 0) {
                        HuSprBankSet(grp[i], 0, 10);
                    }
                    if(diff >= 10) {
                        HuSprBankSet(grp[i], 1, diff/10);
                    } else if(diff <= -10) {
                        HuSprBankSet(grp[i], 1, (diff*-1)/10);
                    }
                    if(diff == 0) {
                        HuSprBankSet(grp[i], 2, 0);
                    } else if(diff > 0) {
                        HuSprBankSet(grp[i], 2, diff%10);
                    } else if(diff < 0) {
                        HuSprBankSet(grp[i], 2, (diff*-1)%10);
                    }
                    if(diff < 0) {
                        HuSprAttrReset(grp[i], 0, HUSPR_ATTR_DISPOFF);
                    }
                    if(diff >= 10 || diff <= -10) {
                        HuSprAttrReset(grp[i], 1, HUSPR_ATTR_DISPOFF);
                    }
                    HuSprAttrReset(grp[i], 2, HUSPR_ATTR_DISPOFF);
                    HuSprGrpPosSet(grp[i], lbl_1_bss_38C[i].x, lbl_1_bss_38C[i].y);
                    if(diff <= -10) {
                        HuSprPosSet(grp[i], 0, -20, 0);
                        HuSprPosSet(grp[i], 1, 0, 0);
                        HuSprPosSet(grp[i], 2, 20, 0);
                    } else if(diff <= -1) {
                        HuSprPosSet(grp[i], 0, -10, 0);
                        HuSprPosSet(grp[i], 2, 10, 0);
                    } else if(diff >= 10) {
                        HuSprPosSet(grp[i], 1, -10, 0);
                        HuSprPosSet(grp[i], 2, 10, 0);
                    } else {
                        HuSprPosSet(grp[i], 2, 0, 0);
                    }
                    if(score->rank[i] == 1) {
                        ResCardAudExec(7);
                    } else {
                        ResCardAudExec(6);
                    }
                    player->mode = 7;
                }
                break;

            case 8:
                player->mode = 9;
                break;

            case 9:
                MdSpriteDispSet(sprite, i+2, 0);
                player->mode = 10;
                break;

            case 10:
                break;
        }
    }
}

void ResCardDrawStarCreate(void)
{
    int num = 0;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    RESCARD_DRAWSTAR *star;
    int i;
    draw->mode = 0;
    draw->maxTime = 300;
    ResCardDrawCursorReset(0);
    draw->cursor = 0;
    draw->revealNo = 0;
    draw->revealWait = 0;
    for(star=&draw->star[0], i=0; i<8; i++, star++) {
        star->unk0 = 1;
        star->unk1 = 0;
    }
    num = frandmod(8);
    draw->star[num].unk0 = 0;
    num = 0;
    for(star=&draw->star[0], i=0; i<8; i++, star++) {
        if(star->unk0 == 0) {
            star->unk2 = 66;
        } else if(star->unk0 == 1) {
            star->unk2 = num+67;
            num++;
        }
    }
}

void ResCardDrawUpdate(void)
{
    MDMESS_WORK *mess = sys->mess;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    int timerDone;
    int i;
    int result;
    switch(draw->mode) {
        case 1:
            for(i=0; i<8; i++) {
                draw->star[i].unk1 = 1;
            }
            draw->starLeft = 8;
            draw->revealNo = 0;
            draw->revealWait = 0;
            draw->mode = 2;
            break;

        case 2:
            if(draw->revealNo < 8) {
                draw->revealWait--;
                if(draw->revealWait < 0) {
                    draw->star[draw->revealNo].unk1 = 3;
                    draw->revealWait = 8;
                    draw->revealNo++;
                    ResCardAudExec(11);
                }
            } else if(draw->star[7].unk1 == 4) {
                draw->mode = 3;
            }
            break;

        case 3:
            MdMessWinHomeClear(mess, 1);
            MdMessWinMesSet(mess, 1, RESCARD_MES(0x16));
            draw->mode = 4;
            break;

        case 4:
            result = MdMessWinCheck(mess, 1);
            if(result) {
                MdMessHelpWinCreate(mess, 0, 0x20012, 144, 340, 0, 32, 0, 0);
                draw->mode = 5;
            }
            break;

        case 5:
            ResCardDrawCursorModeSet(0);
            ResCardDrawTimerPosSet();
            MgTimerParamSet(sys->timer, 300, 0, 0);
            MgTimerDispOn(sys->timer);
            MdMessWinHomeClear(mess, 1);
            MdMessWinInsertMesSet(mess, 1, RESCARD_MES(0x17), score->player[score->draw.playerNo].charNo);
            draw->mode = 6;
            break;

        case 6:
            result = ResCardDrawCursorModeSet(1);
            if(result == 1) {
                MgTimerModeOnSet(sys->timer, 1);
                draw->timer = 0;
                draw->mode = 7;
            }
            break;

        case 7:
            timerDone = MgTimerDoneCheck(sys->timer);
            result = ResCardDrawStkDirGet();
            if(result >= 0 && result <= 3) {
                ResCardDrawCursorMove(result);
                ResCardAudExec(8);
                ResCardDrawCursorModeSet(3);
            } else if(timerDone == 1) {
                ResCardAudExec(10);
                ResCardDrawCursorModeSet(4);
                draw->timer = 0;
                draw->mode = 8;
            } else if(result == 4) {
                draw->starLeft--;
                ResCardDrawCursorModeSet(4);
                MgTimerModeOffSet(sys->timer);
                if(draw->star[draw->cursor].unk0 == 1) {
                    draw->star[draw->cursor].unk1 = 5;
                    ResCardAudExec(9);
                    draw->mode = 9;
                } else if(draw->star[draw->cursor].unk0 == 0) {
                    draw->star[draw->cursor].unk1 = 10;
                    ResCardAudExec(9);
                    draw->mode = 10;
                }
            }
            break;

        case 8:
            if(draw->timer == 0) {
                MgTimerDispOff(sys->timer);
                draw->timer = 1;
            }
            result = ResCardDrawCursorModeSet(5);
            if(result == 1) {
                ResCardDrawCursorReset(1);
                draw->timer = 0;
                draw->mode = 11;
            }
            break;

        case 11:
            if(++draw->timer >= 60) {
                draw->mode = 5;
            }
            break;

        case 9:
            if(draw->star[draw->cursor].unk1 == 9) {
                ResCardDrawCursorReset(1);
                ResCardDrawCursorMove(1);
                ResCardDrawCursorModeSet(3);
                draw->mode = 5;
            }
            break;

        case 10:
            if(draw->star[draw->cursor].unk1 == 22) {
                draw->mode = 12;
            }
            break;

        case 12:
            break;
    }
    ResCardDrawStarUpdate();
}

int ResCardDrawStkDirGet(void)
{
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    int padNo;
    if(score->player[draw->playerNo].type == 0) {
        padNo = score->player[draw->playerNo].padNo;
        if(sys->pad->DStkDown[padNo] & PAD_BUTTON_LEFT) {
            return 0;
        }
        if(sys->pad->DStkDown[padNo] & PAD_BUTTON_RIGHT) {
            return 1;
        }
        if(sys->pad->DStkDown[padNo] & PAD_BUTTON_UP) {
            return 2;
        }
        if(sys->pad->DStkDown[padNo] & PAD_BUTTON_DOWN) {
            return 3;
        }
        if(HuPadBtnDown[padNo] & PAD_BUTTON_A) {
            return 4;
        }
    } else if(score->player[draw->playerNo].type == 1) {
        padNo = -1;
        if(sys->flowTime % 15 == 0) {
            if(draw->starLeft == 1) {
                draw->timer = ++draw->timer % 2;
            } else {
                draw->timer = ++draw->timer % 8;
            }
            if(draw->timer == 0) {
                padNo = 4;
            } else {
                padNo = frandmod(4);
            }
        }
        return padNo;
    }
    return -1;
}

static HuVecF lbl_1_data_374[8][2] = {
    { { 396, 84, 0 }, { 0, 0, 0 } },
    { { 288, 84, 0 }, { 0, 0, 0 } },
    { { 180, 84, 0 }, { 0, 0, 0 } },
    { { 444, 180, 0 }, { 0, 0, 0 } },
    { { 132, 180, 0 }, { 0, 0, 0 } },
    { { 396, 276, 0 }, { 0, 0, 0 } },
    { { 288, 276, 0 }, { 0, 0, 0 } },
    { { 180, 276, 0 }, { 0, 0, 0 } },
};


// NONMATCHING: stack/register assignment of locals (score r25/draw r22, spilled i at 0x30) and inlined glow-particle locals differ
void ResCardDrawStarUpdate(void)
{
    int ret;
    int winChk;
    int i;
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    MDMESS_WORK *mess = sys->mess;
    int motEnd;
    float time = 0;
    RESCARD_DRAWSTAR *star = &draw->star[0];
    HuVecF *pos;
    HuVecF *rot;
    int j;
    HuVecF *posTbl;
    HuVecF (*src)[2];
    HuVecF (*dst)[2];
    HuVecF *scale;

    for(i=0; i<8; i++, star++) {
        pos = model->posP[star->unk2];
        rot = model->rotP[star->unk2];
        scale = model->scaleP[star->unk2];
        src = &lbl_1_data_374[i];
        dst = &lbl_1_bss_29C[i];
        switch(star->unk1) {
            case 1:
                (*src)[0].z = 3000;
                (*src)[1].x = (*src)[0].x;
                (*src)[1].y = (*src)[0].y;
                (*src)[1].z = (*src)[0].z;
                (*src)[1].x = -128;
                for(j=0; j<2; j++) {
#ifndef TARGET_PC
                    ret = Hu3D2Dto3D(&(*src)[j], camera->camera[1].bit, &(*dst)[j]);
#else
                    Hu3D2Dto3D(&(*src)[j], camera->camera[1].bit, &(*dst)[j]); // void on the port; the original's int (stale r3) is unused
#endif
                }
                pos->x = (*dst)[1].x;
                pos->y = (*dst)[1].y;
                pos->z = (*dst)[1].z;
                rot->x = 90;
                rot->y = 180;
                rot->z = 0;
                scale->x = 1;
                scale->y = 1;
                scale->z = 1;
                Hu3DModelAttrReset(model->mdlId[star->unk2], 1);
                star->time = 0;
                star->t = 0;
                star->unk1 = 2;
                break;

            case 3:
                MdMathOscillate(MDMATH_OSC_90, &star->time, &star->t, 30);
                MdMathLerp(&pos->x, (*dst)[1].x, (*dst)[0].x, star->t);
                MdMathLerp(&pos->y, (*dst)[1].y, (*dst)[0].y, star->t);
                MdMathLerp(&pos->z, (*dst)[1].z, (*dst)[0].z, star->t);
                if(star->time >= 1) {
                    star->unk1 = 4;
                }
                break;

            case 5:
            case 6:
                star->time = 0;
                star->t = 0;
                if(star->unk1 == 5) {
                    MgTimerDispOff(sys->timer);
                }
                if(star->unk1 == 5) {
                    star->unk1 = 7;
                } else if(star->unk1 == 6) {
                    star->unk1 = 8;
                }
                break;

            case 7:
                ret = ResCardDrawCursorModeSet(5);
                MdMathOscillate(MDMATH_OSC_0, &star->time, &star->t, 60);
                MdMathLerp(&rot->y, 180, 0, star->t);
                if(star->time >= 1) {
                    star->time = 0;
                    star->t = 0;
                    ResCardAudExec(13);
                    star->unk1 = 8;
                }
                break;

            case 8:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->time, &star->t, 30);
                MdMathLerp(&rot->z, 0, -512, star->t);
                MdMathLerpScale(scale, 1, 0, star->t);
                if(star->time >= 1) {
                    star->unk1 = 9;
                }
                break;

            case 10:
                MgTimerDispOff(sys->timer);
                star->time = 0;
                star->t = 0;
                lbl_1_bss_8 = 0;
                lbl_1_bss_290.x = 0;
                lbl_1_bss_290.y = 0;
                lbl_1_bss_290.z = 0;
                score->player[score->draw.playerNo].starNum++;
                star->unk1 = 11;
                break;

            case 11:
                ret = ResCardDrawCursorModeSet(5);
                MdMathOscillate(MDMATH_OSC_0, &star->time, &star->t, 60);
                MdMathLerp(&rot->y, 180, 0, star->t);
                if(star->time >= 1) {
                    star->time = 0;
                    star->t = 0;
                    MdMessWinClose(mess, 0);
                    star->unk1 = 12;
                }
                break;

            case 12:
                for(j=0; j<8; j++) {
                    if(draw->star[j].unk1 == 4) {
                        draw->star[j].unk1 = 6;
                    }
                }
                for(j=0; j<4; j++) {
                    if(score->rank[j] == 1 && j != draw->playerNo) {
                        ResCardPinMotStart(j);
                        sys->player[j].mode = 10;
                    }
                }
                model->posP[MDMODEL_EFF_STARFLASH]->x = pos->x;
                model->posP[MDMODEL_EFF_STARFLASH]->y = pos->y;
                model->posP[MDMODEL_EFF_STARFLASH]->z = 50+pos->z;
                model->rotP[MDMODEL_EFF_STARFLASH]->x = 0;
                model->rotP[MDMODEL_EFF_STARFLASH]->y = 0;
                model->rotP[MDMODEL_EFF_STARFLASH]->z = 0;
                model->scaleP[MDMODEL_EFF_STARFLASH]->x = 2;
                model->scaleP[MDMODEL_EFF_STARFLASH]->y = 2;
                model->scaleP[MDMODEL_EFF_STARFLASH]->z = 2;
                Hu3DMotionSpeedSet(model->mdlId[MDMODEL_EFF_STARFLASH], 1);
                Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_ATTR_DISPOFF);
                ResCardAudExec(14);
                star->unk1 = 13;
                break;

            case 13:
                time = Hu3DMotionTimeGet(model->mdlId[MDMODEL_EFF_STARFLASH]);
                if(time >= 20) {
                    model->posP[MDMODEL_POP_STAR]->x = pos->x;
                    model->posP[MDMODEL_POP_STAR]->y = pos->y;
                    model->posP[MDMODEL_POP_STAR]->z = pos->z;
                    lbl_1_bss_290.x = model->posP[MDMODEL_POP_STAR]->x;
                    lbl_1_bss_290.y = model->posP[MDMODEL_POP_STAR]->y;
                    lbl_1_bss_290.z = model->posP[MDMODEL_POP_STAR]->z;
                    model->rotP[MDMODEL_POP_STAR]->x = 0;
                    model->rotP[MDMODEL_POP_STAR]->y = 0;
                    model->rotP[MDMODEL_POP_STAR]->z = 0;
                    model->scaleP[MDMODEL_POP_STAR]->x = 1.3f;
                    model->scaleP[MDMODEL_POP_STAR]->y = 1.3f;
                    model->scaleP[MDMODEL_POP_STAR]->z = 1.3f;
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_POP_STAR], HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_POP_STAR], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_POP_STAR], HU3D_ATTR_DISPOFF);
                    ResCardAudExec(15);
                    star->unk1 = 14;
                }
                break;

            case 14:
                if(++lbl_1_bss_8 >= 60) {
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_MOTATTR_LOOP);
                    star->unk1 = 16;
                }
                break;

            case 16:
                motEnd = Hu3DMotionEndCheck(model->mdlId[MDMODEL_EFF_STARFLASH]);
                if(motEnd == 1) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_EFF_STARFLASH], HU3D_ATTR_DISPOFF);
                    star->unk1 = 15;
                }
                break;

            case 15:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->time, &star->t, 30);
                MdMathLerp(&rot->z, 0, -512, star->t);
                MdMathLerpScale(scale, 1, 0, star->t);
                if(star->time >= 1) {
                    MdMessWinHomeClear(mess, 1);
                    MdMessWinInsertMesSet(mess, 1, RESCARD_MES(0x18), score->player[score->draw.playerNo].charNo);
                    ResCardAudExec(27);
                    star->time = 0;
                    star->t = 0;
                    star->unk1 = 23;
                }
                break;

            case 23:
                winChk = MdMessWinCheck(mess, 1);
                if(winChk) {
                    star->unk1 = 17;
                }
                break;

            case 17:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->time, &star->t, 30);
                MdMathLerp(&model->posP[MDMODEL_POP_STAR]->y, lbl_1_bss_290.y, 1000, star->t);
                MdMathLerp(&model->rotP[MDMODEL_POP_STAR]->y, 0, 360, star->t);
                if(star->time >= 1) {
                    star->time = 0;
                    star->t = 0;
                    Hu3DModelLayerSet(model->mdlId[MDMODEL_POP_STAR], 2);
                    Hu3DModelCameraSet(model->mdlId[MDMODEL_POP_STAR], camera->camera[0].bit);
                    posTbl = model->posP[MDMODEL_PIN+draw->playerNo];
                    lbl_1_bss_290.x = posTbl->x;
                    lbl_1_bss_290.y = posTbl->y;
                    lbl_1_bss_290.z = posTbl->z;
                    model->posP[MDMODEL_POP_STAR]->x = posTbl->x;
                    model->posP[MDMODEL_POP_STAR]->y = 1000;
                    model->posP[MDMODEL_POP_STAR]->z = posTbl->z;
                    model->rotP[MDMODEL_POP_STAR]->y = 0;
                    model->scaleP[MDMODEL_POP_STAR]->x = 1;
                    model->scaleP[MDMODEL_POP_STAR]->y = 1;
                    model->scaleP[MDMODEL_POP_STAR]->z = 1;
                    lbl_1_bss_274[0] = ParticleGlowCreate(sprite->animP[4], 1, camera->camera[0].bit);
                    star->unk1 = 18;
                }
                break;

            case 18:
                MdMathOscillate(MDMATH_OSC_90, &star->time, &star->t, 30);
                MdMathLerp(&model->posP[MDMODEL_POP_STAR]->y, 1000, 300+lbl_1_bss_290.y, star->t);
                if(star->time >= 1) {
                    star->time = 0;
                    star->t = 0;
                    star->unk1 = 19;
                }
                break;

            case 19:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->time, &star->t, 120);
                MdMathLerp(&model->rotP[MDMODEL_POP_STAR]->y, 0, 1080, star->t);
                ParticleGlowPosSet(lbl_1_bss_274[0], model->posP[MDMODEL_POP_STAR]);
                if(star->time >= 1) {
                    star->time = 0;
                    star->t = 0;
                    ResCardAudExec(1);
                    star->unk1 = 20;
                }
                break;

            case 20:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->time, &star->t, 30);
                MdMathLerp(&model->posP[MDMODEL_POP_STAR]->y, 300+lbl_1_bss_290.y, 150+lbl_1_bss_290.y, star->t);
                MdMathLerpScale(model->scaleP[MDMODEL_POP_STAR], 1, 0, star->t);
                ParticleGlowPosSet(lbl_1_bss_274[0], model->posP[MDMODEL_POP_STAR]);
                if(star->time >= 1) {
                    ResCardAudExec(16);
                    star->time = 0;
                    star->t = 0;
                    star->unk1 = 22;
                }
                break;

            case 21:
                winChk = MdMessWinCheck(mess, 1);
                if(winChk) {
                    star->unk1 = 22;
                }
                break;
        }
    }
}


int ResCardDrawCursorModeSet(int mode)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    HuVecF ofs = { -160, -80, 80 };
    HuVecF *pos = model->posP[MDMODEL_CUR+draw->playerNo];
    HuVecF *rot = model->rotP[MDMODEL_CUR+draw->playerNo];
    HuVecF *scale = model->scaleP[MDMODEL_CUR+draw->playerNo];
    HuVecF *target = model->posP[draw->star[draw->cursor].unk2];
    int i;

    switch(mode) {
        case 0:
            pos->x = target->x+ofs.x;
            pos->y = target->y+ofs.y;
            pos->z = target->z+ofs.z;
            rot->x = 90;
            rot->y = 0;
            rot->z = 0;
            scale->x = 0;
            scale->y = 0;
            scale->z = 0;
            for(i=0; i<4; i++) {
                if(i == draw->playerNo) {
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_CUR+draw->playerNo], 1);
                } else {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_CUR+i], 1);
                }
            }
            for(i=0; i<2; i++) {
                lbl_1_bss_26C[i] = 0;
                lbl_1_bss_264[i] = 0;
            }
            break;

        case 1:
            MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_26C[0], &lbl_1_bss_264[0], 15);
            MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_26C[1], &lbl_1_bss_264[1], 15);
            MdMathLerpScaleOfs(scale, 0, 1, lbl_1_bss_264[0], 1.5f*lbl_1_bss_264[1]);
            if(lbl_1_bss_26C[0] >= 1) {
                return 1;
            }
            break;

        case 3:
            pos->x = target->x+ofs.x;
            pos->y = target->y+ofs.y;
            pos->z = target->z+ofs.z;
            break;

        case 4:
            for(i=0; i<2; i++) {
                lbl_1_bss_26C[i] = 0;
                lbl_1_bss_264[i] = 0;
            }
            break;

        case 5:
            MdMathOscillate(MDMATH_OSC_90_REV, &lbl_1_bss_26C[0], &lbl_1_bss_264[0], 15);
            MdMathLerpScale(scale, 1, 0, lbl_1_bss_264[0]);
            if(lbl_1_bss_26C[0] >= 1) {
                Hu3DModelAttrSet(model->mdlId[MDMODEL_CUR+draw->playerNo], 1);
                return 1;
            }
            break;
    }
    return 0;
}

void ResCardDrawTimerPosSet(void)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    HuVecF scr;
    HuVecF sum;
    HuVecF *pos;
    int i;

    sum.x = 0;
    sum.y = 0;
    sum.z = 0;
    for(i=0; i<8; i++) {
        pos = model->posP[draw->star[i].unk2];
        Hu3D3Dto2D(pos, sys->camera->camera[1].bit, &scr);
        sum.x += scr.x;
        sum.y += scr.y;
    }
    if(sum.x != 0) {
        sum.x *= 0.125f;
    }
    if(sum.y != 0) {
        sum.y *= 0.125f;
    }
    MgTimerPosSet(sys->timer, sum.x, sum.y);
}

void ResCardDrawCursorReset(int mode)
{
    int next = 3;
    int i;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;

    if(mode == 1) {
        next = draw->playerNo;
    }
    for(i=0; i<3; i++) {
        next = ++next % 4;
        if(score->rank[next] == 1) {
            draw->playerNo = next;
            break;
        }
    }
}

static s8 lbl_1_data_494[8][2] = {
    { 2, 4 }, { 3, 1 }, { 5, 2 }, { 1, 6 },
    { 8, 3 }, { 4, 7 }, { 6, 8 }, { 7, 5 },
};

static s8 lbl_1_data_4A4[8][2][8] = {
    { { 6, 4, 7, 8, 5, 2, 3, 1 }, { 4, 6, 7, 8, 5, 2, 3, 1 } },
    { { 7, 6, 8, 4, 5, 1, 3, 2 }, { 7, 8, 6, 5, 4, 3, 1, 2 } },
    { { 8, 5, 7, 6, 4, 2, 1, 3 }, { 5, 8, 7, 6, 4, 2, 1, 3 } },
    { { 1, 2, 3, 6, 7, 8, 5, 4 }, { 6, 7, 8, 1, 2, 3, 5, 4 } },
    { { 3, 2, 1, 8, 7, 6, 4, 5 }, { 8, 7, 6, 3, 2, 1, 4, 5 } },
    { { 4, 1, 2, 3, 5, 7, 8, 6 }, { 1, 4, 2, 3, 5, 7, 8, 6 } },
    { { 2, 3, 1, 5, 4, 8, 6, 7 }, { 2, 1, 3, 4, 5, 6, 8, 7 } },
    { { 5, 3, 2, 1, 4, 7, 6, 8 }, { 3, 5, 2, 1, 4, 7, 6, 8 } },
};

void ResCardDrawCursorMove(int dir)
{
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    int j;
    int i;

    if(dir == 0 || dir == 1) {
        j = draw->cursor;
        for(i=0; i<8; i++) {
            j = lbl_1_data_494[j][dir]-1;
            if(draw->star[j].unk1 != 9) {
                draw->cursor = j;
                break;
            }
        }
    } else if(dir == 2 || dir == 3) {
        j = 0;
        for(i=0; i<8; j++, i++) {
            if(draw->star[lbl_1_data_4A4[draw->cursor][dir-2][j]-1].unk1 != 9) {
                draw->cursor = lbl_1_data_4A4[draw->cursor][dir-2][j]-1;
                break;
            }
        }
    }
}

void ResCardSpotCreate(void)
{
    MDMODEL_WORK *model = sys->model;
    RESCARD_PLAYER *playerP = &sys->player[0];
    RESCARD_PLAYER *player = playerP;
    int i;

    for(i=0; i<4; i++, player++) {
        player->mode = 0;
        player->pos.x = -450.0f+300.0f*i;
        player->pos.y = 750;
        player->pos.z = 50;
        player->targetBase.x = player->pos.x;
        player->targetBase.y = 0;
        player->targetBase.z = 0;
        player->target = player->targetBase;
        player->scaleXY = 1;
        player->time = 0;
        player->t = 0;
        player->radius = 0;
        player->phase1 = (s32)frandmod(360);
        player->angle = 0;
        player->phase2 = (s32)frandmod(360);
    }
    ResCardSpotScaleCalc();
}

static float lbl_1_data_524[4] = { 2.5f, 400, 0.3f, 180 };
static int lbl_1_data_534 = -1;

void ResCardSpotScaleCalc(void)
{
    int i;
    MDMODEL_WORK *model = sys->model;
    RESCARD_PLAYER *playerP = &sys->player[0];
    RESCARD_PLAYER *player = playerP;
    HuVecF *pos;
    HuVecF *scale;
    Mtx *mtx;
    HuVecF rotV;
    HuVecF diff;
    float len;
    float zs;
    HuVecF *rot;

    for(i=0; i<4; i++, player++) {
        pos = model->posP[MDMODEL_SPOT+i];
        rot = model->rotP[MDMODEL_SPOT+i];
        scale = model->scaleP[MDMODEL_SPOT+i];
        player->target.x = player->targetBase.x+player->radius*cos(M_PI*player->angle/180.0);
        player->target.z = player->targetBase.z+player->radius*sin(M_PI*player->angle/180.0);
        if(player->target.x == player->pos.x && player->target.z == player->pos.z) {
            player->target.z -= 1;
        }
        *pos = player->pos;
        mtx = MdMathMatrixDir(&player->pos, &player->target);
        Hu3DMtxRotGet(*mtx, &rotV);
        if(rotV.y == -90) {
            rotV.x *= -1;
        }
        *rot = rotV;
        diff.x = player->pos.x-player->target.x;
        diff.y = player->pos.y-player->target.y;
        diff.z = player->pos.z-player->target.z;
        len = sqrtf(diff.z*diff.z+(diff.x*diff.x+diff.y*diff.y));
        zs = len/630;
        scale->x = player->scaleXY;
        scale->y = player->scaleXY;
        scale->z = zs;
    }
}

void ResCardSpotAngleUpdate(int no, int mode)
{
    RESCARD_PLAYER *playerP = &sys->player[0];
    RESCARD_PLAYER *player = &playerP[no];

    if(mode == 0) {
        player->phase1 += lbl_1_data_524[0];
        MdMathAngleClamp(&player->phase1);
        player->radius = lbl_1_data_524[1]*sin(M_PI*player->phase1/180.0);
        player->phase2 += lbl_1_data_524[2];
        MdMathAngleClamp(&player->phase2);
        player->angle = lbl_1_data_524[3]*sin(M_PI*player->phase2/180.0);
        MdMathAngleClamp(&player->angle);
    } else if(mode == 1) {
        MdMathAngleClamp(&player->phase1);
        player->radius = lbl_1_data_524[1]*sin(M_PI*player->phase1/180.0);
        MdMathAngleClamp(&player->phase2);
        player->angle = lbl_1_data_524[3]*sin(M_PI*player->phase2/180.0);
        MdMathAngleClamp(&player->angle);
    }
}

// NONMATCHING: temp-register choices in the inlined SpotScaleCalc/AngleUpdate bodies (e.g. mr r6,r3 after MdMathMatrixDir) differ; logic and stack layout match
void ResCardSpotUpdate(void)
{
    int i;
    MDMODEL_WORK *model = sys->model;
    RESCARD_PLAYER *playerP = &sys->player[0];
    RESCARD_PLAYER *player = playerP;

    for(i=0; i<4; i++, player++) {
        switch(player->mode) {
            case 1:
                Hu3DModelAttrReset(model->mdlId[MDMODEL_SPOT+i], 1);
                player->time = 0;
                player->t = 0;
                player->scaleXY = 0;
                player->mode = 2;
                ResCardSpotScaleCalc();
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90_REV, &player->time, &player->t, 30);
                MdMathLerp(&player->scaleXY, 0, 1, player->t);
                if(player->time >= 1) {
                    player->mode = 3;
                }
                ResCardSpotAngleUpdate(i, 0);
                ResCardSpotScaleCalc();
                break;

            case 3:
                ResCardSpotAngleUpdate(i, 0);
                ResCardSpotScaleCalc();
                break;

            case 4:
                player->time = 0;
                player->t = 0;
                player->savePhase1 = player->phase1;
                player->savePhase2 = player->phase2;
                player->mode = 5;
                ResCardSpotAngleUpdate(i, 1);
                ResCardSpotScaleCalc();
                break;

            case 5:
                MdMathOscillate(MDMATH_OSC_90, &player->time, &player->t, 120);
                MdMathLerp(&player->phase1, player->savePhase1, 0, player->t);
                if(player->time >= 1) {
                    player->mode = 6;
                }
                ResCardSpotAngleUpdate(i, 1);
                ResCardSpotScaleCalc();
                break;

            case 7:
                player->time = 0;
                player->t = 0;
                player->saveScale = player->scaleXY;
                player->mode = 8;
                ResCardSpotScaleCalc();
                break;

            case 8:
                MdMathOscillate(MDMATH_OSC_90_REV, &player->time, &player->t, 30);
                MdMathLerp(&player->scaleXY, player->saveScale, 0, player->t);
                if(player->time >= 1) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_SPOT+i], 1);
                    player->mode = 9;
                }
                ResCardSpotAngleUpdate(i, 0);
                ResCardSpotScaleCalc();
                break;

            case 10:
                player->time = 0;
                player->t = 0;
                player->saveScale = player->scaleXY;
                player->mode = 11;
                ResCardSpotScaleCalc();
                break;

            case 11:
                MdMathOscillate(MDMATH_OSC_90_REV, &player->time, &player->t, 30);
                MdMathLerp(&player->scaleXY, player->saveScale, 0, player->t);
                if(player->time >= 1) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_SPOT+i], 1);
                    player->mode = 12;
                }
                ResCardSpotAngleUpdate(i, 1);
                ResCardSpotScaleCalc();
                break;

            case 12:
                break;
        }
    }
}

static HuVecF lbl_1_data_56C = { 64, 308, 1280 };

void ResCardStarUpdate(void)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    MDMESS_WORK *mess = sys->mess;
    int *flag = &sys->score->unkE0;
    HuVecF *pos = model->posP[MDMODEL_STAR];
    HuVecF *rot = model->rotP[MDMODEL_STAR];
    HuVecF *scale = model->scaleP[MDMODEL_STAR];

    while(1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        flag = &sys->score->unkE0;
        pos = model->posP[MDMODEL_STAR];
        rot = model->rotP[MDMODEL_STAR];
        scale = model->scaleP[MDMODEL_STAR];
        switch(flag[0]) {
            case 0:
                Hu3D2Dto3D(&lbl_1_data_56C, camera->camera[1].bit, &lbl_1_bss_258);
                *pos = lbl_1_bss_258;
                ResCardBillboardUpdate(0, 1);
                break;
        }
        switch(flag[1]) {
            case 0:
                break;

            case 1:
                Hu3DModelAttrSet(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSet(model->mdlId[MDMODEL_STAR], model->motId[0]);
                flag[1] = 0;
                break;

            case 2:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[1], 0, 32, HU3D_MOTATTR_LOOP);
                flag[1] = 0;
                break;

            case 3:
                Hu3DMotionShiftSet(model->mdlId[MDMODEL_STAR], model->motId[0], 0, 32, HU3D_MOTATTR_LOOP);
                flag[1] = 0;
                break;
        }
        HuPrcVSleep();
    }
}

void ResCardPinMotStart(int no)
{
    MDMODEL_WORK *model = sys->model;
    int motNo = frandmod(2);
    int speedRand = ((s32)frandmod(49)+1)/100; // ORIGINAL BUG: integer division, always 0

    Hu3DMotionSet(model->mdlId[MDMODEL_PIN+no], model->motId[MDMODEL_MOT_PIN_B+motNo*4+no]);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_PIN+no], HU3D_MOTATTR_LOOP);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_PIN+no], HU3D_MOTATTR_PAUSE);
    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_PIN+no], 0.5f+speedRand);
    ResCardAudExec(no+17);
}

void ResCardBillboardUpdate(int mdlNo, int cameraNo)
{
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[cameraNo];
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[mdlNo];
    HuVecF *rot = model->rotP[mdlNo];
    HuVecF diff;
    float yaw;

    diff.x = camera->pos.x-pos->x;
    diff.y = camera->pos.y-pos->y;
    diff.z = camera->pos.z-pos->z;
    yaw = 180.0*(atan2(diff.x, diff.z)/M_PI);
    rot->y = yaw;
}


// NONMATCHING: two inlined-particle local registers (r20/r21) swapped
void ResCardPinUpdate(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    RESCARD_SCORE *score = sys->score;
    RESCARD_DRAW *draw = &score->draw;
    HuVecF *scale;
    RESCARD_SCORE_PLAYER *player;
    RESCARD_PINSTAR *star;
    HuVecF *posTbl;
    HuVecF *pos;
    HuVecF *rot;
    float radius = 300;
    int rnd;
    int i;

    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        score = sys->score;
        draw = &score->draw;
        radius = 300;
        player = &score->player[draw->playerNo];
        switch(score->unkEA) {
            case 0:
                break;

            case 1:
                for(i=0; i<0x21; i++) {
                    lbl_1_bss_44[i] = NULL;
                }
                posTbl = model->posP[MDMODEL_PIN+draw->playerNo];
                lbl_1_bss_C8 = 0;
                for(star=&lbl_1_bss_CC[0], i=0; i<0x21; i++, star++) {
                    if(i < player->starNum) {
                        lbl_1_bss_44[lbl_1_bss_C8] = ParticleGlowCreate(sprite->animP[4], 0, camera->camera[0].bit);
                        star->mdlNo = i+MDMODEL_WIN_STAR;
                        lbl_1_bss_C8++;
                    } else if(i < player->starNum+player->ztarNum) {
                        star->mdlNo = (i-player->starNum)+MDMODEL_WIN_ZTAR;
                        lbl_1_bss_C8++;
                    } else {
                        star->mdlNo = -1;
                    }
                }
                for(star=&lbl_1_bss_CC[0], i=0; i<lbl_1_bss_C8; i++, star++) {
                    if(star->mdlNo != -1) {
                        star->unk0 = 0;
                        star->unk1 = 0;
                        star->angle = (360.0f/lbl_1_bss_C8)*i;
                        MdMathAngleClamp(&star->angle);
                        pos = model->posP[star->mdlNo];
                        rot = model->rotP[star->mdlNo];
                        scale = model->scaleP[star->mdlNo];
                        pos->x = posTbl->x+radius*cos(M_PI*star->angle/180.0);
                        pos->y = 100.0+(posTbl->y+0.1f*(100.0*sin(M_PI*(4.0f*star->angle)/180.0)));
                        pos->z = posTbl->z+radius*sin(M_PI*star->angle/180.0);
                        rot->x = 0;
                        rot->y = 0;
                        rot->z = 0;
                        star->t = 0;
                        scale->x = star->t;
                        scale->y = star->t;
                        scale->z = star->t;
                        rnd = frandmod(60);
                        Hu3DMotionTimeSet(model->mdlId[MDMODEL_WIN_STAR], rnd);
                        Hu3DModelAttrReset(model->mdlId[star->mdlNo], 1);
                    }
                }
                score->unkEA = 2;
                break;

            case 2:
                posTbl = model->posP[MDMODEL_PIN+draw->playerNo];
                for(star=&lbl_1_bss_CC[0], i=0; i<lbl_1_bss_C8; i++, star++) {
                    if(lbl_1_bss_CC[0].mdlNo != -1) {
                        pos = model->posP[star->mdlNo];
                        rot = model->rotP[star->mdlNo];
                        scale = model->scaleP[star->mdlNo];
                        star->angle -= 2;
                        pos->x = posTbl->x+radius*cos(M_PI*star->angle/180.0);
                        pos->y = 100.0+(posTbl->y+0.1f*(100.0*sin(M_PI*(4.0f*star->angle)/180.0)));
                        pos->z = posTbl->z+radius*sin(M_PI*star->angle/180.0);
                        if(star->t < 0.5f) {
                            star->t += 0.008333334f;
                            if(star->t >= 0.5f) {
                                star->t = 0.5f;
                            }
                            scale->x = star->t;
                            scale->y = star->t;
                            scale->z = star->t;
                        }
                        if(lbl_1_bss_44[i]) {
                            ParticleGlowPosSet(lbl_1_bss_44[i], pos);
                        }
                    }
                }
                break;
        }
        HuPrcVSleep();
    }
}


void ResCardAudExec(int seNo)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    int pan;
    int pan2;
    HuVecF tmp;
    HuVecF scr;

    switch(seNo) {
        case 0:
            lbl_1_bss_40 = HuAudBGMPlay(0x15);
            break;

        case 1:
        case 2:
            if(seNo == 1) {
                HuAudSStreamPauseFadeOut(lbl_1_bss_40, 1, 1000);
            } else if(seNo == 2) {
                HuAudSStreamPauseFadeOut(lbl_1_bss_40, 0, 1000);
            }
            break;

        case 3:
            HuAudSStreamFadeOut(lbl_1_bss_40, 1000);
            break;

        case 4:
            lbl_1_bss_0 = 1;
            HuAudJinglePlay(0x81);
            break;

        case 5:
        case 6:
        case 7:
            if(seNo == 5) {
                lbl_1_bss_C = 0;
                HuAudFXPlay(0x1F);
            } else if(seNo == 6) {
                HuAudFXPlay(0x21);
            } else if(seNo == 7) {
                if(lbl_1_bss_C == 0) {
                    lbl_1_bss_C = 1;
                    HuAudFXPlay(0x20);
                }
            }
            break;

        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            if(seNo == 8) {
                HuAudFXPlay(0);
            } else if(seNo == 9) {
                HuAudFXPlay(2);
            } else if(seNo == 11) {
                HuAudFXPlay(0x3FD);
            } else if(seNo == 12) {
                HuAudFXPlay(4);
            } else if(seNo == 13) {
                HuAudFXPlay(0x40F);
            } else if(seNo == 14) {
                HuAudFXPlay(0x44C);
            } else if(seNo == 15) {
                HuAudFXPlay(0x473);
            } else if(seNo == 16) {
                HuAudFXPlay(0x353);
            }
            break;

        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
            if(seNo <= 20) {
                tmp = *model->posP[seNo-10];
                Hu3D3Dto2D(&tmp, camera->camera[0].bit, &scr);
                pan = 32.0f+0.11111111f*scr.x;
                HuAudFXPlayPan(0x474, pan);
                winVoiceFlag[seNo-17] = 1;
            } else if(seNo <= 24) {
                tmp = *model->posP[seNo-10];
                Hu3D3Dto2D(&tmp, camera->camera[0].bit, &scr);
                pan = 32.0f+0.11111111f*scr.x;
                HuAudFXPlayPan(0x475, pan);
            }
            break;

        case 25:
        case 26:
        case 27:
            pan2 = ResCardFXPanGet(0, 1);
            if(seNo == 25) {
                HuAudFXPlayPan(0x2F2, pan2);
            } else if(seNo == 26) {
                HuAudFXPlayPan(0x2F1, pan2);
            } else if(seNo == 27) {
                HuAudFXPlayPan(0x2F1, pan2);
            }
            break;

        case 28:
            HuAudAllStop();
            break;
    }
}

int ResCardFXPanGet(int mdlNo, int cameraNo)
{
    MDCAMERA_WORK *cameraWork = sys->camera;
    MDCAMERA *camera = &cameraWork->camera[cameraNo];
    MDMODEL_WORK *model = sys->model;
    HuVecF *pos = model->posP[mdlNo];
    HuVecF scr;
    int pan;

    Hu3D3Dto2D(pos, camera->bit, &scr);
    pan = 32.0f+0.11111111f*scr.x;
    return pan;
}

void ResCardBGMReset(void)
{
    lbl_1_bss_0 = 0;
    lbl_1_bss_10 = 0;
    while(1) {
        switch(lbl_1_bss_0) {
            case 0:
                break;

            case 1:
                if(++lbl_1_bss_10 >= 300) {
                    ResCardAudExec(2);
                    lbl_1_bss_0++;
                }
                break;

            case 2:
                break;

        }
        HuPrcVSleep();
    }
}

void ResCardWinVoicePlay(void)
{
    int i;

    for(i=0; i<4; i++) {
        winVoiceFlag[i] = 0;
        lbl_1_bss_34[i] = 0;
    }
    while(1) {
        for(i=0; i<4; i++) {
            switch(winVoiceFlag[i]) {
                case 0:
                    break;

                case 1:
                    if(++lbl_1_bss_34[i] >= 40) {
                        winVoiceFlag[i] = 0;
                        ResCardAudExec(i+21);
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

typedef struct MdModelInfo_s {
    char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_INFO;

void MdPosAdjustMode(void)
{
    static MDMODEL_INFO mdlInfo[MDMODEL_MAX] = {
        { "STAR", 0 },
        { "STAGE_BASE", 0 },
        { "STAGE_SIDE", 0 },
        { "STAGE_OBJ1", 0 },
        { "STAGE_OBJ2", 0 },
        { "STAGE_OBJ3", 0 },
        { "STAGE_OBJ4", 0 },
        { "PIN_1P", 0 },
        { "PIN_2P", 0 },
        { "PIN_3P", 0 },
        { "PIN_4P", 0 },
        { "CUR_1P", 0 },
        { "CUR_2P", 0 },
        { "CUR_3P", 0 },
        { "CUR_4P", 0 },
        { "PEDESTAL_1P", 0 },
        { "PEDESTAL_2P", 0 },
        { "PEDESTAL_3P", 0 },
        { "PEDESTAL_4P", 0 },
        { "POP_STAR", 0 },
        { "POP_ZTAR", 0 },
        { "WIN_STAR_00", 0 },
        { "WIN_STAR_01", 0 },
        { "WIN_STAR_02", 0 },
        { "WIN_STAR_03", 0 },
        { "WIN_STAR_04", 0 },
        { "WIN_STAR_05", 0 },
        { "WIN_STAR_06", 0 },
        { "WIN_STAR_07", 0 },
        { "WIN_STAR_08", 0 },
        { "WIN_STAR_09", 0 },
        { "WIN_STAR_10", 0 },
        { "WIN_STAR_11", 0 },
        { "WIN_STAR_12", 0 },
        { "WIN_STAR_13", 0 },
        { "WIN_STAR_14", 0 },
        { "WIN_STAR_15", 0 },
        { "WIN_STAR_16", 0 },
        { "WIN_STAR_17", 0 },
        { "WIN_STAR_18", 0 },
        { "WIN_STAR_19", 0 },
        { "WIN_STAR_20", 0 },
        { "WIN_STAR_21", 0 },
        { "WIN_ZTAR_00", 0 },
        { "WIN_ZTAR_01", 0 },
        { "WIN_ZTAR_02", 0 },
        { "WIN_ZTAR_03", 0 },
        { "WIN_ZTAR_04", 0 },
        { "WIN_ZTAR_05", 0 },
        { "WIN_ZTAR_06", 0 },
        { "WIN_ZTAR_07", 0 },
        { "WIN_ZTAR_08", 0 },
        { "WIN_ZTAR_09", 0 },
        { "WIN_ZTAR_10", 0 },
        { "CARD_STAR_1P", 0 },
        { "CARD_STAR_2P", 0 },
        { "CARD_STAR_3P", 0 },
        { "CARD_STAR_4P", 0 },
        { "CARD_ZTAR_1P", 0 },
        { "CARD_ZTAR_2P", 0 },
        { "CARD_ZTAR_3P", 0 },
        { "CARD_ZTAR_4P", 0 },
        { "CARD_SZTAR_1P", 0 },
        { "CARD_SZTAR_2P", 0 },
        { "CARD_SZTAR_3P", 0 },
        { "CARD_SZTAR_4P", 0 },
        { "DRAW_STAR", 0 },
        { "DRAW_ZTAR_0", 0 },
        { "DRAW_ZTAR_1", 0 },
        { "DRAW_ZTAR_2", 0 },
        { "DRAW_ZTAR_3", 0 },
        { "DRAW_ZTAR_4", 0 },
        { "DRAW_ZTAR_5", 0 },
        { "DRAW_ZTAR_6", 0 },
        { "EFF_STARFLASH", 0 },
        { "EFF_DICEFLASH_1P", 0 },
        { "EFF_DICEFLASH_2P", 0 },
        { "EFF_DICEFLASH_3P", 0 },
        { "EFF_DICEFLASH_4P", 0 },
        { "EFF_CARDFLASH_1P", 0 },
        { "EFF_CARDFLASH_2P", 0 },
        { "EFF_CARDFLASH_3P", 0 },
        { "EFF_CARDFLASH_4P", 0 },
        { "RING", 0 },
        { "SPOT_0", 0 },
        { "SPOT_1", 0 },
        { "SPOT_2", 0 },
        { "SPOT_3", 0 },
        { "FONTBGFILTER", 0 }
    };
    static MDMODEL_INFO *mdlInfoP;
    static HuVec2f sprPos;
    static float sprRot;
    static int menuSel;
    static int mdlSel;
    static int dispTimer;
    static int showF;
    MDDEBUGFONT_WORK *debugFont = sys->debugFont;
    MDCAMERA_WORK *camera = sys->camera;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    HUSPRGRPID grp = sprite->grpId[1];
    HuVecF scr;
    HuVecF *pos;
    HuVecF *rot;
    HuVecF *scale;
    u32 attr;
    int i;

    if(debugFont->ctrl == 3) {
        if(showF == 0) {
            if(HuPadBtn[0] & PAD_BUTTON_X) {
                if(++dispTimer >= 60) {
                    MdSpriteDispSet(sprite, 1, 1);
                    dispTimer = 0;
                    showF = 1;
                }
            } else {
                dispTimer = 0;
            }
        } else if(showF == 1) {
            while(1) {
                if(HuPadBtn[0] & PAD_BUTTON_X) {
                    if(++dispTimer >= 60) {
                        MdSpriteDispSet(sprite, 1, 0);
                        dispTimer = 0;
                        showF = 0;
                        break;
                    }
                } else {
                    dispTimer = 0;
                }
                if(debugFont->ctrl == 3) {
                    if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                        for(i=0; i<MDMODEL_MAX; i++) {
                            if(--mdlSel == -1) {
                                mdlSel = MDMODEL_MAX-1;
                            }
                            attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                            if(!(attr & 1)) {
                                break;
                            }
                        }
                    } else if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                        for(i=0; i<MDMODEL_MAX; i++) {
                            mdlSel = ++mdlSel % MDMODEL_MAX;
                            attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                            if(!(attr & 1)) {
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
                                pos->x -= 5.0f;
                            } else if(HuPadSubStkX[0] >= 29) {
                                pos->x += 5.0f;
                            }
                            if(HuPadStkY[0] <= -36) {
                                pos->y -= 5.0f;
                            } else if(HuPadStkY[0] >= 36) {
                                pos->y += 5.0f;
                            }
                            if(HuPadSubStkY[0] <= -29) {
                                pos->z += 5.0f;
                            } else if(HuPadSubStkY[0] >= 29) {
                                pos->z -= 5.0f;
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
                                rot->x -= 10.0f;
                            } else if(HuPadSubStkX[0] >= 29) {
                                rot->x += 10.0f;
                            }
                            if(HuPadStkY[0] <= -36) {
                                rot->y -= 10.0f;
                            } else if(HuPadStkY[0] >= 36) {
                                rot->y += 10.0f;
                            }
                            if(HuPadSubStkY[0] <= -29) {
                                rot->z += 10.0f;
                            } else if(HuPadSubStkY[0] >= 29) {
                                rot->z -= 10.0f;
                            }
                        } else if(HuPadBtn[0] & PAD_TRIGGER_L) {
                            if(HuPadSubStkX[0] <= -29) {
                                rot->x -= 1.0f;
                            } else if(HuPadSubStkX[0] >= 29) {
                                rot->x += 1.0f;
                            }
                            if(HuPadStkY[0] <= -36) {
                                rot->y -= 1.0f;
                            } else if(HuPadStkY[0] >= 36) {
                                rot->y += 1.0f;
                            }
                            if(HuPadSubStkY[0] <= -29) {
                                rot->z += 1.0f;
                            } else if(HuPadSubStkY[0] >= 29) {
                                rot->z -= 1.0f;
                            }
                        } else {
                            if(HuPadSubStkX[0] <= -29) {
                                rot->x -= 5.0f;
                            } else if(HuPadSubStkX[0] >= 29) {
                                rot->x += 5.0f;
                            }
                            if(HuPadStkY[0] <= -36) {
                                rot->y -= 5.0f;
                            } else if(HuPadStkY[0] >= 36) {
                                rot->y += 5.0f;
                            }
                            if(HuPadSubStkY[0] <= -29) {
                                rot->z += 5.0f;
                            } else if(HuPadSubStkY[0] >= 29) {
                                rot->z -= 5.0f;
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
                HuSprPosSet(grp, 0, 32, 0);
                HuSprPosSet(grp, 1, -32, 0);
                sprRot += 2;
                MdMathAngleClamp(&sprRot);
                HuSprGrpZRotSet(grp, sprRot);
                Hu3D3Dto2D(pos, camera->camera[mdlInfoP->cameraNo].bit, &scr);
                HuSprGrpPosSet(grp, scr.x, scr.y);
                if(attr & 1) {
                    HuSprAttrSet(grp, 0, 0x80);
                    HuSprAttrSet(grp, 1, 0x80);
                    HuSprGrpTPLvlSet(grp, 0.4f);
                } else {
                    HuSprAttrReset(grp, 0, 0x80);
                    HuSprAttrReset(grp, 1, 0x80);
                    HuSprGrpTPLvlSet(grp, 1);
                }
                MdDebugFontPrint(debugFont, "POS-ADJUST-MODE(%2d / %2d) -> %s", mdlSel, MDMODEL_MAX, mdlInfoP->name);
                if(debugFont->ctrl == 3) {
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

s32 lbl_1_bss_10;
s16 lbl_1_bss_C;
s32 lbl_1_bss_8;
s32 lbl_1_bss_4;
s32 lbl_1_bss_0;

#define _MATH_H
#define M_PI 3.141592653589793
double cos(double x);
double sin(double x);
double atan2(double y, double x);

#ifndef TARGET_PC
#define MdMessHelpWinCreate MdMessHelpWinCreate__hdr
#endif
#ifdef TARGET_PC
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "port/test_env.h"
#include <stdlib.h>
#endif
#include "REL/mdcardDll.h"
#ifndef TARGET_PC
#undef MdMessHelpWinCreate
// Match-only: the original call site passes doubles (lfd). object.c defines float params, so TARGET_PC builds
// use the real (float) prototype from mdcardDll.h; PPC passes both in f1..f3 so the GameCube behaviour is equal.
void MdMessHelpWinCreate(MDMESS_WORK *mess, int winNo, u32 mesNo, double posX, double posY, s16 w, s16 h, double bgTPLvl, s16 drawNo);
#endif
#include "humath.h"
#include "game/wipe.h"
#include "game/frand.h"
// ORIGINAL: Hu3D2Dto3D/Hu3D3Dto2D have no prototype here (the s16 camera bit is passed unconverted), so they stay undeclared.
#define Hu3D2Dto3D Hu3D2Dto3D__proto
#define Hu3D3Dto2D Hu3D3Dto2D__proto
#include "game/hsfex.h"
#undef Hu3D2Dto3D
#undef Hu3D3Dto2D
#include "datanum/mdcard.h"

static void LoadProc(void);
static void fn_1_9A0(void);
static void fn_1_7DA0(void);
static void fn_1_84AC(void);
static void fn_1_9100(void);
static void fn_1_A094(int arg);
static int fn_1_A204(int mdlNo, int cameraNo);
static void fn_1_A2BC(int mdlNo, int cameraNo);

static void fn_1_DD8(void);
static void fn_1_98C8(void);
static void fn_1_1058(void);
static void fn_1_1448(void);
static void fn_1_1DF0(void);
static void fn_1_22B8(void);
static void fn_1_2A3C(void);
static BOOL fn_1_44F8(int param);
static BOOL fn_1_461C(int param);
static BOOL fn_1_4944(int param);
static BOOL fn_1_4C00(int param);
static BOOL fn_1_4DC8(int param);
static BOOL fn_1_4F80(int param);
static BOOL fn_1_61F8(int param);
static BOOL fn_1_6B0C(int param);
static BOOL fn_1_71B8(int param);
static BOOL fn_1_78C4(int param);

typedef struct MdCardCamAnim_s {
    HuVecF center0; //0x00
    HuVecF hvr0; //0x0C
    HuVecF center1; //0x18
    HuVecF hvr1; //0x24
} MDCARD_CAMANIM;

typedef struct MdModelDebugInfo_s {
    const char *name; //0x00
    int cameraNo; //0x04
} MDMODEL_DEBUG_INFO;

typedef struct MdCardSide_s {
    s8 cur; //0x00
    s8 prev; //0x01
} MDCARD_SIDE;

typedef struct MdCardChrPos_s {
    HuVecF a0; //0x00
    HuVecF a1; //0x0C
    HuVecF a2; //0x18
    HuVecF a3; //0x24
    HuVecF a4; //0x30
} MDCARD_CHRPOS;

static s8 lbl_1_bss_0;
static s8 lbl_1_bss_1;
static s8 lbl_1_bss_2;
static s32 lbl_1_bss_4;
static int lbl_1_bss_28;
static HuVecF lbl_1_bss_2C[2];
static HuVecF lbl_1_bss_44[3];
static HuVecF lbl_1_bss_68[3];
static HuVecF lbl_1_bss_8C[2];
static HuVecF lbl_1_bss_A4[4];
static HuVecF lbl_1_bss_D4[2];
static s8 lbl_1_bss_EC;
static HuVecF lbl_1_bss_F0;
static HuVecF lbl_1_bss_FC[4];
static HuVecF lbl_1_bss_12C[4];
static float lbl_1_bss_15C;
static float lbl_1_bss_160;
static MDCARD_SIDE lbl_1_bss_164[4];
static HuVecF lbl_1_bss_16C[4];
static HuVecF lbl_1_bss_19C;
static float lbl_1_bss_1A8;
static float lbl_1_bss_1AC;
static HuVecF lbl_1_bss_1B0[2];
static MDCARD_CAMANIM lbl_1_bss_1C8;
static int lbl_1_bss_1F8;
static int lbl_1_bss_1FC;
static MDCARD_CHRPOS lbl_1_bss_200[4];
static MDCARD_CHRPOS lbl_1_bss_2F0[7];
static float lbl_1_data_0[4] = { 0.64f, 4000.0f, 80.0f, 2500.0f };
static HuVecF lbl_1_data_10[2] = { { 310, 290, 2500 }, { -70, 200, 150 } };
static HuVecF lbl_1_data_28[7] = {
    { -65, 134.5f, -371 },
    { 103.5f, 134.5f, -371 },
    { 272, 134.5f, -371 },
    { -151, 110.5f, -115 },
    { 18.5f, 134.5f, -115 },
    { 190.5f, 134.5f, -115 },
    { 362, 135, -115 }
};
static HuVecF lbl_1_data_7C = { -90, 0, 0 };
static void fn_1_951C(void);
static void fn_1_9714(void);
static void fn_1_80A8(void);
static int fn_1_9A70(void);
static void fn_1_9CC8(int dir);
static void fn_1_9E88(void);
static void fn_1_942C(int mdlNo, int cameraNo);

static MD_FUNC MdFlowTbl[6] = {
    fn_1_DD8,
    fn_1_1058,
    fn_1_1448,
    fn_1_1DF0,
    fn_1_22B8,
    fn_1_2A3C
};

static MD_PROC MdProcTbl[10] = {
    fn_1_44F8,
    fn_1_461C,
    fn_1_4944,
    fn_1_4C00,
    fn_1_4DC8,
    fn_1_4F80,
    fn_1_61F8,
    fn_1_6B0C,
    fn_1_71B8,
    fn_1_78C4
};


SYS *sysP;
SYS *sys;
SYS sysWork;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

extern void ObjectSetup(void);

int _prolog(void)
{
    const VoidFunc *ctors = _ctors;
    while(*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const VoidFunc *dtors = _dtors;
    while(*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    sys = &sysWork;
    sysP = sys;
    sys->unk0 = 0;
    sys->unk4 = 0;
    sys->unk8 = 0;
    sys->flowTime = 0;
    sys->flowMode = 0;
    sys->ovlCallMode = MD_OVLCALL_GOTO;
    sys->nextDll = DLL_selmenuDLL;
    sys->exitF = FALSE;
    sys->skipWipeF = FALSE;
    sys->objman = omInitObjMan(512, 8192);
    omGameSysInit(sys->objman);
    sys->obj[MDCARD_OBJ_DEBUGFONT] = omAddObj(sys->objman, 100, 0, 0, MdObjDebugFontCreate);
    sys->obj[MDCARD_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDCARD_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDCARD_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDCARD_OBJ_PAD] = omAddObj(sys->objman, 101, 0, 0, MdObjPadMain);
    sys->obj[MDCARD_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_PAD]->data) {
        OSReport("sys->obj[MDCARD_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDCARD_OBJ_PAD]->data;
    sys->obj[MDCARD_OBJ_CAMERA] = omAddObj(sys->objman, 102, 0, 0, MdObjCameraCreate);
    sys->obj[MDCARD_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDCARD_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDCARD_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDCARD_OBJ_LIGHT] = omAddObj(sys->objman, 103, 0, 0, MdObjLightCreate);
    sys->obj[MDCARD_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDCARD_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDCARD_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->obj[MDCARD_OBJ_SHADOW] = omAddObj(sys->objman, 104, 0, 0, MdObjShadowCreate);
    sys->obj[MDCARD_OBJ_SHADOW]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSHADOW_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_SHADOW]->data) {
        OSReport("sys->obj[MDCARD_OBJ_SHADOW]->data = NULL...\n");
    }
    sys->shadow = sys->obj[MDCARD_OBJ_SHADOW]->data;
    sys->shadow->createF = FALSE;
    sys->shadow->debugFont = sys->debugFont;
    sys->obj[MDCARD_OBJ_MESS] = omAddObj(sys->objman, 105, 0, 0, MdObjMessCreate);
    sys->obj[MDCARD_OBJ_MESS]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDCARD_OBJ_MESS]->data) {
        OSReport("sys->obj[MDCARD_OBJ_MESS]->data = NULL...\n");
    }
    sys->mess = sys->obj[MDCARD_OBJ_MESS]->data;
    sys->mess->createF = FALSE;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if(!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if(!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    MdMathStdCurveInit();
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(0);
    while(1) {
        if(sys->debugFont->createF == TRUE && sys->camera->createF == TRUE && sys->light->createF == TRUE && sys->shadow->createF == TRUE && sys->mess->createF == TRUE) {
            break;
        }
        HuPrcVSleep();
    }
    sys->mainProc = HuPrcChildCreate(MdMain, 107, 0x3000, 0, sys->objman);
    sys->loadState = MDCARD_LOAD_NONE;
    sys->loadAsyncStat = 0;
    sys->loadDir = DATA_mdsel;
    sys->loadProc = HuPrcChildCreate(LoadProc, 110, 0x3000, 0, sys->objman);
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
        { "STAR", MDCAMERA_BG },
        { "STAGE", MDCAMERA_BG },
        { "BOX", MDCAMERA_BG },
        { "PIN0_MARIO", MDCAMERA_BG },
        { "PIN1_MARIO", MDCAMERA_BG },
        { "PIN2_MARIO", MDCAMERA_BG },
        { "PIN0_LUIGI", MDCAMERA_BG },
        { "PIN1_LUIGI", MDCAMERA_BG },
        { "PIN2_LUIGI", MDCAMERA_BG },
        { "PIN0_PEACH", MDCAMERA_BG },
        { "PIN1_PEACH", MDCAMERA_BG },
        { "PIN2_PEACH", MDCAMERA_BG },
        { "PIN0_YOSHI", MDCAMERA_BG },
        { "PIN1_YOSHI", MDCAMERA_BG },
        { "PIN2_YOSHI", MDCAMERA_BG },
        { "PIN0_WARIO", MDCAMERA_BG },
        { "PIN1_WARIO", MDCAMERA_BG },
        { "PIN2_WARIO", MDCAMERA_BG },
        { "PIN0_DAISY", MDCAMERA_BG },
        { "PIN1_DAISY", MDCAMERA_BG },
        { "PIN2_DAISY", MDCAMERA_BG },
        { "PIN0_WALUIGI", MDCAMERA_BG },
        { "PIN1_WALUIGI", MDCAMERA_BG },
        { "PIN2_WALUIGI", MDCAMERA_BG },
        { "MAN0", MDCAMERA_BG },
        { "MAN1", MDCAMERA_BG },
        { "MAN2", MDCAMERA_BG },
        { "MAN3", MDCAMERA_BG },
        { "COM0", MDCAMERA_BG },
        { "COM1", MDCAMERA_BG },
        { "COM2", MDCAMERA_BG },
        { "COM3", MDCAMERA_BG },
        { "FINGER", MDCAMERA_BG },
        { "CARD_ROOT", MDCAMERA_BG },
        { "CARD_ITEM", MDCAMERA_BG },
        { "CARD_EVENT", MDCAMERA_BG },
        { "CARD_KOOPA", MDCAMERA_BG },
        { "CARD_STAR", MDCAMERA_MAIN },
        { "FONTBGFILTER", MDCAMERA_BG },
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
    grpId = sprite->grpId[3];
    if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
        if(showF == FALSE) {
            if(HuPadBtn[0] & PAD_BUTTON_X) {
                if(++dispTimer >= 60) {
                    MdSpriteDispSet(sprite, 3, TRUE);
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
                        MdSpriteDispSet(sprite, 3, FALSE);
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

void MdMain(void)
{
    MdInit();
    while(!omSysExitReq && !sys->exitF) {
        MdFlowTbl[sys->flowMode]();
        fn_1_84AC();
        if(++sys->flowTime > 36000) {
            sys->flowTime = 0;
        }
        HuPrcVSleep();
    }
    MdClose();
}

static void fn_1_9A0(void)
{
    MDMESS_WORK *mess = sys->mess;
    MDCARD_SUB *sub = &sys->sub;
    while(1) {
        mess = sys->mess;
        sub = &sys->sub;
        switch(sub->mode) {
            case 0:
                break;
            
            case 1:
                sub->choice = MdMessWinChoiceGet(mess, 1);
                sub->mode = 2;
                break;
            
            case 2:
                break;
        }
        HuPrcVSleep();
    }
}

static void LoadProc(void)
{
    u32 tick;
    while(1) {
        switch(sys->loadState) {
            case MDCARD_LOAD_NONE:
                break;
            
            case MDCARD_LOAD_LOAD:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while(HuDataGetAsyncStat(sys->loadAsyncStat) == 0) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = MDCARD_LOAD_DONE;
                break;
            
            case MDCARD_LOAD_DONE:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

void MdInit(void)
{
    MDCARD_PLAYER *player;
    MDCARD_CARD *card;
    int i;
    int j;
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdModelCreate(sys->model, sys->camera);
    HuPrcVSleep();
    HuDataDirClose(DATA_mdcard);
    HuPrcVSleep();
    MdToueiMdlInit();
    sys->star.mode = 0;
    sys->star.motNext = 1;
    sys->unk5C = HuPrcChildCreate(fn_1_7DA0, 109, 0x3000, 0, sys->objman);
    for(player=&sys->player[0], i=0; i<4; i++, player++) {
        player->unk0 = 0;
    }
    sys->unk58 = HuPrcChildCreate(fn_1_9100, 108, 0x1000, 0, sys->objman);
    for(card=&sys->card[0], j=0; j<MDCARD_CARD_MAX; j++, card++) {
        card->unk0 = 0;
        card->unk4 = 0;
    }
    HuPrcVSleep();
}

void MdClose(void)
{
    if(!sys->skipWipeF) {
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        WipeWait();
    }
    fn_1_A094(13);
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

static void fn_1_DD8(void)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MDCARD_SUB *sub;
    int i;
    for(i=0; i<4; i++) {
        sys->unk3B[i] = 0;
    }
    MdSpriteDispSet(sprite, 0, FALSE);
    MdSpriteDispSet(sprite, 1, FALSE);
    MdSpriteDispSet(sprite, 3, FALSE);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAR], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_STAGE], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_ATTR_DISPOFF);
    for(i=0; i<MDMODEL_PIN_CHR_NUM; i++) {
        Hu3DModelAttrReset(model->mdlId[MDMODEL_PIN_START+i*MDMODEL_PIN_PER_CHR], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN_START+i*MDMODEL_PIN_PER_CHR+1], HU3D_ATTR_DISPOFF);
        Hu3DModelAttrSet(model->mdlId[MDMODEL_PIN_START+i*MDMODEL_PIN_PER_CHR+2], HU3D_ATTR_DISPOFF);
    }
    for(i=0; i<MDMODEL_MAN_NUM+MDMODEL_COM_NUM; i++) {
        Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
    }
    Hu3DModelAttrSet(model->mdlId[MDMODEL_FINGER], HU3D_ATTR_DISPOFF);
    for(i=0; i<MDMODEL_CARD_NUM; i++) {
        Hu3DModelAttrSet(model->mdlId[MDMODEL_CARD_START+i], HU3D_ATTR_DISPOFF);
    }
    fn_1_98C8();
    MdProcTbl[0](0);
    sub = &sys->sub;
    sub->mode = 0;
    sys->unk1E = 0;
    sys->unk1F = 3;
    WipeColorSet(255, 255, 255);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
    fn_1_A094(0);
    WipeWait();
    sys->unk0 = 0;
    sys->unk4 = 0;
    sys->flowMode = 1;
}

// NONMATCHING: only the callee-saved register choice for stat/mess is swapped (88-98%)
static void fn_1_1058(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    int stat;

    switch(sys->unk0) {
        case 0:
            MdProcTbl[0](0);
            sys->unk0 = 6;
            break;
        
        case 6:
            stat = MdProcTbl[1](0);
            if(stat == TRUE) {
                MdProcTbl[0](0);
                sys->unk0 = 8;
            }
            break;
        
        case 8:
            MdMessWinOpen(mess, 2, 80, 376, 416, 64, 1, 0);
            MdMessWinMesSet(mess, 2, MDCARD_MESS(0));
            fn_1_A094(11);
            sys->star.motNext = 2;
            sys->unk0 = 1;
            break;
        
        case 1:
            stat = MdMessWinCheck(mess, 2);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(1));
                sys->unk0 = 2;
            }
            break;
        
        case 2:
            stat = MdMessWinChoiceGet(mess, 2);
            if(stat == -1) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(2));
                sys->unk0 = 3;
            } else if(stat == 0) {
                MdMessWinKill(mess, 2);
                sys->unk0 = 0;
                sys->flowMode = 2;
            } else if(stat == 1) {
                sys->unk0 = 0;
                sys->flowMode = 3;
            }
            break;
        
        case 3:
            stat = MdMessWinChoiceGet(mess, 2);
            if(stat == -1 || stat == 1) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(1));
                sys->unk0 = 2;
            } else if(stat == 0) {
                fn_1_A094(1);
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                sys->loadState = MDCARD_LOAD_LOAD;
                sys->loadDir = DATA_mdomake;
                sys->unk0 = 4;
            }
            break;
        
        case 4:
            stat = WipeCheckEnd();
            if(stat == 0) {
                sys->unk0 = 5;
            }
            break;
        
        case 5:
            if(sys->loadState == MDCARD_LOAD_DONE) {
                sys->ovlCallMode = MD_OVLCALL_RETURN;
                sys->nextDll = DLL_mdomakedll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;
    }
}

static void fn_1_1448(void)
{
    MDMODEL_WORK *model = sys->model;
    int stat;
    int i;
    MDMESS_WORK *mess = sys->mess;

    if(HuPadBtnDown[0] & PAD_BUTTON_B) {
        if(sys->unk0 != 0 || sys->unk0 != 22) {
            sys->unk0 = 22;
        }
    }
    switch(sys->unk0) {
        case 0:
            MdProcTbl[0](0);
            MdMessWinOpen(mess, 1, 64, 160, 448, 96, 1, 64);
            MdMessWinMesSet(mess, 1, MDCARD_TUT(0));
            sys->unk0 = 1;
            break;

        case 1:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(1));
                sys->unk0 = 2;
            }
            break;

        case 2:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(2));
                sys->unk0 = 3;
            }
            break;

        case 3:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                sys->unk0 = 4;
            }
            break;

        case 4:
            stat = MdProcTbl[2](33);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(3));
                sys->unk0 = 5;
            }
            break;

        case 5:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                sys->unk0 = 6;
            }
            break;

        case 6:
            stat = MdProcTbl[4](33);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 7;
            }
            break;

        case 7:
            stat = MdProcTbl[2](34);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(4));
                sys->unk0 = 8;
            }
            break;

        case 8:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                sys->unk0 = 9;
            }
            break;

        case 9:
            stat = MdProcTbl[4](34);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 10;
            }
            break;

        case 10:
            stat = MdProcTbl[2](35);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(5));
                sys->unk0 = 11;
            }
            break;

        case 11:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                sys->unk0 = 12;
            }
            break;

        case 12:
            stat = MdProcTbl[4](35);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 13;
            }
            break;

        case 13:
            stat = MdProcTbl[2](36);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(9));
                sys->unk0 = 14;
            }
            break;

        case 14:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                sys->unk0 = 15;
            }
            break;

        case 15:
            stat = MdProcTbl[3](36);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(10));
                sys->unk0 = 16;
            }
            break;

        case 16:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                sys->unk0 = 17;
            }
            break;

        case 17:
            stat = MdProcTbl[4](36);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 18;
            }
            break;

        case 18:
            stat = MdProcTbl[2](37);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(7));
                sys->unk0 = 19;
            }
            break;

        case 19:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinHomeClear(mess, 1);
                sys->unk0 = 20;
            }
            break;

        case 20:
            stat = MdProcTbl[4](37);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 1);
                MdMessWinMesSet(mess, 1, MDCARD_TUT(8));
                sys->unk0 = 21;
            }
            break;

        case 21:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                MdMessWinKill(mess, 1);
                MdMessWinOpen(mess, 2, 80, 376, 416, 64, 1, 0);
                sys->unk0 = 0;
                sys->flowMode = 3;
            }
            break;

        case 22:
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
            WipeWait();
            for(i=0; i<5; i++) {
                Hu3DModelAttrSet(model->mdlId[MDMODEL_CARD_START+i], HU3D_ATTR_DISPOFF);
            }
            MdMessWinClose(mess, 1);
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            WipeWait();
            MdMessWinOpen(mess, 2, 80, 376, 416, 64, 1, 0);
            MdMessWinMesSet(mess, 2, MDCARD_MESS(1));
            sys->unk0 = 2;
            sys->flowMode = 1;
            break;
    }
}

static void fn_1_1DF0(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MDCARD_SUB *sub = &sys->sub;
    int stat;

    switch(sys->unk0) {
        case 0:
            sys->unk1E = 0;
            MdProcTbl[0](0);
            MdMessWinHomeClear(mess, 2);
            MdMessWinMesSet(mess, 2, MDCARD_MESS(3));
            fn_1_A094(12);
            Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_REV);
            Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_PAUSE);
            Hu3DMotionSpeedSet(model->mdlId[MDMODEL_BOX], 1.0f);
            fn_1_A094(9);
            sys->unk0 = 1;
            break;

        case 1:
            stat = MdMessWinCheck(mess, 2);
            if(stat != 0) {
                MdMessWinOpen(mess, 1, 64, 48, 480, 176, 1, 64);
                sys->unk0 = 2;
            }
            break;

        case 2:
            MdProcTbl[0](0);
            MdMessHelpWinCreate(mess, 0, MESSNUM(2, 4), 0, 340, 512, 32, 0, 0);
            MdMessWinAttrSet(mess, 1, HUWIN_ATTR_ALIGN_CENTER);
            MdMessWinMesSet(mess, 1, MDCARD_MESS(4));
            MdMessWinChoiceNowSet(mess, 1, 0);
            lbl_1_bss_1FC = 0;
            MdMessWinHomeClear(mess, 2);
            MdMessWinMesSet(mess, 2, MDCARD_MESS(5));
            sys->subProc = HuPrcChildCreate(fn_1_9A0, 106, 0x1000, 0, sys->objman);
            sub->mode = 1;
            sys->unk0 = 3;
            break;

        case 3:
            lbl_1_bss_1F8 = MdMessWinChoiceNowGet(mess, 1);
            if(lbl_1_bss_1FC != lbl_1_bss_1F8 && lbl_1_bss_1F8 >= 0 && lbl_1_bss_1F8 <= 3) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(5)+lbl_1_bss_1F8);
            }
            lbl_1_bss_1FC = lbl_1_bss_1F8;
            if(sub->mode == 2) {
                HuPrcKill(sys->subProc);
                sys->unk0 = 4;
            }
            break;

        case 4:
            stat = MdMessWinCheck(mess, 1);
            if(stat != 0) {
                if(sub->choice == -1) {
                    MdMessWinClose(mess, 0);
                    MdMessWinAttrReset(mess, 1, HUWIN_ATTR_ALIGN_CENTER);
                    MdMessWinKill(mess, 1);
                    MdMessWinHomeClear(mess, 2);
                    MdMessWinMesSet(mess, 2, MDCARD_MESS(1));
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_REV);
                    Hu3DMotionSpeedSet(model->mdlId[MDMODEL_BOX], 2.0f);
                    fn_1_A094(10);
                    sys->unk0 = 2;
                    sys->flowMode = 1;
                } else {
                    sys->unk1E = sub->choice;
                    sys->unk0 = 0;
                    sys->flowMode = 4;
                }
            }
            break;
    }
}

static void fn_1_22B8(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MDCARD_SUB *sub = &sys->sub;
    int stat;

    switch(sys->unk0) {
        case 0:
            MdProcTbl[0](0);
            fn_1_951C();
            sys->unk20 = sys->unk1F;
            MdMessWinHomeClear(mess, 1);
            MdMessWinMesSet(mess, 1, MDCARD_MESS(9));
            sys->unk0 = 1;
            break;

        case 1:
            stat = MdProcTbl[5](0);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(13)-(s8)sys->unk1F);
                if(sys->unk21 == 1) {
                    sys->unk0 = 3;
                } else {
                    sys->unk0 = 2;
                }
            }
            break;

        case 2:
            stat = MdProcTbl[6](0);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 3;
            }
            break;

        case 3:
            if((sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) && sys->unk21 > 1) {
                sys->unk20 = sys->unk1F;
                if((s8)--sys->unk1F == -1) {
                    sys->unk1F = (s8)(sys->unk21-1);
                }
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(13)-(s8)sys->unk1F);
                fn_1_A094(2);
                sys->unk0 = 6;
            } else if((sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) && sys->unk21 > 1) {
                sys->unk20 = sys->unk1F;
                sys->unk1F = (s8)(++sys->unk1F % sys->unk21);
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(13)-(s8)sys->unk1F);
                fn_1_A094(2);
                sys->unk0 = 7;
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_A094(5);
                if(sys->unk21 == 1) {
                    sys->unk0 = 5;
                } else {
                    sys->unk0 = 4;
                }
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_9714();
                fn_1_A094(3);
                if(sys->unk21 == 1) {
                    sys->unk0 = 9;
                } else {
                    sys->unk0 = 8;
                }
            }
            break;

        case 4:
            stat = MdProcTbl[6](1);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 5;
            }
            break;

        case 5:
            stat = MdProcTbl[5](1);
            if(stat == 1) {
                MdProcTbl[0](0);
                MdMessWinAttrSet(mess, 1, HUWIN_ATTR_ALIGN_CENTER);
                MdMessWinMesSet(mess, 1, MDCARD_MESS(4));
                MdMessWinChoiceNowSet(mess, 1, 0);
                lbl_1_bss_1FC = 0;
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(5));
                sys->subProc = HuPrcChildCreate(fn_1_9A0, 106, 0x1000, 0, sys->objman);
                sub->mode = 1;
                sys->unk0 = 3;
                sys->flowMode = 3;
            }
            break;

        case 6:
        case 7:
            stat = MdProcTbl[5](sys->unk0-4);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 3;
            }
            break;

        case 8:
            stat = MdProcTbl[6](1);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 9;
            }
            break;

        case 9:
            stat = MdProcTbl[7](0);
            if(stat == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 0;
                sys->flowMode = 5;
            }
            break;
    }
}

// VARS OK: `x*3+i+3` / `x*3+i+23` are added in a different order (original (x*3+i)+c, ours (x*3+c)+i) into the same variables; same values
static void fn_1_2A3C(void)
{
    int i;
    MDMODEL_WORK *model = sys->model;
    MDCARD_CARD *card;
    MDMESS_WORK *mess = sys->mess;
    int stat;
    int mdl;
    MDCARD_PLAYER *player;
    int j;
    int mot;
    MDCARD_STAR *star = &sys->star;
    MDSPRITE_WORK *sprite = sys->sprite;

    switch(sys->unk0) {
        case 0:
            sys->unk3A = 0;
            sys->unk32[sys->unk3A] = 0;
            sys->unk36[sys->unk3A] = 0;
            MdProcTbl[0](0);
            MdMessWinHomeClear(mess, 2);
            MdMessWinInsertMesSet(mess, 2, MDCARD_MESS(14), MDCARD_MESS(28)+sys->unk2E[sys->unk3A]);
            sys->unk0 = 1;
            break;

        case 1:
            if(MdProcTbl[8](0) == 1) {
                MdProcTbl[0](0);
                fn_1_80A8();
                sys->unk0 = 2;
            }
            break;

        case 2:
            if(MdProcTbl[9](0) == 1) {
                MdProcTbl[0](0);
                lbl_1_bss_0 = 1;
                card = &sys->card[sys->unk32[sys->unk3A]];
                card->unk0 = 1;
                sys->unk0 = 3;
            }
            break;

        case 3:
            stat = fn_1_9A70();
            if(stat == 0 || stat == 1) {
                card = &sys->card[sys->unk36[sys->unk3A]];
                card->unk0 = 4;
                fn_1_9CC8(stat);
                sys->unk36[sys->unk3A] = sys->unk32[sys->unk3A];
                card = &sys->card[sys->unk32[sys->unk3A]];
                card->unk0 = 1;
                fn_1_A094(2);
                MdProcTbl[9](2);
            } else if(stat == 2) {
                fn_1_A094(5);
                if(sys->unk3A == 0) {
                    card = &sys->card[sys->unk32[sys->unk3A]];
                    card->unk0 = 4;
                    sys->unk0 = 4;
                } else {
                    card = &sys->card[sys->unk32[sys->unk3A]];
                    card->unk0 = 4;
                    for(i=0; i<3; i++) {
                        Hu3DMotionShiftSet(model->mdlId[MDMODEL_PIN_START+sys->unk32[sys->unk3A-1]*3+i], model->motId[MDMODEL_MOT_PIN_B_START+sys->unk32[sys->unk3A-1]*3+i], 0, 56, 0);
                    }
                    player = &sys->player[sys->unk3A-1];
                    player->unk0 = 4;
                    sys->unk0 = 8;
                }
            } else if(stat == 3) {
                sys->unk3B[sys->unk3A] = (s8)(stat-3);
                card = &sys->card[sys->unk32[sys->unk3A]];
                card->unk0 = 7;
                card->unk4 = sys->unk3B[sys->unk3A];
                if(sys->unk3A < 3) {
                    fn_1_A094(4);
                } else {
                    fn_1_A094(3);
                }
                for(i=0; i<3; i++) {
                    mdl = sys->unk32[sys->unk3A]*3+i+3;
                    mot = sys->unk32[sys->unk3A]*3+i+MDMODEL_MOT_PIN_B_START;
                    Hu3DMotionSet(model->mdlId[mdl], model->motId[mot]);
                    Hu3DMotionTimeSet(model->mdlId[mdl], 0);
                    Hu3DModelAttrReset(model->mdlId[mdl], HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrSet(model->mdlId[mdl], HU3D_MOTATTR_PAUSE);
                    if(i == sys->unk3B[sys->unk3A]) {
                        Hu3DModelAttrReset(model->mdlId[mdl], HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrSet(model->mdlId[mdl], HU3D_ATTR_DISPOFF);
                    }
                }
                sys->unk0 = 7;
            }
            break;

        case 4:
            if(MdProcTbl[9](1) == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 5;
            }
            break;

        case 5:
            if(MdProcTbl[8](1) == 1) {
                MdProcTbl[0](0);
                sys->unk0 = 6;
            }
            break;

        case 6:
            if(MdProcTbl[7](1) == 1) {
                MdProcTbl[0](0);
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(13)-(s8)sys->unk1F);
                if(sys->unk21 == 1) {
                    sys->unk0 = 3;
                } else {
                    sys->unk0 = 2;
                }
                sys->flowMode = 4;
            }
            break;

        case 7:
            MdProcTbl[9](1);
            card = &sys->card[sys->unk32[sys->unk3A]];
            if(card->unk0 == 9) {
                MdProcTbl[0](0);
                for(i=0; i<3; i++) {
                    mdl = sys->unk32[sys->unk3A]*3+i+3;
                    mot = sys->unk32[sys->unk3A]*3+i+MDMODEL_MOT_PIN_A_START;
                    Hu3DMotionSet(model->mdlId[mdl], model->motId[mot]);
                    Hu3DMotionTimeSet(model->mdlId[mdl], 0);
                    Hu3DModelAttrReset(model->mdlId[mdl], HU3D_MOTATTR_PAUSE);
                    Hu3DModelAttrSet(model->mdlId[mdl], HU3D_MOTATTR_LOOP);
                }
                player = &sys->player[sys->unk3A];
                player->unk0 = 1;
                sys->unk3A++;
                if(sys->unk3A >= 4) {
                    if(sys->unk2E[3] == -1) {
                        MdMessWinOpen(mess, 2, 80, 376, 416, 64, 1, 0);
                        MdMessWinMesSet(mess, 2, MDCARD_MESS(15));
                        sys->star.motNext = 2;
                    } else {
                        MdMessWinClose(mess, 0);
                        MdMessWinHomeClear(mess, 2);
                        MdMessWinMesSet(mess, 2, MDCARD_MESS(15));
                    }
                    sys->unk0 = 10;
                } else {
                    sys->unk32[sys->unk3A] = sys->unk32[sys->unk3A-1];
                    fn_1_9CC8(1);
                    sys->unk36[sys->unk3A] = sys->unk32[sys->unk3A];
                    if(sys->unk2E[sys->unk3A] != -1) {
                        MdMessWinHomeClear(mess, 2);
                        MdMessWinInsertMesSet(mess, 2, MDCARD_MESS(14), MDCARD_MESS(28)+sys->unk2E[sys->unk3A]);
                    } else if(sys->unk2E[sys->unk3A-1] != -1) {
                        MdMessWinClose(mess, 0);
                        MdMessWinKill(mess, 2);
                        sys->star.motNext = 3;
                    }
                    sys->unk0 = 2;
                }
            }
            break;

        case 8:
            MdProcTbl[9](1);
            card = &sys->card[sys->unk32[sys->unk3A]];
            if(card->unk0 == 6) {
                MdProcTbl[0](0);
                sys->unk3A--;
                card = &sys->card[sys->unk32[sys->unk3A]];
                card->unk0 = 10;
                if(sys->unk2E[sys->unk3A] != -1 && sys->unk2E[sys->unk3A+1] == -1) {
                    MdMessHelpWinCreate(mess, 0, MESSNUM(2, 4), 0, 340, 512, 32, 0, 0);
                    MdMessWinOpen(mess, 2, 80, 376, 416, 64, 1, 0);
                    MdMessWinInsertMesSet(mess, 2, MDCARD_MESS(14), MDCARD_MESS(28)+sys->unk2E[sys->unk3A]);
                } else if(sys->unk2E[sys->unk3A] != -1) {
                    MdMessWinHomeClear(mess, 2);
                    MdMessWinInsertMesSet(mess, 2, MDCARD_MESS(14), MDCARD_MESS(28)+sys->unk2E[sys->unk3A]);
                }
                sys->unk0 = 9;
            }
            break;

        case 9:
            MdProcTbl[9](0);
            card = &sys->card[sys->unk32[sys->unk3A]];
            if(card->unk0 == 12) {
                MdProcTbl[0](0);
                sys->unk3B[sys->unk3A] = 0;
                for(i=0; i<3; i++) {
                    mdl = sys->unk32[sys->unk3A]*3+i+3;
                    mot = sys->unk32[sys->unk3A]*3+i+MDMODEL_MOT_PIN_B_START;
                    if(i == sys->unk3B[sys->unk3A]) {
                        Hu3DModelAttrReset(model->mdlId[mdl], HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrSet(model->mdlId[mdl], HU3D_ATTR_DISPOFF);
                    }
                }
                sys->unk0 = 3;
            }
            break;

        case 10:
            stat = MdMessWinChoiceGet(mess, 2);
            if(stat == -1 || stat == 1) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(16));
                sys->unk0 = 11;
            } else if(stat == 0) {
                for(i=0; i<4; i++) {
                    Hu3DModelLayerSet(model->mdlId[sys->unk32[i]*3+sys->unk3B[i]+3], 2);
                }
                MdMessWinKill(mess, 2);
                sys->star.motNext = 3;
                Hu3DModelAttrReset(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_PAUSE);
                Hu3DModelAttrSet(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_REV);
                Hu3DMotionSpeedSet(model->mdlId[MDMODEL_BOX], 4);
                fn_1_A094(10);
                fn_1_9E88();
                sys->loadState = MDCARD_LOAD_LOAD;
                sys->loadDir = DATA_card;
                sys->unk0 = 16;
            }
            break;

        case 11:
            stat = MdMessWinChoiceGet(mess, 2);
            if(stat == -1 || stat == 1) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(2));
                sys->unk0 = 12;
            } else if(stat == 0) {
                sys->unk0 = 13;
            }
            break;

        case 12:
            stat = MdMessWinChoiceGet(mess, 2);
            if(stat == -1 || stat == 1) {
                MdMessWinHomeClear(mess, 2);
                MdMessWinMesSet(mess, 2, MDCARD_MESS(15));
                sys->unk0 = 10;
            } else if(stat == 0) {
                fn_1_A094(1);
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
                sys->loadState = MDCARD_LOAD_LOAD;
                sys->loadDir = DATA_mdomake;
                sys->unk0 = 14;
            }
            break;

        case 13:
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 30);
            WipeWait();
            MdMessWinHomeClear(mess, 2);
            model->posP[MDMODEL_BOX]->x = 0;
            model->posP[MDMODEL_BOX]->y = 0;
            model->posP[MDMODEL_BOX]->z = 0;
            model->rotP[MDMODEL_BOX]->x = 0;
            model->rotP[MDMODEL_BOX]->y = 0;
            model->rotP[MDMODEL_BOX]->z = 0;
            Hu3DMotionTimeSet(model->mdlId[MDMODEL_BOX], 0);
            Hu3DModelAttrSet(model->mdlId[MDMODEL_BOX], HU3D_MOTATTR_PAUSE);
            for(card=&sys->card[0], i=0; i<7; i++, card++) {
                card->unk0 = 0;
            }
            fn_1_98C8();
            for(i=0; i<4; i++) {
                sys->unk3B[i] = 0;
            }
            for(i=0; i<7; i++) {
                for(j=0; j<3; j++) {
                    if(j == 0) {
                        Hu3DModelAttrReset(model->mdlId[i*3+j+3], HU3D_ATTR_DISPOFF);
                    } else {
                        Hu3DModelAttrSet(model->mdlId[i*3+j+3], HU3D_ATTR_DISPOFF);
                    }
                    Hu3DMotionSet(model->mdlId[i*3+j+3], model->motId[MDMODEL_MOT_PIN_B_START+i*3+j]);
                    Hu3DMotionTimeSet(model->mdlId[i*3+j+3], 0);
                    Hu3DModelAttrSet(model->mdlId[i*3+j+3], HU3D_MOTATTR_PAUSE);
                }
            }
            MdSpriteDispSet(sprite, 2, FALSE);
            for(player=&sys->player[0], i=0; i<4; i++, player++) {
                player->unk0 = 0;
            }
            WipeColorSet(0, 0, 0);
            WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
            WipeWait();
            sys->unk0 = 0;
            sys->flowMode = 3;
            break;

        case 14:
            stat = WipeCheckEnd();
            if(stat == 0) {
                sys->unk0 = 15;
            }
            break;

        case 15:
            if(sys->loadState == MDCARD_LOAD_DONE) {
                sys->ovlCallMode = MD_OVLCALL_RETURN;
                sys->nextDll = DLL_mdomakedll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;

        case 16:
            if(Hu3DMotionEndCheck(model->mdlId[MDMODEL_BOX]) == 1) {
                for(i=0; i<7; i++) {
                    if(i != sys->unk32[0] && i != sys->unk32[1] && i != sys->unk32[2] && i != sys->unk32[3]) {
                        Hu3DModelAttrSet(model->mdlId[i*3+3], HU3D_ATTR_DISPOFF);
                    }
                }
                sys->unk0 = 17;
            }
            break;

        case 17:
            if(MdProcTbl[8](1) == 1) {
                MdProcTbl[0](0);
                star->mode = 1;
                for(player=&sys->player[0], i=0; i<4; i++, player++) {
                    player->unk0 = 4;
                }
                sys->unk0 = 18;
            }
            break;

        case 18:
            if(MdProcTbl[8](2) == 1) {
                MdProcTbl[0](0);
                for(i=0; i<4; i++) {
                    card = &sys->card[sys->unk32[i]];
                    card->unk0 = 13;
                }
                fn_1_A094(1);
                WipeColorSet(255, 255, 255);
                WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
                sys->unk0 = 19;
            }
            break;

        case 19:
            stat = WipeCheckEnd();
            if(stat == 0) {
                sys->unk0 = 20;
            }
            break;

        case 20:
            if(sys->loadState == MDCARD_LOAD_DONE) {
                sys->ovlCallMode = MD_OVLCALL_GOTO;
                sys->nextDll = DLL_carddll;
                sys->skipWipeF = TRUE;
                sys->exitF = TRUE;
            }
            break;
    }
}

static BOOL fn_1_44F8(int param)
{
    sys->procInit = 0;
    sys->unk3A0 = 0;
    sys->unk3A4 = 0;
    sys->oscTime[0] = 0;
    sys->oscTime[1] = 0;
    sys->oscTime[2] = 0;
    sys->oscTime[3] = 0;
    sys->oscT[0] = 0;
    sys->oscT[1] = 0;
    sys->oscT[2] = 0;
    sys->oscT[3] = 0;
    return FALSE;
}

static BOOL fn_1_461C(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDCAMERA *cam = &camera->camera[MDCAMERA_BG];

    if(sys->procInit == 0) {
        lbl_1_bss_1C8.center0 = cam->center;
        lbl_1_bss_1C8.hvr0.x = cam->hvr.x;
        lbl_1_bss_1C8.hvr0.y = cam->hvr.y;
        lbl_1_bss_1C8.hvr0.z = cam->hvr.z;
        lbl_1_bss_1C8.center1.x = 0;
        lbl_1_bss_1C8.center1.y = 470;
        lbl_1_bss_1C8.center1.z = 0;
        lbl_1_bss_1C8.hvr1.x = 50;
        lbl_1_bss_1C8.hvr1.y = 15;
        lbl_1_bss_1C8.hvr1.z = 4000;
        sys->procInit = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 240);
    MdMathOscillate(MDMATH_OSC_180, &sys->oscTime[1], &sys->oscT[1], 240);
    MdMathLerp(&cam->center.x, lbl_1_bss_1C8.center0.x, lbl_1_bss_1C8.center1.x, sys->oscT[0]);
    MdMathLerp(&cam->center.y, lbl_1_bss_1C8.center0.y, lbl_1_bss_1C8.center1.y, sys->oscT[0]);
    MdMathLerp(&cam->center.z, lbl_1_bss_1C8.center0.z, lbl_1_bss_1C8.center1.z, sys->oscT[0]);
    MdMathLerp(&cam->hvr.x, lbl_1_bss_1C8.hvr0.x, lbl_1_bss_1C8.hvr1.x, sys->oscT[0]);
    MdMathLerp(&cam->hvr.y, lbl_1_bss_1C8.hvr0.y, lbl_1_bss_1C8.hvr1.y, sys->oscT[0]);
    MdMathLerpOfs(&cam->hvr.z, lbl_1_bss_1C8.hvr0.z, lbl_1_bss_1C8.hvr1.z, sys->oscT[0], 0.5f*sys->oscT[1]);
    if(sys->oscTime[0] >= 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static HuVecF lbl_1_data_318[2] = { { 288, 100, 3000 }, { 0, 0, 0 } };

static BOOL fn_1_4944(int param)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    HuVecF *posP = model->posP[param];
    HuVecF *rotP = model->rotP[param];
    HuVecF *scaleP = model->scaleP[param];
    int i;

    if(sys->procInit == 0) {
        lbl_1_data_318[1] = lbl_1_data_318[0];
#ifdef TARGET_PC
        lbl_1_data_318[1].x = PortWsGetMode() != 0 ? -128-100 : -128;   /* outside the 16:9 picture too */
#else
        lbl_1_data_318[1].x = -128;
#endif
        for(i=0; i<2; i++) {
            Hu3D2Dto3D(&lbl_1_data_318[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_1B0[i]);
        }
        posP->x = lbl_1_bss_1B0[1].x;
        posP->y = lbl_1_bss_1B0[1].y;
        posP->z = lbl_1_bss_1B0[1].z;
        rotP->x = 90;
        rotP->y = 180;
        rotP->z = 0;
        scaleP->x = 1;
        scaleP->y = 1;
        scaleP->z = 1;
        Hu3DModelAttrReset(model->mdlId[param], HU3D_ATTR_DISPOFF);
        fn_1_A094(6);
        sys->procInit = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 30);
    MdMathLerp(&posP->x, lbl_1_bss_1B0[1].x, lbl_1_bss_1B0[0].x, sys->oscT[0]);
    MdMathLerp(&posP->y, lbl_1_bss_1B0[1].y, lbl_1_bss_1B0[0].y, sys->oscT[0]);
    MdMathLerp(&posP->z, lbl_1_bss_1B0[1].z, lbl_1_bss_1B0[0].z, sys->oscT[0]);
    if(sys->oscTime[0] >= 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_4C00(int param)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    HuVecF *posP = model->posP[param];
    HuVecF *rotP = model->rotP[param];
    HuVecF *scaleP = model->scaleP[param];

    if(sys->procInit == 0) {
        lbl_1_bss_1AC = rotP->y;
        fn_1_A094(8);
        sys->procInit = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 30);
    MdMathOscillate(MDMATH_OSC_180, &sys->oscTime[1], &sys->oscT[1], 30);
    MdMathLerpOfs(&rotP->y, lbl_1_bss_1AC, 180+lbl_1_bss_1AC, sys->oscT[0], 0.2f*sys->oscT[1]);
    if(sys->oscTime[0] >= 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_4DC8(int param)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    HuVecF *posP = model->posP[param];
    HuVecF *rotP = model->rotP[param];
    HuVecF *scaleP = model->scaleP[param];

    if(sys->procInit == 0) {
        lbl_1_bss_1A8 = rotP->z;
        fn_1_A094(7);
        sys->procInit = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 30);
    MdMathLerp(&rotP->z, lbl_1_bss_1A8, lbl_1_bss_1A8-512, sys->oscT[0]);
    MdMathLerpScale(scaleP, 1, 0, sys->oscT[0]);
    if(sys->oscTime[0] >= 1) {
        Hu3DModelAttrSet(model->mdlId[param], HU3D_ATTR_DISPOFF);
        return TRUE;
    } else {
        return FALSE;
    }
}

static HuVecF lbl_1_data_330 = { 0, 0, 0 };
static HuVecF lbl_1_data_33C[4] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 }
};
static HuVecF lbl_1_data_36C[2] = {
    { 64, 308, 1280 },
    { 64, -128, 1280 }
};
static HuVecF lbl_1_data_384[4] = {
    { -300, 2200, -100 },
    { -100, 2200, -100 },
    { 100, 2200, -100 },
    { 300, 2200, -100 }
};

static BOOL fn_1_4F80(int param)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    HuVecF *posP[4][2];
    HuVecF *rotP[4][2];
    HuVecF *scaleP[4][2];
    int i;

    if(lbl_1_bss_1 == 0) {
        lbl_1_data_330.x = 288;
        lbl_1_data_330.y = 64+(176*lbl_1_data_0[0]);
        lbl_1_data_330.z = lbl_1_data_0[1];
        for(i=0; i<4; i++) {
            lbl_1_data_33C[i].x = (288-(3*lbl_1_data_0[2]/2))+(i*lbl_1_data_0[2]);
            lbl_1_data_33C[i].y = lbl_1_data_330.y;
            lbl_1_data_33C[i].z = lbl_1_data_0[3];
        }
        lbl_1_bss_1 = 1;
    }
    for(i=0; i<4; i++) {
        posP[i][0] = model->posP[MDMODEL_MAN_START+i];
        posP[i][1] = model->posP[MDMODEL_COM_START+i];
        rotP[i][0] = model->rotP[MDMODEL_MAN_START+i];
        rotP[i][1] = model->rotP[MDMODEL_COM_START+i];
        scaleP[i][0] = model->scaleP[MDMODEL_MAN_START+i];
        scaleP[i][1] = model->scaleP[MDMODEL_COM_START+i];
    }
    if(sys->procInit == 0) {
        for(i=0; i<4; i++) {
            if(i < (s8)sys->unk1F+1) {
                lbl_1_bss_164[i].cur = 0;
            } else {
                lbl_1_bss_164[i].cur = 1;
            }
            if(i < (s8)sys->unk20+1) {
                lbl_1_bss_164[i].prev = 0;
            } else {
                lbl_1_bss_164[i].prev = 1;
            }
        }
        if(param == 0) {
            Hu3D2Dto3D(&lbl_1_data_330, camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_19C);
            for(i=0; i<4; i++) {
                Hu3D2Dto3D(&lbl_1_data_33C[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_16C[i]);
            }
            for(i=0; i<4; i++) {
                posP[i][lbl_1_bss_164[i].cur]->x = lbl_1_bss_19C.x;
                posP[i][lbl_1_bss_164[i].cur]->y = lbl_1_bss_19C.y;
                posP[i][lbl_1_bss_164[i].cur]->z = lbl_1_bss_19C.z;
                rotP[i][lbl_1_bss_164[i].cur]->x = 0;
                rotP[i][lbl_1_bss_164[i].cur]->y = 0;
                rotP[i][lbl_1_bss_164[i].cur]->z = 0;
                scaleP[i][lbl_1_bss_164[i].cur]->x = 0;
                scaleP[i][lbl_1_bss_164[i].cur]->y = 0;
                scaleP[i][lbl_1_bss_164[i].cur]->z = 0;
                if(lbl_1_bss_164[i].cur == 0) {
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_COM_START+i], HU3D_ATTR_DISPOFF);
                } else if(lbl_1_bss_164[i].cur == 1) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_COM_START+i], HU3D_ATTR_DISPOFF);
                }
            }
        } else if(param == 1) {
        } else if(param == 2 || param == 3) {
            for(i=0; i<4; i++) {
                if(lbl_1_bss_164[i].cur != lbl_1_bss_164[i].prev) {
                    posP[i][lbl_1_bss_164[i].prev]->x = lbl_1_bss_19C.x;
                    posP[i][lbl_1_bss_164[i].prev]->y = lbl_1_bss_19C.y;
                    posP[i][lbl_1_bss_164[i].prev]->z = lbl_1_bss_19C.z;
                    rotP[i][lbl_1_bss_164[i].prev]->x = 0;
                    rotP[i][lbl_1_bss_164[i].prev]->y = 0;
                    rotP[i][lbl_1_bss_164[i].prev]->z = 0;
                    scaleP[i][lbl_1_bss_164[i].prev]->x = 0;
                    scaleP[i][lbl_1_bss_164[i].prev]->y = 0;
                    scaleP[i][lbl_1_bss_164[i].prev]->z = 0;
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_MAN_START+i+lbl_1_bss_164[i].cur*4], HU3D_ATTR_DISPOFF);
                }
            }
            lbl_1_bss_160 = 200;
            lbl_1_bss_15C = 90;
            for(i=0; i<4; i++) {
                lbl_1_bss_12C[i] = lbl_1_bss_16C[i];
                lbl_1_bss_12C[i].z -= lbl_1_bss_160;
            }
        }
        sys->procInit = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 30);
        for(i=0; i<4; i++) {
            MdMathLerp(&posP[i][lbl_1_bss_164[i].cur]->x, lbl_1_bss_19C.x, lbl_1_bss_16C[i].x, sys->oscT[0]);
            MdMathLerp(&posP[i][lbl_1_bss_164[i].cur]->y, lbl_1_bss_19C.y, lbl_1_bss_16C[i].y, sys->oscT[0]);
            MdMathLerp(&posP[i][lbl_1_bss_164[i].cur]->z, lbl_1_bss_19C.z, lbl_1_bss_16C[i].z, sys->oscT[0]);
            MdMathLerpScale(scaleP[i][lbl_1_bss_164[i].cur], 0, 1, sys->oscT[0]);
        }
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->oscTime[0], &sys->oscT[0], 15);
        for(i=0; i<4; i++) {
            MdMathLerpScale(scaleP[i][lbl_1_bss_164[i].cur], 1, 0, sys->oscT[0]);
        }
    } else if(param == 2 || param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->oscTime[0], &sys->oscT[0], 20);
        if(param == 2) {
            MdMathLerp(&lbl_1_bss_15C, 90, 270, sys->oscT[0]);
        } else if(param == 3) {
            MdMathLerp(&lbl_1_bss_15C, -90, 90, sys->oscT[0]);
        }
        for(i=0; i<4; i++) {
            if(lbl_1_bss_164[i].cur != lbl_1_bss_164[i].prev) {
                MdMathLerpScale(scaleP[i][lbl_1_bss_164[i].prev], 1, 0, sys->oscT[0]);
                posP[i][lbl_1_bss_164[i].prev]->x = lbl_1_bss_12C[i].x+(lbl_1_bss_160*cos(M_PI*lbl_1_bss_15C/180.0));
                posP[i][lbl_1_bss_164[i].prev]->y = lbl_1_bss_12C[i].y;
                posP[i][lbl_1_bss_164[i].prev]->z = lbl_1_bss_12C[i].z+(lbl_1_bss_160*sin(M_PI*lbl_1_bss_15C/180.0));
                MdMathLerpScale(scaleP[i][lbl_1_bss_164[i].cur], 0, 1, sys->oscT[0]);
                posP[i][lbl_1_bss_164[i].cur]->x = lbl_1_bss_12C[i].x+(lbl_1_bss_160*cos(M_PI*(180.0f+lbl_1_bss_15C)/180.0));
                posP[i][lbl_1_bss_164[i].cur]->y = lbl_1_bss_12C[i].y;
                posP[i][lbl_1_bss_164[i].cur]->z = lbl_1_bss_12C[i].z+(lbl_1_bss_160*sin(M_PI*(180.0f+lbl_1_bss_15C)/180.0));
            }
        }
        MdProcTbl[6](param);
    }
    for(i=0; i<4; i++) {
        fn_1_942C(MDMODEL_MAN_START+i, MDCAMERA_MAIN);
        fn_1_942C(MDMODEL_COM_START+i, MDCAMERA_MAIN);
    }
    if(sys->oscTime[0] >= 1) {
        if(param == 0) {
        } else if(param == 1) {
            for(i=0; i<4; i++) {
                Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i+lbl_1_bss_164[i].cur*4], HU3D_ATTR_DISPOFF);
            }
        } else if(param == 2 || param == 3) {
            for(i=0; i<4; i++) {
                if(lbl_1_bss_164[i].cur != lbl_1_bss_164[i].prev) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i+lbl_1_bss_164[i].prev*4], HU3D_ATTR_DISPOFF);
                }
            }
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_61F8(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMODEL_WORK *model = sys->model;
    HUSPRGRPID grpId = sprite->grpId[1];
    HuVec2f *pos;
    HuVec2f *scale;

    if(lbl_1_bss_2 == 0) {
        lbl_1_bss_FC[0].x = 112;
        lbl_1_bss_FC[1].x = 464;
        lbl_1_bss_FC[0].y = 64+(176*lbl_1_data_0[0]);
        lbl_1_bss_FC[1].y = lbl_1_bss_FC[0].y;
#ifdef TARGET_PC
        lbl_1_bss_FC[2].x = PortWsGetMode() != 0 ? -128-100 : -128;   /* outside the 16:9 picture too */
#else
        lbl_1_bss_FC[2].x = -128;
#endif
#ifdef TARGET_PC
        lbl_1_bss_FC[3].x = PortWsGetMode() != 0 ? 704+100 : 704;   /* outside the 16:9 picture too */
#else
        lbl_1_bss_FC[3].x = 704;
#endif
        lbl_1_bss_FC[2].y = lbl_1_bss_FC[0].y;
        lbl_1_bss_FC[3].y = lbl_1_bss_FC[1].y;
        lbl_1_bss_2 = 1;
    }
    if(sys->unk3A0 == 0) {
        HuSprGrpPosSet(grpId, 0, 0);
        if(param == 0) {
            pos = MdSpritePosGet(sprite, 1, 0);
            pos->x = lbl_1_bss_FC[2].x;
            pos->y = lbl_1_bss_FC[2].y;
            HuSprAttrReset(grpId, 0, HUSPR_ATTR_DISPOFF);
            pos = MdSpritePosGet(sprite, 1, 1);
            pos->x = lbl_1_bss_FC[3].x;
            pos->y = lbl_1_bss_FC[3].y;
            HuSprAttrReset(grpId, 1, HUSPR_ATTR_DISPOFF);
        } else if(param == 1) {
        } else if(param == 2) {
            pos = MdSpritePosGet(sprite, 1, 2);
            pos->x = lbl_1_bss_FC[2].x;
            pos->y = lbl_1_bss_FC[2].y;
            HuSprTPLvlSet(grpId, 2, 0);
            HuSprAttrReset(grpId, 2, HUSPR_ATTR_DISPOFF);
        } else if(param == 3) {
            pos = MdSpritePosGet(sprite, 1, 3);
            pos->x = lbl_1_bss_FC[3].x;
            pos->y = lbl_1_bss_FC[3].y;
            HuSprTPLvlSet(grpId, 3, 0);
            HuSprAttrReset(grpId, 3, HUSPR_ATTR_DISPOFF);
        }
        sys->unk3A0 = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[1], &sys->oscT[1], 15);
        pos = MdSpritePosGet(sprite, 1, 0);
        MdMathLerp(&pos->x, lbl_1_bss_FC[2].x, lbl_1_bss_FC[0].x, sys->oscT[1]);
        pos = MdSpritePosGet(sprite, 1, 1);
        MdMathLerp(&pos->x, lbl_1_bss_FC[3].x, lbl_1_bss_FC[1].x, sys->oscT[1]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[1], &sys->oscT[1], 15);
        pos = MdSpritePosGet(sprite, 1, 0);
        MdMathLerp(&pos->x, lbl_1_bss_FC[0].x, lbl_1_bss_FC[2].x, sys->oscT[1]);
        pos = MdSpritePosGet(sprite, 1, 1);
        MdMathLerp(&pos->x, lbl_1_bss_FC[1].x, lbl_1_bss_FC[3].x, sys->oscT[1]);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_180, &sys->oscTime[1], &sys->oscT[1], 15);
        pos = MdSpritePosGet(sprite, 1, 0);
        scale = MdSpriteScaleGet(sprite, 1, 0);
        MdMathLerp(&pos->x, lbl_1_bss_FC[0].x, lbl_1_bss_FC[0].x-24, sys->oscT[1]);
        MdMathLerp(&scale->x, 1, 1.5f, sys->oscT[1]);
        MdMathLerp(&scale->y, 1, 1.5f, sys->oscT[1]);
        pos = MdSpritePosGet(sprite, 1, 2);
        scale = MdSpriteScaleGet(sprite, 1, 2);
        MdMathLerp(&pos->x, lbl_1_bss_FC[0].x, lbl_1_bss_FC[0].x-24, sys->oscT[1]);
        MdMathLerp(&scale->x, 1, 1.5f, sys->oscT[1]);
        MdMathLerp(&scale->y, 1, 1.5f, sys->oscT[1]);
        HuSprTPLvlSet(grpId, 2, sys->oscT[1]);
    } else if(param == 3) {
        MdMathOscillate(MDMATH_OSC_180, &sys->oscTime[1], &sys->oscT[1], 15);
        pos = MdSpritePosGet(sprite, 1, 1);
        scale = MdSpriteScaleGet(sprite, 1, 1);
        MdMathLerp(&pos->x, lbl_1_bss_FC[1].x, 24+lbl_1_bss_FC[1].x, sys->oscT[1]);
        MdMathLerp(&scale->x, 1, 1.5f, sys->oscT[1]);
        MdMathLerp(&scale->y, 1, 1.5f, sys->oscT[1]);
        pos = MdSpritePosGet(sprite, 1, 3);
        scale = MdSpriteScaleGet(sprite, 1, 3);
        MdMathLerp(&pos->x, lbl_1_bss_FC[1].x, 24+lbl_1_bss_FC[1].x, sys->oscT[1]);
        MdMathLerp(&scale->x, 1, 1.5f, sys->oscT[1]);
        MdMathLerp(&scale->y, 1, 1.5f, sys->oscT[1]);
        HuSprTPLvlSet(grpId, 3, sys->oscT[1]);
    }
    if(sys->oscTime[1] >= 1) {
        if(param == 0) {
        } else if(param == 1) {
            HuSprAttrSet(grpId, 0, HUSPR_ATTR_DISPOFF);
            HuSprAttrSet(grpId, 1, HUSPR_ATTR_DISPOFF);
        } else if(param == 2) {
            HuSprAttrSet(grpId, 2, HUSPR_ATTR_DISPOFF);
        } else if(param == 3) {
            HuSprAttrSet(grpId, 3, HUSPR_ATTR_DISPOFF);
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_6B0C(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    HuVecF pos2D[4];
    HuVecF pos3D[4];
    int i;

    if(lbl_1_bss_EC == 0) {
        lbl_1_bss_D4[0].x = 48;
        lbl_1_bss_D4[0].y = 64;
        lbl_1_bss_D4[1].x = 48;
        lbl_1_bss_D4[1].y = -240;
        for(i=0; i<4; i++) {
            lbl_1_bss_A4[i].x = 48-((288-(3*lbl_1_data_0[2]/2))+(i*lbl_1_data_0[2]));
            lbl_1_bss_A4[i].y = 64-(64+(176*lbl_1_data_0[0]));
        }
        lbl_1_bss_EC = 1;
    }
    if(sys->procInit == 0) {
        if(param == 0) {
            lbl_1_bss_F0.x = 48;
            lbl_1_bss_F0.y = 64;
        } else if(param == 1) {
            MdMessWinOpen(mess, 1, lbl_1_bss_D4[1].x, lbl_1_bss_D4[1].y, 480, 176, 1, 64);
            MdMessWinHomeClear(mess, 1);
            MdMessWinAttrSet(mess, 1, HUWIN_ATTR_ALIGN_CENTER);
            MdMessWinMesSet(mess, 1, MDCARD_MESS(9));
            for(i=0; i<4; i++) {
                if(i < (s8)sys->unk1F+1) {
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrReset(model->mdlId[MDMODEL_COM_START+i], HU3D_ATTR_DISPOFF);
                }
            }
        }
        sys->procInit = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->oscTime[0], &sys->oscT[0], 30);
        MdMathLerp(&lbl_1_bss_F0.x, lbl_1_bss_D4[0].x, lbl_1_bss_D4[1].x, sys->oscT[0]);
        MdMathLerp(&lbl_1_bss_F0.y, lbl_1_bss_D4[0].y, lbl_1_bss_D4[1].y, sys->oscT[0]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 30);
        MdMathLerp(&lbl_1_bss_F0.x, lbl_1_bss_D4[1].x, lbl_1_bss_D4[0].x, sys->oscT[0]);
        MdMathLerp(&lbl_1_bss_F0.y, lbl_1_bss_D4[1].y, lbl_1_bss_D4[0].y, sys->oscT[0]);
    }
    MdMessWinPosSet(mess, 1, lbl_1_bss_F0.x, lbl_1_bss_F0.y);
    for(i=0; i<4; i++) {
        pos2D[i].x = lbl_1_bss_F0.x-lbl_1_bss_A4[i].x;
        pos2D[i].y = lbl_1_bss_F0.y-lbl_1_bss_A4[i].y;
        pos2D[i].z = lbl_1_data_0[3];
        Hu3D2Dto3D(&pos2D[i], camera->camera[MDCAMERA_MAIN].bit, &pos3D[i]);
        if(i < (s8)sys->unk1F+1) {
            *model->posP[MDMODEL_MAN_START+i] = pos3D[i];
            fn_1_942C(MDMODEL_MAN_START+i, MDCAMERA_MAIN);
        } else {
            *model->posP[MDMODEL_COM_START+i] = pos3D[i];
            fn_1_942C(MDMODEL_COM_START+i, MDCAMERA_MAIN);
        }
    }
    if(sys->oscTime[0] >= 1) {
        if(param == 0) {
            MdMessWinClose(mess, 1);
            for(i=0; i<4; i++) {
                if(i < (s8)sys->unk1F+1) {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_MAN_START+i], HU3D_ATTR_DISPOFF);
                } else {
                    Hu3DModelAttrSet(model->mdlId[MDMODEL_COM_START+i], HU3D_ATTR_DISPOFF);
                }
            }
        } else {
            param == 1;
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_71B8(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[MDMODEL_BOX];
    HuVecF *rotP = model->rotP[MDMODEL_BOX];
    HuVecF *scaleP = model->scaleP[MDMODEL_BOX];
    Mtx rotMtx;
    Mtx *mtx;

    if(sys->procInit == 0) {
        lbl_1_bss_8C[0].x = lbl_1_data_10[0].x;
        lbl_1_bss_8C[0].y = lbl_1_data_10[0].y;
        lbl_1_bss_8C[0].z = lbl_1_data_10[0].z;
        lbl_1_bss_68[0].x = 0;
        lbl_1_bss_68[0].y = 0;
        lbl_1_bss_68[0].z = 0;
        Hu3D2Dto3D(&lbl_1_bss_8C[0], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_68[1]);
        lbl_1_bss_44[0].x = 0;
        lbl_1_bss_44[0].y = 0;
        lbl_1_bss_44[0].z = 0;
        mtx = MdMathMatrixDir(&lbl_1_bss_68[1], &camera->camera[MDCAMERA_BG].pos);
        PSMTXRotRad(rotMtx, 'X', M_PI/2);
        PSMTXConcat(*mtx, rotMtx, *mtx);
        Hu3DMtxRotGet(*mtx, &lbl_1_bss_44[1]);
        if(param == 2) {
            lbl_1_bss_8C[1].x = 288;
            lbl_1_bss_8C[1].y = -384;
            lbl_1_bss_8C[1].z = 2500;
            Hu3D2Dto3D(&lbl_1_bss_8C[1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_68[2]);
            lbl_1_bss_44[2].x = 0;
            lbl_1_bss_44[2].y = -180;
            lbl_1_bss_44[2].z = 0;
        }
        sys->procInit = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 60);
        MdMathLerp(&posP->x, lbl_1_bss_68[0].x, lbl_1_bss_68[1].x, sys->oscT[0]);
        MdMathLerp(&posP->y, lbl_1_bss_68[0].y, lbl_1_bss_68[1].y, sys->oscT[0]);
        MdMathLerp(&posP->z, lbl_1_bss_68[0].z, lbl_1_bss_68[1].z, sys->oscT[0]);
        MdMathLerp(&rotP->x, lbl_1_bss_44[0].x, lbl_1_bss_44[1].x, sys->oscT[0]);
        MdMathLerp(&rotP->y, lbl_1_bss_44[0].y, lbl_1_bss_44[1].y, sys->oscT[0]);
        MdMathLerp(&rotP->z, lbl_1_bss_44[0].z, lbl_1_bss_44[1].z, sys->oscT[0]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->oscTime[0], &sys->oscT[0], 30);
        MdMathLerp(&posP->x, lbl_1_bss_68[1].x, lbl_1_bss_68[0].x, sys->oscT[0]);
        MdMathLerp(&posP->y, lbl_1_bss_68[1].y, lbl_1_bss_68[0].y, sys->oscT[0]);
        MdMathLerp(&posP->z, lbl_1_bss_68[1].z, lbl_1_bss_68[0].z, sys->oscT[0]);
        MdMathLerp(&rotP->x, lbl_1_bss_44[1].x, lbl_1_bss_44[0].x, sys->oscT[0]);
        MdMathLerp(&rotP->y, lbl_1_bss_44[1].y, lbl_1_bss_44[0].y, sys->oscT[0]);
        MdMathLerp(&rotP->z, lbl_1_bss_44[1].z, lbl_1_bss_44[0].z, sys->oscT[0]);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->oscTime[0], &sys->oscT[0], 60);
        MdMathLerp(&posP->x, lbl_1_bss_68[0].x, lbl_1_bss_68[2].x, sys->oscT[0]);
        MdMathLerp(&posP->y, lbl_1_bss_68[0].y, lbl_1_bss_68[2].y, sys->oscT[0]);
        MdMathLerp(&posP->z, lbl_1_bss_68[0].z, lbl_1_bss_68[2].z, sys->oscT[0]);
        MdMathLerp(&rotP->x, lbl_1_bss_44[0].x, lbl_1_bss_44[2].x, sys->oscT[0]);
        MdMathLerp(&rotP->y, lbl_1_bss_44[0].y, lbl_1_bss_44[2].y, sys->oscT[0]);
        MdMathLerp(&rotP->z, lbl_1_bss_44[0].z, lbl_1_bss_44[2].z, sys->oscT[0]);
        MdMathLerpScale(scaleP, 1, 0, sys->oscT[0]);
    }
    fn_1_98C8();
    if(sys->oscTime[0] >= 1) {
        return TRUE;
    } else {
        return FALSE;
    }
}

static BOOL fn_1_78C4(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[MDMODEL_FINGER];
    HuVecF *rotP = model->rotP[MDMODEL_FINGER];
    HuVecF *scaleP = model->scaleP[MDMODEL_FINGER];
    MDCARD_CARD *card;

    if(sys->procInit == 0) {
        if(param == 0) {
            card = &sys->card[sys->unk32[sys->unk3A]];
            *posP = lbl_1_bss_2F0[sys->unk32[sys->unk3A]].a3;
            *rotP = lbl_1_bss_2F0[sys->unk32[sys->unk3A]].a4;
            scaleP->x = 0;
            scaleP->y = 0;
            scaleP->z = 0;
            Hu3DModelAttrReset(model->mdlId[MDMODEL_FINGER], HU3D_ATTR_DISPOFF);
            if(sys->unk2E[sys->unk3A] == -1) {
                Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_TOUEI], 4);
            } else {
                Hu3DAnmNoSet(model->animId[MDMODEL_ANIM_TOUEI], sys->unk2E[sys->unk3A]);
            }
        } else if(param == 1) {
        } else {
            param == 2;
        }
        sys->procInit = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->oscTime[1], &sys->oscT[1], 15);
        MdMathLerpScaleOfs(scaleP, 0, 4, sys->oscT[0], 2*sys->oscT[1]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->oscTime[0], &sys->oscT[0], 15);
        MdMathLerpScale(scaleP, 4, 0, sys->oscT[0]);
    } else if(param == 2) {
        card = &sys->card[sys->unk32[sys->unk3A]];
        *posP = lbl_1_bss_2F0[sys->unk32[sys->unk3A]].a3;
        *rotP = lbl_1_bss_2F0[sys->unk32[sys->unk3A]].a4;
    }
    if(sys->oscTime[0] >= 1) {
        if(param == 0) {
        } else if(param == 1) {
            Hu3DModelAttrSet(model->mdlId[MDMODEL_FINGER], HU3D_ATTR_DISPOFF);
        } else {
            param == 2;
        }
        return TRUE;
    } else {
        return FALSE;
    }
}

static void fn_1_7DA0(void)
{
    MDMODEL_WORK *model = sys->model;
    int i;
    MDCAMERA_WORK *camera = sys->camera;
    MDMESS_WORK *mess = sys->mess;
    MDCARD_STAR *star = &sys->star;
    HuVecF *posP = model->posP[MDMODEL_STAR];
    HuVecF *rotP = model->rotP[MDMODEL_STAR];
    HuVecF *scaleP = model->scaleP[MDMODEL_STAR];

    while(1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        star = &sys->star;
        posP = model->posP[MDMODEL_STAR];
        rotP = model->rotP[MDMODEL_STAR];
        scaleP = model->scaleP[MDMODEL_STAR];
        switch(star->mode) {
            case 0:
                Hu3D2Dto3D(&lbl_1_data_36C[0], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_2C[0]);
                *posP = lbl_1_bss_2C[0];
                fn_1_942C(MDMODEL_STAR, MDCAMERA_MAIN);
                break;

            case 1:
                star->lerpTime = 0;
                star->lerpT = 0;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_data_36C[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_2C[i]);
                }
                star->mode = 2;
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90_REV, &star->lerpTime, &star->lerpT, 60);
                MdMathLerp(&posP->x, lbl_1_bss_2C[0].x, lbl_1_bss_2C[1].x, star->lerpT);
                MdMathLerp(&posP->y, lbl_1_bss_2C[0].y, lbl_1_bss_2C[1].y, star->lerpT);
                MdMathLerp(&posP->z, lbl_1_bss_2C[0].z, lbl_1_bss_2C[1].z, star->lerpT);
                if(star->lerpTime >= 1) {
                    star->mode = 3;
                }
                break;

            case 3:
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

static void fn_1_80A8(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDCAMERA *cam = &camera->camera[MDCAMERA_BG];
    MDMODEL_WORK *model = sys->model;
    Mtx mtxBoxRot;
    Mtx mtxBox;
    Mtx mtxPinRot;
    Mtx mtxTmp;
    HuVecF ofs;
    HuVecF *pinPosP;
    HuVecF *pinRotP;
    Mtx *mtxDir;
    Mtx *mtxDir2;
    int i;

    MdMathMatrixRotRPY(&mtxBoxRot, model->rotP[MDMODEL_BOX]);
    MdMathMtxTrans(&mtxBoxRot, &mtxBox, model->posP[MDMODEL_BOX]);
    MdMathMatrixRotRPY(&mtxPinRot, &lbl_1_data_7C);
    for(i=0; i<7; i++) {
        pinPosP = model->posP[MDMODEL_PIN_START+i*3];
        pinRotP = model->rotP[MDMODEL_PIN_START+i*3];
        lbl_1_bss_2F0[i].a0 = *pinPosP;
        ofs = lbl_1_data_28[i];
        ofs.y += 200;
        MdMathMtxTrans(&mtxPinRot, &mtxTmp, &ofs);
        PSMTXConcat(mtxBox, mtxTmp, mtxTmp);
        Hu3DMtxTransGet(mtxTmp, &lbl_1_bss_2F0[i].a1);
        lbl_1_bss_2F0[i].a2 = *pinRotP;
        ofs = lbl_1_data_28[i];
        ofs.x -= 70;
        ofs.y += 150;
        ofs.z -= 200;
        MdMathMtxTrans(&mtxPinRot, &mtxTmp, &ofs);
        PSMTXConcat(mtxBox, mtxTmp, mtxTmp);
        Hu3DMtxTransGet(mtxTmp, &lbl_1_bss_2F0[i].a3);
        mtxDir = MdMathMatrixDir(&lbl_1_bss_2F0[i].a3, &cam->pos);
        Hu3DMtxRotGet(*mtxDir, &lbl_1_bss_2F0[i].a4);
    }
    for(i=0; i<4; i++) {
        lbl_1_bss_200[i].a0.x = 168+(80.0f*i);
        lbl_1_bss_200[i].a0.y = 340;
        lbl_1_bss_200[i].a0.z = 2000;
        Hu3D2Dto3D(&lbl_1_bss_200[i].a0, cam->bit, &lbl_1_bss_200[i].a1);
        mtxDir2 = MdMathMatrixDir(&lbl_1_bss_200[i].a1, &cam->pos);
        Hu3DMtxRotGet(*mtxDir2, &lbl_1_bss_200[i].a2);
        lbl_1_bss_200[i].a3 = lbl_1_data_384[i];
        mtxDir2 = MdMathMatrixDir(&lbl_1_bss_200[i].a1, &lbl_1_bss_200[i].a3);
        Hu3DMtxRotGet(*mtxDir2, &lbl_1_bss_200[i].a4);
    }
}

static void fn_1_84AC(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDCARD_CARD *card;
    HuVecF *posP[3];
    HuVecF *rotP[3];
    HuVecF *scaleP[3];
    int i;
    int j;
    int k;

    for(card=&sys->card[0], i=0; i<MDCARD_CARD_MAX; i++, card++) {
        for(j=0; j<3; j++) {
            posP[j] = model->posP[MDMODEL_PIN_START+i*3+j];
            rotP[j] = model->rotP[MDMODEL_PIN_START+i*3+j];
            scaleP[j] = model->scaleP[MDMODEL_PIN_START+i*3+j];
        }
        switch(card->unk0) {
            case 1:
                card->oscTime[0] = 0;
                card->oscTime[1] = 0;
                card->oscT[0] = 0;
                card->oscT[1] = 0;
                card->posStart.x = posP[0]->x;
                card->posStart.y = posP[0]->y;
                card->posStart.z = posP[0]->z;
                card->posEnd.x = lbl_1_bss_2F0[i].a1.x;
                card->posEnd.y = lbl_1_bss_2F0[i].a1.y;
                card->posEnd.z = lbl_1_bss_2F0[i].a1.z;
                card->unk0 = 2;
                break;

            case 2:
                MdMathOscillate(MDMATH_OSC_90, &card->oscTime[0], &card->oscT[0], 8);
                MdMathOscillate(MDMATH_OSC_180, &card->oscTime[1], &card->oscT[1], 8);
                MdMathLerpOfs(&posP[0]->x, card->posStart.x, card->posEnd.x, card->oscT[0], 0.75f*card->oscT[1]);
                MdMathLerpOfs(&posP[0]->y, card->posStart.y, card->posEnd.y, card->oscT[0], 0.75f*card->oscT[1]);
                MdMathLerpOfs(&posP[0]->z, card->posStart.z, card->posEnd.z, card->oscT[0], 0.75f*card->oscT[1]);
                for(j=1; j<3; j++) {
                    *posP[j] = *posP[0];
                }
                if(card->oscTime[0] >= 1) {
                    card->unk0 = 3;
                }
                break;

            case 4:
                card->oscTime[0] = 0;
                card->oscTime[1] = 0;
                card->oscT[0] = 0;
                card->oscT[1] = 0;
                card->posStart.x = posP[0]->x;
                card->posStart.y = posP[0]->y;
                card->posStart.z = posP[0]->z;
                card->posEnd.x = lbl_1_bss_2F0[i].a0.x;
                card->posEnd.y = lbl_1_bss_2F0[i].a0.y;
                card->posEnd.z = lbl_1_bss_2F0[i].a0.z;
                card->unk0 = 5;
                break;

            case 5:
                MdMathOscillate(MDMATH_OSC_90, &card->oscTime[0], &card->oscT[0], 8);
                MdMathLerp(&posP[0]->x, card->posStart.x, card->posEnd.x, card->oscT[0]);
                MdMathLerp(&posP[0]->y, card->posStart.y, card->posEnd.y, card->oscT[0]);
                MdMathLerp(&posP[0]->z, card->posStart.z, card->posEnd.z, card->oscT[0]);
                for(j=1; j<3; j++) {
                    *posP[j] = *posP[0];
                }
                if(card->oscTime[0] >= 1) {
                    card->unk0 = 6;
                }
                break;

            case 7:
                card->oscTime[0] = 0;
                card->oscTime[1] = 0;
                card->oscT[0] = 0;
                card->oscT[1] = 0;
                card->posStart.x = posP[0]->x;
                card->posStart.y = posP[0]->y;
                card->posStart.z = posP[0]->z;
                card->posEnd.x = lbl_1_bss_200[sys->unk3A].a1.x;
                card->posEnd.y = lbl_1_bss_200[sys->unk3A].a1.y;
                card->posEnd.z = lbl_1_bss_200[sys->unk3A].a1.z;
                card->rotStart.x = rotP[0]->x;
                card->rotStart.y = rotP[0]->y;
                card->rotStart.z = rotP[0]->z;
                card->rotEnd.x = lbl_1_bss_200[sys->unk3A].a2.x;
                card->rotEnd.y = lbl_1_bss_200[sys->unk3A].a2.y;
                card->rotEnd.z = lbl_1_bss_200[sys->unk3A].a2.z;
                card->unk0 = 8;
                break;

            case 8:
                MdMathOscillate(MDMATH_OSC_90, &card->oscTime[0], &card->oscT[0], 25);
                MdMathOscillate(MDMATH_OSC_180, &card->oscTime[1], &card->oscT[1], 25);
                MdMathLerp(&posP[0]->x, card->posStart.x, card->posEnd.x, card->oscT[0]);
                MdMathLerp(&posP[0]->y, card->posStart.y, card->posEnd.y, card->oscT[0]);
                MdMathLerp(&posP[0]->z, card->posStart.z, card->posEnd.z, card->oscT[0]);
                MdMathLerp(&rotP[0]->x, card->rotStart.x, card->rotEnd.x, card->oscT[0]);
                MdMathLerp(&rotP[0]->y, card->rotStart.y, card->rotEnd.y, card->oscT[0]);
                MdMathLerp(&rotP[0]->z, card->rotStart.z, card->rotEnd.z, card->oscT[0]);
                for(j=1; j<3; j++) {
                    *posP[j] = *posP[0];
                    *rotP[j] = *rotP[0];
                }
                if(card->oscTime[0] >= 1) {
                    card->unk0 = 9;
                }
                break;

            case 10:
                card->oscTime[0] = 0;
                card->oscTime[1] = 0;
                card->oscT[0] = 0;
                card->oscT[1] = 0;
                card->posStart.x = posP[0]->x;
                card->posStart.y = posP[0]->y;
                card->posStart.z = posP[0]->z;
                card->posEnd.x = lbl_1_bss_2F0[i].a1.x;
                card->posEnd.y = lbl_1_bss_2F0[i].a1.y;
                card->posEnd.z = lbl_1_bss_2F0[i].a1.z;
                card->rotStart.x = rotP[0]->x;
                card->rotStart.y = rotP[0]->y;
                card->rotStart.z = rotP[0]->z;
                card->rotEnd.x = lbl_1_bss_2F0[i].a2.x;
                card->rotEnd.y = lbl_1_bss_2F0[i].a2.y;
                card->rotEnd.z = lbl_1_bss_2F0[i].a2.z;
                card->unk0 = 11;
                break;

            case 11:
                MdMathOscillate(MDMATH_OSC_90, &card->oscTime[0], &card->oscT[0], 25);
                MdMathOscillate(MDMATH_OSC_180, &card->oscTime[1], &card->oscT[1], 25);
                MdMathLerp(&posP[0]->x, card->posStart.x, card->posEnd.x, card->oscT[0]);
                MdMathLerp(&posP[0]->y, card->posStart.y, card->posEnd.y, card->oscT[0]);
                MdMathLerp(&posP[0]->z, card->posStart.z, card->posEnd.z, card->oscT[0]);
                MdMathLerp(&rotP[0]->x, card->rotStart.x, card->rotEnd.x, card->oscT[0]);
                MdMathLerp(&rotP[0]->y, card->rotStart.y, card->rotEnd.y, card->oscT[0]);
                MdMathLerp(&rotP[0]->z, card->rotStart.z, card->rotEnd.z, card->oscT[0]);
                for(j=1; j<3; j++) {
                    *posP[j] = *posP[0];
                    *rotP[j] = *rotP[0];
                }
                if(card->oscTime[0] >= 1) {
                    card->unk0 = 12;
                }
                break;

            case 13:
                k = 0;
                for(j=0; j<4; j++) {
                    if(i == sys->unk32[j]) {
                        k = j;
                        break;
                    }
                }
                card->oscTime[0] = 0;
                card->oscTime[1] = 0;
                card->oscT[0] = 0;
                card->oscT[1] = 0;
                card->posStart.x = posP[0]->x;
                card->posStart.y = posP[0]->y;
                card->posStart.z = posP[0]->z;
                card->posEnd.x = lbl_1_bss_200[k].a3.x;
                card->posEnd.y = lbl_1_bss_200[k].a3.y;
                card->posEnd.z = lbl_1_bss_200[k].a3.z;
                card->rotStart.x = rotP[0]->x;
                card->rotStart.y = rotP[0]->y;
                card->rotStart.z = rotP[0]->z;
                card->rotEnd.x = lbl_1_bss_200[k].a4.x;
                card->rotEnd.y = lbl_1_bss_200[k].a4.y;
                card->rotEnd.z = lbl_1_bss_200[k].a4.z;
                card->unk0 = 14;
                break;

            case 14:
                MdMathOscillate(MDMATH_OSC_90_REV, &card->oscTime[0], &card->oscT[0], 64);
                MdMathLerp(&posP[0]->x, card->posStart.x, card->posEnd.x, card->oscT[0]);
                MdMathLerp(&posP[0]->y, card->posStart.y, card->posEnd.y, card->oscT[0]);
                MdMathLerp(&posP[0]->z, card->posStart.z, card->posEnd.z, card->oscT[0]);
                MdMathLerp(&rotP[0]->x, card->rotStart.x, card->rotEnd.x, card->oscT[0]);
                MdMathLerp(&rotP[0]->y, card->rotStart.y, card->rotEnd.y, card->oscT[0]);
                MdMathLerp(&rotP[0]->z, card->rotStart.z, card->rotEnd.z, card->oscT[0]);
                for(j=1; j<3; j++) {
                    *posP[j] = *posP[0];
                    *rotP[j] = *rotP[0];
                }
                if(card->oscTime[0] >= 1) {
                    card->unk0 = 15;
                }
                break;

            case 15:
                break;
        }
    }
}

static void fn_1_9100(void)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[2];
    MDCARD_PLAYER *player;
    HuVec2f *scale;
    int i;

    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        grpId = sprite->grpId[2];
        HuSprGrpPosSet(grpId, 0, 0);
        for(player=&sys->player[0], i=0; i<4; i++, player++) {
            scale = MdSpriteScaleGet(sprite, 2, i);
            switch(player->unk0) {
                case 0:
                case 3:
                case 6:
                    break;

                case 1:
                    HuSprAttrReset(grpId, i, HUSPR_ATTR_DISPOFF);
                    HuSprPosSet(grpId, i, lbl_1_bss_200[i].a0.x, lbl_1_bss_200[i].a0.y-64);
                    scale->x = 0;
                    scale->y = 0;
                    player->oscTime[0] = 0;
                    player->oscTime[1] = 0;
                    player->oscT[0] = 0;
                    player->oscT[1] = 0;
                    player->unk0 = 2;
                    break;

                case 2:
                    MdMathOscillate(MDMATH_OSC_90, &player->oscTime[0], &player->oscT[0], 15);
                    MdMathOscillate(MDMATH_OSC_180, &player->oscTime[1], &player->oscT[1], 15);
                    MdMathLerpOfs(&scale->x, 0, 1, player->oscT[0], 0.5f*player->oscT[1]);
                    scale->y = scale->x;
                    if(player->oscTime[0] >= 1) {
                        player->unk0 = 3;
                    }
                    break;

                case 4:
                    player->oscTime[0] = 0;
                    player->oscTime[1] = 0;
                    player->oscT[0] = 0;
                    player->oscT[1] = 0;
                    player->unk0 = 5;
                    break;

                case 5:
                    MdMathOscillate(MDMATH_OSC_90, &player->oscTime[0], &player->oscT[0], 15);
                    MdMathLerp(&scale->x, 1, 0, player->oscT[0]);
                    scale->y = scale->x;
                    if(player->oscTime[0] >= 1) {
                        HuSprAttrSet(grpId, i, HUSPR_ATTR_DISPOFF);
                        player->unk0 = 6;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

static HuVecF lbl_1_data_410 = { 0, 1, 0 };
static void fn_1_942C(int mdlNo, int cameraNo)
{
    MDCAMERA_WORK *cameraWork;
    MDCAMERA *camera;
    MDMODEL_WORK *model;
    HuVecF *posP;
    HuVecF *rotP;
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

static void fn_1_951C(void)
{
    u8 unused[4] = { 0, 0, 0, 0 };
    int i;
    u16 stat;

    sys->unk21 = 0;
    for(i=0; i<4; i++) {
        sys->unk2A[i] = -1;
    }
    for(i=0; i<4; i++) {
        stat = HuPadStatGet(i);
        if(stat == 0) {
            sys->unk2A[sys->unk21] = i;
            sys->unk22[i] = 1;
            sys->unk21++;
        } else {
            sys->unk22[i] = 0;
        }
    }
    if(sys->unk22[0] == 0) {
        for(i=0; i<4; i++) {
            sys->unk2A[i] = -1;
            sys->unk22[i] = 0;
        }
        sys->unk2A[0] = 0;
        sys->unk22[0] = 1;
        sys->unk21 = 1;
    }
    sys->unk1F = sys->unk21-1;
}

static void fn_1_9714(void)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[2];
    int i;

    for(i=0; i<4; i++) {
        sys->unk2E[i] = sys->unk2A[i];
        if(i > (s8)sys->unk1F) {
            sys->unk2E[i] = -1;
        }
    }
    for(i=0; i<4; i++) {
        sys->unk26[i] = 0;
    }
    for(i=0; i<4; i++) {
        if(sys->unk2E[i] != -1) {
            sys->unk26[sys->unk2E[i]] = 1;
        }
    }
    for(i=0; i<4; i++) {
        if(sys->unk2E[i] != -1) {
            HuSprBankSet(grpId, i, sys->unk2E[i]);
        } else {
            HuSprBankSet(grpId, i, 4);
        }
    }
}

static void fn_1_98C8(void)
{
    MDMODEL_WORK *model = sys->model;
    HuVecF *boxPosP = model->posP[MDMODEL_BOX];
    HuVecF *boxRotP = model->rotP[MDMODEL_BOX];
    Mtx boxRotMtx;
    Mtx boxMtx;
    Mtx pinRotMtx;
    Mtx pinMtx;
    MDCARD_CARD *card;
    HuVecF *posP;
    HuVecF *rotP;
    int i;
    int j;

    MdMathMatrixRotRPY(&boxRotMtx, boxRotP);
    MdMathMtxTrans(&boxRotMtx, &boxMtx, boxPosP);
    for(card=&sys->card[0], i=0; i<MDCARD_CARD_MAX; i++, card++) {
        if(card->unk0 != 9 && card->unk0 != 13 && card->unk0 != 14 && card->unk0 != 15) {
            MdMathMatrixRotRPY(&pinRotMtx, &lbl_1_data_7C);
            MdMathMtxTrans(&pinRotMtx, &pinMtx, &lbl_1_data_28[i]);
            PSMTXConcat(boxMtx, pinMtx, pinMtx);
            for(j=0; j<3; j++) {
                posP = model->posP[MDMODEL_PIN_START+i*3+j];
                rotP = model->rotP[MDMODEL_PIN_START+i*3+j];
                Hu3DMtxTransGet(pinMtx, posP);
                Hu3DMtxRotGet(pinMtx, rotP);
            }
            card->pos = *model->posP[MDMODEL_PIN_START+i*3];
            card->rot = *model->rotP[MDMODEL_PIN_START+i*3];
        }
    }
}

static int fn_1_9A70(void)
{
    int result = -1;

    if(sys->unk2E[sys->unk3A] != -1) {
        if(sys->pad->DStkDown[sys->unk2E[sys->unk3A]] & PAD_BUTTON_LEFT) {
            result = 0;
        } else if(sys->pad->DStkDown[sys->unk2E[sys->unk3A]] & PAD_BUTTON_RIGHT) {
            result = 1;
        } else if(HuPadBtnDown[sys->unk2E[sys->unk3A]] & PAD_BUTTON_B) {
            result = 2;
        } else if(HuPadBtnDown[sys->unk2E[sys->unk3A]] & PAD_BUTTON_A) {
            result = 3;
        }
    } else if(sys->flowTime % 15 == 0) {
        lbl_1_bss_4 = ++lbl_1_bss_4 % 8;
        if(lbl_1_bss_4 == 0) {
            result = 3;
        } else {
            result = frandmod(2);
        }
    }
    return result;
}

static void fn_1_9CC8(int dir)
{
    s8 avail[7];
    MDCARD_CARD *card;
    int i;

    for(card=&sys->card[0], i=0; i<MDCARD_CARD_MAX; i++, card++) {
        if(card->unk0 == 9) {
            avail[i] = 0;
        } else {
            avail[i] = 1;
        }
    }
    for(i=0; i<MDCARD_CARD_MAX; i++) {
        if(dir == 0) {
            if(--sys->unk32[sys->unk3A] == -1) {
                sys->unk32[sys->unk3A] = 6;
            }
        } else if(dir == 1) {
            sys->unk32[sys->unk3A] = ++sys->unk32[sys->unk3A] % 7;
        }
        if(avail[sys->unk32[sys->unk3A]] == 1) {
            break;
        }
    }
}

static void fn_1_9E88(void)
{
    s8 chrNo[4];
    s8 n; // ORIGINAL BUG: uninitialized when all four pads are human (value then unused)
    int i;

    for(i=0; i<4; i++) {
        chrNo[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(sys->unk2E[i] != -1) {
            chrNo[sys->unk2E[i]] = sys->unk32[i];
        } else {
            n = i;
            break;
        }
    }
    for(i=0; i<4; i++) {
        if(chrNo[i] == -1) {
            chrNo[i] = sys->unk32[n];
            n++;
        }
    }
    for(i=0; i<4; i++) {
        GwPlayerConf[i].charNo = chrNo[i];
        if(sys->unk26[i] == 0) {
            GwPlayerConf[i].type = 1;
        } else {
            GwPlayerConf[i].type = 0;
        }
        GwPlayerConf[i].padNo = i;
        GwCardCommon.pedestalF[i] = (u8)sys->unk3B[i];
        GwCardCommon.starNum[i] = 0;
        GwCardCommon.ztarNum[i] = 0;
    }
    GwCardCommon.boardSize = sys->unk1E;
#ifdef TARGET_PC
    {   /* test hook: MP5_TEST_CARD_SIZE=n sets what the board size question would */
        const char *e = MP5_TEST_ENV("MP5_TEST_CARD_SIZE");
        if(e && *e) {
            GwCardCommon.boardSize = atoi(e);
        }
    }
#endif
}

static void fn_1_A094(int arg)
{
    int pan;

    switch(arg) {
        case 0:
            lbl_1_bss_28 = HuAudBGMPlay(0x27);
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
        case 9:
        case 10:
            if(arg == 2) {
                HuAudFXPlay(0);
            } else if(arg == 3) {
                HuAudFXPlay(2);
            } else if(arg == 4) {
                HuAudFXPlay(1);
            } else if(arg == 5) {
                HuAudFXPlay(3);
            } else if(arg == 6) {
                HuAudFXPlay(0x3FD);
            } else if(arg == 7) {
                HuAudFXPlay(0x40F);
            } else if(arg == 8) {
                HuAudFXPlay(0x3F6);
            } else if(arg == 9) {
                HuAudFXPlay(0x471);
            } else if(arg == 10) {
                HuAudFXPlay(0x472);
            }
            break;

        case 11:
        case 12:
            pan = fn_1_A204(0, 1);
            if(arg == 11) {
                HuAudFXPlayPan(0x2F2, pan);
            }
            break;

        case 13:
            HuAudAllStop();
            break;
    }
}

static void fn_1_A2BC(int mdlNo, int cameraNo)
{
    MDCAMERA_WORK *cameraWork;
    MDMODEL_WORK *model;
    Mtx mtx;
    HuVecF rot;
    HuVecF right;
    HuVecF up;
    HuVecF dir;
    HuVecF pos;
    HuVecF camPos;

    cameraWork = sys->camera;
    model = sys->model;
    camPos = cameraWork->camera[cameraNo].pos;
    pos = *model->posP[mdlNo];
    PSVECSubtract(&camPos, &pos, &dir);
    PSVECNormalize(&dir, &dir);
    PSVECCrossProduct(&lbl_1_data_410, &dir, &right);
    PSVECNormalize(&right, &right);
    PSVECCrossProduct(&dir, &right, &up);
    PSVECNormalize(&up, &up);
    mtx[0][1] = up.x;
    mtx[1][1] = up.y;
    mtx[2][1] = up.z;
    mtx[0][0] = right.x;
    mtx[1][0] = right.y;
    mtx[2][0] = right.z;
    mtx[0][2] = dir.x;
    mtx[1][2] = dir.y;
    mtx[2][2] = dir.z;
    Hu3DMtxRotGet(mtx, &rot);
    model->rotP[mdlNo]->x = rot.x;
    model->rotP[mdlNo]->y = rot.y;
    model->rotP[mdlNo]->z = rot.z;
}

static int fn_1_A204(int mdlNo, int cameraNo)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDCAMERA *cam = &camera->camera[cameraNo];
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[mdlNo];
    HuVecF pos2D;
    int x;

    Hu3D3Dto2D(posP, cam->bit, &pos2D);
    x = 32+(0.11111111f*pos2D.x);
    return x;
}

#include "REL/mdoptionDll/mdoption.h"

#ifdef TARGET_PC
#include "port/touch_ui.h"
#endif
#include "game/wipe.h"
#include "game/gamework.h"
#include "game/data.h"
#include "game/process.h"
#include "string.h"
#include "math.h"

#include "datadir_enum.h"

#ifdef TARGET_PC
#include "settings_page.h"
#endif

// Messages of the option mode (message directory MPOPTION)
#define MPOPTION_MES(no) MESSNUM(MESS_MPOPTION, no)
// Messages of the common system help directory
#define SYSHELP_MES(no) MESSNUM(MESS_SYSHELP, no)

// TODO(shared header): functions of the record unit used here
extern void fn_1_1A278(void);
extern void fn_1_1A468(int mode);
extern void fn_1_1B26C(void);
extern void fn_1_1B294(void);

static HuVecF lbl_1_data_3E0[2] = { { 56.0f, 400.0f, 1280.0f }, { 64.0f, -128.0f, 1280.0f } };
static HuVecF lbl_1_bss_4[2];
static struct {
    HuVecF pos;
    HuVecF dir;
    u8 unused[0xF0 - 0x18]; // never referenced, but the original symbol is 0xF0 bytes
} lbl_1_bss_1C;

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

void ObjectSetup(void);
static void LoadProc(void);
void fn_1_A324(void);
void fn_1_B54(void);
void fn_1_CBC(void);
void fn_1_133C(void);
void fn_1_1BD8(void);
void fn_1_2160(void);
void fn_1_2D20(void);
BOOL fn_1_4768(int param);
BOOL fn_1_4A88(int param);
BOOL fn_1_5320(int param);
BOOL fn_1_6328(int param);
BOOL fn_1_9FD8(int param);
void fn_1_A514(int arg0, int arg1);
// TODO(shared header): the original returns int here (implicit); game/hsfex.h declares void with an s16 camera bit, which changes codegen
int Hu3D2Dto3D();
int _prolog(void);
void _epilog(void);
void fn_1_A604(void);
void fn_1_A760(void);
int fn_1_A7F8(void);

MD_FUNC MdFlowTbl[MDOPTION_FLOW_MAX] = {
    fn_1_B54,
    fn_1_CBC,
    fn_1_133C,
    fn_1_1BD8,
    fn_1_2160,
    fn_1_2D20
};

MD_PROC MdProcTbl[MDOPTION_PROC_MAX] = {
    fn_1_4768,
    fn_1_4A88,
    fn_1_5320,
    fn_1_6328,
    fn_1_9FD8
};

SYS sysWork;
s16 lbl_1_bss_654;
SYS *sys;
SYS *sysP;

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
    memset(sysP, 0, sizeof(SYS));
    sys->unk3E0 = 0.9f;
    sys->flowMode = 0;
    sys->loadDir = 0x70; // TODO: meaning unknown (stored at 0x50)
    sys->objman = omInitObjMan(512, 8192);
    omGameSysInit(sys->objman);
    sys->obj[MDOPTION_OBJ_DEBUGFONT] = omAddObjEx(sys->objman, 100, 0, 0, -1, MdObjDebugFontCreate);
    sys->obj[MDOPTION_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDOPTION_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDOPTION_OBJ_PAD] = omAddObjEx(sys->objman, 101, 0, 0, -1, MdObjPadMain);
    sys->obj[MDOPTION_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_PAD]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDOPTION_OBJ_PAD]->data;
    sys->obj[MDOPTION_OBJ_CAMERA] = omAddObjEx(sys->objman, 102, 0, 0, -1, MdObjCameraCreate);
    sys->obj[MDOPTION_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDOPTION_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDOPTION_OBJ_LIGHT] = omAddObjEx(sys->objman, 103, 0, 0, -1, MdObjLightCreate);
    sys->obj[MDOPTION_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDOPTION_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->obj[MDOPTION_OBJ_SHADOW] = omAddObjEx(sys->objman, 104, 0, 0, -1, MdObjShadowCreate);
    sys->obj[MDOPTION_OBJ_SHADOW]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSHADOW_WORK), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_SHADOW]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_SHADOW]->data = NULL...\n");
    }
    sys->shadow = sys->obj[MDOPTION_OBJ_SHADOW]->data;
    sys->shadow->createF = FALSE;
    sys->shadow->debugFont = sys->debugFont;
    sys->obj[MDOPTION_OBJ_MESS] = omAddObjEx(sys->objman, 105, 0, 0, -1, MdObjMessCreate);
    sys->obj[MDOPTION_OBJ_MESS]->data = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMESS), HU_MEMNUM_OVL);
    if (!sys->obj[MDOPTION_OBJ_MESS]->data) {
        OSReport("sys->obj[MDOPTION_OBJ_MESS]->data = NULL...\n");
    }
    sys->mess = sys->obj[MDOPTION_OBJ_MESS]->data;
    sys->mess->createF = FALSE;
    sys->sprite = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if (!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    memset(sys->sprite, 0, sizeof(MDSPRITE_WORK));
    sys->model = HuMemDirectMallocNum(HEAP_HEAP, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if (!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    memset(sys->model, 0, sizeof(MDMODEL_WORK));
    MdMathStdCurveInit();
    Hu3DBGColorSet(0, 0, 0);
    while (1) {
        if (sys->debugFont->createF == TRUE && sys->camera->createF == TRUE && sys->light->createF == TRUE
            && sys->shadow->createF == TRUE && sys->mess->createF == TRUE) {
            break;
        }
        HuPrcVSleep();
    }
    GwPlayerConf[0].padNo = 0;
    GwPlayerConf[0].type = 0;
    sys->mainProc = HuPrcChildCreate(MdMain, 107, 12288, 0, sys->objman);
}

void MdMain(void)
{
    HuVecF arg; // the original passes &arg to ObjSelectUpdate

    MdInit();
    while (!omSysExitReq && !sys->exitF) {
        MdFlowTbl[sys->flowMode]();
        ObjSelectUpdate(&arg);
        MdOptionCursorUpdate();
        MdOptionTrigSprUpdate();
        MdOptionStoryRankUpdate();
        MdOptionWaveEffectUpdate();
        MdOptionCapsuleOrbitUpdate();
        MdOptionCapsuleOrbitOutUpdate();
        MdModelRumbleUpdate();
        MdOptionStoryRankStarUpdate();
        MdOptionSpriteTitleUpdate();
        HuPrcVSleep();
    }
    MdClose();
}

static void LoadProc(void)
{
    OSTick tick;

    while (1) {
        switch (sys->loadState) {
            case MD_LOAD_STATE_NONE:
                break;

            case MD_LOAD_STATE_LOADING:
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(DATA_rescard);
                while (!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - tick));
                OSReport("Finished!\n");
                sys->loadState = MD_LOAD_STATE_DONE;
                break;

            case MD_LOAD_STATE_DONE:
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
    HuDataDirClose(DATA_mdoption);
    HuPrcVSleep();
    sys->unk398 = 0;
    sys->unk39C = 0;
    sys->unk68 = HuPrcChildCreate(fn_1_A324, 109, 4096, 0, sys->objman);
    HuPrcVSleep();
}

void MdClose(void)
{
    if (!sys->skipWipeF) {
        WipeColorSet(255, 255, 255);
        WipeCreate(WIPE_MODE_OUT, WIPE_TYPE_NORMAL, 60);
        while (WipeCheckEnd()) {
            HuPrcVSleep();
        }
    }
    fn_1_A930(11);
    MdMessKill(sys->mess);
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_B54(void)
{
    MDSPRITE_WORK *sprite;
    MDMESS *mess;
    MDMODEL_WORK *model;
    int i;
    s16 *p;

    sprite = sys->sprite;
    model = sys->model;
    mess = sys->mess;
    for (i = 0; i < 4; i++) {
        osys->unk47[i] = 0;
    }
    Hu3DModelAttrReset(model->mdlId[0], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrReset(model->mdlId[1], HU3D_ATTR_DISPOFF);
    Hu3DModelAttrSet(model->mdlId[0x106/2], HU3D_ATTR_DISPOFF);
    MdProcCall(0, 0);
    p = &osys->unkA4;
    *p = 0;
    WipeColorSet(255, 255, 255);
    WipeCreate(WIPE_MODE_IN, WIPE_TYPE_NORMAL, 30);
    fn_1_A930(0);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    osys->step = 0;
    osys->unk1C = 0;
    sys->flowMode = 1;
}

#ifdef TARGET_PC
/* Vita port: tap a planet of the wheel */
static void MdOptionWheelTouch(int cur, int mdlNo, int num)
{
    PortTouchPick3D(PORT_TOUCH_ID_LIST, cur, &sys->model->posP[mdlNo], num, -num, 0, 90, 90, sys->camera->camera[MDCAMERA_MAIN].bit, PORT_TOUCH_CONFIRM);
}
#endif

void fn_1_CBC(void)
{
    MDMODEL_WORK *model = sys->model;
    int ret;
    MDMESS *mess = sys->mess;
    int prev;
    int next;
    int mesTbl[4] = { 3, 0, 1, 2 };

    switch (osys->step) {
        case 0:
            MdProcCall(0, 0);
            if (OSGetSoundMode() == 0) {
                if (GwCommon.soundOutputMode != 0) {
                    GwCommon.soundOutputMode = 0;
                }
            }
            else if (GwCommon.soundOutputMode == 0) {
                GwCommon.soundOutputMode = 1;
            }
            msmSysSetOutputMode(GwCommon.soundOutputMode);
            osys->unk4D0 = 1;
            osys->step = 10;
            break;

        case 10:
            ret = MdProcCall(1, 0);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 12;
            }
            break;

        case 12:
            MdMessWinOpen(mess, 0, 95.0f, 378.0f, 450, 64, 0.75f, 0);
            MdMessWinPad1Set(mess, 0);
            MdMessWinMesSet(mess, 0, MPOPTION_MES(0));
            HuAudFXPlay(750);
            osys->step = 1;
            break;

        case 1:
            ret = MdMessWinCheck(mess, 0);
            if (ret) {
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(1));
                osys->step = 2;
            }
            break;

        case 2:
            ret = MdMessWinCheck(mess, 0);
            if (ret) {
                MdMessWinHomeClear(mess, 0);
                osys->unk4D0 = 2;
                osys->sel = 1;
                osys->step = 3;
            }
            break;

        case 3:
        case 7:
            ret = MdProcCall(2, 0);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(3) + mesTbl[osys->sel]);
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                osys->step = 4;
            }
            break;

        case 4:
#ifdef TARGET_PC
            {
                extern void host_test_note(const char *key, int val);   /* test scripts: the Options wheel reads input */
                host_test_note("optwheel", osys->sel);
            }
#endif
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel, 3, 4);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel + 3] = 1;
#ifdef TARGET_PC
            // Vita port: the Rumble Feature slot of the wheel (sel 1) is the port's Settings item (the handheld has no rumble;
            // the Vibration toggle lives on the Settings page). A opens the page; the wheel, sounds and help line stay the game's own.
            if (ret == 3 && osys->sel == 1) {
                fn_1_A930(3);
                if(mess->win[0].winId != HUWIN_NONE) HuWinDispOff(mess->win[0].winId); // the guide's text windows would stick out under the page
                if(mess->win[1].winId != HUWIN_NONE) HuWinDispOff(mess->win[1].winId);
                mp5_settings_page_run();
                if(mess->win[0].winId != HUWIN_NONE) HuWinDispOn(mess->win[0].winId);
                if(mess->win[1].winId != HUWIN_NONE) HuWinDispOn(mess->win[1].winId);
                ret = -1;
            }
#endif
            if (ret == 0 || ret == 1) {
                    if (ret == 0) {
                        if (osys->sel != 0) {
                            prev = osys->sel - 1;
                        }
                        else {
                            prev = 3;
                        }
                        osys->sel = prev;
                    }
                    else {
                        if (osys->sel < 3) {
                            next = osys->sel + 1;
                        }
                        else {
                            next = 0;
                        }
                        osys->sel = next;
                    }
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(3) + mesTbl[osys->sel]);
                    fn_1_A930(2);
                    MdProcCall(2, 50);
            }
            else if (ret == 2) {
                    MdMessWinHomeClear(mess, 1);
                    MdMessWinHomeClear(mess, 0);
                    fn_1_A930(4);
                    osys->step = 5;
            }
            else if (ret == 3) {
                    model->ambMode[osys->sel + 3] = 2;
                    MdMessWinHomeClear(mess, 1);
                    MdMessWinHomeClear(mess, 0);
                    fn_1_A930(3);
                    osys->step = 0;
                    osys->sel2 = 0;
                    sys->flowMode = osys->sel + 2;
            }
            break;

        case 5:
            ret = MdProcCall(2, 101);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(2));
                osys->step = 6;
            }
            break;

        case 6:
            ret = MdMessWinChoiceGet(mess, 0);
            if (ret == -1 || ret == 1) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 7;
            }
            else if (ret == 0) {
                MdMessWinKill(mess, 0);
                osys->step = 100;
            }
            break;

        default:
            fn_1_A930(1);
            sys->exitF = TRUE;
            break;
    }
}

void fn_1_133C(void)
{
    MDMODEL_WORK *model = sys->model;
    int ret;
    MDMESS *mess = sys->mess;
    int prev;
    int next;
    int prevPage;
    int nextPage;

    switch (osys->step) {
        case 0:
            MdProcCall(0, 0);
            osys->step = 1;
            break;

        case 1:
            MdProcCall(2, 101);
            ret = MdProcCall(3, 0);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x33));
                osys->step = 2;
            }
            break;

        case 2:
            if (MdMessWinStatGet(mess, 0) == 0) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 3;
            }
            break;

        case 3:
        case 4:
            ret = MdProcCall(2, 1);
            if (ret == 1) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                MdProcCall(0, 0);
                if (osys->step == 3) {
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x34) + osys->sel2);
                }
                osys->step = 5;
            }
            break;

        case 5:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel2, 8, 5);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel2 + 8] = 1;
            if (ret == 0 || ret == 1) {
                if (ret == 0) {
                    if (osys->sel2 != 0) {
                        prev = osys->sel2 - 1;
                    }
                    else {
                        prev = 4;
                    }
                    osys->sel2 = prev;
                }
                else {
                    if (osys->sel2 < 4) {
                        next = osys->sel2 + 1;
                    }
                    else {
                        next = 0;
                    }
                    osys->sel2 = next;
                }
                fn_1_A930(2);
                MdProcCall(2, 51);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x34) + osys->sel2);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 6;
            }
            else if (ret == 3) {
                model->ambMode[osys->sel2 + 8] = 2;
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(3);
                osys->step = 7;
            }
            break;

        case 6:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 8);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 3;
                sys->flowMode = 1;
            }
            break;

        case 7:
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel2 + 14);
            if (ret == 1) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(0x25));
                osys->sel3 = osys->sel4 = 0;
                MdProcCall(0, 0);
                osys->step = 8;
            }
            break;

        case 8:
            ret = fn_1_A7F8();
            if (ret == 4 || ret == 5) {
                if (ret == 4) {
                    if (osys->sel3 != 0) {
                        prevPage = osys->sel3 - 1;
                    }
                    else {
                        prevPage = 4;
                    }
                    osys->sel3 = prevPage;
                }
                else {
                    if (osys->sel3 < 4) {
                        nextPage = osys->sel3 + 1;
                    }
                    else {
                        nextPage = 0;
                    }
                    osys->sel3 = nextPage;
                }
                MdOptionTrigSprSet(ret - 4);
                osys->sel4 = 0;
                MdOptionCursorReset();
                MdOptionListCursorPosSet(osys->sel2, osys->sel3, osys->sel4);
                fn_1_A930(8);
                MdProcCall(2, 51);
                MdOptionMgListWinUpdate(sys->sprite, osys->sel2, osys->sel3, osys->sel4);
            }
            else if ((HuPadDStkRep[0] & 8) || (HuPadDStkRep[0] & 4)) {
                if (HuPadDStkRep[0] & 8) {
                    MdOptionCursorSet(&osys->sel4, 0, osys->sel2, osys->sel3);
                }
                else {
                    MdOptionCursorSet(&osys->sel4, 1, osys->sel2, osys->sel3);
                }
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 9;
            }
            break;

        case 9:
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionMgListWinUpdate(sys->sprite, osys->sel2, osys->sel3, osys->sel4);
            }
            else {
                MdProcCall(0, 0);
                osys->step = 10;
            }
            break;

        case 10:
            ret = MdProcCall(3, 4);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 4;
            }
            break;
    }
}

void fn_1_1BD8(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS *mess = sys->mess;
    int ret;

    switch (osys->step) {
        case 0:
            MdProcCall(0, 0);
            osys->step = 1;
            osys->sel2 = GwCommon.rumbleF ^ 1;
            break;

        case 1:
            MdProcCall(2, 101);
            ret = MdProcCall(3, 1);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                if (GwCommon.rumbleF) {
                    MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(7), MPOPTION_MES(8));
                }
                else {
                    MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(7), MPOPTION_MES(9));
                }
                osys->step = 2;
            }
            break;

        case 2:
            if (MdMessWinStatGet(mess, 0) == 0) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 3;
            }
            break;

        case 3:
            ret = MdProcCall(2, 2);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x46) + osys->sel2);
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                osys->step = 4;
            }
            break;

        case 4:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel2, 13, 2);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel2 + 13] = 1;
            if (ret == 0 || ret == 1) {
                osys->sel2 ^= 1;
                fn_1_A930(2);
                MdProcCall(2, 52);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x46) + osys->sel2);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 5;
            }
            else if (ret == 3) {
                model->ambMode[osys->sel2 + 13] = 2;
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                GwCommon.rumbleF = osys->sel2 ^ 1;
                fn_1_A930(3);
                osys->step = 6;
            }
            break;

        case 5:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 9);
            if (ret == 1) {
                MdOptionCapsuleOrbitHideSet();
                MdProcCall(0, 0);
                osys->step = 3;
                sys->flowMode = 1;
            }
            break;

        case 6:
            osys->unk3EC++;
            if (osys->unk3EC == 20 && osys->sel2 == 0) {
                omVibrate(0, 15, 12, 0);
            }
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel2 + 19);
            if (ret == 1) {
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0xA) + osys->sel2);
                MdProcCall(0, 0);
                osys->step = 2;
            }
            break;
    }
}

// NONMATCHING: only the registers of mess/ret differ (r30/r31 swapped), logic is identical
void fn_1_2160(void)
{
    MDMODEL_WORK *model = sys->model;
    int ret;
    MDMESS *mess = sys->mess;
    int prev;
    int next;

    switch (osys->step) {
        case 0:
            MdProcCall(0, 0);
            MdModelSoundTypeSet(GwCommon.soundOutputMode);
            osys->step = 1;
            break;

        case 1:
            MdProcCall(2, 101);
            ret = MdProcCall(3, 2);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0xC));
                osys->step = 2;
            }
            break;

        case 2:
            if (MdMessWinStatGet(mess, 0) == 0) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 3;
            }
            break;

        case 3:
        case 4:
            ret = MdProcCall(2, 3);
            if (ret == 1) {
                MdProcCall(0, 0);
                if (osys->sel2 == 0) {
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0xD) + osys->sel2);
                }
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                osys->step = 5;
            }
            break;

        case 5:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel2, 15, 2);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel2 + 15] = 1;
            if (ret == 0 || ret == 1) {
                osys->sel2 ^= 1;
                fn_1_A930(2);
                MdProcCall(2, 53);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0xD) + osys->sel2);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 6;
            }
            else if (ret == 3) {
                if (osys->sel2 == 0) {
                    MdOptionCapsuleOrbitOutSet(GwCommon.soundOutputMode + 17);
                    MdMessWinHomeClear(mess, 0);
                }
                else {
                    fn_1_1A278();
                }
                model->ambMode[osys->sel2 + 15] = 2;
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(3);
                osys->step = 7;
            }
            break;

        case 6:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 10);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 3;
                sys->flowMode = 1;
            }
            break;

        case 7:
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel2 + 21);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->sel3 = osys->sel4 = osys->unk14 = 0;
                if (osys->sel2 == 0) {
                    osys->sel3 = GwCommon.soundOutputMode;
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(0xF), MPOPTION_MES(0x10) + osys->sel3);
                    osys->step = 8;
                }
                else {
                    osys->step = 16;
                }
            }
            break;

        case 8:
            if (MdMessWinStatGet(mess, 0) == 0) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 9;
            }
            break;

        case 9:
            ret = MdProcCall(2, 5);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x48) + osys->sel3);
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                osys->step = 10;
            }
            break;

        case 10:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel3, 17, 3);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel3 + 17] = 1;
            if (ret == 0 || ret == 1) {
                if (ret == 0) {
                    if (osys->sel3 != 0) {
                        prev = osys->sel3 - 1;
                    }
                    else {
                        prev = 2;
                    }
                    osys->sel3 = prev;
                }
                else {
                    if (osys->sel3 < 2) {
                        next = osys->sel3 + 1;
                    }
                    else {
                        next = 0;
                    }
                    osys->sel3 = next;
                }
                fn_1_A930(2);
                MdProcCall(2, 55);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x48) + osys->sel3);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 11;
            }
            else if (ret == 3) {
                model->ambMode[osys->sel3 + 17] = 2;
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(3);
                osys->step = 12;
            }
            break;

        case 11:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 12);
            if (ret == 1) {
                MdOptionCapsuleOrbitHideSet();
                MdProcCall(0, 0);
                osys->step = 4;
            }
            break;

        case 12:
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel3 + 27);
            if (ret == 1) {
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x13) + osys->sel3);
                MdProcCall(0, 0);
                osys->step = 8;
            }
            break;

        case 13:
            ret = fn_1_A7F8();
            if (HuPadDStkRep[0] & 1) {
                fn_1_1A468(2);
            }
            else if (HuPadDStkRep[0] & 2) {
                fn_1_1A468(3);
            }
            else if (HuPadDStkRep[0] & 8) {
                fn_1_1A468(0);
            }
            else if (HuPadDStkRep[0] & 4) {
                fn_1_1A468(1);
            }
            else {
                if (ret == 4) {
                    fn_1_1A468(4);
                    MdOptionTrigSprSet(0);
                }
                else if (ret == 5) {
                    fn_1_1A468(5);
                    MdOptionTrigSprSet(1);
                }
                else if (ret == 2) {
                    MdMessWinHomeClear(mess, 1);
                    fn_1_A930(4);
                    MdProcCall(0, 0);
                    osys->step = 14;
                }
                else if (ret == 3) {
                    fn_1_1B294();
                }
            }
            MdOptionMgListWinUpdate(sys->sprite, 0, 0, 0);
            break;

        case 14:
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionMgListWinUpdate(sys->sprite, 0, 0, 0);
            }
            else {
                fn_1_1B26C();
                MdProcCall(0, 0);
                osys->step = 15;
            }
            break;

        case 15:
            ret = MdProcCall(3, 5);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 4;
            }
            break;

        case 16:
            if (HuAudSStreamStatGet(lbl_1_bss_654) == 0) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(0x20));
                osys->step = 13;
            }
            break;
    }
}

// NONMATCHING: only scratch/local register choices differ
void fn_1_2D20(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS *mess = sys->mess;
    int ret;
    int prev;
    int next;
    int prevBoard;
    int nextBoard;
    int prevPos;
    int nextPos;
    int nextRow;
    GWDECASCORE *deca;

    switch (osys->step) {
        case 0:
            MdProcCall(0, 0);
            osys->step = 1;
            break;

        case 1:
            MdProcCall(2, 101);
            ret = MdProcCall(3, 3);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x17));
                osys->step = 2;
            }
            break;

        case 2:
            if (MdMessWinStatGet(mess, 0) == 0) {
                MdMessWinHomeClear(mess, 0);
                osys->step = 3;
            }
            break;

        case 3:
        case 4:
            ret = MdProcCall(2, 4);
            if (ret == 1) {
                MdProcCall(0, 0);
                if (osys->step == 3) {
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x18) + osys->sel2);
                }
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                osys->step = 5;
            }
            break;

        case 5:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel2, 20, 4);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel2 + 20] = 1;
            if (ret == 0 || ret == 1) {
                if (ret == 0) {
                    if (osys->sel2 != 0) {
                        prev = osys->sel2 - 1;
                    }
                    else {
                        prev = 3;
                    }
                    osys->sel2 = prev;
                }
                else {
                    if (osys->sel2 < 3) {
                        next = osys->sel2 + 1;
                    }
                    else {
                        next = 0;
                    }
                    osys->sel2 = next;
                }
                fn_1_A930(2);
                MdProcCall(2, 54);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x18) + osys->sel2);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 6;
            }
            else if (ret == 3) {
                model->ambMode[osys->sel2 + 20] = 2;
                if (osys->sel2 != 0) {
                    MdMessWinHomeClear(mess, 0);
                }
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(3);
                osys->step = 7;
            }
            break;

        case 6:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 11);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 7;
                sys->flowMode = 1;
            }
            break;

        case 7:
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel2 + 23);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->sel3 = 0;
                if (osys->sel2 == 0) {
                    MdMessWinMesSet(mess, 1, SYSHELP_MES(0x24));
                    osys->step = 8;
                }
                else if (osys->sel2 == 1) {
                    osys->step = 10;
                }
                else if (osys->sel2 == 2) {
                    osys->step = 21;
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x2E));
                }
                else {
                    MdMessWinMesSet(mess, 1, SYSHELP_MES(0xB));
                    osys->step = 26;
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x32));
                }
            }
            break;

        case 8:
            ret = fn_1_A7F8();
            if ((HuPadDStkRep[0] & 8) || (HuPadDStkRep[0] & 4)) {
                if (HuPadDStkRep[0] & 8) {
                    MdOptionCursorSet(&osys->sel3, 0, 0, 0);
                }
                else {
                    MdOptionCursorSet(&osys->sel3, 1, 0, 0);
                }
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(4);
                osys->step = 9;
            }
            break;

        case 9:
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionMgListWinUpdate(sys->sprite, osys->sel3, 0, 0);
            }
            else {
                MdProcCall(0, 0);
                osys->step = 29;
            }
            break;

        case 10:
            ret = MdProcCall(2, 6);
            if (ret == 1) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                MdProcCall(0, 0);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x4B) + osys->sel3);
                osys->step = 11;
            }
            break;

        case 11:
#ifdef TARGET_PC
            MdOptionWheelTouch(osys->sel3, 24, 2);
#endif
            ret = fn_1_A7F8();
            model->ambMode[osys->sel3 + 24] = 1;
            if (ret == 0 || ret == 1) {
                osys->sel3 ^= 1;
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x4B) + osys->sel3);
                fn_1_A930(2);
                MdProcCall(2, 56);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                MdProcCall(0, 0);
                osys->step = 12;
            }
            else if (ret == 3) {
                model->ambMode[osys->sel3 + 24] = 2;
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(3);
                MdProcCall(0, 0);
                osys->step = 13;
            }
            break;

        case 12:
            MdProcCall(2, 100);
            ret = MdProcCall(3, 13);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 3;
            }
            break;

        case 13:
            MdProcCall(2, 100);
            ret = MdProcCall(3, osys->sel3 + 30);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->sel4 = osys->unk14 = 0;
                if (osys->sel3 == 0) {
                    osys->step = 14;
                    MdMessWinMesSet(mess, 1, SYSHELP_MES(0x1F));
                    MdMessWinHomeClear(mess, 0);
                    MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(0x26), MPOPTION_MES(0x1D) + osys->sel4);
                }
                else {
                    osys->step = 16;
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x2A));
                }
            }
            break;

        case 14:
            ret = fn_1_A7F8();
            if (ret == 4 || ret == 5) {
                fn_1_A930(8);
                if (ret == 4) {
                    if (osys->sel4 != 0) {
                        prevBoard = osys->sel4 - 1;
                    }
                    else {
                        prevBoard = 7;
                    }
                    osys->sel4 = prevBoard;
                }
                else {
                    if (osys->sel4 < 7) {
                        nextBoard = osys->sel4 + 1;
                    }
                    else {
                        nextBoard = 0;
                    }
                    osys->sel4 = nextBoard;
                }
                MdOptionTrigSprSet(ret - 4);
                MdMessWinHomeClear(mess, 0);
                if (osys->sel4 < 7) {
                    if (osys->sel4 == 6 && !GW_UNLOCKED(GwCommon.w07Unlock)) {
                        MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(0x26), MPOPTION_MES(0x51));
                    }
                    else {
                        MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(0x26), MPOPTION_MES(0x1D) + osys->sel4);
                    }
                    MdOptionBoardRecordUpdate(sys->sprite, osys->sel4);
                }
                else {
                    MdMessWinMesSet(mess, 0, MPOPTION_MES(0x27));
                    MdOptionBoardTotalRecordUpdate(sys->sprite);
                }
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                osys->step = 15;
            }
            break;

        case 15:
            MdProcCall(2, 100);
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                if (osys->sel4 < 7) {
                    MdOptionBoardRecordUpdate(sys->sprite, osys->sel4);
                }
                else {
                    MdOptionBoardTotalRecordUpdate(sys->sprite);
                }
            }
            else {
                MdProcCall(0, 0);
                osys->step = 30;
            }
            break;

        case 16:
            ret = MdProcCall(2, 11);
            if (ret == 1) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                MdProcCall(0, 0);
                osys->step = 17;
            }
            break;

        case 17:
            ret = fn_1_A7F8();
            if (ret == 0) {
                osys->sel4--;
                if (osys->sel4 == -1) {
                    osys->sel4 = 3;
                }
                else if (osys->sel4 == 3) {
                    osys->sel4 = 6;
                }
                MdProcCall(2, 61);
                fn_1_A930(2);
            }
            else if (ret == 1) {
                osys->sel4++;
                if (osys->sel4 == 4) {
                    osys->sel4 = 0;
                }
                else if (osys->sel4 == 7) {
                    osys->sel4 = 4;
                }
                MdProcCall(2, 61);
                fn_1_A930(2);
            }
            else if (ret == 6) {
                osys->sel4 -= 4;
                if (osys->sel4 == -4) {
                    osys->sel4 = 4;
                }
                else if (osys->sel4 < 0) {
                    osys->sel4 += 7;
                }
                MdProcCall(2, 61);
                fn_1_A930(2);
            }
            else if (ret == 7) {
                osys->sel4 += 4;
                if (osys->sel4 == 7) {
                    osys->sel4 = 6;
                }
                else if (osys->sel4 > 6) {
                    osys->sel4 -= 7;
                }
                MdProcCall(2, 61);
                fn_1_A930(2);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                osys->step = 18;
            }
            else if (ret == 3) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                MdProcCall(0, 0);
                fn_1_A930(3);
                osys->step = 19;
            }
            break;

        case 18:
            MdProcCall(2, 100);
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionStoryRecordUpdate(sys->sprite);
            }
            else {
                MdProcCall(0, 0);
                osys->step = 30;
            }
            break;

        case 19:
            ret = MdProcCall(2, 100);
            if (ret == 1) {
                MdProcCall(0, 0);
                MdMessWinMesSet(mess, 1, SYSHELP_MES(0xB));
                MdOptionStoryTotalRecordUpdate(sys->sprite, osys->sel4);
                MdMessWinInsertMesSet(mess, 0, MPOPTION_MES(0x2B), osys->sel4);
                osys->step = 20;
            }
            break;

        case 20:
            ret = fn_1_A7F8();
            if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(4);
                MdOptionStoryRecordUpdate(sys->sprite);
                osys->step = 16;
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x2A));
            }
            break;

        case 21:
            ret = MdProcCall(2, 10);
            if (ret == 1) {
                MdMessWinMesSet(mess, 1, SYSHELP_MES(4));
                MdProcCall(0, 0);
                osys->step = 22;
            }
            break;

        case 22:
            ret = fn_1_A7F8();
            if (ret == 0 || ret == 1 || ret == 6 || ret == 7) {
                fn_1_A930(2);
                if (ret == 0) {
                    if (osys->sel3 % 5 != 0) {
                        prevPos = osys->sel3 - 1;
                    }
                    else {
                        prevPos = (osys->sel3 / 5) * 5 + 4;
                    }
                    osys->sel3 = prevPos;
                }
                else if (ret == 1) {
                    if (osys->sel3 % 5 < 4) {
                        nextPos = osys->sel3 + 1;
                    }
                    else {
                        nextPos = (osys->sel3 / 5) * 5;
                    }
                    osys->sel3 = nextPos;
                }
                else {
                    if (osys->sel3 < 5) {
                        nextRow = osys->sel3 + 5;
                    }
                    else {
                        nextRow = osys->sel3 - 5;
                    }
                    osys->sel3 = nextRow;
                }
                MdProcCall(2, 60);
            }
            else if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                fn_1_A930(4);
                osys->step = 23;
            }
            else if (ret == 3) {
                deca = &GwCommon.decaScore[osys->sel3];
                if (deca->charNo == -1) {
                    fn_1_A930(5);
                }
                else {
                    MdMessWinHomeClear(mess, 1);
                    MdMessWinHomeClear(mess, 0);
                    MdProcCall(0, 0);
                    fn_1_A930(3);
                    osys->step = 24;
                }
            }
            break;

        case 23:
            MdProcCall(2, 100);
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionDecaRecordUpdate(sys->sprite);
            }
            else {
                MdProcCall(0, 0);
                osys->step = 28;
            }
            break;

        case 24:
            ret = MdProcCall(2, 100);
            if (ret == 1) {
                u32 insMes[8] = { -1, -1, MPOPTION_MES(0x3F), -1, -1, -1, -1, -1 };

                insMes[0] = MdOptionDecaGetBestRecord(osys->sel3) + MESSNUM(0x10, 0x26);
                insMes[1] = GwCommon.decaScore[osys->sel3].charNo;
                MdMessWinMesSet(mess, 1, SYSHELP_MES(0xB));
                MdMessWinHomeClear(mess, 0);
                MdMessWinInsertMultiMesSet(mess, 0, MPOPTION_MES(0x2F), insMes);
                MdProcCall(0, 0);
                MdOptionDecaTotalRecordUpdate(sys->sprite, osys->sel3);
                osys->step = 25;
            }
            break;

        case 25:
            ret = fn_1_A7F8();
            if (ret == 2) {
                MdMessWinHomeClear(mess, 1);
                MdMessWinHomeClear(mess, 0);
                MdMessWinMesSet(mess, 0, MPOPTION_MES(0x2E));
                MdOptionDecaRecordUpdate(sys->sprite);
                fn_1_A930(4);
                osys->step = 21;
            }
            break;

        case 26:
            ret = fn_1_A7F8();
            if (ret == 2) {
                MdMessWinHomeClear(mess, 0);
                MdMessWinHomeClear(mess, 1);
                fn_1_A930(4);
                osys->step = 27;
            }
            break;

        case 27:
            ret = MdProcCall(4, 100);
            if (ret == 0) {
                MdOptionSdRecordUpdate(sys->sprite);
            }
            else {
                MdProcCall(0, 0);
                osys->step = 28;
            }
            break;

        case 28:
        case 29:
            ret = MdProcCall(3, 6);
            if (ret == 1) {
                MdProcCall(0, 0);
                if (osys->step == 29) {
                    osys->step = 4;
                }
                else {
                    osys->step = 3;
                }
            }
            break;

        case 30:
            ret = MdProcCall(3, 7);
            if (ret == 1) {
                MdProcCall(0, 0);
                osys->step = 10;
            }
            break;
    }
}

// proc 0: reset the working data of the procs below
BOOL fn_1_4768(int param)
{
    osys->procInit = 0;
    osys->unk3E8 = 0;
    osys->unk418 = 0;
    osys->unk41C = 0;
    osys->unk3EC = 0;
    osys->oscTime[0] = 0.0f;
    osys->oscTime[1] = 0.0f;
    osys->oscTime[2] = 0.0f;
    osys->oscTime[3] = 0.0f;
    osys->oscT[0] = 0.0f;
    osys->oscT[1] = 0.0f;
    osys->oscT[2] = 0.0f;
    osys->oscT[3] = 0.0f;
    osys->unk420[0] = 0.0f;
    osys->unk420[1] = 0.0f;
    osys->unk420[2] = 0.0f;
    osys->unk420[3] = 0.0f;
    osys->unk420[4] = 0.0f;
    osys->unk420[5] = 0.0f;
    osys->unk420[6] = 0.0f;
    osys->unk420[7] = 0.0f;
    osys->unk420[8] = 0.0f;
    osys->unk420[9] = 0.0f;
    osys->unk420[10] = 0.0f;
    osys->unk420[11] = 0.0f;
    osys->unk450 = 0;
    osys->unk454[0] = 0.0f;
    osys->unk454[1] = 0.0f;
    osys->unk454[2] = 0.0f;
    osys->unk454[3] = 0.0f;
    return FALSE;
}

// proc 1: zoom the camera out and bring the option models in
BOOL fn_1_4A88(int param)
{
    typedef struct {
        HuVecF center;
        HuVecF hvr;
    } CAMVIEW;
    static CAMVIEW camView[2];

    HuVecF out;
    HuVecF center1;
    HuVecF center2;
    HuVecF center3;
    HuVecF center4;
    float t;
    float ang;
    MDCAMERA_WORK *camera;
    MDCAMERA *cam;
    MDMODEL_WORK *model;
    float scale;
    float cosT;
    float sinT;
    int i;
    HuVecF *center1P;
    HuVecF *center2P;
    HuVecF *center3P;
    HuVecF *center4P;

    camera = sys->camera;
    cam = camera->camera;
    model = sysP->model;
    scale = osys->unk3E0;
    if (osys->procInit == 0) {
        camView[0].center = cam->center;
        camView[0].hvr.x = cam->hvr.x;
        camView[0].hvr.y = cam->hvr.y;
        camView[0].hvr.z = 3375.0f;
        camView[1].center.x = 0.0f;
        camView[1].center.y = -50.0f;
        camView[1].center.z = 0.0f;
        camView[1].hvr.x = 90.0f;
        camView[1].hvr.y = 25.0f;
        camView[1].hvr.z = 2550.0f;
        osys->procInit = 1;
    }
    MdMathOscillate(MDMATH_OSC_90, &osys->oscTime[0], &osys->oscT[0], 120.0f);
    MdMathLerp(&cam->center.x, camView[0].center.x, camView[1].center.x, osys->oscT[0]);
    MdMathLerp(&cam->center.y, camView[0].center.y, camView[1].center.y, osys->oscT[0]);
    MdMathLerp(&cam->center.z, camView[0].center.z, camView[1].center.z, osys->oscT[0]);
    MdMathLerp(&cam->hvr.x, camView[0].hvr.x, camView[1].hvr.x, osys->oscT[0]);
    MdMathLerp(&cam->hvr.y, camView[0].hvr.y, camView[1].hvr.y, osys->oscT[0]);
    MdMathLerp(&cam->hvr.z, camView[0].hvr.z, camView[1].hvr.z, osys->oscT[0]);
    MdMathLerp(&t, 0.0f, 1.0f, osys->oscT[0]);
    Hu3DModelScaleSet(model->mdlId[1], scale, scale, scale);
    Hu3DModelScaleSet(model->mdlId[2], t * scale, t * scale, t * scale);
    MdMathLerp(&ang, 135.0f, 135.0f, osys->oscT[0]);
    center1 = *model->posP[2];
    center1P = &center1;
    MdMathPolarCoord(&out, center1P, 700.0f, 700.0f, t * scale, ang);
    Hu3DModelScaleSet(model->mdlId[3], t, t, t);
    Hu3DModelPosSetV(model->mdlId[3], &out);
    MdMathLerp(&ang, 110.0f, 110.0f, osys->oscT[0]);
    center2 = *model->posP[2];
    center2P = &center2;
    MdMathPolarCoord(&out, center2P, 250.0f, 250.0f, t * scale, ang);
    Hu3DModelScaleSet(model->mdlId[4], t, t, t);
    Hu3DModelPosSetV(model->mdlId[4], &out);
    MdMathLerp(&ang, 310.0f, 310.0f, osys->oscT[0]);
    center3 = *model->posP[2];
    center3P = &center3;
    MdMathPolarCoord(&out, center3P, 400.0f, 400.0f, t * scale, ang);
    Hu3DModelScaleSet(model->mdlId[5], t, t, t);
    Hu3DModelPosSetV(model->mdlId[5], &out);
    MdMathLerp(&ang, 260.0f, 260.0f, osys->oscT[0]);
    center4 = *model->posP[2];
    center4P = &center4;
    MdMathPolarCoord(&out, center4P, 550.0f, 550.0f, t * scale, ang);
    Hu3DModelScaleSet(model->mdlId[6], t, t, t);
    Hu3DModelPosSetV(model->mdlId[6], &out);
    MdMathOscillate(MDMATH_OSC_180, &osys->oscTime[1], &osys->oscT[1], 120.0f);
    cosT = HuCos(360.0f * osys->oscT[0]);
    sinT = HuSin(360.0f * osys->oscT[0]);
    {
        HuVecF pos2D = { 0.0f, 0.0f, 1280.0f };
        HuVecF *pos2DP;

        pos2D.x = 288.0f - 232.0f * osys->oscT[0] * cosT;
        pos2D.y = (230.0f - 100.0f * osys->oscT[1]) + 170.0f * osys->oscT[0] + 232.0f * osys->oscT[0] * sinT;
        pos2DP = &pos2D;
        out = *pos2DP;
    }
    Hu3D2Dto3D(&out, camera->camera[MDCAMERA_GUIDE].bit, &out);
    Hu3DModelPosSetV(model->mdlId[0], &out);
    Hu3DModelScaleSet(model->mdlId[0], osys->oscT[0], osys->oscT[0], osys->oscT[0]);
    if (osys->oscTime[0] >= 1.0f) {
        osys->unk3D8 = 1;
        osys->unk398 = 1;
        for (i = 0; i < 4; i++) {
            osys->mdlPos[i] = *model->posP[i + 3];
        }
        return TRUE;
    }
    return FALSE;
}

// proc 2: move/scale the focus model for the screen transitions (mode < 0x32: in, 0x32..0x3D: switch, >= 0x64: out)
BOOL fn_1_5320(int mode)
{
    MDCAMERA_WORK *camera;
    MDMODEL_WORK *model;
    HuVecF *pos;
    HuVecF *rot;
    HuVecF *scale;
    HuVecF in;
    HuVecF out;

    camera = sys->camera;
    model = sys->model;
    pos = model->posP[MDOPT_MDL_FOCUS];
    rot = model->rotP[MDOPT_MDL_FOCUS];
    scale = model->scaleP[MDOPT_MDL_FOCUS];
    if (osys->procInit == 0) {
        if (mode < 0x32) {
            if (mode == 0) {
                *pos = *model->posP[osys->sel + 3];
            }
            else if (mode == 1) {
                *pos = *model->posP[osys->sel2 + 8];
            }
            else if (mode == 2) {
                *pos = *model->posP[osys->sel2 + 13];
            }
            else if (mode == 3) {
                *pos = *model->posP[osys->sel2 + 15];
            }
            else if (mode == 4) {
                *pos = *model->posP[osys->sel2 + 20];
            }
            else if (mode == 5) {
                *pos = *model->posP[osys->sel3 + 17];
            }
            else if (mode == 6) {
                *pos = *model->posP[osys->sel3 + 24];
            }
            if (mode == 0) {
                if (osys->sel == 0) {
                    pos->x += 100.0f;
                }
                else {
                    pos->x -= 100.0f;
                }
                pos->y += 100.0f;
            }
            else {
                pos->x -= 50.0f;
                pos->y += 50.0f;
            }
            rot->x = 0.0f;
            rot->y = 0.0f;
            rot->z = 0.0f;
            scale->x = 0.0f;
            scale->y = 0.0f;
            scale->z = 0.0f;
            Hu3DModelAttrReset(model->mdlId[MDOPT_MDL_FOCUS], HU3D_ATTR_DISPOFF);
        }
        osys->procInit = 1;
    }
    if (mode >= 100) {
        MdMathOscillate(MDMATH_OSC_90, &osys->oscTime[0], &osys->oscT[0], 15.0f);
        if (mode == 101) {
            if (osys->sel == 0) {
                MdMathLerp(&scale->x, -1.0f, 0.0f, osys->oscT[0]);
                MdMathLerp(&scale->y, 1.0f, 0.0f, osys->oscT[0]);
                MdMathLerp(&scale->z, 1.0f, 0.0f, osys->oscT[0]);
            }
            else {
                MdMathLerpScale(scale, 1.0f, 0.0f, osys->oscT[0]);
            }
        }
        else {
            MdMathLerpScale(scale, 0.4f, 0.0f, osys->oscT[0]);
        }
    }
    else if (mode >= 0x32) {
        if (mode == 0x32) {
            *pos = *model->posP[osys->sel + 3];
            if (osys->sel == 0) {
                scale->x = -1.0f;
                scale->y = 1.0f;
                scale->z = 1.0f;
            }
            else {
                scale->x = 1.0f;
                scale->y = 1.0f;
                scale->z = 1.0f;
            }
        }
        else if (mode == 0x33) {
            *pos = *model->posP[osys->sel2 + 8];
        }
        else if (mode == 0x34) {
            *pos = *model->posP[osys->sel2 + 13];
        }
        else if (mode == 0x35) {
            *pos = *model->posP[osys->sel2 + 15];
        }
        else if (mode == 0x36) {
            *pos = *model->posP[osys->sel2 + 20];
        }
        else if (mode == 0x37) {
            *pos = *model->posP[osys->sel3 + 17];
        }
        else if (mode == 0x38) {
            *pos = *model->posP[osys->sel3 + 24];
        }
        else if (mode == 0x3C) {
            HuVecF v = { 0.0f, 0.0f, 1500.0f };
            HuVecF *vP;

            v.x = 64.0f + 96.0f * (osys->sel3 % 5);
            v.y = 128.0f + 126.0f * (osys->sel3 / 5);
            vP = &v;
            in = *vP;
            Hu3D2Dto3D(&in, camera->camera[0].bit, &out);
            *pos = out;
        }
        else if (mode == 0x3D) {
            HuVecF v = { 0.0f, 0.0f, 1500.0f };
            HuVecF *vP;

            v.x = 108.0f + 96.0f * (osys->sel4 % 4) + 48.0f * (osys->sel4 / 4);
            v.y = 144.0f + 126.0f * (osys->sel4 / 4);
            vP = &v;
            in = *vP;
            Hu3D2Dto3D(&in, camera->camera[0].bit, &out);
            *pos = out;
        }
        if (mode == 0x32) {
            if (osys->sel == 0) {
                pos->x += 100.0f;
            }
            else {
                pos->x -= 100.0f;
            }
            pos->y += 100.0f;
        }
        else if (mode <= 0x38) {
            pos->x -= 50.0f;
            pos->y += 50.0f;
        }
    }
    else {
        if (mode == 10) {
            HuVecF v = { 0.0f, 0.0f, 1500.0f };
            HuVecF *vP;

            v.x = 64.0f + 96.0f * (osys->sel3 % 5);
            v.y = 128.0f + 126.0f * (osys->sel3 / 5);
            vP = &v;
            in = *vP;
            Hu3D2Dto3D(&in, camera->camera[0].bit, &out);
            *pos = out;
        }
        else if (mode == 11) {
            HuVecF v = { 0.0f, 0.0f, 1500.0f };
            HuVecF *vP;

            v.x = 108.0f + 96.0f * (osys->sel4 % 4) + 48.0f * (osys->sel4 / 4);
            v.y = 144.0f + 126.0f * (osys->sel4 / 4);
            vP = &v;
            in = *vP;
            Hu3D2Dto3D(&in, camera->camera[0].bit, &out);
            *pos = out;
        }
        MdMathOscillate(MDMATH_OSC_90, &osys->oscTime[0], &osys->oscT[0], 15.0f);
        MdMathOscillate(MDMATH_OSC_180, &osys->oscTime[1], &osys->oscT[1], 15.0f);
        if (mode == 0) {
            if (osys->sel != 0) {
                MdMathLerpScaleOfs(scale, 0.0f, 1.0f, osys->oscT[0], 2.0f * osys->oscT[1]);
            }
            else {
                MdMathLerpOfs(&scale->x, 0.0f, -1.0f, osys->oscT[0], 2.0f * osys->oscT[1]);
                MdMathLerpOfs(&scale->y, 0.0f, 1.0f, osys->oscT[0], 2.0f * osys->oscT[1]);
                MdMathLerpOfs(&scale->z, 0.0f, 1.0f, osys->oscT[0], 2.0f * osys->oscT[1]);
            }
        }
        else {
            MdMathLerpScaleOfs(scale, 0.0f, 0.4f, osys->oscT[0], 2.0f * osys->oscT[1]);
        }
    }
    if (osys->oscTime[0] >= 1.0f) {
        if (mode >= 100) {
            Hu3DModelAttrSet(model->mdlId[MDOPT_MDL_FOCUS], HU3D_ATTR_DISPOFF);
        }
        return TRUE;
    }
    return FALSE;
}

// proc 3: big transition between the option menu models (orbit/zoom animations, arg 0..31)
// NONMATCHING: only scratch registers and the rodata labels differ; msmSysSetOutputMode/HuAudSStreamAllFadeOut results are kept in the original (mr)
BOOL fn_1_6328(int mode)
{
    HuVecF polar;
    HuVecF dir;
    HuVecF center0;
    HuVecF center1;
    HuVecF center2;
    HuVecF center3;
    HuVecF center4;
    HuVecF center5;
    HuVecF center6;
    HuVecF center7;
    HuVecF center8;
    HuVecF center9;
    HuVecF center10;
    HuVecF center11;
    HuVecF center12;
    HuVecF center13;
    HuVecF center14;
    HuVecF center15;
    HuVecF center16;
    HuVecF center17;
    HuVecF center18;
    MDCAMERA_WORK *camera;
    MDMODEL_WORK *model;
    HuVecF *pos;
    HuVecF *rot;
    HuVecF *scale;
    float ang;
    float rad;
    HuVecF *cp0;
    HuVecF *cp1;
    HuVecF *cp2;
    HuVecF *cp3;
    HuVecF *cp4;
    HuVecF *cp5;
    HuVecF *cp6;
    HuVecF *cp7;
    HuVecF *cp8;
    HuVecF *cp9;
    HuVecF *cp10;
    HuVecF *cp11;
    HuVecF *cp12;
    HuVecF *cp13;
    HuVecF *cp14;
    HuVecF *cp15;
    HuVecF *cp16;
    HuVecF *cp17;
    HuVecF *cp18;
    float f31;
    float f30;
    float f29;
    float f28;
    int idx;
    int i;
    int ret;
    int procRet;

    ret = 0;
    procRet = 0;
    camera = sys->camera;
    model = sys->model;
    pos = model->posP[osys->sel + 3];
    rot = model->rotP[osys->sel + 3];
    scale = model->scaleP[osys->sel + 3];
    if (osys->unk418 == 0) {
        switch (mode) {
            case 0:
            case 4:
                sys->unk3DC = 1;
                MdSpriteFadeDispSet(1);
                for (i = 0; i < 5; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 8], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 8], pos);
                    Hu3DModelScaleSet(model->mdlId[i + 8], 0.5f, 0.5f, 0.5f);
                }
                break;
            case 1:
                MdOptionCapsuleOrbitOutSet(osys->sel2 + 13);
                sys->unk3DC = 2;
                MdSpriteFadeDispSet(1);
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 13], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 13], pos);
                    Hu3DModelScaleSet(model->mdlId[i + 13], 0.5f, 0.5f, 0.5f);
                }
                break;
            case 2:
            case 5:
                sys->unk3DC = 3;
                MdSpriteFadeDispSet(1);
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 15], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 15], pos);
                    Hu3DModelScaleSet(model->mdlId[i + 15], 0.5f, 0.5f, 0.5f);
                }
                break;
            case 3:
            case 6:
                sys->unk3DC = 4;
                MdSpriteFadeDispSet(1);
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 20], pos);
                    Hu3DModelScaleSet(model->mdlId[i + 20], 0.5f, 0.5f, 0.5f);
                }
                break;
            case 7:
                MdSpriteFadeDispSet(1);
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 24], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 24], pos);
                    Hu3DModelScaleSet(model->mdlId[i + 24], 0.5f, 0.5f, 0.5f);
                }
                break;
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                idx = mode - 14;
                lbl_1_bss_1C.pos = *model->posP[idx + 8];
                PSVECSubtract(model->posP[3], model->posP[idx + 8], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 19:
            case 20:
                idx = mode - 19;
                lbl_1_bss_1C.pos = *model->posP[idx + 13];
                PSVECSubtract(model->posP[4], model->posP[idx + 13], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 21:
            case 22:
                idx = mode - 21;
                lbl_1_bss_1C.pos = *model->posP[idx + 15];
                PSVECSubtract(model->posP[5], model->posP[idx + 15], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 27:
            case 28:
            case 29:
                idx = mode - 27;
                lbl_1_bss_1C.pos = *model->posP[idx + 17];
                PSVECSubtract(model->posP[5], model->posP[idx + 17], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 23:
            case 24:
            case 25:
            case 26:
                idx = mode - 23;
                lbl_1_bss_1C.pos = *model->posP[idx + 20];
                PSVECSubtract(model->posP[6], model->posP[idx + 20], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 30:
            case 31:
                idx = mode - 30;
                lbl_1_bss_1C.pos = *model->posP[idx + 24];
                PSVECSubtract(model->posP[6], model->posP[idx + 24], &lbl_1_bss_1C.dir);
                fn_1_A930(10);
                break;
            case 12:
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 15], HU3D_ATTR_DISPOFF);
                }
                break;
            case 13:
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrReset(model->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                }
                break;
        }
        osys->unk418 = 1;
    }
    if (mode >= 0 && mode <= 3) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        idx = mode;
        PSVECSubtract(&Hu3DCamera[0].target, &Hu3DCamera[0].pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 1000.0f);
        PSVECAdd(&dir, &Hu3DCamera[0].pos, &dir);
        dir.y += 50.0f;
        MdMathLerp(&pos->x, osys->mdlPos[idx].x, dir.x, osys->unk420[6]);
        MdMathLerp(&pos->y, osys->mdlPos[idx].y, dir.y, osys->unk420[6]);
        MdMathLerp(&pos->z, osys->mdlPos[idx].z, dir.z, osys->unk420[6]);
    }
    else if (mode == 4 || mode == 5 || mode == 6 || mode == 7 || mode == 12 || mode == 13) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
    }
    else if (mode >= 8 && mode <= 11) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        idx = mode - 8;
        PSVECSubtract(&Hu3DCamera[0].target, &Hu3DCamera[0].pos, &dir);
        PSVECNormalize(&dir, &dir);
        PSVECScale(&dir, &dir, 1000.0f);
        dir.y += 50.0f;
        PSVECAdd(&dir, &Hu3DCamera[0].pos, &dir);
        MdMathLerp(&pos->x, dir.x, osys->mdlPos[idx].x, osys->unk420[6]);
        MdMathLerp(&pos->y, dir.y, osys->mdlPos[idx].y, osys->unk420[6]);
        MdMathLerp(&pos->z, dir.z, osys->mdlPos[idx].z, osys->unk420[6]);
    }
    else if (mode >= 14 && mode <= 18) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 14;
        for (i = 0; i < 5; i++) {
            if (i == idx) {
                if (i == 0 || i == 4) {
                    f31 = 200.0f;
                    f30 = 600.0f;
                    f29 = 0.0f;
                }
                else if (i == 1 || i == 3) {
                    f31 = 250.0f;
                    f30 = 450.0f;
                    f29 = -400.0f;
                }
                else {
                    f31 = 300.0f;
                    f30 = 400.0f;
                    f29 = -500.0f;
                }
                model->posP[i + 8]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
                model->posP[i + 8]->y = lbl_1_bss_1C.pos.y + f31 * osys->unk420[8];
                model->posP[i + 8]->z = lbl_1_bss_1C.pos.z + f30 * osys->unk420[8] + f29 * osys->unk420[0];
                if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
                    if (i == 0 || i == 4) {
                        MdOptionWaveEffectSet(1, 0);
                    }
                    if (i == 1 || i == 3) {
                        MdOptionWaveEffectSet(1, 1);
                    }
                    else {
                        MdOptionWaveEffectSet(1, 2);
                    }
                }
                if (osys->unk420[0] > 0.7f) {
                    Hu3DModelAttrSet(model->mdlId[i + 8], HU3D_ATTR_DISPOFF);
                    procRet = MdProcCall(4, 0);
                    if (sys->optionMode == 0) {
                        MdOptionMgListUpdate(sys->sprite);
                    }
                    MdOptionMgListWinUpdate(sys->sprite, osys->sel2, 0, 0);
                }
            }
            else {
                if (i < idx) {
                    MdMathLerp(&ang, 90.0f + 45.0f * i, 0.0f, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 90.0f + 45.0f * i, 360.0f, osys->unk420[6]);
                }
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 8], rad, rad, rad);
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center0 = *pos;
                cp0 = &center0;
                MdMathPolarCoord(&polar, cp0, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 8], &polar);
            }
        }
    }
    else if (mode >= 19 && mode <= 20) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 19;
        model->posP[idx + 13]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
        model->posP[idx + 13]->y = lbl_1_bss_1C.pos.y + 200.0f * osys->unk420[8];
        model->posP[idx + 13]->z = lbl_1_bss_1C.pos.z + 600.0f * osys->unk420[8];
        if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
            MdModelRumbleSet(idx);
            MdOptionCapsuleOrbitOutSet(idx + 13);
            if (idx == 0) {
                Hu3DModelAttrReset(model->mdlId[4], 0x40000002);
            }
            else {
                Hu3DModelAttrSet(model->mdlId[4], 0x40000002);
            }
            MdOptionWaveEffectSet(2, 0);
        }
    }
    else if (mode >= 21 && mode <= 22) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 21;
        for (i = 0; i < 2; i++) {
            model->posP[idx + 15]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
            model->posP[idx + 15]->y = lbl_1_bss_1C.pos.y + 200.0f * osys->unk420[8];
            model->posP[idx + 15]->z = lbl_1_bss_1C.pos.z + 600.0f * osys->unk420[8];
            if (i == idx) {
                if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
                    MdOptionWaveEffectSet(3, 0);
                }
                if (osys->unk420[0] > 0.7f) {
                    Hu3DModelAttrSet(model->mdlId[i + 15], HU3D_ATTR_DISPOFF);
                    if (mode == 22) {
                        procRet = MdProcCall(4, 0);
                        if (idx == 1 && sys->optionMode == 0) {
                            MdOptionMgListUpdate(sys->sprite);
                        }
                        MdOptionMgListWinUpdate(sys->sprite, 0, 0, 0);
                    }
                }
            }
            else {
                if (i < idx) {
                    MdMathLerp(&ang, 90.0f + 180.0f * i, 0.0f, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 90.0f + 180.0f * i, 360.0f, osys->unk420[6]);
                }
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center1 = *pos;
                cp1 = &center1;
                MdMathPolarCoord(&polar, cp1, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 15], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 15], rad, rad, rad);
            }
        }
        if (mode == 21 && osys->unk420[0] > 0.5f) {
            MdMathOscillate(1, &osys->unk420[3], &osys->unk420[9], 40.0f);
            for (i = 0; i < 3; i++) {
                MdMathLerp(&ang, 0.0f, 90.0f + 90.0f * i, osys->unk420[9]);
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[9]);
                center2 = *pos;
                cp2 = &center2;
                MdMathPolarCoord(&polar, cp2, 180.0f, 180.0f, rad, ang);
                Hu3DModelAttrReset(model->mdlId[i + 17], HU3D_ATTR_DISPOFF);
                Hu3DModelPosSetV(model->mdlId[i + 17], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[9]);
                Hu3DModelScaleSet(model->mdlId[i + 17], rad, rad, rad);
            }
        }
    }
    else if (mode >= 27 && mode <= 29) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 27;
        if (idx != 1) {
            f31 = 200.0f;
            f30 = 600.0f;
            f29 = 0.0f;
            f28 = 0.0f;
        }
        else {
            f31 = 320.0f;
            f30 = 280.0f;
            f29 = -370.0f;
            f28 = -160.0f;
        }
        if (sys->waveActiveF == 0) {
            if (osys->unk420[0] > 0.5f && idx != 1) {
                GwCommon.soundOutputMode = osys->sel3;
                MdModelSoundTypeSet(GwCommon.soundOutputMode);
                msmSysSetOutputMode(GwCommon.soundOutputMode);
                if (GwCommon.soundOutputMode == 0) {
                    OSSetSoundMode(0);
                }
                else {
                    OSSetSoundMode(1);
                }
                MdOptionCapsuleOrbitOutSet(idx + 17);
                MdOptionWaveEffectSet(3, 0);
            }
            else if (osys->unk420[0] > 0.4f && idx == 1) {
                GwCommon.soundOutputMode = osys->sel3;
                MdModelSoundTypeSet(GwCommon.soundOutputMode);
                msmSysSetOutputMode(GwCommon.soundOutputMode);
                if (GwCommon.soundOutputMode == 0) {
                    OSSetSoundMode(0);
                }
                else {
                    OSSetSoundMode(1);
                }
                MdOptionCapsuleOrbitOutSet(idx + 17);
                MdOptionWaveEffectSet(3, 1);
            }
        }
        model->posP[idx + 17]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
        model->posP[idx + 17]->y = lbl_1_bss_1C.pos.y + f31 * osys->unk420[8] + f28 * osys->unk420[7];
        model->posP[idx + 17]->z = lbl_1_bss_1C.pos.z + f30 * osys->unk420[8] + f29 * osys->unk420[7];
        if (mode == 27) {
            model->posP[18]->x = 100.0f * osys->unk420[7];
        }
        if (mode == 29) {
            model->posP[18]->x = -100.0f * osys->unk420[7];
        }
    }
    else if (mode >= 23 && mode <= 26) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 23;
        for (i = 0; i < 4; i++) {
            if (i == idx) {
                if (i == 0 || i == 3) {
                    f31 = 200.0f;
                    f30 = 600.0f;
                    f29 = 0.0f;
                }
                else {
                    f31 = 250.0f;
                    f30 = 450.0f;
                    f29 = -400.0f;
                }
                model->posP[i + 20]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
                model->posP[i + 20]->y = lbl_1_bss_1C.pos.y + f31 * osys->unk420[8];
                model->posP[i + 20]->z = lbl_1_bss_1C.pos.z + f29 * osys->unk420[0] + f30 * osys->unk420[8];
                if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
                    if (i == 0 || i == 3) {
                        MdOptionWaveEffectSet(4, 0);
                    }
                    else {
                        MdOptionWaveEffectSet(4, 1);
                    }
                }
                if (osys->unk420[0] > 0.7f) {
                    if (idx != 1) {
                        procRet = MdProcCall(4, 0);
                        if (idx == 0) {
                            if (sys->optionMode == 0) {
                                MdOptionMgListUpdate(sys->sprite);
                            }
                            MdOptionMgListWinUpdate(sys->sprite, 0, 0, 0);
                        }
                        if (idx == 2) {
                            MdOptionDecaRecordUpdate(sys->sprite);
                        }
                        if (idx == 3) {
                            MdOptionSdRecordUpdate(sys->sprite);
                        }
                    }
                    Hu3DModelAttrSet(model->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                }
            }
            else {
                if (i < idx) {
                    MdMathLerp(&ang, 90.0f + 60.0f * i, 0.0f, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 90.0f + 60.0f * i, 360.0f, osys->unk420[6]);
                }
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center3 = *pos;
                cp3 = &center3;
                MdMathPolarCoord(&polar, cp3, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 20], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 20], rad, rad, rad);
            }
        }
        if (mode == 24) {
            if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
                MdOptionWaveEffectSet(4, 0);
            }
            if (osys->unk420[0] > 0.7f) {
                MdMathOscillate(1, &osys->unk420[3], &osys->unk420[9], 40.0f);
                for (i = 0; i < 2; i++) {
                    MdMathLerp(&ang, 0.0f, 90.0f + 180.0f * i, osys->unk420[9]);
                    MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[9]);
                    center4 = *pos;
                    cp4 = &center4;
                    MdMathPolarCoord(&polar, cp4, 180.0f, 180.0f, rad, ang);
                    Hu3DModelAttrReset(model->mdlId[i + 24], HU3D_ATTR_DISPOFF);
                    Hu3DModelPosSetV(model->mdlId[i + 24], &polar);
                    MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[9]);
                    Hu3DModelScaleSet(model->mdlId[i + 24], rad, rad, rad);
                }
            }
        }
    }
    else if (mode >= 30 && mode <= 31) {
        MdMathOscillate(1, &osys->unk420[0], &osys->unk420[6], 40.0f);
        MdMathOscillate(3, &osys->unk420[1], &osys->unk420[7], 40.0f);
        MdMathOscillate(4, &osys->unk420[2], &osys->unk420[8], 40.0f);
        idx = mode - 30;
        for (i = 0; i < 2; i++) {
            if (i == idx) {
                model->posP[idx + 24]->x = lbl_1_bss_1C.pos.x + lbl_1_bss_1C.dir.x * osys->unk420[7];
                model->posP[idx + 24]->y = lbl_1_bss_1C.pos.y + 200.0f * osys->unk420[8];
                model->posP[idx + 24]->z = lbl_1_bss_1C.pos.z + 600.0f * osys->unk420[8];
            }
            else {
                if (i < idx) {
                    MdMathLerp(&ang, 90.0f + 180.0f * i, 0.0f, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 90.0f + 180.0f * i, 360.0f, osys->unk420[6]);
                }
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center5 = *pos;
                cp5 = &center5;
                MdMathPolarCoord(&polar, cp5, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 24], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 24], rad, rad, rad);
            }
        }
        if (osys->unk420[0] > 0.5f && sys->waveActiveF == 0) {
            MdOptionWaveEffectSet(4, 0);
        }
        if (osys->unk420[0] > 0.7f) {
            Hu3DModelAttrSet(model->mdlId[idx + 24], HU3D_ATTR_DISPOFF);
            procRet = MdProcCall(4, 0);
            if (idx == 0) {
                MdOptionBoardRecordUpdate(sys->sprite, 0);
            }
            if (idx == 1) {
                MdOptionStoryRecordUpdate(sys->sprite);
            }
        }
    }
    switch (mode) {
        case 0:
        case 4:
            for (i = 0; i < 5; i++) {
                if (mode == 0) {
                    MdMathLerp(&ang, 12.5f, 90.0f + 45.0f * i, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 360.0f, 90.0f + 45.0f * i, osys->unk420[6]);
                }
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center6 = *pos;
                cp6 = &center6;
                MdMathPolarCoord(&polar, cp6, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 8], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 8], rad, rad, rad);
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 5.0f, 90.0f + 180.0f * i, osys->unk420[6]);
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center7 = *pos;
                cp7 = &center7;
                MdMathPolarCoord(&polar, cp7, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 13], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 13], rad, rad, rad);
            }
            break;
        case 2:
        case 5:
            for (i = 0; i < 2; i++) {
                if (mode == 2) {
                    MdMathLerp(&ang, -5.0f, 90.0f + 180.0f * i, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 360.0f, 90.0f + 180.0f * i, osys->unk420[6]);
                }
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center8 = *pos;
                cp8 = &center8;
                MdMathPolarCoord(&polar, cp8, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 15], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 15], rad, rad, rad);
            }
            break;
        case 3:
        case 6:
            for (i = 0; i < 4; i++) {
                if (mode == 3) {
                    MdMathLerp(&ang, -20.0f, 90.0f + 60.0f * i, osys->unk420[6]);
                }
                else {
                    MdMathLerp(&ang, 360.0f, 90.0f + 60.0f * i, osys->unk420[6]);
                }
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center9 = *pos;
                cp9 = &center9;
                MdMathPolarCoord(&polar, cp9, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 20], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 20], rad, rad, rad);
            }
            break;
        case 7:
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 360.0f, 90.0f + 180.0f * i, osys->unk420[6]);
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center10 = *pos;
                cp10 = &center10;
                MdMathPolarCoord(&polar, cp10, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 24], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 24], rad, rad, rad);
            }
            break;
        case 8:
            for (i = 0; i < 5; i++) {
                MdMathLerp(&ang, 90.0f + 45.0f * i, 12.5f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.6f, osys->unk420[0]);
                center11 = *pos;
                cp11 = &center11;
                MdMathPolarCoord(&polar, cp11, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 8], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 8], rad, rad, rad);
            }
            break;
        case 9:
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 90.0f + 180.0f * i, 5.0f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.6f, osys->unk420[0]);
                center12 = *pos;
                cp12 = &center12;
                MdMathPolarCoord(&polar, cp12, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 13], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 13], rad, rad, rad);
            }
            break;
        case 10:
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 90.0f + 180.0f * i, -5.0f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.6f, osys->unk420[0]);
                center13 = *pos;
                cp13 = &center13;
                MdMathPolarCoord(&polar, cp13, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 15], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 15], rad, rad, rad);
            }
            break;
        case 11:
            for (i = 0; i < 4; i++) {
                MdMathLerp(&ang, 90.0f + 60.0f * i, -10.0f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.6f, osys->unk420[0]);
                center14 = *pos;
                cp14 = &center14;
                MdMathPolarCoord(&polar, cp14, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 20], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 20], rad, rad, rad);
            }
            break;
        case 12:
            for (i = 0; i < 3; i++) {
                MdMathLerp(&ang, 90.0f + 90.0f * i, 0.0f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center15 = *pos;
                cp15 = &center15;
                MdMathPolarCoord(&polar, cp15, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 17], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 17], rad, rad, rad);
            }
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 360.0f, 90.0f + 180.0f * i, osys->unk420[6]);
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center16 = *pos;
                cp16 = &center16;
                MdMathPolarCoord(&polar, cp16, 180.0f, 180.0f, 1.0f, ang); // ORIGINAL BUG: the radius computed above is not used. NONMATCHING (harmless): the original loads 1.0 with lfs, we get lfd because the prototype takes double; same value 1.0
                Hu3DModelPosSetV(model->mdlId[i + 15], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 15], rad, rad, rad);
            }
            break;
        case 13:
            for (i = 0; i < 2; i++) {
                MdMathLerp(&ang, 90.0f + 180.0f * i, 0.0f, osys->unk420[6]);
                MdMathLerp(&rad, 1.0f, 0.8f, osys->unk420[0]);
                center17 = *pos;
                cp17 = &center17;
                MdMathPolarCoord(&polar, cp17, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 24], &polar);
                MdMathLerp(&rad, 0.5f, 0.32f, osys->unk420[0]);
                Hu3DModelScaleSet(model->mdlId[i + 24], rad, rad, rad);
            }
            for (i = 0; i < 4; i++) {
                MdMathLerp(&ang, 360.0f, 90.0f + 60.0f * i, osys->unk420[6]);
                MdMathLerp(&rad, 0.8f, 1.0f, osys->unk420[6]);
                center18 = *pos;
                cp18 = &center18;
                MdMathPolarCoord(&polar, cp18, 180.0f, 180.0f, rad, ang);
                Hu3DModelPosSetV(model->mdlId[i + 20], &polar);
                MdMathLerp(&rad, 0.32f, 0.5f, osys->unk420[6]);
                Hu3DModelScaleSet(model->mdlId[i + 20], rad, rad, rad);
            }
            break;
    }
    if (osys->unk420[0] >= 1.0f) {
        if ((mode >= 14 && mode <= 18) || mode == 22 || mode == 30 || mode == 31 || mode == 23 || mode == 25 || mode == 26) {
            if (procRet != 0) {
                if (mode == 22) {
                    HuAudSStreamAllFadeOut(100);
                }
                ret = 1;
                osys->unk50C = 1;
            }
        }
        else if ((mode >= 21 && mode <= 22) || mode == 24) {
            if (osys->unk420[3] >= 1.0f) {
                ret = 1;
            }
        }
        else {
            ret = 1;
        }
        switch (mode) {
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
                for (i = 0; i < 5; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 8], HU3D_ATTR_DISPOFF);
                }
                break;
            case 21:
            case 22:
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 15], HU3D_ATTR_DISPOFF);
                }
                break;
            case 23:
            case 24:
            case 25:
            case 26:
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                }
                break;
            case 30:
            case 31:
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 24], HU3D_ATTR_DISPOFF);
                }
                break;
            case 8:
                sys->unk3DC = 0;
                MdSpriteFadeDispSet(0);
                for (i = 0; i < 5; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 8], HU3D_ATTR_DISPOFF);
                }
                break;
            case 9:
                sys->unk3DC = 0;
                MdSpriteFadeDispSet(0);
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 13], HU3D_ATTR_DISPOFF);
                }
                break;
            case 10:
                sys->unk3DC = 0;
                MdSpriteFadeDispSet(0);
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 15], HU3D_ATTR_DISPOFF);
                }
                break;
            case 11:
                sys->unk3DC = 0;
                MdSpriteFadeDispSet(0);
                for (i = 0; i < 4; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 20], HU3D_ATTR_DISPOFF);
                }
                break;
            case 12:
                for (i = 0; i < 3; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 17], HU3D_ATTR_DISPOFF);
                }
                break;
            case 13:
                for (i = 0; i < 2; i++) {
                    Hu3DModelAttrSet(model->mdlId[i + 24], HU3D_ATTR_DISPOFF);
                }
                break;
        }
        if (ret == 1) {
            sys->waveActiveF = 0;
        }
    }
    return ret;
}

// proc 4: slide the title sprite group in/out
BOOL fn_1_9FD8(int mode)
{
    float t;
    MDCAMERA_WORK *camera;
    MDMODEL_WORK *model;
    HuVec2f *pos;
    HuVec2f *scale;

    camera = sys->camera;
    model = sys->model;
    pos = MdSpriteGrpPosGet(sys->sprite, 0);
    scale = MdSpriteGrpScaleGet(sys->sprite, 0);
    if (osys->unk450 == 0) {
        if (mode < 0x32) {
            fn_1_A930(6);
            ((float *)scale)[0] = 0.0f;
            ((float *)scale)[1] = 0.0f;
            ((float *)scale)[2] = 0.0f;
        }
        osys->unk450 = 1;
    }
    MdMathOscillate(MDMATH_OSC_180, &osys->unk454[1], &osys->unk454[3], 30.0f);
    if (mode == 0) {
        MdMathOscillate(MDMATH_OSC_90, &osys->unk454[0], &osys->unk454[2], 30.0f);
        MdMathLerp(&t, 0.0f, 1.0f, osys->unk454[2]);
        scale->x = scale->y = t;
        pos->x = 288.0f - 100.0f * osys->unk454[3];
        pos->y = 192.0f + 50.0f * osys->unk454[3];
    }
    else {
        MdMathOscillate(MDMATH_OSC_90_REV, &osys->unk454[0], &osys->unk454[2], 30.0f);
        MdMathLerp(&t, 1.0f, 0.0f, osys->unk454[2]);
        scale->x = scale->y = t;
        pos->x = 288.0f + 100.0f * osys->unk454[3];
        pos->y = 190.0f - 50.0f * osys->unk454[3];
    }
    if (osys->unk454[0] >= 1.0f) {
        if (mode != 0) {
            MdOptionModeSpriteKill(sys->sprite);
            fn_1_A930(7);
        }
        return TRUE;
    }
    return FALSE;
}

// process: keeps the guide model looking at the camera and handles its motions
void fn_1_A324(void)
{
    s16 stat;
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    MDMESS *mess = sys->mess;
    s32 *cmd = &sys->unk398;
    HuVecF *pos = model->posP[0];
    HuVecF *rot = model->rotP[0];
    HuVecF *scale = model->scaleP[0];

    while (1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        cmd = &sys->unk398;
        pos = model->posP[0];
        rot = model->rotP[0];
        scale = model->scaleP[0];
        switch (cmd[0]) {
            case 0:
                break;

            case 1:
                Hu3D2Dto3D(&lbl_1_data_3E0[0], camera->camera[MDCAMERA_GUIDE].bit, &lbl_1_bss_4[0]);
                *pos = lbl_1_bss_4[0];
                break;
        }
        fn_1_A514(0, 1);
        stat = MdMessWinStatGet(mess, 0);
        switch (cmd[1]) {
            case 0:
                break;

            case 1:
                Hu3DModelAttrSet(model->mdlId[0], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSet(model->mdlId[0], model->motId[0]);
                cmd[1] = 0;
                break;

            case 2:
                Hu3DMotionShiftSet(model->mdlId[0], model->motId[1], 0.0f, 32.0f, HU3D_MOTATTR_LOOP);
                cmd[1] = 0;
                break;

            case 3:
                Hu3DMotionShiftSet(model->mdlId[0], model->motId[0], 0.0f, 32.0f, HU3D_MOTATTR_LOOP);
                cmd[1] = 0;
                break;
        }
        HuPrcVSleep();
    }
}

// turn the model modelNo to face the camera camNo (rotation Y)
void fn_1_A514(int modelNo, int camNo)
{
    HuVecF dir;
    MDCAMERA_WORK *camera;
    MDCAMERA *cam;
    MDMODEL_WORK *model;
    HuVecF *pos;
    HuVecF *rot;
    float angle;

    camera = sys->camera;
    cam = &camera->camera[camNo];
    model = sys->model;
    pos = model->posP[modelNo];
    rot = model->rotP[modelNo];
    dir.x = cam->pos.x - pos->x;
    dir.y = cam->pos.y - pos->y;
    dir.z = cam->pos.z - pos->z;
    angle = 180.0 * (atan2(dir.x, dir.z) / M_PI);
    rot->y = angle;
}

// collect the connected pads
// NONMATCHING: the rodata label differs, the u8[4] initializer sits at .rodata 0x1B0 which splits.txt gives to object.c
void fn_1_A604(void)
{
    u8 unused[4] = { 0, 0, 0, 0 };
    int i;
    u16 stat;

    osys->padNum = 0;
    for (i = 0; i < 4; i++) {
        osys->padList[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        stat = HuPadStatGet(i);
        if (stat == 0) {
            osys->padList[(s8)osys->padNum] = i;
            osys->padConnect[i] = 1;
            osys->padNum++;
        }
        else {
            osys->padConnect[i] = 0;
        }
    }
    osys->padLast = osys->padNum - 1;
}

void fn_1_A760(void)
{
    MDSPRITE_WORK *sprite;
    int i;

    sprite = sys->sprite;
    for (i = 0; i < 4; i++) {
        osys->padUse[i] = osys->padList[i];
        if (i > osys->padLast) {
            osys->padUse[i] = -1;
        }
    }
}

// read the menu input: 0/1 left/right, 6/7 up/down (stick), 2 B, 3 A, 4 L, 5 R
int fn_1_A7F8(void)
{
    int ret = -1;

    if (sys->pad->DStkDown[0] & 1) {
        ret = 0;
    }
    else if (sys->pad->DStkDown[0] & 2) {
        ret = 1;
    }
    else if (sys->pad->DStkDown[0] & 8) {
        ret = 6;
    }
    else if (sys->pad->DStkDown[0] & 4) {
        ret = 7;
    }
    else if (HuPadBtnDown[0] & 0x200) {
        ret = 2;
    }
    else if (HuPadBtnDown[0] & 0x100) {
        ret = 3;
    }
    else if (HuPadBtnDown[0] & 0x40) {
        ret = 4;
    }
    else if (HuPadBtnDown[0] & 0x20) {
        ret = 5;
    }
    return ret;
}

// sound effects / music of the mode
void fn_1_A930(s32 no)
{
    switch (no) {
        case 0:
            lbl_1_bss_654 = HuAudBGMPlay(4);
            break;

        case 1:
            HuAudSStreamFadeOut(lbl_1_bss_654, 1000);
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
            if (no == 2) {
                HuAudFXPlay(0);
            }
            else if (no == 3) {
                HuAudFXPlay(2);
            }
            else if (no == 4) {
                HuAudFXPlay(3);
            }
            else if (no == 5) {
                HuAudFXPlay(4);
            }
            else if (no == 6) {
                HuAudFXPlay(0x5A5);
            }
            else if (no == 7) {
                HuAudFXPlay(0x5A8);
            }
            else if (no == 8) {
                HuAudFXPlay(0x5A6);
            }
            else if (no == 9) {
                HuAudFXPlay(0x5A7);
            }
            else if (no == 10) {
                HuAudFXPlay(0x5A9);
            }
            break;

        case 11:
            HuAudAllStop();
            break;
    }
}

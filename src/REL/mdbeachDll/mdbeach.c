#ifdef TARGET_PC
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "port/test_env.h"
#include <stdio.h>
#include <stdlib.h>
#endif
#include "REL/mdbeachDll.h"

#include "REL/mdpartyDll/effect.c"

#include "game/wipe.h"
#include "messnum/teamname.h"
// The original sees no prototype for Hu3D2Dto3D (implicit int return, no argument conversion).
#define Hu3D2Dto3D Hu3D2Dto3D__proto
#define Hu3D3Dto2D Hu3D3Dto2D__proto
#include "game/hsfex.h"
#undef Hu3D2Dto3D
#undef Hu3D3Dto2D
int Hu3D2Dto3D();
int Hu3D3Dto2D();
#include "game/charman.h"
#include "game/armem.h"
#include "game/data.h"
#include "game/gamework.h"
#include "datadir_enum.h"

// Beach volleyball / hockey game mode menu (mdbeach)

static void LoadProc(void);
void ObjectSetup(void);
static void fn_1_A30(void);
static void fn_1_15AC(void);
static void fn_1_19AC(void);
static void fn_1_2554(void);
static void fn_1_28C8(void);
static void fn_1_290C(void);
static void fn_1_2968(void);
static void fn_1_2D3C(void);
static void fn_1_31A8(void);
static void fn_1_4138(void);
static void fn_1_57A8(void);
static void fn_1_6E9C(void);
static void fn_1_79EC(void);
static void fn_1_146D0(void);
static void fn_1_13CAC(void);
static void fn_1_14050(void);
static void fn_1_15418(int a, int b);
static void fn_1_15A40(int no);
static int fn_1_15BC8(int a, int b);
static BOOL fn_1_9A14(int param);
static BOOL fn_1_9BAC(int param);
static BOOL fn_1_9D58(int param);
static BOOL fn_1_B1E8(int param);
static BOOL fn_1_B91C(int param);
static BOOL fn_1_D45C(int param);
static BOOL fn_1_EC34(int param);
static BOOL fn_1_118D0(int param);
static BOOL fn_1_12314(int param);
static BOOL fn_1_12894(int param);
static BOOL fn_1_12E6C(int param);
static BOOL fn_1_13A2C(int param);
static BOOL fn_1_13850(int param);

static int fn_1_14A68(int pad, int mode);
static void fn_1_14F44(void);
static void fn_1_13EA4(void);
static void fn_1_14354(void);
static void fn_1_15508(void);
static void fn_1_15048(void);
static void fn_1_153C8(void);

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

#define MDMDL_STAR 0
#define MDMDL_CHR 1
#define MDMDL_CHR_VOLLEY 11
#define MDMDL_CHR_HOCKEY 21
#define MDMDL_TOUEI1 43

#define MDMESS_VOLLEY(n) MESSNUM(MESS_BEACH_VOLLEY, (n))
#define MDMESS_HOCKEY(n) MESSNUM(MESS_ICE_HOCKEY, (n))

// file data
static s32 lbl_1_data_148[2] = { 0xB, 0x5A };
static s32 lbl_1_data_150[2] = { DATA_m433, DATA_m580 };
HuVecF lbl_1_data_704 = { 288.0f, 310.0f, 1250.0f };
static s32 lbl_1_data_764[4] = { 0, 0, 0, 0 };

HuVecF lbl_1_data_158[2][10] = {
    {
        { 70.0f, 204.0f, 450.0f },
        { 150.0f, 240.0f, 450.0f },
        { 229.0f, 224.0f, 450.0f },
        { 328.0f, 179.0f, 450.0f },
        { 413.0f, 245.0f, 450.0f },
        { 514.0f, 215.0f, 450.0f },
        { 80.0f, 350.0f, 450.0f },
        { 190.0f, 359.0f, 450.0f },
        { 393.0f, 370.0f, 450.0f },
        { 508.0f, 353.0f, 450.0f },
    },
    {
        { 76.0f, 194.0f, 450.0f },
        { 138.0f, 265.0f, 450.0f },
        { 234.0f, 216.0f, 450.0f },
        { 322.0f, 194.0f, 450.0f },
        { 400.0f, 255.0f, 450.0f },
        { 499.0f, 211.0f, 450.0f },
        { 66.0f, 354.0f, 450.0f },
        { 183.0f, 365.0f, 450.0f },
        { 392.0f, 374.0f, 450.0f },
        { 497.0f, 358.0f, 450.0f },
    },
};

HuVecF lbl_1_data_248[2][10] = {
    {
        { -25.0f, -140.0f, 2500.0f },
        { -25.0f, -140.0f, 2500.0f },
        { -28.0f, -160.0f, 2500.0f },
        { -55.0f, -114.0f, 2500.0f },
        { -33.0f, -147.0f, 2500.0f },
        { -28.0f, -152.0f, 2500.0f },
        { -26.0f, -153.0f, 2500.0f },
        { -31.0f, -116.0f, 2500.0f },
        { -26.0f, -133.0f, 2500.0f },
        { -31.0f, -133.0f, 2500.0f },
    },
    {
        { -25.0f, -132.0f, 2500.0f },
        { -25.0f, -143.0f, 2500.0f },
        { -25.0f, -152.0f, 2500.0f },
        { -27.0f, -130.0f, 2500.0f },
        { -31.0f, -131.0f, 2500.0f },
        { -27.0f, -147.0f, 2500.0f },
        { -25.0f, -157.0f, 2500.0f },
        { -24.0f, -126.0f, 2500.0f },
        { -27.0f, -129.0f, 2500.0f },
        { -27.0f, -127.0f, 2500.0f },
    },
};

HuVecF lbl_1_data_338[2][10] = {
    {
        { 0.0f, -30.0f, 1500.0f },
        { 0.0f, -30.0f, 1500.0f },
        { -8.0f, -17.0f, 1500.0f },
        { -24.0f, -2.0f, 1500.0f },
        { -8.0f, -26.0f, 1500.0f },
        { -1.0f, -16.0f, 1500.0f },
        { 0.0f, -16.0f, 1500.0f },
        { 0.0f, -30.0f, 1500.0f },
        { 0.0f, -24.0f, 1500.0f },
        { 7.0f, -39.0f, 1500.0f },
    },
    {
        { 0.0f, -30.0f, 1500.0f },
        { 4.0f, -30.0f, 1500.0f },
        { -3.0f, -17.0f, 1500.0f },
        { 2.0f, -27.0f, 1500.0f },
        { 3.0f, -29.0f, 1500.0f },
        { -1.0f, -16.0f, 1500.0f },
        { 0.0f, -16.0f, 1500.0f },
        { 0.0f, -30.0f, 1500.0f },
        { 0.0f, -29.0f, 1500.0f },
        { -1.0f, -39.0f, 1500.0f },
    },
};

HuVecF lbl_1_data_428[2][10] = {
    {
        { 0.0f, -60.0f, 1440.0f },
        { 0.0f, -65.0f, 1440.0f },
        { 0.0f, -70.0f, 1480.0f },
        { 0.0f, -60.0f, 1440.0f },
        { 0.0f, -50.0f, 1480.0f },
        { 0.0f, -65.0f, 1470.0f },
        { 0.0f, -65.0f, 1460.0f },
        { 2.0f, -50.0f, 1440.0f },
        { 30.0f, -55.0f, 1450.0f },
        { 10.0f, -45.0f, 1490.0f },
    },
    {
        { 0.0f, -60.0f, 1440.0f },
        { 0.0f, -65.0f, 1440.0f },
        { 0.0f, -70.0f, 1480.0f },
        { 0.0f, -60.0f, 1440.0f },
        { 0.0f, -50.0f, 1480.0f },
        { 0.0f, -65.0f, 1470.0f },
        { 0.0f, -65.0f, 1460.0f },
        { 2.0f, -50.0f, 1440.0f },
        { 30.0f, -55.0f, 1450.0f },
        { 10.0f, -45.0f, 1490.0f },
    },
};

HuVecF lbl_1_data_518[10] = {
    { 0.0f, -85.0f, 0.0f },
    { 0.0f, -90.0f, 0.0f },
    { 0.0f, -102.0f, 0.0f },
    { 0.0f, -84.0f, 0.0f },
    { 0.0f, -80.0f, 0.0f },
    { 0.0f, -102.0f, 0.0f },
    { 0.0f, -115.0f, 0.0f },
    { 0.0f, -66.0f, 0.0f },
    { 0.0f, -80.0f, 0.0f },
    { 0.0f, -60.0f, 0.0f },
};

MD_FUNC MdFlowTbl[MDBEACH_FLOW_MAX] = { fn_1_2D3C, fn_1_31A8, fn_1_4138, fn_1_57A8, fn_1_6E9C, fn_1_79EC };

MD_PROC MdProcTbl[MDBEACH_PROC_MAX] = {
    fn_1_9A14,
    fn_1_9BAC,
    fn_1_9D58,
    fn_1_B1E8,
    fn_1_B91C,
    fn_1_D45C,
    fn_1_EC34,
    fn_1_118D0,
    fn_1_12314,
    fn_1_12894,
    fn_1_12E6C,
    fn_1_13A2C,
    fn_1_13850,
};

typedef struct MdBeachSlide_s {
    s16 mode; //0x00
    s16 wait; //0x02
    float time; //0x04
    float t; //0x08
} MDBEACH_SLIDE;

typedef struct MdBeachMove_s {
    HuVecF from; //0x00
    HuVecF to; //0x0C
} MDBEACH_MOVE;

typedef struct MdBeachSel_s {
    s8 cur; //0x00
    s8 prev; //0x01
} MDBEACH_SEL;

typedef struct MdBeachFast_s {
    s8 no; //0x00
    s8 val; //0x01
} MDBEACH_FAST;

typedef struct MdCameraMove_s {
    float start[6]; //0x00
    float end[6]; //0x18
    int oscType; //0x30
    float duration; //0x34
} MDCAMERA_MOVE;

MDCAMERA_MOVE lbl_1_data_7B0[1] = {
    { { -90.0f, -12.0f, 2500.0f, 0.0f, 400.0f, 1750.0f }, { -90.0f, 0.0f, 2500.0f, 0.0f, 200.0f, -250.0f }, 2, 30.0f },
};

HuVecF lbl_1_data_7E8 = { 0, 0, 0 };
HuVecF lbl_1_data_7F4[4] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};

s16 lbl_1_data_824[10] = { 5, 9, 4, 8, 3, 2, 1, 7, 0, 6 };
HuVecF lbl_1_data_838[4] = {
    { 96.0f, 224.0f, 1500.0f },
    { 192.0f, 224.0f, 1500.0f },
    { 384.0f, 224.0f, 1500.0f },
    { 480.0f, 224.0f, 1500.0f },
};
float lbl_1_data_868[4] = { 176.0f, 232.0f, 344.0f, 400.0f };
HuVecF lbl_1_data_878 = { 114.0f, 8.0f, 0.0f };
HuVecF lbl_1_data_884[3] = { { -12.0f, 320.0f, 500.0f }, { -12.0f, 120.0f, 0.0f }, { -12.0f, 320.0f, -500.0f } };
HuVecF lbl_1_data_8A8[3] = { { 60.0f, 0.0f, 270.0f }, { 0.0f, 0.0f, 0.0f }, { 0.0f, -270.0f, 0.0f } };
HuVecF lbl_1_data_8CC[3] = { { 288.0f, 188.0f, 1500.0f }, { 288.0f, 188.0f, 2000.0f }, { 288.0f, 188.0f, 5000.0f } };
HuVecF lbl_1_data_8F0[3] = { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 40.0f, 0.0f, 0.0f } };
s8 lbl_1_data_914[10][8] = {
    { 6, 9, 7, 8, 6, 7, 9, 8 },
    { 7, 6, 8, 9, 7, 8, 6, 9 },
    { 7, 8, 6, 9, 8, 7, 9, 6 },
    { 7, 8, 6, 9, 8, 7, 9, 6 },
    { 8, 7, 9, 6, 8, 9, 7, 6 },
    { 9, 8, 6, 7, 9, 6, 8, 7 },
    { 0, 5, 1, 4, 0, 1, 5, 2 },
    { 1, 0, 2, 5, 1, 2, 0, 3 },
    { 4, 3, 5, 2, 4, 5, 3, 0 },
    { 5, 4, 0, 3, 5, 0, 4, 1 },
};
s8 lbl_1_data_964[3][4] = { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 3, 1, 2 } };
s8 lbl_1_data_970[3][4] = { { 0, 1, 2, 3 }, { 0, 2, 1, 3 }, { 0, 2, 3, 1 } };
s8 lbl_1_data_97C[46][2] = {
    { 0, 1 }, { 0, 2 }, { 0, 3 }, { 0, 4 },
    { 0, 5 }, { 0, 6 }, { 0, 7 }, { 0, 8 },
    { 0, 9 }, { 1, 2 }, { 1, 3 }, { 1, 4 },
    { 1, 5 }, { 1, 6 }, { 1, 7 }, { 1, 8 },
    { 1, 9 }, { 2, 3 }, { 2, 4 }, { 2, 5 },
    { 2, 6 }, { 2, 7 }, { 2, 8 }, { 2, 9 },
    { 3, 4 }, { 3, 5 }, { 3, 6 }, { 3, 7 },
    { 3, 8 }, { 3, 9 }, { 4, 5 }, { 4, 6 },
    { 4, 7 }, { 4, 8 }, { 4, 9 }, { 5, 6 },
    { 5, 7 }, { 5, 8 }, { 5, 9 }, { 6, 7 },
    { 6, 8 }, { 6, 9 }, { 7, 8 }, { 7, 9 },
    { 8, 9 }, { 0, 0 },
};
s32 lbl_1_data_9D8[10] = { 513, 493, 613, 693, 653, 453, 673, 473, 633, 573 };

static int lbl_1_bss_0;
static s8 lbl_1_bss_4;
static s32 lbl_1_bss_28;
static HuVecF lbl_1_bss_2C[4];
static HuVecF lbl_1_bss_5C[4];
static HuVecF lbl_1_bss_8C[2];
static HuVecF lbl_1_bss_A4[4];
static MDPARTY_EFFECT *lbl_1_bss_D4[4];
static MDBEACH_FAST lbl_1_bss_E4;
static MDBEACH_SLIDE lbl_1_bss_E8[4];
static float lbl_1_bss_118[4][2];
static HuVecF lbl_1_bss_138[4][2];
static HuVecF lbl_1_bss_198[4][4];
static HuVecF lbl_1_bss_258[4][4];
static MDBEACH_SLIDE lbl_1_bss_318[10];
static s16 lbl_1_bss_390;
static MDBEACH_MOVE lbl_1_bss_394[10];
static MDBEACH_MOVE lbl_1_bss_484[10];
static MDBEACH_SLIDE lbl_1_bss_574[4];
static HuVecF lbl_1_bss_5A4[4];
static float lbl_1_bss_5D4;
static float lbl_1_bss_5D8;
static MDBEACH_SEL lbl_1_bss_5DC[4];
static HuVecF lbl_1_bss_5E4[2];
static HuVecF lbl_1_bss_5FC[4];
static HuVecF lbl_1_bss_62C;
static HuVecF lbl_1_bss_638[2];
static float lbl_1_bss_650;
static float lbl_1_bss_654;
static float lbl_1_bss_658;
static int lbl_1_bss_65C;
static HuVecF lbl_1_bss_660[4];
static HuVecF lbl_1_bss_690;
static HuVecF lbl_1_bss_69C;
static HuVecF *lbl_1_bss_6A8[10][2];
static HuVecF *lbl_1_bss_6F8[10][2];
static HuVecF *lbl_1_bss_748[10][2];
static s16 lbl_1_bss_798[10][2];
static float lbl_1_bss_7C0;
static float lbl_1_bss_7C4;
static float lbl_1_bss_7C8;
static float lbl_1_bss_7CC;
static HuVecF lbl_1_bss_7D0[2];
static HuVecF lbl_1_bss_7E8[2];

SYS sysWork;
SYS *sys;
SYS *sysP;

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
    sys->flowMode = MDBEACH_FLOW_INIT;
    sys->ovlCallMode = MD_OVLCALL_GOTO;
    sys->nextDll = 0x70;
    sys->exitF = FALSE;
    sys->skipWipeF = FALSE;
    mgPauseExitF = TRUE;
    sys->objman = omInitObjMan(512, 8192);
    sys->ovlHis = omOvlHisGet(0);
    sys->evtNo = sys->ovlHis->evtno;
    if(sys->evtNo == 0 || sys->evtNo == 2) {
        sys->gameType = 0;
    } else {
        sys->gameType = 1;
    }
    omGameSysInit(sys->objman);
    sys->obj[MDBEACH_OBJ_DEBUGFONT] = omAddObj(sys->objman, 100, 0, 0, MdObjDebugFontCreate);
    sys->obj[MDBEACH_OBJ_DEBUGFONT]->data = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDDEBUGFONT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDBEACH_OBJ_DEBUGFONT]->data) {
        OSReport("sys->obj[MDBEACH_OBJ_DEBUGFONT]->data = NULL...\n");
    }
    sys->debugFont = sys->obj[MDBEACH_OBJ_DEBUGFONT]->data;
    sys->debugFont->createF = FALSE;
    sys->obj[MDBEACH_OBJ_PAD] = omAddObj(sys->objman, 101, 0, 0, MdObjPadMain);
    sys->obj[MDBEACH_OBJ_PAD]->data = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDPAD_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDBEACH_OBJ_PAD]->data) {
        OSReport("sys->obj[MDBEACH_OBJ_PAD]->data = NULL...\n");
    }
    sys->pad = sys->obj[MDBEACH_OBJ_PAD]->data;
    sys->obj[MDBEACH_OBJ_CAMERA] = omAddObj(sys->objman, 102, 0, 0, MdObjCameraCreate);
    sys->obj[MDBEACH_OBJ_CAMERA]->data = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDCAMERA_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDBEACH_OBJ_CAMERA]->data) {
        OSReport("sys->obj[MDBEACH_OBJ_CAMERA]->data = NULL...\n");
    }
    sys->camera = sys->obj[MDBEACH_OBJ_CAMERA]->data;
    sys->camera->createF = FALSE;
    sys->camera->debugFont = sys->debugFont;
    sys->obj[MDBEACH_OBJ_LIGHT] = omAddObj(sys->objman, 103, 0, 0, MdObjLightCreate);
    sys->obj[MDBEACH_OBJ_LIGHT]->data = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDLIGHT_WORK), HU_MEMNUM_OVL);
    if(!sys->obj[MDBEACH_OBJ_LIGHT]->data) {
        OSReport("sys->obj[MDBEACH_OBJ_LIGHT]->data = NULL...\n");
    }
    sys->light = sys->obj[MDBEACH_OBJ_LIGHT]->data;
    sys->light->createF = FALSE;
    sys->light->debugFont = sys->debugFont;
    sys->sprite = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDSPRITE_WORK), HU_MEMNUM_OVL);
    if(!sys->sprite) {
        OSReport("sys->sprite = NULL...\n");
    }
    sys->model = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDMODEL_WORK), HU_MEMNUM_OVL);
    if(!sys->model) {
        OSReport("sys->model = NULL...\n");
    }
    sys->star = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDBEACH_STAR), HU_MEMNUM_OVL);
    if(!sys->star) {
        OSReport("sys->star = NULL...\n");
    }
    sys->mess = HuMemDirectMallocNum(HEAP_MODEL, sizeof(MDMESS_WORK), HU_MEMNUM_OVL);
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
    int i;

    while(1) {
        switch(sys->loadState) {
            case MDBEACH_LOAD_STATE_NONE:
                break;

            case MDBEACH_LOAD_STATE_BOARD_LOAD:
                CharDataClose(-1);
                tick = OSGetTick();
                sys->loadAsyncStat = HuDataDirReadAsync(sys->loadDir);
                while(!HuDataGetAsyncStat(sys->loadAsyncStat)) {
                    HuPrcVSleep();
                }
                OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick()-tick));
                OSReport("Finished!\n");
                HuAR_MRAMtoARAM(sys->loadDir);
                while(HuARDMACheck());
                HuDataDirClose(sys->loadDir);
                sys->loadProcReady = FALSE;
                sys->loadState = MDBEACH_LOAD_STATE_WAIT;
                break;

            case MDBEACH_LOAD_STATE_WAIT:
                if(sys->loadProcReady == TRUE) {
                    sys->loadState = MDBEACH_LOAD_STATE_CHAR_LOAD;
                }
                break;

            case MDBEACH_LOAD_STATE_CHAR_LOAD:
                for(i=0; i<4; i++) {
                    CharMotionInitAsync(sys->chrSel[i]);
                }
                sys->loadState = MDBEACH_LOAD_STATE_DONE;
                break;

            case MDBEACH_LOAD_STATE_DONE:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

// Star process
static void fn_1_A30(void)
{
    MDBEACH_STAR *star;
    MDMODEL_WORK *model;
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
    posP = model->posP[0];
    rotP = model->rotP[0];
    scaleP = model->scaleP[0];
    star->mode = 0;
    star->motNext = 1;
    lbl_1_bss_7E8[0].x = 288;
    lbl_1_bss_7E8[0].y = 240;
    lbl_1_bss_7E8[0].z = 750;
    Hu3D2Dto3D(&lbl_1_bss_7E8[0], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[0]);
    *posP = lbl_1_bss_7D0[0];
    while(1) {
        model = sys->model;
        camera = sys->camera;
        mess = sys->mess;
        star = sys->star;
        posP = model->posP[0];
        rotP = model->rotP[0];
        scaleP = model->scaleP[0];
        switch(star->mode) {
            case 1:
                lbl_1_bss_7CC = 0;
                lbl_1_bss_7C8 = 0;
                lbl_1_bss_7C4 = 0;
                lbl_1_bss_7C0 = 0;
                lbl_1_bss_7E8[0].x = 288;
                lbl_1_bss_7E8[0].y = 240;
                lbl_1_bss_7E8[0].z = 750;
                lbl_1_bss_7E8[1].x = 64;
                lbl_1_bss_7E8[1].y = 300;
                lbl_1_bss_7E8[1].z = 1000;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_7E8[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[i]);
                }
                star->mode = 2;
                break;
            
            case 2:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_7CC, &lbl_1_bss_7C4, 30);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_7C8, &lbl_1_bss_7C0, 30);
                MdMathLerp(&posP->x, lbl_1_bss_7D0[0].x, lbl_1_bss_7D0[1].x, lbl_1_bss_7C4);
                MdMathLerp(&posP->y, lbl_1_bss_7D0[0].y, lbl_1_bss_7D0[1].y, lbl_1_bss_7C4);
                MdMathLerpOfs(&posP->z, lbl_1_bss_7D0[0].z, lbl_1_bss_7D0[1].z, lbl_1_bss_7C4, -1*lbl_1_bss_7C0);
                if(lbl_1_bss_7CC >= 1) {
                    star->mode = 3;
                }
                break;
            
            case 4:
                lbl_1_bss_7CC = 0;
                lbl_1_bss_7C8 = 0;
                lbl_1_bss_7C4 = 0;
                lbl_1_bss_7C0 = 0;
                lbl_1_bss_7E8[0].x = 64;
                lbl_1_bss_7E8[0].y = 320;
                lbl_1_bss_7E8[0].z = 1000;
                lbl_1_bss_7E8[1].x = 288;
                lbl_1_bss_7E8[1].y = 240;
                lbl_1_bss_7E8[1].z = 1000;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_7E8[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[i]);
                }
                star->mode = 5;
                break;
            
            case 5:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_7CC, &lbl_1_bss_7C4, 30);
                MdMathLerp(&posP->x, lbl_1_bss_7D0[0].x, lbl_1_bss_7D0[1].x, lbl_1_bss_7C4);
                MdMathLerp(&posP->y, lbl_1_bss_7D0[0].y, lbl_1_bss_7D0[1].y, lbl_1_bss_7C4);
                MdMathLerp(&posP->z, lbl_1_bss_7D0[0].z, lbl_1_bss_7D0[1].z, lbl_1_bss_7C4);
                if(lbl_1_bss_7CC >= 1) {
                    star->mode = 6;
                }
                break;
            
            case 7:
                lbl_1_bss_7CC = 0;
                lbl_1_bss_7C8 = 0;
                lbl_1_bss_7C4 = 0;
                lbl_1_bss_7C0 = 0;
                lbl_1_bss_7E8[0].x = 288;
                lbl_1_bss_7E8[0].y = 240;
                lbl_1_bss_7E8[0].z = 750;
                lbl_1_bss_7E8[1] = lbl_1_data_704;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_7E8[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[i]);
                }
                star->mode = 8;
                break;
            
            case 8:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_7CC, &lbl_1_bss_7C4, 30);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_7C8, &lbl_1_bss_7C0, 30);
                MdMathLerp(&posP->x, lbl_1_bss_7D0[0].x, lbl_1_bss_7D0[1].x, lbl_1_bss_7C4);
                MdMathLerp(&posP->y, lbl_1_bss_7D0[0].y, lbl_1_bss_7D0[1].y, lbl_1_bss_7C4);
                MdMathLerpOfs(&posP->z, lbl_1_bss_7D0[0].z, lbl_1_bss_7D0[1].z, lbl_1_bss_7C4, -1*lbl_1_bss_7C0);
                if(lbl_1_bss_7CC >= 1) {
                    star->mode = 9;
                }
                break;
            
            case 10:
                lbl_1_bss_7E8[1] = lbl_1_data_704;
                Hu3D2Dto3D(&lbl_1_bss_7E8[1], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[1]);
                *posP = lbl_1_bss_7D0[1];
                star->mode = 9;
                break;
            
            case 11:
                lbl_1_bss_7CC = 0;
                lbl_1_bss_7C8 = 0;
                lbl_1_bss_7C4 = 0;
                lbl_1_bss_7C0 = 0;
                lbl_1_bss_7E8[0].x = 288;
                lbl_1_bss_7E8[0].y = 280;
                lbl_1_bss_7E8[0].z = 800;
                lbl_1_bss_7E8[1] = lbl_1_data_704;
                for(i=0; i<2; i++) {
                    Hu3D2Dto3D(&lbl_1_bss_7E8[i], camera->camera[MDCAMERA_MAIN].bit, &lbl_1_bss_7D0[i]);
                }
                star->mode = 12;
                break;
            
            case 12:
                MdMathOscillate(MDMATH_OSC_90, &lbl_1_bss_7CC, &lbl_1_bss_7C4, 30);
                MdMathOscillate(MDMATH_OSC_180, &lbl_1_bss_7C8, &lbl_1_bss_7C0, 30);
                MdMathLerp(&posP->x, lbl_1_bss_7D0[0].x, lbl_1_bss_7D0[1].x, lbl_1_bss_7C4);
                MdMathLerp(&posP->y, lbl_1_bss_7D0[0].y, lbl_1_bss_7D0[1].y, lbl_1_bss_7C4);
                MdMathLerpOfs(&posP->z, lbl_1_bss_7D0[0].z, lbl_1_bss_7D0[1].z, lbl_1_bss_7C4, -1*lbl_1_bss_7C0);
                if(lbl_1_bss_7CC >= 1) {
                    star->mode = 13;
                }
                break;
            
            case 13:
                break;
        }
        switch(star->motNext) {
            case 0:
                break;
            
            case 1:
                Hu3DModelAttrSet(model->mdlId[0], HU3D_MOTATTR_LOOP);
                Hu3DModelAttrReset(model->mdlId[0], HU3D_MOTATTR_PAUSE);
                Hu3DMotionSet(model->mdlId[0], model->motId[0]);
                star->motNext = 0;
                break;
            
            case 2:
                Hu3DMotionShiftSet(model->mdlId[0], model->motId[1], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;
            
            case 3:
                Hu3DMotionShiftSet(model->mdlId[0], model->motId[0], 0, 32, HU3D_MOTATTR_LOOP);
                star->motNext = 0;
                break;
        }
        fn_1_15418(0, 1);
        HuPrcVSleep();
    }
}

// Player sprite effect process
static void fn_1_15AC(void)
{
    MDBEACH_PLAYERSPR *fx;
    HuVec2f *scale1;
    HuVec2f *scale2;
    int i;
    MDSPRITE_WORK *sprite;
    HUSPRGRPID grpId1;
    HUSPRGRPID grpId2;
    MDCAMERA_WORK *camera;
    MDMODEL_WORK *model;
    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    grpId1 = sprite->grpId[3];
    grpId2 = sprite->grpId[4];
    for(fx=&sys->playerSprFx[0], i=0; i<4; i++, fx++) {
        fx->mode = 0;
    }
    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        grpId1 = sprite->grpId[3];
        grpId2 = sprite->grpId[4];
        HuSprGrpPosSet(grpId1, 0, 0);
        HuSprGrpPosSet(grpId2, 0, 0);
        for(fx=&sys->playerSprFx[0], i=0; i<4; i++, fx++) {
            scale1 = MdSpriteScaleGet(sprite, 3, i);
            scale2 = MdSpriteScaleGet(sprite, 4, i);
            switch(fx->mode) {
                case 0:
                case 3:
                case 6:
                    break;
                
                case 1:
                    HuSprDispOn(grpId1, i);
                    HuSprDispOn(grpId2, i);
                    scale1->x = 0;
                    scale1->y = 0;
                    scale2->x = 0;
                    scale2->y = 0;
                    fx->time = 0;
                    fx->ofsTime = 0;
                    fx->t = 0;
                    fx->ofsT = 0;
                    fx->mode = 2;
                    break;
                
                case 2:
                    MdMathOscillate(MDMATH_OSC_90, &fx->time, &fx->t, 15);
                    MdMathOscillate(MDMATH_OSC_180, &fx->ofsTime, &fx->ofsT, 15);
                    MdMathLerpOfs(&scale1->x, 0, 1, fx->t, 0.5f*fx->ofsT);
                    scale1->y = scale1->x;
                    MdMathLerpOfs(&scale2->x, 0, 1, fx->t, 0.5f*fx->ofsT);
                    scale2->y = scale2->x;
                    if(fx->time >= 1) {
                        fx->mode = 3;
                    }
                    break;
                
                case 4:
                    fx->time = 0;
                    fx->ofsTime = 0;
                    fx->t = 0;
                    fx->ofsT = 0;
                    fx->mode = 5;
                    break;
                
                case 5:
                    MdMathOscillate(MDMATH_OSC_90, &fx->time, &fx->t, 15);
                    MdMathLerp(&scale1->x, 1, 0, fx->t);
                    scale1->y = scale1->x;
                    MdMathLerp(&scale2->x, 1, 0, fx->t);
                    scale2->y = scale2->x;
                    if(fx->time >= 1) {
                        HuSprDispOff(grpId1, i);
                        HuSprDispOff(grpId2, i);
                        fx->mode = 6;
                    }
                    break;
            }
        }
        HuPrcVSleep();
    }
}

// Player model process
static void fn_1_19AC(void)
{
    int i;
    MDMODEL_WORK *model;
    MDBEACH_PLAYERSPR *spr;
    MDCAMERA_WORK *camera;
    MDBEACH_PLAYERSPR *fx;
    MDSPRITE_WORK *sprite;
    HuVecF *posP;
    HuVecF *scaleP;
    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    fx = &sys->playerSprFx[0];
    for(spr=&sys->playerSpr[0], i=0; i<4; i++, spr++) {
        spr->mode = 0;
    }
    for(i=0; i<10; i++) {
        lbl_1_bss_798[i][0] = model->mdlId[MDMDL_CHR+i];
        lbl_1_bss_748[i][0] = model->posP[MDMDL_CHR+i];
        lbl_1_bss_6F8[i][0] = model->rotP[MDMDL_CHR+i];
        lbl_1_bss_6A8[i][0] = model->scaleP[MDMDL_CHR+i];
        if(sys->gameType == 0) {
            lbl_1_bss_798[i][1] = model->mdlId[MDMDL_CHR_VOLLEY+i];
            lbl_1_bss_748[i][1] = model->posP[MDMDL_CHR_VOLLEY+i];
            lbl_1_bss_6F8[i][1] = model->rotP[MDMDL_CHR_VOLLEY+i];
            lbl_1_bss_6A8[i][1] = model->scaleP[MDMDL_CHR_VOLLEY+i];
        } else if(sys->gameType == 1) {
            lbl_1_bss_798[i][1] = model->mdlId[MDMDL_CHR_HOCKEY+i];
            lbl_1_bss_748[i][1] = model->posP[MDMDL_CHR_HOCKEY+i];
            lbl_1_bss_6F8[i][1] = model->rotP[MDMDL_CHR_HOCKEY+i];
            lbl_1_bss_6A8[i][1] = model->scaleP[MDMDL_CHR_HOCKEY+i];
        }
    }
    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        fx = &sys->playerSprFx[0];
        for(spr=&sys->playerSpr[0], i=0; i<4; i++, spr++) {
            switch(spr->mode) {
                case 1:
                    Hu3DModelAttrSet(lbl_1_bss_798[sys->chrSel[i]][1], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_798[sys->chrSel[i]][0], HU3D_ATTR_DISPOFF);
                    if(sys->chrSel[i] == 8) {
                        Hu3DModelLayerSet(lbl_1_bss_798[sys->chrSel[i]][0], 2);
                    } else {
                        Hu3DModelLayerSet(lbl_1_bss_798[sys->chrSel[i]][0], 1);
                    }
                    Hu3D3Dto2D(lbl_1_bss_748[sys->chrSel[i]][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_690);
                    lbl_1_bss_690.x += lbl_1_data_338[sys->gameType][sys->chrSel[i]].x;
                    lbl_1_bss_690.y += lbl_1_data_338[sys->gameType][sys->chrSel[i]].y;
                    lbl_1_bss_690.z = lbl_1_data_338[sys->gameType][sys->chrSel[i]].z;
                    Hu3D2Dto3D(&lbl_1_bss_690, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_69C);
                    *lbl_1_bss_748[sys->chrSel[i]][0] = lbl_1_bss_69C;
                    fn_1_15418(sys->chrSel[i]+1, 0);
                    fn_1_15A40(sys->chrSel[i]+18);
                    Hu3D3Dto2D(lbl_1_bss_748[sys->chrSel[i]][0], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_690);
                    lbl_1_bss_690.x += lbl_1_data_428[sys->gameType][sys->chrSel[i]].x;
                    lbl_1_bss_690.y += lbl_1_data_428[sys->gameType][sys->chrSel[i]].y;
                    lbl_1_bss_690.z = lbl_1_data_428[sys->gameType][sys->chrSel[i]].z;
                    Hu3D2Dto3D(&lbl_1_bss_690, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_69C);
                    Hu3DModelAttrReset(model->mdlId[MDMDL_TOUEI1+i], HU3D_ATTR_DISPOFF);
                    *model->posP[MDMDL_TOUEI1+i] = lbl_1_bss_69C;
                    Hu3DModelAttrReset(model->mdlId[MDMDL_TOUEI1+i], HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(model->mdlId[MDMDL_TOUEI1+i], HU3D_MOTATTR_PAUSE);
                    Hu3DMotionSpeedSet(model->mdlId[MDMDL_TOUEI1+i], 5);
                    Hu3DMotionTimeSet(model->mdlId[MDMDL_TOUEI1+i], 0);
                    if(sys->chrSel[i] == 8) {
                        Hu3DModelLayerSet(model->mdlId[MDMDL_TOUEI1+i], 2);
                    } else {
                        Hu3DModelLayerSet(model->mdlId[MDMDL_TOUEI1+i], 1);
                    }
                    fn_1_146D0();
                    Hu3DMotionSet(lbl_1_bss_798[sys->chrSel[i]][0], model->motId[sys->chrSel[i]*3+4]);
                    Hu3DModelAttrReset(lbl_1_bss_798[sys->chrSel[i]][0], HU3D_MOTATTR_LOOP);
                    Hu3DModelAttrReset(lbl_1_bss_798[sys->chrSel[i]][0], HU3D_MOTATTR_PAUSE);
                    lbl_1_data_764[i] = 0;
                    fx[i].mode = 1;
                    spr->mode = 2;
                    break;
                
                case 2:
                    if(fx[i].mode == 3) {
                        spr->mode = 3;
                    }
                    break;
                
                case 3:
                    // NONMATCHING: original keeps the Hu3DMotionEndCheck result in a (zero-initialised) local; same logic.
                    if(lbl_1_data_764[i] == 0 && Hu3DMotionEndCheck(lbl_1_bss_798[sys->chrSel[i]][0]) == 1) {
                        Hu3DMotionShiftSet(lbl_1_bss_798[sys->chrSel[i]][0], model->motId[sys->chrSel[i]*3+3], 0, 32, HU3D_MOTATTR_LOOP);
                        lbl_1_data_764[i] = 1;
                    }
                    break;
                
                case 4:
                    lbl_1_data_764[i] = 1;
                    spr->mode = 3;
                    break;
                
                case 5:
                    Hu3DModelAttrSet(lbl_1_bss_798[sys->chrSel[i]][0], HU3D_ATTR_DISPOFF);
                    Hu3DModelAttrReset(lbl_1_bss_798[sys->chrSel[i]][1], HU3D_ATTR_DISPOFF);
                    if(sys->comDif[i] == 0) {
                    } else if(sys->comDif[i] == 1) {
                        sys->comDif[i] = 0;
                    }
                    fx[i].mode = 0;
                    HuSprAttrSet(sprite->grpId[3], i, HUSPR_ATTR_DISPOFF);
                    HuSprAttrSet(sprite->grpId[4], i, HUSPR_ATTR_DISPOFF);
                    Hu3DModelAttrSet(model->mdlId[MDMDL_TOUEI1+i], HU3D_ATTR_DISPOFF);
                    spr->mode = 6;
                    break;
                
                case 6:
                    spr->mode = 7;
                    break;
                
                case 7:
                    break;
            }
        }
        HuPrcVSleep();
    }
}

// Character rotation process
static void fn_1_2554(void)
{
    MDBEACH_CHR *chr;
    int i;
    MDMODEL_WORK *model;
    HuVecF *rotP;
    MDCAMERA_WORK *camera;
    MDSPRITE_WORK *sprite;
    HuVecF *posP;
    HuVecF *scaleP;
    camera = sys->camera;
    model = sys->model;
    sprite = sys->sprite;
    for(chr=&sys->chr[0], i=0; i<10; i++, chr++) {
        chr->speed = 0;
        chr->mode = 0;
    }
    while(1) {
        camera = sys->camera;
        model = sys->model;
        sprite = sys->sprite;
        for(chr=&sys->chr[0], i=0; i<10; i++, chr++) {
            if(sys->gameType == 0) {
                posP = model->posP[MDMDL_CHR_VOLLEY+i];
                rotP = model->rotP[MDMDL_CHR_VOLLEY+i];
                scaleP = model->scaleP[MDMDL_CHR_VOLLEY+i];
            } else if(sys->gameType == 1) {
                posP = model->posP[MDMDL_CHR_HOCKEY+i];
                rotP = model->rotP[MDMDL_CHR_HOCKEY+i];
                scaleP = model->scaleP[MDMDL_CHR_HOCKEY+i];
            }
            switch(chr->mode) {
                case 0:
                    break;

                case 1:
                    chr->time = 0;
                    chr->ofsTime = 0;
                    chr->t = 0;
                    chr->ofsT = 0;
                    chr->startSpeed = chr->speed;
                    chr->mode = 2;
                    break;
                
                case 2:
                    MdMathOscillate(MDMATH_OSC_90_REV, &chr->time, &chr->t, 30);
                    MdMathLerp(&chr->speed, chr->startSpeed, 8, chr->t);
                    rotP->y += chr->speed;
                    MdMathAngleClamp(&rotP->y);
                    if(chr->time >= 1) {
                        chr->mode = 3;
                    }
                    break;
                
                case 3:
                    rotP->y += chr->speed;
                    MdMathAngleClamp(&rotP->y);
                    break;
                
                case 4:
                    chr->time = 0;
                    chr->ofsTime = 0;
                    chr->t = 0;
                    chr->ofsT = 0;
                    chr->startRot = rotP->y;
                    chr->mode = 5;
                    break;
                
                case 5:
                    MdMathOscillate(MDMATH_OSC_90, &chr->time, &chr->t, 60);
                    MdMathOscillate(MDMATH_OSC_180, &chr->ofsTime, &chr->ofsT, 60);
                    MdMathLerpOfs(&rotP->y, chr->startRot, 360, chr->t, 0.2f*chr->ofsT);
                    if(chr->time >= 1) {
                        MdMathAngleClamp(&rotP->y);
                        chr->mode = 6;
                    }
                    break;

                case 6:
                    break;
            }
        }
        HuPrcVSleep();
    }
}

// Message window processes
static void fn_1_28C8(void)
{
    MDMESS_WORK *mess;
    mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, 0);
        HuPrcVSleep();
    }
}

static void fn_1_290C(void)
{
    MDMESS_WORK *mess;
    mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, 1);
        MdMessMain(mess, 3);
        MdMessMain(mess, 4);
        HuPrcVSleep();
    }
}

static void fn_1_2968(void)
{
    MDMESS_WORK *mess;
    mess = sys->mess;
    while(1) {
        mess = sys->mess;
        MdMessMain(mess, 2);
        HuPrcVSleep();
    }
}

void MdInit(void)
{
    MdSpriteCreate(sys->sprite);
    HuPrcVSleep();
    MdModelCreate(sys->model, sys->camera);
    HuPrcVSleep();
    HuDataDirClose(DATA_mdbeach);
    HuPrcVSleep();
    MdToueiMdlInit();
    sys->starProc = HuPrcChildCreate(fn_1_A30, 106, 12288, 0, sys->objman);
    sys->chrProc = HuPrcChildCreate(fn_1_2554, 107, 12288, 0, sys->objman);
    sys->modelProc = HuPrcChildCreate(fn_1_19AC, 108, 12288, 0, sys->objman);
    sys->playerSprProc = HuPrcChildCreate(fn_1_15AC, 109, 12288, 0, sys->objman);
    sys->mainWinProc = HuPrcChildCreate(fn_1_28C8, 110, 4096, 0, sys->objman);
    sys->textWinProc = HuPrcChildCreate(fn_1_290C, 111, 4096, 0, sys->objman);
    sys->textWinProc2 = HuPrcChildCreate(fn_1_2968, 112, 4096, 0, sys->objman);
    sys->loadState = MDBEACH_LOAD_STATE_NONE;
    sys->loadAsyncStat = 0;
    sys->loadProcReady = FALSE;
    sys->loadDir = DATA_mdomake;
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
    HuAudAllStop();
    MdMessKill(sys->mess);
    if(sys->ovlCallMode == MD_OVLCALL_GOTO) {
        omOvlGotoEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_CALL) {
        omOvlCallEx(sys->nextDll, TRUE, 0, 0);
    } else if(sys->ovlCallMode == MD_OVLCALL_RETURN) {
        omOvlReturnEx(1, 1);
    }
    HuPrcEnd();
    while(1) {
        HuPrcVSleep();
    }
}

// Flow mode 0: init
static void fn_1_2D3C(void)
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
    MdSpriteDispSet(sprite, 4, FALSE);
    MdSpriteDispSet(sprite, 5, FALSE);
    MdSpriteDispSet(sprite, 6, FALSE);
    MdSpriteDispSet(sprite, 7, FALSE);
    MdSpriteDispSet(sprite, 8, FALSE);
    HuSprDispOn(sprite->grpId[5], sys->gameType);
    HuSprDispOn(sprite->grpId[5], 2);
    Hu3DModelDispOn(model->mdlId[MDMDL_STAR]);
    for(i=0; i<10; i++) {
        Hu3DModelDispOff(model->mdlId[MDMDL_CHR+i]);
    }
    for(i=0; i<10; i++) {
        Hu3DModelDispOff(model->mdlId[MDMDL_CHR_VOLLEY+i]);
    }
    for(i=0; i<10; i++) {
        Hu3DModelDispOff(model->mdlId[MDMDL_CHR_HOCKEY+i]);
    }
    for(i=0; i<8; i++) {
        Hu3DModelDispOff(model->mdlId[31+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[39+i]);
    }
    for(i=0; i<4; i++) {
        Hu3DModelDispOff(model->mdlId[MDMDL_TOUEI1+i]);
    }
    for(i=0; i<2; i++) {
        Hu3DModelDispOff(model->mdlId[47+i]);
    }
    for(i=0; i<3; i++) {
        Hu3DModelDispOff(model->mdlId[49+i]);
    }
    Hu3DModelDispOn(model->mdlId[52]);
    CharMotionVoiceOnSet(0, 47, FALSE);
    CharMotionVoiceOnSet(1, 6, FALSE);
    CharMotionVoiceOnSet(2, 6, FALSE);
    CharMotionVoiceOnSet(3, 6, FALSE);
    CharMotionVoiceOnSet(4, 6, FALSE);
    CharMotionVoiceOnSet(5, 6, FALSE);
    CharMotionVoiceOnSet(6, 6, FALSE);
    CharMotionVoiceOnSet(7, 6, FALSE);
    CharMotionVoiceOnSet(8, 6, FALSE);
    CharMotionVoiceOnSet(9, 6, FALSE);
    MdProcTbl[0](0);
    HuPrcVSleep();
    if(sys->evtNo == 0 || sys->evtNo == 1) {
        sys->loadState = MDBEACH_LOAD_STATE_BOARD_LOAD;
        sys->loadDir = lbl_1_data_150[sys->gameType];
    } else {
        CharDataClose(-1);
        sys->loadState = MDBEACH_LOAD_STATE_WAIT;
        sys->loadProcReady = FALSE;
    }
    if(sys->evtNo <= 1) {
        sys->subMode = 0;
        sys->flowMode = MDBEACH_FLOW_1;
    } else {
        sys->subMode = 10;
        sys->flowMode = MDBEACH_FLOW_5;
    }
}

// Flow mode 1: mode select
static void fn_1_31A8(void)
{
    MDMODEL_WORK *model = sys->model;
    MDMESS_WORK *mess = sys->mess;
    MDBEACH_STAR *star = sys->star;
    int choice;
    switch(sys->subMode) {
        case 0:
            MdProcTbl[0](0);
            lbl_1_bss_0 = 0;
            sys->subMode = 1;
            break;
        
        case 1:
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 0, 30);
            fn_1_15A40(0);
            while(WipeCheckEnd()) {
                HuPrcVSleep();
            }
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            MdMessWinOpen(mess, 1, 1, 0, 0, 1, 32.0f, 340.0f, 0x200, 0x20, 0.0f);
            MdMessWinOpen(mess, 3, 1, 0, 0, 3, 288.0f, -64.0f, 0xE0, 0x20, 0.0f);
            MdMessWinOpen(mess, 4, 1, 0, 0, 4, 288.0f, -64.0f, 0xE0, 0x20, 0.0f);
            MdMessWinSpeedSet(mess, 1, 0);
            MdMessWinSpeedSet(mess, 3, 0);
            MdMessWinSpeedSet(mess, 4, 0);
            MdMessWinAttrSet(mess, 1, 0x800);
            MdMessWinAttrSet(mess, 3, 0x800);
            MdMessWinAttrSet(mess, 4, 0x800);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            fn_1_15A40(28);
            if(sys->gameType == 0) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0), MDMESS_WIN_LIST_END);
            } else if(sys->gameType == 1) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0), MDMESS_WIN_LIST_END);
            }
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            MdMessWinMesSet(mess, 0, TRUE, MDMESS_VOLLEY(1), MDMESS_WIN_LIST_END);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            choice = MdMessWinChoiceGet(mess, 0);
            if(choice == -1 || choice == 1) {
                lbl_1_bss_0 = 0;
            } else if(choice == 0) {
                lbl_1_bss_0 = 1;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                while(!MdProcTbl[12](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                star->motNext = 3;
                star->mode = 7;
                while(star->mode != 9) {
                    HuPrcVSleep();
                }
                if(sys->gameType == 0) {
                    MdMessWinOpen(mess, 2, 0, 0, 0, 2, 196.0f, 120.0f, 0xB8, 0x60, 1.0f);
                } else if(sys->gameType == 1) {
                    MdMessWinOpen(mess, 2, 0, 0, 0, 2, 112.0f, 120.0f, 0x160, 0x80, 1.0f);
                }
                MdMessWinSpeedSet(mess, 2, 0);
                while(!MdMessWinCheck(mess, 2)) {
                    HuPrcVSleep();
                }
                if(sys->gameType == 0) {
                    MdMessWinMesSet(mess, 2, FALSE, MESSNUM(MESS_MGINST, 0x179), MDMESS_WIN_LIST_END);
                } else if(sys->gameType == 1) {
                    MdMessWinMesSet(mess, 2, FALSE, MESSNUM(MESS_MGINST, 0x17E), MDMESS_WIN_LIST_END);
                }
                star->motNext = 2;
                MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                MdMessWinPad1Set(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                if(sys->gameType == 0) {
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0x12), MDMESS_WIN_LIST_END);
                } else if(sys->gameType == 1) {
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0xE), MDMESS_WIN_LIST_END);
                }
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 0);
                MdMessWinClose(mess, 2);
                while(!MdMessWinCheck(mess, 2)) {
                    HuPrcVSleep();
                }
            }
            if(lbl_1_bss_0 == 0) {
                star->motNext = 3;
            }
            MdMessWinClose(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            if(lbl_1_bss_0 == 0) {
                while(!MdProcTbl[12](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
            }
            fn_1_13CAC();
            sys->prevPlayerNum = sys->playerNum;
            if(lbl_1_bss_0 == 0) {
                star->mode = 7;
                while(star->mode != 9) {
                    HuPrcVSleep();
                }
            }
            while(!MdProcTbl[4](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(4)+sys->playerNum, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
            if(sys->maxPlayerNum > 1) {
                sys->unk2C4 = 0;
                while(!MdProcTbl[2](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
            }
            sys->subMode = 2;
            break;
        
        case 2:
            if(sys->maxPlayerNum > 1 && ((sys->pad->DStkDown[0] & 1) || (sys->pad->DStkDown[0] & 2))) {
                if(sys->pad->DStkDown[0] & 1) {
                    sys->prevPlayerNum = sys->playerNum;
                    if(--sys->playerNum == -1) {
                        sys->playerNum = sys->maxPlayerNum-1;
                    }
                    sys->cursorDir = 0;
                } else if(sys->pad->DStkDown[0] & 2) {
                    sys->prevPlayerNum = sys->playerNum;
                    sys->playerNum = ++sys->playerNum%sys->maxPlayerNum;
                    sys->cursorDir = 1;
                }
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(4)+sys->playerNum, MDMESS_WIN_LIST_END);
                fn_1_15A40(2);
                while(!MdProcTbl[4](sys->cursorDir+2)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                break;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_15A40(5);
                MdMessWinHomeClear(mess, 1);
                if(sys->gameType == 0) {
                    MdMessWinMesSet(mess, 0, TRUE, MDMESS_VOLLEY(3), MDMESS_WIN_LIST_END);
                } else if(sys->gameType == 1) {
                    MdMessWinMesSet(mess, 0, TRUE, MDMESS_HOCKEY(3), MDMESS_WIN_LIST_END);
                }
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, 0);
                if(choice == -1 || choice == 1) {
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(4)+sys->playerNum, MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                } else if(choice == 0) {
                    MdMessWinClose(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    WipeColorSet(255, 255, 255);
                    WipeCreate(2, 0, 30);
                    fn_1_15A40(1);
                    while(WipeCheckEnd()) {
                        HuPrcVSleep();
                    }
                    if(sys->evtNo == 0 || sys->evtNo == 1) {
                        while(sys->loadState != MDBEACH_LOAD_STATE_WAIT) {
                            HuPrcVSleep();
                        }
                    }
                    mgPauseExitF = FALSE;
                    sys->ovlCallMode = MD_OVLCALL_RETURN;
                    sys->nextDll = 0x5E;
                    sys->skipWipeF = TRUE;
                    sys->exitF = TRUE;
                }
            } else {
                if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                    fn_1_14050();
                    star->motNext = 3;
                    MdMessWinHomeClear(mess, 1);
                    MdMessWinClose(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    fn_1_15A40(3);
                    if(sys->maxPlayerNum > 1) {
                        sys->unk2C4 = 0;
                        while(!MdProcTbl[2](1)) {
                            HuPrcVSleep();
                        }
                        MdProcTbl[0](0);
                    }
                    while(!MdProcTbl[4](1)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    sys->subMode = 0;
                    sys->flowMode = MDBEACH_FLOW_2;
                }
            }
            break;
    }
}

// Flow mode 2: COM / player character select
static void fn_1_4138(void)
{
    MDBEACH_PLAYERSPR *fx;
    MDBEACH_PLAYERSPR *spr;
    MDBEACH_CHR *chr;
    int ret;
    MDBEACH_STAR *star;
    MDSPRITE_WORK *sprite;
    MDMODEL_WORK *model;
    int i;
    MDMESS_WORK *mess;
    model = sys->model;
    sprite = sys->sprite;
    mess = sys->mess;
    star = sys->star;
    fx = sys->playerSprFx;
    spr = sys->playerSpr;
    chr = sys->chr;
    switch(sys->subMode) {
        case 0:
            MdProcTbl[0](0);
            for(i=0; i<4; i++) {
                if(sys->padEnable[i] == 0) {
                    sys->chrSel[i] = 0;
                } else {
                    sys->chrSel[i] = i;
                }
                sys->selectF[i] = 0;
                sys->chrSelEnd[i] = sys->chrSel[i];
                sys->comDif[i] = 0;
            }
            sys->subMode = 1;
            return;
        
        case 1:
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(8), MDMESS_WIN_LIST_END);
            while(!MdProcTbl[5](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
            while(!MdProcTbl[11](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            for(i=0; i<4; i++) {
                if(sys->padEnable[i] != 0) {
                    chr[sys->chrSel[i]].mode = 1;
                }
            }
            sys->subMode = 2;
            return;
        
        case 2:
            if(sys->selectF[0] == 0 && (spr[0].mode == 0 || spr[0].mode == 3 || spr[0].mode == 7)
                && sys->selectF[1] == 0 && (spr[1].mode == 0 || spr[1].mode == 3 || spr[1].mode == 7)
                && sys->selectF[2] == 0 && (spr[2].mode == 0 || spr[2].mode == 3 || spr[2].mode == 7)
                && sys->selectF[3] == 0 && (spr[3].mode == 0 || spr[3].mode == 3 || spr[3].mode == 7)
                && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                fn_1_15A40(5);
                for(i=0; i<4; i++) {
                    Hu3DModelAttrSet(model->mdlId[39+i], 1);
                }
                for(i=0; i<4; i++) {
                    if(sys->padEnable[i] == 1) {
                        chr[sys->chrSel[i]].mode = 4;
                    }
                }
                MdSpriteDispSet(sprite, 3, FALSE);
                star->motNext = 3;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 1);
                while(!MdProcTbl[5](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                fn_1_13CAC();
                sys->prevPlayerNum = sys->playerNum;
                while(!MdProcTbl[4](4)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                MdMessWinPad1Set(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                star->motNext = 2;
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(4)+sys->playerNum, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                if(sys->maxPlayerNum > 1) {
                    sys->unk2C4 = 0;
                    while(!MdProcTbl[2](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                }
                sys->subMode = 2;
                sys->flowMode = MDBEACH_FLOW_1;
                return;
            }
            for(i=0; i<4; i++) {
                if(sys->padEnable[i] != 0 && (spr[i].mode == 0 || spr[i].mode == 3 || spr[i].mode == 7)) {
                    ret = fn_1_14A68(i, 0);
                    if(ret == 1) {
                        fn_1_15A40(2);
                        chr[sys->chrSel[i]].mode = 1;
                        chr[sys->chrSelEnd[i]].mode = 4;
                        fn_1_146D0();
                    } else if((HuPadBtnDown[i] & PAD_BUTTON_B) && sys->selectF[i] == 1) {
                        sys->selectF[i] = 0;
                        Hu3DModelAttrReset(model->mdlId[39+i], 1);
                        spr[i].mode = 5;
                        fn_1_15A40(5);
                    } else if((HuPadBtnDown[i] & PAD_BUTTON_A) && sys->selectF[i] == 0) {
                        sys->selectF[i] = 1;
                        Hu3DModelAttrSet(model->mdlId[39+i], 1);
                        spr[i].mode = 1;
                        fn_1_15A40(4);
                        fn_1_15A40(sys->chrSel[i]+7);
                    }
                }
            }
            if(((sys->selectF[0] == 1 && spr[0].mode == 3) || sys->padEnable[0] == 0)
                && ((sys->selectF[1] == 1 && spr[1].mode == 3) || sys->padEnable[1] == 0)
                && ((sys->selectF[2] == 1 && spr[2].mode == 3) || sys->padEnable[2] == 0)
                && ((sys->selectF[3] == 1 && spr[3].mode == 3) || sys->padEnable[3] == 0)) {
                if(sys->playerNum == 3) {
                    sys->subMode = 4;
                    return;
                }
                sys->comIdx = 0;
                fn_1_14F44();
                fn_1_146D0();
                Hu3DModelAttrReset(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                model->scaleP[39+sys->comOrder[sys->comIdx]]->x = 4.0f;
                model->scaleP[39+sys->comOrder[sys->comIdx]]->y = 4.0f;
                model->scaleP[39+sys->comOrder[sys->comIdx]]->z = 4.0f;
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 1;
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(9), MDMESS_WIN_LIST_END);
                sys->subMode = 3;
                return;
            }
            return;
        
        case 3:
            if(sys->comIdx == 0 && (HuPadBtnDown[0] & PAD_BUTTON_B)) {
                for(i=0; i<4; i++) {
                    if(sys->selectF[i] == 1) {
                        spr[i].mode = 5;
                        sys->selectF[i] = 0;
                    }
                }
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 4;
                Hu3DModelAttrSet(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(8), MDMESS_WIN_LIST_END);
                fn_1_15A40(5);
                while(spr[0].mode != 7) {
                    HuPrcVSleep();
                }
                while(!MdProcTbl[11](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                for(i=0; i<4; i++) {
                    if(sys->padEnable[i] != 0) {
                        chr[sys->chrSel[i]].mode = 1;
                    }
                }
                sys->subMode = 2;
                return;
            }
            if(fn_1_14A68(sys->comOrder[sys->comIdx], 1) == 1) {
                fn_1_15A40(2);
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 1;
                chr[sys->chrSelEnd[sys->comOrder[sys->comIdx]]].mode = 4;
                fn_1_146D0();
                return;
            }
            if((HuPadBtnDown[0] & PAD_BUTTON_B) && sys->comIdx > 0) {
                Hu3DModelAttrSet(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 4;
                sys->comIdx--;
                fn_1_15A40(5);
                spr[sys->comOrder[sys->comIdx]].mode = 5;
                while(spr[sys->comOrder[sys->comIdx]].mode != 7) {
                    HuPrcVSleep();
                }
                Hu3DModelAttrReset(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 1;
                sys->selectF[sys->comOrder[sys->comIdx]] = 0;
                fn_1_146D0();
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                spr[sys->comOrder[sys->comIdx]].mode = 1;
                Hu3DModelAttrSet(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                if(sys->comIdx+1 < 3-sys->playerNum) {
                    fn_1_15A40(4);
                } else {
                    fn_1_15A40(3);
                }
                fn_1_15A40(sys->chrSel[sys->comOrder[sys->comIdx]]+7);
                while(spr[sys->comOrder[sys->comIdx]].mode != 3) {
                    HuPrcVSleep();
                }
                sys->selectF[sys->comOrder[sys->comIdx]] = 1;
                sys->comIdx++;
                if(sys->comIdx < 3-sys->playerNum) {
                    fn_1_14F44();
                    fn_1_146D0();
                    chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 1;
                    Hu3DModelAttrReset(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                    model->scaleP[39+sys->comOrder[sys->comIdx]]->x = 4.0f;
                    model->scaleP[39+sys->comOrder[sys->comIdx]]->y = 4.0f;
                    model->scaleP[39+sys->comOrder[sys->comIdx]]->z = 4.0f;
                    return;
                }
                if(sys->comIdx >= 3-sys->playerNum) {
                    sys->subMode = 4;
                    return;
                }
            }
            break;
        
        case 4:
            star->motNext = 3;
            MdMessWinClose(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            MdMessWinHomeClear(mess, 1);
            while(!MdProcTbl[5](2)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            while(!MdProcTbl[6](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            sys->subMode = 0;
            sys->flowMode = MDBEACH_FLOW_3;
            break;
    }
}

// Flow mode 3: team select
static void fn_1_57A8(void)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMESS_WORK *mess = sys->mess;
    MDBEACH_STAR *star = sys->star;
    MDBEACH_PLAYERSPR *fx = sys->playerSprFx;
    MDBEACH_PLAYERSPR *spr = sys->playerSpr;
    MDBEACH_CHR *chr = sys->chr;
    int i;
    int teamMax;
    switch(sys->subMode) {
        case 0:
            MdProcTbl[0](0);
            sys->teamCursor = 0;
            fn_1_15048();
            fn_1_153C8();
            sys->subMode = 1;
            return;
        
        case 1:
            MdMessWinMesSet(mess, 3, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 4, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(10), MDMESS_WIN_LIST_END);
            while(MdProcTbl[7](0) == 0) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
            sys->unk2C4 = 1;
            while(MdProcTbl[2](0) == 0) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            sys->subMode = 2;
            return;
        
        case 5:
            MdProcTbl[5](0x61);
            return;
        
        case 2:
            if((sys->pad->DStkDown[0] & 1) || (sys->pad->DStkDown[0] & 2)) {
                if(sys->pad->DStkDown[0] & 1) {
                    sys->cursorDir = 0;
                    if(--sys->teamCursor == -1) {
                        sys->teamCursor = 2;
                    }
                } else if(sys->pad->DStkDown[0] & 2) {
                    sys->cursorDir = 1;
                    sys->teamCursor = ++sys->teamCursor%3;
                }
                fn_1_15A40(2);
                fn_1_153C8();
                fn_1_15048();
                while(!MdProcTbl[6](2)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_15A40(5);
                for(i=0; i<4; i++) {
                    chr[sys->chrSel[i]].mode = 4;
                }
                star->motNext = 3;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 1);
                sys->unk2C4 = 1;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[7](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[6](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[5](3)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                if(sys->playerNum == 3) {
                    MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                    MdMessWinPad1Set(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    star->motNext = 2;
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(8), MDMESS_WIN_LIST_END);
                    while(1) {
                        if(spr[1].mode == 7 && spr[2].mode == 7 && spr[3].mode == 7) {
                            break;
                        }
                        HuPrcVSleep();
                    }
                    MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                    while(!MdProcTbl[11](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    for(i=0; i<4; i++) {
                        if(sys->padNoEnable[i] != -1) {
                            chr[sys->chrSel[i]].mode = 1;
                        }
                    }
                    sys->subMode = 2;
                    sys->flowMode = MDBEACH_FLOW_2;
                    return;
                }
                MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                MdMessWinPad1Set(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                star->motNext = 2;
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(9), MDMESS_WIN_LIST_END);
                while(1) {
                    if((sys->padEnable[1] == 1 || (sys->padEnable[1] == 0 && spr[1].mode == 7))
                        && (sys->padEnable[2] == 1 || (sys->padEnable[2] == 0 && spr[2].mode == 7))
                        && (sys->padEnable[3] == 1 || (sys->padEnable[3] == 0 && spr[3].mode == 7))) {
                        break;
                    }
                    HuPrcVSleep();
                }
                sys->comIdx = 0;
                fn_1_14F44();
                fn_1_146D0();
                MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                Hu3DModelAttrReset(model->mdlId[39+sys->comOrder[sys->comIdx]], 1);
                model->scaleP[39+sys->comOrder[sys->comIdx]]->x = 4.0f;
                model->scaleP[39+sys->comOrder[sys->comIdx]]->y = 4.0f;
                model->scaleP[39+sys->comOrder[sys->comIdx]]->z = 4.0f;
                chr[sys->chrSel[sys->comOrder[sys->comIdx]]].mode = 1;
                sys->subMode = 3;
                sys->flowMode = MDBEACH_FLOW_2;
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_15A40(3);
                MdMessWinMesSet(mess, 3, FALSE, sys->teamNo[0]+MESS_TEAMNAME_START, MDMESS_WIN_LIST_END);
                MdMessWinMesSet(mess, 4, FALSE, sys->teamNo[1]+MESS_TEAMNAME_START, MDMESS_WIN_LIST_END);
                sys->unk2C4 = 1;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                if(sys->playerNum == 3) {
                    sys->subMode = 4;
                    return;
                }
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0x13), MDMESS_WIN_LIST_END);
                for(i=0; i<4; i++) {
                    sys->teamSel[i] = 1;
                    HuSprBankSet(sprite->grpId[4], i, sys->teamSel[i]);
                }
                sys->comIdx = 0;
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                HuSprAttrSet(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                HuSprAttrReset(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                fn_1_146D0();
                sys->subMode = 3;
            }
            return;
        
        case 3:
            if(GW_UNLOCKED(GwCommon.veryHardUnlock) == 1) {
                teamMax = 4;
            } else {
                teamMax = 3;
            }
            if((sys->pad->DStkDown[0] & 1) || (sys->pad->DStkDown[0] & 2)) {
                if(sys->pad->DStkDown[0] & 1) {
                    if(--sys->teamSel[sys->teamOrder[sys->comIdx]] == -1) {
                        sys->teamSel[sys->teamOrder[sys->comIdx]] = teamMax-1;
                    }
                    sys->cursorDir = 0;
                } else if(sys->pad->DStkDown[0] & 2) {
                    sys->teamSel[sys->teamOrder[sys->comIdx]] = ++sys->teamSel[sys->teamOrder[sys->comIdx]]%teamMax;
                    sys->cursorDir = 1;
                }
                fn_1_15A40(2);
                fn_1_146D0();
                HuSprBankSet(sprite->grpId[4], sys->teamOrder[sys->comIdx], sys->teamSel[sys->teamOrder[sys->comIdx]]);
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](sys->cursorDir+2)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_15A40(5);
                if(sys->comIdx == 0) {
                    HuSprAttrReset(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                    HuSprAttrSet(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                    sys->unk2C4 = 2;
                    while(!MdProcTbl[2](1)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    sys->unk2C4 = 1;
                    while(!MdProcTbl[2](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(10), MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 3, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 4, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                    sys->subMode = 2;
                    return;
                }
                HuSprAttrReset(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                HuSprAttrSet(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                sys->comIdx--;
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                HuSprAttrSet(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                HuSprAttrReset(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                fn_1_146D0();
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                if(sys->comIdx+1 >= 3-sys->playerNum) {
                    fn_1_15A40(3);
                } else {
                    fn_1_15A40(4);
                }
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                sys->comIdx++;
                if(sys->comIdx >= 3-sys->playerNum) {
                    sys->subMode = 4;
                    return;
                }
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                HuSprAttrSet(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                HuSprAttrReset(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                fn_1_146D0();
                return;
            }
            break;
        
        case 4:
            star->motNext = 3;
            MdMessWinClose(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            MdMessWinHomeClear(mess, 1);
            sys->subMode = 0;
            if(sys->gameType == 0) {
                sys->flowMode = MDBEACH_FLOW_4;
                return;
            }
            if(sys->gameType == 1) {
                sys->flowMode = MDBEACH_FLOW_5;
            }
            break;
    }
}

// Flow mode 4: game rule select
static void fn_1_6E9C(void)
{
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMESS_WORK *mess = sys->mess;
    MDBEACH_STAR *star = sys->star;
    MDBEACH_PLAYERSPR *fx = sys->playerSprFx;
    MDBEACH_PLAYERSPR *spr = sys->playerSpr;
    int i;
    switch(sys->subMode) {
        case 0:
            MdProcTbl[0](0);
            sys->modeSel = 0;
            sys->subMode = 1;
            return;
        
        case 1:
            while(!MdProcTbl[9](1)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            while(!MdProcTbl[10](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xC)+sys->modeSel, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
            sys->unk2C4 = 3;
            while(!MdProcTbl[2](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            sys->subMode = 2;
            return;
        
        case 2:
            if((sys->pad->DStkDown[0] & 1) || (sys->pad->DStkDown[0] & 2)) {
                sys->modeSelPrev = sys->modeSel;
                if(sys->pad->DStkDown[0] & 1) {
                    if(--sys->modeSel == -1) {
                        sys->modeSel = 2;
                    }
                    sys->cursorDir = 0;
                } else if(sys->pad->DStkDown[0] & 2) {
                    sys->modeSel = ++sys->modeSel%3;
                    sys->cursorDir = 1;
                }
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xC)+sys->modeSel, MDMESS_WIN_LIST_END);
                fn_1_15A40(2);
                while(!MdProcTbl[10](2)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_15A40(5);
                star->motNext = 3;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 1);
                sys->unk2C4 = 3;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[10](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[9](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                if(sys->playerNum == 3) {
                    MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                    MdMessWinPad1Set(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    star->motNext = 2;
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(10), MDMESS_WIN_LIST_END);
                    for(i=0; i<3; i++) {
                        if(sys->comOrder[i] != -1) {
                            HuSprAttrReset(sprite->grpId[3], sys->comOrder[i], 4);
                            HuSprAttrSet(sprite->grpId[4], sys->comOrder[i], 4);
                        }
                    }
                    MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 3, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 4, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                    sys->unk2C4 = 1;
                    while(!MdProcTbl[2](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    sys->subMode = 2;
                    sys->flowMode = MDBEACH_FLOW_3;
                    return;
                }
                MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                MdMessWinPad1Set(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                star->motNext = 2;
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0x13), MDMESS_WIN_LIST_END);
                for(i=0; i<4; i++) {
                    HuSprBankSet(sprite->grpId[4], i, sys->teamSel[i]);
                }
                sys->comIdx = 0;
                for(i=0; i<3; i++) {
                    if(sys->comOrder[i] != -1) {
                        HuSprAttrReset(sprite->grpId[3], sys->comOrder[i], 4);
                        HuSprAttrSet(sprite->grpId[4], sys->comOrder[i], 4);
                    }
                }
                MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                sys->unk2C4 = 2;
                while(!MdProcTbl[2](0)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                HuSprAttrSet(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                HuSprAttrReset(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                fn_1_146D0();
                sys->subMode = 3;
                sys->flowMode = MDBEACH_FLOW_3;
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                fn_1_15A40(3);
                star->motNext = 3;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 1);
                sys->unk2C4 = 3;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                sys->subMode = 0;
                sys->flowMode = MDBEACH_FLOW_5;
            }
    }
}

// Flow mode 5: option select / start game
static void fn_1_79EC(void)
{
    int i;
    int choice;
    MDBEACH_PLAYERSPR *fx;
    MDBEACH_PLAYERSPR *spr;
    MDBEACH_CHR *chr;
    MDMESS_WORK *mess;
    MDBEACH_STAR *star;
    MDSPRITE_WORK *sprite;
    MDMODEL_WORK *model;

    model = sys->model;
    sprite = sys->sprite;
    mess = sys->mess;
    star = sys->star;
    fx = sys->playerSprFx;
    spr = sys->playerSpr;
    chr = sys->chr;
    switch(sys->subMode) {
        case 0:
            MdProcTbl[0](0);
            if(sys->gameType == 0) {
                sys->optSel = 0;
            } else if(sys->gameType == 1) {
                sys->optSel = 0;
            }
            if(sys->gameType == 0) {
                HuSprBankSet(sprite->grpId[7], 1, sys->optSel);
            } else if(sys->gameType == 1) {
                HuSprBankSet(sprite->grpId[8], 1, sys->optSel);
            }
            sys->subMode = 1;
            return;
        
        case 1:
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            if(sys->gameType == 0) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xF), MDMESS_WIN_LIST_END);
            } else if(sys->gameType == 1) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0xB), MDMESS_WIN_LIST_END);
            }
            while(!MdProcTbl[8](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 0x21), MDMESS_WIN_LIST_END);
            sys->unk2C4 = 4;
            while(!MdProcTbl[2](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            sys->subMode = 2;
            return;
        
        case 2:
            if((sys->pad->DStkDown[0] & 1) || (sys->pad->DStkDown[0] & 2)) {
                if(sys->pad->DStkDown[0] & 1) {
                    if(sys->gameType == 0) {
                        if(--sys->optSel == -1) {
                            sys->optSel = 2;
                        }
                    } else if(sys->gameType == 1) {
                        if(--sys->optSel == -1) {
                            sys->optSel = 2;
                        }
                    }
                    sys->cursorDir = 0;
                } else if(sys->pad->DStkDown[0] & 2) {
                    if(sys->gameType == 0) {
                        sys->optSel = ++sys->optSel%3;
                    } else if(sys->gameType == 1) {
                        sys->optSel = ++sys->optSel%3;
                    }
                    sys->cursorDir = 1;
                }
                fn_1_15A40(2);
                if(sys->gameType == 0) {
                    HuSprBankSet(sprite->grpId[7], 1, sys->optSel);
                } else if(sys->gameType == 1) {
                    HuSprBankSet(sprite->grpId[8], 1, sys->optSel);
                }
                sys->unk2C4 = 4;
                while(!MdProcTbl[2](sys->cursorDir+2)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                return;
            }
            if(HuPadBtnDown[0] & PAD_BUTTON_X) {
                fn_1_15A40(5);
                MdMessWinHomeClear(mess, 1);
                if(sys->gameType == 0) {
                    MdMessWinMesSet(mess, 0, TRUE, MDMESS_VOLLEY(3), MDMESS_WIN_LIST_END);
                } else if(sys->gameType == 1) {
                    MdMessWinMesSet(mess, 0, TRUE, MDMESS_HOCKEY(3), MDMESS_WIN_LIST_END);
                }
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, 0);
                if(choice == -1 || choice == 1) {
                        if(sys->gameType == 0) {
                            MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xF), MDMESS_WIN_LIST_END);
                        } else if(sys->gameType == 1) {
                            MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0xB), MDMESS_WIN_LIST_END);
                        }
                        MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 0x21), MDMESS_WIN_LIST_END);
                        return;
                } else if(choice == 0) {
                        star->motNext = 3;
                        MdMessWinHomeClear(mess, 0);
                        sys->unk2C4 = 4;
                        while(!MdProcTbl[2](1)) {
                            HuPrcVSleep();
                        }
                        MdProcTbl[0](0);
                        MdMessWinClose(mess, 0);
                        while(!MdMessWinCheck(mess, 0)) {
                            HuPrcVSleep();
                        }
                        WipeColorSet(255, 255, 255);
                        WipeCreate(2, 0, 30);
                        fn_1_15A40(1);
                        while(WipeCheckEnd()) {
                            HuPrcVSleep();
                        }
                        if(sys->evtNo == 0 || sys->evtNo == 1) {
                            while(sys->loadState != MDBEACH_LOAD_STATE_WAIT) {
                                HuPrcVSleep();
                            }
                        }
                        mgPauseExitF = FALSE;
                        sys->ovlCallMode = MD_OVLCALL_RETURN;
                        sys->nextDll = 0x5E;
                        sys->skipWipeF = TRUE;
                        sys->exitF = TRUE;
                        return;
                }
            } else if(HuPadBtnDown[0] & PAD_BUTTON_B) {
                fn_1_15A40(5);
                star->motNext = 3;
                MdMessWinClose(mess, 0);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                MdMessWinHomeClear(mess, 1);
                sys->unk2C4 = 4;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                while(!MdProcTbl[8](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                if(sys->gameType == 0) {
                    MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                    MdMessWinPad1Set(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    star->motNext = 2;
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xC)+sys->modeSel, MDMESS_WIN_LIST_END);
                    MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                    sys->unk2C4 = 3;
                    while(!MdProcTbl[2](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    sys->subMode = 2;
                    sys->flowMode = MDBEACH_FLOW_4;
                    return;
                }
                if(sys->gameType == 1) {
                    if(sys->playerNum == 3) {
                        MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                        MdMessWinPad1Set(mess, 0);
                        while(!MdMessWinCheck(mess, 0)) {
                            HuPrcVSleep();
                        }
                        star->motNext = 2;
                        MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(10), MDMESS_WIN_LIST_END);
                        for(i=0; i<3; i++) {
                            if(sys->comOrder[i] != -1) {
                                HuSprAttrReset(sprite->grpId[3], sys->comOrder[i], 4);
                                HuSprAttrSet(sprite->grpId[4], sys->comOrder[i], 4);
                            }
                        }
                        MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                        MdMessWinMesSet(mess, 3, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                        MdMessWinMesSet(mess, 4, FALSE, MESSNUM(MESS_TEAMNAME, 0x2D), MDMESS_WIN_LIST_END);
                        sys->unk2C4 = 1;
                        while(!MdProcTbl[2](0)) {
                            HuPrcVSleep();
                        }
                        MdProcTbl[0](0);
                        sys->subMode = 2;
                        sys->flowMode = MDBEACH_FLOW_3;
                        return;
                    }
                    MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                    MdMessWinPad1Set(mess, 0);
                    while(!MdMessWinCheck(mess, 0)) {
                        HuPrcVSleep();
                    }
                    star->motNext = 2;
                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0x13), MDMESS_WIN_LIST_END);
                    for(i=0; i<4; i++) {
                        HuSprBankSet(sprite->grpId[4], i, sys->teamSel[i]);
                    }
                    sys->comIdx = 0;
                    for(i=0; i<3; i++) {
                        if(sys->comOrder[i] != -1) {
                            HuSprAttrReset(sprite->grpId[3], sys->comOrder[i], 4);
                            HuSprAttrSet(sprite->grpId[4], sys->comOrder[i], 4);
                        }
                    }
                    MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                    sys->unk2C4 = 2;
                    while(!MdProcTbl[2](0)) {
                        HuPrcVSleep();
                    }
                    MdProcTbl[0](0);
                    HuSprAttrSet(sprite->grpId[3], sys->teamOrder[sys->comIdx], 4);
                    HuSprAttrReset(sprite->grpId[4], sys->teamOrder[sys->comIdx], 4);
                    fn_1_146D0();
                    sys->subMode = 3;
                    sys->flowMode = MDBEACH_FLOW_3;
                    return;
                }
            } else if(HuPadBtnDown[0] & PAD_BUTTON_A) {
                MdMessWinHomeClear(mess, 1);
                fn_1_15A40(3);
                sys->unk2C4 = 4;
                while(!MdProcTbl[2](1)) {
                    HuPrcVSleep();
                }
                MdProcTbl[0](0);
                MdMessWinMesSet(mess, 0, TRUE, MDMESS_VOLLEY(0x10), MDMESS_WIN_LIST_END);
                while(!MdMessWinCheck(mess, 0)) {
                    HuPrcVSleep();
                }
                choice = MdMessWinChoiceGet(mess, 0);
                if(choice == -1 || choice == 1) {
                        MdMessWinMesSet(mess, 0, TRUE, MDMESS_VOLLEY(0x11), MDMESS_WIN_LIST_END);
                        while(!MdMessWinCheck(mess, 0)) {
                            HuPrcVSleep();
                        }
                        choice = MdMessWinChoiceGet(mess, 0);
                        if(choice == -1 || choice == 1) {
                                if(sys->gameType == 0) {
                                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xF), MDMESS_WIN_LIST_END);
                                } else if(sys->gameType == 1) {
                                    MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0xB), MDMESS_WIN_LIST_END);
                                }
                                MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 0x21), MDMESS_WIN_LIST_END);
                                sys->unk2C4 = 4;
                                while(!MdProcTbl[2](0)) {
                                    HuPrcVSleep();
                                }
                                MdProcTbl[0](0);
                                sys->subMode = 2;
                                return;
                        } else if(choice == 0) {
                                star->motNext = 3;
                                MdMessWinClose(mess, 0);
                                while(!MdMessWinCheck(mess, 0)) {
                                    HuPrcVSleep();
                                }
                                for(i=0; i<4; i++) {
                                    chr[sys->chrSel[i]].mode = 4;
                                }
                                WipeColorSet(0, 0, 0);
                                WipeCreate(2, 0, 30);
                                while(WipeCheckEnd()) {
                                    HuPrcVSleep();
                                }
                                MdSpriteDispSet(sprite, 3, FALSE);
                                MdSpriteDispSet(sprite, 4, FALSE);
                                MdSpriteDispSet(sprite, 6, FALSE);
                                MdSpriteDispSet(sprite, 7, FALSE);
                                MdSpriteDispSet(sprite, 8, FALSE);
                                for(i=0; i<10; i++) {
                                    Hu3DModelAttrSet(model->mdlId[MDMDL_CHR+i], 1);
                                }
                                for(i=0; i<10; i++) {
                                    Hu3DModelAttrSet(model->mdlId[MDMDL_CHR_VOLLEY+i], 1);
                                }
                                for(i=0; i<10; i++) {
                                    Hu3DModelAttrSet(model->mdlId[MDMDL_CHR_HOCKEY+i], 1);
                                }
                                for(i=0; i<2; i++) {
                                    Hu3DModelAttrSet(model->mdlId[47+i], 1);
                                }
                                for(i=0; i<3; i++) {
                                    Hu3DModelAttrSet(model->mdlId[49+i], 1);
                                }
                                MdMessWinPosSet(mess, 3, 288.0f, -64.0f);
                                MdMessWinPosSet(mess, 4, 288.0f, -64.0f);
                                MdMessWinHomeClear(mess, 3);
                                MdMessWinHomeClear(mess, 4);
                                WipeColorSet(0, 0, 0);
                                WipeCreate(1, 0, 30);
                                while(WipeCheckEnd()) {
                                    HuPrcVSleep();
                                }
                                fn_1_13CAC();
                                sys->prevPlayerNum = sys->playerNum;
                                while(!MdProcTbl[4](0)) {
                                    HuPrcVSleep();
                                }
                                MdProcTbl[0](0);
                                MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
                                MdMessWinPad1Set(mess, 0);
                                while(!MdMessWinCheck(mess, 0)) {
                                    HuPrcVSleep();
                                }
                                star->motNext = 2;
                                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(4)+sys->playerNum, MDMESS_WIN_LIST_END);
                                MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 4), MDMESS_WIN_LIST_END);
                                if(sys->maxPlayerNum > 1) {
                                    sys->unk2C4 = 0;
                                    while(!MdProcTbl[2](0)) {
                                        HuPrcVSleep();
                                    }
                                    MdProcTbl[0](0);
                                }
                                sys->subMode = 2;
                                sys->flowMode = MDBEACH_FLOW_1;
                                return;
                        }
                } else if(choice == 0) {
                        fn_1_15508();
                        sys->loadProcReady = TRUE;
                        star->motNext = 3;
                        MdMessWinClose(mess, 0);
                        while(!MdMessWinCheck(mess, 0)) {
                            HuPrcVSleep();
                        }
                        WipeColorSet(255, 255, 255);
                        WipeCreate(2, 0, 60);
                        fn_1_15A40(1);
                        while(WipeCheckEnd()) {
                            MdProcTbl[6](5);
                            HuPrcVSleep();
                        }
                        while(sys->loadState != MDBEACH_LOAD_STATE_DONE) {
                            HuPrcVSleep();
                        }
                        omOvlHisChg(0, sys->ovlHis->ovl, sys->gameType+2, sys->ovlHis->stat);
                        sys->ovlCallMode = MD_OVLCALL_CALL;
                        sys->nextDll = lbl_1_data_148[sys->gameType];
                        sys->skipWipeF = TRUE;
                        sys->exitF = TRUE;
                }
            }
            break;
        
        case 10:
            MdProcTbl[0](0);
            fn_1_13EA4();
            fn_1_14050();
            fn_1_14354();
            sys->prevPlayerNum = sys->playerNum;
            MdMessWinOpen(mess, 3, 1, 0, 0, 3, 288.0f, -64.0f, 0xE0, 0x20, 0.0f);
            MdMessWinOpen(mess, 4, 1, 0, 0, 4, 288.0f, -64.0f, 0xE0, 0x20, 0.0f);
            MdMessWinSpeedSet(mess, 3, 0);
            MdMessWinSpeedSet(mess, 4, 0);
            MdMessWinAttrSet(mess, 3, 0x800);
            MdMessWinAttrSet(mess, 4, 0x800);
            MdMessWinMesSet(mess, 3, FALSE, sys->teamNo[0]+MESS_TEAMNAME_START, MDMESS_WIN_LIST_END);
            MdMessWinMesSet(mess, 4, FALSE, sys->teamNo[1]+MESS_TEAMNAME_START, MDMESS_WIN_LIST_END);
            star->mode = 10;
            star->motNext = 1;
            MdProcTbl[7](4);
            MdProcTbl[0](0);
            MdProcTbl[8](3);
            MdProcTbl[0](0);
            if(sys->gameType == 0) {
                HuSprBankSet(sprite->grpId[7], 1, sys->optSel);
            } else if(sys->gameType == 1) {
                HuSprBankSet(sprite->grpId[8], 1, sys->optSel);
            }
            if(sys->gameType == 0) {
                MdProcTbl[10](3);
                MdProcTbl[0](0);
            } else if(sys->gameType == 1) {
                MdProcTbl[9](2);
                MdProcTbl[0](0);
            }
            MdProcTbl[5](4);
            MdProcTbl[0](0);
            MdProcTbl[6](6);
            MdProcTbl[0](0);
            for(i=0; i<4; i++) {
                fx[i].mode = 3;
                if(sys->padEnable[i] != 0) {
                    HuSprAttrReset(sprite->grpId[3], i, 4);
                }
            }
            for(i=0; i<3; i++) {
                if(sys->teamOrder[i] != -1) {
                    HuSprAttrReset(sprite->grpId[4], sys->teamOrder[i], 4);
                    HuSprBankSet(sprite->grpId[4], sys->teamOrder[i], sys->teamSel[sys->teamOrder[i]]);
                }
            }
            HuPrcVSleep();
            WipeColorSet(255, 255, 255);
            WipeCreate(1, 5, 30);
            fn_1_15A40(0);
            while(WipeCheckEnd()) {
                HuPrcVSleep();
            }
            while(!MdProcTbl[12](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            MdMessWinOpen(mess, 0, 0, 1, 0, 0, 56.0f, 376.0f, 0x1D0, 0x40, 1.0f);
            MdMessWinPad1Set(mess, 0);
            MdMessWinOpen(mess, 1, 1, 0, 0, 1, 32.0f, 340.0f, 0x200, 0x20, 0.0f);
            MdMessWinAttrSet(mess, 1, 0x800);
            MdMessWinSpeedSet(mess, 1, 0);
            while(!MdMessWinCheck(mess, 0)) {
                HuPrcVSleep();
            }
            star->motNext = 2;
            if(sys->gameType == 0) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_VOLLEY(0xF), MDMESS_WIN_LIST_END);
            } else if(sys->gameType == 1) {
                MdMessWinMesSet(mess, 0, FALSE, MDMESS_HOCKEY(0xB), MDMESS_WIN_LIST_END);
            }
            MdMessWinMesSet(mess, 1, FALSE, MESSNUM(MESS_SYSHELP, 0x21), MDMESS_WIN_LIST_END);
            sys->unk2C4 = 4;
            while(!MdProcTbl[2](0)) {
                HuPrcVSleep();
            }
            MdProcTbl[0](0);
            sys->subMode = 2;
            break;
    }
}

// Proc 0: reset proc state
static BOOL fn_1_9A14(int param)
{
    sys->procInit[0] = 0;
    sys->procInit[1] = 0;
    sys->procInit[2] = 0;
    sys->procInit[3] = 0;
    sys->procInit[4] = 0;
    sys->procInit[5] = 0;
    sys->procTime[0] = 0;
    sys->procTime[1] = 0;
    sys->procTime[2] = 0;
    sys->procTime[3] = 0;
    sys->procTime[4] = 0;
    sys->procT[0] = 0;
    sys->procT[1] = 0;
    sys->procT[2] = 0;
    sys->procT[3] = 0;
    sys->procT[4] = 0;
    return FALSE;
}

// Proc 1: camera move
static BOOL fn_1_9BAC(int param)
{
    MDCAMERA *camera = &sys->camera->camera[MDCAMERA_BG];
    MDCAMERA_MOVE *move = &lbl_1_data_7B0[param];
    MdMathOscillate(move->oscType, &sys->procTime[0], &sys->procT[0], move->duration);
    MdMathOscillate(MDMATH_OSC_180, &sys->procTime[1], &sys->procT[1], move->duration);
    MdMathLerp(&camera->hvr.x, move->start[0], move->end[0], sys->procT[0]);
    MdMathLerp(&camera->hvr.y, move->start[1], move->end[1], sys->procT[0]);
    MdMathLerp(&camera->hvr.z, move->start[2], move->end[2], sys->procT[0]);
    MdMathLerp(&camera->center.x, move->start[3], move->end[3], sys->procT[0]);
    MdMathLerp(&camera->center.y, move->start[4], move->end[4], sys->procT[0]);
    MdMathLerp(&camera->center.z, move->start[5], move->end[5], sys->procT[0]);
    if(sys->procTime[0] >= 1) {
        return TRUE;
    }
    return FALSE;
}

// Proc 2: cursor arrows
static BOOL fn_1_9D58(int param)
{
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[2];
    HuVecF out;
    HuVecF in;
    HuVec2f *pos;
    HuVec2f *scale;
    if(sys->procInit[4] == 0) {
        if(sys->unk2C4 == 0) {
            in.x = 0;
            in.y = 176.8f;
            in.z = -580;
            Hu3D3Dto2D(&in, camera->camera[MDCAMERA_BG].bit, &out);
            lbl_1_bss_660[0].x = -64;
            lbl_1_bss_660[0].y = out.y;
            lbl_1_bss_660[0].z = 0;
            lbl_1_bss_660[1].x = out.x-192;
            lbl_1_bss_660[1].y = out.y;
            lbl_1_bss_660[1].z = 0;
            lbl_1_bss_660[2].x = 640;
            lbl_1_bss_660[2].y = out.y;
            lbl_1_bss_660[2].z = 0;
            lbl_1_bss_660[3].x = 192+out.x;
            lbl_1_bss_660[3].y = out.y;
            lbl_1_bss_660[3].z = 0;
        } else if(sys->unk2C4 == 1) {
            lbl_1_bss_660[0].x = -64;
            lbl_1_bss_660[0].y = 192;
            lbl_1_bss_660[0].z = 0;
            lbl_1_bss_660[1].x = 48;
            lbl_1_bss_660[1].y = 192;
            lbl_1_bss_660[1].z = 0;
            lbl_1_bss_660[2].x = 640;
            lbl_1_bss_660[2].y = 192;
            lbl_1_bss_660[2].z = 0;
            lbl_1_bss_660[3].x = 528;
            lbl_1_bss_660[3].y = 192;
            lbl_1_bss_660[3].z = 0;
        } else if(sys->unk2C4 == 2) {
            pos = MdSpritePosGet(sprite, 3, sys->teamOrder[sys->comIdx]);
            out.x = pos->x;
            out.y = pos->y;
            out.y = out.y-26;
            lbl_1_bss_660[0].x = -64;
            lbl_1_bss_660[0].y = out.y;
            lbl_1_bss_660[0].z = 0;
            lbl_1_bss_660[1].x = out.x-46;
            lbl_1_bss_660[1].y = out.y;
            lbl_1_bss_660[1].z = 0;
            lbl_1_bss_660[2].x = 640;
            lbl_1_bss_660[2].y = out.y;
            lbl_1_bss_660[2].z = 0;
            lbl_1_bss_660[3].x = (46+out.x)-3;
            lbl_1_bss_660[3].y = out.y;
            lbl_1_bss_660[3].z = 0;
        } else if(sys->unk2C4 == 3) {
            lbl_1_bss_660[0].x = -64;
            lbl_1_bss_660[0].y = 188;
            lbl_1_bss_660[0].z = 0;
            lbl_1_bss_660[1].x = 208;
            lbl_1_bss_660[1].y = 188;
            lbl_1_bss_660[1].z = 0;
            lbl_1_bss_660[2].x = 640;
            lbl_1_bss_660[2].y = 188;
            lbl_1_bss_660[2].z = 0;
            lbl_1_bss_660[3].x = 368;
            lbl_1_bss_660[3].y = 188;
            lbl_1_bss_660[3].z = 0;
        } else if(sys->unk2C4 == 4) {
            if(sys->gameType == 0) {
                lbl_1_bss_660[0].x = -64;
                lbl_1_bss_660[0].y = 88;
                lbl_1_bss_660[0].z = 0;
                lbl_1_bss_660[1].x = 224;
                lbl_1_bss_660[1].y = 88;
                lbl_1_bss_660[1].z = 0;
                lbl_1_bss_660[2].x = 640;
                lbl_1_bss_660[2].y = 88;
                lbl_1_bss_660[2].z = 0;
                lbl_1_bss_660[3].x = 352;
                lbl_1_bss_660[3].y = 88;
                lbl_1_bss_660[3].z = 0;
            } else if(sys->gameType == 1) {
                lbl_1_bss_660[0].x = -64;
                lbl_1_bss_660[0].y = 90;
                lbl_1_bss_660[0].z = 0;
                lbl_1_bss_660[1].x = 232;
                lbl_1_bss_660[1].y = 90;
                lbl_1_bss_660[1].z = 0;
                lbl_1_bss_660[2].x = 640;
                lbl_1_bss_660[2].y = 90;
                lbl_1_bss_660[2].z = 0;
                lbl_1_bss_660[3].x = 341;
                lbl_1_bss_660[3].y = 90;
                lbl_1_bss_660[3].z = 0;
            }
        } else {
            lbl_1_bss_660[0].x = -64;
            lbl_1_bss_660[0].y = 240;
            lbl_1_bss_660[0].z = 0;
            lbl_1_bss_660[1].x = 128;
            lbl_1_bss_660[1].y = 240;
            lbl_1_bss_660[1].z = 0;
            lbl_1_bss_660[2].x = 640;
            lbl_1_bss_660[2].y = 240;
            lbl_1_bss_660[2].z = 0;
            lbl_1_bss_660[3].x = 448;
            lbl_1_bss_660[3].y = 240;
            lbl_1_bss_660[3].z = 0;
        }
        if(param == 0) {
                HuSprGrpPosSet(grpId, 0, 0);
                pos = MdSpritePosGet(sprite, 2, 0);
                scale = MdSpriteScaleGet(sprite, 2, 0);
                pos->x = lbl_1_bss_660[0].x;
                pos->y = lbl_1_bss_660[0].y;
                if(sys->unk2C4 == 2) {
                    scale->x = scale->y = 0.7f;
                } else {
                    scale->x = scale->y = 1;
                }
                HuSprAttrReset(grpId, 0, 4);
                pos = MdSpritePosGet(sprite, 2, 1);
                scale = MdSpriteScaleGet(sprite, 2, 1);
                pos->x = lbl_1_bss_660[2].x;
                pos->y = lbl_1_bss_660[2].y;
                if(sys->unk2C4 == 2) {
                    scale->x = scale->y = 0.7f;
                } else {
                    scale->x = scale->y = 1;
                }
                HuSprAttrReset(grpId, 1, 4);
        } else if(param == 2) {
                pos = MdSpritePosGet(sprite, 2, 4);
                scale = MdSpriteScaleGet(sprite, 2, 0);
                pos->x = lbl_1_bss_660[1].x;
                pos->y = lbl_1_bss_660[1].y;
                if(sys->unk2C4 == 2) {
                    scale->x = scale->y = 0.7f;
                } else {
                    scale->x = scale->y = 1;
                }
                HuSprTPLvlSet(grpId, 4, 0);
                HuSprAttrReset(grpId, 4, 4);
        } else if(param == 3) {
                pos = MdSpritePosGet(sprite, 2, 5);
                scale = MdSpriteScaleGet(sprite, 2, 1);
                pos->x = lbl_1_bss_660[3].x;
                pos->y = lbl_1_bss_660[3].y;
                if(sys->unk2C4 == 2) {
                    scale->x = scale->y = 0.7f;
                } else {
                    scale->x = scale->y = 1;
                }
                HuSprTPLvlSet(grpId, 5, 0);
                HuSprAttrReset(grpId, 5, 4);
        }
        sys->procInit[4] = 1;
    }
    if(param == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 15);
            MdMathLerp(&MdSpritePosGet(sprite, 2, 0)->x, lbl_1_bss_660[0].x, lbl_1_bss_660[1].x, sys->procT[4]);
            MdMathLerp(&MdSpritePosGet(sprite, 2, 1)->x, lbl_1_bss_660[2].x, lbl_1_bss_660[3].x, sys->procT[4]);
    } else if(param == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 15);
            MdMathLerp(&MdSpritePosGet(sprite, 2, 0)->x, lbl_1_bss_660[1].x, lbl_1_bss_660[0].x, sys->procT[4]);
            MdMathLerp(&MdSpritePosGet(sprite, 2, 1)->x, lbl_1_bss_660[3].x, lbl_1_bss_660[2].x, sys->procT[4]);
    } else if(param == 2) {
            MdMathOscillate(MDMATH_OSC_180, &sys->procTime[4], &sys->procT[4], 15);
            pos = MdSpritePosGet(sprite, 2, 0);
            scale = MdSpriteScaleGet(sprite, 2, 0);
            MdMathLerp(&pos->x, lbl_1_bss_660[1].x, lbl_1_bss_660[1].x-24, sys->procT[4]);
            if(sys->unk2C4 == 2) {
                MdMathLerp(&scale->x, 0.7f, 1, sys->procT[4]);
                MdMathLerp(&scale->y, 0.7f, 1, sys->procT[4]);
            } else {
                MdMathLerp(&scale->x, 1, 1.5f, sys->procT[4]);
                MdMathLerp(&scale->y, 1, 1.5f, sys->procT[4]);
            }
            pos = MdSpritePosGet(sprite, 2, 4);
            scale = MdSpriteScaleGet(sprite, 2, 4);
            MdMathLerp(&pos->x, lbl_1_bss_660[1].x, lbl_1_bss_660[1].x-24, sys->procT[4]);
            if(sys->unk2C4 == 2) {
                MdMathLerp(&scale->x, 0.7f, 1, sys->procT[4]);
                MdMathLerp(&scale->y, 0.7f, 1, sys->procT[4]);
            } else {
                MdMathLerp(&scale->x, 1, 1.5f, sys->procT[4]);
                MdMathLerp(&scale->y, 1, 1.5f, sys->procT[4]);
            }
            HuSprTPLvlSet(grpId, 4, sys->procT[4]);
    } else if(param == 3) {
            MdMathOscillate(MDMATH_OSC_180, &sys->procTime[4], &sys->procT[4], 15);
            pos = MdSpritePosGet(sprite, 2, 1);
            scale = MdSpriteScaleGet(sprite, 2, 1);
            MdMathLerp(&pos->x, lbl_1_bss_660[3].x, 24+lbl_1_bss_660[3].x, sys->procT[4]);
            if(sys->unk2C4 == 2) {
                MdMathLerp(&scale->x, 0.7f, 1, sys->procT[4]);
                MdMathLerp(&scale->y, 0.7f, 1, sys->procT[4]);
            } else {
                MdMathLerp(&scale->x, 1, 1.5f, sys->procT[4]);
                MdMathLerp(&scale->y, 1, 1.5f, sys->procT[4]);
            }
            pos = MdSpritePosGet(sprite, 2, 5);
            scale = MdSpriteScaleGet(sprite, 2, 5);
            MdMathLerp(&pos->x, lbl_1_bss_660[3].x, 24+lbl_1_bss_660[3].x, sys->procT[4]);
            if(sys->unk2C4 == 2) {
                MdMathLerp(&scale->x, 0.7f, 1, sys->procT[4]);
                MdMathLerp(&scale->y, 0.7f, 1, sys->procT[4]);
            } else {
                MdMathLerp(&scale->x, 1, 1.5f, sys->procT[4]);
                MdMathLerp(&scale->y, 1, 1.5f, sys->procT[4]);
            }
            HuSprTPLvlSet(grpId, 5, sys->procT[4]);
    }
    if(sys->procTime[4] >= 1) {
        if(param == 1) {
                MdSpriteDispSet(sprite, 2, FALSE);
        } else if(param == 2) {
                HuSprAttrSet(grpId, 4, 4);
        } else if(param == 3) {
                HuSprAttrSet(grpId, 5, 4);
        }
        return TRUE;
    }
    return FALSE;
}

// Proc 3: title logo
static BOOL fn_1_B1E8(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[0];
    HuVec2f *pos0 = MdSpritePosGet(sprite, 0, 0);
    HuVec2f *pos1 = MdSpritePosGet(sprite, 0, 1);
    HuVec2f *pos2 = MdSpritePosGet(sprite, 0, 2);
    HuVec2f *scale0 = MdSpriteScaleGet(sprite, 0, 0);
    HuVec2f *scale1 = MdSpriteScaleGet(sprite, 0, 1);
    HuVec2f *scale2 = MdSpriteScaleGet(sprite, 0, 2);
    if(sys->procInit[0] == 0) {
        lbl_1_bss_65C = 0;
        lbl_1_bss_658 = pos0->y;
        lbl_1_bss_654 = pos1->y;
        lbl_1_bss_650 = scale2->y;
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
        if(lbl_1_bss_65C == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 12);
            MdMathLerp(&pos0->y, 0, -2, sys->procT[0]);
            MdMathLerp(&pos1->y, 0, 2, sys->procT[0]);
            MdMathLerp(&scale0->x, 0, 72, sys->procT[0]);
            MdMathLerp(&scale1->x, 0, 72, sys->procT[0]);
            MdMathLerp(&scale2->x, 0, 1, sys->procT[0]);
            if(sys->procTime[0] >= 1) {
                sys->procTime[0] = 0;
                lbl_1_bss_65C = 1;
            }
        } else if(lbl_1_bss_65C == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
            MdMathLerp(&pos0->y, -2, -28, sys->procT[0]);
            MdMathLerp(&pos1->y, 2, 32, sys->procT[0]);
            MdMathLerp(&scale2->y, 0, 8, sys->procT[0]);
            if(sys->procTime[0] >= 1) {
                lbl_1_bss_65C = 2;
            }
        }
    } else if(param == 1) {
        if(lbl_1_bss_65C == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
            MdMathLerp(&pos0->y, lbl_1_bss_658, -2, sys->procT[0]);
            MdMathLerp(&pos1->y, lbl_1_bss_654, 2, sys->procT[0]);
            MdMathLerp(&scale2->y, lbl_1_bss_650, 0, sys->procT[0]);
            if(sys->procTime[0] >= 1) {
                sys->procTime[0] = 0;
                lbl_1_bss_65C = 1;
            }
        } else if(lbl_1_bss_65C == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 12);
            MdMathLerp(&pos0->y, -2, 0, sys->procT[0]);
            MdMathLerp(&pos1->y, 2, 0, sys->procT[0]);
            MdMathLerp(&scale0->x, 72, 0, sys->procT[0]);
            MdMathLerp(&scale1->x, 72, 0, sys->procT[0]);
            MdMathLerp(&scale2->x, 1, 0, sys->procT[0]);
            if(sys->procTime[0] >= 1) {
                lbl_1_bss_65C = 2;
            }
        }
    }
    if(lbl_1_bss_65C == 2) {
        if(param == 1) {
            MdSpriteDispSet(sprite, 0, FALSE);
        }
        return TRUE;
    }
    return FALSE;
}

// Proc 4: player model slide in/out
static BOOL fn_1_B91C(int param)
{
    HuVecF *posP[4][2];
    HuVecF *rotP[4][2];
    HuVecF *scaleP[4][2];
    MDMODEL_WORK *model = sys->model;
    MDCAMERA_WORK *camera = sys->camera;
    MDBEACH_SLIDE *slide;
    int i;
    if(lbl_1_bss_4 == 0) {
        lbl_1_data_7E8.x = 288;
        lbl_1_data_7E8.y = 176.64f;
        lbl_1_data_7E8.z = 4000;
        for(i=0; i<4; i++) {
            lbl_1_data_7F4[i].x = 168.0f+80.0f*i;
            lbl_1_data_7F4[i].y = lbl_1_data_7E8.y;
            lbl_1_data_7F4[i].z = 2500;
        }
        lbl_1_bss_638[0].x = -64;
        lbl_1_bss_638[0].y = lbl_1_data_7E8.y;
        lbl_1_bss_638[0].z = 2500;
#ifdef TARGET_PC
        lbl_1_bss_638[1].x = PortWsGetMode() != 0 ? 704+100 : 704;   /* outside the 16:9 picture too */
#else
        lbl_1_bss_638[1].x = 704;
#endif
        lbl_1_bss_638[1].y = lbl_1_data_7E8.y;
        lbl_1_bss_638[1].z = 2500;
        lbl_1_bss_4 = 1;
    }
    for(i=0; i<4; i++) {
        posP[i][0] = model->posP[i+0x1F];
        posP[i][1] = model->posP[i+0x23];
        rotP[i][0] = model->rotP[i+0x1F];
        rotP[i][1] = model->rotP[i+0x23];
        scaleP[i][0] = model->scaleP[i+0x1F];
        scaleP[i][1] = model->scaleP[i+0x23];
    }
    if(sys->procInit[0] == 0) {
        for(i=0; i<4; i++) {
            if(i < sys->playerNum+1) {
                lbl_1_bss_5DC[i].cur = 0;
            } else {
                lbl_1_bss_5DC[i].cur = 1;
            }
            if(i < sys->prevPlayerNum+1) {
                lbl_1_bss_5DC[i].prev = 0;
            } else {
                lbl_1_bss_5DC[i].prev = 1;
            }
        }
        slide = lbl_1_bss_574;
        for(i=0; i<4; i++, slide++) {
            slide->mode = 0;
            slide->wait = 0;
            slide->time = 0;
            slide->t = 0;
        }
        if(param == 0) {
            lbl_1_bss_574[0].wait = 12;
            lbl_1_bss_574[1].wait = 8;
            lbl_1_bss_574[2].wait = 4;
            lbl_1_bss_574[3].wait = 0;
            Hu3D2Dto3D(&lbl_1_data_7E8, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_62C);
            for(i=0; i<4; i++) {
                Hu3D2Dto3D(&lbl_1_data_7F4[i], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_5FC[i]);
            }
            for(i=0; i<2; i++) {
                Hu3D2Dto3D(&lbl_1_bss_638[i], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_5E4[i]);
            }
            for(i=0; i<4; i++) {
                posP[i][lbl_1_bss_5DC[i].cur]->x = lbl_1_bss_62C.x;
                posP[i][lbl_1_bss_5DC[i].cur]->y = lbl_1_bss_62C.y;
                posP[i][lbl_1_bss_5DC[i].cur]->z = lbl_1_bss_62C.z;
                rotP[i][lbl_1_bss_5DC[i].cur]->x = 0;
                rotP[i][lbl_1_bss_5DC[i].cur]->y = 0;
                rotP[i][lbl_1_bss_5DC[i].cur]->z = 0;
                scaleP[i][lbl_1_bss_5DC[i].cur]->x = 0;
                scaleP[i][lbl_1_bss_5DC[i].cur]->y = 0;
                scaleP[i][lbl_1_bss_5DC[i].cur]->z = 0;
                if(lbl_1_bss_5DC[i].cur == 0) {
                    Hu3DModelAttrReset(model->mdlId[i+0x1F], 1);
                    Hu3DModelAttrSet(model->mdlId[i+0x23], 1);
                } else if(lbl_1_bss_5DC[i].cur == 1) {
                    Hu3DModelAttrSet(model->mdlId[i+0x1F], 1);
                    Hu3DModelAttrReset(model->mdlId[i+0x23], 1);
                }
            }
            fn_1_15A40(6);
        } else if(param == 1) {
            lbl_1_bss_574[0].wait = 12;
            lbl_1_bss_574[1].wait = 8;
            lbl_1_bss_574[2].wait = 4;
            lbl_1_bss_574[3].wait = 0;
            fn_1_15A40(6);
        } else if(param == 2 || param == 3) {
            for(i=0; i<4; i++) {
                if(lbl_1_bss_5DC[i].cur != lbl_1_bss_5DC[i].prev) {
                    posP[i][lbl_1_bss_5DC[i].prev]->x = lbl_1_bss_62C.x;
                    posP[i][lbl_1_bss_5DC[i].prev]->y = lbl_1_bss_62C.y;
                    posP[i][lbl_1_bss_5DC[i].prev]->z = lbl_1_bss_62C.z;
                    rotP[i][lbl_1_bss_5DC[i].prev]->x = 0;
                    rotP[i][lbl_1_bss_5DC[i].prev]->y = 0;
                    rotP[i][lbl_1_bss_5DC[i].prev]->z = 0;
                    scaleP[i][lbl_1_bss_5DC[i].prev]->x = 0;
                    scaleP[i][lbl_1_bss_5DC[i].prev]->y = 0;
                    scaleP[i][lbl_1_bss_5DC[i].prev]->z = 0;
                    Hu3DModelAttrReset(model->mdlId[i+lbl_1_bss_5DC[i].cur*4+0x1F], 1);
                }
            }
            lbl_1_bss_5D8 = 200;
            lbl_1_bss_5D4 = 90;
            for(i=0; i<4; i++) {
                lbl_1_bss_5A4[i] = lbl_1_bss_5FC[i];
                lbl_1_bss_5A4[i].z -= lbl_1_bss_5D8;
            }
        } else if(param == 4) {
            lbl_1_bss_574[0].wait = 0;
            lbl_1_bss_574[1].wait = 4;
            lbl_1_bss_574[2].wait = 8;
            lbl_1_bss_574[3].wait = 12;
            Hu3D2Dto3D(&lbl_1_data_7E8, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_62C);
            for(i=0; i<4; i++) {
                Hu3D2Dto3D(&lbl_1_data_7F4[i], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_5FC[i]);
            }
            for(i=0; i<2; i++) {
                Hu3D2Dto3D(&lbl_1_bss_638[i], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_5E4[i]);
            }
            for(i=0; i<4; i++) {
                scaleP[i][lbl_1_bss_5DC[i].cur]->x = 1;
                scaleP[i][lbl_1_bss_5DC[i].cur]->y = 1;
                scaleP[i][lbl_1_bss_5DC[i].cur]->z = 1;
                if(lbl_1_bss_5DC[i].cur == 0) {
                    Hu3DModelAttrReset(model->mdlId[i+0x1F], 1);
                    Hu3DModelAttrSet(model->mdlId[i+0x23], 1);
                } else if(lbl_1_bss_5DC[i].cur == 1) {
                    Hu3DModelAttrSet(model->mdlId[i+0x1F], 1);
                    Hu3DModelAttrReset(model->mdlId[i+0x23], 1);
                }
                *posP[i][lbl_1_bss_5DC[i].cur] = lbl_1_bss_5E4[1];
            }
            fn_1_15A40(6);
        } else if(param == 5) {
            for(i=0; i<4; i++) {
                scaleP[i][lbl_1_bss_5DC[i].cur]->x = 1;
                scaleP[i][lbl_1_bss_5DC[i].cur]->y = 1;
                scaleP[i][lbl_1_bss_5DC[i].cur]->z = 1;
                *posP[i][lbl_1_bss_5DC[i].cur] = lbl_1_bss_5E4[1];
            }
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        slide = lbl_1_bss_574;
        for(i=0; i<4; i++, slide++) {
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;
                
                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->x, lbl_1_bss_5E4[0].x, lbl_1_bss_5FC[i].x, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->y, lbl_1_bss_5E4[0].y, lbl_1_bss_5FC[i].y, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->z, lbl_1_bss_5E4[0].z, lbl_1_bss_5FC[i].z, slide->t);
                    MdMathLerpScale(scaleP[i][lbl_1_bss_5DC[i].cur], 0, 1, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    break;
                
                case 2:
                    break;
            }
            }
        }
    } else if(param == 1) {
        slide = lbl_1_bss_574;
        for(i=0; i<4; i++, slide++) {
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;
                
                case 1:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->x, lbl_1_bss_5FC[i].x, lbl_1_bss_5E4[1].x, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->y, lbl_1_bss_5FC[i].y, lbl_1_bss_5E4[1].y, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->z, lbl_1_bss_5FC[i].z, lbl_1_bss_5E4[1].z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    break;
                
                case 2:
                    break;
            }
            }
        }
    } else if(param == 2 || param == 3) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 20);
        if(param == 2) {
            MdMathLerp(&lbl_1_bss_5D4, 90, 270, sys->procT[0]);
        } else if(param == 3) {
            MdMathLerp(&lbl_1_bss_5D4, 90, -90, sys->procT[0]);
        }
        for(i=0; i<4; i++) {
            if(lbl_1_bss_5DC[i].cur != lbl_1_bss_5DC[i].prev) {
                MdMathLerpScale(scaleP[i][lbl_1_bss_5DC[i].prev], 1, 0, sys->procT[0]);
                posP[i][lbl_1_bss_5DC[i].prev]->x = lbl_1_bss_5A4[i].x+lbl_1_bss_5D8*cos(3.141592653589793*lbl_1_bss_5D4/180.0);
                posP[i][lbl_1_bss_5DC[i].prev]->y = lbl_1_bss_5A4[i].y;
                posP[i][lbl_1_bss_5DC[i].prev]->z = lbl_1_bss_5A4[i].z+lbl_1_bss_5D8*sin(3.141592653589793*lbl_1_bss_5D4/180.0);
                MdMathLerpScale(scaleP[i][lbl_1_bss_5DC[i].cur], 0, 1, sys->procT[0]);
                posP[i][lbl_1_bss_5DC[i].cur]->x = lbl_1_bss_5A4[i].x+lbl_1_bss_5D8*cos(3.141592653589793*(180+lbl_1_bss_5D4)/180.0);
                posP[i][lbl_1_bss_5DC[i].cur]->y = lbl_1_bss_5A4[i].y;
                posP[i][lbl_1_bss_5DC[i].cur]->z = lbl_1_bss_5A4[i].z+lbl_1_bss_5D8*sin(3.141592653589793*(180+lbl_1_bss_5D4)/180.0);
            }
        }
        if(sys->maxPlayerNum > 1) {
            sys->unk2C4 = 0;
            MdProcTbl[2](param);
        }
    } else if(param == 4) {
        slide = lbl_1_bss_574;
        for(i=0; i<4; i++, slide++) {
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;
                
                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->x, lbl_1_bss_5E4[1].x, lbl_1_bss_5FC[i].x, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->y, lbl_1_bss_5E4[1].y, lbl_1_bss_5FC[i].y, slide->t);
                    MdMathLerp(&posP[i][lbl_1_bss_5DC[i].cur]->z, lbl_1_bss_5E4[1].z, lbl_1_bss_5FC[i].z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    break;
                
                case 2:
                    break;
            }
            }
        }
    } else {
        param == 5; // no-op comparison (original emits it, result unused)
    }
    for(i=0; i<4; i++) {
        fn_1_15418(i+0x1F, 1);
        fn_1_15418(i+0x23, 1);
    }
    if(param == 0) {
        if(lbl_1_bss_574[0].mode == 2) {
            return TRUE;
        }
    } else if(param == 1) {
        if(lbl_1_bss_574[0].mode == 2) {
            for(i=0; i<4; i++) {
                Hu3DModelAttrSet(model->mdlId[i+lbl_1_bss_5DC[i].cur*4+0x1F], 1);
            }
            return TRUE;
        }
    } else if(param == 2 || param == 3) {
        if(sys->procTime[0] >= 1) {
            for(i=0; i<4; i++) {
                if(lbl_1_bss_5DC[i].cur != lbl_1_bss_5DC[i].prev) {
                    Hu3DModelAttrSet(model->mdlId[i+lbl_1_bss_5DC[i].prev*4+0x1F], 1);
                }
            }
            return TRUE;
        }
    } else if(param == 4) {
        if(lbl_1_bss_574[3].mode == 2) {
            return TRUE;
        }
    } else if(param == 5) {
        return TRUE;
    }
    return FALSE;
}

// Proc 5: character model fly in/out
static BOOL fn_1_D45C(int param)
{
    HuVecF *posP[10];
    HuVecF *rotP[10];
    HuVecF *scaleP[10];
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDBEACH_STAR *star = sys->star;
    MDBEACH_CHR *chr = sys->chr;
    MDBEACH_SLIDE *slide;
    s16 idx = 0;
    int j = 0;
    int i;
    for(i=0; i<10; i++) {
        if(sys->gameType == 0) {
            posP[i] = model->posP[i+11];
            rotP[i] = model->rotP[i+11];
            scaleP[i] = model->scaleP[i+11];
        } else if(sys->gameType == 1) {
            posP[i] = model->posP[i+21];
            rotP[i] = model->rotP[i+21];
            scaleP[i] = model->scaleP[i+21];
        }
    }
    if(sys->procInit[0] == 0) {
        if(param == 0) {
            slide = lbl_1_bss_318;
            for(i=0; i<10; i++, slide++) {
                slide->mode = 0;
                slide->time = 0;
                slide->t = 0;
            }
            j = 0;
            for(i=0; i<10; i++) {
                slide = &lbl_1_bss_318[lbl_1_data_824[i]];
                slide->wait = j*4;
                j++;
            }
            for(i=0; i<10; i++) {
                lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                lbl_1_bss_484[i].from = lbl_1_bss_484[i].to;
                lbl_1_bss_484[i].from.x = -80;
                Hu3D2Dto3D(&lbl_1_bss_484[i].from, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].from);
                Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
            }
            for(i=0; i<10; i++) {
                if(sys->gameType == 0) {
                    Hu3DModelAttrReset(model->mdlId[i+11], 1);
                } else if(sys->gameType == 1) {
                    Hu3DModelAttrReset(model->mdlId[i+21], 1);
                }
                *posP[i] = lbl_1_bss_394[i].from;
                rotP[i]->x = 0;
                rotP[i]->y = 0;
                rotP[i]->z = 0;
                scaleP[i]->x = 1;
                scaleP[i]->y = 1;
                scaleP[i]->z = 1;
            }
            fn_1_15A40(6);
        } else if(param == 1) {
            slide = lbl_1_bss_318;
            for(i=0; i<10; i++, slide++) {
                slide->mode = 0;
                slide->time = 0;
                slide->t = 0;
            }
            j = 0;
            for(i=9; i>=0; i--) {
                slide = &lbl_1_bss_318[lbl_1_data_824[i]];
                slide->wait = j*4;
                j++;
            }
            for(i=0; i<10; i++) {
                lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                lbl_1_bss_484[i].from = lbl_1_bss_484[i].to;
                lbl_1_bss_484[i].from.x = -80;
                Hu3D2Dto3D(&lbl_1_bss_484[i].from, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].from);
                Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
            }
            fn_1_15A40(6);
        } else if(param == 2) {
            slide = lbl_1_bss_318;
            for(i=0; i<10; i++, slide++) {
                slide->mode = 0;
                slide->time = 0;
                slide->t = 0;
            }
            idx = 0;
            j = 0;
            for(i=0; i<10; i++) {
                if(sys->chrSel[0] == lbl_1_data_824[idx] || sys->chrSel[1] == lbl_1_data_824[idx] || sys->chrSel[2] == lbl_1_data_824[idx] || sys->chrSel[3] == lbl_1_data_824[idx]) {
                    idx++;
                } else {
                    slide = &lbl_1_bss_318[lbl_1_data_824[idx]];
                slide->wait = j*4;
                    lbl_1_bss_390 = lbl_1_data_824[idx];
                    idx++;
                    j++;
                }
            }
            for(i=0; i<10; i++) {
                lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                lbl_1_bss_484[i].from = lbl_1_bss_484[i].to;
                lbl_1_bss_484[i].from.x = 640;
                Hu3D2Dto3D(&lbl_1_bss_484[i].from, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].from);
                Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
            }
            fn_1_15A40(6);
        } else if(param == 3) {
            slide = lbl_1_bss_318;
            for(i=0; i<10; i++, slide++) {
                slide->mode = 0;
                slide->time = 0;
                slide->t = 0;
            }
            idx = 9;
            j = 0;
            for(i=0; i<10; i++) {
                if((sys->chrSel[0] == lbl_1_data_824[idx] && sys->selectF[0] == 1) || (sys->chrSel[1] == lbl_1_data_824[idx] && sys->selectF[1] == 1) || (sys->chrSel[2] == lbl_1_data_824[idx] && sys->selectF[2] == 1) || (sys->chrSel[3] == lbl_1_data_824[idx] && sys->selectF[3] == 1)) {
                    idx--;
                } else {
                    slide = &lbl_1_bss_318[lbl_1_data_824[idx]];
                slide->wait = j*4;
                    lbl_1_bss_390 = lbl_1_data_824[idx];
                    idx--;
                    j++;
                }
            }
            for(i=0; i<10; i++) {
                lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                lbl_1_bss_484[i].from = lbl_1_bss_484[i].to;
                lbl_1_bss_484[i].from.x = 640;
                Hu3D2Dto3D(&lbl_1_bss_484[i].from, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].from);
                Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
            }
            fn_1_15A40(6);
        } else if(param == 4) {
            for(i=0; i<10; i++) {
                if(i != sys->chrSel[0] && i != sys->chrSel[1] && i != sys->chrSel[2] && i != sys->chrSel[3]) {
                    lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                    lbl_1_bss_484[i].to.x = 640;
                    Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
                    *posP[i] = lbl_1_bss_394[i].to;
                    if(sys->gameType == 0) {
                        Hu3DModelAttrReset(model->mdlId[i+11], 1);
                    } else if(sys->gameType == 1) {
                        Hu3DModelAttrReset(model->mdlId[i+21], 1);
                    }
                }
            }
            for(i=0; i<10; i++) {
                if(i == sys->chrSel[0] || i == sys->chrSel[1] || i == sys->chrSel[2] || i == sys->chrSel[3]) {
                    lbl_1_bss_484[i].to = lbl_1_data_158[sys->gameType][i];
                    Hu3D2Dto3D(&lbl_1_bss_484[i].to, camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_394[i].to);
                    *posP[i] = lbl_1_bss_394[i].to;
                }
            }
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        slide = lbl_1_bss_318;
        for(i=0; i<10; i++, slide++) {
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;
                
                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP[i]->x, lbl_1_bss_394[i].from.x, lbl_1_bss_394[i].to.x, slide->t);
                    MdMathLerp(&posP[i]->y, lbl_1_bss_394[i].from.y, lbl_1_bss_394[i].to.y, slide->t);
                    MdMathLerp(&posP[i]->z, lbl_1_bss_394[i].from.z, lbl_1_bss_394[i].to.z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    }
                    break;
                case 2:
                    break;
            }
        }
    } else if(param == 1) {
        slide = lbl_1_bss_318;
        for(i=0; i<10; i++, slide++) {
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;
                
                case 1:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP[i]->x, lbl_1_bss_394[i].to.x, lbl_1_bss_394[i].from.x, slide->t);
                    MdMathLerp(&posP[i]->y, lbl_1_bss_394[i].to.y, lbl_1_bss_394[i].from.y, slide->t);
                    MdMathLerp(&posP[i]->z, lbl_1_bss_394[i].to.z, lbl_1_bss_394[i].from.z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    }
                    break;
                case 2:
                    break;
            }
        }
    } else if(param == 2) {
        slide = lbl_1_bss_318;
        for(i=0; i<10; i++, slide++) {
            if(i != sys->chrSel[0] && i != sys->chrSel[1] && i != sys->chrSel[2] && i != sys->chrSel[3]) {
                switch(slide->mode) {
                    case 0:
                        if(--slide->wait < 0) {
                            slide->mode++;
                        }
                        break;
                    
                    case 1:
                        MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                        MdMathLerp(&posP[i]->x, lbl_1_bss_394[i].to.x, lbl_1_bss_394[i].from.x, slide->t);
                        MdMathLerp(&posP[i]->y, lbl_1_bss_394[i].to.y, lbl_1_bss_394[i].from.y, slide->t);
                        MdMathLerp(&posP[i]->z, lbl_1_bss_394[i].to.z, lbl_1_bss_394[i].from.z, slide->t);
                        if(slide->time >= 1) {
                            slide->mode++;
                        }
                        break;
                    case 2:
                        break;
                }
            }
        }
    } else if(param == 3) {
        slide = lbl_1_bss_318;
        for(i=0; i<10; i++, slide++) {
            if((i != sys->chrSel[0] || sys->selectF[0] != 1) && (i != sys->chrSel[1] || sys->selectF[1] != 1) && (i != sys->chrSel[2] || sys->selectF[2] != 1) && (i != sys->chrSel[3] || sys->selectF[3] != 1)) {
                switch(slide->mode) {
                    case 0:
                        if(--slide->wait < 0) {
                            slide->mode++;
                        }
                        break;
                    
                    case 1:
                        MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                        MdMathLerp(&posP[i]->x, lbl_1_bss_394[i].from.x, lbl_1_bss_394[i].to.x, slide->t);
                        MdMathLerp(&posP[i]->y, lbl_1_bss_394[i].from.y, lbl_1_bss_394[i].to.y, slide->t);
                        MdMathLerp(&posP[i]->z, lbl_1_bss_394[i].from.z, lbl_1_bss_394[i].to.z, slide->t);
                        if(slide->time >= 1) {
                            slide->mode++;
                        }
                        break;
                    case 2:
                        break;
                }
            }
        }
    } else {
        param == 4; // no-op comparison (original emits it, result unused)
    }
    if(param == 0) {
        if(lbl_1_bss_318[lbl_1_data_824[9]].mode == 2) {
            return TRUE;
        }
    } else if(param == 1) {
        if(lbl_1_bss_318[lbl_1_data_824[0]].mode == 2) {
            return TRUE;
        }
    } else if(param == 2) {
        if(lbl_1_bss_318[lbl_1_bss_390].mode == 2) {
            return TRUE;
        }
    } else if(param == 3) {
        if(lbl_1_bss_318[lbl_1_bss_390].mode == 2) {
            return TRUE;
        }
    } else if(param == 4) {
        return TRUE;
    }
    return FALSE;
}

// Cursor/character select slide-in/out (proc 6). Empty `case 3:;` labels reproduce the original switch layout.
static BOOL fn_1_EC34(int param)
{
    HuVecF slidePos;
    HuVecF pos2D;
    HuVecF pos3D;
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    MDBEACH_STAR *star = sys->star;
    MDBEACH_PLAYERSPR *playerSpr = sys->playerSpr;
    MDBEACH_SLIDE *slide;
    HuVecF *posP;
    HuVecF *rotP;
    HuVecF *scaleP;
    HuVecF *dstP;
    s16 cameraBit;
    int i;
    if(sys->procInit[0] == 0) {
        if(param == 0) {
            lbl_1_bss_E4.no = lbl_1_bss_E4.val = 0;
            slide = lbl_1_bss_E8;
            for(i=0; i<4; i++, slide++) {
                slide->mode = 0;
                slide->wait = frandmod(8);
                if(slide->wait > lbl_1_bss_E4.val) {
                    lbl_1_bss_E4.no = i;
                    lbl_1_bss_E4.val = slide->wait;
                }
                slide->time = 0;
                slide->t = 0;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_198[i][0] = *model->posP[sys->chrSel[i]+1];
                lbl_1_bss_138[i][0] = lbl_1_bss_198[i][0];
                lbl_1_bss_258[i][1] = lbl_1_data_838[i];
                lbl_1_bss_258[i][1].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][1]);
                lbl_1_bss_198[i][1].x = lbl_1_bss_198[i][0].x;
                lbl_1_bss_138[i][1] = lbl_1_bss_198[i][1];
                lbl_1_bss_258[i][2] = lbl_1_data_838[i];
                lbl_1_bss_258[i][2].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][2], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][2]);
                lbl_1_bss_258[i][3] = lbl_1_data_838[i];
                Hu3D2Dto3D(&lbl_1_bss_258[i][3], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][3]);
            }
        } else if(param == 1) {
            lbl_1_bss_E4.no = lbl_1_bss_E4.val = 0;
            slide = lbl_1_bss_E8;
            for(i=0; i<4; i++, slide++) {
                slide->mode = 0;
                slide->wait = frandmod(8);
                if(slide->wait > lbl_1_bss_E4.val) {
                    lbl_1_bss_E4.no = i;
                    lbl_1_bss_E4.val = slide->wait;
                }
                slide->time = 0;
                slide->t = 0;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_198[i][0] = *model->posP[sys->chrSel[i]+1];
                lbl_1_bss_258[i][1] = lbl_1_data_838[sys->teamGrp[i]];
                lbl_1_bss_258[i][1].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][1]);
                lbl_1_bss_198[i][1].x = lbl_1_bss_198[i][0].x;
                lbl_1_bss_198[i][2] = lbl_1_bss_138[i][1];
                lbl_1_bss_198[i][3] = lbl_1_bss_138[i][0];
            }
        } else if(param == 2) {
            lbl_1_bss_E4.no = lbl_1_bss_E4.val = 0;
            slide = lbl_1_bss_E8;
            for(i=0; i<4; i++, slide++) {
                slide->mode = 0;
                slide->wait = frandmod(8);
                if(slide->wait > lbl_1_bss_E4.val) {
                    lbl_1_bss_E4.no = i;
                    lbl_1_bss_E4.val = slide->wait;
                }
                slide->time = 0;
                slide->t = 0;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_198[i][0] = *model->posP[sys->chrSel[i]+1];
                lbl_1_bss_258[i][1] = lbl_1_data_838[sys->teamGrpOld[i]];
                lbl_1_bss_258[i][1].x = lbl_1_data_868[sys->teamGrpOld[i]];
                lbl_1_bss_258[i][1].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][1]);
                lbl_1_bss_258[i][2] = lbl_1_data_838[sys->teamGrp[i]];
                lbl_1_bss_258[i][2].x = lbl_1_data_868[sys->teamGrp[i]];
                lbl_1_bss_258[i][2].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][2], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][2]);
                lbl_1_bss_258[i][3] = lbl_1_data_838[sys->teamGrp[i]];
                Hu3D2Dto3D(&lbl_1_bss_258[i][3], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][3]);
            }
        } else if(param == 3 || param == 4) {
            slide = lbl_1_bss_E8;
            for(i=0; i<4; i++, slide++) {
                slide->mode = 0;
                slide->wait = 0;
                slide->time = 0;
                slide->t = 0;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_258[i][0] = lbl_1_data_838[sys->teamGrp[i]];
                Hu3D2Dto3D(&lbl_1_bss_258[i][0], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][0]);
                lbl_1_bss_258[i][1] = lbl_1_bss_258[i][0];
                if(sys->teamGrp[i] < 2) {
                    lbl_1_bss_258[i][1].x -= 32;
                } else {
                    lbl_1_bss_258[i][1].x += 32;
                }
                Hu3D2Dto3D(&lbl_1_bss_258[i][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][1]);
            }
        } else if(param == 5) {
            lbl_1_bss_E4.no = lbl_1_bss_E4.val = 0;
            slide = lbl_1_bss_E8;
            for(i=0; i<4; i++, slide++) {
                slide->mode = 0;
                slide->wait = frandmod(12);
                if(slide->wait > lbl_1_bss_E4.val) {
                    lbl_1_bss_E4.no = i;
                    lbl_1_bss_E4.val = slide->wait;
                }
                slide->time = 0;
                slide->t = 0;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_198[i][0] = *model->posP[sys->chrSel[i]+1];
                lbl_1_bss_258[i][1] = lbl_1_data_838[sys->teamGrp[i]];
                lbl_1_bss_258[i][1].x = lbl_1_data_868[sys->teamGrp[i]];
                lbl_1_bss_258[i][1].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][1], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][1]);
                lbl_1_bss_258[i][2] = lbl_1_data_838[sys->teamGrp[i]];
                lbl_1_bss_258[i][2].x = lbl_1_data_868[sys->teamGrp[i]];
                lbl_1_bss_258[i][2].y = -8;
                Hu3D2Dto3D(&lbl_1_bss_258[i][2], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][2]);
                lbl_1_bss_258[i][3] = lbl_1_data_838[sys->teamGrp[i]];
                Hu3D2Dto3D(&lbl_1_bss_258[i][3], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][3]);
                lbl_1_bss_118[i][0] = model->rotP[sys->chrSel[i]+1]->y;
                if(sys->teamGrp[i] < 2) {
                    lbl_1_bss_118[i][1] = 360;
                } else {
                    lbl_1_bss_118[i][1] = -360;
                }
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_D4[i] = ParticleGlowCreate(sprite->animP[8], 0, camera->camera[MDCAMERA_BG].bit);
            }
            fn_1_15A40(17);
        } else if(param == 6) {
            for(i=0; i<4; i++) {
                if(sys->gameType == 0) {
                    Hu3D3Dto2D(model->posP[sys->chrSel[i]+MDMDL_CHR_VOLLEY], camera->camera[MDCAMERA_BG].bit, &pos2D);
                } else if(sys->gameType == 1) {
                    Hu3D3Dto2D(model->posP[sys->chrSel[i]+MDMDL_CHR_HOCKEY], camera->camera[MDCAMERA_BG].bit, &pos2D);
                }
                pos2D.x += lbl_1_data_338[sys->gameType][sys->chrSel[i]].x;
                pos2D.y += lbl_1_data_338[sys->gameType][sys->chrSel[i]].y;
                pos2D.z = lbl_1_data_338[sys->gameType][sys->chrSel[i]].z;
                Hu3D2Dto3D(&pos2D, camera->camera[MDCAMERA_BG].bit, &pos3D);
                lbl_1_bss_138[i][0] = pos3D;
                pos2D = lbl_1_data_838[i];
                pos2D.y = -8;
                Hu3D2Dto3D(&pos2D, camera->camera[MDCAMERA_BG].bit, &pos3D);
                pos3D.x = lbl_1_bss_138[i][0].x;
                lbl_1_bss_138[i][1] = pos3D;
            }
            for(i=0; i<4; i++) {
                lbl_1_bss_258[i][3] = lbl_1_data_838[sys->teamGrp[i]];
                Hu3D2Dto3D(&lbl_1_bss_258[i][3], camera->camera[MDCAMERA_BG].bit, &lbl_1_bss_198[i][3]);
                *model->posP[sys->chrSel[i]+1] = lbl_1_bss_198[i][3];
                model->rotP[sys->chrSel[i]+1]->x = 0;
                model->rotP[sys->chrSel[i]+1]->y = 0;
                model->rotP[sys->chrSel[i]+1]->z = 0;
                model->scaleP[sys->chrSel[i]+1]->x = 1;
                model->scaleP[sys->chrSel[i]+1]->y = 1;
                model->scaleP[sys->chrSel[i]+1]->z = 1;
                Hu3DModelAttrReset(model->mdlId[sys->chrSel[i]+1], 1);
                fn_1_15418(sys->chrSel[i]+1, 0);
                Hu3DMotionSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+3]);
                Hu3DModelAttrSet(model->mdlId[sys->chrSel[i]+1], 0x40000001);
                Hu3DModelAttrReset(model->mdlId[sys->chrSel[i]+1], 0x40000002);
                playerSpr[i].mode = 4;
            }
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        slide = lbl_1_bss_E8;
        for(i=0; i<4; i++, slide++) {
            posP = model->posP[sys->chrSel[i]+1];
            rotP = model->rotP[sys->chrSel[i]+1];
            scaleP = model->scaleP[sys->chrSel[i]+1];
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+5], 0, 4, 0);
                        slide->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][0].x, lbl_1_bss_198[i][1].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][0].y, lbl_1_bss_198[i][1].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][0].z, lbl_1_bss_198[i][1].z, slide->t);
                    if(slide->time >= 1) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+3], 0, 30, 0x40000001);
                        slide->time = 0;
                        slide->mode++;
                    }
                    break;

                case 2:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][2].x, lbl_1_bss_198[i][3].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][2].y, lbl_1_bss_198[i][3].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][2].z, lbl_1_bss_198[i][3].z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    }

                case 3:;
            }
            fn_1_15418(sys->chrSel[i]+1, 0);
        }
        fn_1_146D0();

    } else if(param == 1) {
        slide = lbl_1_bss_E8;
        for(i=0; i<4; i++, slide++) {
            posP = model->posP[sys->chrSel[i]+1];
            rotP = model->rotP[sys->chrSel[i]+1];
            scaleP = model->scaleP[sys->chrSel[i]+1];
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+5], 0, 2, 0);
                        slide->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][0].x, lbl_1_bss_198[i][1].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][0].y, lbl_1_bss_198[i][1].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][0].z, lbl_1_bss_198[i][1].z, slide->t);
                    if(slide->time >= 1) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+3], 0, 30, 0x40000001);
                        slide->time = 0;
                        slide->mode++;
                        if(sys->playerNum == 3) {
                            playerSpr[i].mode = 5;
                            sys->comDif[i] = 1;
                            sys->selectF[i] = 0;
                            Hu3DModelAttrSet(model->mdlId[sys->chrSel[i]+1], 1);
                            if(sys->gameType == 0) {
                                dstP = model->posP[sys->chrSel[i]+MDMDL_CHR_VOLLEY];
                            } else if(sys->gameType == 1) {
                                dstP = model->posP[sys->chrSel[i]+MDMDL_CHR_HOCKEY];
                            }
                            slidePos = lbl_1_data_158[sys->gameType][sys->chrSel[i]];
                            slidePos.x = 640;
                            Hu3D2Dto3D(&slidePos, camera->camera[MDCAMERA_BG].bit, dstP);
                        } else if(sys->padEnable[i] == 0) {
                            playerSpr[i].mode = 5;
                            sys->comDif[i] = 1;
                            sys->selectF[i] = 0;
                            Hu3DModelAttrSet(model->mdlId[sys->chrSel[i]+1], 1);
                            if(sys->gameType == 0) {
                                dstP = model->posP[sys->chrSel[i]+MDMDL_CHR_VOLLEY];
                            } else if(sys->gameType == 1) {
                                dstP = model->posP[sys->chrSel[i]+MDMDL_CHR_HOCKEY];
                            }
                            slidePos = lbl_1_data_158[sys->gameType][sys->chrSel[i]];
                            slidePos.x = 640;
                            Hu3D2Dto3D(&slidePos, camera->camera[MDCAMERA_BG].bit, dstP);
                        }
                    }
                    break;

                case 2:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][2].x, lbl_1_bss_198[i][3].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][2].y, lbl_1_bss_198[i][3].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][2].z, lbl_1_bss_198[i][3].z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    }

                case 3:;
            }
            fn_1_15418(sys->chrSel[i]+1, 0);
        }
        fn_1_146D0();

    } else if(param == 2) {
        slide = lbl_1_bss_E8;
        for(i=0; i<4; i++, slide++) {
            posP = model->posP[sys->chrSel[i]+1];
            rotP = model->rotP[sys->chrSel[i]+1];
            scaleP = model->scaleP[sys->chrSel[i]+1];
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+5], 0, 2, 0);
                        slide->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 20);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][0].x, lbl_1_bss_198[i][1].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][0].y, lbl_1_bss_198[i][1].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][0].z, lbl_1_bss_198[i][1].z, slide->t);
                    if(slide->time >= 1) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+3], 0, 20, 0x40000001);
                        slide->time = 0;
                        slide->mode++;
                    }
                    break;

                case 2:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 20);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][2].x, lbl_1_bss_198[i][3].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][2].y, lbl_1_bss_198[i][3].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][2].z, lbl_1_bss_198[i][3].z, slide->t);
                    if(slide->time >= 1) {
                        slide->mode++;
                    }

                case 3:;
            }
            fn_1_15418(sys->chrSel[i]+1, 0);
        }
        fn_1_146D0();
        sys->unk2C4 = 1;
        MdProcTbl[2](param + sys->cursorDir);

    } else if(param == 3 || param == 4) {
        slide = lbl_1_bss_E8;
        for(i=0; i<4; i++, slide++) {
            posP = model->posP[sys->chrSel[i]+1];
            rotP = model->rotP[sys->chrSel[i]+1];
            scaleP = model->scaleP[sys->chrSel[i]+1];
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        slide->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90, &slide->time, &slide->t, 15);
                    if(param == 3) {
                        MdMathLerp(&posP->x, lbl_1_bss_198[i][0].x, lbl_1_bss_198[i][1].x, slide->t);
                        MdMathLerp(&posP->y, lbl_1_bss_198[i][0].y, lbl_1_bss_198[i][1].y, slide->t);
                        MdMathLerp(&posP->z, lbl_1_bss_198[i][0].z, lbl_1_bss_198[i][1].z, slide->t);
                    } else if(param == 4) {
                        MdMathLerp(&posP->x, lbl_1_bss_198[i][1].x, lbl_1_bss_198[i][0].x, slide->t);
                        MdMathLerp(&posP->y, lbl_1_bss_198[i][1].y, lbl_1_bss_198[i][0].y, slide->t);
                        MdMathLerp(&posP->z, lbl_1_bss_198[i][1].z, lbl_1_bss_198[i][0].z, slide->t);
                    }
                    if(slide->time >= 1) {
                        slide->mode++;
                    }

                    break;

                case 2:;
            }
            fn_1_15418(sys->chrSel[i]+1, 0);
        }
        fn_1_146D0();
        if(param == 3) {
            MdProcTbl[7](2);
        } else if(param == 4) {
            MdProcTbl[7](3);
        }

    } else if(param == 5) {
        slide = lbl_1_bss_E8;
        for(i=0; i<4; i++, slide++) {
            posP = model->posP[sys->chrSel[i]+1];
            rotP = model->rotP[sys->chrSel[i]+1];
            scaleP = model->scaleP[sys->chrSel[i]+1];
            switch(slide->mode) {
                case 0:
                    if(--slide->wait < 0) {
                        Hu3DMotionShiftSet(model->mdlId[sys->chrSel[i]+1], model->motId[sys->chrSel[i]*3+5], 0, 4, 0);
                        slide->mode++;
                    }
                    break;

                case 1:
                    MdMathOscillate(MDMATH_OSC_90_REV, &slide->time, &slide->t, 30);
                    MdMathLerp(&posP->x, lbl_1_bss_198[i][0].x, lbl_1_bss_198[i][1].x, slide->t);
                    MdMathLerp(&posP->y, lbl_1_bss_198[i][0].y, lbl_1_bss_198[i][1].y, slide->t);
                    MdMathLerp(&posP->z, lbl_1_bss_198[i][0].z, lbl_1_bss_198[i][1].z, slide->t);
                    MdMathLerp(&rotP->y, lbl_1_bss_118[i][0], lbl_1_bss_118[i][1], slide->t);
                    if(slide->time >= 1) {
                        slide->mode = 3;
                    }
                    ParticleGlowPosSet(lbl_1_bss_D4[i], posP);
                    break;

                case 3:;
            }
        }
        fn_1_146D0();

    } else if(param == 6) {
        fn_1_15418(sys->chrSel[i]+1, 0);
        fn_1_146D0();
    }
    if(param == 0) {
        if(lbl_1_bss_E8[lbl_1_bss_E4.no].mode == 3) {
            return TRUE;
        }
    } else if(param == 1) {
        if(lbl_1_bss_E8[lbl_1_bss_E4.no].mode == 3) {
            return TRUE;
        }
    } else if(param == 2) {
        if(lbl_1_bss_E8[lbl_1_bss_E4.no].mode == 3) {
            return TRUE;
        }
    } else if(param == 3 || param == 4) {
        if(lbl_1_bss_E8[2].mode == 2) {
            return TRUE;
        }
    } else if(param == 5) {
        if(lbl_1_bss_E8[lbl_1_bss_E4.no].mode == 3) {
            return TRUE;
        }
    } else if(param == 6) {
        return TRUE;
    }
    return FALSE;
}

// Proc 7: team name windows
static BOOL fn_1_118D0(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    MDMESS_WORK *mess = sys->mess;
    HUSPRGRPID grpId = sprite->grpId[6];
    HuVec2f *pos;
    if(sys->procInit[1] == 0) {
        if(param == 0 || param == 1 || param == 4) {
#ifdef TARGET_PC
                lbl_1_bss_A4[0].x = PortWsGetMode() != 0 ? -128-100 : -128;   /* outside the 16:9 picture too */
#else
                lbl_1_bss_A4[0].x = -128;
#endif
                lbl_1_bss_A4[0].y = 252;
                lbl_1_bss_A4[0].z = 0;
                lbl_1_bss_A4[1].x = 140;
                lbl_1_bss_A4[1].y = 252;
                lbl_1_bss_A4[1].z = 0;
#ifdef TARGET_PC
                lbl_1_bss_A4[2].x = PortWsGetMode() != 0 ? 704+100 : 704;   /* outside the 16:9 picture too */
#else
                lbl_1_bss_A4[2].x = 704;
#endif
                lbl_1_bss_A4[2].y = 252;
                lbl_1_bss_A4[2].z = 0;
                lbl_1_bss_A4[3].x = 436;
                lbl_1_bss_A4[3].y = 252;
                lbl_1_bss_A4[3].z = 0;
        } else if(param == 2 || param == 3) {
                lbl_1_bss_A4[0].x = 140;
                lbl_1_bss_A4[0].y = 252;
                lbl_1_bss_A4[0].z = 0;
                lbl_1_bss_A4[1].x = 108;
                lbl_1_bss_A4[1].y = 252;
                lbl_1_bss_A4[1].z = 0;
                lbl_1_bss_A4[2].x = 436;
                lbl_1_bss_A4[2].y = 252;
                lbl_1_bss_A4[2].z = 0;
                lbl_1_bss_A4[3].x = 468;
                lbl_1_bss_A4[3].y = 252;
                lbl_1_bss_A4[3].z = 0;
        }
        if(param == 0) {
                HuSprGrpPosSet(grpId, 0, 0);
                pos = MdSpritePosGet(sprite, 6, 0);
                pos->x = lbl_1_bss_A4[0].x;
                pos->y = lbl_1_bss_A4[0].y;
                HuSprAttrReset(grpId, 0, 4);
                pos = MdSpritePosGet(sprite, 6, 1);
                pos->x = lbl_1_bss_A4[2].x;
                pos->y = lbl_1_bss_A4[2].y;
                HuSprAttrReset(grpId, 1, 4);
                fn_1_15A40(6);
        } else if(param == 1) {
                fn_1_15A40(6);
        } else if(param == 4) {
                HuSprGrpPosSet(grpId, 0, 0);
                pos = MdSpritePosGet(sprite, 6, 0);
                pos->x = lbl_1_bss_A4[1].x;
                pos->y = lbl_1_bss_A4[1].y;
                HuSprAttrReset(grpId, 0, 4);
                pos = MdSpritePosGet(sprite, 6, 1);
                pos->x = lbl_1_bss_A4[3].x;
                pos->y = lbl_1_bss_A4[3].y;
                HuSprAttrReset(grpId, 1, 4);
        }
        sys->procInit[1] = 1;
    }
    if(param == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 30);
            pos = MdSpritePosGet(sprite, 6, 0);
            MdMathLerp(&pos->x, lbl_1_bss_A4[0].x, lbl_1_bss_A4[1].x, sys->procT[0]);
            MdMessWinPosSet(mess, 3, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            pos = MdSpritePosGet(sprite, 6, 1);
            MdMathLerp(&pos->x, lbl_1_bss_A4[2].x, lbl_1_bss_A4[3].x, sys->procT[0]);
            MdMessWinPosSet(mess, 4, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            MdProcTbl[9](0);
    } else if(param == 1) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 30);
            pos = MdSpritePosGet(sprite, 6, 0);
            MdMathLerp(&pos->x, lbl_1_bss_A4[1].x, lbl_1_bss_A4[0].x, sys->procT[0]);
            MdMessWinPosSet(mess, 3, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            pos = MdSpritePosGet(sprite, 6, 1);
            MdMathLerp(&pos->x, lbl_1_bss_A4[3].x, lbl_1_bss_A4[2].x, sys->procT[0]);
            MdMessWinPosSet(mess, 4, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            MdProcTbl[9](1);
    } else if(param == 2) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
            pos = MdSpritePosGet(sprite, 6, 0);
            MdMathLerp(&pos->x, lbl_1_bss_A4[0].x, lbl_1_bss_A4[1].x, sys->procT[0]);
            MdMessWinPosSet(mess, 3, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            pos = MdSpritePosGet(sprite, 6, 1);
            MdMathLerp(&pos->x, lbl_1_bss_A4[2].x, lbl_1_bss_A4[3].x, sys->procT[0]);
            MdMessWinPosSet(mess, 4, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
    } else if(param == 3) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
            pos = MdSpritePosGet(sprite, 6, 0);
            MdMathLerp(&pos->x, lbl_1_bss_A4[1].x, lbl_1_bss_A4[0].x, sys->procT[0]);
            MdMessWinPosSet(mess, 3, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            pos = MdSpritePosGet(sprite, 6, 1);
            MdMathLerp(&pos->x, lbl_1_bss_A4[3].x, lbl_1_bss_A4[2].x, sys->procT[0]);
            MdMessWinPosSet(mess, 4, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
    } else if(param == 4) {
            pos = MdSpritePosGet(sprite, 6, 0);
            MdMessWinPosSet(mess, 3, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            pos = MdSpritePosGet(sprite, 6, 1);
            MdMessWinPosSet(mess, 4, pos->x-lbl_1_data_878.x, pos->y-lbl_1_data_878.y);
            sys->procTime[0] = 1;
    }
    if(sys->procTime[0] >= 1) {
        return TRUE;
    }
    return FALSE;
}

// Proc 8: option window
static BOOL fn_1_12314(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId;
    float x;
    float y;
    if(sys->gameType == 0) {
        grpId = sprite->grpId[7];
    } else if(sys->gameType == 1) {
        grpId = sprite->grpId[8];
    }
    if(sys->procInit[3] == 0) {
        if(param == 0 || param == 1 || param == 3) {
                lbl_1_bss_8C[0].x = 288;
                lbl_1_bss_8C[0].y = -96;
                lbl_1_bss_8C[0].z = 0;
                lbl_1_bss_8C[1].x = 288;
                lbl_1_bss_8C[1].y = 88;
                lbl_1_bss_8C[1].z = 0;
        } else if(param == 2) {
                lbl_1_bss_8C[0].x = 288;
                lbl_1_bss_8C[0].y = 88;
                lbl_1_bss_8C[0].z = 0;
                lbl_1_bss_8C[1].x = 288;
                lbl_1_bss_8C[1].y = 128;
                lbl_1_bss_8C[1].z = 0;
        }
        if(param == 0) {
                HuSprGrpPosSet(grpId, lbl_1_bss_8C[0].x, lbl_1_bss_8C[0].y);
                if(sys->gameType == 0) {
                    MdSpriteDispSet(sprite, 7, TRUE);
                } else if(sys->gameType == 1) {
                    MdSpriteDispSet(sprite, 8, TRUE);
                }
        } else if(param == 1 || param == 2) {
        } else if(param == 3) {
                HuSprGrpPosSet(grpId, lbl_1_bss_8C[1].x, lbl_1_bss_8C[1].y);
                if(sys->gameType == 0) {
                    MdSpriteDispSet(sprite, 7, TRUE);
                } else if(sys->gameType == 1) {
                    MdSpriteDispSet(sprite, 8, TRUE);
                }
        }
        sys->procInit[3] = 1;
    }
    if(param == 0) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 30);
            MdMathLerp(&x, lbl_1_bss_8C[0].x, lbl_1_bss_8C[1].x, sys->procT[0]);
            MdMathLerp(&y, lbl_1_bss_8C[0].y, lbl_1_bss_8C[1].y, sys->procT[0]);
            HuSprGrpPosSet(grpId, x, y);
    } else if(param == 1) {
            MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 30);
            MdMathLerp(&x, lbl_1_bss_8C[1].x, lbl_1_bss_8C[0].x, sys->procT[0]);
            MdMathLerp(&y, lbl_1_bss_8C[1].y, lbl_1_bss_8C[0].y, sys->procT[0]);
            HuSprGrpPosSet(grpId, x, y);
    } else if(param == 2) {
            MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
            MdMathLerp(&x, lbl_1_bss_8C[0].x, lbl_1_bss_8C[1].x, sys->procT[0]);
            MdMathLerp(&y, lbl_1_bss_8C[0].y, lbl_1_bss_8C[1].y, sys->procT[0]);
            HuSprGrpPosSet(grpId, x, y);
    } else if(param == 3) {
            sys->procTime[0] = 1;
    }
    if(sys->procTime[0] >= 1) {
        return TRUE;
    }
    return FALSE;
}

// Proc 9: character model zoom
static BOOL fn_1_12894(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP = model->posP[sys->gameType+47];
    HuVecF *rotP = model->rotP[sys->gameType+47];
    HuVecF *scaleP = model->scaleP[sys->gameType+47];
    if(sys->procInit[2] == 0) {
        if(param == 0) {
            *posP = lbl_1_data_884[0];
            *rotP = lbl_1_data_8A8[0];
            scaleP->x = 3.0f;
            scaleP->y = 3.0f;
            scaleP->z = 3.0f;
            Hu3DModelAttrReset(model->mdlId[sys->gameType+47], HU3D_ATTR_DISPOFF);
        } else if(param == 2) {
            *posP = lbl_1_data_884[1];
            *rotP = lbl_1_data_8A8[1];
            scaleP->x = 1.0f;
            scaleP->y = 1.0f;
            scaleP->z = 1.0f;
            Hu3DModelAttrReset(model->mdlId[sys->gameType+47], HU3D_ATTR_DISPOFF);
        }
        sys->procInit[2] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 30);
        MdMathLerp(&posP->x, lbl_1_data_884[0].x, lbl_1_data_884[1].x, sys->procT[4]);
        MdMathLerp(&posP->y, lbl_1_data_884[0].y, lbl_1_data_884[1].y, sys->procT[4]);
        MdMathLerp(&posP->z, lbl_1_data_884[0].z, lbl_1_data_884[1].z, sys->procT[4]);
        MdMathLerp(&rotP->x, lbl_1_data_8A8[0].x, lbl_1_data_8A8[1].x, sys->procT[4]);
        MdMathLerp(&rotP->y, lbl_1_data_8A8[0].y, lbl_1_data_8A8[1].y, sys->procT[4]);
        MdMathLerp(&rotP->z, lbl_1_data_8A8[0].z, lbl_1_data_8A8[1].z, sys->procT[4]);
        MdMathLerpScale(scaleP, 3.0f, 1.0f, sys->procT[4]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[4], &sys->procT[4], 30);
        MdMathLerp(&posP->x, lbl_1_data_884[1].x, lbl_1_data_884[2].x, sys->procT[4]);
        MdMathLerp(&posP->y, lbl_1_data_884[1].y, lbl_1_data_884[2].y, sys->procT[4]);
        MdMathLerp(&posP->z, lbl_1_data_884[1].z, lbl_1_data_884[2].z, sys->procT[4]);
        MdMathLerp(&rotP->x, lbl_1_data_8A8[1].x, lbl_1_data_8A8[2].x, sys->procT[4]);
        MdMathLerp(&rotP->y, lbl_1_data_8A8[1].y, lbl_1_data_8A8[2].y, sys->procT[4]);
        MdMathLerp(&rotP->z, lbl_1_data_8A8[1].z, lbl_1_data_8A8[2].z, sys->procT[4]);
        MdMathLerpScale(scaleP, 1.0f, 0.0f, sys->procT[4]);
    } else if(param == 2) {
        sys->procTime[4] = 1;
    }
    if(sys->procTime[4] >= 1) {
        if(param == 1) {
            Hu3DModelAttrSet(model->mdlId[sys->gameType+47], HU3D_ATTR_DISPOFF);
        }
        return TRUE;
    }
    return FALSE;
}

// Proc 10: mode select cursor models
static BOOL fn_1_12E6C(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    int i;
    HuVecF *posP;
    if(sys->procInit[0] == 0) {
        if(param == 0) {
            lbl_1_bss_5C[0] = lbl_1_data_8CC[1];
            Hu3D2Dto3D(&lbl_1_bss_5C[0], camera->camera[0].bit, &lbl_1_bss_2C[0]);
            for(i=0; i<3; i++) {
                *model->posP[i+49] = lbl_1_bss_2C[0];
                *model->rotP[i+49] = lbl_1_data_8F0[i];
                model->scaleP[i+49]->x = 0.0f;
                model->scaleP[i+49]->y = 0.0f;
                model->scaleP[i+49]->z = 0.0f;
                Hu3DModelAttrReset(model->mdlId[i+49], HU3D_ATTR_DISPOFF);
            }
        } else if(param == 1) {
        } else if(param == 2) {
            lbl_1_bss_5C[0] = lbl_1_data_8CC[1];
            lbl_1_bss_5C[1] = lbl_1_data_8CC[2];
            lbl_1_bss_5C[2] = lbl_1_data_8CC[0];
            lbl_1_bss_5C[3] = lbl_1_data_8CC[1];
            for(i=0; i<2; i++) {
                Hu3D2Dto3D(&lbl_1_bss_5C[i], camera->camera[0].bit, &lbl_1_bss_2C[i]);
                Hu3D2Dto3D(&lbl_1_bss_5C[i+2], camera->camera[0].bit, &lbl_1_bss_2C[i+2]);
            }
        } else if(param == 3) {
            lbl_1_bss_5C[0] = lbl_1_data_8CC[1];
            Hu3D2Dto3D(&lbl_1_bss_5C[0], camera->camera[0].bit, &lbl_1_bss_2C[0]);
            *model->posP[sys->modeSel+49] = lbl_1_bss_2C[0];
            *model->rotP[sys->modeSel+49] = lbl_1_data_8F0[sys->modeSel];
            model->scaleP[sys->modeSel+49]->x = 4.0f;
            model->scaleP[sys->modeSel+49]->y = 4.0f;
            model->scaleP[sys->modeSel+49]->z = 4.0f;
            Hu3DModelAttrReset(model->mdlId[sys->modeSel+49], HU3D_ATTR_DISPOFF);
            for(i=0; i<3; i++) {
                if(i != sys->modeSel) {
                    *model->posP[i+49] = lbl_1_bss_2C[0];
                    *model->rotP[i+49] = lbl_1_data_8F0[i];
                    model->scaleP[i+49]->x = 0.0f;
                    model->scaleP[i+49]->y = 0.0f;
                    model->scaleP[i+49]->z = 0.0f;
                    Hu3DModelAttrReset(model->mdlId[i+49], HU3D_ATTR_DISPOFF);
                }
            }
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 15);
        MdMathOscillate(MDMATH_OSC_180, &sys->procTime[1], &sys->procT[1], 15);
        MdMathLerpScaleOfs(model->scaleP[sys->modeSel+49], 0.0f, 4.0f, sys->procT[0], sys->procT[1]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 15);
        MdMathLerpScale(model->scaleP[sys->modeSel+49], 4.0f, 0.0f, sys->procT[0]);
    } else if(param == 2) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
        MdMathLerpScale(model->scaleP[sys->modeSelPrev+49], 4.0f, 0.0f, sys->procT[0]);
        MdMathLerpScale(model->scaleP[sys->modeSel+49], 8.0f, 4.0f, sys->procT[0]);
        posP = model->posP[sys->modeSelPrev+49];
        MdMathLerp(&posP->x, lbl_1_bss_2C[0].x, lbl_1_bss_2C[1].x, sys->procT[0]);
        MdMathLerp(&posP->y, lbl_1_bss_2C[0].y, lbl_1_bss_2C[1].y, sys->procT[0]);
        MdMathLerp(&posP->z, lbl_1_bss_2C[0].z, lbl_1_bss_2C[1].z, sys->procT[0]);
        posP = model->posP[sys->modeSel+49];
        MdMathLerp(&posP->x, lbl_1_bss_2C[2].x, lbl_1_bss_2C[3].x, sys->procT[0]);
        MdMathLerp(&posP->y, lbl_1_bss_2C[2].y, lbl_1_bss_2C[3].y, sys->procT[0]);
        MdMathLerp(&posP->z, lbl_1_bss_2C[2].z, lbl_1_bss_2C[3].z, sys->procT[0]);
        sys->unk2C4 = 3;
        MdProcTbl[2](sys->cursorDir+2);
    } else if(param == 3) {
        sys->procTime[0] = 1;
    }
    if(sys->procTime[0] >= 1) {
        return TRUE;
    }
    return FALSE;
}

// Proc 11: background dim
static BOOL fn_1_13850(int param)
{
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[5];
    float tpLvl;
    if(sys->procInit[0] == 0) {
        if(param == 0) {
            HuSprTPLvlSet(grpId, 2, 0.0f);
        } else if(param == 1) {
            HuSprTPLvlSet(grpId, 2, 0.5f);
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90, &sys->procTime[0], &sys->procT[0], 15);
        MdMathLerp(&tpLvl, 0.0f, 0.5f, sys->procT[0]);
    } else if(param == 1) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 15);
        MdMathLerp(&tpLvl, 0.5f, 0.0f, sys->procT[0]);
    }
    HuSprTPLvlSet(grpId, 2, tpLvl);
    if(sys->procTime[0] >= 1) {
        return TRUE;
    }
    return FALSE;
}

// Proc 12: player marker models
// ORIGINAL BUG: falls off the end without returning when param != 0
static BOOL fn_1_13A2C(int param)
{
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    HuVecF *posP[4];
    HuVecF *rotP[4];
    HuVecF *scaleP[4];
    int i;
    for(i=0; i<4; i++) {
        posP[i] = model->posP[i+39];
        rotP[i] = model->rotP[i+39];
        scaleP[i] = model->scaleP[i+39];
    }
    if(sys->procInit[0] == 0) {
        if(param == 0) {
            for(i=0; i<4; i++) {
                if(sys->padEnable[i]) {
                    scaleP[i]->x = 0.0f;
                    scaleP[i]->y = 0.0f;
                    scaleP[i]->z = 0.0f;
                    Hu3DModelAttrReset(model->mdlId[i+39], HU3D_ATTR_DISPOFF);
                }
            }
            fn_1_146D0();
        }
        sys->procInit[0] = 1;
    }
    if(param == 0) {
        MdMathOscillate(MDMATH_OSC_90_REV, &sys->procTime[0], &sys->procT[0], 15);
        for(i=0; i<4; i++) {
            if(sys->padEnable[i]) {
                MdMathLerpScale(scaleP[i], 0.0f, 4.0f, sys->procT[0]);
            }
        }
    }
    if(param == 0) {
        if(sys->procTime[0] >= 1) {
            return TRUE;
        }
        return FALSE;
    }
}

static void fn_1_13CAC(void)
{
    s8 unused[4] = { 0, 0, 0, 0 };
    int i;
    u16 stat;
    sys->maxPlayerNum = 0;
    for(i=0; i<4; i++) {
        sys->padNoConnect[i] = -1;
    }
    for(i=0; i<4; i++) {
        stat = HuPadStatGet(i);
        if(stat == 0) {
            sys->padNoConnect[sys->maxPlayerNum] = i;
            sys->padConnect[i] = 1;
            sys->maxPlayerNum++;
        } else {
            sys->padConnect[i] = 0;
        }
    }
    if(sys->padConnect[0] == 0) {
        for(i=0; i<4; i++) {
            sys->padNoConnect[i] = -1;
            sys->padConnect[i] = 0;
        }
        sys->padNoConnect[0] = 0;
        sys->padConnect[0] = 1;
        sys->maxPlayerNum = 1;
    }
    sys->playerNum = sys->maxPlayerNum-1;
}

static void fn_1_13EA4(void)
{
    s8 unused[4] = { 0, -1, -1, -1 };
    int i;
    sys->maxPlayerNum = 0;
    for(i=0; i<4; i++) {
        sys->padNoConnect[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(GwPlayerConf[i].type == 0) {
            unused[i] = 0;
        } else if(GwPlayerConf[i].type == 1) {
            unused[i] = -1;
        }
    }
    for(i=0; i<4; i++) {
        if(unused[i] == 0) {
            sys->padNoConnect[sys->maxPlayerNum] = i;
            sys->padConnect[i] = 1;
            sys->maxPlayerNum++;
        } else {
            sys->padConnect[i] = 0;
        }
    }
    sys->playerNum = sys->maxPlayerNum-1;
}

static void fn_1_14050(void)
{
    int i;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId = sprite->grpId[3];
    int comNum = 0;
    s8 flags[4] = { -1, -1, -1, -1 };
    for(i=0; i<4; i++) {
        sys->padNoEnable[i] = sys->padNoConnect[i];
        if(i > sys->playerNum) {
            sys->padNoEnable[i] = -1;
        }
    }
    for(i=0; i<3; i++) {
        sys->comOrder[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(sys->padNoEnable[i] != -1) {
            flags[sys->padNoEnable[i]] = 0;
        }
    }
    for(i=0; i<4; i++) {
        if(flags[i] == -1) {
            sys->comOrder[comNum] = i;
            comNum++;
            if(comNum >= 3) {
                break;
            }
        }
    }
    for(i=0; i<4; i++) {
        sys->padEnable[i] = 0;
    }
    for(i=0; i<4; i++) {
        if(sys->padNoEnable[i] != -1) {
            sys->padEnable[sys->padNoEnable[i]] = 1;
        }
    }
    for(i=0; i<4; i++) {
        if(sys->padEnable[i] == 1) {
            HuSprBankSet(grpId, i, i);
        } else {
            HuSprBankSet(grpId, i, 4);
        }
    }
    for(i=0; i<4; i++) {
        if(sys->padEnable[i] == 1) {
            Hu3DAnmNoSet(model->animId[i], i);
        } else {
            Hu3DAnmNoSet(model->animId[i], 4);
        }
    }
}

static void fn_1_14354(void)
{
    int i;
    for(i=0; i<4; i++) {
        sys->chrSel[i] = GwPlayerConf[i].charNo;
        sys->teamSel[i] = GwPlayerConf[i].dif;
    }
    if(GwPlayer[1].grp == 0) {
        sys->teamCursor = 0;
    } else if(GwPlayer[2].grp == 0) {
        sys->teamCursor = 1;
    } else if(GwPlayer[3].grp == 0) {
        sys->teamCursor = 2;
    }
    fn_1_15048();
    fn_1_153C8();
    if(sys->gameType == 0) {
        if(mgMatchGameType == 0) {
            sys->modeSel = 0;
        } else if(mgMatchGameType == 1) {
            sys->modeSel = 1;
        } else if(mgMatchGameType == 2) {
            sys->modeSel = 2;
        }
        if((s32)(u8)mgMatchMaxScore == 10) {
            sys->optSel = 0;
        } else if((s32)(u8)mgMatchMaxScore == 15) {
            sys->optSel = 1;
        } else if((s32)(u8)mgMatchMaxScore == 20) {
            sys->optSel = 2;
        } else {
            sys->optSel = 0;
        }
    } else if(sys->gameType == 1) {
        if(mgMatchMaxScore == 1) {
            sys->optSel = 0;
        } else if(mgMatchMaxScore == 2) {
            sys->optSel = 1;
        } else if(mgMatchMaxScore == 3) {
            sys->optSel = 2;
        } else {
            sys->optSel = 0;
        }
    }
    for(i=0; i<4; i++) {
        sys->selectF[i] = 1;
    }
    sys->comIdx = 3-sys->playerNum;
}

static int fn_1_14A68(int pad, int mode)
{
    s8 used[10];
    int i;
    int padNo;
    if(sys->selectF[pad] == 1) {
        return FALSE;
    }
    if(mode == 0) {
        padNo = pad;
    } else if(mode == 1) {
        padNo = 0;
    }
    if((sys->pad->DStkDown[padNo] & 1) || (sys->pad->DStkDown[padNo] & 2) || (sys->pad->DStkDown[padNo] & 8) || (sys->pad->DStkDown[padNo] & 4)) {
        for(i=0; i<10; i++) {
            used[i] = -1;
        }
        for(i=0; i<4; i++) {
            // NONMATCHING: same logic as the original (mode 0: other enabled pads; mode 1: other selected
            // pads; any other mode: all), only the branch layout around the mark differs.
            if(mode == 0) {
                if(i == pad || sys->padEnable[i] == 0) {
                    continue;
                }
            } else if(mode == 1) {
                if(i == pad || sys->selectF[i] == 0) {
                    continue;
                }
            }
            used[sys->chrSel[i]] = 0;
        }
        sys->chrSelEnd[pad] = sys->chrSel[pad];
        if(sys->pad->DStkDown[padNo] & 1) {
            for(i=0; i<4; i++) {
                if(--sys->chrSel[pad] == -1) {
                    sys->chrSel[pad] = 9;
                }
                if(used[sys->chrSel[pad]] == -1) {
                    break;
                }
            }
        } else if(sys->pad->DStkDown[padNo] & 2) {
            for(i=0; i<4; i++) {
                sys->chrSel[pad] = ++sys->chrSel[pad] % 10;
                if(used[sys->chrSel[pad]] == -1) {
                    break;
                }
            }
        } else if(sys->pad->DStkDown[padNo] & 8) {
            for(i=0; i<4; i++) {
                if(used[lbl_1_data_914[sys->chrSel[pad]][i]] == -1) {
                    sys->chrSel[pad] = lbl_1_data_914[sys->chrSel[pad]][i];
                    break;
                }
            }
        } else if(sys->pad->DStkDown[padNo] & 4) {
            for(i=0; i<4; i++) {
                if(used[lbl_1_data_914[sys->chrSel[pad]][i+4]] == -1) {
                    sys->chrSel[pad] = lbl_1_data_914[sys->chrSel[pad]][i+4];
                    break;
                }
            }
        }
        return TRUE;
    }
    return FALSE;
}

static void fn_1_14F44(void)
{
    s8 used[10];
    int unused = 0;
    int i;
    for(i=0; i<10; i++) {
        used[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(sys->selectF[i] == 1) {
            used[sys->chrSel[i]] = 0;
        }
    }
    for(i=0; i<4; i++) {
        if(used[i] == -1) {
            sys->chrSel[sys->comOrder[sys->comIdx]] = i;
            return;
        }
    }
}

static void fn_1_15048(void)
{
    int i;
    int k;
    int comNum = 0;
    for(i=0; i<2; i++) {
        sys->teamPlayer[0][i] = lbl_1_data_964[sys->teamCursor][i];
        sys->teamPlayer[1][i] = lbl_1_data_964[sys->teamCursor][i+2];
    }
    for(i=0; i<4; i++) {
        sys->teamGrp[i] = lbl_1_data_970[sys->teamCursor][i];
    }
    for(i=0; i<2; i++) {
        for(k=0; k<45; k++) {
            if((sys->chrSel[sys->teamPlayer[i][0]] == lbl_1_data_97C[k][0] && sys->chrSel[sys->teamPlayer[i][1]] == lbl_1_data_97C[k][1])
                || (sys->chrSel[sys->teamPlayer[i][1]] == lbl_1_data_97C[k][0] && sys->chrSel[sys->teamPlayer[i][0]] == lbl_1_data_97C[k][1])) {
                sys->teamNo[i] = k;
                break;
            }
        }
    }
    for(i=0; i<3; i++) {
        sys->teamOrder[i] = -1;
    }
    for(i=0; i<4; i++) {
        if(sys->padEnable[lbl_1_data_964[sys->teamCursor][i]] == 0) {
            sys->teamOrder[comNum] = lbl_1_data_964[sys->teamCursor][i];
            comNum++;
            if(comNum >= 3) {
                break;
            }
        }
    }
}

static void fn_1_153C8(void)
{
    int i;
    for(i=0; i<4; i++) {
        sys->teamGrpOld[i] = sys->teamGrp[i];
    }
}

static void fn_1_15418(int a, int b)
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

static void fn_1_15508(void)
{
    int i;
#ifdef TARGET_PC
    {   /* test hook: MP5_TEST_BEACH=rule,score (each 0-2) sets what the two rule screens would */
        const char *e = MP5_TEST_ENV("MP5_TEST_BEACH");
        int rule, score;
        if(e && sscanf(e, "%d,%d", &rule, &score) == 2) {
            sys->modeSel = rule;
            sys->optSel = score;
        }
    }
#endif
    if(sys->gameType == 0) {
        if(sys->modeSel == 0) {
            mgMatchGameType = 0;
        } else if(sys->modeSel == 1) {
            mgMatchGameType = 1;
        } else if(sys->modeSel == 2) {
            mgMatchGameType = 2;
        }
        if(sys->modeSel == 2) {
            if(sys->optSel == 0) {
                mgMatchMaxScore = 0x60A;
            } else if(sys->optSel == 1) {
                mgMatchMaxScore = 0x60F;
            } else if(sys->optSel == 2) {
                mgMatchMaxScore = 0x614;
            }
        } else if(sys->optSel == 0) {
            mgMatchMaxScore = 10;
        } else if(sys->optSel == 1) {
            mgMatchMaxScore = 15;
        } else if(sys->optSel == 2) {
            mgMatchMaxScore = 20;
        }
    } else if(sys->gameType == 1) {
        if(sys->optSel == 0) {
            mgMatchMaxScore = 1;
        } else if(sys->optSel == 1) {
            mgMatchMaxScore = 2;
        } else if(sys->optSel == 2) {
            mgMatchMaxScore = 3;
        }
    }
    for(i=0; i<4; i++) {
        if(sys->padEnable[i] == 0) {
            GwPlayer[i].comF = 1;
        } else {
            GwPlayer[i].comF = 0;
        }
        GwPlayer[i].charNo = sys->chrSel[i];
        GwPlayer[i].dif = sys->teamSel[i];
        if(sys->padNoEnable[i] != -1) {
            GwPlayer[i].padNo = sys->padNoConnect[i];
        } else {
            GwPlayer[i].padNo = -1;
        }
        if(sys->teamGrp[i] <= 1) {
            GwPlayer[i].grp = 0;
        } else {
            GwPlayer[i].grp = 1;
        }
        GwPlayerConf[i].charNo = GwPlayer[i].charNo;
        GwPlayerConf[i].padNo = GwPlayer[i].padNo = i;
        GwPlayerConf[i].dif = GwPlayer[i].dif;
        GwPlayerConf[i].type = GwPlayer[i].comF;
        GwPlayerConf[i].grp = GwPlayer[i].grp;
    }
}

static void fn_1_15A40(int no)
{
    int pan1;
    int pan2;
    int pan3;
    switch(no) {
        case 0:
            lbl_1_bss_28 = HuAudBGMPlay(0x25);
            return;
        
        case 1:
            HuAudSStreamFadeOut(lbl_1_bss_28, 1000);
            return;
        
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 17:
            if(no == 2) {
                HuAudFXPlay(0);
                return;
            }
            if(no == 3) {
                HuAudFXPlay(2);
                return;
            }
            if(no == 4) {
                HuAudFXPlay(1);
                return;
            }
            if(no == 5) {
                HuAudFXPlay(3);
                return;
            }
            if(no == 6) {
                HuAudFXPlay(0x3E1);
                return;
            }
            if(no == 17) {
                HuAudFXPlay(0x3E3);
                return;
            }
            break;
        
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            pan1 = fn_1_15BC8(no-6, 0);
            HuAudFXPlayPan(0x3E2, pan1);
            return;
        
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
            pan2 = fn_1_15BC8(no-17, 0);
            HuAudFXPlayPan(lbl_1_data_9D8[no-18], pan2);
            return;
        
        case 28:
            pan3 = fn_1_15BC8(0, 1);
            if(no == 28) {
                HuAudFXPlayPan(0x2F2, pan3);
                return;
            }
            break;
        
        case 29:
            HuAudAllStop();
            break;
    }
}

static int fn_1_15BC8(int a, int b)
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

static void fn_1_146D0(void)
{
    HuVecF in;
    HuVecF out;
    HuVec2f *pos[2];
    HuVecF *playerPosP;
    HuVecF *chrPosP;
    HuVecF *chrMdlPosP;
    int i;
    MDCAMERA_WORK *camera = sys->camera;
    MDMODEL_WORK *model = sys->model;
    MDSPRITE_WORK *sprite = sys->sprite;
    HUSPRGRPID grpId3 = sprite->grpId[3];
    HUSPRGRPID grpId4 = sprite->grpId[4];
    HuSprGrpPosSet(grpId3, 0, 0);
    HuSprGrpPosSet(grpId4, 0, 0);
    for(i=0; i<4; i++) {
        playerPosP = model->posP[i+39];
        if(sys->gameType == 0) {
            chrPosP = model->posP[sys->chrSel[i]+11];
        } else if(sys->gameType == 1) {
            chrPosP = model->posP[sys->chrSel[i]+21];
        }
        chrMdlPosP = model->posP[sys->chrSel[i]+1];
        in = *chrPosP;
        Hu3D3Dto2D(&in, camera->camera[0].bit, &out);
        out.x += lbl_1_data_248[sys->gameType][sys->chrSel[i]].x;
        out.y += lbl_1_data_248[sys->gameType][sys->chrSel[i]].y;
        out.z = lbl_1_data_248[sys->gameType][sys->chrSel[i]].z;
        Hu3D2Dto3D(&out, camera->camera[0].bit, &in);
        *playerPosP = in;
        in = *chrMdlPosP;
        Hu3D3Dto2D(&in, camera->camera[0].bit, &out);
        pos[0] = MdSpritePosGet(sprite, 3, i);
        pos[1] = MdSpritePosGet(sprite, 4, i);
        pos[0]->x = pos[1]->x = out.x+lbl_1_data_518[sys->chrSel[i]].x;
        pos[0]->y = pos[1]->y = out.y+lbl_1_data_518[sys->chrSel[i]].y;
    }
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
    
    static MDMODEL_DEBUG_INFO mdlInfo[MDBEACH_MDL_MAX] = {
        { "STAR", MDCAMERA_MAIN },
        { "MARIO", MDCAMERA_BG },
        { "LUIGI", MDCAMERA_BG },
        { "PEACH", MDCAMERA_BG },
        { "YOSHI", MDCAMERA_BG },
        { "WARIO", MDCAMERA_BG },
        { "DAISY", MDCAMERA_BG },
        { "WALUIGI", MDCAMERA_BG },
        { "KINOPIO", MDCAMERA_BG },
        { "TERESA", MDCAMERA_BG },
        { "MINIKOOPA", MDCAMERA_BG },
        { "MARIO_VOLLEY", MDCAMERA_BG },
        { "LUIGI_VOLLEY", MDCAMERA_BG },
        { "PEACH_VOLLEY", MDCAMERA_BG },
        { "YOSHI_VOLLEY", MDCAMERA_BG },
        { "WARIO_VOLLEY", MDCAMERA_BG },
        { "DAISY_VOLLEY", MDCAMERA_BG },
        { "WALUIGI_VOLLEY", MDCAMERA_BG },
        { "KINOPIO_VOLLEY", MDCAMERA_BG },
        { "TERESA_VOLLEY", MDCAMERA_BG },
        { "MINIKOOPA_VOLLEY", MDCAMERA_BG },
        { "MARIO_HOCKEY", MDCAMERA_BG },
        { "LUIGI_HOCKEY", MDCAMERA_BG },
        { "PEACH_HOCKEY", MDCAMERA_BG },
        { "YOSHI_HOCKEY", MDCAMERA_BG },
        { "WARIO_HOCKEY", MDCAMERA_BG },
        { "DAISY_HOCKEY", MDCAMERA_BG },
        { "WALUIGI_HOCKEY", MDCAMERA_BG },
        { "KINOPIO_HOCKEY", MDCAMERA_BG },
        { "TERESA_HOCKEY", MDCAMERA_BG },
        { "MINIKOOPA_HOCKEY", MDCAMERA_BG },
        { "CAP_MAN_1P", MDCAMERA_BG },
        { "CAP_MAN_2P", MDCAMERA_BG },
        { "CAP_MAN_3P", MDCAMERA_BG },
        { "CAP_MAN_4P", MDCAMERA_BG },
        { "CAP_COM_1P", MDCAMERA_BG },
        { "CAP_COM_2P", MDCAMERA_BG },
        { "CAP_COM_3P", MDCAMERA_BG },
        { "CAP_COM_4P", MDCAMERA_BG },
        { "FINGER_1P", MDCAMERA_BG },
        { "FINGER_2P", MDCAMERA_BG },
        { "FINGER_3P", MDCAMERA_BG },
        { "FINGER_4P", MDCAMERA_BG },
        { "FLASH_1P", MDCAMERA_BG },
        { "FLASH_2P", MDCAMERA_BG },
        { "FLASH_3P", MDCAMERA_BG },
        { "FLASH_4P", MDCAMERA_BG },
        { "VS_VOLLEY", MDCAMERA_BG },
        { "VS_HOCKEY", MDCAMERA_BG },
        { "BALL_NORMAL", MDCAMERA_BG },
        { "BALL_BOMB", MDCAMERA_BG },
        { "BALL_DICE", MDCAMERA_BG },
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
    grpId = sprite->grpId[1];
    if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
        if(showF == FALSE) {
            if(HuPadBtn[0] & PAD_BUTTON_X) {
                if(++dispTimer >= 60) {
                    MdSpriteDispSet(sprite, 1, TRUE);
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
                        MdSpriteDispSet(sprite, 1, FALSE);
                        dispTimer = 0;
                        showF = FALSE;
                        break;
                    }
                } else {
                    dispTimer = 0;
                }
                if(debugFont->ctrl == MD_DEBUGFONT_CTRL_MODEL) {
                    if(sys->pad->DStkDown[0] & PAD_BUTTON_LEFT) {
                        for(i=0; i<MDBEACH_MDL_MAX; i++) {
                            if(--mdlSel == -1) {
                                mdlSel = MDBEACH_MDL_MAX-1;
                            }
                            attr = Hu3DModelAttrGet(model->mdlId[mdlSel]);
                            if(!(attr & HU3D_ATTR_DISPOFF)) {
                                break;
                            }
                        }
                    } else if(sys->pad->DStkDown[0] & PAD_BUTTON_RIGHT) {
                        for(i=0; i<MDBEACH_MDL_MAX; i++) {
                            mdlSel = ++mdlSel % MDBEACH_MDL_MAX;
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
                MdDebugFontPrint(debugFont, "POS-ADJUST-MODE(%2d / %2d) -> %s", mdlSel, MDBEACH_MDL_MAX, mdlInfoP->name);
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

void fn_1_16DE8(void)
{
}

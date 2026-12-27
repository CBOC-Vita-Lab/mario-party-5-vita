#include "game/object.h"
#include "game/process.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/pad.h"
#include "game/printfunc.h"

#include "math.h"

typedef void (*ctor_t)(void);
extern const ctor_t _ctors[];
extern const ctor_t _dtors[];

extern void ObjectSetup(void);
static void MesChkMainProc(void);
static void MesChkExec(void);
static void MesChkWinSizeGet(u32 mesNo, float *size);

static HUPROCESS *objman;

s32 _prolog(void)
{
    const ctor_t *ctors = _ctors;
    while (*ctors != 0) {
        (*ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    const ctor_t *dtors = _dtors;
    while (*dtors != 0) {
        (*dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    OSReport("******* Message Checker *********\n");
    objman = omInitObjMan(0x32, 0x2000);
    HuWinInit(0);
    HuPrcChildCreate(MesChkMainProc, 0x3E8, 0x3000, 0, objman);
}

// ORIGINAL BUG/behavior: MesChkExec edits these string literals in place ("_" -> "=", ".th" cut off),
// so the port must give this table writable (non-const) string storage.
static char *mesDirNameTbl[0x45] = {
    "000_Chara_name.th",
    "001_Staff.th",
    "010_Sys_help.th",
    "020_Mp_system.th",
    "030_Mp_mode.th",
    "035_Bord_Pause.th",
    "040_PartyMode_sys.th",
    "041_MAP_NAME.th",
    "042_TEAM_NAME.th",
    "043_Bord_Results.th",
    "044_Bord_Results2.th",
    "050_StoryMode_sys.th",
    "051_StoryMode_demo.th",
    "060_MgMode_sys.th",
    "061_MgMode_free.th",
    "062_MgMode_match.th",
    "064_Mg_decathlon.th",
    "065_Mg_wars.th",
    "066_MgMode_to.th",
    "070_Mpcard_mess.th",
    "071_Mpcard_tutorial.th",
    "072_Mpcard_sys.th",
    "073_extra.th",
    "075_Beach_volley.th",
    "076_Ice_hockey.th",
    "080_SD_G.th",
    "081_SD_parts.th",
    "082_SD_A.th",
    "083_SD_D.th",
    "084_SD_machine.th",
    "085_SD_B.th",
    "090_Mp_option.th",
    "091_Mp_mgpack.th",
    "092_Mp_selist.th",
    "200_Board_ope.th",
    "201_Board_star.th",
    "202_Board_capmachine.th",
    "203_Board_battle.th",
    "204_Board_pause.th",
    "205_board_story.th",
    "206_Board_gate.th",
    "207_Board_name.th",
    "208_Board_tutorial.th",
    "209_Board_mgcircuit.th",
    "210_Board_opening.th",
    "220_Board_w01.th",
    "221_Board_w02.th",
    "222_Board_w03.th",
    "223_Board_w04.th",
    "224_Board_w05.th",
    "225_Board_w06.th",
    "226_Board_w07.th",
    "230_Capsule_Ex01.th",
    "231_Capsule_Ex02.th",
    "232_Capsule_Ex03.th",
    "233_Capsule_Ex04.th",
    "234_Capsule_Ex99.th",
    "235_Capsule_Ex98.th",
    "236_Last5Koopa.th",
    "237_KoopaMasu.th",
    "238_VSMasu.th",
    "500_mg_inst.th",
    "540_mg.th",
    "562_mg_last.th",
    "598_mg_inst_sys.th",
    "599_mg_name.th",
    "neltya.th",
    "saf_test.th",
    NULL,
};

static void MesChkMainProc(void)
{
    WipeCreate(1, 0, 30);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    MesChkExec();
    WipeCreate(2, 0, 30);
    while (WipeCheckEnd()) {
        HuPrcVSleep();
    }
    omOvlReturnEx(1, 1);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: register allocation only (dirWin/start swapped between r23/r21); logic identical
static void MesChkExec(void)
{
    u8 *p;
    s16 dirNo;
    s16 mesIdx;
    HUWIN *winP;
    s16 win;
    s16 numWin;
    s16 key;
    u32 mesNo;
    s16 start;
    s32 tmp;
    s16 dirWin;
    s32 backF;
    s16 mesMax;
    s32 noWaitF;
    char buf[8];
    float size[2];

    for (mesIdx = 0; mesDirNameTbl[mesIdx] != 0; mesIdx++) {
        p = (u8 *)mesDirNameTbl[mesIdx];
        while (*p != 0) {
            if (*p == '_') {
                *p = '=';
            }
            if (*p == '.') {
                *p = 0;
            }
            p++;
        }
    }
    numWin = HuWinCreate(478.0f, 32.0f, 0x52, 0x2A, 0);
    HuWinAttrSet(numWin, 0x800);
    HuWinMesSpeedSet(numWin, 0);
    HuWinScaleSet(numWin, 0.8f, 0.8f);
    dirWin = HuWinCreate(24.0f, 32.0f, 0x20A, 0x2A, 0);
    HuWinMesSpeedSet(dirWin, 0);
    HuWinScaleSet(dirWin, 0.8f, 0.8f);
    start = 0;
    dirNo = start;
    backF = 0;
    while (mesDirNameTbl[dirNo] != 0) {
        HuWinMesSet(dirWin, (u32)mesDirNameTbl[dirNo]);
        mesMax = HuWinMesMaxNumGet(dirNo << 16);
        if (backF == 0) {
            start = 0;
        } else {
            backF = 0;
            start = mesMax - 1;
        }
        for (mesIdx = start; mesIdx < mesMax; mesIdx++) {
            sprintf(buf, "%d", mesIdx);
            HuWinMesSet(numWin, (u32)buf);
            mesNo = (dirNo << 16) | mesIdx;
            MesChkWinSizeGet(mesNo, size);
            if (255.0f == size[0]) {
                HuWinMesMaxSizeGet(1, (HuVec2f *)size, mesNo);
            } else {
                tmp = size[0];
                size[0] = (f32)((((s16)tmp * 0x15) + 0x1F) & 0xFFF0);
                tmp = size[1];
                size[1] = (f32)((((s16)tmp * 0x1A) + 0x1F) & 0xFFF0);
            }
            win = HuWinCreate(-10000.0f, 200.0f, (s16)size[0], (s16)size[1], 0);
            HuWinMesSpeedSet(win, 0);
            noWaitF = 0;
            p = (u8 *)HuWinMesPtrGet(mesNo);
            while (*p != 0) {
                if (*p == 0xFF) {
                    noWaitF = 1;
                }
                p++;
            }
            winP = &winData[win];
            winP->pushKey = 0x1360;
            HuWinMesSet(win, mesNo);
            while (winP->stat != 0) {
                HuPadBtnDown[0] = HuPadBtnRep[0];
                HuPrcVSleep();
            }
            if (noWaitF == 0) {
                while ((HuPadBtnRep[0] & 0x1360) == 0) {
                    HuPrcVSleep();
                }
                winP->activePadKey = HuPadBtnRep[0];
            }
            key = winP->activePadKey;
            HuWinKill(win);
            if ((key & 0x1000) != 0) {
                return;
            }
            if ((key & 0x20) != 0) {
                break;
            }
            if ((key & 0x40) != 0) {
                dirNo -= 2;
                if (dirNo < 0) {
                    dirNo = -1;
                }
                break;
            }
            if ((key & 0x200) != 0) {
                mesIdx -= 2;
                if (mesIdx < 0) {
                    mesIdx = -1;
                    dirNo -= 2;
                    if (dirNo < 0) {
                        dirNo = -1;
                    }
                    backF = 1;
                    break;
                }
            }
            HuPrcVSleep();
        }
        dirNo++;
        if (mesDirNameTbl[dirNo] == 0) {
            dirNo = 0;
        }
        HuPrcVSleep();
    }
}

static void MesChkWinSizeGet(u32 mesNo, float *size)
{
    u32 dirNo = mesNo >> 16;
    u32 mesIdx = mesNo & 0xFFFF;
    u32 *data = messDataPtr;

    if (dirNo >= data[0]) {
        OSReport("Error: Message Dir Over\n");
    }
    data = (u32 *)((u8 *)data + 4);
    data = data + (data[dirNo] >> 2);
    if (mesIdx >= data[0]) {
        OSReport("Error: Message Number Over\n");
    }
    data = (u32 *)((u8 *)data + 4);
    data = data + (data[mesIdx] >> 2);
    size[0] = (f32)(data[0] >> 16);
    size[1] = (f32)(data[0] & 0xFFFF);
}

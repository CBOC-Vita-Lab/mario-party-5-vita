// TODO(shared header): game/audio.h declares HuAudFXPanning(int, s16) and HuAudBGMPlay(s16); the
// original calls them with plain int arguments (no extsh), so redeclare them here.
#define HuAudFXPanning HuAudFXPanning_hdr
#define HuAudBGMPlay HuAudBGMPlay_hdr
#include "REL/storymodedll.h"
#include "game/audio.h"
#undef HuAudFXPanning
#undef HuAudBGMPlay
int HuAudFXPanning(int seNo, int pan);
int HuAudBGMPlay(int streamId);
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/mgdata.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/thpmain.h"
#include "game/wipe.h"
#include "game/hsfex.h"
#include "game/board/main.h"

typedef void (*VoidFunc)(void);

extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

PORT_GLOBAL void ObjectSetup(void);
static void fn_1_894(OMOBJ *obj);
static void fn_1_CB8(OMOBJ *obj);
static void fn_1_E90(OMOBJ *obj);
static void fn_1_1230(void);
s16 fn_1_1280(s16 arg0, s16 arg1, s16 arg2);

static char lbl_1_data_0[] = "Load Time:%d\n";
static char lbl_1_data_E[] = "Finished!\n";
static s32 lbl_1_data_1C[7] = { 0xCC0000, 0xCE0000, 0xD00000, 0xD20000, 0xD40000, 0xD60000, 0xD80000 };

static s32 lbl_1_bss_0;
static s16 lbl_1_bss_4;
static s16 lbl_1_bss_6;
static s16 lbl_1_bss_8;
s32 lbl_1_bss_C;
s32 lbl_1_bss_10;
s32 lbl_1_bss_14[10];
s16 lbl_1_bss_3C;
static s16 lbl_1_bss_3E;
s16 lbl_1_bss_40[2];
static OMOBJ *lbl_1_bss_44;
static s32 lbl_1_bss_48;
static s32 lbl_1_bss_4C;
static HUPROCESS *lbl_1_bss_50;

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

void fn_1_A0(void)
{
    u32 start;

    lbl_1_bss_6 = 0;
    while (1) {
        switch (lbl_1_bss_6) {
            case 0:
                break;
            case 1:
                start = OSGetTick();
                lbl_1_bss_4 = HuDataDirReadAsync(lbl_1_bss_0);
                while (HuDataGetAsyncStat(lbl_1_bss_4) == 0) {
                    HuPrcVSleep();
                }
                OSReport(lbl_1_data_0, OSTicksToMilliseconds(OSGetTick() - start));
                OSReport(lbl_1_data_E);
                lbl_1_bss_6 = 2;
                break;
            case 2:
                HuPrcEnd();
                break;
        }
        HuPrcVSleep();
    }
}

void fn_1_19C(s32 arg0)
{
    lbl_1_bss_6 = 1;
    lbl_1_bss_0 = arg0;
}

PORT_GLOBAL void ObjectSetup(void)
{
    Vec camPos1 = { 0, 0, 2000 };
    Vec camUp = { 0, 1, 0 };
    Vec camTarget = { 0, 0, 0 };
    Vec camPos2 = { 0, 0, 2000 };
    Vec lightPos1 = { 0, 8000, 500 };
    Vec lightDir1 = { 0, -1, 0 };
    GXColor lightColor1 = { 255, 255, 255, 255 };
    Vec lightPos2 = { 0, 0, 3000 };
    Vec lightDir2 = { 0, 0, -1 };
    GXColor lightColor2 = { 128, 128, 128, 255 };
    OMOBJ *obj;
    OMOVL ovl;
    int i;

    for (i = 0; i < 7; i++) {
        HuDataDirClose(lbl_1_data_1C[i]);
    }
    lbl_1_bss_50 = omInitObjMan(200, 0x2000);
    if (GwCommon.storyNo != -2 && GwCommon.storyNo < 5) {
        HuPrcVSleep();
        HuPrcChildCreate(fn_1_A0, 100, 0x3000, 0, lbl_1_bss_50);
    }
    omSystemKeyCheckSetup(lbl_1_bss_50);
    omSysPauseEnable(FALSE);
    if (mgPauseExitF) {
        obj = omAddObjEx(lbl_1_bss_50, 0x7FDC, 0, 0, -1, GameMesExitCheck);
        omSetStatBit(obj, 0xA0);
    }
    if (_CheckFlag(0x10000)) {
        if (GwCommon.storyNo < 5) {
            omOvlHisChg(0, DLL_storyresultdll, 0, 0);
            ovl = GwCommon.storyBoardNo[GwCommon.storyNo] == 0 ? DLL_w01sdll
                : GwCommon.storyBoardNo[GwCommon.storyNo] == 1 ? DLL_w02sdll
                : GwCommon.storyBoardNo[GwCommon.storyNo] == 2 ? DLL_w03sdll
                : GwCommon.storyBoardNo[GwCommon.storyNo] == 3 ? DLL_w04sdll
                : GwCommon.storyBoardNo[GwCommon.storyNo] == 4 ? DLL_w05sdll
                : GwCommon.storyBoardNo[GwCommon.storyNo] == 5 ? DLL_w06sdll
                : DLL_w07sdll;
        }
        omOvlCallEx(ovl, 1, 0, 0);
        return;
    }
    Hu3DCameraCreate(1);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraPosSetV(1, &camPos1, &camUp, &camTarget);
    Hu3DCameraCreate(2);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(2, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraPosSetV(2, &camPos2, &camUp, &camTarget);
    Hu3DCameraCreate(4);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(4, 20.0f, 20.0f, 30000.0f, 1.2f);
    Hu3DCameraPosSetV(4, &camPos2, &camUp, &camTarget);
    lbl_1_bss_40[0] = Hu3DGLightCreateV(&lightPos1, &lightDir1, &lightColor1);
    Hu3DGLightStaticSet(lbl_1_bss_40[0], 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_40[0]);
    lbl_1_bss_40[1] = Hu3DGLightCreateV(&lightPos2, &lightDir2, &lightColor2);
    Hu3DGLightStaticSet(lbl_1_bss_40[1], 1);
    Hu3DGLightInfinitytSet(lbl_1_bss_40[1]);
    lbl_1_bss_44 = omAddObjEx(lbl_1_bss_50, 0, 0x6C, 0, -1, fn_1_894);
    lbl_1_bss_44->work[0] = 0;
}

static void fn_1_894(OMOBJ *obj)
{
    s32 var_r31;
    s32 var_r30;
    u8 var_r29;
    s32 var_r28;

    lbl_1_bss_48 = 0;
    if (GwCommon.storyNo == -2) {
        var_r31 = 0;
        lbl_1_bss_48 = -1;
    } else if (GwCommon.storyNo == -3) {
        var_r31 = 100;
    } else if (GwCommon.storyNo == 5) {
        var_r31 = 300;
        lbl_1_bss_48 = -2;
    } else if (GwCommon.storyNo < 6) {
        var_r31 = 200;
    } else if (GwPlayer->mgCoinBonus != 0) {
        var_r31 = 400;
        lbl_1_bss_48 = 1;
        if (GwCommon.storyPlayNum[GwPlayerConf->charNo] < 999) {
            GwCommon.storyPlayNum[GwPlayerConf->charNo]++;
        }
    } else {
        var_r31 = 300;
        lbl_1_bss_48 = -2;
    }
    if (var_r31 != 300) {
        if (GwCommon.storyNo < -1) {
            var_r29 = *(u8 *)&GwCommon.storyBoardNo[0];
        } else {
            var_r29 = *(u8 *)&GwCommon.storyBoardNo[GwCommon.storyNo];
        }
        var_r30 = (s8)var_r29;
    } else {
        var_r30 = 7;
    }
    if (var_r31 == 0) {
        var_r28 = 0x5B;
    } else {
        var_r28 = 0;
    }
    lbl_1_bss_3E = Hu3DModelCreate(HuDataSelHeapReadNum(var_r28 + 0xC10000, 0x10000000, HEAP_MODEL));
    Hu3DModelCameraSet(lbl_1_bss_3E, 1);
    Hu3DModelPosSet(lbl_1_bss_3E, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(lbl_1_bss_3E, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrSet(lbl_1_bss_3E, 0x40000001);
    Hu3DModelLayerSet(lbl_1_bss_3E, 1);
    if (var_r31 == 100 || var_r31 == 200 || var_r31 == 300) {
        lbl_1_bss_3C = Hu3DModelCreate(HuDataSelHeapReadNum(var_r30 + 0xC10001, 0x10000000, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_3C, 1);
        Hu3DModelPosSet(lbl_1_bss_3C, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(lbl_1_bss_3C, 0.0f, 0.0f, 0.0f);
        Hu3DModelLayerSet(lbl_1_bss_3C, 1);
        if (var_r31 == 100 || var_r31 == 200) {
            Hu3DModelAttrSet(lbl_1_bss_3C, 1);
            Hu3DModelScaleSet(lbl_1_bss_3C, 0.0f, 0.0f, 0.0f);
        }
    }
    fn_1_13E8();
    fn_1_1230();
    HuDataDirClose(0xC10000);
    if (var_r31 == 0) {
        WipeColorSet(0, 0, 0);
    } else {
        WipeColorSet(255, 255, 255);
    }
    WipeCreate(1, 0, 120);
    obj->objFunc = fn_1_CB8;
}

static void fn_1_CB8(OMOBJ *obj)
{
    s32 var_r30;
    s32 var_r29;
    s32 temp_r3;

    if (omSysExitReq != 0) {
        WipeCreate(2, 0, 60);
        obj->objFunc = fn_1_E90;
        lbl_1_bss_4C = -1;
    }
    switch (obj->work[0]) {
        case 0:
            if (lbl_1_bss_10 == -1) {
                lbl_1_bss_10 = HuAudBGMPlay(lbl_1_bss_C);
            }
            if (WipeCheckEnd() == 0) {
                obj->work[0]++;
            }
            break;
        case 1:
            temp_r3 = fn_1_2448();
            if (temp_r3 != 0) {
                obj->work[0]++;
                if (lbl_1_bss_48 > 0) {
                    var_r29 = -1;
                } else {
                    var_r29 = temp_r3;
                }
                lbl_1_bss_4C = var_r29;
            }
            break;
        case 2:
            if (lbl_1_bss_48 == -1) {
                WipeColorSet(0, 0, 0);
                var_r30 = 1;
            } else {
                HuAudSStreamFadeOut(lbl_1_bss_10, 1000);
                WipeColorSet(255, 255, 255);
                if (lbl_1_bss_48 == 1) {
                    var_r30 = 180;
                    HuAudFXPlay(0x583);
                } else {
                    var_r30 = 120;
                }
            }
            WipeCreate(2, 0, var_r30);
            obj->objFunc = fn_1_E90;
            break;
    }
}

static void fn_1_E90(OMOBJ *obj)
{
    OMOVL ovl;
    s32 tmp;
    s32 boardNo;

    if (WipeCheckEnd() == 0) {
        HuAudAllStop();
        Hu3DModelAllKill();
        Hu3DLightAllKill();
        if (lbl_1_bss_48 == -1) {
            omOvlReturnEx(0, 1);
            GwCommon.storyNo = -3;
            return;
        }
        if (lbl_1_bss_48 == -2) {
            HuTHPClose();
            while (HuTHPProcCheck() != 0) {
                HuPrcVSleep();
            }
        }
        if (lbl_1_bss_4C == -1) {
            if (lbl_1_bss_48 == 1) {
                omOvlGotoEx(DLL_staffdll, 1, 0, 0);
                return;
            }
            if (GwCommon.storyNo < 5) {
                SLSaveStoryExec();
            }
            if (GwCommon.storyNo == 6) {
                GwCommon.storyNo = 5;
            }
            omOvlReturnEx(1, 1);
            return;
        }
        if (GwCommon.storyNo < -1) {
            tmp = 0;
        } else {
            tmp = GwCommon.storyNo;
        }
        boardNo = tmp;
        if (boardNo < 5) {
            MBPartySaveInit(GwCommon.storyBoardNo[boardNo]);
            MBStorySaveInit(GwSystem.mgPack, 0);
            omOvlHisChg(0, DLL_storyresultdll, 0, 0);
            ovl = GwCommon.storyBoardNo[boardNo] == 0 ? DLL_w01sdll
                : GwCommon.storyBoardNo[boardNo] == 1 ? DLL_w02sdll
                : GwCommon.storyBoardNo[boardNo] == 2 ? DLL_w03sdll
                : GwCommon.storyBoardNo[boardNo] == 3 ? DLL_w04sdll
                : GwCommon.storyBoardNo[boardNo] == 4 ? DLL_w05sdll
                : GwCommon.storyBoardNo[boardNo] == 5 ? DLL_w06sdll
                : DLL_w07sdll;
            if (GwCommon.storyNo != -2 && GwCommon.storyNo < 5) {
                while (lbl_1_bss_6 != 2) {
                    HuPrcVSleep();
                }
            }
        } else {
            omOvlHisChg(0, DLL_storymodedll, 0, 0);
            if (boardNo == 5) {
                GwSystem.subGameNo = -1;
            }
            ovl = DLL_m562dll;
            GWMgUnlockSet(0x232);
        }
        omOvlCallEx(ovl, 1, 0, 0);
        if (GwCommon.storyNo < -1) {
            GwCommon.storyNo = 0;
            return;
        }
        if (GwCommon.storyNo == 5) {
            GwCommon.storyNo = 6;
        }
    }
}

static void fn_1_1230(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        lbl_1_bss_14[i] = 0;
    }
    lbl_1_bss_10 = -1;
}

s16 fn_1_1280(s16 arg0, s16 arg1, s16 arg2)
{
    Vec pos;
    Vec pos2d;
    s32 pan;
    s16 se;

    pos = Hu3DData[arg1].pos;
    Hu3D3Dto2D(&pos, arg2, &pos2d);
    if (pos2d.x < 0.0f || pos2d.x > 576.0f) {
        return -1;
    }
    if (pos2d.y < 0.0f || pos2d.y > 480.0f) {
        return -1;
    }
    pan = (s32)(pos2d.x / 9.0f) + 32;
    if ((arg0 & 0x8000) == 0) {
        se = HuAudFXPlay(arg0 & 0x7FF);
        if (arg0 == 0x580) {
            lbl_1_bss_8 = se;
        }
    } else {
        se = lbl_1_bss_8;
    }
    HuAudFXPanning(se, pan);
    return se;
}

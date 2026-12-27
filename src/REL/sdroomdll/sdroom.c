#include "REL/sdroomdll.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "game/init.h"
#include "humath.h"
#include "math.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

// TODO(shared header): game/saveload.h
void SLSaveSdExec(void);

extern void ObjectSetup(void);
static void fn_1_49C(void);
static void fn_1_154C(void);
static void fn_1_17B0(void);
static void fn_1_18FC(void);
static void fn_1_1F40(OMOBJ *obj);
static void fn_1_35E8(void);

// the light ids and joint motion ids live inside garage.c's bss block
#define LIGHT_ID(i) (lbl_1_bss_568[i])
#define MOTION_ID(i) (lbl_1_bss_584[i])
#define OBJMAN ((OMOBJMAN *)lbl_1_bss_5AC)

// TODO(shared header): game/gamework.h declares GwSdBackupNo as int, but the original accesses it as s16 (sth/lha)
#define BACKUP_NO (*(s16 *)&GwSdBackupNo)

#define VIEW_COPY(dst, src) ((dst) = (src))

static OMCAMERAVIEW lbl_1_data_0 = { { 0.0f, 250.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 7000.0f };
static OMCAMERAVIEW lbl_1_data_1C = { { 0.0f, 165.0f, -891.0f }, { 0.0f, 0.0f, 0.0f }, 3267.0f };
static OMCAMERAVIEW lbl_1_data_38 = { { 0.0f, 215.0f, -896.0f }, { -3.8f, 0.0f, 0.0f }, 642.0f };
static OMCAMERAVIEW lbl_1_data_54 = { { 0.0f, 200.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f };
static OMCAMERAVIEW lbl_1_data_70 = { { -433.0f, 200.0f, -250.0f }, { 0.0f, 60.0f, 0.0f }, 500.0f };
static OMCAMERAVIEW lbl_1_data_8C = { { -433.0f, 200.0f, 250.0f }, { 0.0f, 120.0f, 0.0f }, 500.0f };
static OMCAMERAVIEW lbl_1_data_A8 = { { 0.0f, 200.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f };
static OMCAMERAVIEW lbl_1_data_C4 = { { 0.0f, 200.0f, -500.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f };
static OMCAMERAVIEW lbl_1_data_E0 = { { 0.0f, 200.0f, 1961.0f }, { 0.0f, 180.0f, 0.0f }, 140.0f };
static char lbl_1_data_FC[0x23] = "******* SDR ObjectSetup *********\n";
static u32 lbl_1_data_120[6] = { 0x190031, 0x19002D, 0x19002E, 0x190032, 0x190030, 0x19002F };
static char lbl_1_data_138[8] = "door_a1";
static char lbl_1_data_140[0xA] = "garage_a1";

static s16 lbl_1_bss_0;
static s32 lbl_1_bss_4;
static s32 lbl_1_bss_8[2];
static GWCOMMON lbl_1_bss_10;

s32 _prolog(void)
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
    OSReport(lbl_1_data_FC);
    lbl_1_bss_5AC = (s32)omInitObjMan(0x32, 0x2000);
    lbl_1_bss_0 = 0;
    if (omovlevtno == 0) {
        if (SLSaveFlagGet() != 0) {
            SLSdLoad(0, SLCurBoxNoGet(), &GwSdCommon);
        }
        sdWorkInt[0] = 0;
        BACKUP_NO = -1;
    }
    if (omovlevtno == 4) {
        HuAudAUXSet(4, 1);
    } else {
        HuAudAUXSet(7, 1);
    }
    omSysPauseEnable(0);
    Hu3DCameraCreate(0x3F);
    Hu3DCameraPerspectiveSet(0x3B, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(0x3B, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraPerspectiveSet(4, 40.0f, 30.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(4, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    omCameraViewSetMulti(3, &lbl_1_data_0);
    omCameraViewSetMulti(4, &lbl_1_data_1C);
    LIGHT_ID(0) = Hu3DGLightCreate(1000.0f, 1000.0f, 1000.0f, -1.0f, -1.0f, -1.0f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightInfinitytSet(LIGHT_ID(0));
    LIGHT_ID(1) = Hu3DGLightCreate(100.0f, 100.0f, 100.0f, 1.0f, -1.0f, -1.0f, 0x18, 0x18, 0x18);
    Hu3DGLightInfinitytSet(LIGHT_ID(1));
    omAddObjEx(OBJMAN, 0, 0x20, 0x20, -1, fn_1_1F40);
    Hu3DBGColorSet(0, 0, 0);
    HuWinInit(1);
    HuPrcChildCreate(fn_1_49C, 1000, 0x3000, 0, (HUPROCESS *)lbl_1_bss_5AC);
    HuPrcChildCreate(fn_1_35E8, 10, 0x3000, 0, (HUPROCESS *)lbl_1_bss_5AC);
    Hu3DNoSyncSet(1);
    lbl_1_bss_5B8 = 0.0f;
    lbl_1_bss_5C6 = 0;
    if (GW_UNLOCKED(GwSdCommon.extCharSelF) != 0) {
        lbl_1_data_4F4[4] = 0xB;
        return;
    }
    lbl_1_data_4F4[4] = 0xA;
}

static void fn_1_49C(void)
{
    Vec unused = { 0.0f, 195.0f, -1155.0f };
    OMCAMERAVIEW view;
    s32 exit;
    s16 move;
    s16 dir;
    s16 i;
    s16 choice;
    GWSDBACKUP *backup;

    exit = 0;
    if (omovlevtno == 4) {
        fn_1_1C260();
    }
    if (omovlevtno == 2) {
        if (GwSdBattle.winnerNo == 0) {
            if (sdWorkInt[4] == 0) {
                GwCommon.sdVsWinCnt[sdWorkInt[3]][sdWorkInt[7]]++;
                if (GwCommon.sdVsWinCnt[sdWorkInt[3]][sdWorkInt[7]] > 999) {
                    GwCommon.sdVsWinCnt[sdWorkInt[3]][sdWorkInt[7]] = 999;
                }
            }
        } else if (GwSdBattle.winnerNo == 1) {
            if (sdWorkInt[2] == 1) {
                s16 other = sdWorkInt[7] ^ 1;
                if (sdWorkInt[4] == 0) {
                    GwCommon.sdVsWinCnt[sdWorkInt[3]][other]++;
                    if (GwCommon.sdVsWinCnt[sdWorkInt[3]][other] > 999) {
                        GwCommon.sdVsWinCnt[sdWorkInt[3]][other] = 999;
                    }
                }
            } else {
                backup = &GwSdBackup[BACKUP_NO];
                SLCommonLoadCopy(&lbl_1_bss_10, backup->slotNo, backup->boxNo);
                if (sdWorkInt[4] == 0) {
                    lbl_1_bss_10.sdVsWinCnt[sdWorkInt[3]][backup->garageNo]++;
                    if (lbl_1_bss_10.sdVsWinCnt[sdWorkInt[3]][backup->garageNo] > 999) {
                        lbl_1_bss_10.sdVsWinCnt[sdWorkInt[3]][backup->garageNo] = 999;
                    }
                }
                SLCommonSaveCopy(&lbl_1_bss_10, backup->slotNo, backup->boxNo);
            }
        }
        GwCommon.sdVsPlayCnt++;
        if (GwCommon.sdVsPlayCnt > 999) {
            GwCommon.sdVsPlayCnt = 999;
        }
        if (sdWorkInt[2] == 2) {
            backup = &GwSdBackup[BACKUP_NO];
            SLCommonLoadCopy(&lbl_1_bss_10, backup->slotNo, backup->boxNo);
            lbl_1_bss_10.sdVsPlayCnt++;
            if (lbl_1_bss_10.sdVsPlayCnt > 999) {
                lbl_1_bss_10.sdVsPlayCnt = 999;
            }
            SLCommonSaveCopy(&lbl_1_bss_10, backup->slotNo, backup->boxNo);
            if (backup->slotNo == 1) {
                SLSaveSdExec();
            }
        }
    }
    fn_1_18FC();
    move = 0;
    if (omovlevtno == 0) {
        HuAudBGMPlay(0x29);
        WipeCreate(1, 6, 0x3C);
        HuPrcSleep(0x1E);
        Hu3DModelAttrSet(lbl_1_bss_58C[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_58C[6], 1);
        omCameraViewMoveMulti(4, &lbl_1_data_38, 0x5A, 0);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        while (omCameraViewCheck(4) == 0) {
            HuPrcVSleep();
        }
        HuPrcChildCreate(fn_1_154C, 1000, 0x3000, 0, OBJMAN);
        HuWinExOpen(lbl_1_bss_570);
        HuWinMesSet(lbl_1_bss_570, 0x190001);
        HuWinMesWait(lbl_1_bss_570);
        if (GwSdCommon.unkFlag == 0) {
            HuWinMesSet(lbl_1_bss_570, 0x190002);
            HuAudFXPlay(0x2EF);
            HuWinMesWait(lbl_1_bss_570);
            GwSdCommon.unkFlag = 1;
            i = GwSdCommon.prevPoint = 0;
            for (; i < 4; i++) {
                GwSdCommon.prevPoint += GwCommon.sdPoint[i];
            }
        }
        lbl_1_bss_8[0] = 0;
        HuWinExClose(lbl_1_bss_570);
        omCameraViewMoveMulti(4, &lbl_1_data_54, 0x3C, 0);
        HuPrcSleep(0x28);
        HuWinExOpen(lbl_1_bss_570);
        lbl_1_bss_56C = 0;
        VIEW_COPY(view, lbl_1_data_54);
        HuWinMesSet(lbl_1_bss_570, lbl_1_data_120[lbl_1_bss_56C]);
        HuWinMesWait(lbl_1_bss_570);
        HuWinDispOn(lbl_1_bss_56E);
        HuWinMesSet(lbl_1_bss_56E, 0x20004);
    } else if (omovlevtno == 1) {
        HuAudBGMPlay(0x29);
        lbl_1_bss_56C = 0;
        VIEW_COPY(view, lbl_1_data_54);
        omCameraViewSetMulti(4, &lbl_1_data_38);
        WipeCreate(1, 0, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        fn_1_256B4();
        goto reopen;
    } else if (omovlevtno == 2 || omovlevtno == 3) {
        HuAudBGMPlay(0x29);
        switch (sdWorkInt[7]) {
        case 0:
            lbl_1_bss_56C = 1;
            VIEW_COPY(view, lbl_1_data_70);
            goto garage_p1;
        case 1:
            lbl_1_bss_56C = 2;
            VIEW_COPY(view, lbl_1_data_8C);
            goto garage_p2;
        default:
            lbl_1_bss_56C = 5;
            VIEW_COPY(view, lbl_1_data_A8);
            goto garage_p1;
        }
    } else if (omovlevtno == 4) {
        fn_1_1C260();
        HuAudBGMPlay(0x29);
    }
    while (1) {
        dir = 0;
        if ((fn_1_507C(7) & 1) != 0) {
            dir = 1;
        } else if ((fn_1_507C(7) & 2) != 0) {
            dir = -1;
        } else if ((fn_1_4FD0(7) & 0x200) != 0) {
            dir = 3 - lbl_1_bss_56C;
        }
        if (move != 0) {
            dir = move;
            move = 0;
        }
        if (dir != 0) {
            lbl_1_bss_56C += dir;
            if (lbl_1_bss_56C < 0) {
                lbl_1_bss_56C = 5;
            }
            if (lbl_1_bss_56C > 5) {
                lbl_1_bss_56C = 0;
            }
            view.center.x = 500.0 * -sin(M_PI * (double)(lbl_1_bss_56C * 0x3C) / 180.0);
            view.center.z = 500.0 * -cos(M_PI * (double)(lbl_1_bss_56C * 0x3C) / 180.0);
            view.rot.y = lbl_1_bss_56C * 0x3C;
            if (CRotM[2].y < 0.0f) {
                CRotM[2].y += 360.0f;
            }
            if (CRotM[2].y >= 360.0f) {
                CRotM[2].y -= 360.0f;
            }
            omCameraViewMoveMulti(4, &view, 0x3C, 0);
            HuAudFXPlay(0);
            for (i = 0; i < 0x1E; i++) {
                fn_1_17B0();
                if ((fn_1_4FD0(7) & 1) != 0) {
                    move = 1;
                } else if ((fn_1_4FD0(7) & 2) != 0) {
                    move = -1;
                }
                HuPrcVSleep();
            }
            HuWinMesSet(lbl_1_bss_570, lbl_1_data_120[lbl_1_bss_56C]);
            HuWinMesWait(lbl_1_bss_570);
        }
#ifdef TARGET_PC
        { extern void host_test_note(const char *key, int val); host_test_note("sdroom", lbl_1_bss_56C); }   /* pad scripts */
#endif
        if ((fn_1_4FD0(7) & 0x100) != 0) {
            if (lbl_1_bss_56C == 0 || lbl_1_bss_56C == 4) {
                if ((fn_1_4FD0(2) & 0x100) != 0) {
                    goto next;
                }
                if ((fn_1_4FD0(4) & 0x100) != 0) {
                    goto next;
                }
            }
            HuAudFXPlay(1);
            HuWinDispOff(lbl_1_bss_56E);
            switch (lbl_1_bss_56C) {
            case 0:
                HuWinExClose(lbl_1_bss_570);
                omCameraViewMoveMulti(4, &lbl_1_data_38, 0x3C, 0);
                HuPrcSleep(0x3C);
                fn_1_256B4();
                break;
            case 1:
                if ((lbl_1_bss_5BC[0] & 0x100) == 0) {
                    HuWinMesSet(lbl_1_bss_570, 0x190063);
                    HuWinMesWait(lbl_1_bss_570);
                } else {
                    HuWinExClose(lbl_1_bss_570);
                garage_p1:
                    fn_1_5854(0);
                }
                break;
            case 2:
                if ((lbl_1_bss_5BC[1] & 0x100) == 0) {
                    HuWinMesSet(lbl_1_bss_570, 0x190064);
                    HuWinMesWait(lbl_1_bss_570);
                } else {
                    HuWinExClose(lbl_1_bss_570);
                garage_p2:
                    fn_1_5854(1);
                }
                break;
            case 5:
                if ((lbl_1_bss_5BC[2] & 0x100) == 0) {
                    HuWinMesSet(lbl_1_bss_570, 0x190065);
                    HuWinMesWait(lbl_1_bss_570);
                } else if (SLSaveFlagGet() == 0) {
                    HuWinMesSet(lbl_1_bss_570, 0x19005C);
                    HuWinMesWait(lbl_1_bss_570);
                } else {
                    HuWinExClose(lbl_1_bss_570);
                    fn_1_13D08();
                }
                break;
            case 4:
                HuWinExClose(lbl_1_bss_570);
                fn_1_193C0();
                break;
            case 3:
                HuWinMesSet(lbl_1_bss_570, 0x190005);
                HuWinMesWait(lbl_1_bss_570);
                choice = HuWinChoiceGet(lbl_1_bss_570, -1);
                if (choice == 0) {
                    HuWinExClose(lbl_1_bss_570);
                    omCameraViewMoveMulti(4, &lbl_1_data_E0, 0x3C, 0);
                    HuPrcSleep(0x3C);
                    exit = 1;
                }
                break;
            }
        after_select:
            if (exit != 0) {
                break;
            }
        reopen:
            omCameraViewMoveMulti(4, &view, 0x3C, 0);
            HuPrcVSleep(0x1E); // ORIGINAL BUG: arg ignored (HuPrcVSleep waits 1 frame), asm is li r3,0x1e; bl HuPrcVSleep
            HuWinExOpen(lbl_1_bss_570);
            HuWinMesSet(lbl_1_bss_570, lbl_1_data_120[lbl_1_bss_56C]);
            HuWinMesWait(lbl_1_bss_570);
            HuWinMesSet(lbl_1_bss_56E, 0x20004);
            HuWinDispOn(lbl_1_bss_56E);
            fn_1_17B0();
        }
    next:
        HuPrcVSleep();
    }
    if (SLSaveFlagGet() != 0) {
        SLSdSave(0, SLCurBoxNoGet(), &GwSdCommon);
    }
    HuARDirFree(0xBC0000);
    HuARDirFree(0xBE0000);
    WipeCreate(2, 6, 0x3C);
    HuAudSStreamAllFadeOut(1000);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    if (RenderMode->aa != 0) {
        GXSetPixelFmt(GX_PF_RGB565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }
    omOvlReturnEx(1, 1);
    while (1) {
        HuPrcVSleep();
    }
}

static void fn_1_154C(void)
{
    s16 grp;
    s16 i;

    lbl_1_bss_8[0] = 1;
    grp = HuSprGrpCreate(1);
    HuSprGrpMemberSet(grp, 0, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBE002E, 0x10000000, HEAP_MODEL)), 0x64, 0));
    HuSprGrpPosSet(grp, 0.0f, 0.0f);
    for (i = 1; i <= 10; i++) {
        HuSprPosSet(grp, 0, 288.0f, 64.0 - 120.0 * (1.0 - sin(M_PI * (90.0 * ((double)i / 10.0)) / 180.0)));
        HuPrcVSleep();
    }
    while (lbl_1_bss_8[0] != 0) {
        HuPrcVSleep();
    }
    for (i = 1; i <= 10; i++) {
        HuSprPosSet(grp, 0, 288.0f, 64.0 - 120.0 * (1.0 - cos(M_PI * (90.0 * ((double)i / 10.0)) / 180.0)));
        HuPrcVSleep();
    }
    HuSprGrpKill(grp);
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

static void fn_1_17B0(void)
{
    float rotY;

    rotY = CRotM[2].y;
    if (rotY < 0.0f) {
        rotY += 360.0f;
    }
    if (rotY >= 360.0f) {
        rotY -= 360.0f;
    }
    if (rotY < 180.0f) {
        Hu3DModelAttrReset(lbl_1_bss_58C[3], 1);
        Hu3DModelAttrReset(lbl_1_bss_58C[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_58C[2], 1);
        Hu3DModelAttrSet(lbl_1_bss_58C[6], 1);
        fn_1_7298();
        fn_1_16064();
        return;
    }
    Hu3DModelAttrSet(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[2], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[6], 1);
    fn_1_7320();
    fn_1_16024();
}

static void fn_1_18FC(void)
{
    s16 mdl;

    if (omovlevtno == 0) {
        CharDataClose(-1);
        HuAR_DVDtoARAM(0xBE0000);
        HuAR_DVDtoARAM(0xBC0000);
        HuAMemDump();
    }
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[0] = mdl;
    Hu3DModelCameraSet(mdl, 4);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0001, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[1] = mdl;
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelAttrSet(mdl, 0x40000040);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0002, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[2] = mdl;
    Hu3DModelRotSet(mdl, 0.0f, -60.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DAnimCreate(HuDataSelHeapReadNum(0xBE0018, 0x10000000, HEAP_MODEL), mdl, lbl_1_data_138);
    Hu3DAnimCreate(HuDataSelHeapReadNum(0xBE0016, 0x10000000, HEAP_MODEL), mdl, lbl_1_data_140);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0002, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[3] = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 60.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0002, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[4] = mdl;
    Hu3DModelRotSet(mdl, 0.0f, 120.0f, 0.0f);
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DAnimCreate(HuDataSelHeapReadNum(0xBE0017, 0x10000000, HEAP_MODEL), mdl, lbl_1_data_138);
    Hu3DAnimCreate(HuDataSelHeapReadNum(0xBE0015, 0x10000000, HEAP_MODEL), mdl, lbl_1_data_140);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0003, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[5] = mdl;
    Hu3DModelCameraSet(mdl, 4);
    Hu3DMotionTimeSet(mdl, 60.0f);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0004, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58C[6] = mdl;
    Hu3DModelCameraSet(mdl, 4);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelAttrSet(mdl, 0x4000);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0011, 0x10000000, HEAP_MODEL));
    lbl_1_bss_58A = mdl;
    Hu3DModelPosSet(mdl, 0.0f, 195.0f, -1155.0f);
    Hu3DModelScaleSet(mdl, 1.8f, 1.8f, 1.8f);
    Hu3DModelCameraSet(mdl, 4);
    MOTION_ID(0) = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0xBE0012, 0x10000000, HEAP_MODEL));
    MOTION_ID(1) = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0xBE0013, 0x10000000, HEAP_MODEL));
    MOTION_ID(2) = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0xBE0014, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, MOTION_ID(0));
    Hu3DModelAttrSet(mdl, 0x40000001);
    HuDataDirClose(0xBE0000);
    lbl_1_bss_570 = HuWinExCreateFrame(16.0f, 360.0f, 0x220, 0x44, -1, 1);
    HuWinMesPalSet(lbl_1_bss_570, 7, 0, 0, 0);
    HuWinMesSpeedSet(lbl_1_bss_570, 0);
    HuWinPriSet(lbl_1_bss_570, 0x32);
    winData[lbl_1_bss_570].padMask = 7;
    lbl_1_bss_56E = HuWinCreate(-10000.0f, 322.0f, 0x230, 0x2A, 0);
    HuWinBGTPLvlSet(lbl_1_bss_56E, 0.0f);
    HuWinAttrSet(lbl_1_bss_56E, 0x800);
    HuWinMesSpeedSet(lbl_1_bss_56E, 0);
    HuWinDispOff(lbl_1_bss_56E);
    HuWinPriSet(lbl_1_bss_56E, 0x32);
    HuSprExecLayerCameraSet(0x40, 4, 6);
    fn_1_556C();
    fn_1_13B1C();
    NameEnterInit();
    fn_1_19324();
    fn_1_1C25C();
}

static void fn_1_1F40(OMOBJ *obj)
{
    Vec pos;
    Vec offset;
    Vec dir;
    Vec yOfs;
    float rotZ;
    s8 stickPos;

    if (lbl_1_bss_4 != 0) {
        CRotM[2].y += 0.1f * HuPadStkX[0];
        CRotM[2].x += 0.1f * HuPadStkY[0];
        CZoomM[2] += HuPadTrigL[0] / 2;
        CZoomM[2] -= HuPadTrigR[0] / 2;
        if (CZoomM[2] < 50.0f) {
            CZoomM[2] = 50.0f;
        }
        pos.x = CenterM[2].x + (CZoomM[2] * (HuSin(CRotM[2].y) * HuCos(CRotM[2].x)));
        pos.y = (CenterM[2].y + (CZoomM[2] * -HuSin(CRotM[2].x)));
        pos.z = (CenterM[2].z + (CZoomM[2] * (HuCos(CRotM[2].y) * HuCos(CRotM[2].x))));
        offset.x = CenterM[2].x - pos.x;
        offset.y = CenterM[2].y - pos.y;
        offset.z = CenterM[2].z - pos.z;
        dir.x = (HuSin(CRotM[2].y) * HuSin(CRotM[2].x));
        dir.y = HuCos(CRotM[2].x);
        dir.z = (HuCos(CRotM[2].y) * HuSin(CRotM[2].x));
        rotZ = CRotM[2].z;
        yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
            + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
            + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

        yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
            + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
            + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

        yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
            + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
                + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));

        PSVECCrossProduct(&dir, &offset, &offset);
        PSVECNormalize(&offset, &offset);
        stickPos = (HuPadSubStkX[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[2].x += 0.05f * (offset.x * stickPos);
            CenterM[2].y += 0.05f * (offset.y * stickPos);
            CenterM[2].z += 0.05f * (offset.z * stickPos);
        }
        PSVECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[0] & 0xF8);
        if (stickPos != 0) {
            CenterM[2].x += 0.05f * (offset.x * stickPos);
            CenterM[2].y += 0.05f * (offset.y * stickPos);
            CenterM[2].z += 0.05f * (offset.z * stickPos);
        }
        CRotM[3].y += 0.1f * HuPadStkX[1];
        CRotM[3].x += 0.1f * HuPadStkY[1];
        CZoomM[3] += HuPadTrigL[1] / 2;
        CZoomM[3] -= HuPadTrigR[1] / 2;
        if (CZoomM[3] < 100.0f) {
            CZoomM[3] = 100.0f;
        }
        pos.x = CenterM[3].x + (CZoomM[3] * (HuSin(CRotM[3].y) * HuCos(CRotM[3].x)));
        pos.y = (CenterM[3].y + (CZoomM[3] * -HuSin(CRotM[3].x)));
        pos.z = (CenterM[3].z + (CZoomM[3] * (HuCos(CRotM[3].y) * HuCos(CRotM[3].x))));
        offset.x = CenterM[3].x - pos.x;
        offset.y = CenterM[3].y - pos.y;
        offset.z = CenterM[3].z - pos.z;
        dir.x = (HuSin(CRotM[3].y) * HuSin(CRotM[3].x));
        dir.y = HuCos(CRotM[3].x);
        dir.z = (HuCos(CRotM[3].y) * HuSin(CRotM[3].x));
        rotZ = CRotM[3].z;
        yOfs.x = dir.x * (offset.x * offset.x + (1.0f - offset.x * offset.x) * HuCos(rotZ))
            + dir.y * (offset.x * offset.y * (1.0f - HuCos(rotZ)) - offset.z * HuSin(rotZ))
            + dir.z * (offset.x * offset.z * (1.0f - HuCos(rotZ)) + offset.y * HuSin(rotZ));

        yOfs.y = dir.y * (offset.y * offset.y + (1.0f - offset.y * offset.y) * HuCos(rotZ))
            + dir.x * (offset.x * offset.y * (1.0f - HuCos(rotZ)) + offset.z * HuSin(rotZ))
            + dir.z * (offset.y * offset.z * (1.0f - HuCos(rotZ)) - offset.x * HuSin(rotZ));

        yOfs.z = dir.z * (offset.z * offset.z + (1.0f - offset.z * offset.z) * HuCos(rotZ))
            + (dir.x * (offset.x * offset.z * (1.0 - HuCos(rotZ)) - offset.y * HuSin(rotZ))
                + dir.y * (offset.y * offset.z * (1.0 - HuCos(rotZ)) + offset.x * HuSin(rotZ)));

        PSVECCrossProduct(&dir, &offset, &offset);
        PSVECNormalize(&offset, &offset);
        stickPos = (HuPadSubStkX[1] & 0xF8);
        if (stickPos != 0) {
            CenterM[3].x += 0.05f * (offset.x * stickPos);
            CenterM[3].y += 0.05f * (offset.y * stickPos);
            CenterM[3].z += 0.05f * (offset.z * stickPos);
        }
        PSVECNormalize(&yOfs, &offset);
        stickPos = -(HuPadSubStkY[1] & 0xF8);
        if (stickPos != 0) {
            CenterM[3].x += 0.05f * (offset.x * stickPos);
            CenterM[3].y += 0.05f * (offset.y * stickPos);
            CenterM[3].z += 0.05f * (offset.z * stickPos);
        }
    }
}

static void fn_1_35E8(void)
{
    while (1) {
        u8 i;

        for (i = 0; i < 6; i++) {
            Vec pos;
            Vec target;
            Vec up;
            Vec rotDir;
            Vec dir;
            float rotX = CRotM[i].x;
            float rotY = CRotM[i].y;
            float rotZ = CRotM[i].z;
            pos.x = CenterM[i].x + (CZoomM[i] * (HuSin(rotY) * HuCos(rotX)));
            pos.y = CenterM[i].y + (CZoomM[i] * -HuSin(rotX));
            pos.z = CenterM[i].z + (CZoomM[i] * (HuCos(rotY) * HuCos(rotX)));
            target.x = CenterM[i].x;
            target.y = CenterM[i].y;
            target.z = CenterM[i].z;
            up.x = HuSin(rotY) * HuSin(rotX);
            up.y = HuCos(rotX);
            up.z = HuCos(rotY) * HuSin(rotX);
            rotDir.x = HuSin(rotY) * HuSin(rotX);
            rotDir.y = HuCos(rotX);
            rotDir.z = HuCos(rotY) * HuSin(rotX);
            VECSubtract(&pos, &target, &dir);
            VECNormalize(&dir, &dir);
            up.x = (rotDir.x * ((dir.x * dir.x) + ((1.0f - (dir.x * dir.x)) * HuCos(rotZ))))
                + (rotDir.y * (((dir.x * dir.y) * (1.0 - HuCos(rotZ))) - (dir.z * HuSin(rotZ))))
                + (rotDir.z * (((dir.x * dir.z) * (1.0 - HuCos(rotZ))) + (dir.y * HuSin(rotZ))));
            up.y = (rotDir.y * ((dir.y * dir.y) + ((1.0f - (dir.y * dir.y)) * HuCos(rotZ))))
                + (rotDir.x * (((dir.x * dir.y) * (1.0 - HuCos(rotZ))) + (dir.z * HuSin(rotZ))))
                + (rotDir.z * (((dir.y * dir.z) * (1.0 - HuCos(rotZ))) - (dir.x * HuSin(rotZ))));
            up.z = (rotDir.z * ((dir.z * dir.z) + ((1.0f - (dir.z * dir.z)) * HuCos(rotZ))))
                + ((rotDir.x * (((dir.x * dir.z) * (1.0 - HuCos(rotZ))) - (dir.y * HuSin(rotZ))))
                    + (rotDir.y * (((dir.y * dir.z) * (1.0 - HuCos(rotZ))) + (dir.x * HuSin(rotZ)))));
            VECNormalize(&up, &up);
            Hu3DCameraPosSetV((1 << i), &pos, &up, &target);
        }
        HuPrcVSleep();
    }
}

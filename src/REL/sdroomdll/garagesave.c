// TODO(shared header): include/game/gamework.h declares GwSdBackupNo as int; the original accesses it as s16 (lha/sth).
#define GwSdBackupNo GwSdBackupNo_int_decl
#include "REL/sdroomdll.h"
#include "game/audio.h"
#include "game/card.h"
#include "game/data.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/saveload.h"
#include "game/sprite.h"
#include "game/window.h"

#include "dolphin/os.h"
#include "dolphin/card.h"
#include "string.h"
#include "math.h"
extern s32 SLFileClose(void); // TODO(shared header): include/game/saveload.h
// The original calls sprintf without crclr, i.e. through a non-variadic prototype.
#ifndef TARGET_PC
int sprintf(char *s, const char *format, int value);
#else
#include <stdio.h>
#endif
#undef GwSdBackupNo
extern s16 GwSdBackupNo;

// Garage (machine) save/load room: pick a machine from a memory card, copy it into GwSdBackup.

static void fn_1_147CC(void);
static void fn_1_14A60(void);
static s16 fn_1_14B04(void);
static void fn_1_15060(void);
static void fn_1_158E0(void);
static void fn_1_15BD0(GWSDMACHINE *machine, SdRoomMachine *model);
static void fn_1_15E00(SdRoomMachine *model);
static void fn_1_15F58(s16 no);
static s16 fn_1_160A4(s16 mesNo);
static s32 fn_1_1645C(s16 slot);
static s32 fn_1_165BC(s16 slot);
static s32 fn_1_1682C(u8 slot);
static s32 fn_1_16AB0(s32 size, void *dst);
static s32 fn_1_16B20(void);
static s32 fn_1_16B58(u8 slot);
static s32 fn_1_171C4(u8 slot);
static s32 fn_1_17568(s16 slot);
static s32 fn_1_17800(s16 slot);
static s32 fn_1_17900(s16 slot);

static OMCAMERAVIEW lbl_1_data_1518 = { { 433.0f, 200.0f, -250.0f }, { 0.0f, 300.0f, 0.0f }, 50.0f };
static OMCAMERAVIEW lbl_1_data_1534 = { { 0.0f, 70.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 5300.0f };
static OMCAMERAVIEW lbl_1_data_1550 = { { 0.0f, 80.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 6500.0f };

static s32 lbl_1_bss_750;
static s16 lbl_1_bss_754[5];
static s16 lbl_1_bss_75E;
static s16 lbl_1_bss_760;
static char lbl_1_bss_762[6];
static s16 lbl_1_bss_768;
static s16 lbl_1_bss_76A;
static s16 lbl_1_bss_76C;
static SdRoomMachine lbl_1_bss_770;
static GWSDCOMMON lbl_1_bss_79C;
static HU3DCAMERA lbl_1_bss_8E8;
static u8 lbl_1_bss_940[0x38];
static s16 lbl_1_bss_978[20];

void fn_1_13B1C(void)
{
    GWSDMACHINE *machine;

    if (GwSdBackupNo == -1) {
        lbl_1_bss_770.bodyMdl = -1;
        Hu3DMotionTimeSet(lbl_1_bss_58C[2], 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_58C[2], 0x40000002);
        return;
    }
    Hu3DMotionTimeSet(lbl_1_bss_58C[2], 61.0f);
    Hu3DModelAttrReset(lbl_1_bss_58C[2], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_58C[2], 0x40000001);
    Hu3DMotionStartEndSet(lbl_1_bss_58C[2], 61.0f, 240.0f);
    machine = &GwSdBackup[GwSdBackupNo].machine;
    fn_1_44E4(&lbl_1_bss_770, machine->partNo[0], machine->partNo[1], machine->partNo[3], 0x40);
    fn_1_4638(&lbl_1_bss_770, 4);
    fn_1_4534(&lbl_1_bss_770, 1450.0 * -sin(M_PI * -60.0 / 180.0), 0.0f, 1450.0 * -cos(M_PI * -60.0 / 180.0));
    fn_1_4590(&lbl_1_bss_770, 0.0f, 0.0f, 0.0f);
}

void fn_1_13D08(void)
{
    Vec pos;
    f32 scale;
    HUWIN *win;
    u32 mes;
    s32 done;
    s16 sel;
    s16 i;

    done = 0;
    fn_1_147CC();
    win = &winData[lbl_1_bss_75E];
    win->padMask = 4;
    pos.x = 1000.0 * -sin(M_PI * -60.0 / 180.0);
    pos.y = 90.0f;
    pos.z = 1000.0 * -cos(M_PI * -60.0 / 180.0);
    pos.x = pos.x + 170.0 * -sin(M_PI * 30.0 / 180.0);
    pos.z = pos.z + 170.0 * -cos(M_PI * 30.0 / 180.0);
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, -50.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.1f, 1.1f, 1.1f);
    if (lbl_1_bss_770.bodyMdl == -1) {
        HuAudFXPlay(0x509);
        Hu3DMotionTimeSet(lbl_1_bss_58C[2], 0.0f);
        Hu3DModelAttrReset(lbl_1_bss_58C[2], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_58C[2], 0x40000001);
        HuPrcSleep(60);
        Hu3DMotionStartEndSet(lbl_1_bss_58C[2], 61.0f, 240.0f);
    }
    omCameraViewMoveMulti(4, &lbl_1_data_1518, 60, 0);
    HuPrcSleep(60);
    for (i = 1; i <= 20; i++) {
        pos.y = 90.0 + 500.0 * (1.0 - sin(M_PI * (90.0 * (i / 20.0)) / 180.0));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    HuWinExOpen(lbl_1_bss_75E);
    HuWinMesSet(lbl_1_bss_75E, 0x19000B);
    HuAudFXPlay(0x2EF);
    HuWinMesWait(lbl_1_bss_75E);
    sel = -1;
    if (lbl_1_bss_770.bodyMdl == -1) {
        HuWinMesSet(lbl_1_bss_75E, 0x190019);
        HuWinMesWait(lbl_1_bss_75E);
        sel = HuWinChoiceGet(lbl_1_bss_75E, -1);
        if (sel != 0) {
            goto end_sel;
        }
        goto block_9;
    } else {
        HuWinMesSet(lbl_1_bss_75E, 0x19004F);
        HuWinMesWait(lbl_1_bss_75E);
        sel = HuWinChoiceGet(lbl_1_bss_75E, -1);
        if (sel != 0) {
            goto end_sel;
        }
    block_9:
        if (sel == 0) {
            while (1) {
                HuWinMesSet(lbl_1_bss_75E, 0x190059);
                HuWinMesWait(lbl_1_bss_75E);
                sel = HuWinChoiceGet(lbl_1_bss_75E, -1);
                if (sel != 0) {
                    lbl_1_bss_750 = 0;
                    goto block_21;
                }
                lbl_1_bss_750 = 1;
                HuWinMesSet(lbl_1_bss_75E, 0x19005A);
                HuWinMesWait(lbl_1_bss_75E);
                while ((fn_1_4FD0(4) & 0x100) == 0) {
                    if ((fn_1_4FD0(4) & 0x200) != 0) {
                        HuAudFXPlay(3);
                        done = 1;
                        goto end_sel;
                    }
                    HuPrcVSleep();
                }
                HuAudFXPlay(1);
                sel = HuCardCheck() & 2;
                if (sel == 2) {
                    HuWinInsertMesSet(lbl_1_bss_75E, 0x190068, 0);
                } else {
                    HuWinMesSet(lbl_1_bss_75E, 0x19007B);
                    HuWinMesWait(lbl_1_bss_75E);
                    continue;
                }
                {
                    HuWinMesSet(lbl_1_bss_75E, 0x19004E);
                    HuWinMesWait(lbl_1_bss_75E);
                    HuPrcSleep(60);
                block_21:
                    sel = fn_1_14B04();
                    if (sel == -2) {
                        HuWinMesSet(lbl_1_bss_75E, 0x19007A);
                        HuWinMesWait(lbl_1_bss_75E);
                        continue;
                    }
                    if (sel != -1) {
                        if (lbl_1_bss_76C == 0) {
                            mes = 0x190050;
                            if (sel == 3) {
                                HuWinInsertMesSet(lbl_1_bss_75E, 0x190069, 0);
                            } else if ((sel & 1) != 0) {
                                mes = 0x19007D;
                            } else if ((sel & 2) != 0) {
                                HuWinInsertMesSet(lbl_1_bss_75E, 0x190068, 0);
                            }
                            HuWinMesSet(lbl_1_bss_75E, mes);
                            HuWinMesWait(lbl_1_bss_75E);
                            done = 1;
                        } else {
                            if (lbl_1_bss_76A == 0 && (sel & 1) != 0) {
                                HuWinMesSet(lbl_1_bss_75E, 0x19007D);
                                HuWinMesWait(lbl_1_bss_75E);
                            } else if (lbl_1_bss_768 == 0 && (sel & 2) != 0) {
                                HuWinInsertMesSet(lbl_1_bss_75E, 0x190068, 0);
                                HuWinMesSet(lbl_1_bss_75E, 0x190050);
                                HuWinMesWait(lbl_1_bss_75E);
                            }
                            goto block_38;
                        }
                    }
                }
                break;
            }
        } else {
        block_38:
            fn_1_15060();
        }
    }
end_sel:
    HuWinExClose(lbl_1_bss_75E);
    for (i = 1; i <= 20; i++) {
        pos.y = 90.0 + 500.0 * (1.0 - cos(M_PI * (90.0 * (i / 20.0)) / 180.0));
        Hu3DModelPosSetV(lbl_1_bss_58A, &pos);
        HuPrcVSleep();
    }
    Hu3DModelPosSet(lbl_1_bss_58A, 0.0f, 195.0f, -1155.0f);
    Hu3DModelRotSet(lbl_1_bss_58A, 0.0f, 0.0f, 0.0f);
    Hu3DModelScaleSet(lbl_1_bss_58A, 1.8f, 1.8f, 1.8f);
    if (lbl_1_bss_770.bodyMdl == -1 || done != 0) {
        if (done != 0 && lbl_1_bss_770.bodyMdl != -1) {
            HuAudFXPlay(0x50D);
            for (i = 1; i <= 30; i++) {
                scale = cos(M_PI * (90.0 * (i / 30.0)) / 180.0);
                Hu3DModelScaleSet(lbl_1_bss_770.bodyMdl, scale, 1.0f, scale);
                Hu3DModelRotSet(lbl_1_bss_770.bodyMdl, 0.0f, 600.0 * (1.0 - scale), 0.0f);
                HuPrcVSleep();
            }
            fn_1_4724(&lbl_1_bss_770);
            lbl_1_bss_770.bodyMdl = -1;
            done = 0;
            GwSdBackupNo = -1;
        }
        HuAudFXPlay(0x509);
        Hu3DMotionTimeSet(lbl_1_bss_58C[2], 601.0f);
        Hu3DModelAttrReset(lbl_1_bss_58C[2], 0x40000001);
        Hu3DMotionStartEndSet(lbl_1_bss_58C[2], 0.0f, 640.0f);
    }
    fn_1_14A60();
}

static void fn_1_147CC(void)
{
    s16 grp;
    s16 spr;

    Hu3DModelAttrSet(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[6], 1);
    fn_1_7320();
    lbl_1_bss_75E = HuWinExCreateFrame(156.0f, 344.0f, 400, 94, -1, 1);
    HuWinMesPalSet(lbl_1_bss_75E, 7, 0, 0, 0);
    HuWinMesSpeedSet(lbl_1_bss_75E, 0);
    HuWinPriSet(lbl_1_bss_75E, 50);
    grp = HuSprGrpCreate(2);
    lbl_1_bss_978[0] = grp;
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBE0032, 0x10000000, HEAP_MODEL)), 20, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprPosSet(grp, 0, 288.0f, -1000.0f);
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBE0033, 0x10000000, HEAP_MODEL)), 20, 0);
    HuSprGrpMemberSet(grp, 1, spr);
    HuSprPosSet(grp, 1, 288.0f, -1000.0f);
    Hu3DCameraPerspectiveSet(8, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(8, -3.5555496f, 72.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 22, 76, 204, 184);
    omCameraViewSetMulti(8, &lbl_1_data_1534);
}

static void fn_1_14A60(void)
{
    Hu3DModelAttrReset(lbl_1_bss_58C[1], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[6], 1);
    fn_1_7298();
    HuWinKill(lbl_1_bss_75E);
    HuSprGrpKill(lbl_1_bss_978[0]);
}

// Scans the card slots for saved machines and fills GwSdBackup.
// Returns -1 when no save data exists, otherwise bit 0 = slot A had data, bit 1 = slot B had data.
static s16 fn_1_14B04(void)
{
    u64 serial;
    s16 i;
    s16 j;
    s16 ret;

    ret = 0;
    lbl_1_bss_768 = lbl_1_bss_76A = lbl_1_bss_76C = 0;
    if (SLSaveFlagGet() != 0) {
        for (i = 0; i < 3; i++) {
            if (i != SLCurBoxNoGet() && strncmp((char *)&saveBuf[0][SLBoxDataOffsetGet(i)], "SAVE", 4) == 0) {
                SLSdLoad(0, i, &lbl_1_bss_79C);
                for (j = 0; j < 2; j++) {
                    if (lbl_1_bss_79C.machine[j].charNo != -1) {
                        GwSdBackup[lbl_1_bss_76C].machine = lbl_1_bss_79C.machine[j];
                        GwSdBackup[lbl_1_bss_76C].slotNo = 0;
                        GwSdBackup[lbl_1_bss_76C].boxNo = i;
                        lbl_1_bss_76A++;
                        lbl_1_bss_76C++;
                    }
                }
            }
        }
        ret = 1;
    } else {
        return 0;
    }
    lbl_1_bss_760 = 1;
    if (lbl_1_bss_750 != 0 && fn_1_165BC(1) == 0) {
        CARDGetSerialNo(1, &serial);
        // ORIGINAL BUG: compares against SLSerialNo[0] although slot B (1) was queried
        if (SLSerialNo[0] == serial) {
            return -2;
        }
        if (fn_1_16B58(1) != 0) {
            for (i = 0; i < 3; i++) {
                if (strncmp((char *)&saveBuf[1][SLBoxDataOffsetGet(i)], "SAVE", 4) == 0) {
                    SLSdLoad(1, i, &lbl_1_bss_79C);
                    for (j = 0; j < 2; j++) {
                        if (lbl_1_bss_79C.machine[j].charNo != -1) {
                            GwSdBackup[lbl_1_bss_76C].machine = lbl_1_bss_79C.machine[j];
                            GwSdBackup[lbl_1_bss_76C].slotNo = 1;
                            GwSdBackup[lbl_1_bss_76C].boxNo = i;
                            GwSdBackup[lbl_1_bss_76C].garageNo = j;
                            lbl_1_bss_768++;
                            lbl_1_bss_76C++;
                        }
                    }
                }
            }
        }
        ret |= 2;
    } else {
        HuCardUnMount(1);
    }
    OSReport("==>%d\n", lbl_1_bss_76C);
    return ret;
}

// Machine picker: left/right browse GwSdBackup, A selects, B cancels.
static void fn_1_15060(void)
{
    SdRoomMachine model;
    GWSDMACHINE *machine;
    f32 t;
    s16 i;
    s16 dir;
    s16 sel;

    fn_1_4D0C(0xD);
    fn_1_480C(&model);
    sel = 0;
    fn_1_158E0();
    fn_1_15BD0(&GwSdBackup[sel].machine, &model);
    fn_1_15F58(sel + 1);
    HuWinMesSet(lbl_1_bss_75E, 0x19005D);
    HuWinMesWait(lbl_1_bss_75E);
    HuSprPosSet(lbl_1_bss_978[0], 0, 32.0f, 200.0f);
    HuSprPosSet(lbl_1_bss_978[0], 1, 544.0f, 200.0f);
    HuSprTPLvlSet(lbl_1_bss_978[0], 0, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_978[0], 1, 0.0f);
    for (i = 1; i <= 10; i++) {
        t = i / 10.0;
        if (sel != 0) {
            HuSprTPLvlSet(lbl_1_bss_978[0], 0, t);
        }
        if (sel < lbl_1_bss_76C - 1) {
            HuSprTPLvlSet(lbl_1_bss_978[0], 1, t);
        }
        HuPrcVSleep();
    }
    while ((fn_1_4FD0(4) & 0x100) == 0) {
        if ((fn_1_4FD0(4) & 0x200) != 0) {
            HuAudFXPlay(3);
            goto fade_out;
        }
        dir = 0;
        if ((fn_1_507C(4) & 1) != 0 && sel != 0) {
            dir = -1;
        } else if ((fn_1_507C(4) & 2) != 0 && sel < lbl_1_bss_76C - 1) {
            dir = 1;
        }
        if (dir != 0) {
            if (sel + dir == 0 || sel == 0 || lbl_1_bss_76C - 1 == sel + dir || sel == lbl_1_bss_76C - 1) {
                HuAudFXPlay(0);
                for (i = 1; i <= 10; i++) {
                    t = i / 10.0;
                    if (sel + dir == 0) {
                        HuSprTPLvlSet(lbl_1_bss_978[0], 0, 1.0 - t);
                    }
                    if (sel == 0) {
                        HuSprTPLvlSet(lbl_1_bss_978[0], 0, t);
                    }
                    if (lbl_1_bss_76C - 1 == sel + dir) {
                        HuSprTPLvlSet(lbl_1_bss_978[0], 1, 1.0 - t);
                    }
                    if (sel == lbl_1_bss_76C - 1) {
                        HuSprTPLvlSet(lbl_1_bss_978[0], 1, t);
                    }
                    HuPrcVSleep();
                }
            }
            sel += dir;
            fn_1_15BD0(&GwSdBackup[sel].machine, &model);
            fn_1_15F58(sel + 1);
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(1);
    GwSdBackupNo = sel;
    if (lbl_1_bss_770.bodyMdl != -1) {
        HuAudFXPlay(0x50D);
        for (i = 1; i <= 30; i++) {
            t = cos(M_PI * (90.0 * (i / 30.0)) / 180.0);
            Hu3DModelScaleSet(lbl_1_bss_770.bodyMdl, t, 1.0f, t);
            Hu3DModelRotSet(lbl_1_bss_770.bodyMdl, 0.0f, 600.0 * (1.0 - t), 0.0f);
            HuPrcVSleep();
        }
        fn_1_4724(&lbl_1_bss_770);
    }
    machine = &GwSdBackup[sel].machine;
    fn_1_44E4(&lbl_1_bss_770, machine->partNo[0], machine->partNo[1], machine->partNo[3], 0x40);
    fn_1_4638(&lbl_1_bss_770, 4);
    fn_1_4534(&lbl_1_bss_770, 1450.0 * -sin(M_PI * -60.0 / 180.0), 0.0f, 1450.0 * -cos(M_PI * -60.0 / 180.0));
    fn_1_4590(&lbl_1_bss_770, 0.0f, 0.0f, 0.0f);
    HuAudFXPlay(0x50A);
    for (i = 1; i <= 30; i++) {
        t = sin(M_PI * (90.0 * (i / 30.0)) / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_770.bodyMdl, t, 1.0f, t);
        Hu3DModelRotSet(lbl_1_bss_770.bodyMdl, 0.0f, 600.0 * (1.0 - t), 0.0f);
        HuPrcVSleep();
    }
fade_out:
    for (i = 1; i <= 10; i++) {
        t = 1.0 - i / 10.0;
        if (sel != 0) {
            HuSprTPLvlSet(lbl_1_bss_978[0], 0, t);
        }
        if (sel < lbl_1_bss_76C - 1) {
            HuSprTPLvlSet(lbl_1_bss_978[0], 1, t);
        }
        HuPrcVSleep();
    }
    fn_1_15E00(&model);
    fn_1_4E14();
}

static void fn_1_158E0(void)
{
    s16 win;

    win = HuWinExCreateFrame(32.0f, 32.0f, 512, 276, -1, 0);
    lbl_1_bss_754[0] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 50);
    HuWinDrawNoSet(win, 0x40);
    HuWinExOpen(win);
    win = HuWinCreate(-10000.0f, 32.0f, 544, 26, 0);
    lbl_1_bss_754[1] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 40);
    HuWinAttrSet(win, 0x800);
    HuWinBGTPLvlSet(win, 0.0f);
    win = HuWinCreate(280.0f, 70.0f, 280, 172, 0);
    lbl_1_bss_754[2] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 40);
    HuWinBGTPLvlSet(win, 0.0f);
    win = HuWinCreate(-10000.0f, 275.0f, 544, 26, 0);
    lbl_1_bss_754[3] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 40);
    HuWinAttrSet(win, 0x800);
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSet(win, 0x20004);
    win = HuWinCreate(446.0f, 32.0f, 120, 26, 0);
    lbl_1_bss_754[4] = win;
    HuWinMesSpeedSet(win, 0);
    HuWinPriSet(win, 40);
    HuWinBGTPLvlSet(win, 0.0f);
    lbl_1_bss_8E8 = Hu3DCamera[3];
    omCameraViewSetMulti(8, &lbl_1_data_1550);
    Hu3DCameraViewportSet(8, -24.444437f, 34.0f, 400.0f, 300.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 37, 34, 311, 282);
}

// Shows one machine: name, part names and the 3D model (shrinks the old one, grows the new one).
static void fn_1_15BD0(GWSDMACHINE *machine, SdRoomMachine *model)
{
    f32 scale;
    s16 win;
    s16 i;

    // PORT: name pointer is passed as a 32-bit message argument
    HuWinMesSet(lbl_1_bss_754[1], (u32)machine->name);
    if (model->bodyNo != -1) {
        for (i = 1; i <= 10; i++) {
            scale = 1.0 - i / 10.0;
            fn_1_45E4(model, scale, scale, scale);
            HuPrcVSleep();
        }
        fn_1_4724(model);
    }
    win = lbl_1_bss_754[2];
    HuWinInsertMesSet(win, machine->partNo[0] + 0x1A0017, 0);
    HuWinInsertMesSet(win, machine->partNo[1] + 0x1A0001, 1);
    HuWinInsertMesSet(win, machine->partNo[2] + 0x1A000C, 2);
    HuWinInsertMesSet(win, machine->partNo[3] + 0x1A0022, 3);
    HuWinMesSet(win, 0x450008);
    fn_1_44E4(model, machine->partNo[0], machine->partNo[1], machine->partNo[3], 0x40);
    fn_1_4638(model, 8);
    fn_1_4590(model, 0.0f, 45.0f, 0.0f);
    for (i = 1; i <= 10; i++) {
        scale = i / 10.0;
        fn_1_45E4(model, scale, scale, scale);
        HuPrcVSleep();
    }
}

static void fn_1_15E00(SdRoomMachine *model)
{
    f32 scale;
    s16 i;

    for (i = 1; i <= 10; i++) {
        scale = 1.0 - i / 10.0;
        fn_1_45E4(model, scale, scale, scale);
        HuPrcVSleep();
    }
    fn_1_4724(model);
    HuWinKill(lbl_1_bss_754[1]);
    HuWinKill(lbl_1_bss_754[2]);
    HuWinKill(lbl_1_bss_754[3]);
    HuWinKill(lbl_1_bss_754[4]);
    Hu3DCamera[3] = lbl_1_bss_8E8;
    HuWinExClose(lbl_1_bss_754[0]);
    HuWinKill(lbl_1_bss_754[0]);
}

static void fn_1_15F58(s16 no)
{
    s16 win;

    win = lbl_1_bss_754[4];
    sprintf(lbl_1_bss_762, "%02d", no);
    sprintf(lbl_1_bss_762 + 3, "%02d", lbl_1_bss_76C);
    // PORT: string pointers are passed as 32-bit message arguments
    HuWinInsertMesSet(win, (u32)lbl_1_bss_762, 0);
    HuWinInsertMesSet(win, (u32)(lbl_1_bss_762 + 3), 1);
    HuWinMesSet(win, 0x19002C);
    HuWinScaleSet(win, 0.8f, 0.8f);
}

void fn_1_16024(void)
{
    if (lbl_1_bss_770.bodyMdl != -1) {
        fn_1_46C4(&lbl_1_bss_770, 1);
    }
}

void fn_1_16064(void)
{
    if (lbl_1_bss_770.bodyMdl != -1) {
        fn_1_46C4(&lbl_1_bss_770, 0);
    }
}

// Shows the message for a card error / question. Returns the chosen option for yes/no questions, else -1.
static s16 fn_1_160A4(s16 mesNo)
{
    s16 ret;
    u32 insert;
    s32 choose;
    s16 win;
    u32 mes;

    ret = -1;
    insert = 0;
    choose = 0;
    win = lbl_1_bss_75E;
    switch (mesNo) {
        case 0:
            mes = 0x19007B;
            break;
        case 1:
            mes = 0x190052;
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            break;
        case 2:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x30005;
            break;
        case 3:
            mes = 0x30005;
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            break;
        case 4:
            mes = 0x30035;
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            break;
        case 5:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x190053;
            choose = 1;
            break;
        case 6:
            mes = 0x190054;
            break;
        case 7:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x30003;
            break;
        case 8:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x30021;
            break;
        case 9:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x30022;
            break;
        case 10:
            mes = 0x30018;
            choose = 1;
            break;
        case 11:
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            mes = 0x3001F;
            break;
        case 12:
            mes = 0x30019;
            HuWinInsertMesSizeGet(lbl_1_bss_760 + 0x190067, 0);
            insert = lbl_1_bss_760 + 0x190067;
            break;
    }
    if (insert != 0) {
        HuWinInsertMesSet(win, insert, 0);
    }
    HuWinAttrSet(win, 0x10);
    HuWinMesSet(win, mes);
    HuWinMesWait(win);
    if (choose != 0) {
        if (mesNo == 5) {
            HuWinInsertMesSet(win, lbl_1_bss_760 + 0x190067, 0);
            HuWinMesSet(win, 0x190055);
            HuWinMesWait(win);
        }
        ret = HuWinChoiceGet(win, -1);
    }
    if (mesNo == 11) {
        while ((fn_1_4FD0(4) & 0x100) == 0) {
            HuPrcVSleep();
        }
        HuAudFXPlay(1);
    }
    return ret;
}

// Formats the card in `slot`. Returns 0 on success (or if the card was removed), else the card error.
static s32 fn_1_1645C(s16 slot)
{
    s16 ret;

    HuWinInsertMesSet(lbl_1_bss_75E, slot + 0x190067, 0);
    HuWinMesSet(lbl_1_bss_75E, 0x190076);
    HuPrcSleep(30);
    if ((UnMountCnt & (1 << slot)) != 0) {
        fn_1_160A4(12);
        UnMountCnt = 0;
        return 0;
    }
    ret = HuCardFormat(slot);
    SLSerialNo[slot] = 0;
    if (ret == -128) {
        fn_1_160A4(6);
        fn_1_160A4(1);
        return -128;
    } else if (ret == -3) {
        fn_1_160A4(0);
        return -3;
    } else if (ret == -2) {
        fn_1_160A4(7);
        return ret;
    } else {
        CARDGetSerialNo(slot, &SLSerialNo[slot]);
        return ret;
    }
}

// Mounts the card in `slot` and checks the sector size, offering a format when needed.
static s32 fn_1_165BC(s16 slot)
{
    s32 ret;
    s32 res;
    s16 fmt;

    ret = HuCardMount(slot);
    if (ret == -2) {
        fn_1_160A4(7);
        return ret;
    } else if (ret == -128) {
        fn_1_160A4(1);
        return -128;
    } else if (ret == -3) {
        fn_1_160A4(0);
        return -3;
    } else if (ret == -6) {
        ret = HuCardSectorSizeGet(slot);
        if (ret > 0 && ret != 0x2000) {
            fn_1_160A4(8);
            return -2;
        }
        UnMountCnt = 0;
        ret = fn_1_160A4(5);
        if (ret == 0) {
            // same body as fn_1_1645C, inlined by the original compiler
            HuWinInsertMesSet(lbl_1_bss_75E, slot + 0x190067, 0);
            HuWinMesSet(lbl_1_bss_75E, 0x190076);
            HuPrcSleep(30);
            if ((UnMountCnt & (1 << slot)) != 0) {
                fn_1_160A4(12);
                UnMountCnt = 0;
                res = 0;
            } else {
                fmt = HuCardFormat(slot);
                SLSerialNo[slot] = 0;
                if (fmt == -128) {
                    fn_1_160A4(6);
                    fn_1_160A4(1);
                    res = -128;
                } else if (fmt == -3) {
                    fn_1_160A4(0);
                    res = -3;
                } else if (fmt == -2) {
                    fn_1_160A4(7);
                    res = fmt;
                } else {
                    CARDGetSerialNo(slot, &SLSerialNo[slot]);
                    res = fmt;
                }
            }
            ret = res;
            return ret;
        }
        return -128;
    } else {
        ret = HuCardSectorSizeGet(slot);
        if (ret < 0) {
            fn_1_160A4(1);
            return ret;
        }
        if (ret != 0x2000) {
            fn_1_160A4(8);
            return -2;
        }
        return 0;
    }
}


// Mounts and opens the save file. Returns -4 when the file does not exist.
static s32 fn_1_1682C(u8 slot)
{
    s32 ret;
    s32 res;
    s16 fmt;

    ret = fn_1_165BC(slot);
    if (ret < 0) {
        return ret;
    }
    ret = HuCardOpen(slot, SLSaveFileName, &curFileInfo);
    if (ret == -4) {
        return -4;
    } else if (ret == -2) {
        fn_1_160A4(7);
        return -128;
    } else if (ret == -128) {
        fn_1_160A4(1);
        return -128;
    } else if (ret == -3) {
        fn_1_160A4(0);
        return -3;
    } else if (ret == -6) {
        ret = HuCardSectorSizeGet(slot);
        if (ret > 0 && ret != 0x2000) {
            fn_1_160A4(8);
            return -2;
        }
        UnMountCnt = 0;
        ret = fn_1_160A4(5);
        if (ret == 0) {
            // same body as fn_1_1645C, inlined by the original compiler
            HuWinInsertMesSet(lbl_1_bss_75E, (s16)slot + 0x190067, 0);
            HuWinMesSet(lbl_1_bss_75E, 0x190076);
            HuPrcSleep(30);
            if ((UnMountCnt & (1 << (s16)slot)) != 0) {
                fn_1_160A4(12);
                UnMountCnt = 0;
                res = 0;
            } else {
                fmt = HuCardFormat(slot);
                SLSerialNo[(s16)slot] = 0;
                if (fmt == -128) {
                    fn_1_160A4(6);
                    fn_1_160A4(1);
                    res = -128;
                } else if (fmt == -3) {
                    fn_1_160A4(0);
                    res = -3;
                } else if (fmt == -2) {
                    fn_1_160A4(7);
                    res = fmt;
                } else {
                    CARDGetSerialNo((s16)slot, &SLSerialNo[(s16)slot]);
                    res = fmt;
                }
            }
            ret = res;
            return ret;
        }
        return -4;
    } else {
        return 0;
    }
}

static s32 fn_1_16AB0(s32 size, void *dst)
{
    s32 ret;

    ret = HuCardRead(&curFileInfo, dst, size, 0);
    if (ret == -3) {
        fn_1_160A4(0);
    } else if (ret < 0) {
        fn_1_160A4(1);
    }
    return ret;
}

static s32 fn_1_16B20(void)
{
    s32 ret;

    ret = HuCardClose(&curFileInfo);
    return ret;
}

// Reads the save file of `slot`, repairs / reports broken boxes. Returns 1 when the card is usable.
static s32 fn_1_16B58(u8 slot)
{
    OSTime time;
    char buf[8];
    s32 stat[3];
    s32 i;
    s32 win;
    s32 ret;
    u16 *checkSum;
    s32 err;
    s32 oldSlot;

    ret = fn_1_1682C(slot);
    if (ret >= 0) {
        CARDGetSerialNo(slot, &SLSerialNo[slot]);
        ret = fn_1_16AB0(0xA000, saveBuf[slot]);
        SLFileClose();
        if (ret >= 0) {
            win = lbl_1_bss_75E;
            if (strncmp((char *)saveBuf[curSlotNo], "ERASE", 5) == 0) {
                time = OSGetTime();
                SLSaveDataMake(1, &time);
                for (i = 0; i < 3; i++) {
                    SLSaveEmptyMark(slot, i);
                }
                goto unmount_ok;
            }
            // ENDIAN: icon/banner checksum is stored as a big-endian u16 in the card image
            checkSum = (u16 *)&saveBuf[slot][0x2040];
            err = 0;
            for (i = 0; i < 3; i++) {
                stat[i] = 0;
            }
#ifdef TARGET_PC
            if ((((u16)((const u8 *)checkSum)[0] << 8) | ((const u8 *)checkSum)[1]) != SLCheckSumSlotGet(slot, 0, 0x2040)) {
#else
            if (*checkSum != SLCheckSumSlotGet(slot, 0, 0x2040)) {
#endif
                OSReport("IconBanner Area Broken!\n");
                time = OSGetTime();
                SLSaveDataSlotMake(slot, 0, &time);
                err = 1;
            }
            for (i = 0; i < 3; i++) {
                if (strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i)], "SAVE", 4) == 0
                    || strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i + 3)], "SAVE", 4) == 0) {
                    if (SLCheckSumBoxSlotCheck(slot, i) == 0) {
                        OSReport("Box%d Broken!\n", i);
                        SLBoxBackupSlotLoad(slot, i);
                        if (SLCheckSumBoxSlotCheck(slot, i) == 0) {
                            SLSaveEmptyMark(slot, i);
                            stat[i] = 2;
                        } else {
                            stat[i] = 1;
                        }
                    }
                } else if (strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i)], "EMPT", 4) != 0
                    && strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i + 3)], "EMPT", 4) != 0) {
                    stat[i] = 3;
                    SLSaveEmptyMark(slot, i);
                } else if (strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i)], "EMPT", 4) == 0
                    || strncmp((char *)&saveBuf[slot][SLBoxDataOffsetGet(i + 3)], "EMPT", 4) == 0) {
                    SLSaveEmptyMark(slot, i);
                }
            }
            if (err != 0 || stat[0] != 0 || stat[1] != 0 || stat[2] != 0) {
                HuWinExOpen(win);
                if (stat[0] != 2 && stat[0] != 3 && stat[1] != 2 && stat[1] != 3 && stat[2] != 2 && stat[2] != 3) {
                    HuWinInsertMesSet(win, slot + 0x190067, 0);
                    HuWinMesSet(win, 0x30034);
                    HuWinMesWait(win);
                } else {
                    for (i = 0; i < 3; i++) {
                        sprintf(buf, "%d", i + 1);
                        if (stat[i] == 1) {
                            // PORT: buf pointer is passed as a 32-bit message argument
                            HuWinInsertMesSet(win, (u32)buf, 0);
                            HuWinInsertMesSet(win, slot + 0x190067, 1);
                            HuWinMesSet(win, 0x190058);
                            HuWinMesWait(win);
                        } else if (stat[i] == 2) {
                            HuWinInsertMesSet(win, (u32)buf, 0);
                            HuWinInsertMesSet(win, slot + 0x190067, 1);
                            HuWinMesSet(win, 0x190057);
                            HuWinMesWait(win);
                        } else if (stat[i] == 3) {
                            HuWinInsertMesSet(win, slot + 0x190067, 0);
                            HuWinInsertMesSet(win, (u32)buf, 1);
                            HuWinMesSet(win, 0x190079);
                            HuWinMesWait(win);
                        }
                    }
                }
                oldSlot = curSlotNo;
                curSlotNo = slot;
                ret = fn_1_171C4(slot);
                curSlotNo = oldSlot;
                if (ret != 0) {
                    goto unmount_ok;
                }
                goto unmount_fail;
            }
        unmount_ok:
            HuCardUnMount(slot);
            return 1;
        }
        goto unmount_fail;
    }
unmount_fail:
    HuCardUnMount(slot);
    return 0;
}

// Writes the save buffer of `slot` back to the card, retrying on request. Returns 1 on success.
static s32 fn_1_171C4(u8 slot)
{
    s32 ret;
    s32 res;
    s16 fmt;
    s32 win;

    SLCheckSumBoxAllSet();
    SLSaveBackup();
    while (1) {
        ret = fn_1_1682C(slot);
        if (ret == -4) {
            if (fn_1_17900(slot) == 0) {
                fn_1_160A4(9);
                goto fail;
            }
            ret = fn_1_17568(slot);
            if (ret >= 0) {
                CARDGetSerialNo(slot, &SLSerialNo[slot]);
                goto done;
            }
            goto fail;
        }
        if (ret != -3 && ret >= 0) {
            if (fn_1_17900(slot) == 0) {
                fn_1_160A4(9);
                goto fail;
            }
            ret = fn_1_17800(slot);
            if (ret == -3) {
                fn_1_160A4(0);
            } else if (ret == -2) {
                fn_1_160A4(7);
            } else if (ret == -6) {
                ret = HuCardSectorSizeGet(slot);
                if (ret > 0 && ret != 0x2000) {
                    fn_1_160A4(8);
                    goto fail;
                }
                UnMountCnt = 0;
                ret = fn_1_160A4(5);
                if (ret == 0) {
                    // same body as fn_1_1645C, inlined by the original compiler
                    HuWinInsertMesSet(lbl_1_bss_75E, (s16)slot + 0x190067, 0);
                    HuWinMesSet(lbl_1_bss_75E, 0x190076);
                    HuPrcSleep(30);
                    if ((UnMountCnt & (1 << (s16)slot)) != 0) {
                        fn_1_160A4(12);
                        UnMountCnt = 0;
                        res = 0;
                    } else {
                        fmt = HuCardFormat(slot);
                        SLSerialNo[(s16)slot] = 0;
                        if (fmt == -128) {
                            fn_1_160A4(6);
                            fn_1_160A4(1);
                            res = -128;
                        } else if (fmt == -3) {
                            fn_1_160A4(0);
                            res = -3;
                        } else if (fmt == -2) {
                            fn_1_160A4(7);
                            res = fmt;
                        } else {
                            CARDGetSerialNo((s16)slot, &SLSerialNo[(s16)slot]);
                            res = fmt;
                        }
                    }
                    ret = res;
                    if (ret != 0) {
                        return 0;
                    }
                    continue;
                }
                ret = -6;
            } else if (ret < 0) {
                fn_1_160A4(1);
            }
        done:
            SLFileClose();
            if (ret >= 0) {
                HuCardUnMount(slot);
                return 1;
            }
        }
    fail:
        win = lbl_1_bss_75E;
        HuWinAttrSet(win, 0x10);
        HuWinInsertMesSet(win, slot + 0x190067, 0);
        HuWinMesSet(win, 0x190077);
        HuWinMesWait(win);
        ret = HuWinChoiceGet(win, -1);
        if (ret != 0) {
            HuWinInsertMesSet(win, slot + 0x190067, 0);
            HuWinMesSet(win, 0x19005A);
            HuWinMesWait(win);
            while ((HuPadBtnDown[2] & 0x100) == 0) {
                HuPrcVSleep();
            }
            HuAudFXPlay(1);
            continue;
        }
        HuCardUnMount(slot);
        return 0;
    }
}

// Creates the save file on a card that has none and writes the buffer into it.
static s32 fn_1_17568(s16 slot)
{
    u32 bytesFree;
    u32 filesFree;
    s32 ret;
    void *buf;

    if (SLSaveFlagGet() == 0) {
        return 0;
    }
    ret = fn_1_165BC(slot);
    if (ret < 0) {
        return ret;
    }
    ret = HuCardSectorSizeGet(slot);
    if (ret < 0 && ret != 0x2000) {
        fn_1_160A4(8);
        return -128;
    }
    ret = HuCardFreeSpaceGet(slot, &bytesFree, &filesFree);
    if (filesFree == 0 && bytesFree < 0xA000) {
        fn_1_160A4(4);
        return -9;
    }
    if (filesFree == 0) {
        fn_1_160A4(2);
        return -9;
    }
    if (bytesFree < 0xA000) {
        fn_1_160A4(3);
        return -9;
    }
    HuWinInsertMesSet(lbl_1_bss_75E, slot + 0x190067, 0);
    HuWinMesSet(lbl_1_bss_75E, 0x190078);
    HuWinMesWait(lbl_1_bss_75E);
    ret = HuCardCreate(slot, SLSaveFileName, 0xA000, &curFileInfo);
    if (ret == -3) {
        fn_1_160A4(0);
        return -3;
    }
    if (ret < 0) {
        fn_1_160A4(1);
        return -128;
    }
    buf = HuMemDirectMalloc(HEAP_HEAP, 0xA000);
#ifdef TARGET_PC
    memset(buf, 0, 0xA000);
#else
    // ORIGINAL BUG: memset arguments swapped (value 0xA000, size 0): the buffer is not cleared
    memset(buf, 0xA000, 0);
#endif
    memcpy(buf, SLEraseStr, 6);
    ret = HuCardWrite(&curFileInfo, buf, 0xA000, 0);
    if (ret == 0) {
        ret = HuCardWrite(&curFileInfo, saveBuf[slot], 0xA000, 0);
    }
    HuMemDirectFree(buf);
    if (ret == -3) {
        fn_1_160A4(0);
        return -3;
    }
    if (ret < 0) {
        fn_1_160A4(1);
        return -128;
    }
    ret = SLStatSet(0);
    if (ret < 0) {
        return ret;
    }
    return 0;
}

// Writes the save buffer of `slot` into the already open save file.
static s32 fn_1_17800(s16 slot)
{
    s32 ret;

    if (SLSaveFlagGet() == 0) {
        return 0;
    }
    HuWinInsertMesSet(lbl_1_bss_75E, slot + 0x190067, 0);
    HuWinMesSet(lbl_1_bss_75E, 0x190078);
    HuWinMesWait(lbl_1_bss_75E);
    HuPrcSleep(60);
    CARDGetSerialNo(slot, &SLSerialNo[slot]);
    ret = HuCardWrite(&curFileInfo, saveBuf[slot], 0xA000, 0);
    if (ret == 0) {
        ret = SLStatSet(0);
    }
    return ret;
}

// Returns 1 when the card in `slot` is still the one whose serial number was recorded.
static s32 fn_1_17900(s16 slot)
{
    u64 serial;
    s32 ret;

    if (SLSerialNo[slot] == 0) {
        return 1;
    }
    ret = CARDGetSerialNo(slot, &serial);
    if (ret < 0) {
        return 1;
    }
    if (serial != SLSerialNo[slot]) {
        return 0;
    }
    return 1;
}

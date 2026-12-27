#include "REL/sdroomdll.h"
#include "game/armem.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"


// TODO(shared header): game/window.h (defined in src/game/window.c)
extern s16 winPrio;
// The original calls sprintf without crclr (no varargs prototype in view).
#ifndef TARGET_PC
int sprintf();
#else
#include <stdio.h>
#endif

static void fn_1_258C8(void);
static void fn_1_25B58(void);
static void fn_1_26174(void);
static void fn_1_264C0(void);
static void fn_1_266A4(void);
static void fn_1_26DAC(void);
static void fn_1_26F0C(void);
static void fn_1_27004(s16 cat);
static void fn_1_2709C(s16 winId, s16 cat);
static void fn_1_271EC(s16 cat, s16 top);
static void fn_1_27730(float x, float y);
static void fn_1_279F8(s16 cat, s16 no);
static void fn_1_27D80(s16 cat, s16 no);
static void fn_1_28104(void);

OMCAMERAVIEW lbl_1_data_2188 = { { 0.0f, 70.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, 5300.0f };
u32 lbl_1_data_21A4[4] = { 0x190022, 0x190024, 0x190023, 0x190025 };
char lbl_1_data_21B4[] = "%03d";
char lbl_1_data_21B9[] = "%02d";
char lbl_1_data_21BE[] = "%d";

static s16 lbl_1_bss_1980;
static HUPROCESS *lbl_1_bss_1984;
static s16 lbl_1_bss_1988;
static s16 lbl_1_bss_198C;
static s16 lbl_1_bss_198E;
static char lbl_1_bss_1990[10][5];
static char lbl_1_bss_19C2[6];
static char lbl_1_bss_19C8[6];
static s16 lbl_1_bss_19CE[2];
#define MDL_ID(i) (lbl_1_bss_19CE[i])
static s16 lbl_1_bss_19D2;
static s16 lbl_1_bss_19D4;
static s16 lbl_1_bss_19D6[10];
static s16 lbl_1_bss_19EA[10];
static s16 lbl_1_bss_19FE[7];

void fn_1_256B4(void)
{
    s16 choice;

    HuWinExOpen(lbl_1_bss_570);
loop:
    if (omovlevtno != 1) {
        fn_1_28104();
    }
    HuWinMesSet(lbl_1_bss_570, 0x190006);
    HuWinMesWait(lbl_1_bss_570);
    if (omovlevtno != 1) {
        choice = HuWinChoiceGet(lbl_1_bss_570, -1);
    } else {
        choice = HuWinChoiceGet(lbl_1_bss_570, 1);
    }
    omovlevtno = 0;
    if (choice == 2) {
    } else if (choice == -1) {
    } else if (choice == 0) {
        HuWinExClose(lbl_1_bss_570);
        fn_1_25B58();
        HuWinExOpen(lbl_1_bss_570);
        goto loop;
    } else if (choice == 1) {
        if (GW_SDPART_FLAG(0) == 0 || GW_SDPART_FLAG(1) == 0 || GW_SDPART_FLAG(2) == 0
            || GW_SDPART_FLAG(3) == 0) {
            HuWinMesSet(lbl_1_bss_570, 0x190075);
            HuWinMesWait(lbl_1_bss_570);
        } else {
            HuWinMesSet(lbl_1_bss_570, 0x190007);
            HuWinMesWait(lbl_1_bss_570);
            choice = HuWinChoiceGet(lbl_1_bss_570, -1);
            if (choice == 0) {
                HuPrcSleep(30);
                fn_1_258C8();
                fn_1_4238(1);
            }
        }
        goto loop;
    } else {
        goto loop;
    }
    HuWinExClose(lbl_1_bss_570);
}

static void fn_1_258C8(void)
{
    s16 i;
    s16 j;
    s16 cat;
    s16 num;
    GWSDMACHINE *machine;
#ifdef TARGET_PC
    s16 list[13];   /* category 3 has 13 parts: a demo battle with all of them owned writes list[11] and list[12] */
#else
    s16 list[11];
#endif

    GwSdBattle.gameType = 0;
    GwSdBattle.stageNo = 0;
    GwPlayerConf[0].type = 0;
    GwSdBattle.stageType1 = 0;
    GwSdBattle.machine[0].charNo = frandmod(7);
    if (HuPadErr[1] == 0) {
        GwPlayerConf[1].type = 0;
        GwSdBattle.stageType2 = 0;
        for (j = 0; j < 100; j++) {
            i = frandmod(7);
            if (i != GwSdBattle.machine[0].charNo) {
                break;
            }
        }
        if (j == 100) {
            i = GwSdBattle.machine[0].charNo + 1;
        }
        if (i >= 7) {
            i = 0;
        }
        GwSdBattle.machine[1].charNo = i;
    } else {
        GwPlayerConf[1].type = 1;
        GwSdBattle.stageType2 = 1;
        GwPlayerConf[1].dif = 0;
        GwSdBattle.machine[1].charNo = 9;
    }
    for (i = 0; i < 2; i++) {
        GwSdBattle.padNo[i] = i;
        GwPlayerConf[i].padNo = i;
        machine = &GwSdBattle.machine[i];
        for (cat = 0; cat < 4; cat++) {
            j = num = 0;
            for (; j < lbl_1_data_4F4[cat]; j++) {
                if (GW_SDPART_FLAG(cat) & (1 << j)) {
                    list[num] = j;
                    num++;
                }
            }
            machine->partNo[cat] = list[frandmod(num)];
        }
    }
}

static void fn_1_25B58(void)
{
    s16 i;
    s16 cursor;
    s16 move;

    lbl_1_bss_5B8 = 0.0f;
    Hu3DLayerHookSet(13, fn_1_484C);
    for (i = 1; i <= 10; i++) {
        lbl_1_bss_5B8 = 0.5 * (i / 10.0);
        HuPrcVSleep();
    }
    lbl_1_bss_19D4 = 0;
    lbl_1_bss_1980 = 0;
    fn_1_266A4();
    fn_1_26174();
    lbl_1_bss_19D2 = cursor = 0;
    while (1) {
        move = 0;
        if (HuPadDStkRep[0] & 8) {
            cursor--;
            move = -1;
            if (cursor < 0) {
                if (lbl_1_bss_19D2 != 0) {
                    lbl_1_bss_19D2--;
                } else {
                    move = 0;
                }
                cursor = 0;
            }
        } else if (HuPadDStkRep[0] & 4) {
            cursor++;
            move = 1;
            if (cursor >= 5) {
                if (lbl_1_bss_19D2 + 5 < lbl_1_data_4F4[lbl_1_bss_19D4]) {
                    lbl_1_bss_19D2++;
                } else {
                    move = 0;
                }
                cursor = 4;
            }
        } else if (HuPadDStkRep[0] & 1) {
            lbl_1_bss_19D4--;
            if (lbl_1_bss_19D4 < 0) {
                lbl_1_bss_19D4 = 3;
            }
            lbl_1_bss_19D2 = cursor = 0;
            move = -10;
        } else if (HuPadDStkRep[0] & 2) {
            lbl_1_bss_19D4++;
            if (lbl_1_bss_19D4 >= 4) {
                lbl_1_bss_19D4 = 0;
            }
            lbl_1_bss_19D2 = cursor = 0;
            move = 10;
        }
        if (move != 0) {
            HuAudFXPlay(0);
            lbl_1_bss_1980 = lbl_1_bss_19D2 + cursor;
            fn_1_271EC(lbl_1_bss_19D4, lbl_1_bss_19D2);
            fn_1_279F8(lbl_1_bss_19D4, lbl_1_bss_1980);
            fn_1_27004(lbl_1_bss_19D4);
            fn_1_2709C(lbl_1_bss_19FE[5], lbl_1_bss_19D4);
        }
        CZoomM[3] += HuPadTrigL[0] / 2;
        CZoomM[3] -= HuPadTrigR[0] / 2;
        if (CZoomM[3] < 3000.0f) {
            CZoomM[3] = 3000.0f;
        }
        if (CZoomM[3] > 7000.0f) {
            CZoomM[3] = 7000.0f;
        }
        if (HuPadBtnDown[0] & 0x100) {
            if (fn_1_414C(lbl_1_bss_19D4, lbl_1_bss_1980) == 0) {
                HuAudFXPlay(1);
                fn_1_27D80(lbl_1_bss_19D4, lbl_1_bss_1980);
            } else {
                HuAudFXPlay(4);
            }
        }
        if (HuPadBtnDown[0] & 0x200) {
            HuAudFXPlay(3);
            break;
        }
        HuPrcVSleep();
    }
    fn_1_264C0();
    fn_1_26DAC();
    for (i = 1; i <= 10; i++) {
        lbl_1_bss_5B8 = 0.5 * (1.0 - (i / 10.0));
        HuPrcVSleep();
    }
    Hu3DLayerHookReset(13);
    Hu3DLayerHookReset(5);
    i = GwSdCommon.prevPoint = 0;
    for (; i < 4; i++) {
        GwSdCommon.prevPoint += GwCommon.sdPoint[i];
    }
}

static void fn_1_26174(void)
{
    float scale;
    s16 i;

    HuSprGrpPosSet(lbl_1_bss_1988, 0.0f, -1000.0f);
    HuWinDispOff(lbl_1_bss_19FE[0]);
    HuWinDispOff(lbl_1_bss_19FE[1]);
    HuWinDispOff(lbl_1_bss_19FE[2]);
    HuWinDispOff(lbl_1_bss_19FE[5]);
    for (i = 0; i < 10; i++) {
        HuWinDispOff(lbl_1_bss_19EA[i]);
        HuWinDispOff(lbl_1_bss_19D6[i]);
    }
    if (MDL_ID(0) != -1) {
        Hu3DModelScaleSet(MDL_ID(0), 0.0f, 0.0f, 0.0f);
    }
    if (MDL_ID(1) != -1) {
        Hu3DModelScaleSet(MDL_ID(1), 0.0f, 0.0f, 0.0f);
    }
    HuWinExOpen(lbl_1_bss_19FE[3]);
    HuWinExOpen(lbl_1_bss_19FE[4]);
    HuWinExOpen(lbl_1_bss_19FE[6]);
    HuWinDispOn(lbl_1_bss_19FE[0]);
    HuWinDispOn(lbl_1_bss_19FE[1]);
    HuWinDispOn(lbl_1_bss_19FE[2]);
    HuWinDispOn(lbl_1_bss_19FE[5]);
    HuSprGrpPosSet(lbl_1_bss_1988, 0.0f, 0.0f);
    fn_1_271EC(lbl_1_bss_19D4, 0);
    fn_1_27730(210.0f, 72.0f);
    for (i = 0; i < 10; i++) {
        HuWinDispOn(lbl_1_bss_19EA[i]);
        HuWinDispOn(lbl_1_bss_19D6[i]);
    }
    for (i = 1; i <= 10; i++) {
        scale = i / 10.0;
        if (MDL_ID(0) != -1) {
            Hu3DModelScaleSet(MDL_ID(0), scale, scale, scale);
        }
        if (MDL_ID(1) != -1) {
            Hu3DModelScaleSet(MDL_ID(1), scale, scale, scale);
        }
        HuPrcVSleep();
    }
}

static void fn_1_264C0(void)
{
    float scale;
    s16 i;

    for (i = 1; i <= 10; i++) {
        scale = 1.0 - (i / 10.0);
        if (MDL_ID(0) != -1) {
            Hu3DModelScaleSet(MDL_ID(0), scale, scale, scale);
        }
        if (MDL_ID(1) != -1) {
            Hu3DModelScaleSet(MDL_ID(1), scale, scale, scale);
        }
        HuPrcVSleep();
    }
    HuSprGrpPosSet(lbl_1_bss_1988, 0.0f, -1000.0f);
    for (i = 0; i < 10; i++) {
        HuWinDispOff(lbl_1_bss_19EA[i]);
        HuWinDispOff(lbl_1_bss_19D6[i]);
    }
    HuWinDispOff(lbl_1_bss_19FE[0]);
    HuWinDispOff(lbl_1_bss_19FE[1]);
    HuWinDispOff(lbl_1_bss_19FE[2]);
    HuWinDispOff(lbl_1_bss_19FE[5]);
    HuWinExClose(lbl_1_bss_19FE[3]);
    HuWinExClose(lbl_1_bss_19FE[4]);
    HuWinExClose(lbl_1_bss_19FE[6]);
}

static void fn_1_266A4(void)
{
    ANIMDATA *animP;
    s16 winId;
    s16 grpId;
    s16 i;
    s16 spr;

    winPrio = 1000;
    fn_1_3F00();
    lbl_1_bss_19FE[0] = winId = HuWinCreate(48.0f, 32.0f, 320, 40, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSpeedSet(winId, 0);
    HuWinMesSet(winId, 0x190026);
    lbl_1_bss_19FE[1] = winId = HuWinCreate(296.0f, 32.0f, 258, 40, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSpeedSet(winId, 0);
    fn_1_27004(lbl_1_bss_19D4);
    lbl_1_bss_19FE[2] = winId = HuWinCreate(16.0f, 354.0f, 320, 88, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSpeedSet(winId, 0);
    HuWinMesSet(winId, 0x20018);
    lbl_1_bss_19FE[3] = winId = HuWinExCreate(16.0f, 72.0f, 192, 192, -1);
    HuWinDrawNoSet(winId, 64);
    HuWinMesSpeedSet(winId, 0);
    lbl_1_bss_19FE[4] = winId = HuWinExCreate(210.0f, 72.0f, 346, 208, -1);
    HuWinMesSpeedSet(winId, 0);
    lbl_1_bss_19FE[5] = winId = HuWinCreate(464.0f, 240.0f, 126, 48, 0);
    HuWinBGTPLvlSet(winId, 0.0f);
    HuWinMesSpeedSet(winId, 0);
    fn_1_2709C(winId, lbl_1_bss_19D4);
    lbl_1_bss_19FE[6] = winId = HuWinExCreate(210.0f, 280.0f, 346, 146, -1);
    HuWinMesSpeedSet(winId, 0);
    for (i = 0; i < 10; i++) {
        lbl_1_bss_19EA[i] = winId = HuWinCreate(0.0f, 0.0f, 406, 40, 0);
        HuWinBGTPLvlSet(winId, 0.0f);
        HuWinMesSpeedSet(winId, 0);
        lbl_1_bss_19D6[i] = winId = HuWinCreate(0.0f, 0.0f, 94, 40, 0);
        HuWinBGTPLvlSet(winId, 0.0f);
        HuWinMesSpeedSet(winId, 0);
    }
    MDL_ID(0) = MDL_ID(1) = -1;
    lbl_1_bss_1984 = HuPrcChildCreate(fn_1_26F0C, 1000, 0x1000, 0, HuPrcCurrentGet());
    fn_1_279F8(0, 0);
    Hu3DModelAttrSet(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrSet(lbl_1_bss_58C[2], 1);
    animP = HuSprAnimRead(HuDataSelHeapReadNum(0xE70002, 0x10000000, HEAP_MODEL));
    grpId = HuSprGrpCreate(5);
    lbl_1_bss_1988 = grpId;
    spr = HuSprCreate(animP, 100, 19);
    HuSprGrpMemberSet(grpId, 0, spr);
    HuSprPosSet(grpId, 0, 320.0f, 240.0f);
    HuSprScaleSet(grpId, 0, 1.0f, -1.0f);
    spr = HuSprCreate(animP, 100, 19);
    HuSprGrpMemberSet(grpId, 1, spr);
    HuSprPosSet(grpId, 1, 320.0f, 240.0f);
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xE70001, 0x10000000, HEAP_MODEL)), 100, 0);
    HuSprGrpMemberSet(grpId, 2, spr);
    HuSprPosSet(grpId, 2, 320.0f, 240.0f);
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBE0032, 0x10000000, HEAP_MODEL)), 20, 0);
    HuSprGrpMemberSet(grpId, 3, spr);
    HuSprPosSet(grpId, 3, 32.0f, 54.0f);
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBE0033, 0x10000000, HEAP_MODEL)), 20, 0);
    HuSprGrpMemberSet(grpId, 4, spr);
    HuSprPosSet(grpId, 4, 224.0f, 54.0f);
    HuSprGrpDrawNoSet(grpId, 0);
    Hu3DCameraPerspectiveSet(8, 5.0f, 20.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(8, -3.5555496f, 72.0f, 256.0f, 192.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(8, 22, 76, 204, 184);
    omCameraViewSetMulti(8, &lbl_1_data_2188);
    HuDataDirClose(0xBE0000);
}

static void fn_1_26DAC(void)
{
    s16 i;

    for (i = 0; i < 7; i++) {
        HuWinKill(lbl_1_bss_19FE[i]);
    }
    for (i = 0; i < 10; i++) {
        HuWinKill(lbl_1_bss_19EA[i]);
        HuWinKill(lbl_1_bss_19D6[i]);
    }
    HuPrcKill(lbl_1_bss_1984);
    Hu3DModelAttrReset(lbl_1_bss_58C[3], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_58C[2], 1);
    HuSprGrpKill(lbl_1_bss_1988);
    if (MDL_ID(0) != -1) {
        Hu3DModelKill(MDL_ID(0));
    }
    if (MDL_ID(1) != -1) {
        Hu3DModelKill(MDL_ID(1));
    }
}

static void fn_1_26F0C(void)
{
    s16 angle = 0;

    while (1) {
        if (MDL_ID(0) >= 0) {
            Hu3DModelRotSet(MDL_ID(0), 0.0f, angle, 0.0f);
            if (MDL_ID(1) >= 0) {
                Hu3DModelRotSet(MDL_ID(1), 0.0f, angle, 0.0f);
            }
            angle += 2;
            if (angle > 360) {
                angle -= 360;
            }
        }
        HuPrcVSleep();
    }
}

static void fn_1_27004(s16 cat)
{
    sprintf(lbl_1_bss_19C8, lbl_1_data_21B4, GwCommon.sdPoint[cat]);
    HuWinInsertMesSet(lbl_1_bss_19FE[1], (u32)lbl_1_bss_19C8, 0);
    HuWinMesSet(lbl_1_bss_19FE[1], lbl_1_data_21A4[cat]);
}

static void fn_1_2709C(s16 winId, s16 cat)
{
    s16 have;
    s16 i;

    i = have = 0;
    for (; i < lbl_1_data_4F4[cat]; i++) {
        if (GW_SDPART_FLAG(cat) & (1 << i)) {
            have++;
        }
    }
    sprintf(lbl_1_bss_19C2, lbl_1_data_21B9, have);
    sprintf(&lbl_1_bss_19C2[3], lbl_1_data_21B9, lbl_1_data_4F4[cat]);
    HuWinInsertMesSet(winId, (u32)lbl_1_bss_19C2, 0);
    HuWinInsertMesSet(winId, (u32)&lbl_1_bss_19C2[3], 1);
    HuWinMesSet(winId, 0x19002C);
    HuWinScaleSet(winId, 0.8f, 0.8f);
}

static void fn_1_271EC(s16 cat, s16 top)
{
    s16 state;
    s16 i;
    SdRoomPart *part;
    float row;

    part = lbl_1_data_4E0[cat];
    part += top;
    for (i = 0; i < 5; i++) {
        if (i + top > lbl_1_data_4F4[cat]) {
            HuWinHomeClear(lbl_1_bss_19EA[i]);
            HuWinHomeClear(lbl_1_bss_19D6[i]);
        } else {
            HuWinMesPalSet(lbl_1_bss_19EA[i], 7, 255, 255, 255);
            HuWinMesPalSet(lbl_1_bss_19D6[i], 7, 255, 255, 255);
            state = fn_1_414C(cat, top + i);
            if (state == 1) {
                HuWinMesSet(lbl_1_bss_19EA[i], 0x450007);
                HuWinHomeClear(lbl_1_bss_19D6[i]);
            } else {
                if (state == 2) {
                    HuWinMesPalSet(lbl_1_bss_19EA[i], 7, 0, 0, 0);
                    HuWinMesPalSet(lbl_1_bss_19D6[i], 7, 0, 0, 0);
                } else if (state == 3) {
                    HuWinMesPalSet(lbl_1_bss_19EA[i], 7, 192, 32, 32);
                    HuWinMesPalSet(lbl_1_bss_19D6[i], 7, 192, 32, 32);
                }
                HuWinMesSet(lbl_1_bss_19EA[i], part->dataNum[0]);
                sprintf(lbl_1_bss_1990[i], lbl_1_data_21B9, part->cost);
                HuWinMesSet(lbl_1_bss_19D6[i], (u32)lbl_1_bss_1990[i]);
            }
            part++;
        }
    }
    HuWinMesSet(lbl_1_bss_19FE[0], cat + 0x190027);
    if (top + 5 < lbl_1_data_4F4[cat]) {
        HuSprAttrReset(lbl_1_bss_1988, 1, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_1988, 1, 4);
    }
    if (top > 0) {
        HuSprAttrReset(lbl_1_bss_1988, 0, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_1988, 0, 4);
    }
    if (lbl_1_bss_1980 >= 0) {
        HuSprAttrReset(lbl_1_bss_1988, 2, 4);
    } else {
        HuSprAttrSet(lbl_1_bss_1988, 2, 4);
    }
    row = lbl_1_bss_1980 - top;
    HuSprPosSet(lbl_1_bss_1988, 2, lbl_1_bss_198E + 10, 8.0f + (32.0f + (lbl_1_bss_198C + (32.0f * row))));
    state = fn_1_414C(cat, lbl_1_bss_1980);
    if (state == 1) {
        HuWinHomeClear(lbl_1_bss_19FE[6]);
        return;
    }
    part = &lbl_1_data_4E0[cat][lbl_1_bss_1980];
    HuWinMesSet(lbl_1_bss_19FE[6], part->dataNum[1]);
}

static void fn_1_27730(float x, float y)
{
    s16 i;

    for (i = 0; i < 5; i++) {
        HuWinPosSet(lbl_1_bss_19EA[i], 16.0f + x, 16.0f + (y + (i << 5)));
        HuWinPosSet(lbl_1_bss_19D6[i], 288.0f + x, 16.0f + (y + (i << 5)));
    }
    HuWinPosSet(lbl_1_bss_19FE[4], x, y);
    HuWinPosSet(lbl_1_bss_19FE[5], 8.0f + (240.0f + x), 16.0f + (160.0f + y));
    HuSprPosSet(lbl_1_bss_1988, 0, 151.0f + x, 16.0f + y);
    HuSprPosSet(lbl_1_bss_1988, 1, 151.0f + x, 32.0f + (160.0f + y));
    HuSprPosSet(lbl_1_bss_1988, 2, 10.0f + x, 8.0f + (32.0f + (y + (lbl_1_bss_1980 << 5))));
    lbl_1_bss_198E = x;
    lbl_1_bss_198C = y;
}

static void fn_1_279F8(s16 cat, s16 no)
{
    s16 mdl;
    SdRoomPart *part;
    void *data;

    part = lbl_1_data_4E0[cat];
    part += no;
    omCameraViewSetMulti(8, &lbl_1_data_2188);
    if (MDL_ID(0) != -1) {
        Hu3DModelHookReset(MDL_ID(0));
        Hu3DModelKill(MDL_ID(0));
    }
    if (MDL_ID(1) != -1) {
        Hu3DModelKill(MDL_ID(1));
    }
    MDL_ID(0) = MDL_ID(1) = -1;
    if (fn_1_414C(cat, no) != 1) {
        if (HuARDirCheck(part->dataNum[2])) {
            data = HuAR_ARAMtoMRAMFileRead(part->dataNum[2], 0x10000000, HEAP_MODEL);
        } else {
            data = HuDataSelHeapReadNum(part->dataNum[2], 0x10000000, HEAP_MODEL);
        }
        mdl = Hu3DModelCreate(data);
        MDL_ID(0) = mdl;
        Hu3DModelCameraSet(mdl, 8);
        if (lbl_1_bss_19D4 == 2) {
            Hu3DModelScaleSet(mdl, 1.5f, 1.5f, 1.5f);
        }
        Hu3DModelAttrSet(mdl, 0x40000001);
        Hu3DModelAttrSet(mdl, 0x40000040);
        if (lbl_1_bss_19D4 == 2 && no == 10) {
            mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBE0011, 0x10000000, HEAP_MODEL));
            MDL_ID(1) = mdl;
            Hu3DModelCameraSet(mdl, 8);
            Hu3DModelPosSet(mdl, 0.0f, 75.0f, 0.0f);
            Hu3DModelScaleSet(mdl, 0.45f, 0.45f, 0.45f);
            Hu3DModelLayerSet(mdl, 0);
            Hu3DModelLayerSet(MDL_ID(0), 1);
        }
        if (lbl_1_bss_19D4 == 1 && no != 7 && no != 9) {
            Hu3DModelPosSet(MDL_ID(0), 0.0f, 50.0f, 0.0f);
            mdl = Hu3DModelLink(mdl);
            MDL_ID(1) = mdl;
            Hu3DModelCameraSet(mdl, 8);
            Hu3DModelScaleSet(mdl, -1.0f, 1.0f, 1.0f);
            Hu3DModelPosSet(mdl, 0.0f, 50.0f, 0.0f);
            Hu3DModelAttrSet(mdl, 0x800000);
            Hu3DModelAttrSet(mdl, 0x40000001);
            Hu3DModelAttrSet(mdl, 0x40000040);
        }
    }
}

static void fn_1_27D80(s16 cat, s16 no)
{
    GWSDCOMMON *sd;
    HUWIN *winP;
    SdRoomPart *part;
    s16 i;
    s16 winId;
    s16 have;
    s16 curCat;
    s16 choice;

    part = &lbl_1_data_4E0[cat][no];
    sd = &GwSdCommon;
    HuWinExOpen(lbl_1_bss_570);
    winP = &winData[lbl_1_bss_570];
    winP->choiceEndSe = -1;
    winP->padMask = 1;
    HuWinInsertMesSet(lbl_1_bss_570, part->dataNum[0], 0);
    HuWinMesSet(lbl_1_bss_570, 0x190008);
    HuWinMesWait(lbl_1_bss_570);
    choice = HuWinChoiceGet(lbl_1_bss_570, -1);
    if (choice == 0) {
        HuAudFXPlay(0x508);
        GwCommon.sdPoint[cat] -= part->cost;
        sprintf(lbl_1_bss_19C8, lbl_1_data_21B4, GwCommon.sdPoint[cat]);
        HuWinInsertMesSet(lbl_1_bss_19FE[1], (u32)lbl_1_bss_19C8, 0);
        HuWinMesSet(lbl_1_bss_19FE[1], lbl_1_data_21A4[cat]);
        fn_1_3E8C(cat, no);
        curCat = lbl_1_bss_19D4;
        winId = lbl_1_bss_19FE[5];
        i = have = 0;
        for (; i < lbl_1_data_4F4[curCat]; i++) {
            if (GwSdCommon.partFlag[curCat] & (1 << i)) {
                have++;
            }
        }
        sprintf(lbl_1_bss_19C2, lbl_1_data_21B9, have);
        sprintf(&lbl_1_bss_19C2[3], lbl_1_data_21B9, lbl_1_data_4F4[curCat]);
        HuWinInsertMesSet(winId, (u32)lbl_1_bss_19C2, 0);
        HuWinInsertMesSet(winId, (u32)&lbl_1_bss_19C2[3], 1);
        HuWinMesSet(winId, 0x19002C);
        HuWinScaleSet(winId, 0.8f, 0.8f);
        if (fn_1_414C(3, 11) == 1 && (sd->partFlag[0] & 0x7FF) == 0x7FF && (sd->partFlag[1] & 0x7FF) == 0x7FF
            && (sd->partFlag[2] & 0x7FF) == 0x7FF && (sd->partFlag[3] & 0x7FF) == 0x7FF) {
            sd->newPart3F = 1;
        }
        fn_1_3F00();
        fn_1_271EC(cat, lbl_1_bss_19D2);
        HuPrcSleep(20);
    } else if (choice == 1) {
        HuAudFXPlay(2);
    }
    winP->choiceEndSe = 2;
    HuWinExClose(lbl_1_bss_570);
}

static void fn_1_28104(void)
{
    char buf[5];
    s16 total;
    s16 i;

    i = total = 0;
    for (; i < 4; i++) {
        total += GwCommon.sdPoint[i];
    }
    if (total > GwSdCommon.prevPoint) {
        sprintf(buf, lbl_1_data_21BE, total - GwSdCommon.prevPoint);
        HuWinInsertMesSet(lbl_1_bss_570, (u32)buf, 0);
        HuWinMesSet(lbl_1_bss_570, 0x190003);
        HuAudFXPlay(0x2EF);
        HuWinMesWait(lbl_1_bss_570);
        GwSdCommon.prevPoint = total;
    }
    if (GwSdCommon.newPart1F || GwSdCommon.newPart2F || ((GwSdCommon.partFlag[3] & 0x1800) == 0 && GwSdCommon.newPart3F)) {
        HuWinMesSet(lbl_1_bss_570, 0x190004);
        HuAudFXPlay(0x2EF);
        HuWinMesWait(lbl_1_bss_570);
        GwSdCommon.newPart1F = GwSdCommon.newPart2F = GwSdCommon.newPart3F = 0;
    }
}

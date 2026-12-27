#include "REL/sdroomdll.h"
#include "game/audio.h"
#include "game/data.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hsfex.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"

#include "math.h"

// TODO(shared header): game/sprite.h
u16 HuSprAttrGet(s16 grpId, s16 memberNo);
// TODO(shared header): game/hu3d.h
void Hu3DLayerHookReset(s16 layerNo);

// mgModeWork as a byte array: [0..8) fighter ids, [8..16) round reached per fighter
#define MW ((u8 *)mgModeWork)

typedef struct SdTourPos_s {
    float x;
    float y;
} SdTourPos;

typedef struct SdTourSprPos_s {
    float x;
    float y;
    float scaleX;
} SdTourSprPos;

static void fn_1_1D1B4(void);
static void fn_1_1DFA8(void);
static void fn_1_1E090(s16 layerNo);
static void fn_1_1E0EC(void);
static void fn_1_1E154(void);
static void fn_1_1E2E0(void);
static s16 fn_1_1E51C(s16 *pair);
static s16 fn_1_1E6A8(void);
static void fn_1_1E880(s16 winner, s16 loser, s16 sprNo);
static void fn_1_1F21C(void);
static void fn_1_1F78C(s16 *arr, s16 num);
static s8 fn_1_1F82C(s16 charNo);
static void fn_1_1F960(s16 round);
static s16 fn_1_20038(s16 *pair);
static void fn_1_20300(void);
static void fn_1_20760(void);


static OMCAMERAVIEW lbl_1_data_1B60 = { { 0.0f, 100.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, 500.0f };
static SdTourSprPos lbl_1_data_1B7C[14] = {
    { -66.0f, -26.0f, 1.0f },
    { 65.0f, -26.0f, -1.0f },
    { -133.0f, -15.0f, 1.0f },
    { -138.0f, -15.0f, -1.0f },
    { 137.0f, -15.0f, 1.0f },
    { 132.0f, -15.0f, -1.0f },
    { -168.0f, 26.0f, 1.0f },
    { -237.0f, 26.0f, -1.0f },
    { -36.0f, 26.0f, 1.0f },
    { -101.0f, 26.0f, -1.0f },
    { 101.0f, 26.0f, 1.0f },
    { 35.0f, 26.0f, -1.0f },
    { 235.0f, 26.0f, 1.0f },
    { 169.0f, 26.0f, -1.0f },
};
static SdTourPos lbl_1_data_1C24[30] = {
    { 51.0f, 331.0f },
    { 119.0f, 331.0f },
    { 185.0f, 331.0f },
    { 253.0f, 331.0f },
    { 321.0f, 331.0f },
    { 389.0f, 331.0f },
    { 455.0f, 331.0f },
    { 523.0f, 331.0f },
    { 51.0f, 269.0f },
    { 119.0f, 269.0f },
    { 185.0f, 269.0f },
    { 253.0f, 269.0f },
    { 321.0f, 269.0f },
    { 389.0f, 269.0f },
    { 455.0f, 269.0f },
    { 523.0f, 269.0f },
    { 85.0f, 269.0f },
    { 219.0f, 269.0f },
    { 355.0f, 269.0f },
    { 489.0f, 269.0f },
    { 85.0f, 228.0f },
    { 219.0f, 228.0f },
    { 355.0f, 228.0f },
    { 489.0f, 228.0f },
    { 152.0f, 228.0f },
    { 422.0f, 228.0f },
    { 152.0f, 187.0f },
    { 422.0f, 187.0f },
    { 287.0f, 187.0f },
    { 287.0f, 172.0f },
};
static s16 lbl_1_data_1D14[12] = { 0xA, 0xB, 1, 0, 2, 4, 8, 3, 6, 5, 7, 9 };
// number of candidates in the three lists below, per difficulty
static s16 lbl_1_data_1D2C[3] = { 2, 4, 5 };
static s16 lbl_1_data_1D32[2] = { 0x20, 0x21 };
static s16 lbl_1_data_1D36[4] = { 0x22, 0x23, 0x24, 0x25 };
static s16 lbl_1_data_1D3E[5] = { 0x26, 0x27, 0x28, 0x29, 0x2A };
static s16 lbl_1_data_1D48[3] = { 3, 3, 5 };
static s16 lbl_1_data_1D4E[3] = { 0x22, 0x23, 0x24 };
static s16 lbl_1_data_1D54[3] = { 0x20, 0x21, 0x26 };
static s16 lbl_1_data_1D5A[5] = { 0x25, 0x27, 0x28, 0x29, 0x2A };
static s16 lbl_1_data_1D64[3] = { 2, 4, 5 };
static s16 lbl_1_data_1D6A[2] = { 0x23, 0x24 };
static s16 lbl_1_data_1D6E[4] = { 0x20, 0x21, 0x22, 0x26 };
static s16 lbl_1_data_1D76[5] = { 0x25, 0x27, 0x28, 0x29, 0x2A };
static OMCAMERAVIEW lbl_1_data_1D80 = { { 0.0f, 140.0f, -40.0f }, { -23.0f, -69.0f, 0.0f }, 6856.0f };
static char lbl_1_data_1D9C[6] = "dummy";
static char lbl_1_data_1DA2[7] = "%d:%d\n";
// used by the ending unit
s32 lbl_1_data_1DAC[12] = { 0x190060, 0x190061, 1, 0, 2, 4, 8, 3, 6, 5, 7, 9 };

static s16 lbl_1_bss_C00;
static s16 lbl_1_bss_C02;
static float lbl_1_bss_C04;
static ANIMDATA *lbl_1_bss_C08;
static void *lbl_1_bss_C0C;
static s32 lbl_1_bss_C10;
static HUPROCESS *lbl_1_bss_C14;
static HUPROCESS *lbl_1_bss_C18;
static HUPROCESS *lbl_1_bss_C1C;
static s16 lbl_1_bss_C20;
static s16 lbl_1_bss_C22[6];
static s16 lbl_1_bss_C2E[2];
static s16 lbl_1_bss_C32;

void fn_1_1C25C(void)
{
}

void fn_1_1C260(void)
{
    s16 pair[2];
    HuVec2f size;
    u32 msg;
    OMOVLHIS *his;
    s16 i;
    s16 w;
    s16 n;
    s16 win;
    s16 winnerSel;
    s16 pad;
    s16 r;
    HUWIN *wp;
    s16 lose;
    s16 choice;

    pad = GwSdBattle.padNo[0];
    lbl_1_bss_C10 = 0;
    omCameraViewSetMulti(4, &lbl_1_data_1B60);
    HuPrcVSleep();
    if (omovlevtno != 4) {
        for (i = 0; i < 8; i++) {
            (MW + 8)[i] = 0;
        }
        fn_1_1F21C();
        winnerSel = -1;
        lbl_1_bss_C1C = NULL;
        fn_1_1D1B4();
        fn_1_1E51C(pair);
        lbl_1_bss_C1C = HuPrcChildCreate(fn_1_1E154, 1000, 0x3000, 0, HuPrcCurrentGet());
        lbl_1_bss_C1C->property = (void *)((pair[0] << 8) | pair[1]);
    } else {
        winnerSel = GwSdBattle.winnerNo;
        fn_1_1E51C(pair);
        if (pair[0] == 0 && (MW + 8)[pair[0]] == 2 && (winnerSel == 0 || winnerSel == -1)) {
            fn_1_23280();
            winnerSel = GwSdBattle.winnerNo;
        }
        if (winnerSel == 0 && pair[0] == 0 && GwSdBattle.machine[1].charNo == 0x20) {
            if (GwSdCommon.extCharSelF == 0) {
                GwSdCommon.newPart1F = 1;
            }
            GwSdCommon.extCharSelF = 1;
        }
        lbl_1_bss_C1C = HuPrcChildCreate(fn_1_1E154, 1000, 0x3000, 0, HuPrcCurrentGet());
        lbl_1_bss_C1C->property = (void *)((pair[0] << 8) | pair[1]);
        fn_1_1D1B4();
        if ((MW + 8)[pair[0]] == 0) {
            HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0]].x, lbl_1_data_1C24[pair[0]].y - 24.0f);
            HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1]].x, lbl_1_data_1C24[pair[1]].y - 24.0f);
        } else if ((MW + 8)[pair[0]] == 1) {
            HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0] / 2 + 0x10].x, lbl_1_data_1C24[pair[0] / 2 + 0x10].y - 24.0f);
            HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1] / 2 + 0x10].x, lbl_1_data_1C24[pair[1] / 2 + 0x10].y - 24.0f);
        } else {
            HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0] / 4 + 0x18].x, lbl_1_data_1C24[pair[0] / 4 + 0x18].y - 24.0f);
            HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1] / 4 + 0x18].x, lbl_1_data_1C24[pair[1] / 4 + 0x18].y - 24.0f);
        }
    }
    HuAudSStreamPlay(0x25);
    WipeCreate(1, 0, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    while (1) {
        n = fn_1_1E51C(pair);
        if (winnerSel != -1) {
            win = pair[winnerSel];
            lose = pair[winnerSel ^ 1];
            (MW + 8)[win]++;
            n = fn_1_1E51C(pair);
            r = fn_1_1E6A8();
            if (r != -1) {
                fn_1_1E880(win, lose, r);
                if (n == -1) {
                    fn_1_1F960(win);
                    {
                        his = omOvlHisGet(0);
                        omOvlHisChg(0, his->ovl, 3, his->stat);
                    }
                    WipeCreate(2, 0, 0x3C);
                    HuAudSStreamAllFadeOut(1000);
                    while (WipeCheckEnd() != 0) {
                        HuPrcVSleep();
                    }
                    fn_1_1DFA8();
                    omOvlReturnEx(0, 1);
                    while (1) {
                        HuPrcVSleep();
                    }
                }
            }
            if (lbl_1_bss_C1C != 0) {
                lbl_1_bss_C1C->property = (void *)1;
            }
            lbl_1_bss_C1C = HuPrcChildCreate(fn_1_1E154, 1000, 0x3000, 0, HuPrcCurrentGet());
            lbl_1_bss_C1C->property = (void *)((pair[0] << 8) | pair[1]);
        }
        if (winnerSel != -1 || omovlevtno != 4) {
            for (i = 1; i <= 10; i++) {
                float ofs = 24.0 * sin(M_PI * (90.0 * ((double)i / 10.0)) / 180.0);
                if ((MW + 8)[pair[0]] == 0) {
                    HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0]].x, lbl_1_data_1C24[pair[0]].y - ofs);
                    HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1]].x, lbl_1_data_1C24[pair[1]].y - ofs);
                } else if ((MW + 8)[pair[0]] == 1) {
                    HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0] / 2 + 0x10].x, lbl_1_data_1C24[pair[0] / 2 + 0x10].y - ofs);
                    HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1] / 2 + 0x10].x, lbl_1_data_1C24[pair[1] / 2 + 0x10].y - ofs);
                } else {
                    HuSprPosSet(lbl_1_bss_C32, pair[0] + 0xF, lbl_1_data_1C24[pair[0] / 4 + 0x18].x, lbl_1_data_1C24[pair[0] / 4 + 0x18].y - ofs);
                    HuSprPosSet(lbl_1_bss_C32, pair[1] + 0xF, lbl_1_data_1C24[pair[1] / 4 + 0x18].x, lbl_1_data_1C24[pair[1] / 4 + 0x18].y - ofs);
                }
                HuPrcVSleep();
            }
        }
        if (pair[0] == 0) {
            msg = 0x1C000B;
        } else {
            msg = 0x1C000C;
        }
        HuWinMesSet(lbl_1_bss_C2E[1], msg);
        HuWinDispOn(lbl_1_bss_C2E[1]);
        while ((fn_1_4FD0(1 << pad) & 0x1000) == 0) {
            if ((fn_1_4FD0(1 << pad) & 0x100) != 0) {
                HuAudFXPlay(1);
                lbl_1_bss_C10 = 1;
                HuPrcVSleep();
                fn_1_20300();
                lbl_1_bss_C1C = HuPrcChildCreate(fn_1_1E154, 1000, 0x3000, 0, HuPrcCurrentGet());
                lbl_1_bss_C1C->property = (void *)((pair[0] << 8) | pair[1]);
                HuWinMesSet(lbl_1_bss_C2E[1], msg);
                lbl_1_bss_C10 = 0;
                HuPrcVSleep();
            }
            if ((fn_1_4FD0(1 << pad) & 0x200) != 0) {
                HuAudFXPlay(3);
                HuWinMesMaxSizeGet(1, &size, 0x19007C);
                w = HuWinExCreate(-10000.0f, 200.0f, size.x, size.y, -1);
                HuWinPriSet(w, 0xA);
                HuWinExOpen(w);
                HuWinMesSet(w, 0x19007C);
                HuWinMesWait(w);
                wp = &winData[w];
                wp->padMask = 1 << sdWorkInt[7];
                choice = HuWinChoiceGet(w, -1);
                if (choice == 0) {
                    WipeCreate(2, 0, 0x3C);
                    HuAudSStreamAllFadeOut(1000);
                    while (WipeCheckEnd() != 0) {
                        HuPrcVSleep();
                    }
                    {
                        his = omOvlHisGet(0);
                        omOvlHisChg(0, his->ovl, 3, his->stat);
                    }
                    fn_1_1DFA8();
                    omOvlReturnEx(0, 1);
                    while (1) {
                        HuPrcVSleep();
                    }
                }
                HuWinExClose(w);
                HuWinExKill(w);
            }
            HuPrcVSleep();
        }
        {
            if (pair[0] != 0) {
                winnerSel = fn_1_20038(pair);
                continue;
            }
            WipeCreate(2, 0, 0x3C);
            HuAudSStreamAllFadeOut(1000);
            while (WipeCheckEnd() != 0) {
                HuPrcVSleep();
            }
            lbl_1_bss_C10 = 1;
            HuPrcSleep(2);
            fn_1_1DFA8();
            if (pair[0] == 0) {
                GwPlayerConf[0].type = 0;
                GwSdBattle.stageType1 = -1;
                GwSdBattle.machine[0] = GwSdCommon.machine[sdWorkInt[7]];
            } else {
                GwPlayerConf[0].type = 1;
                GwSdBattle.stageType1 = (s8)fn_1_1F82C(MW[pair[0]]);
                GwPlayerConf[0].dif = 1;
                GwSdBattle.machine[0].charNo = MW[pair[0]];
            }
            GwPlayerConf[1].type = 1;
            GwSdBattle.stageType2 = (s8)fn_1_1F82C(MW[pair[1]]);
            GwPlayerConf[1].dif = 1;
            GwSdBattle.machine[1].charNo = MW[pair[1]];
            if ((MW + 8)[pair[0]] == 2) {
                fn_1_20870(pair);
            }
            fn_1_4238(4);
            while (1) {
                HuPrcVSleep();
            }
        }
    }
}

static void fn_1_1D1B4(void)
{
    s16 pair[2];
    Vec pos2d;
    Vec pos3d;
    HU3DMODEL *model;
    HUSPRGRPID grp;
    ANIMDATA *anim;
    s16 i;
    s16 spr;
    s16 win;
    s16 mdl;
    s16 idx;

    win = HuWinCreate(-10000.0f, 32.0f, 0x240, 0x2A, 0);
    lbl_1_bss_C2E[0] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSpeedSet(win, 0);
    HuWinAttrSet(win, 0x800);
    HuWinInsertMesSet(win, sdWorkInt[3] + 0x190035, 1);
    HuWinInsertMesSet(win, sdWorkInt[6] + 0x190038, 2);
    HuWinMesSet(win, 0x190034);
    win = HuWinCreate(-10000.0f, 406.0f, 0x240, 0x2A, 0);
    lbl_1_bss_C2E[1] = win;
    HuWinBGTPLvlSet(win, 0.0f);
    HuWinMesSpeedSet(win, 0);
    HuWinAttrSet(win, 0x800);
    HuWinMesSet(win, 0x1C000B);
    HuWinDispOff(win);
    grp = HuSprGrpCreate(0x19);
    lbl_1_bss_C32 = grp;
    spr = HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0xBD0017, 0x10000000, HEAP_MODEL)), 0x14, 0);
    HuSprGrpMemberSet(grp, 0, spr);
    HuSprPosSet(grp, 0, 288.0f, 240.0f);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD0018, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 2; i++) {
        spr = HuSprCreate(anim, 0x14, 0);
        HuSprGrpMemberSet(grp, i + 1, spr);
        HuSprPosSet(grp, i + 1, 288.0f + lbl_1_data_1B7C[i].x, 240.0f + lbl_1_data_1B7C[i].y);
        HuSprScaleSet(grp, i + 1, lbl_1_data_1B7C[i].scaleX, 1.0f);
        HuSprAttrSet(grp, i + 1, 0x84);
        HuSprColorSet(grp, i + 1, 0xFF, 0xC, 0x20);
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD0019, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 4; i++) {
        spr = HuSprCreate(anim, 0x14, 0);
        HuSprGrpMemberSet(grp, i + 3, spr);
        HuSprPosSet(grp, i + 3, 288.0f + lbl_1_data_1B7C[i + 2].x, 240.0f + lbl_1_data_1B7C[i + 2].y);
        HuSprScaleSet(grp, i + 3, lbl_1_data_1B7C[i + 2].scaleX, 1.0f);
        HuSprAttrSet(grp, i + 3, 0x84);
        HuSprColorSet(grp, i + 3, 0xFF, 0xC, 0x20);
    }
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD001A, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 8; i++) {
        spr = HuSprCreate(anim, 0x14, 0);
        HuSprGrpMemberSet(grp, i + 7, spr);
        HuSprPosSet(grp, i + 7, 288.0f + lbl_1_data_1B7C[i + 6].x, 240.0f + lbl_1_data_1B7C[i + 6].y);
        HuSprScaleSet(grp, i + 7, lbl_1_data_1B7C[i + 6].scaleX, 1.0f);
        HuSprAttrSet(grp, i + 7, 0x84);
        HuSprColorSet(grp, i + 7, 0xFF, 0xC, 0x20);
    }
    fn_1_1E6A8();
    fn_1_1E51C(pair);
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0xBD001B, 0x10000000, HEAP_MODEL));
    for (i = 0; i < 8; i++) {
        spr = HuSprCreate(anim, 0x14, 0);
        HuSprGrpMemberSet(grp, i + 0xF, spr);
        if ((MW + 8)[i] == 0) {
            HuSprPosSet(grp, i + 0xF, lbl_1_data_1C24[i].x, lbl_1_data_1C24[i].y);
        } else if ((MW + 8)[i] == 1) {
            HuSprPosSet(grp, i + 0xF, lbl_1_data_1C24[i / 2 + 0x10].x, lbl_1_data_1C24[i / 2 + 0x10].y);
        } else {
            HuSprPosSet(grp, i + 0xF, lbl_1_data_1C24[i / 4 + 0x18].x, lbl_1_data_1C24[i / 4 + 0x18].y);
        }
        HuSprAttrSet(grp, i + 0xF, 8);
        if (i == 0) {
            HuSprBankSet(grp, i + 0xF, MW[i]);
        } else {
            idx = MW[i] - 0x20;
            HuSprBankSet(grp, i + 0xF, lbl_1_data_1D14[idx]);
        }
    }
    lbl_1_bss_C20 = Hu3DModelCreate(HuDataSelHeapReadNum(sdWorkInt[3] * 3 + 0xBD0000 + sdWorkInt[6] + 0xA, 0x10000000, HEAP_MODEL));
    Hu3DModelReflectTypeSet(lbl_1_bss_C20, 2);
    Hu3DModelCameraSet(lbl_1_bss_C20, 4);
    pos2d.x = lbl_1_data_1C24[0x1D].x;
    pos2d.y = lbl_1_data_1C24[0x1D].y - 48.0f;
    pos2d.z = 700.0f;
    Hu3D2Dto3D(&pos2d, 4, &pos3d);
    Hu3DModelPosSetV(lbl_1_bss_C20, &pos3d);
    model = &Hu3DData[lbl_1_bss_C20];
    PSMTXTrans(model->mtx, 0.0f, -50.0f, 0.0f);
    mtxRotCat(model->mtx, -5.0f, 0.0f, 5.0f);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0000, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[0] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0001, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[1] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0002, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[2] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000002);
    Hu3DModelCameraSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0003, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[3] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0005, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[4] = mdl;
    Hu3DModelAttrSet(mdl, 0x4000);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelCameraSet(mdl, 1);
    mdl = Hu3DModelCreate(HuDataSelHeapReadNum(0xBD0015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_C22[5] = mdl;
    Hu3DModelAttrSet(mdl, 1);
    Hu3DModelCameraSet(mdl, 4);
    lbl_1_bss_C0C = HuMemDirectMallocNum(HEAP_HEAP, GXGetTexBufferSize(0x1E0, 0x168, 5, 0, 0), 0x10000000);
    Hu3DLayerHookSet(2, fn_1_1E090);
    anim = HuSprAnimMake(0x1E0, 0x168, 2);
    lbl_1_bss_C08 = anim;
    anim->bmp->data = lbl_1_bss_C0C;
    HuSprExecLayerCameraSet(0x4A, 1, 0xA);
    spr = HuSprCreate(lbl_1_bss_C08, 0x14, 0);
    HuSprGrpMemberSet(grp, 0x17, spr);
    HuSprAttrSet(grp, 0x17, 8);
    HuSprPosSet(grp, 0x17, 288.0f, 240.0f);
    HuSprScaleSet(grp, 0x17, 1.2f, 1.3333334f);
    HuSprColorSet(grp, 0x17, 0x60, 0x60, 0x60);
    HuSprDrawNoSet(grp, 0x17, 0x4A);
    spr = HuSprCreate(lbl_1_bss_C08, 0x13, 0);
    HuSprGrpMemberSet(grp, 0x18, spr);
    HuSprAttrSet(grp, 0x18, 8);
    HuSprPosSet(grp, 0x18, 216.0f, 180.0f);
    HuSprScaleSet(grp, 0x18, 0.927f, 1.03f);
    HuSprExecLayerCameraSet(0x4B, 1, 8);
    HuSprDrawNoSet(grp, 0x18, 0x4B);
    HuSprTPLvlSet(grp, 0x18, 0.7f);
    Hu3DAnimCreate(anim, lbl_1_bss_C22[0], lbl_1_data_1D9C);
    Hu3DCameraPerspectiveSet(1, 40.0f, 30.0f, 15000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 480.0f, 360.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x1E0, 0x168);
    omCameraViewSetMulti(1, &lbl_1_data_1D80);
    lbl_1_bss_C14 = HuPrcChildCreate(fn_1_1E2E0, 1000, 0x3000, 0, HuPrcCurrentGet());
    lbl_1_bss_C18 = HuPrcChildCreate(fn_1_1E0EC, 1000, 0x3000, 0, HuPrcCurrentGet());
}

static void fn_1_1DFA8(void)
{
    s16 i;

    HuSprGrpKill(lbl_1_bss_C32);
    HuWinKill(lbl_1_bss_C2E[0]);
    HuWinKill(lbl_1_bss_C2E[1]);
    Hu3DModelKill(lbl_1_bss_C20);
    HuPrcKill(lbl_1_bss_C18);
    for (i = 0; i < 6; i++) {
        Hu3DModelKill(lbl_1_bss_C22[i]);
    }
    HuSprAnimKill(lbl_1_bss_C08);
    HuMemDirectFree(lbl_1_bss_C0C);
    HuPrcKill(lbl_1_bss_C14);
    Hu3DLayerHookReset(2);
    Hu3DLayerHookReset(0xA);
}

static void fn_1_1E090(s16 layerNo)
{
    if (Hu3DCameraNo == 0) {
        Hu3DFbCopyExec(0, 0, 0x1E0, 0x168, GX_TF_RGB5A3, 0, lbl_1_bss_C0C);
        Hu3DZClear();
    }
}

static void fn_1_1E0EC(void)
{
    float rot = 0.0f;

    while (1) {
        Hu3DModelRotSet(lbl_1_bss_C20, 0.0f, rot, 0.0f);
        rot += 1.0;
        HuPrcVSleep();
    }
}

static void fn_1_1E154(void)
{
    u16 pair[2];
    HUPROCESS *proc;
    float scale;
    u16 prop;
    u16 angle;

    proc = HuPrcCurrentGet();
    scale = 1.0f;
    prop = (s32)proc->property;
    pair[0] = prop >> 8;
    pair[1] = prop & 0xFF;
    angle = 0;
    proc->property = NULL;
    while (1) {
        if (lbl_1_bss_C10 != 0) {
            break;
        }
        scale = 0.9 + 0.1 * cos(M_PI * (double)angle / 180.0);
        HuSprScaleSet(lbl_1_bss_C32, pair[0] + 0xF, scale, scale);
        HuSprScaleSet(lbl_1_bss_C32, pair[1] + 0xF, scale, scale);
        if (angle + 2 >= 0x168 && proc->property != 0) {
            break;
        }
        angle += 2;
        if (angle > 0x168) {
            angle -= 0x168;
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
    HuPrcVSleep();
}

static void fn_1_1E2E0(void)
{
    float baseX;
    float baseY;
    float zoom;
    float angX;
    float angY;
    float angZ;

    baseX = lbl_1_data_1D80.rot.x;
    baseY = lbl_1_data_1D80.rot.y;
    zoom = lbl_1_data_1D80.zoom;
    angX = frandmod(0x168);
    angY = frandmod(0x168);
    angZ = frandmod(0x168);
    while (1) {
        CRotM[0].x = baseX + 10.0 * sin(M_PI * angX / 180.0);
        CRotM[0].y = baseY + angY;
        CZoomM[0] = 0.7 * zoom + 0.3 * (zoom * sin(M_PI * angZ / 180.0));
        angX += 0.1;
        if (angX > 360.0f) {
            angX -= 360.0f;
        }
        angY += 0.05;
        if (angY > 360.0f) {
            angY -= 360.0f;
        }
        angZ += 0.1;
        if (angZ > 360.0f) {
            angZ -= 360.0f;
        }
        HuPrcVSleep();
    }
}

static s16 fn_1_1E51C(s16 *pair)
{
    s16 i;
    s16 j;
    s16 cnt;

    for (i = 0; i < 8; i += 2) {
        if ((MW + 8)[i] == 0 && MW[9 + i] == 0) {
            pair[0] = i;
            pair[1] = i + 1;
            break;
        }
    }
    if (i != 8) {
        return 0;
    }
    for (i = 0; i < 8; i += 4) {
        cnt = j = 0;
        for (; j < 4; j++) {
            if ((MW + 8)[i + j] == 1) {
                pair[cnt] = i + j;
                cnt++;
            }
        }
        if (cnt >= 2) {
            break;
        }
    }
    if (i != 8) {
        return 1;
    }
    i = cnt = 0;
    for (; i < 8; i++) {
        if ((MW + 8)[i] == 2) {
            pair[cnt] = i;
            cnt++;
        }
    }
    if (cnt == 2) {
        return 2;
    }
    return -1;
}

static s16 fn_1_1E6A8(void)
{
    s16 ret = -1;
    s16 i;

    for (i = 0; i < 8; i++) {
        if ((MW + 8)[i] != 0) {
            if ((HuSprAttrGet(lbl_1_bss_C32, i + 7) & 4) != 0) {
                ret = i + 7;
            }
            HuSprAttrReset(lbl_1_bss_C32, i + 7, 4);
        }
        if ((MW + 8)[i] > 1) {
            if ((HuSprAttrGet(lbl_1_bss_C32, i / 2 + 3) & 4) != 0) {
                ret = i / 2 + 3;
            }
            HuSprAttrReset(lbl_1_bss_C32, i / 2 + 3, 4);
        }
        if ((MW + 8)[i] > 2) {
            if ((HuSprAttrGet(lbl_1_bss_C32, i / 4 + 1) & 4) != 0) {
                ret = i / 4 + 1;
            }
            HuSprAttrReset(lbl_1_bss_C32, i / 4 + 1, 4);
        }
    }
    return ret;
}

static void fn_1_1E880(s16 winner, s16 loser, s16 sprNo)
{
    s16 i;
    s32 se;
    s16 round;
    float x0;
    float y0;
    float t;

    HuAudFXPlay(0x51A);
    for (i = 1; i <= 20; i++) {
        t = sin(M_PI * (90.0 * ((double)i / 20.0)) / 180.0);
        HuSprTPLvlSet(lbl_1_bss_C32, sprNo, t);
        HuPrcVSleep();
    }
    for (i = 1; i <= 15; i++) {
        t = 24.0 * (1.0 - (double)i / 15.0);
        if ((MW + 8)[loser] == 0) {
            HuSprPosSet(lbl_1_bss_C32, loser + 0xF, lbl_1_data_1C24[loser].x, lbl_1_data_1C24[loser].y - t);
        } else if ((MW + 8)[loser] == 1) {
            HuSprPosSet(lbl_1_bss_C32, loser + 0xF, lbl_1_data_1C24[loser / 2 + 0x10].x, lbl_1_data_1C24[loser / 2 + 0x10].y - t);
        } else {
            HuSprPosSet(lbl_1_bss_C32, loser + 0xF, lbl_1_data_1C24[loser / 4 + 0x18].x, lbl_1_data_1C24[loser / 4 + 0x18].y - t);
        }
        HuPrcVSleep();
    }
    se = HuAudFXPlay(0x51B);
    round = (MW + 8)[winner] - 1;
    for (i = 1; i <= 15; i++) {
        t = (double)i / 15.0;
        if (round == 0) {
            x0 = lbl_1_data_1C24[winner].x;
            x0 += t * (lbl_1_data_1C24[winner + 8].x - x0);
            y0 = lbl_1_data_1C24[winner].y - 16.0f;
            y0 += t * (lbl_1_data_1C24[winner + 8].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        } else if (round == 1) {
            x0 = lbl_1_data_1C24[winner / 2 + 0x10].x;
            x0 += t * (lbl_1_data_1C24[winner / 2 + 0x14].x - x0);
            y0 = lbl_1_data_1C24[winner / 2 + 0x10].y - 16.0f;
            y0 += t * (lbl_1_data_1C24[winner / 2 + 0x14].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        } else {
            x0 = lbl_1_data_1C24[winner / 4 + 0x18].x;
            x0 += t * (lbl_1_data_1C24[winner / 4 + 0x1A].x - x0);
            y0 = lbl_1_data_1C24[winner / 4 + 0x18].y - 16.0f;
            y0 += t * (lbl_1_data_1C24[winner / 4 + 0x1A].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        }
        HuPrcVSleep();
    }
    for (i = 1; i <= 15; i++) {
        t = (double)i / 15.0;
        if (round == 0) {
            x0 = lbl_1_data_1C24[winner + 8].x;
            x0 += t * (lbl_1_data_1C24[winner / 2 + 0x10].x - x0);
            y0 = lbl_1_data_1C24[winner + 8].y;
            y0 += t * (lbl_1_data_1C24[winner / 2 + 0x10].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        } else if (round == 1) {
            x0 = lbl_1_data_1C24[winner / 2 + 0x14].x;
            x0 += t * (lbl_1_data_1C24[winner / 4 + 0x18].x - x0);
            y0 = lbl_1_data_1C24[winner / 2 + 0x14].y;
            y0 += t * (lbl_1_data_1C24[winner / 4 + 0x18].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        } else {
            x0 = lbl_1_data_1C24[winner / 4 + 0x1A].x;
            x0 += t * (lbl_1_data_1C24[0x1C].x - x0);
            y0 = lbl_1_data_1C24[winner / 4 + 0x1A].y;
            y0 += t * (lbl_1_data_1C24[0x1C].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
        }
        HuPrcVSleep();
    }
    if (round == 2) {
        for (i = 1; i <= 5; i++) {
            t = (double)i / 5.0;
            x0 = lbl_1_data_1C24[winner / 4 + 0x1C].x;
            x0 += t * (lbl_1_data_1C24[0x1D].x - x0);
            y0 = lbl_1_data_1C24[winner / 4 + 0x1C].y;
            y0 += t * (lbl_1_data_1C24[0x1D].y - y0);
            HuSprPosSet(lbl_1_bss_C32, winner + 0xF, x0, y0);
            HuPrcVSleep();
        }
    }
    HuAudFXStop(se);
}

static void fn_1_1F21C(void)
{
    s16 *list2;
    s16 *list4;
    s16 *list5;
    s16 *cnt;
    s16 buf[6];
    s16 i;
    s16 j;
    s16 myChar;

    myChar = MW[0] = GwSdCommon.machine[sdWorkInt[7]].charNo;
    for (i = 1; i < 8; i++) {
        MW[i] = 0x2B;
    }
    if (sdWorkInt[3] == 0) {
        list2 = lbl_1_data_1D32;
        list4 = lbl_1_data_1D36;
        list5 = lbl_1_data_1D3E;
        cnt = lbl_1_data_1D2C;
    } else if (sdWorkInt[3] == 1) {
        list2 = lbl_1_data_1D4E;
        list4 = lbl_1_data_1D54;
        list5 = lbl_1_data_1D5A;
        cnt = lbl_1_data_1D48;
    } else {
        list2 = lbl_1_data_1D6A;
        list4 = lbl_1_data_1D6E;
        list5 = lbl_1_data_1D76;
        cnt = lbl_1_data_1D64;
    }
    for (i = 0; i < cnt[0]; i++) {
        if (myChar == lbl_1_data_1D14[list2[i] - 0x20]) {
            for (j = i; j < cnt[0]; j++) {
                list2[j] = list2[j + 1];
            }
            cnt[0]--;
            break;
        }
    }
    for (i = 0; i < cnt[1]; i++) {
        if (myChar == lbl_1_data_1D14[list4[i] - 0x20]) {
            for (j = i; j < cnt[1]; j++) {
                list4[j] = list4[j + 1];
            }
            cnt[1]--;
            break;
        }
    }
    for (i = 0; i < cnt[2]; i++) {
        if (myChar == lbl_1_data_1D14[list5[i] - 0x20]) {
            for (j = i; j < cnt[2]; j++) {
                list5[j] = list5[j + 1];
            }
            cnt[2]--;
            break;
        }
    }
    if (sdWorkInt[6] == 0) {
        fn_1_1F78C(list5, cnt[2]);
        MW[frandmod(2) + 4] = list5[0];
        MW[frandmod(2) + 6] = list5[1];
    } else if (sdWorkInt[6] == 1) {
        fn_1_1F78C(list4, cnt[1]);
        fn_1_1F78C(list5, cnt[2]);
        if (list4[0] == 0x20 && GwSdCommon.extCharSelF == 0) {
            buf[0] = list4[1];
        } else {
            buf[0] = list4[0];
        }
        buf[1] = list5[0];
        buf[2] = list5[1];
        fn_1_1F78C(buf, 3);
        MW[frandmod(2) + 2] = buf[0];
        MW[frandmod(2) + 4] = buf[1];
        MW[frandmod(2) + 6] = buf[2];
    } else {
        s16 v;
        fn_1_1F78C(list2, cnt[0]);
        fn_1_1F78C(list4, cnt[1]);
        fn_1_1F78C(list5, cnt[2]);
        MW[1] = list5[0];
        buf[0] = list2[0];
        buf[1] = list4[0];
        buf[2] = list4[1];
        if (cnt[0] >= 2 && cnt[1] >= 3) {
            if (frandmod(2) == 0) {
                v = list2[1];
            } else {
                v = list4[2];
            }
            buf[3] = v;
        } else if (cnt[0] >= 2) {
            buf[3] = list2[1];
        } else {
            buf[3] = list4[2];
        }
        buf[4] = list5[1];
        buf[5] = list5[2];
        fn_1_1F78C(buf, 6);
        for (i = 0; i < 6; i++) {
            MW[2 + i] = buf[i];
        }
    }
    for (i = 0; i < 8; i++) {
        OSReport(lbl_1_data_1DA2, i, MW[i]);
    }
}

static void fn_1_1F78C(s16 *arr, s16 num)
{
    s16 i;
    s16 a;
    s16 b;
    s16 tmp;

    if (num != 1) {
        for (i = 0; i < 100; i++) {
            a = frandmod(num);
            b = frandmod(num);
            tmp = arr[a];
            arr[a] = arr[b];
            arr[b] = tmp;
        }
    }
}

static s8 fn_1_1F82C(s16 charNo)
{
    s16 *list2;
    s16 *list4;
    s16 *cnt;
    s16 i;

    if (charNo == 0x2B) {
        return 0;
    }
    if (sdWorkInt[3] == 0) {
        list2 = lbl_1_data_1D32;
        list4 = lbl_1_data_1D36;
        cnt = lbl_1_data_1D2C;
    } else if (sdWorkInt[3] == 1) {
        list2 = lbl_1_data_1D4E;
        list4 = lbl_1_data_1D54;
        cnt = lbl_1_data_1D48;
    } else {
        list2 = lbl_1_data_1D6A;
        list4 = lbl_1_data_1D6E;
        cnt = lbl_1_data_1D64;
    }
    for (i = 0; i < cnt[0]; i++) {
        if (charNo == list2[i]) {
            return 3;
        }
    }
    for (i = 0; i < cnt[1]; i++) {
        if (charNo == list4[i]) {
            return 2;
        }
    }
    return 1;
}

static void fn_1_1F960(s16 round)
{
    HU3DMODEL *model;
    s16 i;
    s16 pad;
    s32 allClear;
    float s;
    GWSDCOMMON *sd;

    model = &Hu3DData[lbl_1_bss_C20];
    pad = GwSdBattle.padNo[0];
    sd = &GwSdCommon;
    Hu3DModelAttrReset(lbl_1_bss_C22[5], 1);
    Hu3DModelPosSet(lbl_1_bss_C22[5], model->pos.x, model->pos.y, model->pos.z - 50.0f);
    if (lbl_1_bss_C1C != 0) {
        lbl_1_bss_C1C->property = (void *)1;
    }
    HuAudFXPlay(0x51E);
    for (i = 1; i <= 10; i++) {
        s = 4.0 * sin(M_PI * (90.0 * ((double)i / 10.0)) / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_C22[5], s, s, s);
        HuPrcVSleep();
    }
    for (i = 1; i <= 5; i++) {
        s = 2.0 + 2.0 * cos(M_PI * (90.0 * ((double)i / 5.0)) / 180.0);
        Hu3DModelScaleSet(lbl_1_bss_C22[5], s, s, s);
        HuPrcVSleep();
    }
    if (round == 0) {
        if (sd->battleEasyWinF != 0 && sd->battleNormalWinF != 0 && sd->battleHardWinF != 0
            && sd->flagEasyWinF != 0 && sd->flagNormalWinF != 0 && sd->flagHardWinF != 0
            && sd->rabbitEasyWinF != 0 && sd->rabbitNormalWinF != 0 && sd->rabbitHardWinF != 0) {
            allClear = 1;
        } else {
            allClear = 0;
        }
        if (sdWorkInt[3] == 0 && sdWorkInt[6] == 0) {
            sd->battleEasyWinF = 1;
        }
        if (sdWorkInt[3] == 0 && sdWorkInt[6] == 1) {
            sd->battleNormalWinF = 1;
        }
        if (sdWorkInt[3] == 0 && sdWorkInt[6] == 2) {
            sd->battleHardWinF = 1;
        }
        if (sdWorkInt[3] == 1 && sdWorkInt[6] == 0) {
            sd->flagEasyWinF = 1;
        }
        if (sdWorkInt[3] == 1 && sdWorkInt[6] == 1) {
            sd->flagNormalWinF = 1;
        }
        if (sdWorkInt[3] == 1 && sdWorkInt[6] == 2) {
            sd->flagHardWinF = 1;
        }
        if (sdWorkInt[3] == 2 && sdWorkInt[6] == 0) {
            sd->rabbitEasyWinF = 1;
        }
        if (sdWorkInt[3] == 2 && sdWorkInt[6] == 1) {
            sd->rabbitNormalWinF = 1;
        }
        if (sdWorkInt[3] == 2 && sdWorkInt[6] == 2) {
            sd->rabbitHardWinF = 1;
        }
        if (sd->battleHardWinF != 0) {
            GwCommon.unkSdFlag = 1;
        }
        if (sd->flagHardWinF != 0) {
            GwCommon.unkSdFlag2 = 1;
        }
        if (sd->battleEasyWinF != 0 && sd->battleNormalWinF != 0 && sd->battleHardWinF != 0
            && sd->flagEasyWinF != 0 && sd->flagNormalWinF != 0 && sd->flagHardWinF != 0
            && sd->rabbitEasyWinF != 0 && sd->rabbitNormalWinF != 0 && sd->rabbitHardWinF != 0
            && allClear == 0) {
            sd->newPart2F = 1;
        }
    }
    HuWinMesSet(lbl_1_bss_C2E[1], 0x2000B);
    HuWinDispOn(lbl_1_bss_C2E[1]);
    GwSdCommon.picNo++;
    if (GwSdCommon.picNo > 999) {
        GwSdCommon.picNo = 0;
    }
    while ((fn_1_4FD0(1 << pad) & 0x200) == 0) {
        HuPrcVSleep();
    }
}

static s16 fn_1_20038(s16 *pair)
{
    s16 lvl;
    s16 i;
    s16 *list4;
    s16 *cnt;
    s16 lv[2];
    s16 *list2;
    s16 j;
    s16 ch;
    s16 diff;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 r4;
    s32 r5;
    s32 r6;

    for (i = 0; i < 2; i++) {
        ch = MW[pair[i]];
        if (ch == 0x2B) {
            lvl = 0;
        } else {
            if (sdWorkInt[3] == 0) {
                list2 = lbl_1_data_1D32;
                list4 = lbl_1_data_1D36;
                cnt = lbl_1_data_1D2C;
            } else if (sdWorkInt[3] == 1) {
                list2 = lbl_1_data_1D4E;
                list4 = lbl_1_data_1D54;
                cnt = lbl_1_data_1D48;
            } else {
                list2 = lbl_1_data_1D6A;
                list4 = lbl_1_data_1D6E;
                cnt = lbl_1_data_1D64;
            }
            for (j = 0; j < cnt[0]; j++) {
                if (ch == list2[j]) {
                    lvl = 3;
                    goto found;
                }
            }
            for (j = 0; j < cnt[1]; j++) {
                if (ch == list4[j]) {
                    lvl = 2;
                    goto found;
                }
            }
            lvl = 1;
        }
    found:
        lv[i] = lvl;
    }
    diff = lv[0] - lv[1];
    if (diff == 0) {
        return frandmod(2);
    }
    if (diff == 1) {
        if (frandmod(10) < 7) {
            r1 = 0;
        } else {
            r1 = 1;
        }
        return r1;
    }
    if (diff == 2) {
        if (frandmod(10) < 9) {
            r2 = 0;
        } else {
            r2 = 1;
        }
        return r2;
    }
    if (diff == 3) {
        if (frandmod(100) < 95) {
            r3 = 0;
        } else {
            r3 = 1;
        }
        return r3;
    }
    if (diff == -1) {
        if (frandmod(10) < 7) {
            r4 = 1;
        } else {
            r4 = 0;
        }
        return r4;
    }
    if (diff == -2) {
        if (frandmod(10) < 9) {
            r5 = 1;
        } else {
            r5 = 0;
        }
        return r5;
    }
    if (diff == -3) {
        if (frandmod(100) < 95) {
            r6 = 1;
        } else {
            r6 = 0;
        }
        return r6;
    }
    return -1;
}

static void fn_1_20300(void)
{
    HUPROCESS *proc;
    float s;
    s16 dir;
    s16 i;
    s16 win;
    s16 pad;

    pad = GwSdBattle.padNo[0];
    lbl_1_bss_C02 = 1;
    for (i = 0; i < 8; i++) {
        HuSprScaleSet(lbl_1_bss_C32, i + 0xF, 0.8f, 0.8f);
    }
    lbl_1_bss_C04 = 1.0f;
    proc = HuPrcChildCreate(fn_1_20760, 0x5DC, 0x2000, 0, HuPrcCurrentGet());
    lbl_1_bss_C00 = 0;
    HuWinMesSet(lbl_1_bss_C2E[1], 0x20004);
    while (1) {
        dir = 0;
        if ((fn_1_507C(1 << pad) & 1) != 0 && lbl_1_bss_C02 > 1) {
            dir = -1;
        } else if ((fn_1_507C(1 << pad) & 2) != 0 && lbl_1_bss_C02 < 7) {
            dir = 1;
        }
        if (dir != 0) {
            HuAudFXPlay(0);
            lbl_1_bss_C00 = 1;
            for (i = 1; i <= 10; i++) {
                s = 0.8 + (lbl_1_bss_C04 - 0.8) * (1.0 - (double)i / 10.0);
                HuSprScaleSet(lbl_1_bss_C32, lbl_1_bss_C02 + 0xF, s, s);
                s = 0.8 + 0.2 * ((double)i / 10.0);
                HuSprScaleSet(lbl_1_bss_C32, lbl_1_bss_C02 + dir + 0xF, s, s);
                HuPrcVSleep();
            }
            lbl_1_bss_C02 += dir;
            lbl_1_bss_C00 = 0;
        } else if ((fn_1_4FD0(1 << pad) & 0x100) != 0) {
            HuAudFXPlay(1);
            win = HuWinCreate(-10000.0f, 320.0f, 0x200, 0x5E, 0);
            HuWinMesSpeedSet(win, 0);
            HuWinPriSet(win, 0xA);
            HuWinMesSet(win, MW[lbl_1_bss_C02] + 0x1DFFE0);
            HuWinMesWait(win);
            HuWinKill(win);
        } else if ((fn_1_4FD0(1 << pad) & 0x200) != 0) {
            break;
        }
        HuPrcVSleep();
    }
    HuAudFXPlay(3);
    HuPrcKill(proc);
    for (i = 0; i < 8; i++) {
        HuSprScaleSet(lbl_1_bss_C32, i + 0xF, 1.0f, 1.0f);
    }
}

static void fn_1_20760(void)
{
    float ang = 0.0f;

    while (1) {
        if (lbl_1_bss_C00 == 0) {
            lbl_1_bss_C04 = 0.8 + 0.2 * cos(M_PI * ang / 180.0);
            HuSprScaleSet(lbl_1_bss_C32, lbl_1_bss_C02 + 0xF, lbl_1_bss_C04, lbl_1_bss_C04);
            ang += 10.0f;
            if (ang > 360.0f) {
                ang -= 360.0f;
            }
        } else {
            ang = 0.0f;
        }
        HuPrcVSleep();
    }
}

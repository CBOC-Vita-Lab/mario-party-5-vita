// The original object has no sqrtf local statics, so keep math.h's inline sqrtf out of this unit.
#define _MATH_H
#include "REL/mgfreeDll.h"

#define M_PI 3.141592653589793
double sin(double);

#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
// The original calls sprintf without a crclr (non-variadic prototype); rename stdio.h's variadic one.
#ifndef TARGET_PC
#define sprintf sprintf_variadicDecl
#include "stdio.h"
#undef sprintf
int sprintf(char *s, const char *format, s32 value);
#else
#include <stdio.h> // TARGET_PC: real variadic sprintf
#endif

// declared in mgfree.c
float fn_1_2B4(float arg0, float arg1, float arg2);
u8 fn_1_218(void);
u32 fn_1_244(void);
void fn_1_15B8(void);

void fn_1_46DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_1_4A08(void);
void fn_1_4D7C(void);
void fn_1_5058(void);
void fn_1_5330(void);
void fn_1_56A0(void);
void fn_1_5A0C(void);
void fn_1_5E04(void);
void fn_1_6204(void);
void fn_1_6660(void);
void fn_1_7FA0(void);
void fn_1_823C(void);
void fn_1_82B4(void);
void fn_1_8600(void);
void fn_1_8678(void);
void fn_1_88CC(void);
void fn_1_8944(void);
void fn_1_8B98(void);
void fn_1_8C10(void);
void fn_1_8E64(void);
void fn_1_8EDC(void);
void fn_1_9130(void);
void fn_1_91A8(void);
void fn_1_9B60(void);
void fn_1_9CF4(void);
void fn_1_9E0C(void);
void fn_1_A0E4(void);
s16 fn_1_A4B0(void);
void fn_1_A570(void);

typedef struct {
    float x;
    float y;
    float w;
    float h;
    s32 pri;
    s32 attr;
} DecideWin;

DecideWin lbl_1_data_330[26] = {
    { 342.0f, 191.0f, 120.0f, 32.0f, 0x96, 0x800 },
    { 150.0f, 255.0f, 260.0f, 32.0f, 0x96, 0 },
    { 416.0f, 255.0f, 260.0f, 32.0f, 0x96, 0 },
    { 150.0f, 287.0f, 260.0f, 32.0f, 0x96, 0 },
    { 416.0f, 287.0f, 260.0f, 32.0f, 0x96, 0 },
    { 150.0f, 319.0f, 260.0f, 32.0f, 0x96, 0 },
    { 416.0f, 319.0f, 260.0f, 32.0f, 0x96, 0 },
    { 150.0f, 351.0f, 260.0f, 32.0f, 0x96, 0 },
    { 416.0f, 351.0f, 260.0f, 32.0f, 0x96, 0 },
    { 150.0f, 255.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 416.0f, 255.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 150.0f, 287.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 416.0f, 287.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 150.0f, 319.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 416.0f, 319.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 150.0f, 351.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 416.0f, 351.0f, 260.0f, 32.0f, 0xBE, 0 },
    { 470.0f, 397.0f, 200.0f, 32.0f, 0xBE, 0 },
    { 288.0f, 420.0f, 500.0f, 35.0f, 0x96, 0x800 },
    { 288.0f, 314.0f, 460.0f, 40.0f, 0x6E, 0x800 },
    { 288.0f, 140.0f, 300.0f, 32.0f, 0x5A, 0x800 },
    { 288.0f, 240.0f, 300.0f, 32.0f, 0x5A, 0x800 },
    { 288.0f, 340.0f, 300.0f, 32.0f, 0x5A, 0x800 },
    { 288.0f, 145.0f, 300.0f, 64.0f, 0x5A, 0x800 },
    { 288.0f, 245.0f, 300.0f, 64.0f, 0x5A, 0x800 },
    { 288.0f, 345.0f, 300.0f, 64.0f, 0x5A, 0x800 },
};

s32 lbl_1_data_5A0[10] = {
    0x97002E, 0x97002F, 0x970030, 0x970031, 0x970032,
    0x970033, 0x970034, 0x970035, 0x970036, 0x970037,
};

MGFREE_VEC2 lbl_1_data_5C8[4] = { { -35.0f, -41.0f }, { 35.0f, -41.0f }, { -35.0f, 41.0f }, { 35.0f, 41.0f } };

// four groups of {x0, y0, x1, y1}
float lbl_1_data_5E8[4] = { 288.0f, 255.0f, 288.0f, 840.0f };
float lbl_1_data_5F8[4] = { 100.0f, 125.0f, -300.0f, 125.0f };
float lbl_1_data_608[4] = { 288.0f, 240.0f, 288.0f, 2000.0f };
float lbl_1_data_618[4] = { 288.0f, 240.0f, 288.0f, 2000.0f };
float lbl_1_data_628[4] = { 288.0f, 240.0f, 288.0f, 2000.0f };

MGFREE_VEC2 lbl_1_data_638[2] = { { 0.0f, -7.0f }, { 0.0f, 151.0f } };

MGFREE_VEC2 lbl_1_data_648[8] = {
    { -135.0f, 5.0f },
    { 132.0f, 5.0f },
    { -135.0f, 37.0f },
    { 132.0f, 37.0f },
    { -135.0f, 69.0f },
    { 132.0f, 69.0f },
    { -135.0f, 101.0f },
    { 132.0f, 101.0f },
};

MGFREE_VEC2 lbl_1_data_688[8] = {
    { -190.0f, 10.0f },
    { 190.0f, 10.0f },
    { -190.0f, 10.0f },
    { 190.0f, 10.0f },
    { -140.0f, 10.0f },
    { 140.0f, 10.0f },
    { 55.0f, 43.0f },
    { 145.0f, 43.0f },
};

MGFREE_VEC2 lbl_1_data_6C8[16] = {
    { -132.0f, 10.0f },
    { -62.0f, 10.0f },
    { 62.0f, 10.0f },
    { 132.0f, 10.0f },
    { -132.0f, 10.0f },
    { -8.0f, 10.0f },
    { 62.0f, 10.0f },
    { 132.0f, 10.0f },
    { -80.0f, 10.0f },
    { 80.0f, 10.0f },
    { 0.0f, 10.0f },
    { 0.0f, 10.0f },
    { -100.0f, 10.0f },
    { 100.0f, 10.0f },
    { 0.0f, 10.0f },
    { 0.0f, 10.0f },
};

float lbl_1_data_748[8] = { 0.0f, 10.0f, -70.0f, 10.0f, 0.0f, 10.0f, 0.0f, 10.0f };

MGFREE_VEC2 lbl_1_data_768[3] = { { 0.0f, -90.0f }, { 0.0f, 10.0f }, { 0.0f, 110.0f } };

s32 lbl_1_data_780[13][4] = {
    { 0, 1, 2, 3 },
    { 1, 0, 2, 3 },
    { 2, 0, 1, 3 },
    { 3, 0, 1, 2 },
    { 0, 1, 2, 3 },
    { 0, 2, 1, 3 },
    { 0, 3, 1, 2 },
    { 0, 1, 2, 3 },
    { 0, 2, 1, 3 },
    { 0, 3, 1, 2 },
    { 1, 2, 0, 3 },
    { 1, 3, 0, 2 },
    { 2, 3, 0, 1 },
};

char lbl_1_bss_948[3][10];
char lbl_1_bss_966[2][6]; // original stride is 6 (symbol size 0xE includes tail padding)
MGFREE_DECIDE *lbl_1_bss_974;
s16 lbl_1_bss_978[0xA8];

void fn_1_46DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 d[4];
    s32 p[4];
    ANIMDATA *anim;

    anim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_5A0[GwPlayerConf[arg0].charNo], 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(arg1, arg2, HuSprCreate(anim, arg4, 0));
    switch (GwCommon.languageNo) {
        case 0:
            d[0] = 0x97001D;
            d[1] = 0x97001E;
            d[2] = 0x97001F;
            d[3] = 0x970020;
            p[0] = 0x970021;
            p[1] = 0x970022;
            p[2] = 0x970023;
            p[3] = 0x970024;
            break;
        case 1:
            d[0] = 0x97003A;
            d[1] = 0x97003B;
            d[2] = 0x97003C;
            d[3] = 0x97003D;
            p[0] = 0x97003E;
            p[1] = 0x97003F;
            p[2] = 0x970040;
            p[3] = 0x970041;
            break;
    }
    if (GwPlayerConf[arg0].type != 0) {
        switch (GwPlayerConf[arg0].dif) {
            case 0:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(d[0], 0x10000000, HEAP_MODEL));
                break;
            case 1:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(d[1], 0x10000000, HEAP_MODEL));
                break;
            case 2:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(d[2], 0x10000000, HEAP_MODEL));
                break;
            case 3:
                anim = HuSprAnimRead(HuDataSelHeapReadNum(d[3], 0x10000000, HEAP_MODEL));
                break;
        }
        HuSprGrpMemberSet(arg1, arg3, HuSprCreate(anim, arg5, 0));
        return;
    }
    switch (arg0) {
        case 0:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(p[0], 0x10000000, HEAP_MODEL));
            break;
        case 1:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(p[1], 0x10000000, HEAP_MODEL));
            break;
        case 2:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(p[2], 0x10000000, HEAP_MODEL));
            break;
        case 3:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(p[3], 0x10000000, HEAP_MODEL));
            break;
    }
    HuSprGrpMemberSet(arg1, arg3, HuSprCreate(anim, arg5, 0));
}

void fn_1_4A08(void)
{
    s32 n;
    s32 i;
    s32 idx1;
    s32 idx2;
    u32 mes1;
    u32 mes1b;
    u32 mes2;
    u32 mes2b;

    n = lbl_1_bss_974->count - lbl_1_bss_974->scroll;
    HuSprPosSet(lbl_1_bss_974->grpType, 8, lbl_1_data_648[lbl_1_bss_974->sel].x, lbl_1_data_648[lbl_1_bss_974->sel].y);
    if (n <= 8) {
        for (i = n; i-- != 0;) {
            HuWinDispOn(lbl_1_bss_974->win[i + 1]);
            if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
                idx1 = lbl_1_bss_974->scroll + i;
                mes1 = mgDataTbl[lbl_1_bss_974->entry[idx1].mgNo].nameMes;
                mes1b = mes1;
                HuWinMesSet(lbl_1_bss_974->win[i + 1], mes1b);
            } else {
                HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
            }
        }
        for (i = 7; i >= n; i--) {
            HuWinDispOff(lbl_1_bss_974->win[i + 1]);
        }
        return;
    }
    for (i = 8; i-- != 0;) {
        HuWinDispOn(lbl_1_bss_974->win[i + 1]);
        if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
            idx2 = lbl_1_bss_974->scroll + i;
            mes2 = mgDataTbl[lbl_1_bss_974->entry[idx2].mgNo].nameMes;
            mes2b = mes2;
            HuWinMesSet(lbl_1_bss_974->win[i + 1], mes2b);
        } else {
            HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
        }
    }
}

void fn_1_4D20(s32 arg0)
{
    lbl_1_bss_974->mode = arg0;
    lbl_1_bss_974->step = 0;
}

u8 fn_1_4D4C(void)
{
    return lbl_1_bss_974->sub;
}

s32 fn_1_4D60(s32 arg0)
{
    return lbl_1_bss_974->order[arg0];
}

void fn_1_4D7C(void)
{
    float scale;
    s32 i;

    for (i = 3; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, i + 3, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick1, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick1, i + 3, 0.9f, 0.9f);
        if (i == (s8)lbl_1_bss_974->sub) {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x14], 7, 0xFF, 0xFF, 0xFF);
        } else {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x14], 7, 0xA0, 0xA0, 0xA0);
        }
    }
    fn_1_15B8();
    HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub + 3, 0.0f);
    for (i = 0; i <= 10; i++) {
        scale = (float)i / 10.0f;
        scale = sin(M_PI * scale / 2.0);
        scale *= 0.1;
        scale += 0.9;
        HuSprScaleSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, scale, scale);
        HuPrcVSleep();
    }
}

void fn_1_5058(void)
{
    float scale;
    s32 i;

    for (i = 3; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, i + 3, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick2, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick2, i + 3, 0.9f, 0.9f);
        if (i == (s8)lbl_1_bss_974->sub) {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x17], 7, 0xFF, 0xFF, 0xFF);
        } else {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x17], 7, 0xA0, 0xA0, 0xA0);
        }
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub + 3, 0.0f);
    for (i = 0; i <= 10; i++) {
        scale = (float)i / 10.0f;
        scale = sin(M_PI * scale / 2.0);
        scale *= 0.1;
        scale += 0.9;
        HuSprScaleSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, scale, scale);
        HuPrcVSleep();
    }
}

void fn_1_5330(void)
{
    float scale;
    s32 i;
    s32 k;

    OSReport("519 Decide\n");
    for (k = 3; k-- != 0;) {
        HuWinDispOn(lbl_1_bss_974->win[k + 0x14]);
    }
    lbl_1_bss_974->sub = 0;
    HuSprGrpPosSet(lbl_1_bss_974->grpPick1, lbl_1_data_628[0], lbl_1_data_628[1]);
    for (i = 3; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, i + 3, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick1, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick1, i + 3, 0.9f, 0.9f);
        if (i == (s8)lbl_1_bss_974->sub) {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x14], 7, 0xFF, 0xFF, 0xFF);
        } else {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x14], 7, 0xA0, 0xA0, 0xA0);
        }
    }
    fn_1_15B8();
    HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub + 3, 0.0f);
    for (i = 0; i <= 10; i++) {
        scale = (float)i / 10.0f;
        scale = sin(M_PI * scale / 2.0);
        scale *= 0.1;
        scale += 0.9;
        HuSprScaleSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, scale, scale);
        HuPrcVSleep();
    }
}

void fn_1_56A0(void)
{
    float scale;
    s32 i;
    s32 k;

    OSReport("552 Decide\n");
    for (k = 3; k-- != 0;) {
        HuWinDispOn(lbl_1_bss_974->win[k + 0x17]);
    }
    lbl_1_bss_974->sub = 0;
    HuSprGrpPosSet(lbl_1_bss_974->grpPick2, lbl_1_data_628[0], lbl_1_data_628[1]);
    for (i = 3; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, i + 3, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick2, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpPick2, i + 3, 0.9f, 0.9f);
        if (i == (s8)lbl_1_bss_974->sub) {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x17], 7, 0xFF, 0xFF, 0xFF);
        } else {
            HuWinMesPalSet(lbl_1_bss_974->win[i + 0x17], 7, 0xA0, 0xA0, 0xA0);
        }
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub + 3, 0.0f);
    for (i = 0; i <= 10; i++) {
        scale = (float)i / 10.0f;
        scale = sin(M_PI * scale / 2.0);
        scale *= 0.1;
        scale += 0.9;
        HuSprScaleSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, scale, scale);
        HuPrcVSleep();
    }
}

void fn_1_5A0C(void)
{
    s32 i;
    MGFREE_VEC2 *src;
    MGFREE_VEC2 *arr;
    MGFREE_VEC2 pos;

    OSReport("2 vs 2 Decide\n");
    src = &lbl_1_data_6C8[0];
    arr = &lbl_1_data_688[0];
    pos = *(MGFREE_VEC2 *)&lbl_1_data_748[0];
    lbl_1_bss_974->unk148 = 0;
    for (i = 4; i-- != 0;) {
        lbl_1_bss_974->order[i] = i;
    }
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 1, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 1, pos.x, pos.y);
    for (i = 2; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f);
        HuSprPosSet(lbl_1_bss_974->grpArrow, i + 2, arr[i].x, arr[i].y);
        lbl_1_bss_974->arrowPos[i + 2] = arr[i];
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 4, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 6, 1.0f, 1.0f);
    }
    HuSprAttrSet(lbl_1_bss_974->grpGroup, 6, 4);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
    }
    for (i = 0; i < 4; i++) {
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 2, 4);
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 7, 4);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 2, src[i].x, src[i].y);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 7, src[i].x, 33.0f + src[i].y);
    }
    HuSprGrpPosSet(lbl_1_bss_974->grpGroup, lbl_1_data_608[0], lbl_1_data_608[1]);
}

void fn_1_5E04(void)
{
    s32 i;
    MGFREE_VEC2 *src;
    MGFREE_VEC2 *arr;
    MGFREE_VEC2 pos;

    OSReport("1 vs 3 Decide\n");
    src = &lbl_1_data_6C8[4];
    arr = &lbl_1_data_688[2];
    pos = *(MGFREE_VEC2 *)&lbl_1_data_748[2];
    lbl_1_bss_974->unk148 = 0;
    for (i = 4; i-- != 0;) {
        lbl_1_bss_974->order[i] = i;
    }
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 1, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 1, pos.x, pos.y);
    for (i = 2; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f);
        HuSprPosSet(lbl_1_bss_974->grpArrow, i + 2, arr[i].x, arr[i].y);
        lbl_1_bss_974->arrowPos[i + 2] = arr[i];
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 4, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 6, 1.0f, 1.0f);
    }
    HuSprAttrSet(lbl_1_bss_974->grpGroup, 6, 4);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
    }
    for (i = 0; i < 4; i++) {
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 2, 4);
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 7, 4);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 2, src[i].x, src[i].y);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 7, src[i].x, 33.0f + src[i].y);
    }
    HuSprGrpPosSet(lbl_1_bss_974->grpGroup, lbl_1_data_608[0], lbl_1_data_608[1]);
}

void fn_1_6204(void)
{
    s32 i;
    MGFREE_VEC2 *src;
    MGFREE_VEC2 *arr;
    MGFREE_VEC2 pos;

    OSReport("Duel Decide\n");
    src = &lbl_1_data_6C8[8];
    arr = &lbl_1_data_688[4];
    pos = *(MGFREE_VEC2 *)&lbl_1_data_748[4];
    lbl_1_bss_974->unk148 = 0;
    for (i = 4; i-- != 0;) {
        lbl_1_bss_974->order[i] = i;
    }
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 1, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 1, pos.x, pos.y);
    for (i = 2; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f);
        HuSprPosSet(lbl_1_bss_974->grpArrow, i + 2, arr[i].x, arr[i].y);
        lbl_1_bss_974->arrowPos[i + 2] = arr[i];
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 4, 1.0f, 1.0f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 6, 1.0f, 1.0f);
    }
    HuSprAttrSet(lbl_1_bss_974->grpGroup, 6, 4);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
    }
    for (i = 0; i < 2; i++) {
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 2, 4);
        HuSprAttrReset(lbl_1_bss_974->grpGroup, i + 7, 4);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 2, src[i].x, src[i].y);
        HuSprPosSet(lbl_1_bss_974->grpGroup, i + 7, src[i].x, 33.0f + src[i].y);
    }
    for (i = 2; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 2, 4);
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 7, 4);
    }
    HuSprGrpPosSet(lbl_1_bss_974->grpGroup, lbl_1_data_608[0], lbl_1_data_608[1]);
}

void fn_1_6660(void)
{
    s32 i;
    MGFREE_VEC2 *src;
    MGFREE_VEC2 *arr;
    MGFREE_VEC2 pos;

    OSReport("Story Decide\n");
    src = &lbl_1_data_6C8[12];
    arr = &lbl_1_data_688[6];
    pos = *(MGFREE_VEC2 *)&lbl_1_data_748[6];
    lbl_1_bss_974->sub = 1;
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 1, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 1, pos.x, pos.y);
    for (i = 2; i-- != 0;) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, i + 2, 1.0f);
        HuSprPosSet(lbl_1_bss_974->grpArrow, i + 2, arr[i].x, arr[i].y);
        lbl_1_bss_974->arrowPos[i + 2] = arr[i];
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i, 0.7f, 0.7f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 2, 0.7f, 0.7f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 4, 0.7f, 0.7f);
        HuSprScaleSet(lbl_1_bss_974->grpArrow, i + 6, 0.7f, 0.7f);
    }
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 2, 4);
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 7, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 2, src[0].x, src[0].y);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 7, src[0].x, 33.0f + src[0].y);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
    }
    HuSprAttrReset(lbl_1_bss_974->grpGroup, 6, 4);
    HuSprAttrReset(lbl_1_bss_974->grpGroup, (s8)lbl_1_bss_974->sub + 0xB, 4);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 6, src[1].x, src[1].y);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 0xB, src[1].x, 33.0f + src[1].y);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 0xC, src[1].x, 33.0f + src[1].y);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 0xD, src[1].x, 33.0f + src[1].y);
    HuSprPosSet(lbl_1_bss_974->grpGroup, 0xE, src[1].x, 33.0f + src[1].y);
    for (i = 1; i < 4; i++) {
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 2, 4);
        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 7, 4);
    }
    HuSprGrpPosSet(lbl_1_bss_974->grpGroup, lbl_1_data_608[0], lbl_1_data_608[1]);
}

void fn_1_6B80(s32 *arg0, s32 *arg1, s32 *arg2)
{
    *arg0 = lbl_1_bss_974->cursor;
    *arg1 = lbl_1_bss_974->sel;
    *arg2 = lbl_1_bss_974->scroll;
}

// VARS OK: original copies the icon loop index into an extra register (mr r29,r31) before the s16 member calls; same value as i
// NONMATCHING: register/local-variable allocation differs from original
void fn_1_6BC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 d[4];
    MGFREE_VEC2 *vecPtr;
    MGFREE_VEC2 *deadPtr;
    MGFREE_VEC2 *tbl6c8;
    MGFREE_VEC2 pos;
    ANIMDATA *anim;
    s16 grp;
    s16 win;
    s32 i;
    s32 m2;

    lbl_1_bss_974 = (MGFREE_DECIDE *)lbl_1_bss_978;
    lbl_1_bss_974->mode = 0;
    lbl_1_bss_974->step = 0;
    lbl_1_bss_974->cursor = arg1;
    lbl_1_bss_974->lastCursor = 0;
    lbl_1_bss_974->sel = arg2;
    lbl_1_bss_974->scroll = arg3;
    lbl_1_bss_974->sub = 0;
    lbl_1_bss_974->count = 0;
    lbl_1_bss_974->unk148 = 0;
    for (i = 0; i < 26; i++) {
        win = HuWinExCreateFrame(lbl_1_data_330[i].x - (lbl_1_data_330[i].w / 2.0f), lbl_1_data_330[i].y - (lbl_1_data_330[i].h / 2.0f), (s16)lbl_1_data_330[i].w, (s16)lbl_1_data_330[i].h, -1, 0);
        lbl_1_bss_974->win[i] = win;
        HuWinMesSpeedSet(win, 0);
        HuWinBGTPLvlSet(win, 0.0f);
        HuWinPriSet(win, lbl_1_data_330[i].pri);
        if (lbl_1_data_330[i].attr != 0) {
            HuWinAttrSet(win, lbl_1_data_330[i].attr);
        }
        HuWinDispOff(win);
    }
    HuWinCenterPosSet(lbl_1_bss_974->win[0], lbl_1_data_330[0].w / 2.0f, lbl_1_data_330[0].h / 2.0f);
    HuWinCenterPosSet(lbl_1_bss_974->win[17], 0.0f, lbl_1_data_330[17].h / 2.0f);
    HuWinMesSet(lbl_1_bss_974->win[18], 0x20022);
    HuWinMesSet(lbl_1_bss_974->win[19], 0x20022);
    HuWinMesSet(lbl_1_bss_974->win[20], 0xE0002);
    HuWinMesSet(lbl_1_bss_974->win[21], 0xE0001);
    HuWinMesSet(lbl_1_bss_974->win[22], 0xE0003);
    HuWinMesSet(lbl_1_bss_974->win[23], 0xE0004);
    HuWinMesSet(lbl_1_bss_974->win[24], 0xE0005);
    HuWinMesSet(lbl_1_bss_974->win[25], 0xE0006);
    sprintf(lbl_1_bss_948[0], "%5d", GwCommon.mgRecord[8]);
    sprintf(lbl_1_bss_948[1], "%5d", GwCommon.mgRecord[10]);
    sprintf(lbl_1_bss_948[2], "%5d", GwCommon.mgRecord[11]);
    HuWinInsertMesSet(lbl_1_bss_974->win[23], (u32)lbl_1_bss_948[0], 0);
    HuWinInsertMesSet(lbl_1_bss_974->win[24], (u32)lbl_1_bss_948[1], 1);
    HuWinInsertMesSet(lbl_1_bss_974->win[25], (u32)lbl_1_bss_948[2], 2);
    HuWinDispOn(lbl_1_bss_974->win[18]);
    grp = HuSprGrpCreate(8);
    lbl_1_bss_974->grpPlayer = grp;
    for (i = 0; i < 4; i++) {
        fn_1_46DC(i, grp, i, i + 4, 0x190, 0x186);
        HuSprPosSet(grp, i, lbl_1_data_5C8[i].x, lbl_1_data_5C8[i].y);
        HuSprPosSet(grp, i + 4, lbl_1_data_5C8[i].x, 33.0f + lbl_1_data_5C8[i].y);
    }
    if (arg0 != 0) {
        HuSprGrpPosSet(grp, lbl_1_data_5F8[2], lbl_1_data_5F8[3]);
    } else {
        HuSprGrpPosSet(grp, lbl_1_data_5F8[0], lbl_1_data_5F8[1]);
    }
    {
    int iconTbl[8] = { 0x97000F, 0x970010, 0x970011, 0x970012, 0x970013, 0x970014, 0x970015, 0x970016 };
    grp = HuSprGrpCreate(9);
    lbl_1_bss_974->grpType = grp;
    for (i = 0; i < 8; i++) {
        HuSprGrpMemberSet(grp, i, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(iconTbl[i], 0x10000000, HEAP_MODEL)), 0xC8, 0));
        HuSprPosSet(grp, i, 0.0f, 60.0f);
        HuSprAttrSet(grp, i, 4);
    }
    HuSprGrpMemberSet(grp, 8, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x970017, 0x10000000, HEAP_MODEL)), 0xB4, 0));
    HuSprPosSet(grp, 8, lbl_1_data_648[2].x, lbl_1_data_648[2].y);
    if (arg0 != 0) {
        HuSprGrpPosSet(grp, lbl_1_data_5E8[2], lbl_1_data_5E8[3]);
    } else {
        HuSprGrpPosSet(grp, lbl_1_data_5E8[0], lbl_1_data_5E8[1]);
    }
    HuSprGrpDrawNoSet(grp, 0x40);
    tbl6c8 = lbl_1_data_6C8;
    deadPtr = lbl_1_data_688; // dead in the original (stored to the stack, never read)
    pos = *(MGFREE_VEC2 *)&lbl_1_data_748[0];
    grp = HuSprGrpCreate(15);
    lbl_1_bss_974->grpGroup = grp;
    anim = HuSprAnimRead(HuDataSelHeapReadNum(0x970018, 0x10000000, HEAP_MODEL));
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0x8C, 0));
    HuSprPosSet(grp, 0, 0.0f, 20.0f);
    switch (GwCommon.languageNo) {
        case 0:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(0x970019, 0x10000000, HEAP_MODEL));
            break;
        case 1:
            anim = HuSprAnimRead(HuDataSelHeapReadNum(0x970043, 0x10000000, HEAP_MODEL));
            break;
    }
    HuSprGrpMemberSet(grp, 1, HuSprCreate(anim, 0x73, 0));
    HuSprPosSet(grp, 1, pos.x, pos.y);
    for (i = 0; i < 4; i++) {
        fn_1_46DC(i, grp, i + 2, i + 7, 0x82, 0x78);
        HuSprPosSet(grp, i + 2, tbl6c8[i].x, tbl6c8[i].y);
        HuSprPosSet(grp, i + 7, tbl6c8[i].x, 33.0f + tbl6c8[i].y);
    }
    switch (GwCommon.languageNo) {
        case 0:
            d[0] = 0x97001D;
            d[1] = 0x97001E;
            d[2] = 0x97001F;
            d[3] = 0x970020;
            break;
        case 1:
            d[0] = 0x97003A;
            d[1] = 0x97003B;
            d[2] = 0x97003C;
            d[3] = 0x97003D;
            break;
    }
    HuSprGrpMemberSet(grp, 6, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x970038, 0x10000000, HEAP_MODEL)), 0x82, 0));
    HuSprGrpMemberSet(grp, 0xB, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(d[0], 0x10000000, HEAP_MODEL)), 0x78, 0));
    HuSprGrpMemberSet(grp, 0xC, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(d[1], 0x10000000, HEAP_MODEL)), 0x78, 0));
    HuSprGrpMemberSet(grp, 0xD, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(d[2], 0x10000000, HEAP_MODEL)), 0x78, 0));
    HuSprGrpMemberSet(grp, 0xE, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(d[3], 0x10000000, HEAP_MODEL)), 0x78, 0));
    HuSprAttrSet(grp, 6, 4);
    for (i = 0; i < 4; i++) {
        HuSprAttrSet(grp, i + 0xB, 4);
    }
    HuSprGrpPosSet(grp, lbl_1_data_608[2], lbl_1_data_608[3]);
    HuWinDispOff(lbl_1_bss_974->win[19]);
    HuSprGrpDrawNoSet(grp, 0);
    grp = HuSprGrpCreate(6);
    lbl_1_bss_974->grpPick1 = grp;
    for (i = 3; i-- != 0;) {
        HuSprGrpMemberSet(grp, i, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x97001A, 0x10000000, HEAP_MODEL)), 0x64, 0));
        HuSprPosSet(grp, i, lbl_1_data_768[i].x, lbl_1_data_768[i].y);
    }
    for (i = 3; i-- != 0;) {
        m2 = i + 3;
        HuSprGrpMemberSet(grp, m2, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x97001B, 0x10000000, HEAP_MODEL)), 0x64, 0));
        HuSprPosSet(grp, m2, lbl_1_data_768[i].x, lbl_1_data_768[i].y);
        HuSprTPLvlSet(grp, m2, 0.0f);
    }
    HuSprGrpPosSet(grp, lbl_1_data_628[2], lbl_1_data_628[3]);
    HuSprGrpDrawNoSet(grp, 0);
    grp = HuSprGrpCreate(6);
    lbl_1_bss_974->grpPick2 = grp;
    for (i = 3; i-- != 0;) {
        HuSprGrpMemberSet(grp, i, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x97001A, 0x10000000, HEAP_MODEL)), 0x64, 0));
        HuSprPosSet(grp, i, lbl_1_data_768[i].x, lbl_1_data_768[i].y);
    }
    for (i = 3; i-- != 0;) {
        m2 = i + 3;
        HuSprGrpMemberSet(grp, m2, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(0x97001B, 0x10000000, HEAP_MODEL)), 0x64, 0));
        HuSprPosSet(grp, m2, lbl_1_data_768[i].x, lbl_1_data_768[i].y);
        HuSprTPLvlSet(grp, m2, 0.0f);
    }
    HuSprGrpPosSet(grp, lbl_1_data_628[2], lbl_1_data_628[3]);
    HuSprGrpDrawNoSet(grp, 0);
    {
    int arrowA[4] = { 0x970028, 0x970029, 0x970027, 0x970026 };
    int arrowB[4] = { 0x97002C, 0x97002D, 0x97002B, 0x97002A };
    vecPtr = lbl_1_data_688;
    grp = HuSprGrpCreate(8);
    lbl_1_bss_974->grpArrow = grp;
    for (i = 4; i-- != 0;) {
        lbl_1_bss_974->arrowTimer[i] = 0;
        lbl_1_bss_974->arrowPrc[i] = 0;
    }
    for (i = 2; i-- != 0;) {
        HuSprGrpMemberSet(grp, i, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(arrowA[i], 0x10000000, HEAP_MODEL)), 0xA0, 0));
        HuSprPosSet(grp, i, lbl_1_data_638[i].x, lbl_1_data_638[i].y);
        m2 = i + 4;
        HuSprGrpMemberSet(grp, m2, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(arrowB[i], 0x10000000, HEAP_MODEL)), 0xA0, 0));
        HuSprPosSet(grp, m2, lbl_1_data_638[i].x, lbl_1_data_638[i].y);
        HuSprTPLvlSet(grp, m2, 0.0f);
        lbl_1_bss_974->arrowPos[i] = lbl_1_data_638[i];
    }
    for (i = 2; i-- != 0;) {
        m2 = i + 2;
        HuSprGrpMemberSet(grp, m2, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(arrowA[i + 2], 0x10000000, HEAP_MODEL)), 0x6E, 0));
        HuSprPosSet(grp, m2, vecPtr[i].x, vecPtr[i].y);
        HuSprTPLvlSet(grp, m2, 0.0f);
        m2 = i + 6;
        HuSprGrpMemberSet(grp, m2, HuSprCreate(HuSprAnimRead(HuDataSelHeapReadNum(arrowB[i + 2], 0x10000000, HEAP_MODEL)), 0x6E, 0));
        HuSprPosSet(grp, m2, vecPtr[i].x, vecPtr[i].y);
        HuSprTPLvlSet(grp, m2, 0.0f);
        lbl_1_bss_974->arrowPos[i + 2] = vecPtr[i];
    }
    if (arg0 != 0) {
        HuSprGrpPosSet(grp, lbl_1_data_618[2], lbl_1_data_618[3]);
    } else {
        HuSprGrpPosSet(grp, lbl_1_data_618[0], lbl_1_data_618[1]);
    }
    HuSprGrpDrawNoSet(grp, 0);
    HuSprExecLayerSet(0x40, 1);
    fn_1_91A8();
    if (arg0 != 0) {
        HuWinDispOff(lbl_1_bss_974->win[0]);
        HuWinDispOff(lbl_1_bss_974->win[17]);
        HuWinDispOff(lbl_1_bss_974->win[18]);
        HuWinDispOff(lbl_1_bss_974->win[1]);
        HuWinDispOff(lbl_1_bss_974->win[2]);
        HuWinDispOff(lbl_1_bss_974->win[3]);
        HuWinDispOff(lbl_1_bss_974->win[4]);
        HuWinDispOff(lbl_1_bss_974->win[5]);
        HuWinDispOff(lbl_1_bss_974->win[6]);
        HuWinDispOff(lbl_1_bss_974->win[7]);
        HuWinDispOff(lbl_1_bss_974->win[8]);
    }
    HuPrcChildCreate(fn_1_A570, 200, 0x2000, 0, HuPrcCurrentGet());
    fn_1_15B8();
    }
    }
}

void fn_1_7FA0(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[0];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 4, 1.0f);
    while (lbl_1_bss_974->arrowTimer[0]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[0] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.2f * s;
        scale += 1.0f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 4, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 4, pos->x, pos->y - (16.0f * s));
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 4, 0.0f);
    if (lbl_1_bss_974->cursor - 1 <= 0) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 0.0f);
    } else {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 1.0f);
    }
    lbl_1_bss_974->arrowPrc[0] = 0;
    HuPrcEnd();
}

void fn_1_823C(void)
{
    lbl_1_bss_974->arrowTimer[0] = 8;
    if (lbl_1_bss_974->arrowPrc[0] == 0) {
        lbl_1_bss_974->arrowPrc[0] = (u32)HuPrcChildCreate(fn_1_7FA0, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_82B4(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[1];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 5, 1.0f);
    while (lbl_1_bss_974->arrowTimer[1]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[1] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.2f * s;
        scale += 1.0f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 5, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 5, pos->x, pos->y + (16.0f * s));
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 5, 0.0f);
    if (lbl_1_bss_974->count & 1) {
        if (lbl_1_bss_974->cursor == lbl_1_bss_974->count - 1) {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
        } else {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
        }
    } else if (lbl_1_bss_974->count <= lbl_1_bss_974->cursor + 2) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
    } else {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
    }
    lbl_1_bss_974->arrowPrc[1] = 0;
    HuPrcEnd();
}

void fn_1_8600(void)
{
    lbl_1_bss_974->arrowTimer[1] = 8;
    if (lbl_1_bss_974->arrowPrc[1] == 0) {
        lbl_1_bss_974->arrowPrc[1] = (u32)HuPrcChildCreate(fn_1_82B4, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_8678(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[2];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 2, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 6, 1.0f);
    while (lbl_1_bss_974->arrowTimer[2]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[2] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.2f * s;
        scale += 1.0f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 6, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 6, pos->x - (16.0f * s), pos->y);
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 2, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 6, 0.0f);
    lbl_1_bss_974->arrowPrc[2] = 0;
    HuPrcEnd();
}

void fn_1_88CC(void)
{
    lbl_1_bss_974->arrowTimer[2] = 8;
    if (lbl_1_bss_974->arrowPrc[2] == 0) {
        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8678, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_8944(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[3];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 3, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 7, 1.0f);
    while (lbl_1_bss_974->arrowTimer[3]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[3] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.2f * s;
        scale += 1.0f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 7, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 7, pos->x + (16.0f * s), pos->y);
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 3, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 7, 0.0f);
    lbl_1_bss_974->arrowPrc[3] = 0;
    HuPrcEnd();
}

void fn_1_8B98(void)
{
    lbl_1_bss_974->arrowTimer[3] = 8;
    if (lbl_1_bss_974->arrowPrc[3] == 0) {
        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8944, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_8C10(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[2];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 2, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 6, 1.0f);
    while (lbl_1_bss_974->arrowTimer[2]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[2] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.3f * s;
        scale += 0.7f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 6, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 6, pos->x - (16.0f * s), pos->y);
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 2, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 6, 0.0f);
    lbl_1_bss_974->arrowPrc[2] = 0;
    HuPrcEnd();
}

void fn_1_8E64(void)
{
    lbl_1_bss_974->arrowTimer[2] = 8;
    if (lbl_1_bss_974->arrowPrc[2] == 0) {
        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8C10, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_8EDC(void)
{
    float scale;
    float s;
    MGFREE_VEC2 *pos;

    pos = &lbl_1_bss_974->arrowPos[3];
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 3, 0.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 7, 1.0f);
    while (lbl_1_bss_974->arrowTimer[3]-- != 0) {
        s = (float)lbl_1_bss_974->arrowTimer[3] / 8.0f;
        s *= 2.0f;
        if (s >= 1.0f) {
            s = 2.0f - s;
        }
        s = sin(M_PI * s / 2.0);
        scale = 0.3f * s;
        scale += 0.7f;
        HuSprScaleSet(lbl_1_bss_974->grpArrow, 7, scale, scale);
        HuSprPosSet(lbl_1_bss_974->grpArrow, 7, pos->x + (16.0f * s), pos->y);
        HuPrcVSleep();
    }
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 3, 1.0f);
    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 7, 0.0f);
    lbl_1_bss_974->arrowPrc[3] = 0;
    HuPrcEnd();
}

void fn_1_9130(void)
{
    lbl_1_bss_974->arrowTimer[3] = 8;
    if (lbl_1_bss_974->arrowPrc[3] == 0) {
        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8EDC, 200, 0x1000, 0, HuPrcCurrentGet());
    }
}

// NONMATCHING: register/local-variable allocation differs from original
void fn_1_91A8(void)
{
    s32 mgNo;
    s16 k;
    u32 unlockCnt;
    s32 n;
    s32 i;
    s32 j;
    s32 idx1;
    s32 idx2;
    u32 mes1;
    u32 mes1b;
    u32 mes2;
    u32 mes2b;

    lbl_1_bss_974->lastCursor = lbl_1_bss_974->cursor;
    lbl_1_bss_974->count = mgNo = 0;
    unlockCnt = 0;
    while (mgDataTbl[mgNo].ovl != 0xFFFF) {
        if (mgDataTbl[mgNo].type == fn_1_218() && (mgDataTbl[mgNo].flag & 0x80) == 0) {
            lbl_1_bss_974->entry[lbl_1_bss_974->count].mgNo = mgNo;
            lbl_1_bss_974->entry[lbl_1_bss_974->count].unlocked = GWMgUnlockGet(mgNo + 0x1F5);
            if (lbl_1_bss_974->entry[lbl_1_bss_974->count].unlocked != 0) {
                unlockCnt++;
            }
            lbl_1_bss_974->count++;
        }
        mgNo++;
    }
    OSReport("Type = %d\n", fn_1_218());
    OSReport("\x83\x7E\x83\x6A\x83\x51\x81\x5B\x83\x80\x90\x94 %d\n", lbl_1_bss_974->count);
    HuWinDispOn(lbl_1_bss_974->win[0]);
    HuWinMesSet(lbl_1_bss_974->win[0], fn_1_244());
    sprintf(lbl_1_bss_966[0], "%2d", unlockCnt);
    sprintf(lbl_1_bss_966[1], "%2d", lbl_1_bss_974->count);
    HuWinScaleSet(lbl_1_bss_974->win[17], 0.8f, 0.8f);
    HuWinDispOn(lbl_1_bss_974->win[17]);
    HuWinMesSet(lbl_1_bss_974->win[17], 0xE000F);
    HuWinInsertMesSet(lbl_1_bss_974->win[17], (u32)lbl_1_bss_966[0], 0);
    HuWinInsertMesSet(lbl_1_bss_974->win[17], (u32)lbl_1_bss_966[1], 1);
    n = lbl_1_bss_974->count - lbl_1_bss_974->scroll;
    HuSprPosSet(lbl_1_bss_974->grpType, 8, lbl_1_data_648[lbl_1_bss_974->sel].x, lbl_1_data_648[lbl_1_bss_974->sel].y);
    if (n <= 8) {
        for (i = n; i-- != 0;) {
            HuWinDispOn(lbl_1_bss_974->win[i + 1]);
            if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
                idx1 = lbl_1_bss_974->scroll + i;
                mes1 = mgDataTbl[lbl_1_bss_974->entry[idx1].mgNo].nameMes;
                mes1b = mes1;
                HuWinMesSet(lbl_1_bss_974->win[i + 1], mes1b);
            } else {
                HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
            }
        }
        for (i = 7; i >= n; i--) {
            HuWinDispOff(lbl_1_bss_974->win[i + 1]);
        }
    } else {
    for (i = 8; i-- != 0;) {
        HuWinDispOn(lbl_1_bss_974->win[i + 1]);
        if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
            idx2 = lbl_1_bss_974->scroll + i;
            mes2 = mgDataTbl[lbl_1_bss_974->entry[idx2].mgNo].nameMes;
            mes2b = mes2;
            HuWinMesSet(lbl_1_bss_974->win[i + 1], mes2b);
        } else {
            HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
        }
    }
    }
    for (k = 0; k < 8; k++) {
        HuSprAttrSet(lbl_1_bss_974->grpType, k, 4);
    }
    switch (fn_1_218()) {
        case 0:
            HuSprAttrReset(lbl_1_bss_974->grpType, 0, 4);
            break;
        case 1:
            HuSprAttrReset(lbl_1_bss_974->grpType, 1, 4);
            break;
        case 2:
            HuSprAttrReset(lbl_1_bss_974->grpType, 2, 4);
            break;
        case 3:
            HuSprAttrReset(lbl_1_bss_974->grpType, 3, 4);
            break;
        case 6:
            HuSprAttrReset(lbl_1_bss_974->grpType, 4, 4);
            break;
        case 4:
            HuSprAttrReset(lbl_1_bss_974->grpType, 5, 4);
            break;
        case 8:
            HuSprAttrReset(lbl_1_bss_974->grpType, 6, 4);
            break;
        case 5:
            HuSprAttrReset(lbl_1_bss_974->grpType, 7, 4);
            break;
    }
    if (lbl_1_bss_974->count <= 8) {
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 0.0f);
        HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
    } else {
        if (lbl_1_bss_974->scroll - 1 <= 0) {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 0.0f);
        } else {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 1.0f);
        }
        if (lbl_1_bss_974->count & 1) {
            if (lbl_1_bss_974->scroll >= lbl_1_bss_974->count - 7) {
                HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
            } else {
                HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
            }
        } else if (lbl_1_bss_974->scroll >= lbl_1_bss_974->count - 8) {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 0.0f);
        } else {
            HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
        }
    }
    HuSprPosSet(lbl_1_bss_974->grpType, 8, lbl_1_data_648[lbl_1_bss_974->sel].x, lbl_1_data_648[lbl_1_bss_974->sel].y);
}

void fn_1_9B60(void)
{
    float scaleX;
    s32 i;
    s32 n;

    n = 5;
    HuWinDispOn(lbl_1_bss_974->win[0]);
    for (i = 0; i < n; i++) {
        scaleX = fn_1_2B4(1.0f, 0.0f, (float)i / (float)n);
        HuWinScaleSet(lbl_1_bss_974->win[0], fn_1_2B4(1.0f, 0.0f, (float)i / (float)n), scaleX);
        HuPrcVSleep();
    }
    HuWinScaleSet(lbl_1_bss_974->win[0], 1.0f, 1.0f);
    HuPrcEnd();
}

void fn_1_9CF4(void)
{
    s32 i;
    float off;
    float t;

    HuSprGrpPosSet(lbl_1_bss_974->grpPlayer, lbl_1_data_5F8[2], lbl_1_data_5F8[3]);
    for (i = 60; i-- != 0;) {
        t = (float)i / 60.0f;
        off = t * (lbl_1_data_5F8[2] - lbl_1_data_5F8[0]);
        HuSprGrpPosSet(lbl_1_bss_974->grpPlayer, lbl_1_data_5F8[0] + off, lbl_1_data_5F8[1]);
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_9E0C(void)
{
    s32 wins[10] = { 0x12, 0x11, 1, 2, 3, 4, 5, 6, 7, 8 };
    float off;
    float t;
    DecideWin *w;
    s32 i;
    s32 j;

    for (i = 10; i-- != 0;) {
        HuWinDispOn(lbl_1_bss_974->win[wins[i]]);
    }
    for (j = 60; j-- != 0;) {
        t = (float)j / 60.0f;
        off = t * (lbl_1_data_5E8[3] - lbl_1_data_5E8[1]);
        HuSprGrpPosSet(lbl_1_bss_974->grpType, lbl_1_data_5E8[0], lbl_1_data_5E8[1] + off);
        HuSprGrpPosSet(lbl_1_bss_974->grpArrow, lbl_1_data_618[0], lbl_1_data_618[1] + off);
        for (i = 10; i-- != 0;) {
            w = &lbl_1_data_330[wins[i]];
            HuWinPosSet(lbl_1_bss_974->win[wins[i]], w->x - ((w->w) / 2.0f), off + (w->y - ((w->h) / 2.0f)));
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_A068(void)
{
    HuPrcChildCreate(fn_1_9B60, 200, 0x1000, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_9CF4, 200, 0x1000, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_9E0C, 200, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_A0E4(void)
{
    float zero;
    float scaleY;
    s32 i;
    s32 n;
    s32 wait;

    n = 5;
    zero = 0.0f;
    for (i = 0; i < n; i++) {
        scaleY = fn_1_2B4(0.0f, 1.0f, (float)i / (float)n);
        HuWinScaleSet(lbl_1_bss_974->win[0], fn_1_2B4(0.0f, 1.0f, (float)i / (float)n), scaleY);
        HuPrcVSleep();
    }
    HuWinScaleSet(lbl_1_bss_974->win[0], 0.0f, 0.0f);
    HuWinDispOff(lbl_1_bss_974->win[0]);
    for (wait = 15; wait-- != 0;) {
        HuPrcVSleep();
    }
    lbl_1_bss_974->lastCursor = lbl_1_bss_974->cursor = 0;
    lbl_1_bss_974->sel = 0;
    lbl_1_bss_974->scroll = 0;
    fn_1_91A8();
    fn_1_15B8();
    HuWinDispOn(lbl_1_bss_974->win[0]);
    HuAudFXPlay(0x4F4);
    for (i = 0; i < n; i++) {
        scaleY = fn_1_2B4(1.0f, 0.0f, (float)i / (float)n);
        HuWinScaleSet(lbl_1_bss_974->win[0], fn_1_2B4(1.0f, 0.0f, (float)i / (float)n), scaleY);
        HuPrcVSleep();
    }
    HuWinScaleSet(lbl_1_bss_974->win[0], 1.0f, 1.0f);
    HuPrcEnd();
}

void fn_1_A454(void)
{
    s32 i;

    HuPrcChildCreate(fn_1_A0E4, 200, 0x2000, 0, HuPrcCurrentGet());
    for (i = 5; i-- != 0;) {
        HuPrcVSleep();
    }
}

s16 fn_1_A4B0(void)
{
    return lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
}

s32 fn_1_A4DC(void)
{
    if (lbl_1_bss_974->entry[lbl_1_bss_974->cursor].unlocked == 0) {
        return -1;
    }
    return lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
}

s32 fn_1_A544(void)
{
    return lbl_1_bss_974->mode == 1;
}

#ifdef TARGET_PC
#include "port/touch_ui.h"
#include "port/widescreen.h"
/* Vita port: tap a name of the list to mark it, tap it again to play */
void MgFreeListTouch(void)
{
    PORT_TOUCH_ITEM item[8];
    HUSPRGRP *grpP = &HuSprGrpData[lbl_1_bss_974->grpType];
    s32 i;
    s32 num = 0;
    s32 k;
    s32 confirm = PORT_TOUCH_SELECT;
    float x;
    float y;
    for (i = 0; i < 8 && lbl_1_bss_974->scroll + i < (s32)lbl_1_bss_974->count; i++) {
        item[num].idx = lbl_1_bss_974->scroll + i;
        item[num].x = grpP->pos.x + lbl_1_data_648[i].x + PortWsGroupShift(lbl_1_bss_974->grpType);
        item[num].y = grpP->pos.y + lbl_1_data_648[i].y;
        item[num].hw = 128;
        item[num].hh = 16;
        num++;
    }
    if (PortTouchPeek(&x, &y)) {
        k = PortTouchHit(item, num, x, y);
        if (k >= 0 && item[k].idx == lbl_1_bss_974->cursor) {
            confirm = PORT_TOUCH_CONFIRM;
        }
        if (k < 0) {
            u16 btn = 0;
            if (y > 130 && y < 215 && x > 165 && x < 235) {          /* the L and R beside the ball: the kind of game */
                btn = PAD_TRIGGER_L;
            } else if (y > 130 && y < 215 && x > 340 && x < 410) {
                btn = PAD_TRIGGER_R;
            } else if (y > 372 && y < 405 && x > 240 && x < 336) {   /* the arrow under the list */
                btn = PAD_BUTTON_DOWN;
            } else if (y > 215 && y < 242 && x > 240 && x < 336) {
                btn = PAD_BUTTON_UP;
            }
            if (btn) {
                PortTouchUse();
                PortTouchPress(btn);
            }
        }
    }
    PortTouchPick(PORT_TOUCH_ID_LIST, lbl_1_bss_974->cursor, item, num, 2, confirm);
}
#endif

// Main state machine of the decide screen.
// NONMATCHING: register/local-variable allocation differs from original
void fn_1_A570(void)
{
    s32 timer;
    s16 dir;
    s32 i;
    s32 n;
    s32 idx1;
    s32 idx2;
    u32 mes1;
    u32 mes1b;
    u32 mes2;
    u32 mes2b;
    s32 mg;
    s16 v;
    s16 delta;
    float scale;

    while (1) {
        {
            switch (lbl_1_bss_974->mode) {
                case 0:
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                case 2:
                    if (lbl_1_bss_974->cursor >= 2) {
                        lbl_1_bss_974->cursor -= 2;
                        lbl_1_bss_974->mode = 6;
                        lbl_1_bss_974->step = 0;
                    } else {
                        lbl_1_bss_974->mode = 1;
                        lbl_1_bss_974->step = 0;
                    }
                    break;
                case 3:
                    if ((lbl_1_bss_974->count & 1) != 0) {
                        lbl_1_bss_974->cursor += 2;
                        if (lbl_1_bss_974->cursor > (s32)(lbl_1_bss_974->count - 1)) {
                            lbl_1_bss_974->cursor = lbl_1_bss_974->count - 1;
                        }
                    } else if ((s32)lbl_1_bss_974->count > lbl_1_bss_974->cursor + 2) {
                        lbl_1_bss_974->cursor += 2;
                    }
                    if (lbl_1_bss_974->cursor != lbl_1_bss_974->lastCursor) {
                        lbl_1_bss_974->mode = 6;
                        lbl_1_bss_974->step = 0;
                    } else {
                        lbl_1_bss_974->mode = 1;
                        lbl_1_bss_974->step = 0;
                    }
                    break;
                case 4:
                    if (lbl_1_bss_974->cursor >= 1 && (lbl_1_bss_974->cursor & 1) != 0) {
                        lbl_1_bss_974->cursor -= 1;
                        lbl_1_bss_974->mode = 6;
                        lbl_1_bss_974->step = 0;
                    } else {
                        lbl_1_bss_974->mode = 1;
                        lbl_1_bss_974->step = 0;
                    }
                    break;
                case 5:
                    if ((s32)lbl_1_bss_974->count > lbl_1_bss_974->cursor + 1 && (lbl_1_bss_974->cursor & 1) == 0) {
                        lbl_1_bss_974->cursor += 1;
                        lbl_1_bss_974->mode = 6;
                        lbl_1_bss_974->step = 0;
                    } else {
                        lbl_1_bss_974->mode = 1;
                        lbl_1_bss_974->step = 0;
                    }
                    break;
                case 6:
                    switch (lbl_1_bss_974->step) {
                        case 0:
                            delta = lbl_1_bss_974->cursor - lbl_1_bss_974->lastCursor;
                            dir = 0;
                            switch (lbl_1_bss_974->sel) {
                                case 0:
                                    if (delta < 0) {
                                        if (delta == -1) {
                                            lbl_1_bss_974->sel = 1;
                                            dir = -1;
                                        } else {
                                            dir = -1;
                                        }
                                    } else {
                                        lbl_1_bss_974->sel += delta;
                                    }
                                    break;
                                case 1:
                                    if (delta < 0) {
                                        if (delta == -1) {
                                            lbl_1_bss_974->sel = 0;
                                        } else {
                                            dir = -1;
                                        }
                                    } else {
                                        lbl_1_bss_974->sel += delta;
                                    }
                                    break;
                                case 6:
                                    if (delta > 0) {
                                        if (delta == 1) {
                                            lbl_1_bss_974->sel = 7;
                                        } else {
                                            dir++;
                                        }
                                    } else {
                                        lbl_1_bss_974->sel += delta;
                                    }
                                    break;
                                case 7:
                                    if (delta > 0) {
                                        if (delta == 1) {
                                            lbl_1_bss_974->sel = 6;
                                            dir++;
                                        } else {
                                            dir++;
                                        }
                                    } else {
                                        lbl_1_bss_974->sel += delta;
                                    }
                                    break;
                                default:
                                    lbl_1_bss_974->sel += delta;
                                    break;
                            }
                            fn_1_15B8();
                            HuAudFXPlay(0);
                            lbl_1_bss_974->step = 1;
                            break;
                        case 1:
                            switch (dir) {
                                case -1:
                                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
                                    lbl_1_bss_974->arrowTimer[0] = 8;
                                    if (lbl_1_bss_974->arrowPrc[0] == 0) {
                                        lbl_1_bss_974->arrowPrc[0] = (u32)HuPrcChildCreate(fn_1_7FA0, 200, 0x1000, 0, HuPrcCurrentGet());
                                    }
                                    lbl_1_bss_974->scroll -= 2;
                                    goto decide_list_update;
                                case 1:
                                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 1.0f);
                                    lbl_1_bss_974->arrowTimer[1] = 8;
                                    if (lbl_1_bss_974->arrowPrc[1] == 0) {
                                        lbl_1_bss_974->arrowPrc[1] = (u32)HuPrcChildCreate(fn_1_82B4, 200, 0x1000, 0, HuPrcCurrentGet());
                                    }
                                    lbl_1_bss_974->scroll += 2;
                                    decide_list_update:
                                        n = lbl_1_bss_974->count - lbl_1_bss_974->scroll;
                                        HuSprPosSet(lbl_1_bss_974->grpType, 8, lbl_1_data_648[lbl_1_bss_974->sel].x, lbl_1_data_648[lbl_1_bss_974->sel].y);
                                        if (n <= 8) {
                                            for (i = n; i-- != 0;) {
                                                HuWinDispOn(lbl_1_bss_974->win[i + 1]);
                                                if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
                                                    idx1 = lbl_1_bss_974->scroll + i;
                                                    mes1 = mgDataTbl[lbl_1_bss_974->entry[idx1].mgNo].nameMes;
                                                    mes1b = mes1;
                                                    HuWinMesSet(lbl_1_bss_974->win[i + 1], mes1b);
                                                } else {
                                                    HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
                                                }
                                            }
                                            for (i = 7; i >= n; i--) {
                                                HuWinDispOff(lbl_1_bss_974->win[i + 1]);
                                            }
                                        } else {
                                        for (i = 8; i-- != 0;) {
                                            HuWinDispOn(lbl_1_bss_974->win[i + 1]);
                                            if (lbl_1_bss_974->entry[lbl_1_bss_974->scroll + i].unlocked != 0) {
                                                idx2 = lbl_1_bss_974->scroll + i;
                                                mes2 = mgDataTbl[lbl_1_bss_974->entry[idx2].mgNo].nameMes;
                                                mes2b = mes2;
                                                HuWinMesSet(lbl_1_bss_974->win[i + 1], mes2b);
                                            } else {
                                                HuWinMesSet(lbl_1_bss_974->win[i + 1], 0x1F004F);
                                            }
                                        }
                                        }                                    break;
                                case 0:
                                    HuSprPosSet(lbl_1_bss_974->grpType, 8, lbl_1_data_648[lbl_1_bss_974->sel].x, lbl_1_data_648[lbl_1_bss_974->sel].y);
                                    break;
                            }
                            timer = 5;
                            lbl_1_bss_974->step = 2;
                            break;
                        case 2:
                            timer--;
                            if (timer == 0) {
                                lbl_1_bss_974->lastCursor = lbl_1_bss_974->cursor;
                                lbl_1_bss_974->mode = 1;
                                lbl_1_bss_974->step = 0;
                            }
                            break;
                    }
                    break;
                case 7: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    HuAudFXPlay(0);
                    lbl_1_bss_974->unk148--;
                    if ((s8)lbl_1_bss_974->unk148 < 0) {
                        lbl_1_bss_974->unk148 = 2;
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148 + 4][i];
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[i].x, pos[i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[i].x, 33.0f + pos[i].y);
                    }
                    lbl_1_bss_974->arrowTimer[2] = 8;
                    if (lbl_1_bss_974->arrowPrc[2] == 0) {
                        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8678, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 8: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    HuAudFXPlay(0);
                    lbl_1_bss_974->unk148++;
                    if ((s8)lbl_1_bss_974->unk148 >= 3) {
                        lbl_1_bss_974->unk148 = 0;
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148 + 4][i];
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[i].x, pos[i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[i].x, 33.0f + pos[i].y);
                    }
                    lbl_1_bss_974->arrowTimer[3] = 8;
                    if (lbl_1_bss_974->arrowPrc[3] == 0) {
                        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8944, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 9: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    HuAudFXPlay(0);
                    lbl_1_bss_974->unk148--;
                    if ((s8)lbl_1_bss_974->unk148 < 0) {
                        lbl_1_bss_974->unk148 = 3;
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148][i];
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[4 + i].x, pos[4 + i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[4 + i].x, 33.0f + pos[4 + i].y);
                    }
                    lbl_1_bss_974->arrowTimer[2] = 8;
                    if (lbl_1_bss_974->arrowPrc[2] == 0) {
                        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8678, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 10: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    HuAudFXPlay(0);
                    lbl_1_bss_974->unk148++;
                    if ((s8)lbl_1_bss_974->unk148 >= 4) {
                        lbl_1_bss_974->unk148 = 0;
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148][i];
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[4 + i].x, pos[4 + i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[4 + i].x, 33.0f + pos[4 + i].y);
                    }
                    lbl_1_bss_974->arrowTimer[3] = 8;
                    if (lbl_1_bss_974->arrowPrc[3] == 0) {
                        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8944, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 11: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    lbl_1_bss_974->unk148--;
                    if ((s8)lbl_1_bss_974->unk148 < 0) {
                        lbl_1_bss_974->unk148 = 5;
                    }
                    HuAudFXPlay(0);
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148 + 7][i];
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 2; i++) {
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprAttrReset(lbl_1_bss_974->grpGroup, n + 2, 4);
                        HuSprAttrReset(lbl_1_bss_974->grpGroup, n + 7, 4);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[8 + i].x, pos[8 + i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[8 + i].x, 33.0f + pos[8 + i].y);
                    }
                    for (i = 2; i < 4; i++) {
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, n + 2, 4);
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, n + 7, 4);
                    }
                    lbl_1_bss_974->arrowTimer[2] = 8;
                    if (lbl_1_bss_974->arrowPrc[2] == 0) {
                        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8678, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 12: {
                    MGFREE_VEC2 *pos;
                    s32 t;
                    s32 n;
                    s32 i;
                    HuAudFXPlay(0);
                    lbl_1_bss_974->unk148++;
                    if ((s8)lbl_1_bss_974->unk148 >= 6) {
                        lbl_1_bss_974->unk148 = 0;
                    }
                    for (i = 0; i < 4; i++) {
                        lbl_1_bss_974->order[i] = lbl_1_data_780[lbl_1_bss_974->unk148 + 7][i];
                    }
                    pos = lbl_1_data_6C8;
                    for (i = 0; i < 2; i++) {
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprAttrReset(lbl_1_bss_974->grpGroup, n + 2, 4);
                        HuSprAttrReset(lbl_1_bss_974->grpGroup, n + 7, 4);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 2, pos[8 + i].x, pos[8 + i].y);
                        HuSprPosSet(lbl_1_bss_974->grpGroup, n + 7, pos[8 + i].x, 33.0f + pos[8 + i].y);
                    }
                    for (i = 2; i < 4; i++) {
                        n = (s8)lbl_1_bss_974->order[i];
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, n + 2, 4);
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, n + 7, 4);
                    }
                    lbl_1_bss_974->arrowTimer[3] = 8;
                    if (lbl_1_bss_974->arrowPrc[3] == 0) {
                        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8944, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 13: {
                    s32 t;
                    s32 i;
                    lbl_1_bss_974->sub--;
                    if (GW_UNLOCKED(GwCommon.m562VeryHardUnlock) != 0) {
                        if ((s8)lbl_1_bss_974->sub < 0) {
                            lbl_1_bss_974->sub = 3;
                        }
                    } else if ((s8)lbl_1_bss_974->sub < 0) {
                        lbl_1_bss_974->sub = 2;
                    }
                    HuAudFXPlay(0);
                    for (i = 0; i < 4; i++) {
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
                    }
                    HuSprAttrReset(lbl_1_bss_974->grpGroup, (s8)lbl_1_bss_974->sub + 0xB, 4);
                    lbl_1_bss_974->arrowTimer[2] = 8;
                    if (lbl_1_bss_974->arrowPrc[2] == 0) {
                        lbl_1_bss_974->arrowPrc[2] = (u32)HuPrcChildCreate(fn_1_8C10, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 14: {
                    s32 t;
                    s32 i;
                    lbl_1_bss_974->sub++;
                    if (GW_UNLOCKED(GwCommon.m562VeryHardUnlock) != 0) {
                        if ((s8)lbl_1_bss_974->sub >= 4) {
                            lbl_1_bss_974->sub = 0;
                        }
                    } else if ((s8)lbl_1_bss_974->sub >= 3) {
                        lbl_1_bss_974->sub = 0;
                    }
                    HuAudFXPlay(0);
                    for (i = 0; i < 4; i++) {
                        HuSprAttrSet(lbl_1_bss_974->grpGroup, i + 0xB, 4);
                    }
                    HuSprAttrReset(lbl_1_bss_974->grpGroup, (s8)lbl_1_bss_974->sub + 0xB, 4);
                    lbl_1_bss_974->arrowTimer[3] = 8;
                    if (lbl_1_bss_974->arrowPrc[3] == 0) {
                        lbl_1_bss_974->arrowPrc[3] = (u32)HuPrcChildCreate(fn_1_8EDC, 200, 0x1000, 0, HuPrcCurrentGet());
                    }
                    t = 10;
                    while (t-- != 0) {
                        HuPrcVSleep();
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 15: {
                    s16 v;
                    s32 i;
                    float scale;
                    if ((s8)lbl_1_bss_974->sub > 0) {
                        HuAudFXPlay(0);
                        lbl_1_bss_974->sub--;
                        v = 3;
                        while (v-- != 0) {
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick1, v, 0.0f);
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick1, v + 3, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, v, 1.0f, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, v + 3, 0.9f, 0.9f);
                            if (v == (s8)lbl_1_bss_974->sub) {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x14], 7, 0xFF, 0xFF, 0xFF);
                            } else {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x14], 7, 0xA0, 0xA0, 0xA0);
                            }
                        }
                        fn_1_15B8();
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, 1.0f);
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub + 3, 0.0f);
                        for (i = 0; i <= 10; i++) {
                            scale = (float)i / 10.0f;
                            scale = sin(M_PI * scale / 2.0);
                            scale *= 0.1;
                            scale += 0.9;
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, scale, scale);
                            HuPrcVSleep();
                        }
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 16: {
                    s16 v;
                    s32 i;
                    float scale;
                    if ((s8)lbl_1_bss_974->sub < 2) {
                        HuAudFXPlay(0);
                        lbl_1_bss_974->sub++;
                        v = 3;
                        while (v-- != 0) {
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick1, v, 0.0f);
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick1, v + 3, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, v, 1.0f, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, v + 3, 0.9f, 0.9f);
                            if (v == (s8)lbl_1_bss_974->sub) {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x14], 7, 0xFF, 0xFF, 0xFF);
                            } else {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x14], 7, 0xA0, 0xA0, 0xA0);
                            }
                        }
                        fn_1_15B8();
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, 1.0f);
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub + 3, 0.0f);
                        for (i = 0; i <= 10; i++) {
                            scale = (float)i / 10.0f;
                            scale = sin(M_PI * scale / 2.0);
                            scale *= 0.1;
                            scale += 0.9;
                            HuSprScaleSet(lbl_1_bss_974->grpPick1, (s8)lbl_1_bss_974->sub, scale, scale);
                            HuPrcVSleep();
                        }
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 17: {
                    s16 v;
                    s32 i;
                    float scale;
                    if ((s8)lbl_1_bss_974->sub > 0) {
                        HuAudFXPlay(0);
                        lbl_1_bss_974->sub--;
                        v = 3;
                        while (v-- != 0) {
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick2, v, 0.0f);
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick2, v + 3, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, v, 1.0f, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, v + 3, 0.9f, 0.9f);
                            if (v == (s8)lbl_1_bss_974->sub) {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x17], 7, 0xFF, 0xFF, 0xFF);
                            } else {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x17], 7, 0xA0, 0xA0, 0xA0);
                            }
                        }
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, 1.0f);
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub + 3, 0.0f);
                        for (i = 0; i <= 10; i++) {
                            scale = (float)i / 10.0f;
                            scale = sin(M_PI * scale / 2.0);
                            scale *= 0.1;
                            scale += 0.9;
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, scale, scale);
                            HuPrcVSleep();
                        }
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 18: {
                    s16 v;
                    s32 i;
                    float scale;
                    if ((s8)lbl_1_bss_974->sub < 2) {
                        HuAudFXPlay(0);
                        lbl_1_bss_974->sub++;
                        v = 3;
                        while (v-- != 0) {
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick2, v, 0.0f);
                            HuSprTPLvlSet(lbl_1_bss_974->grpPick2, v + 3, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, v, 1.0f, 1.0f);
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, v + 3, 0.9f, 0.9f);
                            if (v == (s8)lbl_1_bss_974->sub) {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x17], 7, 0xFF, 0xFF, 0xFF);
                            } else {
                                HuWinMesPalSet(lbl_1_bss_974->win[v + 0x17], 7, 0xA0, 0xA0, 0xA0);
                            }
                        }
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, 1.0f);
                        HuSprTPLvlSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub + 3, 0.0f);
                        for (i = 0; i <= 10; i++) {
                            scale = (float)i / 10.0f;
                            scale = sin(M_PI * scale / 2.0);
                            scale *= 0.1;
                            scale += 0.9;
                            HuSprScaleSet(lbl_1_bss_974->grpPick2, (s8)lbl_1_bss_974->sub, scale, scale);
                            HuPrcVSleep();
                        }
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 19: {
                    s32 mgA = lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
                    MGDATA *mgP = &mgDataTbl[mgA];
                    s32 mgB = lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
                    s32 mgC = mgB + 0x1F5; // unused in the original too
                    switch (mgP->type) {
                        case 0:
                        case 3:
                        case 4:
                        case 7:
                        case 8:
                            break;
                        case 2:
                            fn_1_5A0C();
                            break;
                        case 1:
                            fn_1_5E04();
                            break;
                        case 6:
                            fn_1_6204();
                            break;
                        case 5:
                            fn_1_6660();
                            break;
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 20: {
                    s32 mg;
                    s32 n;
                    if (lbl_1_bss_974->entry[lbl_1_bss_974->cursor].unlocked == 0) {
                        mg = -1;
                    } else {
                        mg = lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
                    }
                    if (mg + 0x1F5 == 0x207) {
                        OSReport("519 Decide\n");
                        n = 3;
                        while (n-- != 0) {
                            HuWinDispOn(lbl_1_bss_974->win[n + 0x14]);
                        }
                        lbl_1_bss_974->sub = 0;
                        HuSprGrpPosSet(lbl_1_bss_974->grpPick1, lbl_1_data_628[0], lbl_1_data_628[1]);
                        fn_1_4D7C();
                    } else {
                        if (lbl_1_bss_974->entry[lbl_1_bss_974->cursor].unlocked == 0) {
                            mg = -1;
                        } else {
                            mg = lbl_1_bss_974->entry[lbl_1_bss_974->cursor].mgNo;
                        }
                        if (mg + 0x1F5 == 0x228) {
                            OSReport("552 Decide\n");
                            n = 3;
                            while (n-- != 0) {
                                HuWinDispOn(lbl_1_bss_974->win[n + 0x17]);
                            }
                            lbl_1_bss_974->sub = 0;
                            HuSprGrpPosSet(lbl_1_bss_974->grpPick2, lbl_1_data_628[0], lbl_1_data_628[1]);
                            fn_1_5058();
                        }
                    }
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
                case 21:
                    HuSprGrpPosSet(lbl_1_bss_974->grpGroup, lbl_1_data_608[2], lbl_1_data_608[3]);
                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 0, 1.0f);
                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 1, 1.0f);
                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 2, 0.0f);
                    HuSprTPLvlSet(lbl_1_bss_974->grpArrow, 3, 0.0f);
                    HuWinDispOff(lbl_1_bss_974->win[19]);
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                case 22: {
                    s32 n;
                    n = 3;
                    while (n-- != 0) {
                        HuWinDispOff(lbl_1_bss_974->win[n + 0x14]);
                    }
                    HuSprGrpPosSet(lbl_1_bss_974->grpPick1, lbl_1_data_628[2], lbl_1_data_628[3]);
                    n = 3;
                    while (n-- != 0) {
                        HuWinDispOff(lbl_1_bss_974->win[n + 0x17]);
                    }
                    HuSprGrpPosSet(lbl_1_bss_974->grpPick2, lbl_1_data_628[2], lbl_1_data_628[3]);
                    lbl_1_bss_974->mode = 1;
                    lbl_1_bss_974->step = 0;
                    break;
                }
            }
        }
        HuPrcVSleep();
    }
}

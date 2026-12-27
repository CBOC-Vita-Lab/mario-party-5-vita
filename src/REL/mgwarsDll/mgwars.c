#include "REL/mgwarsDll.h"

#define HuAudSStreamPauseFadeOut HuAudSStreamPauseFadeOut_hdr
#include "game/audio.h"
#undef HuAudSStreamPauseFadeOut
// TODO(shared header): game/audio.h declares HuAudSStreamPauseFadeOut with an s16 stream number; the original passes an int without sign extension
void HuAudSStreamPauseFadeOut(int streamNo, BOOL pause, s32 speed);
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamemes.h"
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
#include "string.h"

typedef void (*VoidFunc)(void);
extern const VoidFunc _ctors[];
extern const VoidFunc _dtors[];

s16 fn_1_50C(void);
void fn_1_520(void);
u8 fn_1_5C4(void);
s16 fn_1_5D8(void);
s8 fn_1_5EC(s8 *arg0);
s8 fn_1_638(void);
void fn_1_64C(u32 arg0);
void fn_1_668(u32 arg0);
u32 fn_1_684(u32 arg0);
void fn_1_6F4(u32 arg0);
void fn_1_728(u32 arg0);
void fn_1_A0(u8 *arg0, s32 arg1);
void fn_1_164(s32 *arg0, s32 *arg1, s32 arg2);
s32 fn_1_21C(float *arg0, float arg1, float arg2);
void fn_1_328(void);
void fn_1_404(s32 arg0);
void fn_1_498(void);
void fn_1_568(void);
void fn_1_69C(u32 arg0);
void fn_1_6BC(u32 arg0);
s32 fn_1_6DC(u32 arg0);
s32 fn_1_7A0(u32 arg0);
void ObjectSetup(void);
void fn_1_7FC(void (*arg0)(void));
void fn_1_83C(s16 arg0, float arg1, s32 arg2);
void fn_1_8C8(void);
void fn_1_9F4(s32 arg0);
void fn_1_A30(s32 arg0, s32 arg1);
void fn_1_A84(s32 arg0, s32 arg1);
void fn_1_AD8(s32 arg0, float arg1, float arg2);
s16 fn_1_B34(s32 arg0, s32 arg1);
s32 fn_1_C04(s32 arg0, s32 arg1, s32 arg2);
void fn_1_DA8(void);
void fn_1_E8C(void);
void fn_1_F14(void);
void fn_1_F94(void);
void fn_1_FD0(void);
void fn_1_1050(void);
void fn_1_108C(void);
void fn_1_110C(void);
void fn_1_1148(void);
void fn_1_11AC(void);
void fn_1_11E8(s16 layerNo);
void fn_1_12AC(s32 arg0);
void fn_1_13FC(void);
void fn_1_1778(MGWARS_PLAYER *arg0, s32 arg1);
void fn_1_182C(void);
void fn_1_189C(s32 arg0, s32 arg1);
void fn_1_195C(void);
void fn_1_1A80(void);
s32 fn_1_2F28(s32 arg0, s32 arg1, s32 arg2);
s32 fn_1_3458(s32 arg0, s32 arg1);
s32 fn_1_34FC(s32 arg0);
void fn_1_F068(void);
void fn_1_F808(s32 arg0);
void fn_1_F828(s32 arg0);
void fn_1_F848(s32 arg0, s32 arg1);
void fn_1_F860(void);
void fn_1_F884(void);
void fn_1_E2D0(void);
void fn_1_E36C(void);
void fn_1_E3C8(void);
void fn_1_E450(void);
void fn_1_E4D8(void);
void fn_1_E560(void);
void fn_1_E5E8(void);
void fn_1_E674(void);
void fn_1_E6FC(void);
void fn_1_E784(void);
void fn_1_E87C(void);
void fn_1_E908(void);
void fn_1_E9A0(void);
void fn_1_E9FC(void);
void fn_1_EA84(void);
void fn_1_EB5C(void);
void fn_1_EBB8(void);
void fn_1_EC1C(void);
void fn_1_ECA0(void);
void fn_1_EED8(void);
void fn_1_3554(s32 arg0);
void fn_1_37D4(void);
void fn_1_3AF0(s32 arg0);
void fn_1_3D38(s32 arg0, s32 arg1);
void fn_1_4170(s32 arg0);
void fn_1_4534(s32 arg0, s32 arg1);
void fn_1_4958(void);
void fn_1_4BC4(void);
void fn_1_4E94(void);
void fn_1_4EE8(void);
void fn_1_50DC(void);
void fn_1_5130(void);
void fn_1_57C0(s32 arg0, s32 arg1);
void fn_1_5B7C(void);
void fn_1_5EB0(HuVecF arg0, f32 farg0);
void fn_1_6068(void);
void fn_1_6130(void);
void fn_1_61D4(void);
void fn_1_6318(void);
void fn_1_6444(void);
void fn_1_6A14(void);
void fn_1_6F54(void);
void fn_1_6FA8(s32 arg0, f32 farg0);
void fn_1_7034(void);
void fn_1_7138(s32 arg0);
void fn_1_71C0(void);
void fn_1_721C(void);
void fn_1_728C(void);
void fn_1_796C(void);
void fn_1_7CC8(void);
void fn_1_7E30(void);
void fn_1_8C80(void);
void fn_1_8D9C(s32 arg0);
void fn_1_8DF0(void);
void fn_1_9BC8(void);
void fn_1_B614(void);
void fn_1_C19C(void);
void fn_1_C620(void);

// ---- data (in original order) ----
MGWARS_MG_ENTRY lbl_1_data_0[MGWARS_MG_MAX] = {
    { 0xF, 0x1F5, 0 }, { 0x10, 0x1F6, 0 }, { 0x11, 0x1F7, 0 }, { 0x12, 0x1F8, 0 }, { 0x4A, 0x233, 0 }, { 0x4B, 0x234, 0 },
    { 0x4C, 0x235, 0 }, { 0x57, 0x240, 0 }, { 0x13, 0x1F9, 0 }, { 0x14, 0x1FA, 0 }, { 0x15, 0x1FB, 0 }, { 0x17, 0x1FD, 0 },
    { 0x18, 0x1FE, 0 }, { 0x59, 0x243, 0 }, { 0x19, 0x1FF, 0 }, { 0x1A, 0x200, 0 }, { 0x1B, 0x201, 0 }, { 0x1C, 0x202, 0 },
    { 0x1D, 0x203, 0 }, { 0x4D, 0x236, 0 }, { 0x31, 0x217, 0 }, { 0x32, 0x218, 0 }, { 0x33, 0x219, 0 }, { 0x34, 0x21A, 0 },
    { 0x35, 0x21B, 0 }, { 0x36, 0x21C, 0 },
};
unsigned int lbl_1_data_9C[5] = { 0x8C0000, 0x8C0006, 0x8C0007, 0x8C0001, 0 };
HuVecF lbl_1_data_B0[4] = {
    { -340.0f, 50.0f, -290.0f },
    { 340.0f, 50.0f, -290.0f },
    { -340.0f, 50.0f, 290.0f },
    { 340.0f, 50.0f, 290.0f },
};
HuVecF lbl_1_data_E0[18] = {
    { 0.0f, 120.0f, -290.0f }, { -440.0f, 120.0f, -220.0f }, { 240.0f, 120.0f, -220.0f }, { -440.0f, 120.0f, 350.0f },
    { 240.0f, 120.0f, 350.0f }, { -230.0f, 120.0f, -150.0f }, { 180.0f, 120.0f, -150.0f }, { -440.0f, 120.0f, 200.0f },
    { 130.0f, 120.0f, 380.0f }, { -200.0f, 120.0f, -220.0f }, { 200.0f, 120.0f, -220.0f }, { -200.0f, 120.0f, 350.0f },
    { 200.0f, 120.0f, 350.0f }, { 0.0f, 930.0f, 0.0f }, { -440.0f, 930.0f, -220.0f }, { 240.0f, 930.0f, -220.0f },
    { -440.0f, 930.0f, 350.0f }, { 240.0f, 930.0f, 350.0f },
};
HuVecF lbl_1_data_1B8[4] = {
    { -340.0f, 0.0f, -290.0f },
    { 340.0f, 0.0f, -290.0f },
    { -340.0f, 0.0f, 290.0f },
    { 340.0f, 0.0f, 290.0f },
};
HuVecF lbl_1_data_1E8[MGWARS_TILE_MAX] = {
    { -160.0f, 0.0f, -280.0f }, { 0.0f, 0.0f, -280.0f }, { 160.0f, 0.0f, -280.0f }, { -240.0f, 0.0f, -140.0f },
    { -80.0f, 0.0f, -140.0f }, { 80.0f, 0.0f, -140.0f }, { 240.0f, 0.0f, -140.0f }, { -320.0f, 0.0f, 0.0f },
    { -160.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 160.0f, 0.0f, 0.0f }, { 320.0f, 0.0f, 0.0f },
    { -240.0f, 0.0f, 140.0f }, { -80.0f, 0.0f, 140.0f }, { 80.0f, 0.0f, 140.0f }, { 240.0f, 0.0f, 140.0f },
    { -160.0f, 0.0f, 280.0f }, { 0.0f, 0.0f, 280.0f }, { 160.0f, 0.0f, 280.0f },
};
HuVecF lbl_1_data_2CC = { 0.0f, 300.0f, -530.0f };
typedef struct MgwarsTileAdj_s {
    s8 adj[6]; // neighbouring tile numbers (0xFF = none)
    s8 owner; // owning player (-1 = none)
    s8 unk7; // mark used while checking captures (-1 = none)
    s8 unk8;
    s8 unk9;
} MGWARS_TILE_ADJ;
MGWARS_TILE_ADJ lbl_1_data_2D8[MGWARS_TILE_MAX] = {
    { { 0xFF, 1, 4, 3, 0xFF, 0xFF }, -1, -1, 0, 0 }, { { 0xFF, 2, 5, 4, 0, 0xFF }, -1, -1, 0, 0 },
    { { 0xFF, 0xFF, 6, 5, 1, 0xFF }, -1, -1, 0, 0 }, { { 0, 4, 8, 7, 0xFF, 0xFF }, -1, -1, 0, 0 },
    { { 1, 5, 9, 8, 3, 0 }, -1, -1, 0, 0 }, { { 2, 6, 0xA, 9, 4, 1 }, -1, -1, 0, 0 },
    { { 0xFF, 0xFF, 0xB, 0xA, 5, 2 }, -1, -1, 0, 0 }, { { 3, 8, 0xC, 0xFF, 0xFF, 0xFF }, -1, -1, 0, 0 },
    { { 4, 9, 0xD, 0xC, 7, 3 }, -1, -1, 0, 0 }, { { 5, 0xA, 0xE, 0xD, 8, 4 }, -1, -1, 0, 0 },
    { { 6, 0xB, 0xF, 0xE, 9, 5 }, -1, -1, 0, 0 }, { { 0xFF, 0xFF, 0xFF, 0xF, 0xA, 6 }, -1, -1, 0, 0 },
    { { 8, 0xD, 0x10, 0xFF, 0xFF, 7 }, -1, -1, 0, 0 }, { { 9, 0xE, 0x11, 0x10, 0xC, 8 }, -1, -1, 0, 0 },
    { { 0xA, 0xF, 0x12, 0x11, 0xD, 9 }, -1, -1, 0, 0 }, { { 0xB, 0xFF, 0xFF, 0x12, 0xE, 0xA }, -1, -1, 0, 0 },
    { { 0xD, 0x11, 0xFF, 0xFF, 0xFF, 0xC }, -1, -1, 0, 0 }, { { 0xE, 0x12, 0xFF, 0xFF, 0x10, 0xD }, -1, -1, 0, 0 },
    { { 0xF, 0xFF, 0xFF, 0xFF, 0x11, 0xE }, -1, -1, 0, 0 },
};
HuVecF lbl_1_data_398[4] = {
    { -340.0f, 50.0f, 300.0f },
    { 340.0f, 50.0f, 300.0f },
    { -340.0f, 50.0f, 880.0f },
    { 340.0f, 50.0f, 880.0f },
};
float lbl_1_data_3C8[13] = { -5.0f, -5.0f, 0.0f, -10.0f, -20.0f, -5.0f, -10.0f, 0.0f, -15.0f, -40.0f, -40.0f, -40.0f, -40.0f };
s32 lbl_1_data_3FC[10][7] = {
    { 0x1F8, 0x1FB, 0x200, 0x1F6, 0x200, 0x1FA, 0x1F8 },
    { 0x1E4, 0x1E7, 0x1EC, 0x1E2, 0x1EC, 0x1E6, 0x1E4 },
    { 0x25C, 0x25F, 0x264, 0x25A, 0x264, 0x25E, 0x25C },
    { 0x2AC, 0x2AF, 0x2B4, 0x2AA, 0x2B4, 0x2AE, 0x2AC },
    { 0x284, 0x287, 0x28C, 0x282, 0x28C, 0x286, 0x284 },
    { 0x1BC, 0x1BF, 0x1C4, 0x1BA, 0x1C4, 0x1BE, 0x1BC },
    { 0x298, 0x29B, 0x2A0, 0x296, 0x2A0, 0x29A, 0x298 },
    { 0x1D0, 0x1D3, 0x1D8, 0x1CE, 0x1D8, 0x1D2, 0x1D0 },
    { 0x270, 0x273, 0x278, 0x26E, 0x278, 0x272, 0x270 },
    { 0x234, 0x237, 0x23C, 0x232, 0x23C, 0x236, 0x234 },
};

MGWARS_WORK *lbl_1_bss_0;
MGWARS_MODE *lbl_1_bss_4;
MGWARS_WORK lbl_1_bss_8;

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

void fn_1_A0(u8 *arg0, s32 arg1)
{
    u8 sp8[256];
    s32 i;
    s32 j;
    s32 r;

    for (i = arg1; i-- != 0;) {
        sp8[i] = arg0[i];
    }
    for (i = arg1; i-- != 0;) {
        if (i != 0) {
            r = frandmod(i + 1);
        } else {
            r = 0;
        }
        arg0[i] = sp8[r];
        for (j = 0; j <= i; j++) {
            if (j != r) {
                if (j > r) {
                    sp8[j - 1] = sp8[j];
                }
            }
        }
    }
}

void fn_1_164(s32 *arg0, s32 *arg1, s32 arg2)
{
    s32 i;
    s32 j;
    s32 tmp;
    s32 tmp2;

    for (i = 0; i < arg2 - 1; i++) {
        for (j = i + 1; j < arg2; j++) {
            if (arg0[i] > arg0[j]) {
                tmp = arg0[i];
                arg0[i] = arg0[j];
                arg0[j] = tmp;
                if (arg1 != 0) {
                    tmp2 = arg1[i];
                    arg1[i] = arg1[j];
                    arg1[j] = tmp2;
                }
            }
        }
    }
}

// NONMATCHING: the original inlines fmod/fabs with extra float temporaries (register allocation differs)
s32 fn_1_21C(float *arg0, float arg1, float arg2)
{
    float diff;

    diff = (float)fmod((double)(*arg0 - arg1), 180.0);
    if (fabsf(diff) < arg2) {
        *arg0 = arg1;
        return 1;
    }
    if (diff > 0.0f) {
        diff -= arg2;
    } else {
        diff += arg2;
    }
    *arg0 = arg1 + diff;
    return 0;
}

void fn_1_328(void)
{
    OSTick start;
    s32 statId;

    lbl_1_bss_0->unk370 = 0;
    start = OSGetTick();
    statId = HuDataDirReadAsync(mgDataTbl[lbl_1_bss_0->unk374].dataDir);
    while (HuDataGetAsyncStat(statId) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->unk370 = 1;
    OSReport("Load Time:%d\n", OSTicksToMilliseconds(OSGetTick() - start));
    OSReport("Finished!\n");
    HuPrcEnd();
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_404(s32 arg0)
{
    lbl_1_bss_0->unk374 = arg0;
    HuDataDirClose(0x9B0000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    if (fn_1_684(4) == 0) {
        HuPrcChildCreate(fn_1_328, 200, 0x3000, 0, HuPrcCurrentGet());
        return;
    }
    lbl_1_bss_0->unk370 = 1;
}

void fn_1_498(void)
{
    fn_1_C04(lbl_1_bss_0->unk360, lbl_1_bss_0->unk364, lbl_1_bss_0->unk368);
    lbl_1_bss_0->unk360 = -1;
    HuPrcEnd();
}

s16 fn_1_50C(void)
{
    return lbl_1_bss_0->winId;
}

void fn_1_520(void)
{
    if (fn_1_684(0x40) == 0) {
        fn_1_64C(0x40);
        HuWinExOpen(lbl_1_bss_0->winId);
    }
}

void fn_1_568(void)
{
    if (fn_1_684(0x40) != 0) {
        fn_1_668(0x40);
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
}

u8 fn_1_5C4(void)
{
    return lbl_1_bss_0->unk8;
}

s16 fn_1_5D8(void)
{
    return lbl_1_bss_0->unkA;
}

s8 fn_1_5EC(s8 *arg0)
{
    memcpy(arg0, lbl_1_bss_0->order, 4);
    return lbl_1_bss_0->unk18;
}

s8 fn_1_638(void)
{
    return lbl_1_bss_0->unk19;
}

void fn_1_64C(u32 arg0)
{
    lbl_1_bss_0->flags |= arg0;
}

void fn_1_668(u32 arg0)
{
    lbl_1_bss_0->flags &= ~arg0;
}

u32 fn_1_684(u32 arg0)
{
    return lbl_1_bss_0->flags & arg0;
}

void fn_1_69C(u32 arg0)
{
    lbl_1_bss_4->unk3 |= arg0;
}

void fn_1_6BC(u32 arg0)
{
    lbl_1_bss_4->unk3 &= ~arg0;
}

s32 fn_1_6DC(u32 arg0)
{
    return lbl_1_bss_4->unk3 & arg0;
}

void fn_1_6F4(u32 arg0)
{
    lbl_1_bss_0->flags &= ~0x10000;
    lbl_1_bss_0->flags2 |= arg0;
}

void fn_1_728(u32 arg0)
{
    while (lbl_1_bss_0->flags & 0x10000) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flags |= 0x10000;
    lbl_1_bss_0->flags2 &= ~arg0;
}

s32 fn_1_7A0(u32 arg0)
{
    return lbl_1_bss_0->flags2 & arg0;
}

void ObjectSetup(void)
{
    _SetFlag(0xB);
    HuPrcChildCreate(fn_1_8C8, 200, 0x3000, 0, HuPrcCurrentGet());
}

void fn_1_7FC(void (*arg0)(void))
{
    HuPrcChildCreate(arg0, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_83C(s16 arg0, float arg1, s32 arg2)
{
    lbl_1_bss_0->unk360 = arg0;
    lbl_1_bss_0->unk364 = arg1;
    lbl_1_bss_0->unk368 = arg2;
    HuPrcChildCreate(fn_1_498, 100, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_8C8(void)
{
    s32 loopF;
    OMOVLHIS *his;
    s32 setupF;
    s32 stepF;

    his = omOvlHisGet(0);
    fn_1_728C();
    loopF = 1;
    setupF = 0;
    while (loopF != 0) {
        stepF = 1;
        switch (his->evtno) {
            case 0:
                fn_1_7E30();
                setupF = 0;
                break;
            case 1:
                fn_1_8DF0();
                if ((lbl_1_bss_0->flags & 8) == 0) {
                    fn_1_9BC8();
                    if ((u32)(lbl_1_bss_4->unk3 & 4) != 0) {
                        stepF = 0;
                    }
                }
                break;
            case 2:
                fn_1_C620();
                stepF = 0;
                break;
            case 3:
                stepF = 0;
                loopF = 0;
                break;
        }
        if (setupF == 0) {
            fn_1_796C();
            setupF = 1;
        }
        if (stepF != 0) {
            fn_1_B614();
            fn_1_C19C();
        }
    }
    fn_1_7CC8();
    omOvlReturnEx(1, 1);
    HuPrcEnd();
}

void fn_1_9F4(s32 arg0)
{
    while (arg0-- != 0) {
        HuPrcVSleep();
    }
}

void fn_1_A30(s32 arg0, s32 arg1)
{
    WipeCreate(1, arg0, arg1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_A84(s32 arg0, s32 arg1)
{
    WipeCreate(2, arg0, arg1);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
}

void fn_1_AD8(s32 arg0, float arg1, float arg2)
{
    Hu3DMotionStartEndSet(arg0, arg1, arg2);
    Hu3DMotionTimeSet(arg0, arg1);
}

s16 fn_1_B34(s32 arg0, s32 arg1)
{
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[arg0 + 6], 1);
    lbl_1_bss_0->mdl[arg0 + 6] = lbl_1_bss_0->tileMdl[arg0].mdl[arg1];
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[arg0 + 6], 1);
    return lbl_1_bss_0->mdl[arg0 + 6];
}

s32 fn_1_C04(s32 arg0, s32 arg1, s32 arg2)
{
    HSFMOTION *motion;
    HU3DMODEL *modelP;
    HU3DMOTION *motP;
    HSFDATA *hsfP;

    if (lbl_1_bss_0->unk4 == arg0) {
        return 0;
    }
    lbl_1_bss_0->unk360 = arg0;
    if (arg1 != 0) {
        CamMotionEx2(lbl_1_bss_0->mdl[arg0], 2, arg1, arg2);
    } else {
        modelP = &Hu3DData[lbl_1_bss_0->mdl[arg0]];
        motP = &Hu3DMotion[modelP->motId];
        hsfP = motP->hsf;
        motion = hsfP->motion;
        if (motion->maxTime < 9.0f) {
            CamMotionEx2(lbl_1_bss_0->mdl[arg0], 2, motion->maxTime, arg2);
        } else {
            CamMotionEx2(lbl_1_bss_0->mdl[arg0], 2, 1.0f, arg2);
        }
    }
    lbl_1_bss_0->unk360 = -1;
    lbl_1_bss_0->unk4 = arg0;
    return 1;
}

void fn_1_DA8(void)
{
    Vec sp20;
    Vec sp14;
    Vec sp8;

    Hu3DCameraPosGet(2, &sp8, &sp14, &sp20);
    sp8.z -= 40.0f;
    Hu3DModelPosSetV(lbl_1_bss_0->mdl[0x3B], (HuVecF *)&sp8);
    while (lbl_1_bss_0->flags & 0x100) {
        if (lbl_1_bss_0->unk360 >= 0) {
            Hu3DCameraPosGet(2, &sp8, &sp14, &sp20);
            sp8.z -= 40.0f;
            Hu3DModelPosSetV(lbl_1_bss_0->mdl[0x3B], (HuVecF *)&sp8);
        }
        HuPrcVSleep();
    }
    HuPrcEnd();
}

void fn_1_E8C(void)
{
    lbl_1_bss_0->flags |= 0x100;
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3B], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3B], 1);
    HuPrcChildCreate(fn_1_DA8, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_F14(void)
{
    s32 i;
    s32 j;

    for (i = 120; i-- != 0;) {
        HuPrcVSleep();
    }
    HuAudJinglePlay(0x86);
    for (j = 150; j-- != 0;) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->unk378 = HuAudBGMPlay(0x52);
    HuPrcEnd();
}

void fn_1_F94(void)
{
    HuPrcChildCreate(fn_1_F14, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_FD0(void)
{
    s32 i;
    s32 j;

    for (i = 120; i-- != 0;) {
        HuPrcVSleep();
    }
    HuAudJinglePlay(0x80);
    for (j = 150; j-- != 0;) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->unk378 = HuAudBGMPlay(0x52);
    HuPrcEnd();
}

void fn_1_1050(void)
{
    HuPrcChildCreate(fn_1_FD0, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_108C(void)
{
    s32 i;

    HuAudSStreamPauseFadeOut(lbl_1_bss_0->unk378, 1, 100);
    HuAudJinglePlay(0x88);
    for (i = 280; i-- != 0;) {
        HuPrcVSleep();
    }
    HuAudSStreamPauseFadeOut(lbl_1_bss_0->unk378, 0, 1000);
    HuPrcEnd();
}

void fn_1_110C(void)
{
    HuPrcChildCreate(fn_1_108C, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_1148(void)
{
    s32 i;

    HuAudJinglePlay(0x81);
    for (i = 300; i-- != 0;) {
        HuPrcVSleep();
    }
    HuAudSStreamPauseFadeOut(lbl_1_bss_0->unk378, 0, 1000);
    HuPrcEnd();
}

void fn_1_11AC(void)
{
    HuPrcChildCreate(fn_1_1148, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_11E8(s16 layerNo)
{
    if (Hu3DCameraBit == 1) {
        Hu3DFbCopyExec(lbl_1_bss_0->unk394, lbl_1_bss_0->unk398, lbl_1_bss_0->unk39C, lbl_1_bss_0->unk3A0, GX_TF_RGB5A3, 0, lbl_1_bss_0->unk390->bmp->data);
    }
}

void fn_1_12AC(s32 arg0)
{
    s32 i;

    Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[arg0].x, lbl_1_bss_0->camPos[arg0].y, lbl_1_bss_0->camPos[arg0].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[arg0].x, lbl_1_bss_0->camTarget[arg0].y, lbl_1_bss_0->camTarget[arg0].z);
    for (i = 4; i-- != 0;) {
        if (i == arg0) {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 3);
        } else {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 2);
        }
    }
}

void fn_1_13FC(void)
{
    s32 i;

    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 6000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 640, 480);
    lbl_1_bss_0->unk394 = 192.0f;
    lbl_1_bss_0->unk398 = 100.0f;
    lbl_1_bss_0->unk39C = 256.0f;
    lbl_1_bss_0->unk3A0 = 256.0f;
    Hu3DZClearLayerSet(0xF);
    if (lbl_1_bss_0->unk390 == 0) {
        lbl_1_bss_0->unk390 = HuSprAnimMake(0x100, 0x100, 2);
        lbl_1_bss_0->unk390->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_0->unk390->bmp->dataSize, 0x10000000);
        memset(lbl_1_bss_0->unk390->bmp->data, 0, lbl_1_bss_0->unk390->bmp->dataSize);
    }
    Hu3DLayerHookSet(6, fn_1_11E8);
    Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[0].x, lbl_1_bss_0->camPos[0].y, lbl_1_bss_0->camPos[0].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[0].x, lbl_1_bss_0->camTarget[0].y, lbl_1_bss_0->camTarget[0].z);
    for (i = 4; i-- != 0;) {
        if (i == 0) {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 3);
        } else {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 2);
        }
    }
    HuPrcVSleep();
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x39], 1);
    if (lbl_1_bss_0->unk124 >= 0) {
        Hu3DAnimKill(lbl_1_bss_0->unk124);
    }
    lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->unk390, lbl_1_bss_0->mdl[0x39], "mg_shot");
}

void fn_1_1778(MGWARS_PLAYER *arg0, s32 arg1)
{
    switch (arg0->playerNo) {
        case 2:
        case 0:
            HuAudFXPlayPan(lbl_1_data_3FC[arg0->charNo][arg1], 0x28);
            return;
        case 1:
        case 3:
            HuAudFXPlayPan(lbl_1_data_3FC[arg0->charNo][arg1], 0x58);
    }
}

void fn_1_182C(void)
{
    while (lbl_1_bss_0->unk388-- != 0) {
        HuPrcVSleep();
    }
    HuAudFXStop(lbl_1_bss_0->unk384);
    lbl_1_bss_0->unk384 = -1;
    HuPrcEnd();
}

void fn_1_189C(s32 arg0, s32 arg1)
{
    if (lbl_1_bss_0->unk384 >= 0) {
        HuAudFXStop(lbl_1_bss_0->unk384);
        HuPrcKill(lbl_1_bss_0->unk38C);
    }
    lbl_1_bss_0->unk384 = HuAudFXPlay(arg0);
    lbl_1_bss_0->unk388 = arg1;
    lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 100, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_195C(void)
{
    Hu3DCameraKill(1);
    Hu3DLayerHookSet(0xF, NULL);
    Hu3DLayerHookSet(6, NULL);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x39], 1);
    if (lbl_1_bss_0->bgAnim[lbl_1_bss_0->unk120 / 2] != 0) {
        if (lbl_1_bss_0->unk124 >= 0) {
            Hu3DAnimKill(lbl_1_bss_0->unk124);
        }
        lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->bgAnim[lbl_1_bss_0->unk120 / 2], lbl_1_bss_0->mdl[0x39], "mg_shot");
    }
}

// NONMATCHING: the original inlines fn_1_C04 here and keeps extra register copies; local layout differs
void fn_1_1A80(void)
{
    s32 i;
    s16 tmp;
    s32 j;
    s16 mdlId;

    lbl_1_bss_0->mdl[0x0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0002, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0003, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0004, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0005, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x34] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000B, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x35] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000C, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x36] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000D, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x37] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000E, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x38] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x39] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B000A, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x40] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0017, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3B] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0012, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3C] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0013, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3D] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0014, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3E] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0015, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x3F] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0016, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x5] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0008, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x2C] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001D, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x2D] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001E, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x2E] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001F, 0x10000000, HEAP_MODEL));
    lbl_1_bss_0->mdl[0x2F] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0020, 0x10000000, HEAP_MODEL));
    switch (GwCommon.languageNo) {
    case 0:
        lbl_1_bss_0->mdl[0x3A] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0010, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[0x4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0006, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[0x41] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0007, 0x10000000, HEAP_MODEL));
        break;
    case 1:
        lbl_1_bss_0->mdl[0x3A] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B003D, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[0x4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B003E, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[0x41] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B003F, 0x10000000, HEAP_MODEL));
        break;
    }
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x0], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x1], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x2], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x4], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x5], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x39], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3A], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x40], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x41], 0);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3B], 1);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3C], 7);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3D], 4);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3E], 4);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x3F], 4);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x2C], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x2D], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x2E], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x2F], 2);
    Hu3DModelLayerSet(lbl_1_bss_0->mdl[0x38], 3);
    Hu3DModelLightInfoSet(lbl_1_bss_0->mdl[0x0], 1);
    *(HuVecF *)&lbl_1_bss_0->unk3A4 = lbl_1_data_1E8[9];
    Hu3DModelPosSet(lbl_1_bss_0->mdl[0x39], lbl_1_data_2CC.x, lbl_1_data_2CC.y, lbl_1_data_2CC.z);
    Hu3DModelPosSet(lbl_1_bss_0->mdl[0x38], lbl_1_bss_0->unk3A4, 20.0f + lbl_1_bss_0->unk3A8, lbl_1_bss_0->unk3AC);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x0], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x1], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x2], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x4], 0x40000003);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x4], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x5], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x5], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x38], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x38], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x39], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x39], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3A], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3A], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x40], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x40], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x41], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x41], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3B], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3B], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3C], 0x40000001);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3C], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3D], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3D], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3E], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3E], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3F], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3F], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x2C], 0x40000003);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x2D], 0x40000003);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x2E], 0x40000003);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x2F], 0x40000003);
    mdlId = lbl_1_bss_0->mdl[0x3];
    Hu3DMotionStartEndSet(mdlId, 0.0f, 180.0f);
    Hu3DMotionTimeSet(mdlId, 0.0f);
    lbl_1_bss_0->mdl[0x42] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0021, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x43] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0022, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x44] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0023, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x45] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0024, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x46] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0025, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x47] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0026, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x48] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0027, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x49] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0028, 0x10000000, HEAP_MODEL)), 2);
    lbl_1_bss_0->mdl[0x4A] = Hu3DModelCameraCreate(Hu3DMotionCreate(HuDataSelHeapReadNum(0x9B0029, 0x10000000, HEAP_MODEL)), 2);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x42], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x43], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x44], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x45], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x46], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x47], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x48], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x49], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x4A], 0x40000002);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x42]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x43]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x44]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x45]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x46]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x47]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x48]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x49]);
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x4A]);
    fn_1_C04(0x42, 0, 2);
    for (i = 4; i-- != 0;) {
        tmp = lbl_1_bss_0->mdl[i + 0x34];
        Hu3DModelPosSet(tmp, lbl_1_bss_0->unk3A4, lbl_1_bss_0->unk3A8, lbl_1_bss_0->unk3AC);
        Hu3DModelLayerSet(tmp, 1);
        Hu3DModelAttrSet(tmp, 0x40000001);
        Hu3DModelAttrSet(tmp, 1);
    }
    for (i = 0; i < 0x13; i++) {
        lbl_1_bss_0->tileMdl[i].mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0019, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->tileMdl[i].mdl[1] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001A, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->tileMdl[i].mdl[2] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001B, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->tileMdl[i].mdl[3] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B001C, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->tileMdl[i].mdl[4] = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0018, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[0];
        for (j = 5; j-- != 0;) {
            tmp = lbl_1_bss_0->tileMdl[i].mdl[j];
            Hu3DModelPosSet(tmp, lbl_1_data_1E8[i].x, lbl_1_data_1E8[i].y, lbl_1_data_1E8[i].z);
            Hu3DModelLayerSet(tmp, 2);
            Hu3DModelAttrSet(tmp, 1);
            Hu3DModelAttrSet(tmp, 0x40000001);
        }
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
    }
    for (i = 0; i < 0x13; i++) {
        tmp = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0011, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[i + 0x19] = tmp;
        Hu3DModelPosSet(tmp, lbl_1_data_1E8[i].x, lbl_1_data_1E8[i].y, lbl_1_data_1E8[i].z);
        Hu3DModelLayerSet(tmp, 2);
        Hu3DModelAttrSet(tmp, 1);
        Hu3DModelAttrSet(tmp, 0x40000001);
    }
    for (i = 0; i < 4; i++) {
        tmp = Hu3DModelCreate(HuDataSelHeapReadNum(0x9B0009, 0x10000000, HEAP_MODEL));
        lbl_1_bss_0->mdl[i + 0x30] = tmp;
        Hu3DModelPosSet(tmp, lbl_1_data_1B8[i].x, lbl_1_data_1B8[i].y, lbl_1_data_1B8[i].z);
        Hu3DModelLayerSet(tmp, 4);
        Hu3DModelAttrSet(tmp, 1);
        Hu3DModelAttrSet(tmp, 0x40000001);
    }
    for (i = 0x4B; i-- != 0;) {
        switch (i) {
            case 2:
            case 3:
                Hu3DModelCameraSet(lbl_1_bss_0->mdl[i], 3);
                break;
            default:
                Hu3DModelCameraSet(lbl_1_bss_0->mdl[i], 2);
                break;
        }
    }
}

// NONMATCHING: the original inlines this recursion with its return values spilled to the stack
s32 fn_1_2F28(s32 arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg0 < 0) {
        return 0;
    }
    if (lbl_1_data_2D8[arg0].owner < 0) {
        return 0;
    }
    if (arg1 == lbl_1_data_2D8[arg0].owner) {
        return 1;
    }
    ret = fn_1_2F28(lbl_1_data_2D8[arg0].adj[arg2], arg1, arg2);
    if (ret != 0) {
        lbl_1_data_2D8[arg0].unk7 = arg1;
        return ret + 1;
    }
    return 0;
}

s32 fn_1_3458(s32 arg0, s32 arg1)
{
    s32 total;
    s32 dir;
    s32 ret;

    lbl_1_data_2D8[arg0].unk7 = arg1;
    total = 0;
    for (dir = 6; dir-- != 0;) {
        ret = fn_1_2F28(lbl_1_data_2D8[arg0].adj[dir], arg1, dir);
        if (ret != 0) {
            total += ret - 1;
        }
    }
    return total;
}

s32 fn_1_34FC(s32 arg0)
{
    if (arg0 < 0) {
        return 0;
    }
    if (lbl_1_data_2D8[arg0].owner >= 0) {
        return 1;
    }
    lbl_1_data_2D8[arg0].unk8 = 1;
    return 0;
}

#define MGWARS_TILE_MARK(idx, k, n) \
    n = lbl_1_data_2D8[idx].adj[k]; \
    if (n >= 0 && lbl_1_data_2D8[n].owner < 0) { \
        lbl_1_data_2D8[n].unk8 = 1; \
    }

void fn_1_3554(s32 arg0)
{
    s32 n0;
    s32 n1;
    s32 n2;
    s32 n3;
    s32 n4;
    s32 n5;

    if (arg0 < 0 || lbl_1_data_2D8[arg0].unk9 != 0) {
        return;
    }
    lbl_1_data_2D8[arg0].unk9 = 1;
    MGWARS_TILE_MARK(arg0, 0, n0);
    MGWARS_TILE_MARK(arg0, 1, n1);
    MGWARS_TILE_MARK(arg0, 2, n2);
    MGWARS_TILE_MARK(arg0, 3, n3);
    MGWARS_TILE_MARK(arg0, 4, n4);
    MGWARS_TILE_MARK(arg0, 5, n5);
}

void fn_1_37D4(void)
{
    s32 i;
    s32 n0;
    s32 n1;
    s32 n2;
    s32 n3;
    s32 n4;
    s32 n5;

    for (i = 19; i-- != 0;) {
        lbl_1_data_2D8[i].unk9 = 0;
        lbl_1_data_2D8[i].unk8 = 0;
    }
    if (lbl_1_data_2D8[9].owner < 0) {
        lbl_1_data_2D8[9].unk8 = 1;
    }
    for (i = 19; i-- != 0;) {
        if (lbl_1_data_2D8[i].owner >= 0 && i >= 0 && lbl_1_data_2D8[i].unk9 == 0) {
            lbl_1_data_2D8[i].unk9 = 1;
            MGWARS_TILE_MARK(i, 0, n0);
            MGWARS_TILE_MARK(i, 1, n1);
            MGWARS_TILE_MARK(i, 2, n2);
            MGWARS_TILE_MARK(i, 3, n3);
            MGWARS_TILE_MARK(i, 4, n4);
            MGWARS_TILE_MARK(i, 5, n5);
        }
    }
}

// NONMATCHING: CodeWarrior reassociates PI * t * 0.5 (constant operand order differs from the original)
void fn_1_3AF0(s32 arg0)
{
    Vec sp20;
    Vec sp14;
    Vec sp8;
    s16 mdl;
    s16 pan;
    s32 i;
    f32 t;

    mdl = lbl_1_bss_0->unk352;
    PSVECSubtract((Vec *)&lbl_1_data_1E8[arg0], (Vec *)&lbl_1_bss_0->unk3A4, &sp14);
    pan = 64.0f + (24.0f * (lbl_1_data_1E8[arg0].x / 320.0f));
    HuAudFXPlayPan(0x4BD, pan);
    for (i = 0; i < 20; i++) {
        t = (f32)i / 20.0f;
        t = sin(3.141592653589793 * t * 0.5);
        t = sin(3.141592653589793 * t * 0.5);
        t = sin(3.141592653589793 * t * 0.5);
        PSVECScale(&sp14, &sp20, t);
        PSVECAdd((Vec *)&lbl_1_bss_0->unk3A4, &sp20, &sp8);
        Hu3DModelPosSet(mdl, sp8.x, sp8.y, sp8.z);
        HuPrcVSleep();
    }
    PSVECAdd((Vec *)&lbl_1_bss_0->unk3A4, &sp14, (Vec *)&lbl_1_bss_0->unk3A4);
    Hu3DModelPosSet(mdl, lbl_1_bss_0->unk3A4, lbl_1_bss_0->unk3A8, lbl_1_bss_0->unk3AC);
}

// NONMATCHING: the original keeps the inlined recursion state in stack slots (5 inlined levels); register allocation differs
void fn_1_3D38(s32 arg0, s32 arg1)
{
    Vec diff;
    f32 best;
    f32 dist;
    s32 next;
    s32 found;
    s8 i;
    s8 n;
    MGWARS_TILE_ADJ *tile;

    tile = &lbl_1_data_2D8[arg0];
    if (arg0 == arg1) {
        tile->unk9 = 1;
        return;
    }
    found = 0;
    for (i = 6; i-- != 0;) {
        n = tile->adj[i];
        if (n >= 0) {
            PSVECSubtract((Vec *)&lbl_1_data_1E8[n], (Vec *)&lbl_1_data_1E8[arg1], &diff);
            dist = PSVECSquareMag(&diff);
            if (found == 0 || dist < best) {
                best = dist;
                next = n;
                found = 1;
            }
        }
    }
    fn_1_3D38(next, arg1);
    tile->unk9 = 1;
}

// NONMATCHING: CodeWarrior reassociates PI * t * 0.5 in the inlined fn_1_3AF0 (constant operand order differs)
void fn_1_4170(s32 arg0)
{
    s32 i;
    MGWARS_TILE_ADJ *tile;
    s32 cur;
    s16 mdl;
    s16 pan;

    mdl = lbl_1_bss_0->mdl[0x38];
    if (arg0 != 9) {
        for (i = 19; i-- != 0;) {
            lbl_1_data_2D8[i].unk9 = 0;
        }
        Hu3DModelAttrSet(mdl, 1);
        fn_1_3D38(9, arg0);
        cur = 9;
        while (cur != arg0) {
            tile = &lbl_1_data_2D8[cur];
            tile->unk9 = 0;
            for (i = 6; i-- != 0;) {
                if (tile->adj[i] >= 0 && lbl_1_data_2D8[tile->adj[i]].unk9 != 0) {
                    cur = tile->adj[i];
                    break;
                }
            }
            fn_1_3AF0(cur);
        }
        pan = 64.0f + (24.0f * (lbl_1_data_1E8[arg0].x / 320.0f));
        HuAudFXPlayPan(0x4BE, pan);
        Hu3DModelAttrReset(mdl, 1);
        Hu3DModelPosSet(mdl, lbl_1_bss_0->unk3A4, 20.0f + lbl_1_bss_0->unk3A8, lbl_1_bss_0->unk3AC);
    }
}

// NONMATCHING: local variable / register assignment for the model ids differs (original chains s16 temporaries)
void fn_1_4534(s32 arg0, s32 arg1)
{
    s16 mdl;
    s16 mdl2;
    s16 pan;

    mdl = lbl_1_bss_0->mdl[arg0 + 6];
    switch (lbl_1_bss_0->tileState[arg0]) {
        case 0:
            Hu3DModelAttrReset(mdl, 0x40000001);
            lbl_1_bss_0->tileState[arg0] = 1;
            break;
        case 1:
            Hu3DMotionStartEndSet(mdl, 121.0f, 150.0f);
            Hu3DMotionTimeSet(mdl, 121.0f);
            Hu3DModelAttrReset(mdl, 0x40000001);
            lbl_1_bss_0->tileState[arg0] = 2;
            break;
        case 2:
            if (Hu3DMotionEndCheck(mdl) != 0) {
                pan = 64.0f + (24.0f * (lbl_1_data_1E8[arg0].x / 320.0f));
                HuAudFXPlayPan(0x4BF, pan);
                Hu3DModelAttrSet(lbl_1_bss_0->mdl[arg0 + 6], 1);
                lbl_1_bss_0->mdl[arg0 + 6] = lbl_1_bss_0->tileMdl[arg0].mdl[arg1];
                Hu3DModelAttrReset(lbl_1_bss_0->mdl[arg0 + 6], 1);
                mdl2 = lbl_1_bss_0->mdl[arg0 + 6];
                Hu3DMotionStartEndSet(mdl2, 151.0f, 180.0f);
                Hu3DMotionTimeSet(mdl2, 151.0f);
                Hu3DModelAttrReset(mdl2, 0x40000001);
                lbl_1_bss_0->tileState[arg0] = 3;
                if (lbl_1_data_2D8[arg0].owner >= 0) {
                    fn_1_F828(lbl_1_data_2D8[arg0].owner);
                }
                if (lbl_1_data_2D8[arg0].unk7 >= 0) {
                    fn_1_F808(lbl_1_data_2D8[arg0].unk7);
                    switch (lbl_1_data_2D8[arg0].unk7) {
                        case 2:
                        case 0:
                            HuAudFXPlayPan(0x4C0, 0x28);
                            break;
                        case 1:
                        case 3:
                            HuAudFXPlayPan(0x4C1, 0x58);
                            break;
                    }
                }
            }
            break;
        case 3:
            if (Hu3DMotionEndCheck(mdl) != 0) {
                Hu3DMotionStartEndSet(mdl, 0.0f, 120.0f);
                Hu3DMotionTimeSet(mdl, 0.0f);
                Hu3DMotionTimeSet(mdl, lbl_1_bss_0->unk36C);
                Hu3DModelAttrSet(mdl, 0x40000001);
                lbl_1_bss_0->tileState[arg0] = 4;
            }
            break;
        case 4:
            break;
    }
}

// NONMATCHING: local variable / register assignment for the model ids differs (original chains s16 temporaries)
void fn_1_4958(void)
{
    s32 i;
    s16 mdl2;
    s32 mdl;
    s32 owner;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;

    mdl = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl, 0.0f, 660.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    for (i = 19; i-- != 0;) {
        if (lbl_1_bss_4->tileOwner[i] < 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[4];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t1 = lbl_1_bss_0->mdl[i + 6];
            t2 = t1;
            mdl2 = t2;
        } else {
            owner = lbl_1_bss_4->tileOwner[i];
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[owner];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t3 = lbl_1_bss_0->mdl[i + 6];
            t4 = t3;
            mdl2 = t4;
        }
        Hu3DMotionStartEndSet(mdl2, 0.0f, 120.0f);
        Hu3DMotionTimeSet(mdl2, 0.0f);
        Hu3DModelAttrSet(mdl2, 0x40000001);
        lbl_1_bss_0->tileState[i] = 4;
    }
}

void fn_1_4BC4(void)
{
    s8 sp10[4];
    s32 i;
    s32 idx;
    s32 cur;
    s32 j;

    for (i = 4; i-- != 0;) {
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 0x2C], 0x40000003);
        Hu3DMotionTimeSet(lbl_1_bss_0->mdl[i + 0x2C], Hu3DMotionMaxTimeGet(lbl_1_bss_0->mdl[i + 0x2C]));
        sp10[i] = i;
    }
    idx = 0;
    while ((lbl_1_bss_0->flags & 0x400) != 0) {
        HuAudFXPlay(0x4B8);
        for (i = 5; i-- != 0;) {
            if ((lbl_1_bss_0->flags & 0x400) == 0) {
                break;
            }
            HuPrcVSleep();
        }
        cur = sp10[idx];
        Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[cur].x, lbl_1_bss_0->camPos[cur].y, lbl_1_bss_0->camPos[cur].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[cur].x, lbl_1_bss_0->camTarget[cur].y, lbl_1_bss_0->camTarget[cur].z);
        for (j = 4; j-- != 0;) {
            if (j == cur) {
                Hu3DModelCameraSet(lbl_1_bss_0->player[j].mdl, 3);
            } else {
                Hu3DModelCameraSet(lbl_1_bss_0->player[j].mdl, 2);
            }
        }
        if (Hu3DMotionEndCheck(lbl_1_bss_0->mdl[sp10[idx] + 0x2C]) != 0) {
            Hu3DMotionTimeSet(lbl_1_bss_0->mdl[sp10[idx] + 0x2C], 0.0f);
        }
        idx++;
        if (idx == 4) {
            idx = 0;
        }
    }
    HuPrcEnd();
}

void fn_1_4E94(void) {
    lbl_1_bss_0->flags |= 0x400;
    HuPrcChildCreate(fn_1_4BC4, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_4EE8(void)
{
    s32 i;
    s32 j;
    s32 idx;
    s32 cur;

    idx = 0;
    while ((lbl_1_bss_0->flags & 0x800) != 0) {
        cur = lbl_1_bss_0->order[idx];
        Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[cur].x, lbl_1_bss_0->camPos[cur].y, lbl_1_bss_0->camPos[cur].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[cur].x, lbl_1_bss_0->camTarget[cur].y, lbl_1_bss_0->camTarget[cur].z);
        for (j = 4; j-- != 0;) {
            if (j == cur) {
                Hu3DModelCameraSet(lbl_1_bss_0->player[j].mdl, 3);
            } else {
                Hu3DModelCameraSet(lbl_1_bss_0->player[j].mdl, 2);
            }
        }
        for (i = 120; i-- != 0;) {
            if ((lbl_1_bss_0->flags & 0x800) == 0) {
                break;
            }
            HuPrcVSleep();
        }
        idx++;
        if (idx == lbl_1_bss_0->unk18) {
            idx = 0;
        }
    }
    HuPrcEnd();
}

void fn_1_50DC(void) {
    lbl_1_bss_0->flags |= 0x800;
    HuPrcChildCreate(fn_1_4EE8, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: stack layout of the knot/control point arrays and the loop-exit structure differ
void fn_1_5130(void)
{
    f32 knots[4];
    f32 comp[4];
    HuVecF pts[4];
    Vec sp14;
    Vec sp8;
    f32 t;
    f32 frac;
    f32 r;
    s32 total;
    s32 j;
    s32 k;

    if (lbl_1_bss_0->unk1D4 != 0) {
        total = lbl_1_bss_0->unk1B8 + lbl_1_bss_0->unk1D4;
        pts[0] = lbl_1_bss_0->posStart;
        pts[1] = lbl_1_bss_0->posStart;
        pts[2] = lbl_1_bss_0->posTgt;
        pts[3] = lbl_1_bss_0->posMid;
        knots[0] = -1.0f;
        knots[1] = 0.0f;
        knots[2] = lbl_1_bss_0->unk1B8;
        knots[3] = total;
        for (j = 0;; j++) {
            frac = j;
            if (total == j) {
                lbl_1_bss_0->posCur = lbl_1_bss_0->posMid;
                break;
            }
            if (lbl_1_bss_0->unk1B8 == j) {
                pts[0] = lbl_1_bss_0->posStart;
                pts[1] = lbl_1_bss_0->posTgt;
                pts[2] = lbl_1_bss_0->posMid;
                pts[3] = lbl_1_bss_0->posMid;
                knots[0] = 0.0f;
                knots[1] = lbl_1_bss_0->unk1B8;
                knots[2] = total;
                knots[3] = total + 1;
            }
            for (k = 4; k-- != 0;) {
                comp[k] = pts[k].x;
            }
            lbl_1_bss_0->posCur.x = InterpolateBMLine(comp, knots, frac);
            for (k = 4; k-- != 0;) {
                comp[k] = pts[k].y;
            }
            lbl_1_bss_0->posCur.y = InterpolateBMLine(comp, knots, frac);
            for (k = 4; k-- != 0;) {
                comp[k] = pts[k].z;
            }
            lbl_1_bss_0->posCur.z = InterpolateBMLine(comp, knots, frac);
            Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
            HuPrcVSleep();
        }
    } else {
        for (j = 0;; j++) {
            frac = j;
            if (lbl_1_bss_0->unk1B8 == j) {
                lbl_1_bss_0->posCur = lbl_1_bss_0->posTgt;
                break;
            }
            r = frac / lbl_1_bss_0->unk1B8;
            r = (f32)sin(3.141592653589793 * (f64)r * 0.5);
            t = (f32)sin(3.141592653589793 * (f64)r * 0.5);
            PSVECSubtract((Vec *)&lbl_1_bss_0->posTgt, (Vec *)&lbl_1_bss_0->posStart, &sp14);
            PSVECScale(&sp14, &sp8, t);
            PSVECAdd((Vec *)&lbl_1_bss_0->posStart, &sp8, (Vec *)&lbl_1_bss_0->posCur);
            Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
            HuPrcVSleep();
        }
    }
    Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
    lbl_1_bss_0->flags |= 0x200;
    HuPrcEnd();
}

void fn_1_57C0(s32 arg0, s32 arg1)
{
    HuVecF sp8;
    s32 var_r31;

    if (arg0 < 18) {
        lbl_1_bss_0->flags &= ~0x200;
        if (arg1 != 0) {
            var_r31 = 0;
            switch (lbl_1_bss_0->unk19A) {
                case 1:
                    sp8 = lbl_1_data_E0[5];
                    var_r31 = (arg1 * 2) / 3;
                    break;
                case 2:
                    sp8 = lbl_1_data_E0[6];
                    var_r31 = (arg1 * 2) / 3;
                    break;
                case 3:
                    sp8 = lbl_1_data_E0[7];
                    var_r31 = (arg1 * 2) / 3;
                    break;
            }
            switch (arg0) {
                case 2:
                    break;
                case 1:
                    sp8 = lbl_1_data_E0[5];
                    var_r31 = (arg1 * 2) / 3;
                    break;
                case 3:
                    sp8 = lbl_1_data_E0[7];
                    var_r31 = (arg1 * 70) / 105;
                    break;
            }
            if (arg1 < var_r31) {
                OSReport("\225\342\212\324\202\252\217\343\216\350\202\255\202\242\202\253\202\334\202\271\202\361\201I\201I\n");
                abort();
            }
            if (var_r31 != 0) {
                lbl_1_bss_0->posMid = lbl_1_data_E0[arg0];
                lbl_1_bss_0->posTgt = sp8;
            } else {
                lbl_1_bss_0->posTgt = lbl_1_data_E0[arg0];
            }
            lbl_1_bss_0->unk1D4 = var_r31;
            lbl_1_bss_0->posStart = lbl_1_bss_0->posCur;
            lbl_1_bss_0->unk1B8 = arg1 - var_r31;
            HuPrcChildCreate(fn_1_5130, 0x64, 0x1000, 0, HuPrcCurrentGet());
        } else {
            lbl_1_bss_0->posCur = lbl_1_data_E0[arg0];
            Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
            lbl_1_bss_0->flags |= 0x200;
        }
        lbl_1_bss_0->unk19A = arg0;
    }
}

// NONMATCHING: CodeWarrior reassociates PI * t * 0.5 (constant operand order differs)
void fn_1_5B7C(void)
{
    Vec sp14;
    Vec sp8;
    f32 t;
    f32 fi;
    s32 i;

    for (i = 0;; i++) {
        fi = i;
        if (lbl_1_bss_0->unk1B8 == i) {
            break;
        }
        lbl_1_bss_0->unk1B4 = fmodf(lbl_1_bss_0->unk1B4 - 20.0f, 360.0f);
        t = fi / lbl_1_bss_0->unk1B8;
        t = sin((3.141592653589793 * t) * 0.5);
        PSVECSubtract((Vec *)&lbl_1_bss_0->posTgt, (Vec *)&lbl_1_bss_0->posStart, &sp14);
        PSVECScale(&sp14, &sp8, t);
        PSVECAdd((Vec *)&lbl_1_bss_0->posStart, &sp8, (Vec *)&lbl_1_bss_0->posCur);
        Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
        Hu3DModelRotSet(lbl_1_bss_0->unk198, 0.0f, lbl_1_bss_0->unk1B4, 0.0f);
        HuPrcVSleep();
    }
    lbl_1_bss_0->posCur = lbl_1_bss_0->posTgt;
    lbl_1_bss_0->unk1B4 = 0.0f;
    Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posCur.x, lbl_1_bss_0->posCur.y, lbl_1_bss_0->posCur.z);
    Hu3DModelRotSet(lbl_1_bss_0->unk198, 0.0f, lbl_1_bss_0->unk1B4, 0.0f);
    lbl_1_bss_0->flags |= 0x200;
    HuPrcEnd();
}

void fn_1_5EB0(HuVecF arg0, f32 farg0)
{
    lbl_1_bss_0->flags &= ~0x200;
    lbl_1_bss_0->posStart = arg0;
    lbl_1_bss_0->posTgt = arg0;
    lbl_1_bss_0->posTgt.y = 120.0f;
    lbl_1_bss_0->unk1B4 = fmodf(20.0f * farg0, 360.0f);
    lbl_1_bss_0->unk1B8 = (s32)farg0;
    Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_bss_0->posTgt.x, lbl_1_bss_0->posTgt.y, lbl_1_bss_0->posTgt.z);
    Hu3DModelRotSet(lbl_1_bss_0->unk198, 0.0f, lbl_1_bss_0->unk1B4, 0.0f);
    HuPrcChildCreate(fn_1_5B7C, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_6068(void)
{
    s32 mdl;

    while (1) {
        if (Hu3DMotionEndCheck(lbl_1_bss_0->mdl[2]) != 0) {
            break;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[2], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[2], 0x40000001);
    mdl = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl, 0.0f, 660.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    HuPrcEnd();
}

void fn_1_6130(void)
{
    s32 mdl;

    mdl = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl, 661.0f, 700.0f);
    Hu3DMotionTimeSet(mdl, 661.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[2], 0x40000001);
    HuPrcChildCreate(fn_1_6068, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_61D4(void)
{
    f32 level;
    s32 i;

    i = 60;
    while (1) {
        if (Hu3DMotionEndCheck(lbl_1_bss_0->unk352) != 0) {
            break;
        }
        HuPrcVSleep();
    }
    while (i-- != 0) {
        level = (f32)i / 60.0f;
        Hu3DModelTPLvlSet(lbl_1_bss_0->unk352, level);
        Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[0x38], level);
        HuPrcVSleep();
    }
    Hu3DModelTPLvlSet(lbl_1_bss_0->unk352, 1.0f);
    Hu3DModelTPLvlSet(lbl_1_bss_0->mdl[0x38], 1.0f);
    Hu3DModelAttrSet(lbl_1_bss_0->unk352, 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x38], 1);
    HuPrcEnd();
}

void fn_1_6318(void)
{
    s32 mdl;
    s32 mdl2;

    mdl = lbl_1_bss_0->unk352;
    Hu3DMotionStartEndSet(mdl, 241.0f, 300.0f);
    Hu3DMotionTimeSet(mdl, 241.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->unk352, 0x40000001);
    mdl2 = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl2, 661.0f, 700.0f);
    Hu3DMotionTimeSet(mdl2, 661.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[2], 0x40000001);
    HuPrcChildCreate(fn_1_6068, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_61D4, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: the original inlines fn_1_21C with different float temporaries (fmodf/fabsf)
void fn_1_6444(void)
{
    Vec sp54;
    Vec sp48;
    f32 ang;
    s32 i;
    s32 done;
    MGWARS_PLAYER *p;

    p = &lbl_1_bss_0->player[0];
    i = 0;
    while (i < 4) {
        switch (lbl_1_bss_0->unk358) {
            case 0:
                p->unk18 = 0.0f;
                break;
            case 1:
                PSVECScale((Vec *)&lbl_1_data_B0[i], &sp48, -1.0f);
                PSVECNormalize(&sp48, &sp54);
                if (sp54.z > 1.0f) {
                    sp54.z = 1.0f;
                } else if (sp54.z < -1.0f) {
                    sp54.z = -1.0f;
                }
                ang = (f32)acos((f64)sp54.z);
                if (sp54.x < 0.0f) {
                    ang = -ang;
                }
                p->unk18 = (f32)((f64)(180.0f * ang) / 3.141592653589793);
                break;
            case 2:
                PSVECSubtract((Vec *)&lbl_1_data_2CC, (Vec *)&lbl_1_data_B0[i], &sp48);
                PSVECNormalize(&sp48, &sp54);
                if (sp54.z > 1.0f) {
                    sp54.z = 1.0f;
                } else if (sp54.z < -1.0f) {
                    sp54.z = -1.0f;
                }
                ang = (f32)acos((f64)sp54.z);
                if (sp54.x < 0.0f) {
                    ang = -ang;
                }
                p->unk18 = (f32)((f64)(180.0f * ang) / 3.141592653589793);
                break;
        }
        if (fn_1_21C(&p->unk14, p->unk18, 0.01f) == 0 && p->unk10 != 3) {
            CharMotionShiftSet(p->charNo, p->motId[3], 0.0f, 15.0f, 0x40000001);
            p->unk10 = 3;
        }
        i++;
        p++;
    }
    while (1) {
        done = 0;
        p = &lbl_1_bss_0->player[0];
        for (i = 4; i-- != 0;) {
            if (fn_1_21C(&p->unk14, p->unk18, lbl_1_bss_0->unk35C) != 0) {
                if (p->unk10 != 0) {
                    CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
                    p->unk10 = 0;
                }
                done++;
            }
            Hu3DModelRotSet(p->mdl, 0.0f, p->unk14, 0.0f);
            p++;
        }
        if (done == 4) {
            break;
        }
        HuPrcVSleep();
    }
    lbl_1_bss_0->flags &= ~0x1000;
    HuPrcEnd();
}

// NONMATCHING: shuffle helper was inlined twice in the original; stack layout and register assignment differ
void fn_1_6A14(void)
{
    s8 table[19][13];
    s8 tmpA[256];
    s8 tmpB[256];
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 n;
    s32 idx;
    u32 r;
    s32 l;
    s32 j2;
    u32 r2;

    for (i = 19; i-- != 0;) {
        for (j = 12; j-- != 0;) {
            table[i][j] = j % 4;
        }
        table[i][12] = 4;
        for (k = 13; k-- != 0;) {
            tmpA[k] = table[i][k];
        }
        for (k = 13; k-- != 0;) {
            if (k != 0) {
                r = frandmod(k + 1);
            } else {
                r = 0;
            }
            table[i][k] = tmpA[r];
            for (m = 0; m <= k; m++) {
                if (m != (s32)r && m > (s32)r) {
                    tmpA[m - 1] = tmpA[m];
                }
            }
        }
        for (j = 5; j-- != 0;) {
            Hu3DMotionTimeSet(lbl_1_bss_0->tileMdl[i].mdl[j], 60.0f);
            Hu3DModelAttrSet(lbl_1_bss_0->tileMdl[i].mdl[j], 0x40000002);
        }
    }
    idx = 0;
    while (1) {
        if (idx == 13) {
            for (i = 19; i-- != 0;) {
                for (l = 13; l-- != 0;) {
                    tmpB[l] = table[i][l];
                }
                for (l = 13; l-- != 0;) {
                    if (l != 0) {
                        r2 = frandmod(l + 1);
                    } else {
                        r2 = 0;
                    }
                    table[i][l] = tmpB[r2];
                    for (j2 = 0; j2 <= l; j2++) {
                        if (j2 != (s32)r2 && j2 > (s32)r2) {
                            tmpB[j2 - 1] = tmpB[j2];
                        }
                    }
                }
            }
            idx = 0;
        }
        for (n = 5; n-- != 0;) {
            if ((lbl_1_bss_0->flags & 0x2000) != 0) {
                break;
            }
            HuPrcVSleep();
        }
        if ((lbl_1_bss_0->flags & 0x2000) != 0) {
            break;
        }
        for (i = 19; i-- != 0;) {
            s32 m = table[i][idx];
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[m];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
        }
        idx++;
    }
    for (i = 19; i-- != 0;) {
        for (j = 5; j-- != 0;) {
            Hu3DMotionTimeSet(lbl_1_bss_0->tileMdl[i].mdl[j], 0.0f);
            Hu3DModelAttrReset(lbl_1_bss_0->tileMdl[i].mdl[j], 0x40000002);
        }
        if (lbl_1_bss_4->tileOwner[i] < 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[4];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
        } else {
            s32 o = lbl_1_bss_4->tileOwner[i];
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[o];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
        }
    }
    HuPrcEnd();
}

void fn_1_6F54(void)
{
    lbl_1_bss_0->flags &= ~0x2000;
    HuPrcChildCreate(fn_1_6A14, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

void fn_1_6FA8(s32 arg0, f32 farg0)
{
    lbl_1_bss_0->flags |= 0x1000;
    lbl_1_bss_0->unk358 = arg0;
    lbl_1_bss_0->unk35C = farg0;
    HuPrcChildCreate(fn_1_6444, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
}

void fn_1_7034(void)
{
    s32 i;
    MGWARS_PLAYER *p;

    while (lbl_1_bss_0->unk36A-- != 0) {
        if ((lbl_1_bss_0->flags & 0x4000) != 0) {
            lbl_1_bss_0->unk36A = -1;
            HuPrcEnd();
            return;
        }
        HuPrcVSleep();
    }
    for (i = 4; i-- != 0;) {
        p = &lbl_1_bss_0->player[i];
        if (p->unk10 != 0) {
            CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
            p->unk10 = 0;
        }
    }
    HuPrcEnd();
}

void fn_1_7138(s32 arg0)
{
    lbl_1_bss_0->flags &= ~0x4000;
    lbl_1_bss_0->unk36A = arg0;
    if (lbl_1_bss_0->unk36A > 0) {
        HuPrcChildCreate(fn_1_7034, 0x64, 0x1000, 0, HuPrcCurrentGet());
    }
}

void fn_1_71C0(void)
{
    while (1) {
        if (Hu3DMotionEndCheck(lbl_1_bss_0->mdl[0x3A]) != 0) {
            break;
        }
        HuPrcVSleep();
    }
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3A], 1);
    HuPrcEnd();
}

void fn_1_721C(void)
{
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3A], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3A], 1);
    HuPrcChildCreate(fn_1_71C0, 0x64, 0x1000, 0, HuPrcCurrentGet());
}

// NONMATCHING: local variable order / register assignment differs
void fn_1_728C(void)
{
    HuVec2f sp8;
    MGWARS_PLAYER *p;
    s32 i;
    s32 n;
    HU3DMODELID mdl;
    HU3DMOTID motId;
    s32 j;

    lbl_1_bss_4 = (MGWARS_MODE *)mgModeWork;
    lbl_1_bss_0 = &lbl_1_bss_8;
    lbl_1_bss_0->objman = omInitObjMan(0xC8, 0x3E8);
    HuDataSelHeapReadNum(0x270000, 0x10000000, HEAP_MODEL);
    Hu3DCameraCreate(2);
    Hu3DCameraPerspectiveSet(2, 40.0f, 10.0f, 5000.0f, 1.2f);
    Hu3DCameraViewportSet(2, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(2, 0, 0, 0x280, 0x1E0);
    lbl_1_bss_0->unk120 = 0;
    for (i = 0; i < 26; i++) {
        n = 0;
        while (mgDataTbl[n].ovl != lbl_1_data_0[i].ovl) {
            if (mgDataTbl[n].ovl == 0xFFFF) {
                OSReport("mgwars.c : \202c\202k\202k\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201I\201I\n");
                abort();
            }
            n++;
        }
        lbl_1_data_0[i].mgNo = n;
        if (GWMgUnlockGet(n + 0x1F5) != 0) {
            lbl_1_bss_0->mgList[lbl_1_bss_0->unk120] = lbl_1_data_0[i];
            lbl_1_bss_0->unk120++;
        }
    }
    for (i = 0; i < lbl_1_bss_0->unk120; i++) {
        lbl_1_bss_0->mgList[i].isBattle = mgDataTbl[lbl_1_bss_0->mgList[i].mgNo].type == 3;
    }
    lbl_1_bss_0->winId = 0;
    lbl_1_bss_0->unk4 = -1;
    lbl_1_bss_0->flags2 = 0;
    lbl_1_bss_0->flags = 0;
    lbl_1_bss_0->unk360 = -1;
    lbl_1_bss_0->unk364 = 0.0f;
    lbl_1_bss_0->unk368 = 0;
    lbl_1_bss_0->unk390 = 0;
    lbl_1_bss_0->unk384 = -1;
    lbl_1_bss_0->unk124 = -1;
    lbl_1_bss_0->unk378 = -1;
    for (i = 26; i-- != 0;) {
        lbl_1_bss_0->bgAnim[i] = 0;
    }
    HuWinInit(1);
    HuWinMesMaxSizeBetGet(&sp8, 0x110000, 0x11001E);
    lbl_1_bss_0->winId = HuWinExCreate(-10000.0f, 350.0f, (s16)sp8.x, (s16)sp8.y, -1);
    Hu3DZClearLayerSet(0xE);
    fn_1_1A80();
    fn_1_F068();
    for (i = 4; i-- != 0;) {
        n = 0;
        for (j = 19; j-- != 0;) {
            if (lbl_1_bss_4->tileOwner[j] == i) {
                n++;
            }
        }
        fn_1_F848(i, n);
    }
    p = &lbl_1_bss_0->player[0];
    i = 0;
    while (i < 4) {
        p->playerNo = i;
        p->charNo = GwPlayerConf[i].charNo;
        p->padNo = GwPlayerConf[i].padNo;
        p->mdl = CharModelMotListCreate(p->charNo, 2, lbl_1_data_9C, p->motId);
        p->unk10 = -1;
        p->unk14 = 0.0f;
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[1], 0);
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[2], 0);
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[3], 0);
        if (p->unk10 != 0) {
            CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
            p->unk10 = 0;
        }
        Hu3DModelPosSet(p->mdl, lbl_1_data_B0[i].x, lbl_1_data_B0[i].y, lbl_1_data_B0[i].z);
        Hu3DModelLayerSet(p->mdl, 3);
        Hu3DModelCameraSet(p->mdl, 2);
        i++;
        p++;
    }
    mdl = Hu3DModelCreateData(0x9B0000);
    lbl_1_bss_0->unk198 = mdl;
    motId = Hu3DJointMotion(mdl, HuDataSelHeapReadNum(0x9B0001, 0x10000000, HEAP_MODEL));
    Hu3DMotionSet(mdl, motId);
    Hu3DModelAttrSet(mdl, 0x40000001);
    Hu3DModelLayerSet(mdl, 7);
    Hu3DModelCameraSet(mdl, 3);
    fn_1_57C0(0, 0);
    Hu3DNoSyncSet(1);
}

// NONMATCHING: stack frame of the original is larger (extra spilled locals); register assignment differs
void fn_1_796C(void)
{
    s8 tmp[256];
    s32 i;
    u32 r;
    s32 n;
    s32 j;
    s32 a;
    s8 *list;
    s32 last;
    ANIMDATA *anim;
    s32 cnt;
    s32 swp;

    if (lbl_1_bss_4->unk2 == lbl_1_bss_0->unk120) {
        last = lbl_1_bss_4->unk4[lbl_1_bss_0->unk120 - 1];
        lbl_1_bss_4->unk2 = 0;
        cnt = lbl_1_bss_0->unk120;
        list = lbl_1_bss_4->unk4;
        for (i = cnt; i-- != 0;) {
            tmp[i] = list[i];
        }
        for (i = cnt; i-- != 0;) {
            if (i != 0) {
                r = frandmod(i + 1);
            } else {
                r = 0;
            }
            list[i] = tmp[r];
            for (j = 0; j <= i; j++) {
                if (j != (s32)r && j > (s32)r) {
                    tmp[j - 1] = tmp[j];
                }
            }
        }
        if ((s16)last == lbl_1_bss_4->unk4[0]) {
            if (lbl_1_bss_0->unk120 > 1) {
                n = frandmod(lbl_1_bss_0->unk120 - 1) + 1;
            } else {
                n = 1;
            }
            swp = lbl_1_bss_4->unk4[n];
            lbl_1_bss_4->unk4[n] = last;
            lbl_1_bss_4->unk4[0] = swp;
        }
    }
    if ((lbl_1_bss_0->flags & 0x80) == 0) {
        for (a = lbl_1_bss_0->unk120; a-- != 0;) {
            anim = HuSprAnimRead(HuDataSelHeapReadNum(mgDataTbl[lbl_1_bss_0->mgList[a].mgNo].instPic[0], 0x10000000, HEAP_MODEL));
            HuSprAnimLock(anim);
            lbl_1_bss_0->bgAnim[a] = anim;
        }
        if (lbl_1_bss_0->unk120 > 1) {
            lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->bgAnim[frandmod(lbl_1_bss_0->unk120 - 1) + 1], lbl_1_bss_0->mdl[0x39], "mg_shot");
        } else {
            lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->bgAnim[0], lbl_1_bss_0->mdl[0x39], "mg_shot");
        }
        lbl_1_bss_0->flags |= 0x80;
    }
}

void fn_1_7CC8(void)
{
    OMOVLHIS *his;

    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 0, his->stat);
    HuDataDirClose(0x9B0000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    HuPrcVSleep();
    if (lbl_1_bss_0->unk378 >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0->unk378, 0x3E8);
        lbl_1_bss_0->unk378 = -1;
    }
    if (lbl_1_bss_0->unk390 != 0) {
        HuSprAnimKill(lbl_1_bss_0->unk390);
    }
    GwSystem.mgInstF = 1;
    HuWinExClose(lbl_1_bss_0->winId);
    HuWinExKill(lbl_1_bss_0->winId);
    WipeCreate(2, 6, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    _ClearFlag(0x30003);
    _ClearFlag(0x30001);
    memset(lbl_1_bss_4, 0, 0x32);
}

// NONMATCHING: stack spills of the model id temporaries and register assignment differ
void fn_1_7E30(void)
{
    s32 i;
    s32 j;
    s32 count;
    s32 mdl;
    s16 mdl2;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;
    s32 o;
    OMOVLHIS *his;
    MGWARS_PLAYER *p;

    _SetFlag(0x30003);
    _SetFlag(0x30001);
    lbl_1_bss_4->unk0 = 0;
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, 1, his->stat);
    lbl_1_bss_0->unk378 = HuAudBGMPlay(0x26);
    lbl_1_bss_4->unk2 = lbl_1_bss_0->unk120;
    lbl_1_bss_4->unk3 = 0;
    for (i = lbl_1_bss_0->unk120; i-- != 0;) {
        lbl_1_bss_4->unk4[i] = i;
    }
    for (i = 19; i-- != 0;) {
        lbl_1_bss_4->tileOwner[i] = -1;
    }
    for (i = 4; i-- != 0;) {
        count = 0;
        for (j = 19; j-- != 0;) {
            if (lbl_1_bss_4->tileOwner[j] == i) {
                count++;
            }
        }
        fn_1_F848(i, count);
    }
    for (i = 4; i-- != 0;) {
        p = &lbl_1_bss_0->player[i];
        if (p->unk10 != 0) {
            CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
            p->unk10 = 0;
        }
    }
    mdl = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl, 0.0f, 660.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    for (i = 19; i-- != 0;) {
        if (lbl_1_bss_4->tileOwner[i] < 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[4];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t1 = lbl_1_bss_0->mdl[i + 6];
            t2 = t1;
            mdl2 = t2;
        } else {
            o = lbl_1_bss_4->tileOwner[i];
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[o];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t3 = lbl_1_bss_0->mdl[i + 6];
            t4 = t3;
            mdl2 = t4;
        }
        Hu3DMotionStartEndSet(mdl2, 0.0f, 120.0f);
        Hu3DMotionTimeSet(mdl2, 0.0f);
        Hu3DModelAttrSet(mdl2, 0x40000001);
        lbl_1_bss_0->tileState[i] = 4;
    }
    fn_1_57C0(0, 0);
    Hu3DModelPosSet(lbl_1_bss_0->unk198, lbl_1_data_E0[13].x, lbl_1_data_E0[13].y, lbl_1_data_E0[13].z);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0], 1);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[4], 0x40000003);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[4], 1);
    Hu3DMotionTimeSet(lbl_1_bss_0->mdl[4], 0.0f);
    Hu3DMotionTimeSet(lbl_1_bss_0->mdl[0x41], 0.0f);
    Hu3DMotionTimeSet(lbl_1_bss_0->mdl[5], 0.0f);
    Hu3DCameraMotionStart(lbl_1_bss_0->mdl[0x4A], 2);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x41], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x41], 1);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[5], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[5], 1);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3C], 1);
    lbl_1_bss_0->flags &= ~0x2000;
    HuPrcChildCreate(fn_1_6A14, 0x64, 0x1000, 0, HuPrcCurrentGet());
    WipeCreate(1, 5, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    p = &lbl_1_bss_0->player[0];
    i = 0;
    while (i < 4) {
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[3], 1);
        i++;
        p++;
    }
    for (i = 270; i-- != 0;) {
        HuPrcVSleep();
    }
    Hu3DCameraMotionOff(lbl_1_bss_0->mdl[0x4A]);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x41], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x41], 1);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[4], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[4], 1);
    if (lbl_1_bss_0->unk4 != 0x42) {
        lbl_1_bss_0->unk360 = 0x42;
        CamMotionEx2(lbl_1_bss_0->mdl[0x42], 2, 30.0f, 2);
        lbl_1_bss_0->unk360 = -1;
        lbl_1_bss_0->unk4 = 0x42;
    }
    if (lbl_1_bss_0->unk384 >= 0) {
        HuAudFXStop(lbl_1_bss_0->unk384);
        HuPrcKill(lbl_1_bss_0->unk38C);
    }
    lbl_1_bss_0->unk384 = HuAudFXPlay(0x39D);
    lbl_1_bss_0->unk388 = 0xB4;
    lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    fn_1_5EB0(lbl_1_data_E0[13], 45.0f);
    while ((lbl_1_bss_0->flags & 0x200) == 0) {
        HuPrcVSleep();
    }
    for (i = 15; i-- != 0;) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flags |= 0x2000;
    HuPrcChildCreate(fn_1_E2D0, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 1) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->unk360 = 0x45;
    lbl_1_bss_0->unk364 = 45.0f;
    lbl_1_bss_0->unk368 = 1;
    HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    {
        void (*sp2C[4])(void) = { fn_1_E3C8, fn_1_E450, fn_1_E4D8, fn_1_E560 };
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3C], 1);
        HuPrcChildCreate(fn_1_E36C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 2) == 0) {
            HuPrcVSleep();
        }
        for (i = 0; i < 4; i++) {
            p = &lbl_1_bss_0->player[i];
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][0], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][0], 0x58);
                    break;
            }
            if (lbl_1_bss_0->unk384 >= 0) {
                HuAudFXStop(lbl_1_bss_0->unk384);
                HuPrcKill(lbl_1_bss_0->unk38C);
            }
            lbl_1_bss_0->unk384 = HuAudFXPlay(0x3AA);
            lbl_1_bss_0->unk388 = 0x78;
            lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
            omVibrate(p->padNo, 0xC, 4, 2);
            if (p->unk10 != 1) {
                CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
                p->unk10 = 1;
            }
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 0x2C], 0x40000002);
            fn_1_57C0(i + 9, 0x3C);
            HuPrcChildCreate(sp2C[i], 0x64, 0x1000, 0, HuPrcCurrentGet());
            HuPrcVSleep();
            for (j = 150; j-- != 0;) {
                HuPrcVSleep();
            }
            if (p->unk10 != 0) {
                CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
                p->unk10 = 0;
            }
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 0x2C], 0x40000001);
        }
        if ((lbl_1_bss_0->flags & 0x40) != 0) {
            lbl_1_bss_0->flags &= ~0x40;
            HuWinExClose(lbl_1_bss_0->winId);
            HuWinHomeClear(lbl_1_bss_0->winId);
        }
        lbl_1_bss_0->flags |= 1;
    }
}

// NONMATCHING: original caches the key mask in a callee-saved register
void fn_1_8C80(void)
{
    s32 keys[4];
    s32 i;
    s32 j;

    HuWinDisablePlayerSet(lbl_1_bss_0->winId, 0xF);
    while ((lbl_1_bss_0->unk354 & lbl_1_bss_0->flags2) == 0) {
        for (i = 4; i-- != 0;) {
            keys[i] = -1;
            if (GwPlayerConf[i].type != 0) {
                keys[i] = 0x100;
            }
        }
        HuWinComKeyWait(keys[0], keys[1], keys[2], keys[3], 0xA);
        for (j = 30; j-- != 0;) {
            HuPrcVSleep();
        }
    }
    HuWinDisablePlayerReset(lbl_1_bss_0->winId, 0xF);
    HuWinComKeyReset();
    HuPrcEnd();
}

void fn_1_8D9C(s32 arg0)
{
    lbl_1_bss_0->unk354 = arg0;
    HuPrcChildCreate(fn_1_8C80, 0xC8, 0x3000, 0, HuPrcCurrentGet());
}

// NONMATCHING: stack spills of the model id temporaries and register assignment differ
void fn_1_8DF0(void)
{
    s32 i;
    s32 n;
    s32 winCount;
    s32 mdl;
    s16 mdl2;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 t4;
    s8 winner;
    s32 o;
    MGWARS_PLAYER *p;

    mdl = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl, 0.0f, 660.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    for (i = 19; i-- != 0;) {
        if (lbl_1_bss_4->tileOwner[i] < 0) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[4];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t1 = lbl_1_bss_0->mdl[i + 6];
            t2 = t1;
            mdl2 = t2;
        } else {
            o = lbl_1_bss_4->tileOwner[i];
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 6], 1);
            lbl_1_bss_0->mdl[i + 6] = lbl_1_bss_0->tileMdl[i].mdl[o];
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 6], 1);
            t3 = lbl_1_bss_0->mdl[i + 6];
            t4 = t3;
            mdl2 = t4;
        }
        Hu3DMotionStartEndSet(mdl2, 0.0f, 120.0f);
        Hu3DMotionTimeSet(mdl2, 0.0f);
        Hu3DModelAttrSet(mdl2, 0x40000001);
        lbl_1_bss_0->tileState[i] = 4;
    }
    winCount = 0;
    if ((u32)(lbl_1_bss_4->unk3 & 1) != 0) {
        OSReport("\203o\203g\203\213\203Q\201[\203\200\201I\201I\n");
        for (i = 4; i-- != 0;) {
            {
                s16 a = GwPlayer[i].mgCoinBonus;
                OSReport("\t Player %d = Rank %d\n", i, a);
            }
            {
                s16 b = GwPlayer[i].mgCoinBonus;
                if (b == 0) {
                    winner = i;
                    winCount++;
                }
            }
        }
    } else {
        OSReport("VS 4 \203Q\201[\203\200\201I\201I\n");
        for (i = 4; i-- != 0;) {
            {
                s16 a = GwPlayer[i].mgCoinBonus;
                OSReport("\t Player %d = Coin %d\n", i, a);
            }
            {
                s16 b = GwPlayer[i].mgCoinBonus;
                if (b >= 10) {
                    winner = i;
                    winCount++;
                }
            }
        }
    }
    if ((u32)(lbl_1_bss_4->unk3 & 2) != 0) {
        lbl_1_bss_0->flags |= 0x10;
    }
    if (winCount != 1) {
        lbl_1_bss_0->unk378 = HuAudBGMPlay(0x52);
        lbl_1_bss_0->flags |= 8;
    } else {
        if ((lbl_1_bss_0->flags & 0x10) != 0) {
            HuPrcChildCreate(fn_1_FD0, 0x64, 0x1000, 0, HuPrcCurrentGet());
        } else {
            HuPrcChildCreate(fn_1_F14, 0x64, 0x1000, 0, HuPrcCurrentGet());
        }
        lbl_1_bss_0->unk8 = winner;
    }
    if ((lbl_1_bss_0->flags & 8) != 0) {
        if (lbl_1_bss_0->unk4 != 0x42) {
            lbl_1_bss_0->unk360 = 0x42;
            CamMotionEx2(lbl_1_bss_0->mdl[0x42], 2, 60.0f, 2);
            lbl_1_bss_0->unk360 = -1;
            lbl_1_bss_0->unk4 = 0x42;
        }
        fn_1_57C0(0, 0);
    } else {
        fn_1_57C0(winner + 14, 0);
        fn_1_6FA8(1, 180.0f);
        if (lbl_1_bss_0->unk4 != winner + 0x46) {
            lbl_1_bss_0->unk360 = winner + 0x46;
            CamMotionEx2(lbl_1_bss_0->mdl[winner + 0x46], 2, 60.0f, 2);
            lbl_1_bss_0->unk360 = -1;
            lbl_1_bss_0->unk4 = winner + 0x46;
        }
        lbl_1_bss_0->player[winner].unk14 = 0.0f;
        Hu3DModelRotSet(lbl_1_bss_0->player[winner].mdl, 0.0f, lbl_1_bss_0->player[winner].unk14, 0.0f);
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[winner + 0x2C], 0x40000002);
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[winner + 0x2C], 0x40000001);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[4], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[4], 1);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[5], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[5], 1);
    Hu3DMotionTimeSet(lbl_1_bss_0->mdl[5], Hu3DMotionMaxTimeGet(lbl_1_bss_0->mdl[5]));
    WipeCreate(1, 5, 0x3C);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    p = &lbl_1_bss_0->player[0];
    i = 0;
    while (i < 4) {
        CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[3], 1);
        i++;
        p++;
    }
    if ((lbl_1_bss_0->flags & 8) != 0) {
        for (i = 4; i-- != 0;) {
            p = &lbl_1_bss_0->player[i];
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][2], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][2], 0x58);
                    break;
            }
            if (p->unk10 != 2) {
                CharMotionShiftSet(p->charNo, p->motId[2], 0.0f, 15.0f, 0);
                p->unk10 = 2;
            }
        }
    } else {
        fn_1_5EB0(lbl_1_data_E0[winner + 14], 45.0f);
        while ((lbl_1_bss_0->flags & 0x200) == 0) {
            HuPrcVSleep();
        }
        p = &lbl_1_bss_0->player[winner];
        HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][1], 0x40);
        if (lbl_1_bss_0->unk384 >= 0) {
            HuAudFXStop(lbl_1_bss_0->unk384);
            HuPrcKill(lbl_1_bss_0->unk38C);
        }
        lbl_1_bss_0->unk384 = HuAudFXPlay(0x3AA);
        lbl_1_bss_0->unk388 = 0x78;
        lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        if (p->unk10 != 1) {
            CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
            p->unk10 = 1;
        }
    }
    if ((lbl_1_bss_0->flags & 8) != 0) {
        HuPrcChildCreate(fn_1_E87C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 0x400) == 0) {
            HuPrcVSleep();
        }
    } else {
        HuPrcChildCreate(fn_1_E908, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        for (n = 180; n-- != 0;) {
            HuPrcVSleep();
        }
        p = &lbl_1_bss_0->player[winner];
        if (p->unk10 != 0) {
            CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0);
            p->unk10 = 0;
        }
        if (GwPlayerConf[winner].type != 0) {
            lbl_1_bss_0->unk354 = 0x1000;
            HuPrcChildCreate(fn_1_8C80, 0xC8, 0x3000, 0, HuPrcCurrentGet());
        }
        HuPrcChildCreate(fn_1_E9A0, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 0x1000) == 0) {
            HuPrcVSleep();
        }
    }
    lbl_1_bss_0->flags |= 0x4000;
    HuPrcVSleep();
}

// NONMATCHING: original spills many locals (player number, model ids) to the stack; register assignment differs
void fn_1_9BC8(void)
{
    s32 flagTile[4];
    s32 zeroTile[19];
    s32 tileIdx[19];
    s32 tileCnt[19];
    OMOVLHIS *his;
    s8 pl;
    s32 mdl;
    s32 mdlTile;
    s32 mdlCur;
    s32 i;
    s32 n0;
    s32 n1;
    s32 n2;
    s32 n3;
    s32 n4;
    s32 n5;
    s32 j;
    s32 n;
    s32 nZero;
    s32 cur;
    s32 dir;
    s32 pad;
    s32 stkX;
    s32 stkY;
    s32 tmp;
    u32 sel;
    s32 timer;
    s32 doneCnt;
    s32 delay;
    s32 emptyCnt;
    s8 sx;
    s8 sy;
    MGWARS_TILE_ADJ *tile;
    MGWARS_PLAYER *p;

    pl = lbl_1_bss_0->unk8;
    lbl_1_bss_0->unk352 = lbl_1_bss_0->mdl[pl + 0x34];
    Hu3DModelAttrReset(lbl_1_bss_0->unk352, 1);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x38], 1);
    mdl = lbl_1_bss_0->unk352;
    Hu3DMotionStartEndSet(mdl, 0.0f, 240.0f);
    Hu3DMotionTimeSet(mdl, 0.0f);
    switch (pl) {
        case 0:
            mdl = lbl_1_bss_0->mdl[0x38];
            Hu3DMotionStartEndSet(mdl, 0.0f, 60.0f);
            Hu3DMotionTimeSet(mdl, 0.0f);
            break;
        case 1:
            mdl = lbl_1_bss_0->mdl[0x38];
            Hu3DMotionStartEndSet(mdl, 61.0f, 120.0f);
            Hu3DMotionTimeSet(mdl, 61.0f);
            break;
        case 2:
            mdl = lbl_1_bss_0->mdl[0x38];
            Hu3DMotionStartEndSet(mdl, 121.0f, 180.0f);
            Hu3DMotionTimeSet(mdl, 121.0f);
            break;
        case 3:
            mdl = lbl_1_bss_0->mdl[0x38];
            Hu3DMotionStartEndSet(mdl, 181.0f, 240.0f);
            Hu3DMotionTimeSet(mdl, 181.0f);
            break;
    }
    for (i = 19; i-- != 0;) {
        lbl_1_data_2D8[i].owner = lbl_1_bss_4->tileOwner[i];
        lbl_1_data_2D8[i].unk7 = lbl_1_data_2D8[i].owner;
    }
    fn_1_6FA8(1, 2.0f);
    if (lbl_1_bss_0->unk4 != 0x44) {
        lbl_1_bss_0->unk360 = 0x44;
        CamMotionEx2(lbl_1_bss_0->mdl[0x44], 2, 60.0f, 1);
        lbl_1_bss_0->unk360 = -1;
        lbl_1_bss_0->unk4 = 0x44;
    }
    HuPrcChildCreate(fn_1_E9FC, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x2000) == 0) {
        HuPrcVSleep();
    }
    fn_1_F860();
    if ((lbl_1_bss_0->flags & 0x10) != 0) {
        for (i = 19; i-- != 0;) {
            if (pl != lbl_1_data_2D8[i].owner) {
                lbl_1_data_2D8[i].unk8 = 1;
            }
        }
    } else {
        for (i = 19; i-- != 0;) {
            lbl_1_data_2D8[i].unk9 = 0;
            lbl_1_data_2D8[i].unk8 = 0;
        }
        if (lbl_1_data_2D8[9].owner < 0) {
            lbl_1_data_2D8[9].unk8 = 1;
        }
        for (i = 19; i-- != 0;) {
            if (lbl_1_data_2D8[i].owner >= 0 && i >= 0 && lbl_1_data_2D8[i].unk9 == 0) {
                lbl_1_data_2D8[i].unk9 = 1;
                MGWARS_TILE_MARK(i, 0, n0);
                MGWARS_TILE_MARK(i, 1, n1);
                MGWARS_TILE_MARK(i, 2, n2);
                MGWARS_TILE_MARK(i, 3, n3);
                MGWARS_TILE_MARK(i, 4, n4);
                MGWARS_TILE_MARK(i, 5, n5);
            }
        }
    }
    if ((lbl_1_bss_0->flags & 0x10) == 0) {
        n = 0;
        nZero = 0;
        for (i = 19; i-- != 0;) {
            if (lbl_1_data_2D8[i].unk8 != 0) {
                tileCnt[n] = fn_1_3458(i, pl);
                tileIdx[n] = i;
                if (tileCnt[n] == 0) {
                    zeroTile[nZero] = i;
                    nZero++;
                }
                n++;
            }
        }
        if (n != nZero) {
            for (i = nZero; i-- != 0;) {
                lbl_1_data_2D8[zeroTile[i]].unk8 = 0;
            }
        }
        for (i = 19; i-- != 0;) {
            lbl_1_data_2D8[i].unk7 = lbl_1_data_2D8[i].owner;
        }
    }
    for (i = 19; i-- != 0;) {
        if (lbl_1_data_2D8[i].unk8 != 0) {
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[i + 0x19], 1);
        }
    }
    if (GwPlayerConf[pl].type != 0) {
        if ((lbl_1_bss_0->flags & 0x10) != 0) {
            n = 0;
            for (i = 19; i-- != 0;) {
                if (lbl_1_data_2D8[i].unk8 != 0) {
                    tileCnt[n] = fn_1_3458(i, pl);
                    tileIdx[n] = i;
                    n++;
                }
            }
            for (i = 19; i-- != 0;) {
                lbl_1_data_2D8[i].unk7 = lbl_1_data_2D8[i].owner;
            }
        }
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if (tileCnt[i] > tileCnt[j]) {
                    tmp = tileCnt[i];
                    tileCnt[i] = tileCnt[j];
                    tileCnt[j] = tmp;
                    tmp = tileIdx[i];
                    tileIdx[i] = tileIdx[j];
                    tileIdx[j] = tmp;
                }
            }
        }
        for (i = 19; i-- != 0;) {
            lbl_1_data_2D8[i].unk7 = lbl_1_data_2D8[i].owner;
        }
        cur = tileIdx[n - 1];
        fn_1_4170(cur);
    } else {
        cur = 9;
        pad = GwPlayerConf[pl].padNo;
        tile = &lbl_1_data_2D8[cur];
        mdlCur = lbl_1_bss_0->mdl[0x38];
        timer = 0;
        do {
            do {
                HuPrcVSleep();
                dir = -1;
                sx = HuPadStkX[pad];
                sy = HuPadStkY[pad];
                if ((f32)sx > 28.0f) {
                    stkX = 1;
                } else if ((f32)sx < -28.0f) {
                    stkX = 2;
                } else {
                    stkX = 0;
                }
                if ((f32)sy > 28.0f) {
                    stkY = 1;
                } else if ((f32)sy < -28.0f) {
                    stkY = 2;
                } else {
                    stkY = 0;
                }
                sel = (stkX * 16) | stkY;
                switch (sel) {
                    case 1:
                        dir = 0;
                        break;
                    case 2:
                        dir = 3;
                        break;
                    case 16:
                        dir = 1;
                        break;
                    case 17:
                        dir = 0;
                        break;
                    case 18:
                        dir = 2;
                        break;
                    case 32:
                        dir = 4;
                        break;
                    case 33:
                        dir = 5;
                        break;
                    case 34:
                        dir = 3;
                        break;
                }
                if (dir >= 0 && (s8)tile->adj[dir] >= 0) {
                    Hu3DModelAttrSet(mdlCur, 1);
                    timer = 0;
                    cur = (s8)tile->adj[dir];
                    tile = &lbl_1_data_2D8[cur];
                    fn_1_3AF0(cur);
                }
                if (timer == 3) {
                    Hu3DModelAttrReset(mdlCur, 1);
                    Hu3DModelPosSet(mdlCur, lbl_1_bss_0->unk3A4, 20.0f + lbl_1_bss_0->unk3A8, lbl_1_bss_0->unk3AC);
                } else {
                    timer++;
                }
            } while ((HuPadBtnDown[pad] & 0x100) == 0);
        } while (tile->unk8 == 0);
        HuAudFXPlayPan(0x4BE, (s16)(64.0f + (24.0f * (lbl_1_data_1E8[cur].x / 320.0f))));
    }
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    for (i = 19; i-- != 0;) {
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 0x19], 1);
    }
    fn_1_3458(cur, pl);
    for (i = 4; i-- != 0;) {
        flagTile[i] = 0;
    }
    for (i = 19; i-- != 0;) {
        if (lbl_1_data_2D8[i].unk7 != lbl_1_data_2D8[i].owner) {
            lbl_1_bss_0->tileState[i] = 0;
            if (lbl_1_data_2D8[i].owner >= 0) {
                flagTile[lbl_1_data_2D8[i].owner] = 1;
            }
        }
        lbl_1_bss_4->tileOwner[i] = lbl_1_data_2D8[i].unk7;
    }
    delay = 270;
    lbl_1_bss_0->unk36C = Hu3DMotionTimeGet(lbl_1_bss_0->mdl[6]);
    mdl = lbl_1_bss_0->unk352;
    Hu3DMotionStartEndSet(mdl, 241.0f, 300.0f);
    Hu3DMotionTimeSet(mdl, 241.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->unk352, 0x40000001);
    mdlTile = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdlTile, 661.0f, 700.0f);
    Hu3DMotionTimeSet(mdlTile, 661.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[2], 0x40000001);
    HuPrcChildCreate(fn_1_6068, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_61D4, 0x64, 0x1000, 0, HuPrcCurrentGet());
    while (1) {
        delay--;
        fn_1_4534(cur, lbl_1_bss_4->tileOwner[cur]);
        if (lbl_1_bss_0->tileState[cur] == 4) {
            break;
        }
        lbl_1_bss_0->unk36C++;
        lbl_1_bss_0->unk36C = lbl_1_bss_0->unk36C % 120;
        HuPrcVSleep();
    }
    lbl_1_data_2D8[cur].unk7 = lbl_1_data_2D8[cur].owner;
    do {
        delay--;
        doneCnt = 0;
        lbl_1_bss_0->unkA = 1;
        for (i = 19; i-- != 0;) {
            if (lbl_1_data_2D8[i].unk7 != lbl_1_data_2D8[i].owner) {
                fn_1_4534(i, lbl_1_bss_4->tileOwner[i]);
                lbl_1_bss_0->unkA++;
            }
            if (lbl_1_bss_0->tileState[i] == 4) {
                doneCnt++;
            }
        }
        lbl_1_bss_0->unk36C++;
        lbl_1_bss_0->unk36C = lbl_1_bss_0->unk36C % 120;
        HuPrcVSleep();
    } while (doneCnt != 19);
    if (lbl_1_bss_0->unk384 >= 0) {
        HuAudFXStop(lbl_1_bss_0->unk384);
        HuPrcKill(lbl_1_bss_0->unk38C);
    }
    lbl_1_bss_0->unk384 = HuAudFXPlay(0x3AA);
    lbl_1_bss_0->unk388 = 0x78;
    lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    for (i = 4; i-- != 0;) {
        p = &lbl_1_bss_0->player[i];
        if (pl == i) {
            omVibrate(p->padNo, 0xC, 4, 2);
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][3], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][3], 0x58);
                    break;
            }
            if (p->unk10 != 1) {
                CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
                p->unk10 = 1;
            }
        } else if (flagTile[i] != 0) {
            omVibrate(p->padNo, 0xC, 4, 2);
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][4], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][4], 0x58);
                    break;
            }
            if (p->unk10 != 2) {
                CharMotionShiftSet(p->charNo, p->motId[2], 0.0f, 15.0f, 0);
                p->unk10 = 2;
            }
        }
    }
    if (delay < 150) {
        delay = 150;
    }
    if (GwPlayerConf[pl].type != 0) {
        lbl_1_bss_0->unk354 = 0x80000;
        HuPrcChildCreate(fn_1_8C80, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    }
    HuPrcChildCreate(fn_1_EA84, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x80000) == 0) {
        delay--;
        HuPrcVSleep();
    }
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    while (delay > 0) {
        delay--;
        HuPrcVSleep();
    }
    for (i = 4; i-- != 0;) {
        p = &lbl_1_bss_0->player[i];
        if (p->unk10 != 0) {
            CharMotionShiftSet(p->charNo, p->motId[0], 0.0f, 15.0f, 0x40000001);
            p->unk10 = 0;
        }
    }
    emptyCnt = 0;
    for (i = 19; i-- != 0;) {
        if (lbl_1_bss_4->tileOwner[i] == -1) {
            emptyCnt++;
        }
    }
    if (emptyCnt == 0) {
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 2, his->stat);
        lbl_1_bss_4->unk3 |= 4;
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[pl + 0x2C], 0x40000001);
    fn_1_F884();
}

// NONMATCHING: register assignment of locals differs; original keeps a loop counter live from function entry
void fn_1_B614(void)
{
    s32 cur;
    s32 i;
    s32 n;
    s32 total;
    s32 hit;
    s32 mdl;
    s32 mdl2;
    s32 mdl3;
    MGWARS_PLAYER *p;

    cur = lbl_1_bss_4->unk4[lbl_1_bss_4->unk2];
    if ((lbl_1_bss_0->flags & 1) != 0) {
        lbl_1_bss_0->unk360 = 0x42;
        lbl_1_bss_0->unk364 = 60.0f;
        lbl_1_bss_0->unk368 = 0;
        HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        fn_1_57C0(0, 0x78);
    } else if ((lbl_1_bss_0->flags & 8) != 0) {
        lbl_1_bss_0->unk360 = 0x42;
        lbl_1_bss_0->unk364 = 10.0f;
        lbl_1_bss_0->unk368 = 0;
        HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        fn_1_57C0(0, 0);
    } else {
        fn_1_57C0(0, 0x78);
        lbl_1_bss_0->unk360 = 0x42;
        lbl_1_bss_0->unk364 = 80.0f;
        lbl_1_bss_0->unk368 = 1;
        HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        for (i = 60; i-- != 0;) {
            HuPrcVSleep();
        }
    }
    while ((lbl_1_bss_0->flags & 0x200) == 0) {
        HuPrcVSleep();
    }
    if (cur < lbl_1_bss_0->unk120 / 2) {
        cur += lbl_1_bss_0->unk120;
    }
    if (cur < 10) {
        cur += (10 / lbl_1_bss_0->unk120) * lbl_1_bss_0->unk120;
    }
    fn_1_6FA8(2, 2.0f);
    HuPrcChildCreate(fn_1_E674, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x80) == 0) {
        HuPrcVSleep();
    }
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    mdl = lbl_1_bss_0->mdl[0x39];
    Hu3DModelAttrReset(mdl, 1);
    Hu3DModelScaleSet(mdl, 1.0f, 0.0f, 1.0f);
    HuAudFXPlay(0x4B7);
    for (i = 20; i-- != 0;) {
        Hu3DModelScaleSet(mdl, 1.0f, (f32)sin(3.141592653589793 * (f64)(f32)sin(3.141592653589793 * (f64)(f32)cos((3.141592653589793 * (f64)(90.0f * ((f32)i / 20.0f))) / 180.0) * 0.5) * 0.5), 1.0f);
        HuPrcVSleep();
    }
    cur += lbl_1_bss_0->unk120;
    for (i = 0; i <= cur; i++) {
        HuAudFXPlay(0x4B8);
        if (lbl_1_bss_0->unk124 >= 0) {
            Hu3DAnimKill(lbl_1_bss_0->unk124);
        }
        lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->bgAnim[i % lbl_1_bss_0->unk120], lbl_1_bss_0->mdl[0x39], "mg_shot");
        for (n = 5; n-- != 0;) {
            HuPrcVSleep();
        }
    }
    HuAudFXPlay(0x4B9);
    mdl2 = lbl_1_bss_0->mdl[2];
    Hu3DMotionStartEndSet(mdl2, 661.0f, 700.0f);
    Hu3DMotionTimeSet(mdl2, 661.0f);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[2], 0x40000001);
    HuPrcChildCreate(fn_1_6068, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcChildCreate(fn_1_E6FC, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x100) == 0) {
        HuPrcVSleep();
    }
    hit = 0;
    for (i = 0; i < 19; i++) {
        if (lbl_1_bss_4->tileOwner[i] >= 0) {
            hit = ((lbl_1_bss_4->unk0 + 1) % 10) == 0;
            break;
        }
    }
    if (hit != 0) {
        HuPrcChildCreate(fn_1_108C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        fn_1_721C();
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3C], 1);
        mdl3 = lbl_1_bss_0->mdl[3];
        Hu3DMotionStartEndSet(mdl3, 181.0f, 300.0f);
        Hu3DMotionTimeSet(mdl3, 181.0f);
        if (lbl_1_bss_0->unk384 >= 0) {
            HuAudFXStop(lbl_1_bss_0->unk384);
            HuPrcKill(lbl_1_bss_0->unk38C);
        }
        lbl_1_bss_0->unk384 = HuAudFXPlay(0x3AA);
        lbl_1_bss_0->unk388 = 0x78;
        lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        for (i = 4; i-- != 0;) {
            p = &lbl_1_bss_0->player[i];
            omVibrate(p->padNo, 0xF, 4, 2);
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][6], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][6], 0x58);
                    break;
            }
            if (p->unk10 != 1) {
                CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
                p->unk10 = 1;
            }
        }
        fn_1_7138(0xB4);
        HuPrcChildCreate(fn_1_E5E8, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 0x40) == 0) {
            HuPrcVSleep();
        }
        lbl_1_bss_0->flags |= 0x4000;
        HuPrcVSleep();
        lbl_1_bss_4->unk0 = 0;
        lbl_1_bss_4->unk3 |= 2;
    } else {
        lbl_1_bss_4->unk3 &= ~2;
    }
    if (lbl_1_bss_4->unk0 + 1 >= 10) {
        lbl_1_bss_4->unk0 = 0;
    }
    if ((u8)lbl_1_bss_0->mgList[lbl_1_bss_4->unk4[lbl_1_bss_4->unk2]].isBattle != 0) {
        lbl_1_bss_4->unk3 |= 1;
        return;
    }
    lbl_1_bss_4->unk3 &= ~1;
}

void fn_1_C19C(void)
{
    OMOVLHIS *his;
    s32 i;
    s32 mgId;
    s32 mgNo;

    HuPrcChildCreate(fn_1_E784, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x200) == 0) {
        HuPrcVSleep();
    }
    if ((lbl_1_bss_0->flags & 2) != 0) {
        his = omOvlHisGet(0);
        omOvlHisChg(0, his->ovl, 3, his->stat);
        return;
    }
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x40], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x40], 1);
    lbl_1_bss_0->unk360 = 0x43;
    lbl_1_bss_0->unk364 = 90.0f;
    lbl_1_bss_0->unk368 = 2;
    HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    for (i = 60; i-- != 0;) {
        HuPrcVSleep();
    }
    if (lbl_1_bss_0->unk378 >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0->unk378, 0x3E8);
        lbl_1_bss_0->unk378 = -1;
    }
    mgNo = lbl_1_bss_0->mgList[lbl_1_bss_4->unk4[lbl_1_bss_4->unk2]].mgNo;
    lbl_1_bss_0->unk374 = mgNo;
    HuDataDirClose(0x9B0000);
    HuDataDirClose(0x270000);
    CharModelDataClose(-1);
    if ((lbl_1_bss_0->flags & 4) == 0) {
        HuPrcChildCreate(fn_1_328, 0xC8, 0x3000, 0, HuPrcCurrentGet());
    } else {
        lbl_1_bss_0->unk370 = 1;
    }
    WipeCreate(2, 6, 0x1E);
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    while (lbl_1_bss_0->unk370 == 0) {
        HuPrcVSleep();
    }
    GwSystem.mgNo = lbl_1_bss_0->mgList[lbl_1_bss_4->unk4[lbl_1_bss_4->unk2]].unk2 - 0x1F5;
    mgId = lbl_1_bss_0->mgList[lbl_1_bss_4->unk4[lbl_1_bss_4->unk2]].unk2;
    GWMgUnlockSet(mgId);
    GwSystem.mgNo = mgId - 0x1F5;
    lbl_1_bss_4->unk2++;
    lbl_1_bss_4->unk0++;
    if ((lbl_1_bss_0->flags & 4) != 0) {
        GwSystem.mgInstF = 1;
    } else {
        GwSystem.mgInstF = 0;
    }
    omOvlCallEx(DLL_instdll, 1, 0, 0);
    while (1) {
        HuPrcVSleep();
    }
}

// NONMATCHING: stack spills of the model id temporaries and register assignment differ
void fn_1_C620(void)
{
    s32 counts[4];
    s32 i;
    s32 j;
    s32 mdl;
    s8 cur;
    OMOVLHIS *his;
    MGWARS_PLAYER *p;

    counts[0] = counts[1] = counts[2] = counts[3] = 0;
    for (i = 19; i-- != 0;) {
        if (lbl_1_bss_4->tileOwner[i] >= 0) {
            counts[lbl_1_bss_4->tileOwner[i]]++;
        }
    }
    lbl_1_bss_0->unk19 = counts[0];
    for (i = 1; i < 4; i++) {
        if (lbl_1_bss_0->unk19 < counts[i]) {
            lbl_1_bss_0->unk19 = counts[i];
        }
    }
    lbl_1_bss_0->unk18 = 0;
    for (cur = 0; cur < 4; cur++) {
        if (lbl_1_bss_0->unk19 == counts[cur]) {
            lbl_1_bss_0->order[lbl_1_bss_0->unk18] = cur;
            lbl_1_bss_0->unk18++;
        }
    }
    for (cur = lbl_1_bss_0->unk18; cur < 4; cur++) {
        // ORIGINAL BUG: comparison with no effect (probably meant order[cur] = -1); kept for matching, harmless
        lbl_1_bss_0->order[cur] == (s8)-1;
    }
    for (i = 4; i-- != 0;) {
        lbl_1_bss_0->camTarget[i] = lbl_1_data_B0[i];
        lbl_1_bss_0->camPos[i] = lbl_1_data_398[i];
        lbl_1_bss_0->camTarget[i].y += lbl_1_data_3C8[lbl_1_bss_0->player[i].charNo] + (CharModelHeightGet(lbl_1_bss_0->player[i].charNo) - 40.0f);
        lbl_1_bss_0->camPos[i].y += lbl_1_data_3C8[lbl_1_bss_0->player[i].charNo] + (CharModelHeightGet(lbl_1_bss_0->player[i].charNo) - 40.0f);
    }
    lbl_1_bss_0->unk360 = 0x42;
    lbl_1_bss_0->unk364 = 80.0f;
    lbl_1_bss_0->unk368 = 2;
    HuPrcChildCreate(fn_1_498, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    fn_1_57C0(0, 0x78);
    fn_1_6FA8(0, 2.0f);
    HuAudFXPlay(0x10);
    HuPrcChildCreate(fn_1_EB5C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x4000) == 0) {
        HuPrcVSleep();
    }
    while (lbl_1_bss_0->unk360 != -1) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_EBB8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x8000) == 0) {
        HuPrcVSleep();
    }
    HuAudSStreamPauseFadeOut(lbl_1_bss_0->unk378, 1, 0x64);
    lbl_1_bss_0->unk37C = HuAudFXPlay(0x1F);
    lbl_1_bss_0->unk380 = HuAudFXPlay(0x21);
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
    Hu3DCameraCreate(1);
    Hu3DCameraPerspectiveSet(1, 20.0f, 20.0f, 6000.0f, 1.2f);
    Hu3DCameraViewportSet(1, 0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    Hu3DCameraScissorSet(1, 0, 0, 0x280, 0x1E0);
    lbl_1_bss_0->unk394 = 192.0f;
    lbl_1_bss_0->unk398 = 100.0f;
    lbl_1_bss_0->unk39C = 256.0f;
    lbl_1_bss_0->unk3A0 = 256.0f;
    Hu3DZClearLayerSet(0xF);
    if (lbl_1_bss_0->unk390 == 0) {
        lbl_1_bss_0->unk390 = HuSprAnimMake(0x100, 0x100, 2);
        lbl_1_bss_0->unk390->bmp->data = HuMemDirectMallocNum(HEAP_MODEL, lbl_1_bss_0->unk390->bmp->dataSize, 0x10000000);
        memset(lbl_1_bss_0->unk390->bmp->data, 0, lbl_1_bss_0->unk390->bmp->dataSize);
    }
    Hu3DLayerHookSet(6, fn_1_11E8);
    Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[0].x, lbl_1_bss_0->camPos[0].y, lbl_1_bss_0->camPos[0].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[0].x, lbl_1_bss_0->camTarget[0].y, lbl_1_bss_0->camTarget[0].z);
    for (i = 4; i-- != 0;) {
        if (i == 0) {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 3);
        } else {
            Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 2);
        }
    }
    HuPrcVSleep();
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x39], 1);
    if (lbl_1_bss_0->unk124 >= 0) {
        Hu3DAnimKill(lbl_1_bss_0->unk124);
    }
    lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->unk390, lbl_1_bss_0->mdl[0x39], "mg_shot");
    lbl_1_bss_0->flags |= 0x100;
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3B], 0x40000002);
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3B], 1);
    HuPrcChildCreate(fn_1_DA8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    Hu3DModelAttrReset(lbl_1_bss_0->mdl[0x3C], 1);
    fn_1_6F54();
    fn_1_4E94();
    Hu3DModelAttrSet(lbl_1_bss_0->mdl[0], 1);
    for (i = 120; i-- != 0;) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_EC1C, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x10000) == 0) {
        HuPrcVSleep();
    }
    lbl_1_bss_0->flags &= ~0x400;
    HuPrcVSleep();
    HuPrcVSleep();
    mdl = lbl_1_bss_0->mdl[3];
    Hu3DMotionStartEndSet(mdl, 181.0f, 300.0f);
    Hu3DMotionTimeSet(mdl, 181.0f);
    HuAudFXPlay(0x20);
    HuAudFXStop(lbl_1_bss_0->unk37C);
    HuAudFXStop(lbl_1_bss_0->unk380);
    if (lbl_1_bss_0->unk18 != 1) {
        if (lbl_1_bss_0->unk4 != 0x45) {
            lbl_1_bss_0->unk360 = 0x45;
            CamMotionEx2(lbl_1_bss_0->mdl[0x45], 2, 20.0f, 2);
            lbl_1_bss_0->unk360 = -1;
            lbl_1_bss_0->unk4 = 0x45;
        }
        fn_1_50DC();
        lbl_1_bss_0->flags |= 0x2000;
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[4], 1);
        for (cur = lbl_1_bss_0->unk18; cur-- != 0;) {
            switch (lbl_1_bss_0->order[cur]) {
                case 2:
                case 0:
                    HuAudFXPlayPan(0x4C3, 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(0x4C3, 0x58);
                    break;
            }
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x30], 0x40000003);
            Hu3DModelAttrReset(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x30], 1);
            Hu3DMotionTimeSet(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x30], 0.0f);
        }
        if (lbl_1_bss_0->unk384 >= 0) {
            HuAudFXStop(lbl_1_bss_0->unk384);
            HuPrcKill(lbl_1_bss_0->unk38C);
        }
        lbl_1_bss_0->unk384 = HuAudFXPlay(0x39D);
        lbl_1_bss_0->unk388 = -1;
        lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3C], 1);
        for (i = 30; i-- != 0;) {
            HuPrcVSleep();
        }
        HuPrcChildCreate(fn_1_ECA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 0x20000) == 0) {
            HuPrcVSleep();
        }
        if ((lbl_1_bss_0->flags & 0x40) != 0) {
            lbl_1_bss_0->flags &= ~0x40;
            HuWinExClose(lbl_1_bss_0->winId);
            HuWinHomeClear(lbl_1_bss_0->winId);
        }
        for (cur = lbl_1_bss_0->unk18; cur-- != 0;) {
            p = &lbl_1_bss_0->player[lbl_1_bss_0->order[cur]];
            switch (p->playerNo) {
                case 2:
                case 0:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][5], 0x28);
                    break;
                case 1:
                case 3:
                    HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][5], 0x58);
                    break;
            }
            if (p->unk10 != 1) {
                CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
                p->unk10 = 1;
            }
        }
        HuPrcChildCreate(fn_1_1148, 0x64, 0x1000, 0, HuPrcCurrentGet());
    } else {
        cur = lbl_1_bss_0->order[0];
        Hu3DCameraPosSet(1, lbl_1_bss_0->camPos[cur].x, lbl_1_bss_0->camPos[cur].y, lbl_1_bss_0->camPos[cur].z, 0.0f, 1.0f, 0.0f, lbl_1_bss_0->camTarget[cur].x, lbl_1_bss_0->camTarget[cur].y, lbl_1_bss_0->camTarget[cur].z);
        for (i = 4; i-- != 0;) {
            if (i == cur) {
                Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 3);
            } else {
                Hu3DModelCameraSet(lbl_1_bss_0->player[i].mdl, 2);
            }
        }
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0], 1);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[4], 1);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[cur + 0x2C], 0x40000001);
        lbl_1_bss_0->flags |= 0x2000;
        switch (cur) {
            case 2:
            case 0:
                HuAudFXPlayPan(0x4C3, 0x28);
                break;
            case 1:
            case 3:
                HuAudFXPlayPan(0x4C3, 0x58);
                break;
        }
        if (lbl_1_bss_0->unk384 >= 0) {
            HuAudFXStop(lbl_1_bss_0->unk384);
            HuPrcKill(lbl_1_bss_0->unk38C);
        }
        lbl_1_bss_0->unk384 = HuAudFXPlay(0x39D);
        lbl_1_bss_0->unk388 = -1;
        lbl_1_bss_0->unk38C = HuPrcChildCreate(fn_1_182C, 0x64, 0x1000, 0, HuPrcCurrentGet());
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[cur + 0x30], 0x40000003);
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[cur + 0x30], 1);
        Hu3DMotionTimeSet(lbl_1_bss_0->mdl[cur + 0x30], 0.0f);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3C], 1);
        for (i = 30; i-- != 0;) {
            HuPrcVSleep();
        }
        HuPrcChildCreate(fn_1_ECA0, 0x64, 0x1000, 0, HuPrcCurrentGet());
        HuPrcVSleep();
        while ((lbl_1_bss_0->flags2 & 0x20000) == 0) {
            HuPrcVSleep();
        }
        if ((lbl_1_bss_0->flags & 0x40) != 0) {
            lbl_1_bss_0->flags &= ~0x40;
            HuWinExClose(lbl_1_bss_0->winId);
            HuWinHomeClear(lbl_1_bss_0->winId);
        }
        p = &lbl_1_bss_0->player[cur];
        if (p->unk10 != 1) {
            CharMotionShiftSet(p->charNo, p->motId[1], 0.0f, 15.0f, 0);
            p->unk10 = 1;
        }
        HuAudFXPlayPan(lbl_1_data_3FC[p->charNo][5], 0x40);
        HuPrcChildCreate(fn_1_1148, 0x64, 0x1000, 0, HuPrcCurrentGet());
        if (lbl_1_bss_0->unk4 != cur + 0x46) {
            lbl_1_bss_0->unk360 = cur + 0x46;
            CamMotionEx2(lbl_1_bss_0->mdl[cur + 0x46], 2, 30.0f, 1);
            lbl_1_bss_0->unk360 = -1;
            lbl_1_bss_0->unk4 = cur + 0x46;
        }
        switch (cur) {
            case 0:
                fn_1_57C0(1, 0x3C);
                break;
            case 1:
                fn_1_57C0(2, 0x1E);
                break;
            case 2:
                fn_1_57C0(3, 0x69);
                break;
            case 3:
                fn_1_57C0(4, 0x3C);
                break;
        }
    }
    for (cur = 4; cur-- != 0;) {
        p = &lbl_1_bss_0->player[lbl_1_bss_0->order[cur]];
        if (p->unk10 != 1) {
            CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[2], 1);
            if (p->unk10 != 2) {
                CharMotionShiftSet(p->charNo, p->motId[2], 0.0f, 15.0f, 0);
                p->unk10 = 2;
            }
        }
    }
    lbl_1_bss_0->flags &= ~0x100;
    HuPrcVSleep();
    for (i = 300; i-- != 0;) {
        HuPrcVSleep();
    }
    HuPrcChildCreate(fn_1_EED8, 0x64, 0x1000, 0, HuPrcCurrentGet());
    HuPrcVSleep();
    while ((lbl_1_bss_0->flags2 & 0x40000) == 0) {
        HuPrcVSleep();
    }
    his = omOvlHisGet(0);
    lbl_1_bss_0->unk388 = 0;
    if (lbl_1_bss_0->unk378 >= 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0->unk378, 0x3E8);
        lbl_1_bss_0->unk378 = -1;
    }
    if ((lbl_1_bss_0->flags & 0x20) != 0) {
        omOvlHisChg(0, his->ovl, 0, his->stat);
        if ((lbl_1_bss_0->flags & 0x40) != 0) {
            lbl_1_bss_0->flags &= ~0x40;
            HuWinExClose(lbl_1_bss_0->winId);
            HuWinHomeClear(lbl_1_bss_0->winId);
        }
        for (i = 30; i-- != 0;) {
            HuPrcVSleep();
        }
        WipeCreate(2, 6, 0x3C);
        while (WipeCheckEnd() != 0) {
            HuPrcVSleep();
        }
        if (lbl_1_bss_0->unk18 != 1) {
            lbl_1_bss_0->flags &= ~0x800;
            HuPrcVSleep();
        }
        Hu3DCameraKill(1);
        Hu3DLayerHookSet(0xF, 0);
        Hu3DLayerHookSet(6, 0);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x39], 1);
        if (lbl_1_bss_0->bgAnim[lbl_1_bss_0->unk120 / 2] != 0) {
            if (lbl_1_bss_0->unk124 >= 0) {
                Hu3DAnimKill(lbl_1_bss_0->unk124);
            }
            lbl_1_bss_0->unk124 = Hu3DAnimCreate(lbl_1_bss_0->bgAnim[lbl_1_bss_0->unk120 / 2], lbl_1_bss_0->mdl[0x39], "mg_shot");
        }
        for (i = 4; i-- != 0;) {
            p = &lbl_1_bss_0->player[lbl_1_bss_0->order[i]];
            CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[1], 0);
            CharMotionVoiceOnSet(p->charNo, lbl_1_data_9C[2], 0);
        }
        for (i = 4; i-- != 0;) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[i + 0x2C], 0x40000003);
            Hu3DMotionTimeSet(lbl_1_bss_0->mdl[i + 0x2C], 0.0f);
        }
        for (cur = lbl_1_bss_0->unk18; cur-- != 0;) {
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x2C], 0x40000003);
            Hu3DModelAttrSet(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x30], 1);
            Hu3DMotionTimeSet(lbl_1_bss_0->mdl[lbl_1_bss_0->order[cur] + 0x30], 0.0f);
        }
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3B], 0x40000002);
        Hu3DModelAttrSet(lbl_1_bss_0->mdl[0x3B], 1);
        mdl = lbl_1_bss_0->mdl[3];
        Hu3DMotionStartEndSet(mdl, 0.0f, 180.0f);
        Hu3DMotionTimeSet(mdl, 0.0f);
        lbl_1_bss_0->flags &= ~0x20;
        Hu3DModelAttrReset(lbl_1_bss_0->mdl[0], 1);
    } else {
        omOvlHisChg(0, his->ovl, 3, his->stat);
    }
    if ((lbl_1_bss_0->flags & 0x40) != 0) {
        lbl_1_bss_0->flags &= ~0x40;
        HuWinExClose(lbl_1_bss_0->winId);
        HuWinHomeClear(lbl_1_bss_0->winId);
    }
}

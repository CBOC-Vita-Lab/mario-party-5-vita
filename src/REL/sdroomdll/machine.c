#include "REL/sdroomdll.h"
#ifdef TARGET_PC
#include "port/widescreen.h"
#endif
#include "game/audio.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mgdata.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"

#include "math.h"

static void fn_1_51C4(s32 bodyNo, s16 *mdl);
static void fn_1_521C(s32 tireNo, s16 *mdl);
static void fn_1_52E0(s32 gunNo, s16 *mdl);
static void fn_1_5338(s32 armorNo, s16 *mdl);
static float fn_1_5390(s32 tireNo, s16 bodyMdl, s16 *tireMdl, s16 gunMdl, s16 armorMdl);

SdRoomPart lbl_1_data_150[11] = {
    { { 0x1A0017, 0x1A0046, 0xBC0034 }, 0, { 0, 0, 0 } },
    { { 0x1A0018, 0x1A0047, 0xBC0035 }, 5, { 2, -2, 0 } },
    { { 0x1A0019, 0x1A0048, 0xBC0036 }, 5, { 0, 4, 0 } },
    { { 0x1A001A, 0x1A0049, 0xBC0037 }, 5, { 3, 1, 0 } },
    { { 0x1A001B, 0x1A004A, 0xBC0038 }, 7, { 0, 2, 1 } },
    { { 0x1A001C, 0x1A004B, 0xBC0039 }, 7, { -3, 1, 3 } },
    { { 0x1A001D, 0x1A004C, 0xBC003A }, 10, { 4, -4, 0 } },
    { { 0x1A001E, 0x1A004D, 0xBC003B }, 10, { 2, -1, 1 } },
    { { 0x1A001F, 0x1A004E, 0xBC003C }, 15, { -4, 3, 4 } },
    { { 0x1A0020, 0x1A004F, 0xBC003D }, 15, { 2, 2, 2 } },
    { { 0x1A0021, 0x1A0050, 0xBC003E }, 20, { -1, 1, 2 } },
};
SdRoomPart lbl_1_data_200[11] = {
    { { 0x1A0001, 0x1A0030, 0xBC001E }, 0, { 0, 0, 0 } },
    { { 0x1A0002, 0x1A0031, 0xBC0020 }, 5, { 3, 3, -1 } },
    { { 0x1A0003, 0x1A0032, 0xBC0024 }, 5, { -3, -3, 0 } },
    { { 0x1A0004, 0x1A0033, 0xBC0026 }, 5, { 0, 1, -4 } },
    { { 0x1A0005, 0x1A0034, 0xBC0028 }, 7, { 0, -1, -2 } },
    { { 0x1A0006, 0x1A0035, 0xBC002A }, 7, { 4, 4, -1 } },
    { { 0x1A0007, 0x1A0036, 0xBC002C }, 10, { -4, 4, -1 } },
    { { 0x1A0008, 0x1A0037, 0xBC002E }, 10, { -1, -2, 3 } },
    { { 0x1A0009, 0x1A0038, 0xBC002F }, 15, { -100, -100, -100 } },
    { { 0x1A000A, 0x1A0039, 0xBC0031 }, 15, { -1, -1, 2 } },
    { { 0x1A000B, 0x1A003A, 0xBC0032 }, 20, { 0, 1, 1 } },
};
SdRoomPart lbl_1_data_2B0[11] = {
    { { 0x1A000C, 0x1A003B, 0xBE0006 }, 0, { 0, 0, 0 } },
    { { 0x1A000D, 0x1A003C, 0xBE0007 }, 5, { 3, 3, -1 } },
    { { 0x1A000E, 0x1A003D, 0xBE0008 }, 5, { -3, -3, 0 } },
    { { 0x1A000F, 0x1A003E, 0xBE0009 }, 5, { 0, 1, -3 } },
    { { 0x1A0010, 0x1A003F, 0xBE000A }, 7, { -1, -2, -2 } },
    { { 0x1A0011, 0x1A0040, 0xBE000B }, 7, { 4, 4, -1 } },
    { { 0x1A0012, 0x1A0041, 0xBE000C }, 10, { -4, -4, -1 } },
    { { 0x1A0013, 0x1A0042, 0xBE000D }, 10, { 1, 1, -4 } },
    { { 0x1A0014, 0x1A0043, 0xBE000E }, 15, { -100, -100, -100 } },
    { { 0x1A0015, 0x1A0044, 0xBE000F }, 15, { -2, 2, -1 } },
    { { 0x1A0016, 0x1A0045, 0xBE0010 }, 20, { 1, 2, -3 } },
};
SdRoomPart lbl_1_data_360[13] = {
    { { 0x1A0022, 0x1A0051, 0xBC003F }, 0, { -1, 1, 0 } },
    { { 0x1A0023, 0x1A0052, 0xBC0040 }, 5, { -1, 3, 0 } },
    { { 0x1A0024, 0x1A0053, 0xBC0041 }, 5, { 2, -2, 0 } },
    { { 0x1A0025, 0x1A0054, 0xBC0042 }, 7, { 0, -1, 0 } },
    { { 0x1A0026, 0x1A0055, 0xBC0043 }, 7, { 1, 0, 0 } },
    { { 0x1A0027, 0x1A0056, 0xBC0044 }, 7, { 2, 0, 0 } },
    { { 0x1A0028, 0x1A0057, 0xBC0045 }, 10, { 3, -1, 0 } },
    { { 0x1A0029, 0x1A0058, 0xBC0046 }, 10, { 2, 2, 0 } },
    { { 0x1A002A, 0x1A0059, 0xBC0047 }, 15, { 4, -3, 0 } },
    { { 0x1A002B, 0x1A005A, 0xBC0048 }, 15, { 1, 0, 0 } },
    { { 0x1A002C, 0x1A005B, 0xBC0049 }, 20, { 3, -3, 0 } },
    { { 0x1A002D, 0x1A005C, 0xBC004A }, 30, { 4, -1, 0 } },
    { { 0x1A002E, 0x1A005D, 0xBC004B }, 30, { 2, 2, 0 } },
};
SdRoomPart lbl_1_data_430[11] = {
    { { 0x0, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x1, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x2, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x3, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x4, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x5, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x6, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x7, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x8, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x9, 0x0, 0x0 }, 0, { 0, 0, 0 } },
    { { 0x190060, 0x0, 0x0 }, 0, { 0, 0, 0 } },
};
SdRoomPart *lbl_1_data_4E0[5] = {
    lbl_1_data_150,
    lbl_1_data_200,
    lbl_1_data_2B0,
    lbl_1_data_360,
    lbl_1_data_430,
};

s16 lbl_1_data_4F4[6] = { 11, 11, 11, 13, 10, 0 };

SdRoomTire lbl_1_data_500[11] = {
    { { 0xBC001E, 0xBC001F, 0xBC001E, 0xBC001F }, { 0, 0, 0 }, 50.0f, 50.0f, 50.0f, 30.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0020, 0xBC0021, 0xBC0022, 0xBC0023 }, { 3, 3, -1 }, 50.0f, 40.0f, 60.0f, 35.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0024, 0xBC0025, 0xBC0024, 0xBC0025 }, { -3, -3, 0 }, 56.0f, 56.0f, 56.0f, 50.0f, 0.0f, 80.0f, 0x1 },
    { { 0xBC0026, 0xBC0027, 0xBC0026, 0xBC0027 }, { 0, 1, -4 }, 50.0f, 50.0f, 50.0f, 20.0f, 0.0f, 0.0f, 0x0 },
    { { 0xBC0028, 0xBC0029, 0xBC0028, 0xBC0029 }, { 0, -1, -2 }, 50.0f, 50.0f, 50.0f, 28.0f, 0.0f, 0.0f, 0x10 },
    { { 0xBC002A, 0xBC002B, 0xBC002A, 0xBC002B }, { 4, 4, -1 }, 40.0f, 40.0f, 40.0f, 40.0f, 0.0f, 110.0f, 0x1 },
    { { 0xBC002C, 0xBC002D, 0xBC002C, 0xBC002D }, { -4, -4, -1 }, 56.0f, 56.0f, 56.0f, 50.0f, 0.0f, 80.0f, 0x1 },
    { { 0xBC002E, 0xBC002E, 0xBC002E, 0xBC002E }, { -1, -2, 3 }, 30.0f, 90.0f, 90.0f, 80.0f, 0.0f, 80.0f, 0x52 },
    { { 0xBC002F, 0xBC0030, 0xBC002F, 0xBC0030 }, { 0, 0, 0 }, 50.0f, 50.0f, 50.0f, 40.0f, 0.0f, 0.0f, 0x80 },
    { { 0xBC0031, 0xBC0031, 0xBC0031, 0xBC0031 }, { -1, -1, 2 }, 70.0f, 50.0f, 50.0f, 100.0f, 0.0f, 100.0f, 0x52 },
    { { 0xBC0032, 0xBC0033, 0xBC0032, 0xBC0033 }, { 0, 1, 1 }, 50.0f, 50.0f, 50.0f, 28.0f, 0.0f, 0.0f, 0x20 },
};
SdRoomBody lbl_1_data_768[11] = {
    { 0xBC0034, 0, 0, 0, 120.0f, 180.0f, 2 },
    { 0xBC0035, 2, -2, 0, 130.0f, 220.0f, 4 },
    { 0xBC0036, 0, 4, 0, 125.0f, 180.0f, 1 },
    { 0xBC0037, 3, 1, 0, 90.0f, 240.0f, 2 },
    { 0xBC0038, 0, 2, 1, 90.0f, 180.0f, 1 },
    { 0xBC0039, -3, 1, 3, 120.0f, 170.0f, 2 },
    { 0xBC003A, 4, -4, 0, 90.0f, 160.0f, 2 },
    { 0xBC003B, 2, -1, 1, 90.0f, 200.0f, 2 },
    { 0xBC003C, -4, 3, 4, 80.0f, 180.0f, 2 },
    { 0xBC003D, 2, 2, 2, 90.0f, 185.0f, 4 },
    { 0xBC003E, -1, 1, 2, 80.0f, 190.0f, 2 },
};
SdRoomGun lbl_1_data_89C[13] = {
    { 0xBC003F, 0xBC004C, 0, -1, 1, 5, 24 },
    { 0xBC0040, 0xBC004D, 3, -1, 1, 9, 6 },
    { 0xBC0041, 0xBC004E, -2, 2, 1, 3, 1 },
    { 0xBC0042, 0xBC004F, -1, 0, 1, 4, 30 },
    { 0xBC0043, 0xBC0050, 0, 1, 2, 4, 18 },
    { 0xBC0044, -1, 0, 2, 1, 2, 1 },
    { 0xBC0045, -1, -1, 3, 1, 1, 1 },
    { 0xBC0046, 0xBC0051, 2, 2, 1, 3, 40 },
    { 0xBC0047, 0xBC0052, -3, 4, 1, 2, 60 },
    { 0xBC0048, 0xBC0053, 0, 1, 1, 4, 18 },
    { 0xBC0049, 0xBC0054, -3, 4, 1, 1, 60 },
    { 0xBC004A, -1, -3, 4, 1, 1, 1 },
    { 0xBC004B, 0xBC0055, -2, 2, 1, 4, 30 },
};
SdRoomBullet lbl_1_data_A08[13] = {
    { 1, 5, 5, { 2400.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f }, { 0, 0, 0, 16, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 10, 8, { 1800.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f }, { 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0, 0 } },
    { 2, 3, 3, { 1680.0f, 60.0f, 40.0f, 400.0f, 0.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 4, 5, { 180.0f, 0.0f, 30.0f, 200.0f, 90.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 4, 4, { 2400.0f, 0.0f, 30.0f, 0.0f, 0.0f, 600.0f }, { 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 2, 6, 6, { 3600.0f, 0.0f, 70.0f, 0.0f, 0.0f, 100.0f }, { 0, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 6, 6, { 0.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f }, { 0, 0, 0, 0, 0, 30, 0, 0, 0, 0, 0, 0 } },
    { 0, 3, 15, { 3600.0f, 0.0f, 30.0f, 0.0f, 0.0f, 100.0f }, { 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0 } },
    { 0, 2, 4, { 2880.0f, 0.0f, 30.0f, 400.0f, 0.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 7, 4, { 300.0f, 0.0f, 30.0f, 300.0f, 60.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 20, 0 } },
    { 0, 2, 3, { 2880.0f, 0.0f, 30.0f, 600.0f, 0.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
    { 0, 2, 4, { 2880.0f, 0.0f, 40.0f, 0.0f, 0.0f, 100.0f }, { 0, 0, 0, 8, 0, 0, 0, 0, 12, 0, 0, 0 } },
    { 1, 5, 5, { 110.0f, 60.0f, 40.0f, 400.0f, 0.0f, 100.0f }, { 0, 0, 0, 64, 25, 0, 0, 0, 0, 0, 0, 0 } },
};
s32 lbl_1_data_B4C[11][5] = {
    { -1, 0, 0, 0, 0 },
    { -1, 3, 3, -1, 0 },
    { -1, -3, -3, 0, 0 },
    { -1, 0, 1, -3, 0 },
    { -1, -1, -2, -2, 0 },
    { -1, 4, 4, -1, 0 },
    { -1, -4, -4, -1, 0 },
    { -1, 1, 1, -4, 0 },
    { -1, 0, 0, 0, 0 },
    { -1, -2, 2, -1, 0 },
    { -1, 1, 2, -3, 1 },
};

s32 lbl_1_data_F28[12] = {
    0xBC0012, 0xBC0013, 0xBC0014, 0xBC0015, 0xBC0016, 0xBC0017,
    0xBC0018, 0xBC0019, 0xBC001A, 0xBC001B, 0xBC001C, 0xBC001D,
};

char lbl_1_data_F58[] = "itemhook_a";
char lbl_1_data_F63[] = "itemhook_b";
char lbl_1_data_F6E[] = "itemhook_e";
char lbl_1_data_F79[] = "itemhook_f";
char lbl_1_data_F84[] = "itemhook_m";
char lbl_1_data_F8F[] = "itemhook_n";
char lbl_1_data_F9A[] = "itemhook_gf";
char lbl_1_data_FA6[] = "itemhook_v";
char lbl_1_data_FB1[] = "itemhook_w";
char lbl_1_data_FBC[] = "itemhook_x";
char lbl_1_data_FC7[] = "itemhook_w2";
char lbl_1_data_FD3[] = "itemhook_x2";
char lbl_1_data_FDF[] = "itemhook_z";
char lbl_1_data_FEA[] = "itemhook_t1";
char lbl_1_data_FF6[] = "itemhook_t2";
char lbl_1_data_1002[] = "itemhook_t3";
char lbl_1_data_100E[] = "itemhook_t4";

char *lbl_1_data_101C[17] = {
    lbl_1_data_F58,
    lbl_1_data_F63,
    lbl_1_data_F6E,
    lbl_1_data_F79,
    lbl_1_data_F84,
    lbl_1_data_F8F,
    lbl_1_data_F9A,
    lbl_1_data_FA6,
    lbl_1_data_FB1,
    lbl_1_data_FBC,
    lbl_1_data_FC7,
    lbl_1_data_FD3,
    lbl_1_data_FDF,
    lbl_1_data_FEA,
    lbl_1_data_FF6,
    lbl_1_data_1002,
    lbl_1_data_100E,
};

void fn_1_3E8C(s16 cat, s16 no)
{
    GwSdCommon.partFlag[cat] |= 1 << no;
}

s32 fn_1_3EC0(s16 cat, s16 no)
{
    if (cat == 4) {
        return 1;
    }
    return GW_SDPART_FLAG(cat) & (1 << no);
}

void fn_1_3F00(void)
{
    GWSDCOMMON *sd = &GwSdCommon;

    lbl_1_bss_5C8[0] = -1;
    lbl_1_bss_5C8[1] = -1;
    lbl_1_bss_5C8[2] = -1;
    lbl_1_bss_5C8[3] = -1;
    if (sd->extCharSelF == 0) {
        lbl_1_bss_5C8[0] &= ~0x100;
        lbl_1_bss_5C8[1] &= ~0x100;
        lbl_1_bss_5C8[2] &= ~0x100;
        lbl_1_bss_5C8[3] &= ~0x100;
    }
    if (sd->battleEasyWinF == 0 || sd->battleNormalWinF == 0 || sd->battleHardWinF == 0
        || sd->flagEasyWinF == 0 || sd->flagNormalWinF == 0 || sd->flagHardWinF == 0
        || sd->rabbitEasyWinF == 0 || sd->rabbitNormalWinF == 0 || sd->rabbitHardWinF == 0) {
        lbl_1_bss_5C8[0] &= ~0x400;
        lbl_1_bss_5C8[1] &= ~0x400;
        lbl_1_bss_5C8[2] &= ~0x400;
        lbl_1_bss_5C8[3] &= ~0x400;
    }
    if ((sd->partFlag[0] & 0x7FF) != 0x7FF || (sd->partFlag[1] & 0x7FF) != 0x7FF
        || (sd->partFlag[2] & 0x7FF) != 0x7FF || (sd->partFlag[3] & 0x7FF) != 0x7FF) {
        lbl_1_bss_5C8[3] &= ~0x1800;
    }
}

s16 fn_1_414C(s16 cat, s16 no)
{
    s32 have;

    if (GW_UNLOCKED((lbl_1_bss_5C8[cat] & (1 << no)) != 0) == 0) {
        return 1;
    }
    if (cat == 4) {
        have = 1;
    } else {
        have = GW_SDPART_FLAG(cat) & (1 << no);
    }
    if (have != 0) {
        return 2;
    }
    if (lbl_1_data_4E0[cat][no].cost > GwCommon.sdPoint[cat]) {
        return 3;
    }
    return 0;
}

void fn_1_4238(s16 arg0)
{
    OMOVLHIS *his;

    if (WipeCheck() == 0) {
        WipeCreate(2, 0, 60);
        HuAudFadeOut(1000);
    }
    while (WipeCheckEnd() != 0) {
        HuPrcVSleep();
    }
    HuDataDirClose(0xBD0000);
    HuDataDirClose(0xBE0000);
    HuDataDirClose(0xBC0000);
    his = omOvlHisGet(0);
    omOvlHisChg(0, his->ovl, arg0, his->stat);
    omOvlCallEx(DLL_sd00dll, 1, 0, 0);
    while (1) {
        HuPrcVSleep();
    }
}

void fn_1_42E0(SdRoomMachine *m, s16 body, s16 tire, s16 gun, s16 armor)
{
    s16 i;

    m->bodyNo = body;
    m->tireNo = tire;
    m->gunNo = gun;
    m->armorNo = (armor == -1) ? 0x40 : armor;
    HuDataDirClose(0xBE0000);
    HuDataDirClose(0xE70000);
    if (body != -1) {
        fn_1_51C4(body, &m->bodyMdl);
        Hu3DModelAttrSet(m->bodyMdl, 0x40000082);
    }
    if (tire != -1) {
        fn_1_521C(tire, m->tireMdl);
        for (i = 0; i < 4; i++) {
            if (m->tireMdl[i] != -1) {
                Hu3DModelAttrSet(m->tireMdl[i], 0x40000082);
            }
        }
    }
    if (gun != -1) {
        fn_1_52E0(gun, &m->gunMdl);
        Hu3DModelAttrSet(m->gunMdl, 0x40000082);
    } else {
        m->gunMdl = -1;
    }
    if (armor != -1 && armor != 0x40) {
        fn_1_5338(armor, &m->armorMdl);
        Hu3DModelAttrSet(m->armorMdl, 0x40000082);
    } else {
        m->armorMdl = -1;
    }
    if (tire != -1) {
        m->hookOfs = fn_1_5390(tire, m->bodyMdl, m->tireMdl, m->gunMdl, m->armorMdl);
        if (tire == 5) {
            m->hookOfs += 5.0f;
        }
        if (body == 3) {
            m->hookOfs += 5.0f;
        }
    }
    Hu3DModelAttrReset(m->bodyMdl, 1);
    Hu3DModelAttrSet(m->bodyMdl, 0x4000);
}

void fn_1_44E4(SdRoomMachine *m, s16 body, s16 tire, s16 gun, s16 armor)
{
    fn_1_42E0(m, body, tire, gun, armor);
    HuDataDirClose(0xBC0000);
}

void fn_1_4534(SdRoomMachine *m, float x, float y, float z)
{
    if (m->bodyNo != -1) {
        Hu3DModelPosSet(m->bodyMdl, x, y + m->hookOfs, z);
    }
}

void fn_1_4590(SdRoomMachine *m, float x, float y, float z)
{
    if (m->bodyNo != -1) {
        Hu3DModelRotSet(m->bodyMdl, x, y, z);
    }
}

void fn_1_45E4(SdRoomMachine *m, float x, float y, float z)
{
    if (m->bodyNo != -1) {
        Hu3DModelScaleSet(m->bodyMdl, x, y, z);
    }
}

void fn_1_4638(SdRoomMachine *m, s16 cameraBit)
{
    if (m->bodyNo != -1) {
        Hu3DModelCameraSet(m->bodyMdl, cameraBit);
    }
}

void fn_1_4680(SdRoomMachine *m, s16 layerNo)
{
    if (m->bodyNo != -1) {
        Hu3DModelLayerSet(m->bodyMdl, layerNo);
    }
}

void fn_1_46C4(SdRoomMachine *m, s32 visible)
{
    if (m->bodyNo != -1) {
        if (visible != 0) {
            Hu3DModelAttrReset(m->bodyMdl, 1);
            return;
        }
        Hu3DModelAttrSet(m->bodyMdl, 1);
    }
}

void fn_1_4724(SdRoomMachine *m)
{
    s16 i;

    if (m->bodyNo != -1) {
        Hu3DModelKill(m->bodyMdl);
    }
    if (m->tireNo != -1) {
        for (i = 0; i < 4; i++) {
            if (m->tireMdl[i] != -1) {
                Hu3DModelKill(m->tireMdl[i]);
            }
        }
    }
    if (m->gunNo != -1) {
        Hu3DModelKill(m->gunMdl);
    }
    if (m->armorNo != -1) {
        Hu3DModelKill(m->armorMdl);
    }
    for (i = 0; i < 4; i++) {
        (&m->bodyNo)[i] = -1;
    }
}

void fn_1_480C(SdRoomMachine *m)
{
    s16 i;

    for (i = 0; i < 4; i++) {
        (&m->bodyNo)[i] = -1;
    }
}

// NONMATCHING: operand load order of cam->fov in the two sin() calls differs (97.7%)
void fn_1_484C(s16 layerNo)
{
    Mtx44 proj;
    Mtx mtx;
    Vec pos;
    Vec target;
    Vec up;
    HU3DCAMERA *cam = &Hu3DCamera[Hu3DCameraNo];
    GXColor color = { 0, 0, 0, 0 };
    float f31;
    if (Hu3DCameraNo == 2) {
        C_MTXPerspective(proj, cam->fov, cam->aspect, cam->near, cam->far);
        GXSetProjection(proj, GX_PERSPECTIVE);
        GXSetViewport(cam->viewportX, cam->viewportY, cam->viewportW, cam->viewportH, cam->viewportNear, cam->viewportFar);
        GXSetScissor(cam->scissorX, cam->scissorY, cam->scissorW, cam->scissorH);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_RGBA6, 0);
        color.a = 255.0f * lbl_1_bss_5B8;
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColor(GX_TEVREG0, color);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
        GXSetCullMode(GX_CULL_NONE);
        GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_AND, GX_GEQUAL, 1);
        GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
        GXSetColorUpdate(GX_TRUE);
        GXSetNumChans(1);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_SPEC);
        pos.x = pos.y = pos.z = 0.0f;
        target.x = target.y = 0.0f;
        target.z = -100.0f;
        up.x = up.z = 0.0f;
        up.y = 1.0f;
        C_MTXLookAt(mtx, &pos, &up, &target);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        f31 = cam->far - 1.0f;
        pos.x = 1.2f * (f31 * -sin(0.5f * cam->fov));
#ifdef TARGET_PC
        pos.x *= PortWsCoverScale(); /* cover the side areas of a wide picture too */
#endif
        pos.y = 0.8333333134651184 * (f31 * -sin(0.5f * cam->fov));
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(-pos.x, -pos.y, -f31);
        GXPosition3f32(pos.x, -pos.y, -f31);
        GXPosition3f32(pos.x, pos.y, -f31);
        GXPosition3f32(-pos.x, pos.y, -f31);
        GXEnd();
    }
}

void fn_1_4D0C(s16 layerNo)
{
    s16 i;

    lbl_1_bss_5C6++;
    if (lbl_1_bss_5C6 == 1) {
        Hu3DLayerHookSet(layerNo, fn_1_484C);
        lbl_1_bss_5C4 = layerNo;
        lbl_1_bss_5B8 = 0.0f;
        for (i = 1; i <= 10; i++) {
            lbl_1_bss_5B8 = 0.5 * (i / 10.0);
            HuPrcVSleep();
        }
    }
}

void fn_1_4E14(void)
{
    s16 i;

    lbl_1_bss_5C6--;
    if (lbl_1_bss_5C6 < 0) {
        lbl_1_bss_5C6 = 0;
        return;
    }
    if (lbl_1_bss_5C6 == 0) {
        for (i = 1; i <= 10; i++) {
            lbl_1_bss_5B8 = 0.5 * (1.0 - (i / 10.0));
            HuPrcVSleep();
        }
        Hu3DLayerHookReset(lbl_1_bss_5C4);
    }
}

u16 fn_1_4F24(u16 playerMask)
{
    s16 btn;
    s16 i;

    i = btn = 0;
    for (; i < 4; i++) {
        if (((1 << i) & playerMask) != 0) {
            btn |= HuPadBtn[i];
        }
        lbl_1_bss_5BC[i] = HuPadBtn[i];
    }
    return btn;
}

u16 fn_1_4FD0(u16 playerMask)
{
    s16 btn;
    s16 i;

    i = btn = 0;
    for (; i < 4; i++) {
        if (((1 << i) & playerMask) != 0) {
            btn |= HuPadBtnDown[i];
        }
        lbl_1_bss_5BC[i] = HuPadBtnDown[i];
    }
    return btn;
}

u16 fn_1_507C(u16 playerMask)
{
    s16 btn;
    s16 i;

    i = btn = 0;
    for (; i < 4; i++) {
        if (((1 << i) & playerMask) != 0) {
            btn |= HuPadDStkRep[i];
        }
        lbl_1_bss_5BC[i] = HuPadDStkRep[i];
    }
    return btn;
}

u16 fn_1_5118(u16 playerMask)
{
    s16 btn;
    s16 i;

    i = btn = 0;
    for (; i < 4; i++) {
        if (((1 << i) & playerMask) != 0) {
            btn |= HuPadBtnRep[i];
        }
        lbl_1_bss_5BC[i] = HuPadBtnRep[i];
    }
    return btn;
}

static void fn_1_51C4(s32 bodyNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_768[bodyNo].dataNum, 0x10000000, HEAP_MODEL));
}

static void fn_1_521C(s32 tireNo, s16 *mdl)
{
    u32 flags;
    s32 layout;
    s32 i;

    flags = lbl_1_data_500[tireNo].flags;
    layout = flags & 0xF;
    for (i = 0; i < 4; i++) {
        mdl[i] = -1;
        if (layout == 1) {
            if (i >= 2) {
                continue;
            }
        } else if (layout == 2 && i >= 1) {
            continue;
        }
        mdl[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_500[tireNo].dataNum[i], 0x10000000, HEAP_MODEL));
    }
}

static void fn_1_52E0(s32 gunNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_89C[gunNo].dataNum, 0x10000000, HEAP_MODEL));
}

static void fn_1_5338(s32 armorNo, s16 *mdl)
{
    *mdl = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_F28[armorNo], 0x10000000, HEAP_MODEL));
}

static float fn_1_5390(s32 tireNo, s16 bodyMdl, s16 *tireMdl, s16 gunMdl, s16 armorMdl)
{
    float ofs;
    u32 flags;
    s32 layout;
    s32 i;

    ofs = 0.0f;
    if (bodyMdl == -1) {
        return ofs;
    }
    flags = lbl_1_data_500[tireNo].flags;
    layout = flags & 0xF;
    for (i = 0; i < 4; i++) {
        if (tireMdl[i] == -1) {
            continue;
        }
        if (layout == 0) {
            Hu3DModelHookSet(bodyMdl, lbl_1_data_101C[i], tireMdl[i]);
            ofs = lbl_1_data_500[tireNo].hookOfs;
        } else if (layout == 1) {
            if (i < 2) {
                Hu3DModelHookSet(bodyMdl, lbl_1_data_101C[i + 4], tireMdl[i]);
                ofs = lbl_1_data_500[tireNo].hookOfs;
            }
        } else if (i < 1) {
            Hu3DModelHookSet(bodyMdl, lbl_1_data_101C[7], tireMdl[i]);
            ofs = lbl_1_data_500[tireNo].hookOfs + lbl_1_data_500[tireNo].hookOfs2;
        }
    }
    if (gunMdl != -1) {
        Hu3DModelHookSet(bodyMdl, lbl_1_data_101C[6], gunMdl);
    }
    if (armorMdl != -1) {
        Hu3DModelHookSet(bodyMdl, lbl_1_data_101C[12], armorMdl);
    }
    return ofs;
}

#include "game/audio.h"
#include "game/data.h"
#include "game/esprite.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/sprite.h"
#include "game/window.h"
#include "game/wipe.h"
#include "math.h"

#include "REL/carddll.h"

// Card selection work: id[slot] = player order, pos[player] = chosen slot
typedef struct {
    s32 id[4];
    s32 pos[4];
} CardSortWork;

// unit functions
void fn_1_FA24(void);
void fn_1_FB10(void);
s32 fn_1_FB88(CARDWORK *arg0);
s32 fn_1_FCD4(CARDWORK *arg0);
s32 fn_1_11C48(CARDWORK *arg0);
s32 fn_1_12440(s32 arg0);
s32 fn_1_127F8(void);
s32 fn_1_12E04(void);
s32 fn_1_1328C(s32 arg0);
s32 fn_1_13728(CARDWORK *arg0);
s32 fn_1_15D38(CARDWORK *arg0);
s32 fn_1_1658C(CARDWORK *arg0);
s32 fn_1_16DBC(CARDWORK *arg0);
void fn_1_2FFAC(CARDWORK *arg0);
s32 fn_1_198F4(CARDWORK *arg0);
s32 Hu3D3Dto2D(Vec *src, s16 cameraBit, Vec *dst); // TODO(shared header): game/hsfex.h declares these void, but the original unit saw int returns
s32 Hu3DMtxRotGet(Mtx src, Vec *dst);
s32 fn_1_182E0(CARDWORK *arg0);
s32 fn_1_187FC(CARDWORK *arg0, s32 arg1);
void fn_1_20DE4(s32 arg0, CARDWORK *arg1);
s32 fn_1_1AB2C(CARDWORK *arg0);
s32 fn_1_21CA4(s32 arg0, CARDWORK *arg1);
s32 fn_1_227A4(s32 arg0, CARDWORK *arg1);
s32 fn_1_258E4(CARDWORK *arg0);
s32 fn_1_1B2F0(CARDWORK *arg0);
void fn_1_4149C(s32 arg0);
void fn_1_3FD5C(void);
extern s16 lbl_1_bss_430[4][7];
f32 *fn_1_25444(Vec *rot, Vec *arg1);
void fn_1_25518(s32 arg0);
void fn_1_28CA8(CARDWORK *arg0, s32 arg1, s32 arg2);
s32 fn_1_2A260(CARDWORK *arg0);
s32 fn_1_2930C(CARDWORK *arg0);
void fn_1_2FBCC(CARDWORK *arg0);
void fn_1_2FEF4(CARDWORK *arg0);
void fn_1_303E0(CARDWORK *arg0);
void fn_1_304D8(CARDWORK *arg0, s32 *arg1);
void fn_1_305B4(CARDWORK *arg0, u8 arg1);
void fn_1_30910(void);
void fn_1_30B00(CARDWORK *arg0, s32 arg1);
// TODO(shared header): include/REL/carddll.h
void fn_1_3F540(s32 arg0, s16 arg1, s32 arg2);
void fn_1_3F3D8(s32 arg0, s16 arg1, Vec pos);
void fn_1_5500(CARDWORK *arg0);
s32 fn_1_F2A8(s32 arg0, s32 arg1, s32 arg2); // card.c declares this static
void fn_1_F104(s32 arg0, s32 arg1);
void fn_1_F1A8(s32 arg0, s32 arg1);
s32 fn_1_EB38(s32 arg0, s32 arg1);
s32 fn_1_36C00(CARDWORK *arg0);
s32 fn_1_3EA44(CARDWORK *arg0);
s32 fn_1_325F4(CARDWORK *arg0);
s32 fn_1_5710(CARDWORK *arg0, s32 arg1, s32 arg2);
s32 fn_1_5248(CARDWORK *arg0);
void fn_1_352D0(CARDWORK *arg0);
s32 fn_1_47AA8(CARDWORK *arg0);
s32 fn_1_3F714(s32 arg0, s16 arg1);
void fn_1_4EDB8(Vec *dst, Vec src, f32 x, f32 y);
void fn_1_290BC(s32 arg0);
s32 fn_1_2B10C(CARDWORK *arg0);
s32 fn_1_2B280(CARDWORK *arg0);
s32 fn_1_2E548(CARDWORK *arg0);
// TODO(shared header): include/REL/carddll.h
s32 fn_1_3FC50(CARDWORK *arg0);
s32 fn_1_42EDC(CARDWORK *arg0);
s32 fn_1_25624(CARDWORK *arg0);
s32 fn_1_502DC(s32 charNo);
// TODO(shared header): camera.c declares these static, but they are external symbols
void fn_1_317F0(Vec *pos, Vec *v, Vec *target, Vec *target2);
s32 fn_1_319D4(f32 arg0);
void fn_1_31AC0(Vec *arg0, Vec *arg1); // TODO(shared header): camera.c declares this static
void fn_1_AB64(s32 row, s32 col, s32 flags); // TODO(shared header): card.c declares this static

// externs from other units
s32 fn_1_8D04(s32, s16, s32);
extern s32 lbl_1_bss_8[2];
extern s32 lbl_1_bss_1168[3];
extern s32 lbl_1_bss_1174;
extern s32 lbl_1_bss_11DC;
extern s32 lbl_1_bss_1298[3];
extern s16 lbl_1_bss_0[4];
extern s32 lbl_1_bss_20[10];

// TODO(shared header): include/REL/carddll.h (cross-unit declarations, owned by another worker)
extern s32 lbl_1_bss_3F0;
extern s16 lbl_1_bss_3F4[30];
extern s16 lbl_1_bss_478[10][10];
extern s32 lbl_1_bss_8C4[10][10];
void fn_1_9C74(Vec *pos, s32 x, s32 y, s32 a, s32 b);
s32 fn_1_30FA4(s32 arg0, void *arg1);
s16 fn_1_36A60(void);
void fn_1_36A70(Vec *pos);
void fn_1_36B78(void);
s32 fn_1_3ED3C(s32 arg0, Vec pos);
void fn_1_36828(void);
void fn_1_36B10(s32 arg0);
void fn_1_3F278(s32 arg0, s16 arg1);
#ifdef TARGET_PC
extern void fn_1_4F144(s32, Vec *, Vec *, s32, s32, f32); /* kr_audit */
#define fn_1_4F144(a0, a1, a2, a3, a4, a5) (fn_1_4F144)(a0, (&(a1)), (&(a2)), a3, a5, a4)
#else
void fn_1_4F144(s32 arg0, Vec to, Vec from, s32 frames, f32 time, s32 se);
#endif
s32 fn_1_4F1EC(s32 arg0, Vec *pos);
void fn_1_4FBC8(CARDWORK *arg0, s32 arg1);
void fn_1_4FBFC(CARDWORK *arg0, s32 arg1);
void fn_1_4FFEC(void);
void fn_1_17BE8(CARDWORK *arg0, s32 arg1);
void fn_1_9DA8(Vec *pos, CARDWORK *arg1);
void fn_1_31710(Vec *pos);
void fn_1_31788(Vec *pos);
extern s16 lbl_1_bss_468[4];
extern s16 lbl_1_bss_470[4];
void fn_1_3F6B0(s32 arg0, s32 arg1, Vec scale);
void fn_1_502E0(s32 arg0);
void fn_1_50460(void);
void fn_1_18054(s32 arg0, s32 arg1);
extern s32 lbl_1_bss_12A8[16]; // TODO(shared header): status-unit struct, fields used: [2] charNo, [10] 0x28, [14] 0x38
extern s32 lbl_1_bss_14;
extern s16 lbl_1_bss_5C;
extern u8 lbl_1_bss_5E;

u32 lbl_1_data_B0[122] = {
    0x00110000,
    0x00110001,
    0x00110002,
    0x00110003,
    0x00110004,
    0x00110005,
    0x00110006,
    0x00110007,
    0x00110008,
    0x00110009,
    0x0011000A,
    0x0011000B,
    0x0011000C,
    0x0011000D,
    0x0011000E,
    0x0011000F,
    0x00110010,
    0x00110011,
    0x00110012,
    0x00110013,
    0x00110014,
    0x00110015,
    0x00110016,
    0x00110017,
    0x00110018,
    0x00110019,
    0x0011001A,
    0x0011001B,
    0x0011001C,
    0x0011001D,
    0x0011001E,
    0x0011001F,
    0x00110020,
    0x00110021,
    0x00110022,
    0x00110023,
    0x00110024,
    0x00110025,
    0x00110026,
    0x00110027,
    0x00110028,
    0x00110029,
    0x0011002A,
    0x0011002B,
    0x0011002C,
    0x0011002D,
    0x0011002E,
    0x0011002F,
    0x00110030,
    0x00110031,
    0x00110032,
    0x00110033,
    0x00110034,
    0x00110035,
    0x00110036,
    0x00110037,
    0x00110038,
    0x00110040,
    0x00110041,
    0x00110042,
    0x00110043,
    0x00110044,
    0x00110045,
    0x00110046,
    0x00110047,
    0x00110048,
    0x00110049,
    0x0011004A,
    0x0011004B,
    0x0011004C,
    0x0011004D,
    0x0011004E,
    0x0011004F,
    0x00110050,
    0x00110051,
    0x00110052,
    0x00110053,
    0x00110054,
    0x00110055,
    0x00110056,
    0x00110057,
    0x00110058,
    0x00110059,
    0x0011005A,
    0x0011005B,
    0x0011005C,
    0x0011005D,
    0x0011005E,
    0x0011005F,
    0x00110060,
    0x00110061,
    0x00110062,
    0x00110063,
    0x00110064,
    0x00110065,
    0x00110066,
    0x00110067,
    0x00110068,
    0x00110069,
    0x0011006A,
    0x0011006B,
    0x0011006C,
    0x0011006D,
    0x0011006E,
    0x0011006F,
    0x00110070,
    0x00110071,
    0x00110072,
    0x00110073,
    0x00110074,
    0x00110075,
    0x00110076,
    0x00110077,
    0x00110078,
    0x00110079,
    0x0011007A,
    0x0011007B,
    0x0011007C,
    0x0011007D,
    0x0011007E,
    0x0011007F,
    0x00110080
};
u32 lbl_1_data_298[7] = {
    0x00110039,
    0x0011003A,
    0x0011003B,
    0x0011003C,
    0x0011003D,
    0x0011003E,
    0x0011003F
};
u32 lbl_1_data_2B4[36] = {
    0x00110081,
    0x00110082,
    0x00110083,
    0x00110084,
    0x00110085,
    0x00110086,
    0x00110087,
    0x00110088,
    0x00110089,
    0x0011008A,
    0x0011008B,
    0x0011008C,
    0x0011008D,
    0x0011008E,
    0x0011008F,
    0x00110090,
    0x00110091,
    0x00110092,
    0x00110093,
    0x00110094,
    0x00110095,
    0x00110096,
    0x00110097,
    0x00110098,
    0x00110099,
    0x0011009A,
    0x0011009B,
    0x0011009C,
    0x0011009D,
    0x0011009E,
    0x0011009F,
    0x001100A0,
    0x001100A1,
    0x001100A2,
    0x001100A3,
    0x001100A4
};
u32 lbl_1_data_344[26] = {
    0x001100A5,
    0x001100A6,
    0x001100A7,
    0x001100A8,
    0x001100A9,
    0x001100AA,
    0x001100AB,
    0x001100AC,
    0x001100AD,
    0x001100AE,
    0x001100AF,
    0x001100B0,
    0x001100B1,
    0x001100B2,
    0x001100B3,
    0x001100B4,
    0x001100B5,
    0x001100B6,
    0x001100B7,
    0x001100B8,
    0x001100B9,
    0x001100BA,
    0x001100BB,
    0x001100BC,
    0x001100BD,
    0x001100BE
};
u32 lbl_1_data_3AC[3] = {
    0x001100BF,
    0x001100C0,
    0x001100C1
};
u32 lbl_1_data_3B8[6] = {
    0x001100C2,
    0x001100C3,
    0x001100C4,
    0x001100C5,
    0x001100C6,
    0x001100C7
};
u32 lbl_1_data_3D0[3] = {
    0x001100C8,
    0x001100C0,
    0x001100C1
};
u32 lbl_1_data_3DC[4] = {
    0x001100C9,
    0x001100CA,
    0x001100CB,
    0x001100CC
};
u32 lbl_1_data_3EC[5] = {
    0x001100CD,
    0x001100CE,
    0x001100CF,
    0x001100D0,
    0x001100D1
};
u32 lbl_1_data_400[10] = {
    0x001100D2,
    0x001100D3,
    0x001100D4,
    0x001100D5,
    0x001100D6,
    0x001100D7,
    0x001100D8,
    0x001100D9,
    0x001100DA,
    0x001100DB
};
f32 lbl_1_data_428[4][2] = { { 438.0f, 72.0f }, { 438.0f, 140.0f }, { 438.0f, 208.0f }, { 438.0f, 276.0f } };
f32 lbl_1_data_448[4][2] = { { 474.0f, 72.0f }, { 474.0f, 140.0f }, { 474.0f, 208.0f }, { 474.0f, 276.0f } };
f32 lbl_1_data_468[4][2] = { { 546.0f, 90.0f }, { 546.0f, 158.0f }, { 546.0f, 226.0f }, { 546.0f, 294.0f } };
f32 lbl_1_data_488[4][2] = { { 554.0f, 90.0f }, { 554.0f, 158.0f }, { 554.0f, 226.0f }, { 554.0f, 294.0f } };
f32 lbl_1_data_4A8[4][2] = { { 454.0f, 88.0f }, { 454.0f, 156.0f }, { 454.0f, 224.0f }, { 454.0f, 292.0f } };
f32 lbl_1_data_4C8[4][2] = { { 514.0f, 90.0f }, { 514.0f, 158.0f }, { 514.0f, 226.0f }, { 514.0f, 294.0f } };
f32 lbl_1_data_4E8[4][2] = { { 530.0f, 90.0f }, { 530.0f, 158.0f }, { 530.0f, 226.0f }, { 530.0f, 294.0f } };
f32 lbl_1_data_508[4][2] = { { 548.0f, 90.0f }, { 548.0f, 158.0f }, { 548.0f, 226.0f }, { 548.0f, 294.0f } };
f32 lbl_1_data_528[4][2] = { { 494.0f, 101.0f }, { 494.0f, 169.0f }, { 494.0f, 237.0f }, { 494.0f, 305.0f } };
f32 lbl_1_data_548[4][2] = { { 492.0f, 60.0f }, { 492.0f, 128.0f }, { 492.0f, 196.0f }, { 492.0f, 264.0f } };
f32 lbl_1_data_568[4][2] = { { 520.0f, 60.0f }, { 520.0f, 128.0f }, { 520.0f, 196.0f }, { 520.0f, 264.0f } };
f32 lbl_1_data_588[4][2] = { { 548.0f, 60.0f }, { 548.0f, 128.0f }, { 548.0f, 196.0f }, { 548.0f, 264.0f } };
f32 lbl_1_data_5A8[4][2] = { { 400.0f, 60.0f }, { 400.0f, 128.0f }, { 400.0f, 196.0f }, { 400.0f, 264.0f } };
f32 lbl_1_data_5C8[4][2] = { { 594.0f, 76.0f }, { 594.0f, 144.0f }, { 594.0f, 212.0f }, { 594.0f, 280.0f } };
Vec lbl_1_data_618[4] = { { 64.0f, 80.0f, 0.0f }, { 512.0f, 80.0f, 0.0f }, { 64.0f, 280.0f, 0.0f }, { 512.0f, 280.0f, 0.0f } };

s16 lbl_1_bss_BE8;
s32 lbl_1_bss_BEC;
s32 lbl_1_bss_BF0;
Vec lbl_1_bss_BF4;
f32 lbl_1_bss_C00;
Vec lbl_1_bss_C04;
s32 lbl_1_bss_C10;
s16 lbl_1_bss_C14[4];
s16 lbl_1_bss_C1C[4];
Vec lbl_1_bss_C24;
Vec lbl_1_bss_C30;
s32 lbl_1_bss_C3C;
s32 lbl_1_bss_C40;
s32 lbl_1_bss_C44;
s32 lbl_1_bss_C48[2];
s32 lbl_1_bss_C50[18];
Vec lbl_1_bss_C98[18];
Vec lbl_1_bss_D70[18];
Vec lbl_1_bss_E48;
Vec lbl_1_bss_E54;
f32 lbl_1_bss_E60[2];
Vec lbl_1_bss_E68[3];
s32 lbl_1_bss_E8C[3];
s32 lbl_1_bss_E98;
Vec lbl_1_bss_E9C[10];
f32 lbl_1_bss_F14[10];
s32 lbl_1_bss_F3C[10];
CardSortWork lbl_1_bss_F64;
s16 lbl_1_bss_F84;
s16 lbl_1_bss_F86[4];
s16 lbl_1_bss_F8E[2];
s16 lbl_1_bss_F92[2];
s16 lbl_1_bss_F96[4];
s16 lbl_1_bss_F9E[2];
s16 lbl_1_bss_FA2[4];
s16 lbl_1_bss_FAA[4];
s16 lbl_1_bss_FB2[4];
s16 lbl_1_bss_FBA[4];
s16 lbl_1_bss_FC2[4];
s16 lbl_1_bss_FCA[4];
s16 lbl_1_bss_FD2[4];
s16 lbl_1_bss_FDA[4];
s16 lbl_1_bss_FE2[4];
s16 lbl_1_bss_FEA[4];
s16 lbl_1_bss_FF2[4];
s16 lbl_1_bss_FFA[4];
s16 lbl_1_bss_1002[4];
s16 lbl_1_bss_100A[4][4];
s16 lbl_1_bss_102A[18];
s16 lbl_1_bss_104E;
s16 lbl_1_bss_1050[3];
s16 lbl_1_bss_1056[21];
s16 lbl_1_bss_1080[3];
s16 lbl_1_bss_1086[4][18];
s16 lbl_1_bss_1116[4];
s16 lbl_1_bss_111E[4];
s16 lbl_1_bss_1126[4];
s16 lbl_1_bss_112E;
s32 lbl_1_bss_1130;
s32 lbl_1_bss_1134;
s32 lbl_1_bss_1138;
s32 lbl_1_bss_113C;
s32 lbl_1_bss_1140[10];

void fn_1_FA24(void) {
    lbl_1_bss_1174 = 0;
    lbl_1_bss_1168[0] = 0;
    lbl_1_bss_1168[1] = 0;
    lbl_1_bss_1168[2] = 0;
    lbl_1_bss_C48[0] = 0;
    lbl_1_bss_C48[1] = 0;
    lbl_1_bss_C44 = 1;
    lbl_1_bss_1298[0] = 0;
    lbl_1_bss_1298[1] = 0;
    lbl_1_bss_1298[2] = 0;
    lbl_1_bss_11DC = 0;
    HuPrcChildCreate(fn_1_FB10, 100, 0x2000, 0, HuPrcCurrentGet());
}

void fn_1_FB10(void) {
    if (lbl_1_bss_8[1] != 0 && HuAudSStreamStatGet(lbl_1_bss_8[0]) == 0) {
        HuAudSStreamVolSet(0, 127, 1000);
        lbl_1_bss_8[0] = lbl_1_bss_8[1] = 0;
    }
    HuPrcVSleep();
}

s32 fn_1_FB88(CARDWORK *arg0) {
    s32 ret = 0;
    if (lbl_1_bss_1174 == 0) {
        if (fn_1_13728(arg0) != 0) {
            lbl_1_bss_1174 = 1;
        }
    } else if (lbl_1_bss_1174 == 1) {
        if (fn_1_FCD4(arg0) != 0) {
            lbl_1_bss_1174 = 2;
        }
    } else if (lbl_1_bss_1174 == 2) {
        if (fn_1_11C48(arg0) != 0) {
            lbl_1_bss_1174 = 3;
        }
    } else if (lbl_1_bss_1174 == 3) {
        if (fn_1_1658C(arg0) != 0) {
            lbl_1_bss_1174 = 4;
        }
    } else if (lbl_1_bss_1174 == 4 && fn_1_127F8() != 0) {
        lbl_1_bss_1174 = 0;
        ret = 1;
    }
    return ret;
}

#define CARD_POS(spr, tbl, i) \
    espPosSet((spr), tbl[i][0] + (f32)lbl_1_bss_1140[i], tbl[i][1])

s32 fn_1_FCD4(CARDWORK *arg0) {
    s32 i;
    s32 ret = 0;
    s32 tmp;

    switch (lbl_1_bss_1168[0]) {
        case 0:
            for (i = 0; i < 4; i++) {
                lbl_1_bss_1002[i] = espEntry(lbl_1_data_2B4[4], 0, 0);
                espDrawNoSet(lbl_1_bss_1002[i], 0x40);
                espBankSet(lbl_1_bss_1002[i], GwPlayerConf[arg0->g.idx[i]].charNo);
                espTPLvlSet(lbl_1_bss_1002[i], 0.3f);
                espPriSet(lbl_1_bss_1002[i], 0x1F0);
                lbl_1_bss_FFA[i] = espEntry(lbl_1_data_2B4[5], 0, 0);
                espDrawNoSet(lbl_1_bss_FFA[i], 0x40);
                espBankSet(lbl_1_bss_FFA[i], GwPlayerConf[arg0->g.idx[i]].charNo * 2);
                espTPLvlSet(lbl_1_bss_FFA[i], 0.3f);
                espPriSet(lbl_1_bss_FFA[i], 0x1F0);
                lbl_1_bss_FF2[i] = espEntry(lbl_1_data_2B4[5], 0, 0);
                espDrawNoSet(lbl_1_bss_FF2[i], 0x40);
                espBankSet(lbl_1_bss_FF2[i], GwPlayerConf[arg0->g.idx[i]].charNo * 2 + 1);
                espTPLvlSet(lbl_1_bss_FF2[i], 0.3f);
                espPriSet(lbl_1_bss_FF2[i], 0x1F0);
                lbl_1_bss_100A[i][0] = espEntry(lbl_1_data_2B4[0], 0, 0);
                espDrawNoSet(lbl_1_bss_100A[i][0], 0x40);
                espBankSet(lbl_1_bss_100A[i][0], GwPlayerConf[arg0->g.idx[i]].charNo);
                espPriSet(lbl_1_bss_100A[i][0], 0x1E0);
                lbl_1_bss_100A[i][1] = espEntry(lbl_1_data_2B4[1], 0, 0);
                espDrawNoSet(lbl_1_bss_100A[i][1], 0x40);
                espBankSet(lbl_1_bss_100A[i][1], GwPlayerConf[arg0->g.idx[i]].charNo);
                espPriSet(lbl_1_bss_100A[i][1], 0x1E0);
                espDispOff(lbl_1_bss_100A[i][1]);
                lbl_1_bss_100A[i][2] = espEntry(lbl_1_data_2B4[2], 0, 0);
                espDrawNoSet(lbl_1_bss_100A[i][2], 0x40);
                espBankSet(lbl_1_bss_100A[i][2], GwPlayerConf[arg0->g.idx[i]].charNo);
                espPriSet(lbl_1_bss_100A[i][2], 0x1E0);
                espDispOff(lbl_1_bss_100A[i][2]);
                lbl_1_bss_100A[i][3] = espEntry(lbl_1_data_2B4[3], 0, 0);
                espDrawNoSet(lbl_1_bss_100A[i][3], 0x40);
                espBankSet(lbl_1_bss_100A[i][3], GwPlayerConf[arg0->g.idx[i]].charNo);
                espPriSet(lbl_1_bss_100A[i][3], 0x1E0);
                espDispOff(lbl_1_bss_100A[i][3]);
                lbl_1_bss_FEA[i] = espEntry(lbl_1_data_2B4[6], 0, 0);
                espDrawNoSet(lbl_1_bss_FEA[i], 0x40);
                espBankSet(lbl_1_bss_FEA[i], 0);
                espPriSet(lbl_1_bss_FEA[i], 0x1D0);
                lbl_1_bss_FE2[i] = espEntry(lbl_1_data_2B4[7], 0, 0);
                espDrawNoSet(lbl_1_bss_FE2[i], 0x40);
                espBankSet(lbl_1_bss_FE2[i], 2);
                espPriSet(lbl_1_bss_FE2[i], 0x1E0);
                lbl_1_bss_FDA[i] = espEntry(lbl_1_data_2B4[7], 0, 0);
                espDrawNoSet(lbl_1_bss_FDA[i], 0x40);
                espBankSet(lbl_1_bss_FDA[i], 3);
                espPriSet(lbl_1_bss_FDA[i], 0x1D0);
                lbl_1_bss_FD2[i] = espEntry(lbl_1_data_2B4[7], 0, 0);
                espDrawNoSet(lbl_1_bss_FD2[i], 0x40);
                espBankSet(lbl_1_bss_FD2[i], 3);
                espPriSet(lbl_1_bss_FD2[i], 0x1C0);
                lbl_1_bss_FCA[i] = espEntry(lbl_1_data_2B4[8], 0, 0);
                espDrawNoSet(lbl_1_bss_FCA[i], 0x40);
                espBankSet(lbl_1_bss_FCA[i], 0);
                espPriSet(lbl_1_bss_FCA[i], 0x1E0);
                lbl_1_bss_FC2[i] = espEntry(lbl_1_data_2B4[9], 0, 0);
                espDrawNoSet(lbl_1_bss_FC2[i], 0x40);
                espBankSet(lbl_1_bss_FC2[i], 0);
                espPriSet(lbl_1_bss_FC2[i], 0x1E0);
                lbl_1_bss_FBA[i] = espEntry(lbl_1_data_2B4[9], 0, 0);
                espDrawNoSet(lbl_1_bss_FBA[i], 0x40);
                espBankSet(lbl_1_bss_FBA[i], 1);
                espPriSet(lbl_1_bss_FBA[i], 0x1D0);
                lbl_1_bss_FB2[i] = espEntry(lbl_1_data_2B4[9], 0, 0);
                espDrawNoSet(lbl_1_bss_FB2[i], 0x40);
                espBankSet(lbl_1_bss_FB2[i], 2);
                espPriSet(lbl_1_bss_FB2[i], 0x1C0);
                lbl_1_bss_FAA[i] = espEntry(lbl_1_data_2B4[10], 0, 0);
                espDrawNoSet(lbl_1_bss_FAA[i], 0x40);
                espBankSet(lbl_1_bss_FAA[i], i);
                espPriSet(lbl_1_bss_FC2[i], 0x1D0);
                lbl_1_bss_FA2[i] = espEntry(lbl_1_data_2B4[GwPlayerConf[arg0->g.idx[i]].charNo + 0x1B], 0, 0);
                espDrawNoSet(lbl_1_bss_FA2[i], 0);
                espPosSet(lbl_1_bss_FA2[i], 200.0f, 540.0f);
                espDispOff(lbl_1_bss_FA2[i]);
            }
            HuSprExecLayerSet(0x40, 6);
            fn_1_2FFAC(arg0);
            for (i = 0; i < 4; i++) {
                lbl_1_bss_1140[i] = 300;
                CARD_POS(lbl_1_bss_1002[i], lbl_1_data_448, i);
                CARD_POS(lbl_1_bss_FFA[i], lbl_1_data_468, i);
                CARD_POS(lbl_1_bss_FF2[i], lbl_1_data_488, i);
                CARD_POS(lbl_1_bss_100A[i][0], lbl_1_data_428, i);
                CARD_POS(lbl_1_bss_100A[i][1], lbl_1_data_428, i);
                CARD_POS(lbl_1_bss_100A[i][2], lbl_1_data_428, i);
                CARD_POS(lbl_1_bss_100A[i][3], lbl_1_data_428, i);
                CARD_POS(lbl_1_bss_FEA[i], lbl_1_data_4A8, i);
                CARD_POS(lbl_1_bss_FE2[i], lbl_1_data_4C8, i);
                CARD_POS(lbl_1_bss_FDA[i], lbl_1_data_4E8, i);
                CARD_POS(lbl_1_bss_FD2[i], lbl_1_data_508, i);
                CARD_POS(lbl_1_bss_FCA[i], lbl_1_data_528, i);
                CARD_POS(lbl_1_bss_FC2[i], lbl_1_data_548, i);
                CARD_POS(lbl_1_bss_FBA[i], lbl_1_data_568, i);
                CARD_POS(lbl_1_bss_FB2[i], lbl_1_data_588, i);
                CARD_POS(lbl_1_bss_FAA[i], lbl_1_data_5A8, i);
                if (GwPlayerConf[arg0->g.idx[i]].type == 0) {
                    espDispOff(lbl_1_bss_FEA[i]);
                }
            }
            lbl_1_bss_1168[0]++;
            break;
        case 1:
            lbl_1_bss_113C = fn_1_15D38(arg0);
            if (lbl_1_bss_113C != -1) {
                lbl_1_bss_1168[0]++;
            }
            break;
        case 2:
            i = lbl_1_bss_113C;
            if (lbl_1_bss_1140[i] > 0) {
                tmp = lbl_1_bss_1140[i] - 20;
            } else {
                tmp = 0;
            }
            lbl_1_bss_1140[i] = tmp;
            CARD_POS(lbl_1_bss_1002[i], lbl_1_data_448, i);
            CARD_POS(lbl_1_bss_FFA[i], lbl_1_data_468, i);
            CARD_POS(lbl_1_bss_FF2[i], lbl_1_data_488, i);
            CARD_POS(lbl_1_bss_100A[i][0], lbl_1_data_428, i);
            CARD_POS(lbl_1_bss_100A[i][1], lbl_1_data_428, i);
            CARD_POS(lbl_1_bss_100A[i][2], lbl_1_data_428, i);
            CARD_POS(lbl_1_bss_100A[i][3], lbl_1_data_428, i);
            CARD_POS(lbl_1_bss_FEA[i], lbl_1_data_4A8, i);
            CARD_POS(lbl_1_bss_FE2[i], lbl_1_data_4C8, i);
            CARD_POS(lbl_1_bss_FDA[i], lbl_1_data_4E8, i);
            CARD_POS(lbl_1_bss_FD2[i], lbl_1_data_508, i);
            CARD_POS(lbl_1_bss_FCA[i], lbl_1_data_528, i);
            CARD_POS(lbl_1_bss_FC2[i], lbl_1_data_548, i);
            CARD_POS(lbl_1_bss_FBA[i], lbl_1_data_568, i);
            CARD_POS(lbl_1_bss_FB2[i], lbl_1_data_588, i);
            CARD_POS(lbl_1_bss_FAA[i], lbl_1_data_5A8, i);
            if (lbl_1_bss_20[0] == 0) {
                if (lbl_1_data_428[i][0] + (f32)lbl_1_bss_1140[i] <= 576.0f) {
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 0) {
                        lbl_1_bss_20[1] = 0x1F8;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 1) {
                        lbl_1_bss_20[1] = 0x1E4;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 2) {
                        lbl_1_bss_20[1] = 0x25C;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 3) {
                        lbl_1_bss_20[1] = 0x2AC;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 4) {
                        lbl_1_bss_20[1] = 0x284;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 5) {
                        lbl_1_bss_20[1] = 0x1BC;
                    }
                    if (GwPlayerConf[arg0->g.idx[i]].charNo == 6) {
                        lbl_1_bss_20[1] = 0x298;
                    }
                    fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_1126[3], 1);
                    lbl_1_bss_20[1] = 0;
                    lbl_1_bss_20[0] = 1;
                }
            }
            if (lbl_1_bss_1140[i] == 0) {
                if (i == 3) {
                    lbl_1_bss_1168[0] = 0;
                    ret = 1;
                    for (i = 0; i < 4; i++) {
                        Hu3DLLightKill(lbl_1_bss_1116[i], lbl_1_bss_0[i]);
                        lbl_1_bss_0[i] = -1;
                        Hu3DModelShadowMapObjReset(lbl_1_bss_1126[i]);
                        Hu3DModelShadowReset(lbl_1_bss_111E[i]);
                        Hu3DModelShadowReset(lbl_1_bss_1116[i]);
                        Hu3DModelKill(lbl_1_bss_111E[i]);
                        Hu3DModelKill(lbl_1_bss_1116[i]);
                        Hu3DModelKill(lbl_1_bss_1126[i]);
                    }
                } else {
                    lbl_1_bss_1168[0]--;
                }
                lbl_1_bss_20[0] = 0;
            }
            break;
    }
    return ret;
}

s32 fn_1_11C48(CARDWORK *arg0) {
    Vec pos;
    s32 ret = 0;
    s32 done = 0;
    s32 i;
    s32 j;
    s32 n;

    switch (lbl_1_bss_1168[0]) {
        case 0: {
            lbl_1_bss_F14[5] -= 6.0f;
            {
                Vec basePos = { 288.0f, 160.0f, 1800.0f };
                Vec *bp = &basePos;
                pos = *bp;
            }
            pos.y += lbl_1_bss_F14[5];
            fn_1_36A70(&pos);
            lbl_1_bss_F14[6] += 15.0f;
            Hu3DModelRotSet(fn_1_36A60(), 0.0f, lbl_1_bss_F14[6], 0.0f);
#ifdef TARGET_PC
            if (fn_1_30FA4(0, arg0) != 0) {   /* mode 0 reads work->g.boardEnd: with NULL the console read low memory, the host faults */
#else
            if (fn_1_30FA4(0, NULL) != 0) {
#endif
                lbl_1_bss_1168[0]++;
                fn_1_36B78();
            }
            break;
        }
        case 1:
            n = 0;
            for (i = 0; i < arg0->g.boardEnd; i++) {
                lbl_1_bss_1140[i] = (i + 1) * 2000;
                for (j = 0; j < arg0->g.boardEnd; j++) {
                    fn_1_9C74(&pos, j, i, 1, 1);
                    Hu3DModelPosSet(lbl_1_bss_478[j][i], -50.0f + pos.x, pos.y + (f32)lbl_1_bss_1140[i], pos.z);
                    Hu3DModelAttrReset(lbl_1_bss_478[j][i], 1);
                    if ((lbl_1_bss_8C4[j][i] & 0xF00) != 0) {
                        Hu3DModelAttrSet(lbl_1_bss_478[j][i], 1);
                        Hu3DModelPosSet(lbl_1_bss_3F4[n], -50.0f + pos.x, pos.y + (f32)lbl_1_bss_1140[i], pos.z);
                        Hu3DModelAttrReset(lbl_1_bss_3F4[n], 1);
                        n++;
                    }
                }
            }
            lbl_1_bss_1168[0]++;
            break;
        case 2: {
            s32 tmp;
            n = 0;
            for (i = 0; i < arg0->g.boardEnd; i++) {
                if (lbl_1_bss_1140[i] > 0) {
                    tmp = lbl_1_bss_1140[i] - 100;
                } else {
                    tmp = 0;
                }
                lbl_1_bss_1140[i] = tmp;
                for (j = 0; j < arg0->g.boardEnd; j++) {
                    fn_1_9C74(&pos, j, i, 1, 1);
                    Hu3DModelPosSet(lbl_1_bss_478[j][i], -50.0f + pos.x, pos.y + (f32)lbl_1_bss_1140[i], pos.z);
                    if ((lbl_1_bss_8C4[j][i] & 0xF00) != 0) {
                        Hu3DModelPosSet(lbl_1_bss_3F4[n], -50.0f + pos.x, pos.y + (f32)lbl_1_bss_1140[i], pos.z);
                        n++;
                    }
                }
                if (lbl_1_bss_1140[i] == 0) {
                    done++;
                    if (lbl_1_bss_20[i] == 0) {
                        fn_1_8D04(0x410, lbl_1_bss_478[arg0->g.boardEnd - 1][i], 1);
                        lbl_1_bss_20[i] = 1;
                    }
                }
            }
            if (done == arg0->g.boardEnd) {
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[0]++;
                for (j = 0; j < arg0->g.boardEnd; j++) {
                    for (i = 0; i < arg0->g.boardEnd; i++) {
                        if ((lbl_1_bss_8C4[j][i] & 0xF00) != 0) {
                            fn_1_9C74(&pos, j, i, 1, 1);
                            pos.x += -50.0f;
                            fn_1_3ED3C(0xF, pos);
                        }
                    }
                    lbl_1_bss_20[j] = 0;
                }
                HuAudFXPlay(0x411);
            }
            break;
        }
        case 3:
            lbl_1_bss_F3C[0]++;
            if (lbl_1_bss_F3C[0] >= 100) {
                for (j = 0; j < arg0->g.boardEnd; j++) {
                    for (i = 0; i < arg0->g.boardEnd; i++) {
                        if ((lbl_1_bss_8C4[j][i] & 0xF00) != 0) {
                            Hu3DModelAttrReset(lbl_1_bss_478[j][i], 1);
                        }
                    }
                }
                for (j = 0; j < lbl_1_bss_3F0; j++) {
                    Hu3DModelAttrSet(lbl_1_bss_3F4[j], 1);
                }
            }
            if (lbl_1_bss_F3C[0] >= 200) {
                for (j = 0; j < lbl_1_bss_3F0; j++) {
                    Hu3DModelKill(lbl_1_bss_3F4[j]);
                }
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_12440(s32 arg0) {
    s32 ret = 0;
    f32 width[2] = { 352.0f, 352.0f };

    switch (lbl_1_bss_1168[0]) {
        case 0:
            lbl_1_bss_112E = espEntry(lbl_1_data_2B4[arg0 + 0xC], 0, 0);
            espDrawNoSet(lbl_1_bss_112E, (arg0 != 0) ? 0 : 0x40);
            lbl_1_bss_F3C[0] = 300;
            espPosSet(lbl_1_bss_112E, (288.0f - (width[arg0] / 2)) + (width[arg0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
            lbl_1_bss_1168[0]++;
            HuSprExecLayerSet(0x40, 6);
            break;
        case 1:
            lbl_1_bss_F3C[0] -= 10;
            espPosSet(lbl_1_bss_112E, (288.0f - (width[arg0] / 2)) + (width[arg0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
            if (lbl_1_bss_F3C[0] <= 0) {
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[0]++;
                ret = 1;
            }
            break;
        case 2:
            lbl_1_bss_F3C[0] += 10;
            espPosSet(lbl_1_bss_112E, (288.0f - (width[arg0] / 2)) + (width[arg0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
            if (lbl_1_bss_F3C[0] >= 300) {
                espKill(lbl_1_bss_112E);
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_127F8(void) {
    s32 ret = 0;
    Vec camPos = { 288.0f, 320.0f, 1500.0f };

    switch (lbl_1_bss_1168[0]) {
        case 0:
            lbl_1_bss_F3C[0] = 600;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xE], 0, 0);
            espDrawNoSet(lbl_1_bss_112E, 0x40);
            espPosSet(lbl_1_bss_112E, 288.0f, 240.0f - (f32)lbl_1_bss_F3C[0]);
            espTPLvlSet(lbl_1_bss_112E, lbl_1_bss_F14[0]);
            fn_1_36828();
            lbl_1_bss_F14[5] = 400.0f;
            camPos.y -= lbl_1_bss_F14[5];
            fn_1_36A70(&camPos);
            lbl_1_bss_F14[6] = 0.0f;
            lbl_1_bss_1168[0]++;
            break;
        case 1:
            if (lbl_1_bss_F3C[0] == 20) {
                HuAudSStreamStop(lbl_1_bss_14);
            }
            lbl_1_bss_F3C[0] -= 20;
            if (lbl_1_bss_F3C[0] < 0) {
                lbl_1_bss_F3C[0] = 0;
            }
            lbl_1_bss_F14[0] += 0.03;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
            }
            espPosSet(lbl_1_bss_112E, 288.0f, 240.0f - (f32)lbl_1_bss_F3C[0]);
            espTPLvlSet(lbl_1_bss_112E, lbl_1_bss_F14[0]);
            lbl_1_bss_F14[5] -= 20.0f;
            if (lbl_1_bss_F14[5] < 0.0f) {
                lbl_1_bss_F14[5] = 0.0f;
            }
            camPos.y -= lbl_1_bss_F14[5];
            fn_1_36A70(&camPos);
            if (lbl_1_bss_F14[0] == 1.0f) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[0] = 10;
                lbl_1_bss_F3C[1] = 0;
            }
            break;
        case 2:
            lbl_1_bss_F3C[1]++;
            if (lbl_1_bss_F3C[1] >= 60) {
                lbl_1_bss_F14[5] -= 5.0f;
                camPos.y += lbl_1_bss_F14[5];
                lbl_1_bss_F14[6] += 40.0f;
                camPos.z -= lbl_1_bss_F14[6];
                fn_1_36A70(&camPos);
                if (lbl_1_bss_F3C[1] >= 80) {
                    lbl_1_bss_F14[0] += 0.05;
                    if (lbl_1_bss_F14[0] > 2.0f) {
                        lbl_1_bss_F14[0] = 2.0f;
                    }
                    espScaleSet(lbl_1_bss_112E, 1.0f + lbl_1_bss_F14[0], 1.0f + lbl_1_bss_F14[0]);
                    espTPLvlSet(lbl_1_bss_112E, 1.0f - (lbl_1_bss_F14[0] / 2));
                    if (lbl_1_bss_F14[0] == 2.0f) {
                        fn_1_36B78();
                        espKill(lbl_1_bss_112E);
                        lbl_1_bss_1168[0] = 0;
                        ret = 1;
                    }
                }
            }
            break;
        case 10:
            if (HuAudSStreamStatGet(lbl_1_bss_14) == 0) {
                lbl_1_bss_14 = HuAudBGMPlay(0x28);
                HuAudFXPlay(0x19);
                lbl_1_bss_1168[0] = 2;
            }
            break;
    }
    return ret;
}

s32 fn_1_12E04(void) {
    s32 ret = 0;
    Vec camPos = { 288.0f, 150.0f, 1500.0f };

    switch (lbl_1_bss_1168[0]) {
        case 0:
            lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xF], 0, 0);
            espDrawNoSet(lbl_1_bss_112E, 0);
            espPosSet(lbl_1_bss_112E, 288.0f, 240.0f);
            espScaleSet(lbl_1_bss_112E, 1.0f, 0.0f);
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_1168[0]++;
            HuAudSStreamFadeOut(lbl_1_bss_14, 1000);
            HuAudFXPlay(0x1A);
            lbl_1_bss_20[9] = HuAudFXPlay(0x450);
            break;
        case 1:
            lbl_1_bss_F14[0] += 0.05f;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
            }
            espScaleSet(lbl_1_bss_112E, 1.0f, lbl_1_bss_F14[0]);
            if (lbl_1_bss_F14[0] == 1.0f) {
                lbl_1_bss_1168[0]++;
            }
            break;
        case 2:
            if ((HuPadBtnDown[0] & 0x100) != 0 || (HuPadBtnDown[1] & 0x100) != 0
                || (HuPadBtnDown[2] & 0x100) != 0 || (HuPadBtnDown[3] & 0x100) != 0) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[0]++;
            }
            break;
        case 3:
            lbl_1_bss_F14[0] += 0.05;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
            }
            espScaleSet(lbl_1_bss_112E, 1.0f - lbl_1_bss_F14[0], 1.0f);
            if (lbl_1_bss_F14[0] == 1.0f) {
                espKill(lbl_1_bss_112E);
                lbl_1_bss_1168[0]++;
            }
            break;
        case 4:
            lbl_1_bss_F14[8] -= 6.0f;
            camPos.y += lbl_1_bss_F14[8];
            fn_1_36A70(&camPos);
            lbl_1_bss_F14[9] -= 15.0f;
            Hu3DModelRotSet(fn_1_36A60(), 0.0f, lbl_1_bss_F14[9], 0.0f);
            if (lbl_1_bss_F14[8] <= -360.0f) {
                fn_1_36B78();
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_1328C(s32 arg0) {
    s32 ret = 0;
    s32 sprIdx;
    s16 jingle;

    switch (lbl_1_bss_1168[2]) {
        case 2:
            break;
        case 0:
            lbl_1_bss_F3C[0] = 300;
            lbl_1_bss_F14[0] = 0.0f;
            if (arg0 < 2) {
                sprIdx = 0x10;
            } else {
                sprIdx = 0x11;
            }
            lbl_1_bss_112E = espEntry(lbl_1_data_2B4[sprIdx], 0, 0);
            espDrawNoSet(lbl_1_bss_112E, 0);
            espPosSet(lbl_1_bss_112E, 210.0f, 100.0f + (f32)lbl_1_bss_F3C[0]);
            espTPLvlSet(lbl_1_bss_112E, lbl_1_bss_F14[0]);
            lbl_1_bss_1168[2]++;
            break;
        case 1:
            lbl_1_bss_F3C[0] -= 20;
            if (lbl_1_bss_F3C[0] < 0) {
                lbl_1_bss_1168[2]++;
                lbl_1_bss_F3C[0] = 0;
            }
            if (lbl_1_bss_F3C[0] <= 300) {
                lbl_1_bss_F14[0] += 0.06;
                if (lbl_1_bss_F14[0] > 1.0f) {
                    lbl_1_bss_F14[0] = 1.0f;
                }
            }
            espPosSet(lbl_1_bss_112E, 210.0f, 100.0f + (f32)lbl_1_bss_F3C[0]);
            espTPLvlSet(lbl_1_bss_112E, lbl_1_bss_F14[0]);
            if (lbl_1_bss_F3C[0] == 0x118) {
                if (arg0 < 2) {
                    jingle = 0x7F;
                } else {
                    jingle = 0x8A;
                }
                lbl_1_bss_8[0] = HuAudJinglePlay(jingle);
                lbl_1_bss_8[1] = 1;
            }
            break;
        case 3:
            lbl_1_bss_F3C[0] = 0;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_1168[2]++;
            break;
        case 4:
            lbl_1_bss_F14[0] += 0.05;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
            }
            espScaleSet(lbl_1_bss_112E, 1.0f - (lbl_1_bss_F14[0] / 2), 1.0f - (lbl_1_bss_F14[0] / 2));
            espTPLvlSet(lbl_1_bss_112E, 1.0f - lbl_1_bss_F14[0]);
            if (lbl_1_bss_F14[0] == 1.0f) {
                espKill(lbl_1_bss_112E);
                lbl_1_bss_1168[2] = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}


s32 fn_1_13728(CARDWORK *arg0) {
    s32 ret = 0;
    CardSortWork sort;
    Vec scrPos;
    Vec camPos = { 288.0f, 240.0f, 1800.0f };
    Vec leftPos = { 68.0f, 220.0f, 1800.0f };
    Vec rightPos = { 508.0f, 220.0f, 1800.0f };
    Vec scr2D;
    struct {
        s32 order;
        s32 key;
    } tmp;
    s32 i;
    s32 j;
    f32 y;

    switch (lbl_1_bss_1168[1]) {
        case 0: {
            s32 done = 0;
            f32 w[2] = { 352.0f, 352.0f };
            switch (lbl_1_bss_1168[0]) {
                case 0:
                    lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xC], 0, 0);
                    espDrawNoSet(lbl_1_bss_112E, 0x40);
                    lbl_1_bss_F3C[0] = 300;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    lbl_1_bss_1168[0]++;
                    HuSprExecLayerSet(0x40, 6);
                    break;
                case 1:
                    lbl_1_bss_F3C[0] -= 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] <= 0) {
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0]++;
                        done = 1;
                    }
                    break;
                case 2:
                    lbl_1_bss_F3C[0] += 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] >= 300) {
                        espKill(lbl_1_bss_112E);
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0] = 0;
                        done = 1;
                    }
                    break;
            }
            if (done != 0) {
                lbl_1_bss_1168[1]++;
            }
            break;
        }
        case 1:
            for (i = 0; i < 4; i++) {
                sort.id[i] = i;
                sort.pos[i] = frandmod(100);
            }
            for (i = 0; i < 3; i++) {
                for (j = i + 1; j < 4; j++) {
                    if (sort.pos[i] > sort.pos[j]) {
                        tmp.order = sort.id[j];
                        tmp.key = sort.pos[j];
                        sort.id[j] = sort.id[i];
                        sort.pos[j] = sort.pos[i];
                        sort.id[i] = tmp.order;
                        sort.pos[i] = tmp.key;
                    }
                }
            }
            for (i = 0; i < 4; i++) {
                lbl_1_bss_F64.id[i] = sort.id[i];
                lbl_1_bss_1126[i] = Hu3DModelCreateData(lbl_1_data_B0[lbl_1_bss_F64.id[i] + 0x57]);
                Hu3DModelCameraSet(lbl_1_bss_1126[i], 1);
                lbl_1_bss_F14[0] = 3000.0f;
                lbl_1_bss_F14[8] = 1800.0f;
                Hu3DModelPosSet(lbl_1_bss_1126[i], -500.0f + 300.0f * i + lbl_1_bss_F14[0], 0.0f, 400.0f);
                Hu3DModelRotSet(lbl_1_bss_1126[i], 0.0f, 0.0f, 180.0f);
                Hu3DModelShadowMapSet(lbl_1_bss_1126[i]);
                lbl_1_bss_111E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[GwPlayerConf[i].charNo + 0x50], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_111E[i], 1);
                Hu3DModelPosSet(lbl_1_bss_111E[i], (-500.0f + 300.0f * i) - 80.0f, 50.0f, 480.0f);
                Hu3DModelRotSet(lbl_1_bss_111E[i], 0.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_111E[i], 1);
                Hu3DModelShadowSet(lbl_1_bss_111E[i]);
                lbl_1_bss_1116[i] = Hu3DModelCreate(HuDataSelHeapReadNum(arg0->player[i].pedestal + lbl_1_data_B0[GwPlayerConf[i].charNo * 3 + 0x24], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_1116[i], 1);
                y = lbl_1_bss_F14[0] + 1200.0f * i;
                Hu3DModelPosSet(lbl_1_bss_1116[i], -275.0f + 150.0f * i, y, -200.0f);
                Hu3DModelRotSet(lbl_1_bss_1116[i], 0.0f, lbl_1_bss_F14[8] + 360.0f * i, 0.0f);
                Hu3DModelShadowSet(lbl_1_bss_1116[i]);
                Hu3DModelShadowDispOff(lbl_1_bss_1116[i]);
                lbl_1_bss_0[i] = Hu3DLLightCreate(lbl_1_bss_1116[i], -275.0f + 150.0f * i, 80.0f + y, 500.0f, 0.0f, 0.0f, -1.0f, 0x60, 0x60, 0x60);
                Hu3DLLightStaticSet(lbl_1_bss_1116[i], lbl_1_bss_0[i], 1);
                Hu3DLLightInfinitytSet(lbl_1_bss_1116[i], lbl_1_bss_0[i]);
            }
            lbl_1_bss_1168[1]++;
            break;
        case 2:
            lbl_1_bss_F14[0] -= 100.0f;
            lbl_1_bss_F14[8] -= 60.0f;
            for (i = 0; i < 4; i++) {
                if (lbl_1_bss_F14[0] >= 0.0f) {
                    Hu3DModelPosSet(lbl_1_bss_1126[i], -500.0f + 300.0f * i + lbl_1_bss_F14[0], 0.0f, 400.0f);
                }
                y = lbl_1_bss_F14[0] + 1200.0f * i;
                if (y >= 0.0f) {
                    Hu3DModelRotSet(lbl_1_bss_1116[i], 0.0f, lbl_1_bss_F14[8] + 360.0f * i, 0.0f);
                }
                if (y < 0.0f) {
                    y = 0.0f;
                }
                Hu3DModelPosSet(lbl_1_bss_1116[i], -275.0f + 150.0f * i, y, -200.0f);
                if (y <= 300.0f) {
                    Hu3DModelShadowDispOn(lbl_1_bss_1116[i]);
                }
                if (lbl_1_bss_0[i] != -1) {
                    Hu3DLLightPosSet(lbl_1_bss_1116[i], lbl_1_bss_0[i], -275.0f + 150.0f * i, 80.0f + y, 500.0f, 0.0f, 0.0f, -1.0f);
                }
            }
            scrPos.x = -500.0f + lbl_1_bss_F14[0];
            scrPos.y = 0.0f;
            scrPos.z = 400.0f;
            Hu3D3Dto2D(&scrPos, 1, &scr2D);
            if (lbl_1_bss_20[0] == 0 && scr2D.x <= 576.0f) {
                fn_1_8D04(0x3FD, lbl_1_bss_1126[0], 1);
                lbl_1_bss_20[0] = 1;
            }
            if (lbl_1_bss_F14[0] <= -4800.0f) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[1] = 10;
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_F3C[1] = 0;
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_F3C[3] = 0;
                fn_1_36828();
                lbl_1_bss_F14[5] = 300.0f;
                camPos.y -= lbl_1_bss_F14[5];
                fn_1_36A70(&camPos);
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 3:
            if (lbl_1_bss_C44 != 0) {
                if (GwPlayerConf[lbl_1_bss_F3C[1]].type != 0) {
                    for (i = 0; i < 10; i++) {
                        HuWinComKeyWait(0x100, 0x100, 0x100, 0x100, GWComKeyDelayGet());
                    }
                }
                lbl_1_bss_12A8[10] = 60;
                lbl_1_bss_12A8[2] = GwPlayerConf[lbl_1_bss_F3C[1]].charNo;
                fn_1_4FBC8(arg0, 2);
                lbl_1_bss_C44 = 0;
                Hu3DModelAttrReset(lbl_1_bss_111E[lbl_1_bss_F3C[1]], 1);
                fn_1_36B10(0);
            }
            fn_1_18054(lbl_1_bss_F3C[1], lbl_1_bss_F3C[0]);
            if (GwPlayerConf[lbl_1_bss_F3C[1]].type == 0) {
                fn_1_502E0(0x13);
            }
            if ((HuPadDStkRep[lbl_1_bss_F3C[1]] & 2) != 0) {
                do {
                    lbl_1_bss_F3C[0]++;
                    if (lbl_1_bss_F3C[0] > 3) {
                        lbl_1_bss_F3C[0] = 0;
                    }
                } while (lbl_1_bss_F64.id[lbl_1_bss_F3C[0]] == -1);
                if (lbl_1_bss_F3C[1] < 3) {
                    HuAudFXPlay(0);
                }
            } else if ((HuPadDStkRep[lbl_1_bss_F3C[1]] & 1) != 0) {
                do {
                    lbl_1_bss_F3C[0]--;
                    if (lbl_1_bss_F3C[0] < 0) {
                        lbl_1_bss_F3C[0] = 3;
                    }
                } while (lbl_1_bss_F64.id[lbl_1_bss_F3C[0]] == -1);
                if (lbl_1_bss_F3C[1] < 3) {
                    HuAudFXPlay(0);
                }
            }
            for (i = 0; i < 4; i++) {
                Hu3DModelPosSet(lbl_1_bss_111E[i], (-500.0f + 300.0f * lbl_1_bss_F3C[0]) - 80.0f, 50.0f, 480.0f);
            }
            if ((HuPadBtnDown[lbl_1_bss_F3C[1]] & 0x100) != 0) {
                fn_1_50460();
                if (lbl_1_bss_F64.id[lbl_1_bss_F3C[0]] != -1) {
                    lbl_1_bss_E9C[0].x = -275.0f + 150.0f * lbl_1_bss_F3C[1];
                    lbl_1_bss_E9C[0].y = 0.0f;
                    lbl_1_bss_E9C[0].z = -200.0f;
                    lbl_1_bss_E9C[1].x = -500.0f + 300.0f * lbl_1_bss_F3C[0];
                    lbl_1_bss_E9C[1].y = 0.0f;
                    lbl_1_bss_E9C[1].z = 200.0f;
                    lbl_1_bss_F14[8] = 0.0f;
                    lbl_1_bss_F14[9] = 1.0f;
                    lbl_1_bss_F3C[8] = 0;
                    lbl_1_bss_F3C[9] = 0;
                    lbl_1_bss_1168[1] = 6;
                    HuAudFXPlay(2);
                }
            }
            break;
        case 4: {
            s32 done2 = 0;
            f32 w[2] = { 352.0f, 352.0f };
            switch (lbl_1_bss_1168[0]) {
                case 0:
                    lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xC], 0, 0);
                    espDrawNoSet(lbl_1_bss_112E, 0x40);
                    lbl_1_bss_F3C[0] = 300;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    lbl_1_bss_1168[0]++;
                    HuSprExecLayerSet(0x40, 6);
                    break;
                case 1:
                    lbl_1_bss_F3C[0] -= 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] <= 0) {
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0]++;
                        done2 = 1;
                    }
                    break;
                case 2:
                    lbl_1_bss_F3C[0] += 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[0] / 2)) + (w[0] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] >= 300) {
                        espKill(lbl_1_bss_112E);
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0] = 0;
                        done2 = 1;
                    }
                    break;
            }
            if (done2 != 0) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x3F6, lbl_1_bss_1126[2], 1);
            }
            break;
        }
        case 5:
            lbl_1_bss_F14[0] += 20.0f;
            if (lbl_1_bss_F14[0] <= 180.0f) {
                Hu3DModelRotSet(lbl_1_bss_1126[0], 0.0f, 0.0f, 180.0f + lbl_1_bss_F14[0]);
                Hu3DModelRotSet(lbl_1_bss_1126[1], 0.0f, 0.0f, 180.0f - lbl_1_bss_F14[0]);
                Hu3DModelRotSet(lbl_1_bss_1126[2], 0.0f, 0.0f, 180.0f + lbl_1_bss_F14[0]);
                Hu3DModelRotSet(lbl_1_bss_1126[3], 0.0f, 0.0f, 180.0f - lbl_1_bss_F14[0]);
            }
            if (lbl_1_bss_F14[0] >= 1140.0f) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_F14[1] = 0.0f;
                lbl_1_bss_F14[2] = 0.0f;
                lbl_1_bss_1168[1] = 0;
                ret = 1;
                fn_1_36B10(1);
                lbl_1_bss_12A8[14] = 0;
                lbl_1_bss_12A8[10] = 60;
                fn_1_4FBC8(arg0, 3);
            }
            break;
        case 6:
            if (lbl_1_bss_F3C[9] == 0) {
                if (0.0f == lbl_1_bss_F14[8]) {
                    lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                    fn_1_8D04(0x3FF, lbl_1_bss_1116[lbl_1_bss_F3C[1]], 1);
                }
                lbl_1_bss_F14[8] += 72.0f;
                lbl_1_bss_F14[9] -= 0.05f;
                if (lbl_1_bss_F14[9] <= 0.0f) {
                    lbl_1_bss_F14[8] = 0.0f;
                    lbl_1_bss_F14[9] = 0.0f;
                    fn_1_3F278(8, lbl_1_bss_F92[0]);
                    Hu3DModelPosSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], lbl_1_bss_E9C[1].x, 0.0f, lbl_1_bss_E9C[1].z);
                    lbl_1_bss_F3C[9]++;
                }
                Hu3DModelRotSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], 0.0f, lbl_1_bss_F14[8], 0.0f);
                Hu3DModelScaleSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], lbl_1_bss_F14[9], 1.0f, lbl_1_bss_F14[9]);
            } else if (lbl_1_bss_F3C[9] == 1) {
                if (0.0f == lbl_1_bss_F14[8]) {
                    lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[1]);
                    Hu3DModelAttrSet(lbl_1_bss_111E[lbl_1_bss_F3C[1]], 1);
                    fn_1_8D04(0x400, lbl_1_bss_1116[lbl_1_bss_F3C[1]], 1);
                }
                lbl_1_bss_F14[8] += 72.0f;
                lbl_1_bss_F14[9] += 0.05f;
                if (lbl_1_bss_F14[9] >= 1.0f) {
                    lbl_1_bss_F14[8] = 0.0f;
                    lbl_1_bss_F14[9] = 1.0f;
                    fn_1_3F278(8, lbl_1_bss_F92[0]);
                    lbl_1_bss_1168[1]++;
                }
                Hu3DModelRotSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], 0.0f, lbl_1_bss_F14[8], 0.0f);
                Hu3DModelScaleSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], lbl_1_bss_F14[9], 1.0f, lbl_1_bss_F14[9]);
                if (lbl_1_bss_0[lbl_1_bss_F3C[1]] != -1) {
                    Hu3DLLightPosSet(lbl_1_bss_1116[lbl_1_bss_F3C[1]], lbl_1_bss_0[lbl_1_bss_F3C[1]], lbl_1_bss_E9C[1].x, 80.0f, 100.0f + lbl_1_bss_E9C[1].z, 0.0f, 0.0f, -1.0f);
                }
            }
            break;
        case 7:
            arg0->g.idx[lbl_1_bss_F64.id[lbl_1_bss_F3C[0]]] = lbl_1_bss_F3C[1];
            lbl_1_bss_F64.pos[lbl_1_bss_F64.id[lbl_1_bss_F3C[0]]] = lbl_1_bss_F3C[0];
            lbl_1_bss_F64.id[lbl_1_bss_F3C[0]] = -1;
            lbl_1_bss_F3C[1]++;
            lbl_1_bss_C44 = 1;
            if (lbl_1_bss_F3C[1] == 4) {
                lbl_1_bss_1168[1] = 11;
                camPos.y -= 80.0f;
                fn_1_4F144(0, rightPos, camPos, 60, 80.0f, 0x315);
            } else {
                do {
                    lbl_1_bss_F3C[0]++;
                    if (lbl_1_bss_F3C[0] > 3) {
                        lbl_1_bss_F3C[0] = 0;
                    }
                } while (lbl_1_bss_F64.id[lbl_1_bss_F3C[0]] == -1);
                for (i = 0; i < 4; i++) {
                    Hu3DModelPosSet(lbl_1_bss_111E[i], (-500.0f + 300.0f * lbl_1_bss_F3C[0]) - 80.0f, 50.0f, 480.0f);
                }
                lbl_1_bss_1168[1] = 11;
                if ((lbl_1_bss_F3C[1] % 2) != 0) {
                    fn_1_4F144(0, leftPos, rightPos, 60, 100.0f, 0x315);
                } else {
                    fn_1_4F144(0, rightPos, leftPos, 60, 100.0f, 0x315);
                }
            }
            break;
        case 10:
            lbl_1_bss_F14[5] -= 10.0f;
            if (lbl_1_bss_F14[5] < 0.0f) {
                lbl_1_bss_F14[5] = 0.0f;
            }
            camPos.y -= lbl_1_bss_F14[5];
            fn_1_36A70(&camPos);
            if (0.0f == lbl_1_bss_F14[5]) {
                fn_1_36B10(1);
                lbl_1_bss_12A8[10] = 60;
                fn_1_4FBC8(arg0, 1);
                fn_1_36B10(0);
                lbl_1_bss_1168[1] = 11;
                fn_1_4F144(0, camPos, leftPos, 60, 80.0f, 0x315);
                lbl_1_bss_F14[6] = 0.0f;
            }
            break;
        case 11:
            if ((lbl_1_bss_F3C[1] % 2) != 0) {
                lbl_1_bss_F14[6] -= 0.5f;
            } else if (lbl_1_bss_F3C[1] == 0 || lbl_1_bss_F3C[1] == 4) {
                lbl_1_bss_F14[6] += 0.25f;
            } else {
                lbl_1_bss_F14[6] += 0.5f;
            }
            Hu3DModelRotSet(fn_1_36A60(), 0.0f, 0.0f, lbl_1_bss_F14[6]);
            if (fn_1_4F1EC(0, &scrPos) != 0) {
                if (lbl_1_bss_F3C[1] == 4) {
                    lbl_1_bss_1168[1] = 4;
                } else {
                    lbl_1_bss_1168[1] = 3;
                    fn_1_36B10(1);
                }
            }
            fn_1_36A70(&scrPos);
            break;
    }
    return ret;
}

s32 fn_1_15D38(CARDWORK *arg0) {
    s32 ret = -1;
    s16 effId;
    Vec pos;
    Vec scale;

    if (lbl_1_bss_C44 != 0) {
        fn_1_36B10(1);
        lbl_1_bss_12A8[14] = 1;
        lbl_1_bss_12A8[2] = GwPlayerConf[arg0->g.idx[lbl_1_bss_F3C[2]]].charNo;
        fn_1_4FBC8(arg0, lbl_1_bss_F3C[2] + 0x21);
        lbl_1_bss_C44 = 0;
        fn_1_36B10(0);
    }
    if (++lbl_1_bss_F3C[3] < 30) {
        return -1;
    }
    if (0.0f == lbl_1_bss_F14[2]) {
        pos.x = -500.0f + 300.0f * lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]];
        pos.y = 170.0f;
        pos.z = 300.0f;
        effId = fn_1_3ED3C(1, pos);
        lbl_1_bss_E9C[0].x = 3.0f;
        lbl_1_bss_E9C[0].y = 3.0f;
        lbl_1_bss_E9C[0].z = 3.0f;
        fn_1_3F6B0(1, effId, lbl_1_bss_E9C[0]);
        lbl_1_bss_F14[6] = 360.0f;
        omVibrate(arg0->g.idx[lbl_1_bss_F3C[2]], 15, 12, 0);
        fn_1_8D04(0x40F, lbl_1_bss_1126[lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]]], 1);
    }
    lbl_1_bss_F14[1] += 20.0f;
    lbl_1_bss_F14[2] += 0.02f;
    if (lbl_1_bss_F14[2] > 1.0f) {
        lbl_1_bss_F14[2] = 1.0f;
    }
    if (lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]] == 0) {
        Hu3DModelRotSet(lbl_1_bss_1126[0], 0.0f, lbl_1_bss_F14[1], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1126[0], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
    } else if (lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]] == 1) {
        Hu3DModelRotSet(lbl_1_bss_1126[1], 0.0f, lbl_1_bss_F14[1], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1126[1], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
    } else if (lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]] == 2) {
        Hu3DModelRotSet(lbl_1_bss_1126[2], 0.0f, lbl_1_bss_F14[1], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1126[2], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
    } else {
        Hu3DModelRotSet(lbl_1_bss_1126[3], 0.0f, lbl_1_bss_F14[1], 0.0f);
        Hu3DModelScaleSet(lbl_1_bss_1126[3], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
    }
    if (lbl_1_bss_F14[2] >= 0.2f) {
        Hu3DModelAttrSet(lbl_1_bss_1116[arg0->g.idx[lbl_1_bss_F3C[2]]], 1);
    }
    if (lbl_1_bss_F14[2] > 0.2f) {
        lbl_1_bss_F14[6] -= 18.0f;
        if (lbl_1_bss_F14[6] < 0.0f) {
            lbl_1_bss_F14[6] = 0.0f;
        }
        Hu3DModelRotSet(fn_1_36A60(), 0.0f, -lbl_1_bss_F14[6], 0.0f);
    }
    if (1.0f == lbl_1_bss_F14[2]) {
        Hu3DModelAttrSet(lbl_1_bss_1126[lbl_1_bss_F64.pos[lbl_1_bss_F3C[2]]], 1);
        ret = lbl_1_bss_F3C[2];
        lbl_1_bss_F14[0] = 0.0f;
        lbl_1_bss_F14[1] = 0.0f;
        lbl_1_bss_F14[2] = 0.0f;
        lbl_1_bss_F3C[2]++;
        lbl_1_bss_F3C[3] = 0;
        arg0->g.curPlayer++;
        if (lbl_1_bss_F3C[2] == 4) {
            lbl_1_bss_F3C[2] = 0;
            lbl_1_bss_1168[1] = 0;
            arg0->g.curPlayer = 0;
            lbl_1_bss_12A8[14] = 0;
            fn_1_36B10(0);
            lbl_1_bss_F14[5] = 0.0f;
            lbl_1_bss_F14[6] = 0.0f;
        }
        lbl_1_bss_C44 = 1;
    }
    return ret;
}

s32 fn_1_1658C(CARDWORK *arg0) {
    s32 ret = 0;

    switch (lbl_1_bss_1168[1]) {
        case 0: {
            s32 done = 0;
            f32 w[2] = { 352.0f, 352.0f };
            switch (lbl_1_bss_1168[0]) {
                case 0:
                    lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xD], 0, 0);
                    espDrawNoSet(lbl_1_bss_112E, 0);
                    lbl_1_bss_F3C[0] = 300;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    lbl_1_bss_1168[0]++;
                    HuSprExecLayerSet(0x40, 6);
                    break;
                case 1:
                    lbl_1_bss_F3C[0] -= 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] <= 0) {
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0]++;
                        done = 1;
                    }
                    break;
                case 2:
                    lbl_1_bss_F3C[0] += 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] >= 300) {
                        espKill(lbl_1_bss_112E);
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0] = 0;
                        done = 1;
                    }
                    break;
            }
            if (done != 0) {
                lbl_1_bss_1168[1]++;
                lbl_1_bss_12A8[10] = 60;
                fn_1_4FBC8(arg0, 4);
                lbl_1_bss_12A8[14] = 1;
            }
            break;
        }
        case 1:
            if (fn_1_16DBC(arg0) != 0) {
                arg0->g.curPlayer++;
                if (arg0->g.curPlayer == 4) {
                    arg0->g.curPlayer = 0;
                    lbl_1_bss_1168[1]++;
                }
                lbl_1_bss_C44 = 1;
            }
            break;
        case 2:
            if (fn_1_30FA4(0, arg0) != 0) {
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3: {
            s32 done2 = 0;
            f32 w[2] = { 352.0f, 352.0f };
            switch (lbl_1_bss_1168[0]) {
                case 0:
                    lbl_1_bss_112E = espEntry(lbl_1_data_2B4[0xD], 0, 0);
                    espDrawNoSet(lbl_1_bss_112E, 0);
                    lbl_1_bss_F3C[0] = 300;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    lbl_1_bss_1168[0]++;
                    HuSprExecLayerSet(0x40, 6);
                    break;
                case 1:
                    lbl_1_bss_F3C[0] -= 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] <= 0) {
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0]++;
                        done2 = 1;
                    }
                    break;
                case 2:
                    lbl_1_bss_F3C[0] += 10;
                    espPosSet(lbl_1_bss_112E, (288.0f - (w[1] / 2)) + (w[1] / 2), 78.0f - (f32)lbl_1_bss_F3C[0]);
                    if (lbl_1_bss_F3C[0] >= 300) {
                        espKill(lbl_1_bss_112E);
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[0] = 0;
                        done2 = 1;
                    }
                    break;
            }
            if (done2 != 0) {
                lbl_1_bss_1168[1]++;
            }
            break;
        }
        case 4:
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            lbl_1_bss_12A8[14] = 0;
            lbl_1_bss_12A8[10] = 100;
            fn_1_4FBC8(arg0, 5);
            HuAudSStreamFadeOut(lbl_1_bss_14, 750);
            lbl_1_bss_12A8[14] = 1;
            break;
    }
    return ret;
}

s32 fn_1_16DBC(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    s32 nx; // ORIGINAL BUG: uninitialized if dir is not 1..4
    s32 ny;
    Vec pos;
    Vec effPos;

    switch (lbl_1_bss_1168[2]) {
        case 0:
            if (fn_1_30FA4(1, arg0) != 0) {
                lbl_1_bss_1168[2]++;
                fn_1_17BE8(arg0, 0);
                fn_1_9DA8(&pos, arg0);
                lbl_1_bss_1080[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x74], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_1080[0], 1);
                Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, pos.y, pos.z);
                Hu3DModelLayerSet(lbl_1_bss_1080[0], 4);
                Hu3DModelAttrSet(lbl_1_bss_1080[0], 0x40000001);
                Hu3DModelAttrSet(lbl_1_bss_1080[0], 1);
                lbl_1_bss_1080[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x75], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_1080[1], 1);
                Hu3DModelPosSet(lbl_1_bss_1080[1], -50.0f + pos.x, pos.y, pos.z);
                Hu3DModelLayerSet(lbl_1_bss_1080[1], 4);
                Hu3DModelAttrSet(lbl_1_bss_1080[1], 0x40000001);
                Hu3DModelAttrSet(lbl_1_bss_1080[1], 1);
                lbl_1_bss_F14[0] = 0.0f;
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 15, 12, 0);
            }
            break;
        case 1:
            fn_1_17BE8(arg0, 0);
            fn_1_9DA8(&pos, arg0);
            Hu3DModelPosSet(lbl_1_bss_470[arg0->g.idx[arg0->g.curPlayer]], -50.0f + pos.x, pos.y, pos.z);
            Hu3DModelPosSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], -50.0f + pos.x, pos.y, pos.z);
            lbl_1_bss_F14[0] += 0.05f;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
                lbl_1_bss_1168[2]++;
            }
            Hu3DModelScaleSet(lbl_1_bss_470[arg0->g.idx[arg0->g.curPlayer]], 1.0f, lbl_1_bss_F14[0], lbl_1_bss_F14[0]);
            break;
        case 2:
            if (lbl_1_bss_C44 != 0) {
                lbl_1_bss_12A8[10] = 60;
                lbl_1_bss_12A8[2] = GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo;
                fn_1_4FBC8(arg0, 0x20);
                lbl_1_bss_C44 = 0;
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type == 0) {
                    fn_1_502E0(0x13);
                }
            }
            fn_1_18054(arg0->g.idx[arg0->g.curPlayer], p->unk0);
            if ((HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 8) != 0) {
                if (p->unk0 == 3 || p->unk0 == 4) {
                    if (p->row == 0) {
                        p->unk0 = 1;
                    } else {
                        p->row--;
                    }
                    HuAudFXPlay(0);
                }
                fn_1_17BE8(arg0, 1);
            } else if ((HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 4) != 0) {
                if (p->unk0 == 3 || p->unk0 == 4) {
                    if (p->row == arg0->g.boardEnd - 1) {
                        p->unk0 = 2;
                    } else {
                        p->row++;
                    }
                    HuAudFXPlay(0);
                }
                fn_1_17BE8(arg0, 2);
            } else if ((HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 1) != 0) {
                if (p->unk0 == 1 || p->unk0 == 2) {
                    if (p->col == 0) {
                        p->unk0 = 3;
                    } else {
                        p->col--;
                    }
                    HuAudFXPlay(0);
                }
                fn_1_17BE8(arg0, 3);
            } else if ((HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 2) != 0) {
                if (p->unk0 == 1 || p->unk0 == 2) {
                    if (p->col == arg0->g.boardEnd - 1) {
                        p->unk0 = 4;
                    } else {
                        p->col++;
                    }
                    HuAudFXPlay(0);
                }
                fn_1_17BE8(arg0, 4);
            }
            fn_1_9DA8(&pos, arg0);
            Hu3DModelPosSet(lbl_1_bss_470[arg0->g.idx[arg0->g.curPlayer]], -50.0f + pos.x, pos.y, pos.z);
            Hu3DModelPosSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], -50.0f + pos.x, pos.y, pos.z);
            if (p->unk0 == 1 || p->unk0 == 2) {
                Hu3DModelAttrReset(lbl_1_bss_1080[0], 1);
                Hu3DModelAttrSet(lbl_1_bss_1080[1], 1);
            } else {
                Hu3DModelAttrReset(lbl_1_bss_1080[1], 1);
                Hu3DModelAttrSet(lbl_1_bss_1080[0], 1);
            }
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, pos.y, pos.z);
            Hu3DModelPosSet(lbl_1_bss_1080[1], -50.0f + pos.x, pos.y, pos.z);
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) != 0) {
                fn_1_50460();
                Hu3DModelKill(lbl_1_bss_1080[0]);
                Hu3DModelKill(lbl_1_bss_1080[1]);
                p->unk4 = p->unk0;
                p->unk8 = p->row;
                p->unkC = p->col;
                if (p->unk0 == 1) {
                    nx = p->row - 1;
                    ny = p->col;
                } else if (p->unk0 == 2) {
                    nx = p->row + 1;
                    ny = p->col;
                } else if (p->unk0 == 3) {
                    nx = p->row;
                    ny = p->col - 1;
                } else if (p->unk0 == 4) {
                    nx = p->row;
                    ny = p->col + 1;
                }
                fn_1_9C74(&pos, nx, ny, 1, 1);
                pos.x += -50.0f;
                fn_1_3ED3C(0xF, pos);
                Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 0.0f, 0.0f, 0.0f);
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[2]++;
                if (p->unk0 == 1) {
                    lbl_1_bss_8C4[p->row][p->col] |= 0x10000;
                } else if (p->unk0 == 2) {
                    lbl_1_bss_8C4[p->row][p->col] |= 0x20000;
                } else if (p->unk0 == 3) {
                    lbl_1_bss_8C4[p->row][p->col] |= 0x40000;
                } else if (p->unk0 == 4) {
                    lbl_1_bss_8C4[p->row][p->col] |= 0x80000;
                }
                fn_1_8D04(0x3F8, lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                HuAudFXPlay(2);
                lbl_1_bss_0[arg0->g.idx[arg0->g.curPlayer]] = Hu3DLLightCreate(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], -50.0f + pos.x, 80.0f + pos.y, 100.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x60, 0x60, 0x60);
                Hu3DLLightStaticSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_0[arg0->g.idx[arg0->g.curPlayer]], 1);
                Hu3DLLightInfinitytSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_0[arg0->g.idx[arg0->g.curPlayer]]);
            }
            fn_1_9C74(&pos, p->row, p->col, 1, 1);
            pos.x += 150.0f;
            pos.y += 100.0f;
            fn_1_31788(&pos);
            pos.x = pos.x;
            pos.y = 1500.0f + pos.y;
            pos.z = 3000.0f + pos.z;
            fn_1_31710(&pos);
            break;
        case 3:
            if (lbl_1_bss_F3C[0] == 0x62) {
                fn_1_8D04(0x412, lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
            }
            lbl_1_bss_F3C[0]++;
            if (lbl_1_bss_F3C[0] >= 100) {
                lbl_1_bss_F14[0] += 0.05f;
                if (lbl_1_bss_F14[0] > 1.0f) {
                    lbl_1_bss_F14[0] = 1.0f;
                }
                Hu3DModelAttrReset(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], 1);
                Hu3DModelScaleSet(lbl_1_bss_468[arg0->g.idx[arg0->g.curPlayer]], lbl_1_bss_F14[0], lbl_1_bss_F14[0], lbl_1_bss_F14[0]);
            }
            if (lbl_1_bss_F3C[0] >= 200) {
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[2] = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_17BE8(CARDWORK *arg0, s32 dir) {
    s32 unusedA = 0;
    s32 unusedB = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];

    while (1) {
        if (!((lbl_1_bss_8C4[p->row][p->col] & 0x80) != 0
            || (p->unk0 == 1 && (lbl_1_bss_8C4[p->row][p->col] & 0x10000) != 0)
            || (p->unk0 == 2 && (lbl_1_bss_8C4[p->row][p->col] & 0x20000) != 0)
            || (p->unk0 == 3 && (lbl_1_bss_8C4[p->row][p->col] & 0x40000) != 0)
            || (p->unk0 == 4 && (lbl_1_bss_8C4[p->row][p->col] & 0x80000) != 0))) {
            break;
        }
        if (dir == 1) {
            if (p->unk0 == 1) {
                if (p->col == 0) {
                    dir = 4;
                    p->col++;
                } else {
                    dir = 3;
                    p->col--;
                }
            } else if (p->row == 0) {
                if (p->unk0 == 3) {
                    dir = 4;
                } else {
                    dir = 3;
                }
                p->unk0 = 1;
            } else {
                p->row--;
            }
        } else if (dir == 2) {
            if (p->unk0 == 2) {
                if (p->col == 0) {
                    dir = 4;
                    p->col++;
                } else {
                    dir = 3;
                    p->col--;
                }
            } else if (p->row == arg0->g.boardEnd - 1) {
                if (p->unk0 == 3) {
                    dir = 4;
                } else {
                    dir = 3;
                }
                p->unk0 = 2;
            } else {
                p->row++;
            }
        } else if (dir == 3) {
            if (p->unk0 == 3) {
                if (p->row == 0) {
                    dir = 2;
                    p->row++;
                } else {
                    dir = 1;
                    p->row--;
                }
            } else if (p->col == 0) {
                if (p->unk0 == 1) {
                    dir = 2;
                } else {
                    dir = 1;
                }
                p->unk0 = 3;
            } else {
                p->col--;
            }
        } else if (dir == 4) {
            if (p->unk0 == 4) {
                if (p->row == 0) {
                    dir = 2;
                    p->row++;
                } else {
                    dir = 1;
                    p->row--;
                }
            } else if (p->col == arg0->g.boardEnd - 1) {
                if (p->unk0 == 1) {
                    dir = 2;
                } else {
                    dir = 1;
                }
                p->unk0 = 4;
            } else {
                p->col++;
            }
        } else {
            if (p->unk0 == 1) {
                if (p->col == 0) {
                    p->unk0 = 3;
                } else {
                    p->col--;
                }
            } else if (p->unk0 == 2) {
                if (p->col == arg0->g.boardEnd - 1) {
                    p->unk0 = 4;
                } else {
                    p->col++;
                }
            } else if (p->unk0 == 3) {
                if (p->row == arg0->g.boardEnd - 1) {
                    p->unk0 = 2;
                } else {
                    p->row++;
                }
            } else if (p->unk0 == 4) {
                if (p->row == 0) {
                    p->unk0 = 1;
                } else {
                    p->row--;
                }
            }
        }
    }
}

void fn_1_18054(s32 arg0, s32 arg1) {
    if (GwPlayerConf[arg0].type != 0) {
        HuPadBtnDown[arg0] = 0;
        HuPadDStkRep[arg0] = 0;
        if (lbl_1_bss_C48[1] == 0) {
            if (lbl_1_bss_1174 == 0) {
                lbl_1_bss_C48[1] = frandmod(30) + 31;
            } else if (lbl_1_bss_1174 == 3) {
                lbl_1_bss_C48[1] = frandmod(120) + 31;
            }
        }
        lbl_1_bss_C48[0]++;
        if (lbl_1_bss_C48[0] == lbl_1_bss_C48[1]) {
            HuPadBtnDown[arg0] = 0x100;
            lbl_1_bss_C48[0] = 0;
            lbl_1_bss_C48[1] = 0;
            return;
        }
        if (lbl_1_bss_1174 == 0) {
            if ((lbl_1_bss_C48[0] % 10) == 0) {
                HuPadDStkRep[arg0] = (frandmod(2) != 0) ? 2 : 1;
            }
        } else if (lbl_1_bss_1174 == 3 && (lbl_1_bss_C48[0] % 20) == 0) {
            HuPadDStkRep[arg0] = (arg1 <= 2) ? ((frandmod(2) != 0) ? 1 : 2) : ((frandmod(2) != 0) ? 8 : 4);
        }
    }
}

s32 fn_1_182E0(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];

    switch (lbl_1_bss_1168[0]) {
        case 0:
            espDispOn(lbl_1_bss_FA2[arg0->g.curPlayer]);
            lbl_1_bss_F3C[0] = 300;
            espPosSet(lbl_1_bss_FA2[arg0->g.curPlayer], 200.0f, 240.0f + (f32)lbl_1_bss_F3C[0]);
            espScaleSet(lbl_1_bss_FA2[arg0->g.curPlayer], 1.0f, 1.0f);
            espZRotSet(lbl_1_bss_FA2[arg0->g.curPlayer], 0.0f);
            espTPLvlSet(lbl_1_bss_FA2[arg0->g.curPlayer], 1.0f);
            lbl_1_bss_1168[0]++;
            HuAudFXPlay(0x2FD);
            break;
        case 1:
            lbl_1_bss_F3C[0] -= 20;
            if (lbl_1_bss_F3C[0] == 20) {
                omVibrate(arg0->g.idx[arg0->g.curPlayer], 15, 12, 0);
            }
            if (lbl_1_bss_F3C[0] == 0) {
                lbl_1_bss_1168[0]++;
            }
            espPosSet(lbl_1_bss_FA2[arg0->g.curPlayer], 200.0f, 240.0f + (f32)lbl_1_bss_F3C[0]);
            break;
        case 2:
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) != 0) {
                lbl_1_bss_F14[0] = 1.0f;
                lbl_1_bss_F14[1] = 0.0f;
                lbl_1_bss_F14[2] = 1.0f;
                lbl_1_bss_1168[0]++;
            }
            break;
        case 3:
            lbl_1_bss_F14[0] -= 0.02;
            if (lbl_1_bss_F14[0] < 0.0f) {
                lbl_1_bss_F14[0] = 0.0f;
            }
            espScaleSet(lbl_1_bss_FA2[arg0->g.curPlayer], lbl_1_bss_F14[0], lbl_1_bss_F14[0]);
            lbl_1_bss_F14[1] += 10.0f;
            if (lbl_1_bss_F14[1] > 350.0f) {
                lbl_1_bss_F14[1] = 0.0f;
            }
            espZRotSet(lbl_1_bss_FA2[arg0->g.curPlayer], lbl_1_bss_F14[1]);
            lbl_1_bss_F14[2] -= 0.02;
            if (lbl_1_bss_F14[2] < 0.0f) {
                lbl_1_bss_F14[2] = 0.0f;
                espDispOff(lbl_1_bss_FA2[arg0->g.curPlayer]);
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            espTPLvlSet(lbl_1_bss_FA2[arg0->g.curPlayer], lbl_1_bss_F14[2]);
            break;
    }
    return ret;
}

#define CARD_SLIDE(spr, tbl, i) \
    espPosSet((spr), tbl[i][0] - (f32)lbl_1_bss_1134, tbl[i][1])

s32 fn_1_187FC(CARDWORK *arg0, s32 arg1) {
    s32 ret = 0;
    s32 i;
    s32 j;
    s32 n;
    s32 pad;
    CARDPLAYER *p;
    HUWIN *win;

    switch (lbl_1_bss_1168[0]) {
        case 0:
            for (i = 0; i < 4; i++) {
                p = &arg0->player[arg0->g.idx[i]];
                n = 0;
                for (j = 0; j < p->unk44; j++) {
                    lbl_1_bss_1086[i][n] = espEntry(lbl_1_data_2B4[8], 0, 0);
                    espDrawNoSet(lbl_1_bss_1086[i][n], 0);
                    espBankSet(lbl_1_bss_1086[i][n], 1);
                    espPosSet(lbl_1_bss_1086[i][n], 25.0f * n + lbl_1_data_5C8[i][0], lbl_1_data_5C8[i][1]);
                    n++;
                }
                for (j = 0; j < p->unk48; j++) {
                    lbl_1_bss_1086[i][n] = espEntry(lbl_1_data_2B4[8], 0, 0);
                    espDrawNoSet(lbl_1_bss_1086[i][n], 0);
                    espBankSet(lbl_1_bss_1086[i][n], 2);
                    espPosSet(lbl_1_bss_1086[i][n], 25.0f * n + lbl_1_data_5C8[i][0], lbl_1_data_5C8[i][1]);
                    n++;
                }
                for (j = 0; j < p->unk4C; j++) {
                    lbl_1_bss_1086[i][n] = espEntry(lbl_1_data_2B4[8], 0, 0);
                    espDrawNoSet(lbl_1_bss_1086[i][n], 0);
                    espBankSet(lbl_1_bss_1086[i][n], 3);
                    espPosSet(lbl_1_bss_1086[i][n], 25.0f * n + lbl_1_data_5C8[i][0], lbl_1_data_5C8[i][1]);
                    n++;
                }
                lbl_1_bss_F64.id[i] = n;
            }
            lbl_1_bss_5E = 0;
            Hu3DModelAttrReset(lbl_1_bss_5C, 1);
            lbl_1_bss_1134 = 0;
            lbl_1_bss_1130 = 0;
            lbl_1_bss_1168[0]++;
            break;
        case 1:
            lbl_1_bss_1134 = (lbl_1_bss_1130 == 0) ? lbl_1_bss_1134 + 20 : lbl_1_bss_1134 - 20;
            for (i = 0; i < 4; i++) {
                CARD_SLIDE(lbl_1_bss_1002[i], lbl_1_data_448, i);
                CARD_SLIDE(lbl_1_bss_100A[i][0], lbl_1_data_428, i);
                CARD_SLIDE(lbl_1_bss_100A[i][1], lbl_1_data_428, i);
                CARD_SLIDE(lbl_1_bss_100A[i][2], lbl_1_data_428, i);
                CARD_SLIDE(lbl_1_bss_100A[i][3], lbl_1_data_428, i);
                CARD_SLIDE(lbl_1_bss_FEA[i], lbl_1_data_4A8, i);
                CARD_SLIDE(lbl_1_bss_FE2[i], lbl_1_data_4C8, i);
                CARD_SLIDE(lbl_1_bss_FDA[i], lbl_1_data_4E8, i);
                CARD_SLIDE(lbl_1_bss_FD2[i], lbl_1_data_508, i);
                CARD_SLIDE(lbl_1_bss_FCA[i], lbl_1_data_528, i);
                CARD_SLIDE(lbl_1_bss_FC2[i], lbl_1_data_548, i);
                CARD_SLIDE(lbl_1_bss_FBA[i], lbl_1_data_568, i);
                CARD_SLIDE(lbl_1_bss_FB2[i], lbl_1_data_588, i);
                CARD_SLIDE(lbl_1_bss_FAA[i], lbl_1_data_5A8, i);
                espPosSet(lbl_1_bss_FFA[i], lbl_1_data_468[i][0] - (f32)lbl_1_bss_1134 * 0.5f, lbl_1_data_468[i][1]);
                espScaleSet(lbl_1_bss_FFA[i], 1.0f + 2.5f * (f32)(lbl_1_bss_1134 / 20), 1.0f);
                for (j = 0; j < lbl_1_bss_F64.id[i]; j++) {
                    espPosSet(lbl_1_bss_1086[i][j], (25.0f * j + lbl_1_data_5C8[i][0]) - (f32)lbl_1_bss_1134, lbl_1_data_5C8[i][1]);
                }
            }
            if (lbl_1_bss_1130 == 0) {
                lbl_1_bss_5E = (lbl_1_bss_5E <= 0x8C) ? lbl_1_bss_5E + 10 : 0x96;
                if (lbl_1_bss_1134 == 360) {
                    lbl_1_bss_1130 = 1;
                    lbl_1_bss_1168[0]++;
                }
            } else {
                lbl_1_bss_5E = (lbl_1_bss_5E >= 10) ? lbl_1_bss_5E - 10 : 0;
                if (lbl_1_bss_1134 == 0) {
                    for (i = 0; i < 4; i++) {
                        for (j = 0; j < lbl_1_bss_F64.id[i]; j++) {
                            espKill(lbl_1_bss_1086[i][j]);
                        }
                    }
                    Hu3DModelAttrSet(lbl_1_bss_5C, 1);
                    lbl_1_bss_1130 = 0;
                    lbl_1_bss_1168[0] = 0;
                    ret = 1;
                }
            }
            if (arg1 != -1) {
                espColorSet(lbl_1_bss_F9E[0], 0xFF - lbl_1_bss_5E, 0xFF - lbl_1_bss_5E, 0xFF - lbl_1_bss_5E);
                espColorSet(lbl_1_bss_F9E[1], 0xFF - lbl_1_bss_5E, 0xFF - lbl_1_bss_5E, 0xFF - lbl_1_bss_5E);
            }
            break;
        case 2:
            fn_1_502E0(0x16);
            pad = (arg1 == -1) ? arg0->g.idx[arg0->g.curPlayer] : arg1;
            if ((HuPadBtnDown[pad] & 0x1000) != 0) {
                fn_1_50460();
                lbl_1_bss_1168[0]--;
                HuAudFXPlay(0x3FC);
                HuAudSStreamVolSet(0, 127, 500);
            } else if ((HuPadBtnDown[pad] & 0x400) != 0) {
                HuAudFXPlay(2);
                fn_1_50460();
                lbl_1_bss_12A8[14] = 0;
                fn_1_4FBFC(arg0, 0x43);
                lbl_1_bss_1168[0]++;
            }
            break;
        case 3:
            pad = (arg1 == -1) ? arg0->g.idx[arg0->g.curPlayer] : arg1;
            win = &winData[lbl_1_bss_12A8[17]];
            win->padMask = 1 << GwPlayerConf[pad].padNo;
            if (HuWinChoiceGet(lbl_1_bss_12A8[17], 1) == 0) {
                ret = -1;
                HuAudSStreamFadeOut(lbl_1_bss_14, 1000);
            } else {
                lbl_1_bss_1168[0]--;
            }
            lbl_1_bss_12A8[14] = 1;
            fn_1_4FFEC();
            break;
    }
    return ret;
}

#define CARD_POS288(spr, tbl, i) \
    espPosSet((spr), 288.0f + tbl[i][0], tbl[i][1])
#define CARD_POS0(spr, tbl, i) \
    espPosSet((spr), tbl[i][0], tbl[i][1])

s32 fn_1_198F4(CARDWORK *arg0) {
    Vec scr;
    s32 ret = 0;
    s32 i;
    s32 c;
    f32 f;

    switch (lbl_1_bss_1168[2]) {
        case 0:
            lbl_1_bss_C10 = 0;
            for (i = 0; i < 4; i++) {
                lbl_1_bss_C1C[i] = espEntry(lbl_1_data_2B4[0], 0, 0);
                espDrawNoSet(lbl_1_bss_C1C[i], 0x40);
                espBankSet(lbl_1_bss_C1C[i], GwPlayerConf[arg0->g.idx[i]].charNo);
                espPosSet(lbl_1_bss_C1C[i], lbl_1_data_618[i].x, lbl_1_data_618[i].y);
                espPriSet(lbl_1_bss_C1C[i], 0x1C0);
                espDispOff(lbl_1_bss_C1C[i]);
                lbl_1_bss_C14[i] = espEntry(0x1100DE, 0, 0);
                espDrawNoSet(lbl_1_bss_C14[i], 0x40);
                espPosSet(lbl_1_bss_C14[i], lbl_1_data_618[i].x, lbl_1_data_618[i].y);
                espPriSet(lbl_1_bss_C14[i], 0x1D0);
                espDispOff(lbl_1_bss_C14[i]);
            }
            WipeCreate(2, 0x81, 2);
            lbl_1_bss_1168[2]++;
            break;
        case 1:
            if (WipeCheckEnd() == 0) {
                for (i = 0; i < 4; i++) {
                    CARD_POS288(lbl_1_bss_1002[i], lbl_1_data_448, i);
                    CARD_POS288(lbl_1_bss_100A[i][0], lbl_1_data_428, i);
                    CARD_POS288(lbl_1_bss_100A[i][1], lbl_1_data_428, i);
                    CARD_POS288(lbl_1_bss_100A[i][2], lbl_1_data_428, i);
                    CARD_POS288(lbl_1_bss_100A[i][3], lbl_1_data_428, i);
                    CARD_POS288(lbl_1_bss_FEA[i], lbl_1_data_4A8, i);
                    CARD_POS288(lbl_1_bss_FE2[i], lbl_1_data_4C8, i);
                    CARD_POS288(lbl_1_bss_FDA[i], lbl_1_data_4E8, i);
                    CARD_POS288(lbl_1_bss_FD2[i], lbl_1_data_508, i);
                    CARD_POS288(lbl_1_bss_FCA[i], lbl_1_data_528, i);
                    CARD_POS288(lbl_1_bss_FC2[i], lbl_1_data_548, i);
                    CARD_POS288(lbl_1_bss_FBA[i], lbl_1_data_568, i);
                    CARD_POS288(lbl_1_bss_FB2[i], lbl_1_data_588, i);
                    CARD_POS288(lbl_1_bss_FAA[i], lbl_1_data_5A8, i);
                    CARD_POS288(lbl_1_bss_FFA[i], lbl_1_data_468, i);
                    // ORIGINAL BUG: y comes from the table of FFA instead of this one (values are equal)
                    espPosSet(lbl_1_bss_FF2[i], 288.0f + lbl_1_data_488[i][0], lbl_1_data_468[i][1]);
                }
                WipeCreate(1, 0x81, 0xF);
                lbl_1_bss_C30 = Hu3DCamera->pos;
                lbl_1_bss_C24 = Hu3DCamera->target;
                {
                    Vec tgt = { 0.0f, 0.0f, 0.0f };
                    tgt.z = 300.0f + 30.0f * (f32)(arg0->g.boardEnd - 6);
                    { Vec *q = &tgt; Hu3DCamera->target = *q; }
                }
                {
                    Vec up = { 0.0f, 0.0f, -1.0f };
                    { Vec *q = &up; Hu3DCamera->up = *q; }
                }
                {
                    Vec pos = { 0.0f, 0.0f, 0.0f };
                    pos.y = 11000.0f + 1200.0f * (f32)(arg0->g.boardEnd - 6);
                    pos.z = 300.0f + 30.0f * (f32)(arg0->g.boardEnd - 6);
                    { Vec *q = &pos; Hu3DCamera->pos = *q; }
                }
                lbl_1_bss_1168[2]++;
            }
            break;
        case 2:
            if (WipeCheckEnd() == 0) {
                for (i = 0; i < 4; i++) {
                    Vec v;
                    Vec *vp;
                    GXColor col;
                    v = Hu3DData[lbl_1_bss_468[arg0->g.idx[i]]].pos;
                    vp = &v;
                    Hu3D3Dto2D(vp, 1, &scr);
                    PSVECSubtract(&scr, &lbl_1_data_618[i], &scr);
                    f = PSVECMag(&scr);
                    espScaleSet(lbl_1_bss_C14[i], 0.5f, f / 31.0f);
                    espPosSet(lbl_1_bss_C14[i], scr.x / 2 + lbl_1_data_618[i].x, scr.y / 2 + lbl_1_data_618[i].y);
                    PSVECNormalize(&scr, &scr);
                    f = -(180.0 * (atan2(scr.x, scr.y) / 3.141592653589793));
                    espZRotSet(lbl_1_bss_C14[i], 180.0f + f);
                    c = arg0->player[arg0->g.idx[i]].charNo;
                    if (c >= 5) {
                        c++;
                    }
                    if (c > 7) {
                        c = 7;
                    }
                    GWCharColorGet(c, &col);
                    espColorSet(lbl_1_bss_C14[i], col.r, col.g, col.b);
                }
                fn_1_502E0(0x15);
                lbl_1_bss_1168[2]++;
            }
            break;
        case 3:
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) != 0) {
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_C10 == 0) {
                        espDispOn(lbl_1_bss_C1C[i]);
                        espDispOn(lbl_1_bss_C14[i]);
                    } else {
                        espDispOff(lbl_1_bss_C1C[i]);
                        espDispOff(lbl_1_bss_C14[i]);
                    }
                }
                lbl_1_bss_C10 ^= 1;
            }
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x220) != 0) {
                for (i = 0; i < 4; i++) {
                    espKill(lbl_1_bss_C1C[i]);
                    espKill(lbl_1_bss_C14[i]);
                }
                for (i = 0; i < 4; i++) {
                    CARD_POS0(lbl_1_bss_1002[i], lbl_1_data_448, i);
                    CARD_POS0(lbl_1_bss_100A[i][0], lbl_1_data_428, i);
                    CARD_POS0(lbl_1_bss_100A[i][1], lbl_1_data_428, i);
                    CARD_POS0(lbl_1_bss_100A[i][2], lbl_1_data_428, i);
                    CARD_POS0(lbl_1_bss_100A[i][3], lbl_1_data_428, i);
                    CARD_POS0(lbl_1_bss_FEA[i], lbl_1_data_4A8, i);
                    CARD_POS0(lbl_1_bss_FE2[i], lbl_1_data_4C8, i);
                    CARD_POS0(lbl_1_bss_FDA[i], lbl_1_data_4E8, i);
                    CARD_POS0(lbl_1_bss_FD2[i], lbl_1_data_508, i);
                    CARD_POS0(lbl_1_bss_FCA[i], lbl_1_data_528, i);
                    CARD_POS0(lbl_1_bss_FC2[i], lbl_1_data_548, i);
                    CARD_POS0(lbl_1_bss_FBA[i], lbl_1_data_568, i);
                    CARD_POS0(lbl_1_bss_FB2[i], lbl_1_data_588, i);
                    CARD_POS0(lbl_1_bss_FAA[i], lbl_1_data_5A8, i);
                    CARD_POS0(lbl_1_bss_FFA[i], lbl_1_data_468, i);
                    espPosSet(lbl_1_bss_FF2[i], lbl_1_data_488[i][0], lbl_1_data_468[i][1]);
                }
                fn_1_50460();
                Hu3DCamera->pos = lbl_1_bss_C30;
                Hu3DCamera->target = lbl_1_bss_C24;
                {
                    Vec up2 = { 0.0f, 1.0f, 0.0f };
                    { Vec *q = &up2; Hu3DCamera->up = *q; }
                }
                lbl_1_bss_1168[2] = 0;
                ret = 1;
                HuAudFXPlay(0x3FC);
                HuAudSStreamVolSet(0, 0x7F, 0x64);
            }
            break;
    }
    return ret;
}

s32 fn_1_1AB2C(CARDWORK *arg0) {
    s32 ret = 0;
    f32 scale = 1.0f;
    f32 ang;

    switch (lbl_1_bss_1168[2]) {
        case 0: {
            Vec v;
            lbl_1_bss_C30 = Hu3DCamera->pos;
            lbl_1_bss_C24 = Hu3DCamera->target;
            v = Hu3DCamera->target;
            v.y = 3500.0f;
            v.z += 2000.0f;
            lbl_1_bss_C04 = Hu3DCamera->target;
            fn_1_317F0(&Hu3DCamera->pos, &v, &Hu3DCamera->target, &Hu3DCamera->target);
            lbl_1_bss_1168[2]++;
            break;
        }
        case 1:
            if (fn_1_319D4(30.0f) != 0) {
                fn_1_502E0(0x14);
                lbl_1_bss_1168[2]++;
            }
            break;
        case 2: {
            Vec mv;
            Vec *pp;
            if ((HuPadBtn[arg0->g.idx[arg0->g.curPlayer]] & 0x100) != 0) {
                scale = 2.0f;
            }
            mv.x = HuPadStkX[arg0->g.idx[arg0->g.curPlayer]];
            mv.y = 0.0f;
            mv.z = HuPadStkY[arg0->g.idx[arg0->g.curPlayer]];
            if (0.0f != mv.x || mv.z != 0.0f) {
                ang = 180.0 * (atan2(mv.x, -mv.z) / 3.141592653589793);
                mv.x = 20.0f * scale * sin(3.141592653589793 * ang / 180.0);
                mv.z = 20.0f * scale * cos(3.141592653589793 * ang / 180.0);
            }
            PSVECAdd(&mv, &lbl_1_bss_C04, &lbl_1_bss_C04);
            if (lbl_1_bss_C04.x < -150.0f * (f32)(arg0->g.boardEnd + 1)) {
                lbl_1_bss_C04.x = -150.0f * (f32)(arg0->g.boardEnd + 1);
            }
            if (lbl_1_bss_C04.x > 150.0f * (f32)(arg0->g.boardEnd + 1)) {
                lbl_1_bss_C04.x = 150.0f * (f32)(arg0->g.boardEnd + 1);
            }
            if (lbl_1_bss_C04.z < -150.0f * (f32)(arg0->g.boardEnd + 1)) {
                lbl_1_bss_C04.z = -150.0f * (f32)(arg0->g.boardEnd + 1);
            }
            if (lbl_1_bss_C04.z > 150.0f * (f32)(arg0->g.boardEnd + 1)) {
                lbl_1_bss_C04.z = 150.0f * (f32)(arg0->g.boardEnd + 1);
            }
            PSVECSubtract(&lbl_1_bss_C04, &Hu3DCamera->target, &mv);
            PSVECScale(&mv, &mv, 0.12f);
            PSVECAdd(&mv, &Hu3DCamera->target, &Hu3DCamera->target);
            {
                Vec pos = { 0.0f, 3500.0f, 0.0f };
                pos.x = Hu3DCamera->target.x;
                pos.z = 2000.0f + Hu3DCamera->target.z;
                pp = &pos;
                Hu3DCamera->pos = *pp;
            }
            if ((HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0xA00) != 0) {
                fn_1_50460();
                Hu3DCamera->pos = lbl_1_bss_C30;
                Hu3DCamera->target = lbl_1_bss_C24;
                fn_1_317F0(&Hu3DCamera->pos, &Hu3DCamera->pos, &Hu3DCamera->target, &Hu3DCamera->target);
                lbl_1_bss_1168[2] = 0;
                ret = 1;
                HuAudFXPlay(0x3FC);
                HuAudSStreamVolSet(0, 0x7F, 0x64);
            }
            break;
        }
    }
    return ret;
}

s32 fn_1_21028(CARDWORK *arg0);

void fn_1_20DE4(s32 arg0, CARDWORK *arg1) {
    s32 rep;

    if (GwPlayerConf[arg0].type != 0) {
        HuPadBtnDown[arg0] = 0;
        HuPadDStkRep[arg0] = 0;
        if (lbl_1_bss_C40 == -1) {
            lbl_1_bss_C40 = fn_1_21028(arg1);
        }
        if (lbl_1_bss_C48[1] == 0) {
            lbl_1_bss_C48[1] = frandmod(0x3C) + 0x1F;
        }
        lbl_1_bss_C48[0]++;
        if (lbl_1_bss_C48[0] == lbl_1_bss_C48[1]) {
            HuPadBtnDown[arg0] = 0x100;
            lbl_1_bss_C48[0] = 0;
            lbl_1_bss_C48[1] = 0;
            if (arg1->player[arg1->g.idx[arg1->g.curPlayer]].slot[arg1->g.unk1A4] == 0 && fn_1_21028(arg1) == 0) {
                HuPadBtnDown[arg0] = 0;
                HuPadDStkRep[arg0] = 2;
                lbl_1_bss_C48[0] = 0;
                lbl_1_bss_C48[1] = 0x14;
            }
        } else if (lbl_1_bss_C48[0] % 30 == 0) {
            if (frandmod(2) != 0) {
                rep = 2;
            } else {
                rep = 1;
            }
            HuPadDStkRep[arg0] = (u8)rep;
        }
    }
}

#define OCC(x, y) ((lbl_1_bss_8C4[x][y] & 0xF00) != 0)

s32 fn_1_21028(CARDWORK *arg0) {
    s32 ret = 0;
    s32 x = arg0->player[arg0->g.idx[arg0->g.curPlayer]].row;
    s32 y = arg0->player[arg0->g.idx[arg0->g.curPlayer]].col;
    s32 dx = arg0->player[arg0->g.idx[arg0->g.curPlayer]].subRow;
    s32 dy = arg0->player[arg0->g.idx[arg0->g.curPlayer]].subCol;
    s32 i;

    if (dx == 1 && dy == 1) {
        if (x < 2) {
            if (!OCC(x + 1, y)) {
                if (OCC(x + 2, y)) {
                    ret = 2;
                } else {
                    if (y > 0 && OCC(x + 1, y - 1)) {
                        ret = 2;
                    }
                    if (y < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                        ret = 2;
                    }
                }
            }
        } else if (!OCC(x - 1, y)) {
            if (OCC(x - 2, y)) {
                ret = 1;
            } else {
                if (y > 0 && OCC(x - 1, y - 1)) {
                    ret = 1;
                }
                if (y < arg0->g.boardEnd - 1 && OCC(x - 1, y + 1)) {
                    ret = 1;
                }
            }
        }
        if (x > arg0->g.boardEnd - 3) {
            if (!OCC(x - 1, y)) {
                if (OCC(x - 2, y)) {
                    ret = 1;
                } else {
                    if (y > 0 && OCC(x - 1, y - 1)) {
                        ret = 1;
                    }
                    if (y < arg0->g.boardEnd - 1 && OCC(x - 1, y + 1)) {
                        ret = 1;
                    }
                }
            }
        } else if (!OCC(x + 1, y)) {
            if (OCC(x + 2, y)) {
                ret = 2;
            } else {
                if (y > 0 && OCC(x + 1, y - 1)) {
                    ret = 2;
                }
                if (y < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                    ret = 2;
                }
            }
        }
        if (y < 2) {
            if (!OCC(x, y + 1)) {
                if (OCC(x, y + 2)) {
                    ret = 4;
                } else {
                    if (x > 0 && OCC(x - 1, y + 1)) {
                        ret = 4;
                    }
                    if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                        ret = 4;
                    }
                }
            }
        } else if (!OCC(x, y - 1)) {
            if (OCC(x, y - 2)) {
                ret = 3;
            } else {
                if (x > 0 && OCC(x - 1, y - 1)) {
                    ret = 3;
                }
                if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y - 1)) {
                    ret = 3;
                }
            }
        }
        if (y > arg0->g.boardEnd - 3) {
            if (!OCC(x, y - 1)) {
                if (OCC(x, y - 2)) {
                    ret = 3;
                } else {
                    if (x > 0 && OCC(x - 1, y - 1)) {
                        ret = 3;
                    }
                    if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y - 1)) {
                        ret = 3;
                    }
                }
            }
        } else if (!OCC(x, y + 1)) {
            if (OCC(x, y + 2)) {
                ret = 4;
            } else {
                if (x > 0 && OCC(x - 1, y + 1)) {
                    ret = 4;
                }
                if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                    ret = 4;
                }
            }
        }
    } else if (dx == 0 && dy == 1) {
        if (x >= 2 && !OCC(x - 1, y)) {
            if (OCC(x - 2, y)) {
                ret = 1;
            } else {
                if (y > 0 && OCC(x - 1, y - 1)) {
                    ret = 1;
                }
                if (y < arg0->g.boardEnd - 1 && OCC(x - 1, y + 1)) {
                    ret = 1;
                }
            }
        }
    } else if (dx == 2 && dy == 1) {
        if (x <= arg0->g.boardEnd - 3 && !OCC(x + 1, y)) {
            if (OCC(x + 2, y)) {
                ret = 2;
            } else {
                if (y > 0 && OCC(x + 1, y - 1)) {
                    ret = 2;
                }
                if (y < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                    ret = 2;
                }
            }
        }
    } else if (dx == 1 && dy == 0) {
        if (y >= 2 && !OCC(x, y - 1)) {
            if (OCC(x, y - 2)) {
                ret = 3;
            } else {
                if (x > 0 && OCC(x - 1, y - 1)) {
                    ret = 3;
                }
                if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y - 1)) {
                    ret = 3;
                }
            }
        }
    } else if (dx == 1 && dy == 2 && y <= arg0->g.boardEnd - 3 && !OCC(x, y + 1)) {
        if (OCC(x, y + 2)) {
            ret = 4;
        } else {
            if (x > 0 && OCC(x - 1, y + 1)) {
                ret = 4;
            }
            if (x < arg0->g.boardEnd - 1 && OCC(x + 1, y + 1)) {
                ret = 4;
            }
        }
    }
    if (ret != 0) {
        if (ret == 1) {
            x -= 1;
        } else if (ret == 2) {
            x += 1;
        } else if (ret == 3) {
            y -= 1;
        } else if (ret == 4) {
            y += 1;
        }
        for (i = 0; i < 4; i++) {
            if (x == arg0->player[i].row && y == arg0->player[i].col) {
                ret = 0;
                break;
            }
        }
    }
    return ret;
}

s32 fn_1_21CA4(s32 arg0, CARDWORK *arg1) {
    Vec pos;
    s32 ret = 0;
    s32 i;
    CARDPLAYER *p = &arg1->player[arg1->g.idx[arg1->g.curPlayer]];
    s32 x;
    s32 y;
    s32 mdl;
    s32 dx;
    s32 dy;

    if (arg0 != -1) {
        if (arg0 == 0) {
            p->flags |= 2;
        }
        fn_1_9DA8(&pos, arg1);
    } else {
        for (i = 0; i < 4; i++) {
            if (arg1->g.unk1A8 == arg1->player[i].charNo) {
                arg1->player[i].flags |= 4;
                arg1->g.unk1AC = i;
                x = arg1->player[i].row;
                y = arg1->player[i].col;
                dx = arg1->player[i].subRow;
                dy = arg1->player[i].subCol;
                if (arg1->player[i].unk0 == 1) {
                    x -= 1;
                } else if (arg1->player[i].unk0 == 2) {
                    x += 1;
                } else if (arg1->player[i].unk0 == 3) {
                    y -= 1;
                } else if (arg1->player[i].unk0 == 4) {
                    y += 1;
                }
                break;
            }
        }
        fn_1_9C74(&pos, x, y, dx, dy);
        if ((arg1->player[arg1->g.unk1AC].flags & 0x200) != 0) {
            Vec scale = { 1.0f, 0.0f, 1.0f };
            pos.x += -50.0f;
            arg1->player[arg1->g.unk1AC].unk56 = fn_1_3ED3C(4, pos);
            fn_1_3F6B0(4, arg1->player[arg1->g.unk1AC].unk56, scale);
            lbl_1_bss_1168[1] = 0;
            lbl_1_bss_12A8[10] = 0x3C;
            lbl_1_bss_12A8[2] = fn_1_502DC(GwPlayerConf[arg1->g.unk1AC].charNo);
            fn_1_4FBC8(arg1, 0xD);
            return 1;
        }
    }
    switch (lbl_1_bss_1168[1]) {
        case 0:
            mdl = (arg0 == 0) ? 0x66 : 0x67;
            lbl_1_bss_1080[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_1080[0], 1);
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, 1000.0f + pos.y, pos.z);
            Hu3DModelScaleSet(lbl_1_bss_1080[0], 1.6f, 1.6f, 1.6f);
            lbl_1_bss_113C = 0;
            lbl_1_bss_F3C[0] = 0;
            lbl_1_bss_F14[0] = 1.6f;
            if (arg0 != -1) {
                lbl_1_bss_1168[1]++;
            } else {
                lbl_1_bss_1168[1] = 4;
            }
            break;
        case 1:
            lbl_1_bss_113C += 0x14;
            if (lbl_1_bss_113C > 0x258) {
                lbl_1_bss_113C = 0x258;
            }
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, (1000.0f + pos.y) - (f32)lbl_1_bss_113C, pos.z);
            if (lbl_1_bss_20[0] == 0 && fn_1_8D04(0x319, lbl_1_bss_1080[0], 1) != -1) {
                lbl_1_bss_20[0] = 1;
            }
            if (lbl_1_bss_113C == 0x258) {
                if (arg0 == 1) {
                    if (lbl_1_bss_F3C[0] == 0) {
                        s16 id;
                        pos.x += -50.0f;
                        pos.y += 1000.0f - (f32)lbl_1_bss_113C - 40.0f;
                        id = fn_1_3ED3C(2, pos);
                        lbl_1_bss_E9C[0].x = 2.0f;
                        lbl_1_bss_E9C[0].y = 2.0f;
                        lbl_1_bss_E9C[0].z = 2.0f;
                        fn_1_3F6B0(2, id, lbl_1_bss_E9C[0]);
                    }
                    if (lbl_1_bss_F3C[0] == 0xA) {
                        Hu3DModelKill(lbl_1_bss_1080[0]);
                    }
                }
                lbl_1_bss_F3C[0]++;
            }
            if (lbl_1_bss_F3C[0] > 0xF) {
                if (arg0 != 1) {
                    lbl_1_bss_1168[1]++;
                } else {
                    lbl_1_bss_1168[1] = 3;
                }
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            if (lbl_1_bss_113C == 0x258) {
                lbl_1_bss_20[0] = (arg0 == 0) ? 0x31A : 0x31B;
                fn_1_8D04(lbl_1_bss_20[0], lbl_1_bss_1080[0], 1);
                lbl_1_bss_20[0] = 0;
            }
            lbl_1_bss_113C += 0x14;
            lbl_1_bss_F14[0] -= 0.08f;
            if (lbl_1_bss_F14[0] < 0.0f) {
                lbl_1_bss_F14[0] = 0.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, (1000.0f + pos.y) - (f32)lbl_1_bss_113C, pos.z);
            Hu3DModelScaleSet(lbl_1_bss_1080[0], lbl_1_bss_F14[0], lbl_1_bss_F14[0], lbl_1_bss_F14[0]);
            if (lbl_1_bss_113C == 0x3E8) {
                pos.x += -50.0f;
                if (arg0 == 0) {
                    if ((p->flags & 4) != 0) {
                        fn_1_3F278(4, p->unk56);
                        p->unk56 = -1;
                        p->flags &= ~4;
                    }
                    p->unk56 = fn_1_3ED3C(3, pos);
                } else if (arg0 != 0) {
                    if ((arg1->player[arg1->g.unk1AC].flags & 2) != 0) {
                        fn_1_3F278(3, arg1->player[arg1->g.unk1AC].unk56);
                        arg1->player[arg1->g.unk1AC].unk56 = -1;
                        arg1->player[arg1->g.unk1AC].flags &= ~2;
                    } else if ((arg1->player[arg1->g.unk1AC].flags & 4) != 0 && arg1->player[arg1->g.unk1AC].unk56 != -1) {
                        fn_1_3F278(4, arg1->player[arg1->g.unk1AC].unk56);
                        arg1->player[arg1->g.unk1AC].unk56 = -1;
                    }
                    arg1->player[arg1->g.unk1AC].unk56 = fn_1_3ED3C(4, pos);
                }
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3:
            if (arg0 != 1) {
                Hu3DModelKill(lbl_1_bss_1080[0]);
            }
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            lbl_1_bss_12A8[10] = 0x3C;
            if (arg0 == 0) {
                fn_1_4FBC8(arg1, ((p->flags & 0x800) != 0) ? 0x3F : 0xB);
            } else if (arg0 == -1) {
                lbl_1_bss_12A8[2] = fn_1_502DC(GwPlayerConf[arg1->g.unk1AC].charNo);
                fn_1_4FBC8(arg1, 0xD);
            }
            break;
        case 4:
            if (fn_1_30FA4(9, &pos) != 0) {
                lbl_1_bss_1168[1] = 1;
            }
            break;
    }
    return ret;
}

// ORIGINAL BUG: returns a pointer to a local matrix
f32 *fn_1_25444(Vec *rot, Vec *arg1) {
    Mtx m;
    Mtx r;

    PSMTXIdentity(m);
    PSMTXRotRad(r, 'x', 0.017453292f * rot->x);
    PSMTXConcat(m, r, m);
    PSMTXRotRad(r, 'z', 0.017453292f * rot->z);
    PSMTXConcat(m, r, m);
    PSMTXRotRad(r, 'y', 0.017453292f * rot->y);
    PSMTXConcat(m, r, m);
    Hu3DMtxRotGet(m, arg1);
    return (f32 *)m;
}

void fn_1_25518(s32 arg0) {
    if (GwPlayerConf[arg0].type != 0) {
        HuPadBtnDown[arg0] = 0;
        HuPadDStkRep[arg0] = 0;
        lbl_1_bss_C48[0]++;
        lbl_1_bss_C48[0] %= 350;
        if (lbl_1_bss_C48[0] > frandmod(300) + 0x1F) {
            HuPadBtnDown[arg0] = 0x100;
            lbl_1_bss_C48[0] = 0;
        }
    }
}

#define CARD_BLOCKED(bit, cond) \
    if (cond) { \
        flags |= (bit); \
    } else if ((lbl_1_bss_8C4[x][y] & 0x700) != 0) { \
        flags |= (bit); \
    } else { \
        for (i = 0; i < 4; i++) { \
            if (x == arg0->player[i].row && y == arg0->player[i].col) { \
                flags |= (bit); \
                break; \
            } \
        } \
    }

s32 fn_1_25624(CARDWORK *arg0) {
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    s32 flags;
    s32 x;
    s32 y;
    s32 i;

    if (p->unk0 != 0) {
        return 1;
    }
    flags = 0;
    x = p->row - 1;
    y = p->col;
    CARD_BLOCKED(1, x < 0)
    x = p->row + 1;
    y = p->col;
    CARD_BLOCKED(2, x > arg0->g.boardEnd - 1)
    x = p->row;
    y = p->col - 1;
    CARD_BLOCKED(4, y < 0)
    x = p->row;
    y = p->col + 1;
    CARD_BLOCKED(8, y > arg0->g.boardEnd - 1)
    if (flags == 0xF) {
        return 1;
    }
    return 0;
}

void fn_1_28CA8(CARDWORK *arg0, s32 arg1, s32 arg2) {
    Vec pos;

    if ((lbl_1_bss_8C4[arg1][arg2] & 0x800) != 0) {
        lbl_1_bss_8C4[arg1][arg2] &= ~0x800;
        Hu3DModelShadowMapObjReset(lbl_1_bss_478[arg1][arg2]);
        Hu3DModelKill(lbl_1_bss_478[arg1][arg2]);
        lbl_1_bss_478[arg1][arg2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xF) ? 0xD : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xC) ? 0xE : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 3) ? 0xF : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xB) ? 0x10 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xD) ? 0x11 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 7) ? 0x12 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xE) ? 0x13 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 0xA) ? 0x14 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 9) ? 0x15 : ((lbl_1_bss_8C4[arg1][arg2] & 0xF) == 5) ? 0x16 : 0x17], 0x10000000, HEAP_MODEL));
        Hu3DModelCameraSet(lbl_1_bss_478[arg1][arg2], 1);
        fn_1_9C74(&pos, arg1, arg2, 1, 1);
        Hu3DModelPosSet(lbl_1_bss_478[arg1][arg2], -50.0f + pos.x, pos.y, pos.z);
        Hu3DModelRotSet(lbl_1_bss_478[arg1][arg2], 0.0f, 0.0f, 180.0f);
        Hu3DModelLayerSet(lbl_1_bss_478[arg1][arg2], 2);
        Hu3DModelShadowMapSet(lbl_1_bss_478[arg1][arg2]);
        arg0->g.unk1D4 = 0;
    }
}

void fn_1_290BC(s32 arg0) {
    s32 r;

    if (GwPlayerConf[arg0].type != 0) {
        HuPadBtnDown[arg0] = 0;
        HuPadDStkRep[arg0] = 0;
        if (lbl_1_bss_C48[1] == 0) {
            lbl_1_bss_C48[1] = frandmod(0x2D) + 0x1F;
        }
        lbl_1_bss_C48[0]++;
        if (lbl_1_bss_C48[0] == lbl_1_bss_C48[1]) {
            HuPadBtnDown[arg0] = 0x100;
            lbl_1_bss_C48[0] = 0;
            lbl_1_bss_C48[1] = 0;
            return;
        }
        if (lbl_1_bss_C40 > 0) {
            if (lbl_1_bss_C48[0] >= 0xF) {
                HuPadDStkRep[arg0] = (lbl_1_bss_C40 == 1) ? 8 : (lbl_1_bss_C40 == 2) ? 4 : (lbl_1_bss_C40 == 3) ? 1 : 2;
            }
            return;
        }
        if (lbl_1_bss_C48[0] % 30 == 0) {
            r = frandmod(4);
            HuPadDStkRep[arg0] = (r == 0) ? 8 : (r == 1) ? 4 : (r == 2) ? 1 : 2;
        }
    }
}

void fn_1_2FBCC(CARDWORK *arg0) {
    Vec pos;
    s32 i;
    s32 dir;
    s32 x;
    s32 y;

    if (arg0->g.unk1D4 == 1) {
        for (i = 0; i < 4; i++) {
            dir = arg0->player[i].unk4;
            x = arg0->player[i].unk8;
            y = arg0->player[i].unkC;
            if (dir == 1) {
                x -= 1;
            } else if (dir == 2) {
                x += 1;
            } else if (dir == 3) {
                y -= 1;
            } else if (dir == 4) {
                y += 1;
            }
            fn_1_9C74(&pos, x, y, 1, 1);
            pos.x += -50.0f;
            Hu3DModelPosSetV(lbl_1_bss_468[i], &pos);
            Hu3DModelRotSet(lbl_1_bss_468[i], 0.0f, 0.0f, 0.0f);
            if ((arg0->player[i].flags & 2) != 0) {
                fn_1_3F278(3, arg0->player[i].unk56);
                arg0->player[i].unk56 = -1;
                arg0->player[i].flags &= ~2;
            }
            if ((arg0->player[i].flags & 4) != 0) {
                if (i == arg0->g.idx[arg0->g.curPlayer]) {
                    fn_1_3F278(4, arg0->player[i].unk56);
                    arg0->player[i].unk56 = -1;
                    arg0->player[i].flags &= ~4;
                } else {
                    Vec scale = { 1.0f, 1.0f, 1.0f };
                    fn_1_3F6B0(4, arg0->player[i].unk56, scale);
                    fn_1_3F540(4, arg0->player[i].unk56, 1);
                    fn_1_3F3D8(4, arg0->player[i].unk56, pos);
                }
            }
        }
        fn_1_5500(arg0);
        arg0->g.unk1D4 = 0xA;
        return;
    }
    for (i = 0; i < 4; i++) {
        arg0->player[i].unk0 = arg0->player[i].unk4;
        arg0->player[i].row = arg0->player[i].unk8;
        arg0->player[i].col = arg0->player[i].unkC;
        arg0->player[i].subRow = 1;
        arg0->player[i].subCol = 1;
    }
    arg0->g.unk1D4 = -1;
}

void fn_1_2FEF4(CARDWORK *arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        arg0->player[i].unk30 = 1;
        arg0->player[i].slot[0] = -1;
        arg0->player[i].slot[1] = -1;
        arg0->player[i].slot[2] = -1;
        arg0->player[i].unk40 = 0;
        arg0->player[i].unk44 = 0;
        arg0->player[i].unk48 = 0;
        arg0->player[i].unk4C = 0;
        arg0->player[i].flags = 0;
    }
}

void fn_1_2FFAC(CARDWORK *arg0) {
    CARDPLAYER *pl[4];
    s32 i;
    s32 j;
    s32 a;

    for (i = 0; i < 4; i++) {
        pl[i] = &arg0->player[arg0->g.idx[i]];
        pl[i]->unk30 = 1;
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && pl[j]->unk40 > pl[i]->unk40) {
                pl[i]->unk30++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (j == pl[i]->unk30 - 1) {
                espDispOn(lbl_1_bss_100A[i][j]);
            } else {
                espDispOff(lbl_1_bss_100A[i][j]);
            }
        }
        espBankSet(lbl_1_bss_FAA[i], pl[i]->unk30 - 1);
        for (j = 0; j < 3; j++) {
            s16 spr = (j == 0) ? lbl_1_bss_FC2[i] : (j == 1) ? lbl_1_bss_FBA[i] : lbl_1_bss_FB2[i];
            if (pl[i]->slot[j] != -1) {
                espBankSet(spr, pl[i]->slot[j]);
                espDispOn(spr);
            } else {
                espDispOff(spr);
            }
        }
        if (pl[i]->unk40 > 0) {
            espBankSet(lbl_1_bss_FE2[i], 0);
        } else if (pl[i]->unk40 < 0) {
            espBankSet(lbl_1_bss_FE2[i], 1);
        } else {
            espBankSet(lbl_1_bss_FE2[i], 2);
        }
        if (pl[i]->unk40 < 10 && pl[i]->unk40 > -10) {
            espBankSet(lbl_1_bss_FDA[i], 3);
        } else if (pl[i]->unk40 < 20 && pl[i]->unk40 > -20) {
            espBankSet(lbl_1_bss_FDA[i], 4);
        } else {
            espBankSet(lbl_1_bss_FDA[i], 5);
        }
        a = (pl[i]->unk40 >= 0) ? pl[i]->unk40 : pl[i]->unk40 * -1;
        espBankSet(lbl_1_bss_FD2[i], a % 10 + 3);
    }
}

void fn_1_303E0(CARDWORK *arg0) {
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    s32 j;

    for (j = 0; j < 3; j++) {
        s16 spr = (j == 0) ? lbl_1_bss_FC2[arg0->g.curPlayer] : (j == 1) ? lbl_1_bss_FBA[arg0->g.curPlayer] : lbl_1_bss_FB2[arg0->g.curPlayer];
        if (p->slot[j] != -1) {
            espBankSet(spr, p->slot[j]);
            espDispOff(spr);
        }
    }
}

void fn_1_304D8(CARDWORK *arg0, s32 *arg1) {
    s32 j;

    for (j = 0; j < 3; j++) {
        s16 spr = (j == 0) ? lbl_1_bss_FC2[arg0->g.curPlayer] : (j == 1) ? lbl_1_bss_FBA[arg0->g.curPlayer] : lbl_1_bss_FB2[arg0->g.curPlayer];
        if (arg1[j] != -1) {
            espBankSet(spr, arg1[j]);
            espDispOn(spr);
        }
    }
}

#define CARD_COLOR(spr) espColorSet((spr), 0xFF - arg1, 0xFF - arg1, 0xFF - arg1)

void fn_1_305B4(CARDWORK *arg0, u8 arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (i != arg0->g.curPlayer) {
            CARD_COLOR(lbl_1_bss_1002[i]);
            CARD_COLOR(lbl_1_bss_FFA[i]);
            CARD_COLOR(lbl_1_bss_FF2[i]);
            CARD_COLOR(lbl_1_bss_100A[i][0]);
            CARD_COLOR(lbl_1_bss_100A[i][1]);
            CARD_COLOR(lbl_1_bss_100A[i][2]);
            CARD_COLOR(lbl_1_bss_100A[i][3]);
            CARD_COLOR(lbl_1_bss_FEA[i]);
            CARD_COLOR(lbl_1_bss_FE2[i]);
            CARD_COLOR(lbl_1_bss_FDA[i]);
            CARD_COLOR(lbl_1_bss_FD2[i]);
            CARD_COLOR(lbl_1_bss_FCA[i]);
            CARD_COLOR(lbl_1_bss_FC2[i]);
            CARD_COLOR(lbl_1_bss_FBA[i]);
            CARD_COLOR(lbl_1_bss_FB2[i]);
            CARD_COLOR(lbl_1_bss_FAA[i]);
        }
    }
}

void fn_1_30910(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        espKill(lbl_1_bss_1002[i]);
        espKill(lbl_1_bss_FFA[i]);
        espKill(lbl_1_bss_FF2[i]);
        espKill(lbl_1_bss_100A[i][0]);
        espKill(lbl_1_bss_100A[i][1]);
        espKill(lbl_1_bss_100A[i][2]);
        espKill(lbl_1_bss_100A[i][3]);
        espKill(lbl_1_bss_FEA[i]);
        espKill(lbl_1_bss_FE2[i]);
        espKill(lbl_1_bss_FDA[i]);
        espKill(lbl_1_bss_FD2[i]);
        espKill(lbl_1_bss_FCA[i]);
        espKill(lbl_1_bss_FC2[i]);
        espKill(lbl_1_bss_FBA[i]);
        espKill(lbl_1_bss_FB2[i]);
        espKill(lbl_1_bss_FAA[i]);
        espKill(lbl_1_bss_FA2[i]);
    }
    espKill(lbl_1_bss_F9E[0]);
    espKill(lbl_1_bss_F9E[1]);
}

void fn_1_30B00(CARDWORK *arg0, s32 arg1) {
    if (arg1 == 0) {
        lbl_1_bss_F9E[0] = espEntry(lbl_1_data_2B4[0xB], 0, 0);
        espDrawNoSet(lbl_1_bss_F9E[0], 0);
        espPosSet(lbl_1_bss_F9E[0], 182.0f, 90.0f);
        espBankSet(lbl_1_bss_F9E[0], 0);
        espDispOff(lbl_1_bss_F9E[0]);
        espPriSet(lbl_1_bss_F9E[0], 0x200);
        lbl_1_bss_F9E[1] = espEntry(lbl_1_data_2B4[0xB], 0, 0);
        espDrawNoSet(lbl_1_bss_F9E[1], 0);
        espPosSet(lbl_1_bss_F9E[1], 238.0f, 90.0f);
        espBankSet(lbl_1_bss_F9E[1], 0);
        espDispOff(lbl_1_bss_F9E[1]);
        espPriSet(lbl_1_bss_F9E[1], 0x200);
        return;
    }
    if (arg1 == 1) {
        if (arg0->g.unk184 / 10 > 0) {
            espBankSet(lbl_1_bss_F9E[0], arg0->g.unk184 / 10);
            espDispOn(lbl_1_bss_F9E[0]);
        } else {
            espDispOff(lbl_1_bss_F9E[0]);
        }
        if (arg0->g.unk184 / 10 > 0) {
            espPosSet(lbl_1_bss_F9E[1], 238.0f, 90.0f);
        } else {
            espPosSet(lbl_1_bss_F9E[1], 210.0f, 90.0f);
        }
        espBankSet(lbl_1_bss_F9E[1], arg0->g.unk184 % 10);
        espDispOn(lbl_1_bss_F9E[1]);
        if (arg0->g.unk184 == 0) {
            espDispOff(lbl_1_bss_F9E[0]);
            espDispOff(lbl_1_bss_F9E[1]);
            return;
        }
    } else if (arg1 == -1) {
        espDispOff(lbl_1_bss_F9E[0]);
        espDispOff(lbl_1_bss_F9E[1]);
    }
}

#define CARD_SPIN_STEP(v) (((v) < 1080.0f) ? 108.0f : ((v) < 1800.0f) ? 72.0f : ((v) < 2160.0f) ? 36.0f : 18.0f)

s32 fn_1_2A260(CARDWORK *arg0) {
    Vec pos;
    s32 ret = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];

    fn_1_9C74(&pos, p->row, p->col, 1, 1);
    switch (lbl_1_bss_1168[1]) {
        case 0:
            if (p->slot[2] == -1) {
                if ((lbl_1_bss_8C4[p->row][p->col] & 0x1000) != 0) {
                    if (p->slot[0] == -1) {
                        p->slot[0] = 1;
                        lbl_1_bss_F3C[0] = 0;
                    } else if (p->slot[1] == -1) {
                        p->slot[1] = 1;
                        lbl_1_bss_F3C[0] = 1;
                    } else {
                        p->slot[2] = 1;
                        lbl_1_bss_F3C[0] = 2;
                    }
                    lbl_1_bss_F3C[1] = 1;
                } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x2000) != 0) {
                    if (p->slot[0] == -1) {
                        p->slot[0] = 2;
                        lbl_1_bss_F3C[0] = 0;
                    } else if (p->slot[1] == -1) {
                        p->slot[1] = 2;
                        lbl_1_bss_F3C[0] = 1;
                    } else {
                        p->slot[2] = 2;
                        lbl_1_bss_F3C[0] = 2;
                    }
                    lbl_1_bss_F3C[1] = 2;
                } else {
                    if (p->slot[0] == -1) {
                        p->slot[0] = 0;
                        lbl_1_bss_F3C[0] = 0;
                    } else if (p->slot[1] == -1) {
                        p->slot[1] = 0;
                        lbl_1_bss_F3C[0] = 1;
                    } else {
                        p->slot[2] = 0;
                        lbl_1_bss_F3C[0] = 2;
                    }
                    lbl_1_bss_F3C[1] = 0;
                }
                lbl_1_bss_1168[1]++;
            } else {
                lbl_1_bss_12A8[10] = 0x3C;
                fn_1_4FBC8(arg0, 9);
                ret = 1;
            }
            break;
        case 1: {
            s32 mdl;
            s16 id;
            mdl = (lbl_1_bss_F3C[1] == 0) ? 0x1A : (lbl_1_bss_F3C[1] == 1) ? 0x18 : 0x19;
            lbl_1_bss_104E = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_104E, 1);
            Hu3DModelPosSet(lbl_1_bss_104E, -50.0f + pos.x, 220.0f + pos.y, pos.z);
            Hu3DModelRotSet(lbl_1_bss_104E, 90.0f, 0.0f, 0.0f);
            Hu3DModelAttrSet(lbl_1_bss_104E, 1);
            Hu3DModelScaleSet(lbl_1_bss_104E, 0.5f, 0.5f, 0.5f);
            Hu3DModelLayerSet(lbl_1_bss_104E, 2);
            lbl_1_bss_1056[0] = Hu3DLLightCreate(lbl_1_bss_104E, -50.0f + pos.x, 220.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
            Hu3DLLightStaticSet(lbl_1_bss_104E, lbl_1_bss_1056[0], 1);
            Hu3DLLightInfinitytSet(lbl_1_bss_104E, lbl_1_bss_1056[0]);
            lbl_1_bss_E48.x = -50.0f + pos.x;
            lbl_1_bss_E48.y = 220.0f + pos.y;
            lbl_1_bss_E48.z = pos.z;
            pos.x += -50.0f;
            pos.y += 240.0f;
            pos.z += 100.0f;
            id = fn_1_3ED3C(1, pos);
            lbl_1_bss_E9C[0].x = 2.0f;
            lbl_1_bss_E9C[0].y = 2.0f;
            lbl_1_bss_E9C[0].z = 2.0f;
            fn_1_3F6B0(1, id, lbl_1_bss_E9C[0]);
            lbl_1_bss_F3C[2] = 0;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_1168[1]++;
            break;
        }
        case 2:
            lbl_1_bss_F3C[2]++;
            if (lbl_1_bss_F3C[2] >= 0xA) {
                Hu3DModelAttrReset(lbl_1_bss_104E, 1);
                lbl_1_bss_F14[0] += CARD_SPIN_STEP(lbl_1_bss_F14[0]);
                if (lbl_1_bss_F14[0] >= 2880.0f) {
                    lbl_1_bss_F14[0] = 2880.0f;
                }
                Hu3DModelRotSet(lbl_1_bss_104E, 90.0f, lbl_1_bss_F14[0], 0.0f);
            }
            if (lbl_1_bss_F3C[2] == 0xA) {
                fn_1_8D04(0x409, lbl_1_bss_104E, 1);
            }
            if (lbl_1_bss_F14[0] == 2880.0f) {
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 3:
            if (++lbl_1_bss_F3C[2] > 0x1E) {
                Hu3D3Dto2D(&lbl_1_bss_E48, 1, &lbl_1_bss_E54);
                pos.x = (lbl_1_bss_F3C[0] == 0) ? lbl_1_data_548[arg0->g.curPlayer][0] : (lbl_1_bss_F3C[0] == 1) ? lbl_1_data_568[arg0->g.curPlayer][0] : lbl_1_data_588[arg0->g.curPlayer][0];
                pos.y = (lbl_1_bss_F3C[0] == 0) ? lbl_1_data_548[arg0->g.curPlayer][1] : (lbl_1_bss_F3C[0] == 1) ? lbl_1_data_568[arg0->g.curPlayer][1] : lbl_1_data_588[arg0->g.curPlayer][1];
                pos.z = lbl_1_bss_E48.z;
                fn_1_4F144(0, lbl_1_bss_E54, pos, 0x28, 0.0f, 0x21);
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_F14[1] = 0.0f;
                Hu3DCamera[1] = Hu3DCamera[0];
                Hu3DModelLayerSet(lbl_1_bss_104E, 7);
                Hu3DModelCameraSet(lbl_1_bss_104E, 2);
                lbl_1_bss_12A8[10] = 0x3C;
                if (lbl_1_bss_F3C[1] == 0) {
                    fn_1_4FBC8(arg0, 8);
                } else if (lbl_1_bss_F3C[1] == 1) {
                    fn_1_4FBC8(arg0, 6);
                } else if (lbl_1_bss_F3C[1] == 2) {
                    fn_1_4FBC8(arg0, 7);
                }
                lbl_1_bss_1168[1]++;
            }
            break;
        case 4:
            if (2880.0f == lbl_1_bss_F14[0]) {
                fn_1_8D04(0x40C, lbl_1_bss_104E, 1);
            }
            fn_1_8D04(0x840C, lbl_1_bss_104E, 1);
            lbl_1_bss_F14[0] -= CARD_SPIN_STEP(lbl_1_bss_F14[0]);
            Hu3DModelRotSet(lbl_1_bss_104E, 90.0f, -lbl_1_bss_F14[0], 0.0f);
            if (lbl_1_bss_F14[0] < 2160.0f) {
                lbl_1_bss_F14[1] += 0.0125f;
                if (lbl_1_bss_F14[1] > 0.35f) {
                    lbl_1_bss_F14[1] = 0.35f;
                }
                Hu3DModelScaleSet(lbl_1_bss_104E, 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                fn_1_4F1EC(0, &pos);
                fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E48, pos.x, pos.y);
                Hu3DModelPosSetV(lbl_1_bss_104E, lbl_1_bss_E9C);
                lbl_1_bss_F3C[2]++;
                if (lbl_1_bss_F3C[2] > 0x28) {
                    Hu3DLLightKill(lbl_1_bss_104E, lbl_1_bss_1056[0]);
                    Hu3DModelKill(lbl_1_bss_104E);
                    lbl_1_bss_1168[1] = 0;
                    ret = 1;
                }
                if (lbl_1_bss_F3C[2] == 0x28) {
                    fn_1_8D04(0x40A, lbl_1_bss_104E, 1);
                }
            }
            break;
    }
    return ret;
}

s32 fn_1_2930C(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    Vec pos = { 288.0f, 150.0f, 1500.0f };
    s32 cand[3];
    Vec tilePos;
    s32 n;
    s32 i;

    switch (lbl_1_bss_1168[0]) {
        case 0:
            if (arg0->g.unk1D4 == 0) {
                fn_1_352D0(arg0);
            }
            if ((lbl_1_bss_8C4[p->row][p->col] & 0xF00) != 0) {
                if ((lbl_1_bss_8C4[p->row][p->col] & 0x800) != 0) {
                    arg0->g.cameraMode = 5;
                    lbl_1_bss_1168[0] = 1;
                } else {
                    if ((lbl_1_bss_8C4[p->row][p->col] & 0x100) != 0) {
                        arg0->g.cameraMode = 4;
                        HuAudFXPlay(0x447);
                    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x200) != 0) {
                        arg0->g.cameraMode = 5;
                        HuAudFXPlay(0x448);
                    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x400) != 0) {
                        arg0->g.cameraMode = 6;
                        HuAudFXPlay(0x44A);
                    }
                    lbl_1_bss_1168[0] = 0x14;
                }
                fn_1_30B00(arg0, -1);
            } else {
                lbl_1_bss_1168[0] = 1;
            }
            fn_1_F2A8(0, 0, 0);
            break;
        case 1:
            if (fn_1_F2A8(1, p->row, p->col) != 0) {
                if ((lbl_1_bss_8C4[p->row][p->col] & 0xF00) != 0) {
                    if ((lbl_1_bss_8C4[p->row][p->col] & 0x800) != 0) {
                        lbl_1_bss_1168[0] = 0x28;
                        HuAudSStreamVolSet(0, 0, 0x3E8);
                    } else {
                        lbl_1_bss_1168[0] = 3;
                    }
                } else if (frandmod(100) < 0x14 && (p->flags & 0x400) == 0 && (p->flags & 2) == 0 && (p->flags & 4) == 0 && arg0->g.unk1A0 == 0) {
                    arg0->g.unk184++;
                    p->flags |= 0x400;
                    lbl_1_bss_1168[0] = 0x1E;
                } else {
                    lbl_1_bss_1168[0] = 0;
                    ret = 1;
                }
            }
            break;
        case 2:
            if (fn_1_30FA4(arg0->g.cameraMode, arg0) != 0) {
                lbl_1_bss_1168[0] = 1;
                if ((lbl_1_bss_8C4[p->row][p->col] & 0x200) != 0) {
                    if ((lbl_1_bss_8C4[p->row][p->col] & 0x2000) != 0) {
                        if (frandmod(2) != 0) {
                            n = 0;
                        } else if ((p->flags & 0x1000) != 0) {
                            n = 0;
                        } else if (fn_1_5710(arg0, arg0->g.curPlayer, 1) != 0) {
                            n = 0;
                        } else {
                            n = 0;
                            for (i = 0; i < 4; i++) {
                                if (i != arg0->g.curPlayer && fn_1_5710(arg0, i, 0) == 0) {
                                    cand[n] = i;
                                    n++;
                                }
                            }
                        }
                        if (n != 0) {
                            arg0->g.unk1A4 = cand[frandmod(n)];
                        } else {
                            arg0->g.unk1A4 = -1;
                            fn_1_F104(p->row, p->col);
                        }
                    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x1000) != 0) {
                        for (i = 0; i < 4; i++) {
                            if (i != arg0->g.idx[arg0->g.curPlayer] && p->unk4 == arg0->player[i].unk0) {
                                lbl_1_bss_8C4[p->row][p->col] &= ~0x1000;
                                lbl_1_bss_8C4[p->row][p->col] |= 0x2000;
                                arg0->g.unk1A4 = -1;
                                fn_1_F1A8(p->row, p->col);
                                break;
                            }
                        }
                    }
                }
            }
            break;
        case 3:
            if ((lbl_1_bss_8C4[p->row][p->col] & 0x100) != 0) {
                lbl_1_bss_1168[0] = 4;
            } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x200) != 0) {
                lbl_1_bss_1168[0] = 5;
            } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x400) != 0) {
                lbl_1_bss_1168[0] = 6;
                Hu3DModelShadowMapObjReset(lbl_1_bss_478[p->row][p->col]);
            }
            break;
        case 4:
            if (fn_1_2A260(arg0) != 0) {
                arg0->g.unk1C8--;
                lbl_1_bss_1168[0] = 7;
            }
            break;
        case 5:
            if (fn_1_2B10C(arg0) != 0) {
                arg0->g.unk1CC--;
                lbl_1_bss_1168[0] = 7;
            }
            break;
        case 6:
            if (fn_1_36C00(arg0) != 0) {
                arg0->g.unk1D0--;
                lbl_1_bss_1168[0] = 7;
            }
            break;
        case 7:
            fn_1_2FFAC(arg0);
            lbl_1_bss_1168[0] = 8;
            break;
        case 8:
            if (fn_1_EB38(p->row, p->col) != 0) {
                lbl_1_bss_8C4[p->row][p->col] &= 0xFF;
                if (arg0->g.unk1D4 == 0xA) {
                    arg0->g.unk184 = 0;
                    arg0->g.unk18C = 0x133;
                    fn_1_2FBCC(arg0);
                    lbl_1_bss_1168[0] = 0;
                    ret = 1;
                } else {
                    lbl_1_bss_F3C[0] = p->row;
                    lbl_1_bss_F3C[1] = p->col;
                    lbl_1_bss_F3C[2] = p->subRow;
                    lbl_1_bss_F3C[3] = p->subCol;
                    if (180.0f == p->angle) {
                        p->row++;
                        if ((lbl_1_bss_8C4[p->row][p->col] & 0x40) != 0) {
                            p->subRow = 1;
                        } else {
                            p->subRow = 0;
                        }
                    } else if (0.0f == p->angle) {
                        p->row--;
                        if ((lbl_1_bss_8C4[p->row][p->col] & 0x40) != 0) {
                            p->subRow = 1;
                        } else {
                            p->subRow = 2;
                        }
                    } else if (-90.0f == p->angle) {
                        p->col++;
                        if ((lbl_1_bss_8C4[p->row][p->col] & 0x40) != 0) {
                            p->subCol = 1;
                        } else {
                            p->subCol = 0;
                        }
                    } else if (90.0f == p->angle) {
                        p->col--;
                        if ((lbl_1_bss_8C4[p->row][p->col] & 0x40) != 0) {
                            p->subCol = 1;
                        } else {
                            p->subCol = 2;
                        }
                    }
                    if (arg0->g.unk1D4 == 0x14) {
                        arg0->g.unk184 = 0;
                        arg0->g.unk18C = 0x133;
                        lbl_1_bss_1168[0] = 0;
                        ret = 1;
                    } else if ((p->flags & 8) != 0 || (p->flags & 0x10) != 0) {
                        arg0->g.unk184 = 0;
                        arg0->g.unk18C = 0x133;
                        if ((p->flags & 8) != 0) {
                            fn_1_2B280(arg0);
                        } else if ((p->flags & 0x10) != 0) {
                            fn_1_2E548(arg0);
                        }
                        lbl_1_bss_1168[0] = 0xB;
                    } else if (arg0->g.unk1D0 == 0) {
                        lbl_1_bss_1168[0] = 0xA;
                        fn_1_36828();
                        lbl_1_bss_F14[8] = 360.0f;
                        pos.y += lbl_1_bss_F14[8];
                        fn_1_36A70(&pos);
                        lbl_1_bss_F14[9] = 900.0f;
                        Hu3DModelRotSet(fn_1_36A60(), 0.0f, lbl_1_bss_F14[9], 0.0f);
                    } else {
                        arg0->g.cameraMode = (arg0->g.cameraMode == 4) ? 3 : 8;
                        lbl_1_bss_1168[0] = 9;
                    }
                }
            }
            break;
        case 9:
            if (fn_1_30FA4(arg0->g.cameraMode, arg0) != 0) {
                p->row = lbl_1_bss_F3C[0];
                p->col = lbl_1_bss_F3C[1];
                p->subRow = lbl_1_bss_F3C[2];
                p->subCol = lbl_1_bss_F3C[3];
                lbl_1_bss_1168[0] = 0;
                ret = 1;
                fn_1_30B00(arg0, 1);
            }
            break;
        case 10:
            if (fn_1_30FA4(0, arg0) != 0) {
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            } else {
                lbl_1_bss_F14[8] -= 6.0f;
                pos.y += lbl_1_bss_F14[8];
                fn_1_36A70(&pos);
                lbl_1_bss_F14[9] -= 15.0f;
                Hu3DModelRotSet(fn_1_36A60(), 0.0f, lbl_1_bss_F14[9], 0.0f);
            }
            break;
        case 11:
            if (fn_1_5248(arg0) != 0) {
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            break;
        case 20:
            if (fn_1_325F4(arg0) != 0) {
                lbl_1_bss_1168[0] = 2;
            }
            break;
        case 30: {
            s32 pad = arg0->g.idx[arg0->g.curPlayer];
            if (GwPlayerConf[pad].type != 0) {
                HuPadBtnDown[pad] = 0;
                HuPadDStkRep[pad] = 0;
                lbl_1_bss_C48[0]++;
                lbl_1_bss_C48[0] %= 350;
                if (lbl_1_bss_C48[0] > frandmod(300) + 0x1F) {
                    HuPadBtnDown[pad] = 0x100;
                    lbl_1_bss_C48[0] = 0;
                }
            }
            if (fn_1_3EA44(arg0) != 0) {
                arg0->g.unk184--;
                lbl_1_bss_C48[0] = 0;
                lbl_1_bss_C48[1] = 0;
                lbl_1_bss_1168[0] = 0;
                ret = 1;
            }
            break;
        }
        case 40:
            if (fn_1_30FA4(arg0->g.cameraMode, arg0) != 0) {
                fn_1_9C74(&tilePos, p->row, p->col, 1, 1);
                tilePos.x += -50.0f;
                lbl_1_bss_F84 = fn_1_3ED3C(0x19, tilePos);
                lbl_1_bss_1168[0]++;
                fn_1_8D04(0x435, lbl_1_bss_478[p->row][p->col], 1);
                HuAudJinglePlay(0x8B);
            }
            break;
        case 41:
            if (fn_1_3F714(0x19, lbl_1_bss_F84) != 0) {
                lbl_1_bss_1168[0]++;
            }
            break;
        case 42:
            if (fn_1_47AA8(arg0) != 0) {
                if (arg0->g.unk1D4 == 1) {
                    arg0->g.unk1D4 = -1;
                }
                lbl_1_bss_1168[0] = 8;
            }
            break;
    }
    return ret;
}

s32 fn_1_2B10C(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *p = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];

    if ((lbl_1_bss_8C4[p->row][p->col] & 0x1000) != 0) {
        if (fn_1_2E548(arg0) != 0) {
            ret = 1;
        }
    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x2000) != 0) {
        if (fn_1_2B280(arg0) != 0) {
            ret = 1;
        }
    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x4000) != 0) {
        if (fn_1_3FC50(arg0) != 0) {
            ret = 1;
        }
    } else if ((lbl_1_bss_8C4[p->row][p->col] & 0x8000) != 0 && fn_1_42EDC(arg0) != 0) {
        ret = 1;
    }
    return ret;
}

// The following functions come earlier in the original address order than the functions defined above,
// which therefore must not be inlined into them.
#pragma dont_inline on

s32 fn_1_1B2F0(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    Vec pos;
    s32 slots[3];
    s32 mdl;

    fn_1_9DA8(&pos, arg0);
    if (player->unk34 == -1) {
        ret = 1;
    } else if (player->flags & 0x20) {
        ret = 1;
    } else {
        switch (lbl_1_bss_1168[0]) {
            case 0:
                if (fn_1_30FA4(7, arg0) != 0) {
                    lbl_1_bss_E98 = 0;
                    lbl_1_bss_1168[0] = 1;
                    lbl_1_bss_C40 = -1;
                    lbl_1_bss_C3C = 0;
                }
                break;
            case 1:
                mdl = (player->unk34 == 0) ? 0x1A : (player->unk34 == 1) ? 0x18 : 0x19;
                lbl_1_bss_1080[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_1080[0], 1);
                Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x, 370.0f + pos.y, pos.z);
                Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_1080[0], 1);
                Hu3DModelScaleSet(lbl_1_bss_1080[0], 0.15f, 0.15f, 0.15f);
                Hu3DCamera[1] = Hu3DCamera[0];
                Hu3DModelLayerSet(lbl_1_bss_1080[0], 7);
                Hu3DModelCameraSet(lbl_1_bss_1080[0], 2);
                lbl_1_bss_E98++;
                if (player->unk38 != -1) {
                    mdl = (player->unk38 == 0) ? 0x1A : (player->unk38 == 1) ? 0x18 : 0x19;
                    lbl_1_bss_1080[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
                    Hu3DModelCameraSet(lbl_1_bss_1080[1], 1);
                    Hu3DModelPosSet(lbl_1_bss_1080[1], -50.0f + pos.x, 370.0f + pos.y, pos.z);
                    Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, 0.0f, 0.0f);
                    Hu3DModelAttrSet(lbl_1_bss_1080[1], 1);
                    Hu3DModelScaleSet(lbl_1_bss_1080[1], 0.15f, 0.15f, 0.15f);
                    Hu3DCamera[1] = Hu3DCamera[0];
                    Hu3DModelLayerSet(lbl_1_bss_1080[1], 7);
                    Hu3DModelCameraSet(lbl_1_bss_1080[1], 2);
                    lbl_1_bss_E98++;
                    if (player->unk3C != -1) {
                        mdl = (player->unk3C == 0) ? 0x1A : (player->unk3C == 1) ? 0x18 : 0x19;
                        lbl_1_bss_1080[2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
                        Hu3DModelCameraSet(lbl_1_bss_1080[2], 1);
                        Hu3DModelPosSet(lbl_1_bss_1080[2], -50.0f + pos.x, 370.0f + pos.y, pos.z);
                        Hu3DModelRotSet(lbl_1_bss_1080[2], 90.0f, 0.0f, 0.0f);
                        Hu3DModelAttrSet(lbl_1_bss_1080[2], 1);
                        Hu3DModelScaleSet(lbl_1_bss_1080[2], 0.15f, 0.15f, 0.15f);
                        Hu3DCamera[1] = Hu3DCamera[0];
                        Hu3DModelLayerSet(lbl_1_bss_1080[2], 7);
                        Hu3DModelCameraSet(lbl_1_bss_1080[2], 2);
                        lbl_1_bss_E98++;
                    }
                }
                lbl_1_bss_111E[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo + 0x50], 0x10000000, HEAP_MODEL));
                Hu3DModelCameraSet(lbl_1_bss_111E[0], 1);
                Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f, 322.0f + pos.y, 100.0f + pos.z);
                Hu3DModelRotSet(lbl_1_bss_111E[0], 90.0f, 0.0f, 0.0f);
                Hu3DModelAttrSet(lbl_1_bss_111E[0], 1);
                Hu3DModelScaleSet(lbl_1_bss_111E[0], 0.7f, 0.7f, 0.7f);
                Hu3DCamera[1] = Hu3DCamera[0];
                Hu3DModelLayerSet(lbl_1_bss_111E[0], 7);
                Hu3DModelCameraSet(lbl_1_bss_111E[0], 2);
                lbl_1_bss_1056[5] = Hu3DLLightCreate(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f, 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                Hu3DLLightStaticSet(lbl_1_bss_111E[0], lbl_1_bss_1056[5], 1);
                Hu3DLLightInfinitytSet(lbl_1_bss_111E[0], lbl_1_bss_1056[5]);
                if (lbl_1_bss_E98 == 1) {
                    lbl_1_bss_1056[0] = Hu3DLLightCreate(lbl_1_bss_1080[0], -50.0f + pos.x, 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0]);
                    lbl_1_bss_E68[0].x = -50.0f + pos.x;
                    lbl_1_bss_E68[0].y = 370.0f + pos.y;
                    lbl_1_bss_E68[0].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                    fn_1_4F144(0, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    Hu3DModelAttrReset(lbl_1_bss_1080[0], 1);
                    fn_1_4F1EC(0, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, 0.0f, 0.0f);
                } else if (lbl_1_bss_E98 == 2) {
                    Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x - 80.0f, 370.0f + pos.y, pos.z);
                    Hu3DModelPosSet(lbl_1_bss_1080[1], 80.0f + (-50.0f + pos.x), 370.0f + pos.y, pos.z);
                    Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f - 80.0f, 322.0f + pos.y, 100.0f + pos.z);
                    lbl_1_bss_1056[0] = Hu3DLLightCreate(lbl_1_bss_1080[0], -50.0f + pos.x - 80.0f, 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0]);
                    lbl_1_bss_1056[1] = Hu3DLLightCreate(lbl_1_bss_1080[1], 80.0f + (-50.0f + pos.x), 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[1], lbl_1_bss_1056[1], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[1], lbl_1_bss_1056[1]);
                    lbl_1_bss_E68[0].x = -50.0f + pos.x - 80.0f;
                    lbl_1_bss_E68[0].y = 370.0f + pos.y;
                    lbl_1_bss_E68[0].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                    fn_1_4F144(0, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    lbl_1_bss_E68[1].x = 80.0f + (-50.0f + pos.x);
                    lbl_1_bss_E68[1].y = 370.0f + pos.y;
                    lbl_1_bss_E68[1].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                    fn_1_4F144(1, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    Hu3DModelAttrReset(lbl_1_bss_1080[0], 1);
                    Hu3DModelAttrReset(lbl_1_bss_1080[1], 1);
                    fn_1_4F1EC(0, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, 0.0f, 0.0f);
                    fn_1_4F1EC(1, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, 0.0f, 0.0f);
                } else if (lbl_1_bss_E98 == 3) {
                    Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + pos.x - 160.0f, 370.0f + pos.y, pos.z);
                    Hu3DModelPosSet(lbl_1_bss_1080[2], 160.0f + (-50.0f + pos.x), 370.0f + pos.y, pos.z);
                    Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f - 160.0f, 322.0f + pos.y, 100.0f + pos.z);
                    lbl_1_bss_1056[0] = Hu3DLLightCreate(lbl_1_bss_1080[0], -50.0f + pos.x - 160.0f, 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[0], lbl_1_bss_1056[0]);
                    lbl_1_bss_1056[1] = Hu3DLLightCreate(lbl_1_bss_1080[1], -50.0f + pos.x, 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[1], lbl_1_bss_1056[1], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[1], lbl_1_bss_1056[1]);
                    lbl_1_bss_1056[2] = Hu3DLLightCreate(lbl_1_bss_1080[2], 160.0f + (-50.0f + pos.x), 370.0f + pos.y, 1000.0f + pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_1080[2], lbl_1_bss_1056[2], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_1080[2], lbl_1_bss_1056[2]);
                    lbl_1_bss_E68[0].x = -50.0f + pos.x - 160.0f;
                    lbl_1_bss_E68[0].y = 370.0f + pos.y;
                    lbl_1_bss_E68[0].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                    fn_1_4F144(0, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    lbl_1_bss_E68[1].x = -50.0f + pos.x;
                    lbl_1_bss_E68[1].y = 370.0f + pos.y;
                    lbl_1_bss_E68[1].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                    fn_1_4F144(1, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    lbl_1_bss_E68[2].x = 160.0f + (-50.0f + pos.x);
                    lbl_1_bss_E68[2].y = 370.0f + pos.y;
                    lbl_1_bss_E68[2].z = pos.z;
                    Hu3D3Dto2D(&lbl_1_bss_E68[2], 1, &lbl_1_bss_E54);
                    lbl_1_bss_E9C[0].x = lbl_1_data_588[arg0->g.curPlayer][0] - 2.8f;
                    lbl_1_bss_E9C[0].y = lbl_1_data_588[arg0->g.curPlayer][1] - 2.5f;
                    lbl_1_bss_E9C[0].z = lbl_1_bss_E68[2].z;
                    fn_1_4F144(2, lbl_1_bss_E9C[0], lbl_1_bss_E54, 0x28, 0.0f, 0x21);
                    Hu3DModelAttrReset(lbl_1_bss_1080[0], 1);
                    Hu3DModelAttrReset(lbl_1_bss_1080[1], 1);
                    Hu3DModelAttrReset(lbl_1_bss_1080[2], 1);
                    fn_1_4F1EC(0, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, 0.0f, 0.0f);
                    fn_1_4F1EC(1, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, 0.0f, 0.0f);
                    fn_1_4F1EC(2, &pos);
                    fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[2], pos.x, pos.y);
                    Hu3DModelPosSetV(lbl_1_bss_1080[2], lbl_1_bss_E9C);
                    Hu3DModelRotSet(lbl_1_bss_1080[2], 90.0f, 0.0f, 0.0f);
                }
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_F14[1] = 0.15f;
                lbl_1_bss_1138 = 0;
                lbl_1_bss_1168[0] = 2;
                lbl_1_bss_5E = 0;
                Hu3DModelAttrReset(lbl_1_bss_5C, 1);
                Hu3DZClearLayerSet(0xF);
                fn_1_303E0(arg0);
                break;
            case 2:
                if (lbl_1_bss_1138 == 0) {
                    lbl_1_bss_5E = (lbl_1_bss_5E <= 0x8C) ? lbl_1_bss_5E + 10 : 0x96;
                    if ((player->flags & 0x1000) == 0) {
                        fn_1_305B4(arg0, lbl_1_bss_5E);
                    }
                    if (lbl_1_bss_F14[0] == 0.0f) {
                        fn_1_8D04(0x40B, lbl_1_bss_1080[(lbl_1_bss_E98 == 1) ? 0 : 1], 1);
                    }
                    fn_1_8D04(0x840B, lbl_1_bss_1080[(lbl_1_bss_E98 == 1) ? 0 : 1], 1);
                    lbl_1_bss_F14[0] += (lbl_1_bss_F14[0] < 1080.0f) ? 108.0f : (lbl_1_bss_F14[0] < 1800.0f) ? 72.0f : (lbl_1_bss_F14[0] < 2160.0f) ? 36.0f : 18.0f;
                    if (lbl_1_bss_F14[0] >= 2880.0f) {
                        lbl_1_bss_F14[0] = 2880.0f;
                    }
                    lbl_1_bss_F14[1] += 0.0125f;
                    if (lbl_1_bss_F14[1] > 0.5f) {
                        lbl_1_bss_F14[1] = 0.5f;
                    }
                    if (lbl_1_bss_E98 == 1) {
                        fn_1_4F1EC(0, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[0], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                    } else if (lbl_1_bss_E98 == 2) {
                        fn_1_4F1EC(0, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[0], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                        fn_1_4F1EC(1, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                    } else if (lbl_1_bss_E98 == 3) {
                        fn_1_4F1EC(0, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[0], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                        fn_1_4F1EC(1, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                        fn_1_4F1EC(2, &pos);
                        fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[2], pos.x, pos.y);
                        Hu3DModelPosSetV(lbl_1_bss_1080[2], lbl_1_bss_E9C);
                        Hu3DModelRotSet(lbl_1_bss_1080[2], 90.0f, lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelScaleSet(lbl_1_bss_1080[2], lbl_1_bss_F14[1], lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
                    }
                    if (lbl_1_bss_F14[0] == 2880.0f) {
                        lbl_1_bss_1138 = 1;
                        arg0->g.unk1A4 = 0;
                        Hu3DModelAttrReset(lbl_1_bss_111E[0], 1);
                        lbl_1_bss_1168[0] = 3;
                        lbl_1_bss_12A8[0] = 0;
                        *(s16 *)&lbl_1_bss_12A8[1] = 0;
                    }
                } else {
                    if (lbl_1_bss_F14[0] == 2880.0f) {
                        fn_1_8D04(0x40C, lbl_1_bss_1080[(lbl_1_bss_E98 == 1) ? 0 : 1], 1);
                    }
                    fn_1_8D04(0x840C, lbl_1_bss_1080[(lbl_1_bss_E98 == 1) ? 0 : 1], 1);
                    lbl_1_bss_F14[0] -= (lbl_1_bss_F14[0] < 1080.0f) ? 108.0f : (lbl_1_bss_F14[0] < 1800.0f) ? 72.0f : (lbl_1_bss_F14[0] < 2160.0f) ? 36.0f : 18.0f;
                    if (lbl_1_bss_E98 == 1) {
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    } else if (lbl_1_bss_E98 == 2) {
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    } else if (lbl_1_bss_E98 == 3) {
                        Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                        Hu3DModelRotSet(lbl_1_bss_1080[2], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    }
                    if (lbl_1_bss_F14[0] < 2160.0f) {
                        lbl_1_bss_5E = (lbl_1_bss_5E >= 10) ? lbl_1_bss_5E - 10 : 0;
                        if ((player->flags & 0x1000) == 0) {
                            fn_1_305B4(arg0, lbl_1_bss_5E);
                        }
                        lbl_1_bss_F14[1] += 0.0125f;
                        if (lbl_1_bss_F14[1] > 0.35f) {
                            lbl_1_bss_F14[1] = 0.35f;
                        }
                        if (lbl_1_bss_E98 == 1) {
                            fn_1_4F1EC(0, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[0], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                        } else if (lbl_1_bss_E98 == 2) {
                            fn_1_4F1EC(0, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[0], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                            fn_1_4F1EC(1, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                        } else if (lbl_1_bss_E98 == 3) {
                            fn_1_4F1EC(0, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[0], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[0], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                            fn_1_4F1EC(1, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[1], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                            fn_1_4F1EC(2, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[2], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[2], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[2], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                        }
                        lbl_1_bss_F3C[0]++;
                        if (lbl_1_bss_F3C[0] > 0x28) {
                            Hu3DLLightKill(lbl_1_bss_1080[0], lbl_1_bss_1056[0]);
                            Hu3DModelKill(lbl_1_bss_1080[0]);
                            if (player->unk38 != -1) {
                                Hu3DLLightKill(lbl_1_bss_1080[1], lbl_1_bss_1056[1]);
                                Hu3DModelKill(lbl_1_bss_1080[1]);
                                if (player->unk3C != -1) {
                                    Hu3DLLightKill(lbl_1_bss_1080[2], lbl_1_bss_1056[2]);
                                    Hu3DModelKill(lbl_1_bss_1080[2]);
                                }
                            }
                            Hu3DLLightKill(lbl_1_bss_111E[0], lbl_1_bss_1056[5]);
                            Hu3DModelKill(lbl_1_bss_111E[0]);
                            Hu3DModelAttrSet(lbl_1_bss_5C, 1);
                            Hu3DLayerHookSet(0xF, NULL);
                            fn_1_2FFAC(arg0);
                            lbl_1_bss_1138 = 1;
                            lbl_1_bss_1168[0] = 0;
                            ret = 1;
                        }
                    }
                }
                break;
            case 3:
                if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type == 0) {
                    lbl_1_bss_12A8[11] = 1;
                    fn_1_502E0(0x13);
                }
                if (lbl_1_bss_C44 != 0) {
                    if (player->slot[arg0->g.unk1A4] == 0) {
                        lbl_1_bss_12A8[11] = 1;
                        fn_1_4FBFC(arg0, 0x1F);
                    } else if (player->slot[arg0->g.unk1A4] == 1) {
                        lbl_1_bss_12A8[11] = 1;
                        fn_1_4FBFC(arg0, 0x1D);
                    } else if (player->slot[arg0->g.unk1A4] == 2) {
                        lbl_1_bss_12A8[11] = 1;
                        fn_1_4FBFC(arg0, 0x1E);
                    }
                    lbl_1_bss_12A8[0] = 1;
                    lbl_1_bss_C44 = 0;
                }
                fn_1_20DE4(arg0->g.idx[arg0->g.curPlayer], arg0);
                if (HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 1) {
                    if (arg0->g.unk1A4 == 0) {
                        if (player->unk3C != -1) {
                            arg0->g.unk1A4 = 2;
                        } else if (player->unk38 != -1) {
                            arg0->g.unk1A4 = 1;
                        }
                    } else {
                        arg0->g.unk1A4 = arg0->g.unk1A4 - 1;
                    }
                    lbl_1_bss_C44 = 1;
                    if (lbl_1_bss_E98 > 1) {
                        HuAudFXPlay(0);
                    }
                } else if (HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 2) {
                    if (arg0->g.unk1A4 == 0) {
                        if (player->unk38 != -1) {
                            arg0->g.unk1A4 = 1;
                        }
                    } else if (arg0->g.unk1A4 == 1) {
                        if (player->unk3C != -1) {
                            arg0->g.unk1A4 = 2;
                        } else {
                            arg0->g.unk1A4 = 0;
                        }
                    } else if (arg0->g.unk1A4 == 2) {
                        arg0->g.unk1A4 = 0;
                    }
                    lbl_1_bss_C44 = 1;
                    if (lbl_1_bss_E98 > 1) {
                        HuAudFXPlay(0);
                    }
                } else if (HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) {
                    if (player->slot[arg0->g.unk1A4] == 0 && fn_1_25624(arg0) != 0) {
                        HuAudFXPlay(4);
                        fn_1_4FBC8(arg0, 0x28);
                        lbl_1_bss_12A8[0] = 1;
                        lbl_1_bss_12A8[11] = 1;
                        fn_1_4FBFC(arg0, 0x1F);
                        lbl_1_bss_12A8[0] = 1;
                    } else {
                        fn_1_50460();
                        lbl_1_bss_113C = 0;
                        lbl_1_bss_F14[1] = 0.0f;
                        lbl_1_bss_1168[0] = 4;
                        lbl_1_bss_F3C[0] = 1;
                        if (arg0->g.unk1A4 == 0) {
                            lbl_1_bss_F3C[8] = 1;
                            lbl_1_bss_F3C[9] = 2;
                        } else if (arg0->g.unk1A4 == 1) {
                            lbl_1_bss_F3C[8] = 0;
                            lbl_1_bss_F3C[9] = 2;
                        } else if (arg0->g.unk1A4 == 2) {
                            lbl_1_bss_F3C[8] = 0;
                            lbl_1_bss_F3C[9] = 1;
                        }
                        lbl_1_bss_C44 = 1;
                        lbl_1_bss_12A8[0] = 0;
                        fn_1_4FFEC();
                        HuAudFXPlay(2);
                        lbl_1_bss_12A8[10] = 0x3C;
                        lbl_1_bss_12A8[2] = fn_1_502DC(GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo);
                        if (player->slot[arg0->g.unk1A4] == 0) {
                            fn_1_4FBC8(arg0, 0xE);
                        } else if (player->slot[arg0->g.unk1A4] == 1) {
                            fn_1_4FBC8(arg0, 0xA);
                        } else if (player->slot[arg0->g.unk1A4] == 2) {
                            fn_1_4FBC8(arg0, 0xC);
                        }
                        *(s16 *)&lbl_1_bss_12A8[1] = 1;
                        Hu3DModelAttrSet(lbl_1_bss_111E[0], 1);
                        if (player->slot[arg0->g.unk1A4] == 0) {
                            lbl_1_bss_C3C = 1;
                        }
                        HuAudSStreamVolSet(0, 0x7F, 0x64);
                    }
                } else if (HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x200) {
                    HuAudFXPlay(0x3FC);
                    fn_1_50460();
                    lbl_1_bss_1168[0] = 4;
                    Hu3DModelAttrSet(lbl_1_bss_111E[0], 1);
                    lbl_1_bss_F3C[0] = 0;
                    lbl_1_bss_C44 = 1;
                    lbl_1_bss_12A8[0] = 0;
                    fn_1_4FFEC();
                    *(s16 *)&lbl_1_bss_12A8[1] = 1;
                    HuAudSStreamVolSet(0, 0x7F, 0x1F4);
                }
                if (lbl_1_bss_E98 == 1) {
                    Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f, 322.0f + pos.y, 100.0f + pos.z);
                } else if (lbl_1_bss_E98 == 2) {
                    Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f - 80.0f + 160.0f * (f32) arg0->g.unk1A4, 322.0f + pos.y, 100.0f + pos.z);
                } else if (lbl_1_bss_E98 == 3) {
                    Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 50.0f - 160.0f + 160.0f * (f32) arg0->g.unk1A4, 322.0f + pos.y, 100.0f + pos.z);
                }
                break;
            case 4:
                if (lbl_1_bss_F3C[0] != 0) {
                    if (lbl_1_bss_E98 != 1) {
                        if (lbl_1_bss_E98 == 2) {
                            if (arg0->g.unk1A4 == 0) {
                                lbl_1_bss_E68[0].x = 80.0f + (-50.0f + pos.x);
                                lbl_1_bss_E68[0].y = 370.0f + pos.y;
                                lbl_1_bss_E68[0].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                                fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                            } else {
                                lbl_1_bss_E68[0].x = -50.0f + pos.x - 80.0f;
                                lbl_1_bss_E68[0].y = 370.0f + pos.y;
                                lbl_1_bss_E68[0].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                                fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                            }
                        } else if (lbl_1_bss_E98 == 3) {
                            if (arg0->g.unk1A4 == 0) {
                                lbl_1_bss_E68[0].x = -50.0f + pos.x;
                                lbl_1_bss_E68[0].y = 370.0f + pos.y;
                                lbl_1_bss_E68[0].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                                fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                                lbl_1_bss_E68[1].x = 160.0f + (-50.0f + pos.x);
                                lbl_1_bss_E68[1].y = 370.0f + pos.y;
                                lbl_1_bss_E68[1].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                                fn_1_4F144(1, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                            } else if (arg0->g.unk1A4 == 1) {
                                lbl_1_bss_E68[0].x = -50.0f + pos.x - 160.0f;
                                lbl_1_bss_E68[0].y = 370.0f + pos.y;
                                lbl_1_bss_E68[0].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                                fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                                lbl_1_bss_E68[1].x = 160.0f + (-50.0f + pos.x);
                                lbl_1_bss_E68[1].y = 370.0f + pos.y;
                                lbl_1_bss_E68[1].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                                fn_1_4F144(1, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                            } else {
                                lbl_1_bss_E68[0].x = -50.0f + pos.x - 160.0f;
                                lbl_1_bss_E68[0].y = 370.0f + pos.y;
                                lbl_1_bss_E68[0].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                                fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                                lbl_1_bss_E68[1].x = -50.0f + pos.x;
                                lbl_1_bss_E68[1].y = 370.0f + pos.y;
                                lbl_1_bss_E68[1].z = pos.z;
                                Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                                lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                                lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                                lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                                fn_1_4F144(1, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                            }
                        }
                    }
                    lbl_1_bss_113C = 0;
                    lbl_1_bss_F3C[1] = 0;
                    lbl_1_bss_F14[0] = 2880.0f;
                    lbl_1_bss_F14[1] = 0.0f;
                    lbl_1_bss_1168[0] = 5;
                } else {
                    if (lbl_1_bss_E98 == 1) {
                        lbl_1_bss_E68[0].x = -50.0f + pos.x;
                        lbl_1_bss_E68[0].y = 370.0f + pos.y;
                        lbl_1_bss_E68[0].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                        fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                    } else if (lbl_1_bss_E98 == 2) {
                        lbl_1_bss_E68[0].x = -50.0f + pos.x - 80.0f;
                        lbl_1_bss_E68[0].y = 370.0f + pos.y;
                        lbl_1_bss_E68[0].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                        fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                        lbl_1_bss_E68[1].x = 80.0f + (-50.0f + pos.x);
                        lbl_1_bss_E68[1].y = 370.0f + pos.y;
                        lbl_1_bss_E68[1].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                        fn_1_4F144(1, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                    } else if (lbl_1_bss_E98 == 3) {
                        lbl_1_bss_E68[0].x = -50.0f + pos.x - 160.0f;
                        lbl_1_bss_E68[0].y = 370.0f + pos.y;
                        lbl_1_bss_E68[0].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[0], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_548[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_548[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[0].z;
                        fn_1_4F144(0, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                        lbl_1_bss_E68[1].x = -50.0f + pos.x;
                        lbl_1_bss_E68[1].y = 370.0f + pos.y;
                        lbl_1_bss_E68[1].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[1], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_568[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_568[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[1].z;
                        fn_1_4F144(1, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                        lbl_1_bss_E68[2].x = 160.0f + (-50.0f + pos.x);
                        lbl_1_bss_E68[2].y = 370.0f + pos.y;
                        lbl_1_bss_E68[2].z = pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_E68[2], 1, &lbl_1_bss_E54);
                        lbl_1_bss_E9C[0].x = lbl_1_data_588[arg0->g.curPlayer][0] - 2.8f;
                        lbl_1_bss_E9C[0].y = lbl_1_data_588[arg0->g.curPlayer][1] - 2.5f;
                        lbl_1_bss_E9C[0].z = lbl_1_bss_E68[2].z;
                        fn_1_4F144(2, lbl_1_bss_E54, lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                    }
                    lbl_1_bss_F3C[1] = 0;
                    lbl_1_bss_F14[0] = 2880.0f;
                    lbl_1_bss_F14[1] = 0.0f;
                    lbl_1_bss_1168[0] = 2;
                }
                break;
            case 5:
                if (lbl_1_bss_F14[0] == 2880.0f) {
                    fn_1_8D04(0x40C, (lbl_1_bss_E98 == 1) ? lbl_1_bss_1080[0] : lbl_1_bss_1080[1], 1);
                }
                fn_1_8D04(0x840C, (lbl_1_bss_E98 == 1) ? lbl_1_bss_1080[0] : lbl_1_bss_1080[1], 1);
                lbl_1_bss_F14[0] -= (lbl_1_bss_F14[0] < 1080.0f) ? 108.0f : (lbl_1_bss_F14[0] < 1800.0f) ? 72.0f : (lbl_1_bss_F14[0] < 2160.0f) ? 36.0f : 18.0f;
                if (lbl_1_bss_E98 == 1) {
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                } else if (lbl_1_bss_E98 == 2) {
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                } else if (lbl_1_bss_E98 == 3) {
                    Hu3DModelRotSet(lbl_1_bss_1080[0], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    Hu3DModelRotSet(lbl_1_bss_1080[1], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                    Hu3DModelRotSet(lbl_1_bss_1080[2], 90.0f, -lbl_1_bss_F14[0], 0.0f);
                }
                if (lbl_1_bss_F14[0] < 2160.0f) {
                    lbl_1_bss_5E = (lbl_1_bss_5E >= 10) ? lbl_1_bss_5E - 10 : 0;
                    if ((player->flags & 0x1000) == 0) {
                        fn_1_305B4(arg0, lbl_1_bss_5E);
                    }
                    lbl_1_bss_113C += 0x1E;
                    if (lbl_1_bss_113C > 0xBB8) {
                        lbl_1_bss_113C = 0xBB8;
                    }
                    if (lbl_1_bss_E98 == 1) {
                        lbl_1_bss_F14[2] = -50.0f + pos.x;
                    } else if (lbl_1_bss_E98 == 2) {
                        if (arg0->g.unk1A4 == 0) {
                            lbl_1_bss_F14[2] = -50.0f + pos.x - 80.0f;
                        } else {
                            lbl_1_bss_F14[2] = 80.0f + (-50.0f + pos.x);
                        }
                    } else if (lbl_1_bss_E98 == 3) {
                        if (arg0->g.unk1A4 == 0) {
                            lbl_1_bss_F14[2] = -50.0f + pos.x - 160.0f;
                        } else if (arg0->g.unk1A4 == 1) {
                            lbl_1_bss_F14[2] = -50.0f + pos.x;
                        } else {
                            lbl_1_bss_F14[2] = 160.0f + (-50.0f + pos.x);
                        }
                    }
                    Hu3DModelPosSet(lbl_1_bss_1080[arg0->g.unk1A4], lbl_1_bss_F14[2], 370.0f + pos.y + (f32) lbl_1_bss_113C, pos.z);
                    lbl_1_bss_F14[1] += 0.0125f;
                    if (lbl_1_bss_F14[1] > 0.35f) {
                        lbl_1_bss_F14[1] = 0.35f;
                    }
                    if (lbl_1_bss_E98 != 1) {
                        if (lbl_1_bss_E98 == 2) {
                            fn_1_4F1EC(0, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[lbl_1_bss_F3C[8]], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[lbl_1_bss_F3C[8]], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                        } else if (lbl_1_bss_E98 == 3) {
                            fn_1_4F1EC(0, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[0], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[lbl_1_bss_F3C[8]], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[lbl_1_bss_F3C[8]], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                            fn_1_4F1EC(1, &pos);
                            fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_E68[1], pos.x, pos.y);
                            Hu3DModelPosSetV(lbl_1_bss_1080[lbl_1_bss_F3C[9]], lbl_1_bss_E9C);
                            Hu3DModelScaleSet(lbl_1_bss_1080[lbl_1_bss_F3C[9]], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1], 0.5f - lbl_1_bss_F14[1]);
                        }
                    }
                    lbl_1_bss_F3C[1]++;
                    if (lbl_1_bss_F3C[1] > 0x28) {
                        Hu3DLLightKill(lbl_1_bss_1080[0], lbl_1_bss_1056[0]);
                        Hu3DModelKill(lbl_1_bss_1080[0]);
                        if (player->unk38 != -1) {
                            Hu3DLLightKill(lbl_1_bss_1080[1], lbl_1_bss_1056[1]);
                            Hu3DModelKill(lbl_1_bss_1080[1]);
                            if (player->unk3C != -1) {
                                Hu3DLLightKill(lbl_1_bss_1080[2], lbl_1_bss_1056[2]);
                                Hu3DModelKill(lbl_1_bss_1080[2]);
                            }
                        }
                        Hu3DLLightKill(lbl_1_bss_111E[0], lbl_1_bss_1056[5]);
                        Hu3DModelKill(lbl_1_bss_111E[0]);
                        if (player->slot[arg0->g.unk1A4] == 0) {
                            lbl_1_bss_1168[0] = 0xA;
                        } else if (player->slot[arg0->g.unk1A4] == 1) {
                            lbl_1_bss_1168[0] = 6;
                        } else if (player->slot[arg0->g.unk1A4] == 2) {
                            lbl_1_bss_1168[0] = 7;
                        }
                        Hu3DModelAttrSet(lbl_1_bss_5C, 1);
                        Hu3DLayerHookSet(0xF, NULL);
                        if (lbl_1_bss_F3C[0] != 0) {
                            slots[0] = player->unk34;
                            slots[1] = player->unk38;
                            slots[2] = player->unk3C;
                            if (arg0->g.unk1A4 == 0) {
                                slots[0] = slots[1];
                                slots[1] = slots[2];
                                slots[2] = -1;
                            } else if (arg0->g.unk1A4 == 1) {
                                slots[1] = slots[2];
                                slots[2] = -1;
                            } else if (arg0->g.unk1A4 == 2) {
                                slots[2] = -1;
                            }
                            fn_1_304D8(arg0, slots);
                        }
                    }
                }
                break;
            case 6:
                if (fn_1_21CA4(0, arg0) != 0) {
                    lbl_1_bss_1168[0] = 0xB;
                }
                break;
            case 7:
                if (fn_1_21CA4(1, arg0) != 0) {
                    lbl_1_bss_1168[0] = 8;
                }
                break;
            case 8:
                if (fn_1_227A4(1, arg0) != 0) {
                    lbl_1_bss_1168[0] = 9;
                }
                break;
            case 9:
                if (fn_1_21CA4(-1, arg0) != 0) {
                    lbl_1_bss_1168[0] = 0xB;
                }
                break;
            case 10:
                if (fn_1_258E4(arg0) != 0) {
                    lbl_1_bss_1168[0] = 0xB;
                }
                break;
            case 11:
                if (arg0->g.unk1A4 == 0) {
                    player->unk34 = player->unk38;
                    player->unk38 = player->unk3C;
                    player->unk3C = -1;
                } else if (arg0->g.unk1A4 == 1) {
                    player->unk38 = player->unk3C;
                    player->unk3C = -1;
                } else if (arg0->g.unk1A4 == 2) {
                    player->unk3C = -1;
                }
                fn_1_2FFAC(arg0);
                player->flags |= 0x20;
                lbl_1_bss_1168[0] = 0;
                ret = 1;
                break;
        }
    }
    return ret;
}

#define CARD_ROT_INIT(a, b, c) \
    { \
        Vec init = { a, b, c }; \
        Vec *q = &init; \
        rot = *q; \
    }

// VARS OK: flagged spot is the chained init `i = n = 0` (orig li r23; mr r30,r23 vs ours li r30; mr r21,r30): same two
// variables, only the register numbers of the pair differ.
s32 fn_1_227A4(s32 arg0, CARDWORK *arg1) {
    s32 ret = 0;
    CARDPLAYER *player = &arg1->player[arg1->g.idx[arg1->g.curPlayer]];
    char names[3][6] = { "ro000", "ro002", "ro001" };
    f32 scale;
    Vec rot;
    Vec out;
    s32 cnt[3];
    Vec pos;
    CARDPLAYER *other;
    HSFMATERIAL *mat;
    s32 slot;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    s32 mdl;
    s32 rnd;

    if (arg0 == 0) {
        pos = lbl_1_bss_BF4;
        scale = lbl_1_bss_C00;
    } else {
        fn_1_9DA8(&pos, arg1);
        pos.x += -50.0f;
        pos.y += 400.0f;
        scale = 0.7f;
    }
    switch (lbl_1_bss_1168[1]) {
        case 0:
            lbl_1_bss_BF0 = lbl_1_bss_BEC = -1;
            mdl = (arg0 == 0) ? 0x42 : 0x45;
            lbl_1_bss_1050[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
            Hu3DModelPosSetV(lbl_1_bss_1050[0], &pos);
            CARD_ROT_INIT(90.0f, 0.0f, -4.0f);
            fn_1_25444(&rot, &out);
            Hu3DModelRotSetV(lbl_1_bss_1050[0], &out);
            Hu3DModelScaleSet(lbl_1_bss_1050[0], scale, 1.0f, scale);
            Hu3DModelLayerSet(lbl_1_bss_1050[0], 2);
            lbl_1_bss_1050[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl + 1], 0x10000000, HEAP_MODEL));
            Hu3DModelPosSetV(lbl_1_bss_1050[1], &pos);
            CARD_ROT_INIT(90.0f, -10.0f, -4.0f);
            fn_1_25444(&rot, &out);
            Hu3DModelRotSetV(lbl_1_bss_1050[1], &out);
            Hu3DModelScaleSet(lbl_1_bss_1050[1], scale, 1.0f, scale);
            Hu3DModelLayerSet(lbl_1_bss_1050[1], 2);
            if (arg0 == 0) {
                lbl_1_bss_1050[2] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x44], 0x10000000, HEAP_MODEL));
                Hu3DModelPosSetV(lbl_1_bss_1050[2], &pos);
                CARD_ROT_INIT(90.0f, 0.0f, -4.0f);
                fn_1_25444(&rot, &out);
                Hu3DModelRotSetV(lbl_1_bss_1050[2], &out);
                Hu3DModelScaleSet(lbl_1_bss_1050[2], scale, 1.0f, scale);
                Hu3DModelLayerSet(lbl_1_bss_1050[2], 2);
            }
            Hu3DModelCameraSet(lbl_1_bss_1050[0], 1);
            Hu3DModelCameraSet(lbl_1_bss_1050[1], 1);
            if (arg0 == 0) {
                Hu3DModelCameraSet(lbl_1_bss_1050[2], 1);
            }
            k = i = 0;
            for (; i < 4; i++) {
                j = GwPlayerConf[i].charNo;
                if (player->charNo != j) {
                    Hu3DAnimCreate(HuDataReadNum(lbl_1_data_B0[j + 0x47], 0x10000000), lbl_1_bss_1050[1], names[k]);
                    lbl_1_bss_E8C[k] = j;
                    k++;
                }
            }
            lbl_1_bss_1056[0x12] = Hu3DLLightCreate(lbl_1_bss_1050[0], pos.x, pos.y, pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
            Hu3DLLightStaticSet(lbl_1_bss_1050[0], lbl_1_bss_1056[0x12], 1);
            Hu3DLLightInfinitytSet(lbl_1_bss_1050[0], lbl_1_bss_1056[0x12]);
            lbl_1_bss_1056[0x13] = Hu3DLLightCreate(lbl_1_bss_1050[1], pos.x, pos.y, pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
            Hu3DLLightStaticSet(lbl_1_bss_1050[1], lbl_1_bss_1056[0x13], 1);
            Hu3DLLightInfinitytSet(lbl_1_bss_1050[1], lbl_1_bss_1056[0x13]);
            if (arg0 == 0) {
                lbl_1_bss_1056[0x14] = Hu3DLLightCreate(lbl_1_bss_1050[2], pos.x, pos.y, pos.z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                Hu3DLLightStaticSet(lbl_1_bss_1050[2], lbl_1_bss_1056[0x14], 1);
                Hu3DLLightInfinitytSet(lbl_1_bss_1050[2], lbl_1_bss_1056[0x14]);
            }
            if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].type == 0) {
                fn_1_502E0(0x12);
            }
            lbl_1_bss_F3C[0] = 0;
            lbl_1_bss_F3C[1] = 0;
            if (arg0 == 0) {
                lbl_1_bss_1168[1] = 0x63;
            } else {
                lbl_1_bss_1168[1]++;
            }
            HuAudFXPlay(0x2FF);
            // fallthrough
        case 1:
            if (lbl_1_bss_F3C[0] == 0) {
                CARD_ROT_INIT(90.0f, -10.0f, -4.0f);
                rot.y -= (f32)lbl_1_bss_F3C[1];
                fn_1_25444(&rot, &out);
                Hu3DModelRotSetV(lbl_1_bss_1050[1], &out);
                lbl_1_bss_F3C[1] = (lbl_1_bss_F3C[1] < 0x159) ? lbl_1_bss_F3C[1] + 0xF : 0;
                fn_1_25518(arg1->g.idx[arg1->g.curPlayer]);
                if (HuPadBtnDown[arg1->g.idx[arg1->g.curPlayer]] & 0x100) {
                    lbl_1_bss_F3C[0] = 1;
                    lbl_1_bss_F3C[2] = 0xF;
                    HuAudFXPlay(0x301);
                }
            } else {
                CARD_ROT_INIT(90.0f, -10.0f, -4.0f);
                rot.y -= (f32)lbl_1_bss_F3C[1];
                fn_1_25444(&rot, &out);
                Hu3DModelRotSetV(lbl_1_bss_1050[1], &out);
                lbl_1_bss_F3C[1] = (lbl_1_bss_F3C[1] < 0x168 - lbl_1_bss_F3C[2]) ? lbl_1_bss_F3C[1] + lbl_1_bss_F3C[2] : lbl_1_bss_F3C[1] + (lbl_1_bss_F3C[2] - 0x168);
                if (lbl_1_bss_F3C[2] == 0) {
                    lbl_1_bss_F3C[0] = -1;
                } else {
                    lbl_1_bss_F3C[2]--;
                }
            }
            if (lbl_1_bss_F3C[0] == -1) {
                fn_1_50460();
                if (lbl_1_bss_F3C[1] >= 0x37 && lbl_1_bss_F3C[1] <= 0xAA) {
                    arg1->g.unk1A8 = lbl_1_bss_E8C[1];
                } else if (lbl_1_bss_F3C[1] >= 0xAF && lbl_1_bss_F3C[1] <= 0x122) {
                    arg1->g.unk1A8 = lbl_1_bss_E8C[2];
                } else {
                    arg1->g.unk1A8 = lbl_1_bss_E8C[0];
                }
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[1] = (arg0 != 0) ? 2 : 3;
                mat = Hu3DData[lbl_1_bss_1050[1]].hsf->material;
                for (m = 0; m < 3; m++) {
                    if (arg1->g.unk1A8 != lbl_1_bss_E8C[m]) {
                        for (i = 0; i < 4; i++) {
                            if (lbl_1_bss_E8C[m] == arg1->player[i].charNo) {
                                mat->color[0] = 0x50;
                                mat->color[1] = 0x50;
                                mat->color[2] = 0x50;
                            }
                        }
                    }
                    mat++;
                }
            }
            break;
        case 2:
            lbl_1_bss_F3C[0]++;
            if (lbl_1_bss_F3C[0] == 0x3C) {
                mdl = fn_1_3ED3C(2, pos);
                lbl_1_bss_E9C[0].x = 2.0f;
                lbl_1_bss_E9C[0].y = 2.0f;
                lbl_1_bss_E9C[0].z = 2.0f;
                fn_1_3F6B0(2, mdl, lbl_1_bss_E9C[0]);
            }
            if (lbl_1_bss_F3C[0] > 0x46) {
                Hu3DAnimModelKill(lbl_1_bss_1050[1]);
                Hu3DModelKill(lbl_1_bss_1050[0]);
                Hu3DModelKill(lbl_1_bss_1050[1]);
                Hu3DLLightKill(lbl_1_bss_1050[0], lbl_1_bss_1056[0x12]);
                Hu3DLLightKill(lbl_1_bss_1050[1], lbl_1_bss_1056[0x13]);
                lbl_1_bss_1168[1] = 0;
                ret = 1;
            }
            break;
        case 3:
            i = 0;
            while (1) {
                if (arg1->g.unk1A8 == arg1->player[arg1->g.idx[i]].charNo) {
                    break;
                }
                i++;
            }
            lbl_1_bss_F3C[0] = i;
            other =&arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]];
            cnt[0] = other->unk44;
            cnt[1] = other->unk48;
            cnt[2] = other->unk4C;
            lbl_1_bss_F3C[1] = cnt[0] + (cnt[1] + cnt[2]);
            if (lbl_1_bss_F3C[1] <= 1) {
                if (lbl_1_bss_F3C[1] != 0) {
                    fn_1_4149C(arg1->g.idx[lbl_1_bss_F3C[0]]);
                }
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_102A[0] = -1;
                lbl_1_bss_1168[1] = 8;
            } else {
                for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                    rnd = frandmod(3);
                    if (rnd == 0) {
                        if (cnt[0] > 0) {
                            lbl_1_bss_C50[i] = 0;
                            cnt[0]--;
                        } else if (cnt[1] > 0) {
                            lbl_1_bss_C50[i] = 1;
                            cnt[1]--;
                        } else {
                            lbl_1_bss_C50[i] = 2;
                            cnt[2]--;
                        }
                    } else if (rnd == 1) {
                        if (cnt[1] > 0) {
                            lbl_1_bss_C50[i] = 1;
                            cnt[1]--;
                        } else if (cnt[2] > 0) {
                            lbl_1_bss_C50[i] = 2;
                            cnt[2]--;
                        } else {
                            lbl_1_bss_C50[i] = 0;
                            cnt[0]--;
                        }
                    } else {
                        if (cnt[2] > 0) {
                            lbl_1_bss_C50[i] = 2;
                            cnt[2]--;
                        } else if (cnt[0] > 0) {
                            lbl_1_bss_C50[i] = 0;
                            cnt[0]--;
                        } else {
                            lbl_1_bss_C50[i] = 1;
                            cnt[1]--;
                        }
                    }
                }
                lbl_1_bss_F14[1] = 360.0f / (f32)lbl_1_bss_F3C[1];
                lbl_1_bss_E9C[0].x = lbl_1_data_528[lbl_1_bss_F3C[0]][0] - 12.0f;
                lbl_1_bss_E9C[0].y = lbl_1_data_528[lbl_1_bss_F3C[0]][1] - 13.0f;
                lbl_1_bss_E9C[0].z = 100.0f + pos.z;
                for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                    mdl = (lbl_1_bss_C50[i] == 0) ? 0x21 : (lbl_1_bss_C50[i] == 1) ? 0x22 : 0x23;
                    lbl_1_bss_102A[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[mdl], 0x10000000, HEAP_MODEL));
                    Hu3DModelCameraSet(lbl_1_bss_102A[i], 1);
                    CARD_ROT_INIT(90.0f, 0.0f, -4.0f);
                    fn_1_25444(&rot, &out);
                    Hu3DModelRotSetV(lbl_1_bss_102A[i], &out);
                    Hu3DModelScaleSet(lbl_1_bss_102A[i], 0.13f * scale, 0.13f * scale, 0.13f * scale);
                    Hu3DModelAttrSet(lbl_1_bss_102A[i], 1);
                    Hu3DCamera[1] = Hu3DCamera[0];
                    Hu3DModelLayerSet(lbl_1_bss_102A[i], 7);
                    Hu3DModelCameraSet(lbl_1_bss_102A[i], 2);
                    lbl_1_bss_C98[i] = pos;
                    lbl_1_bss_C98[i].z += 100.0f;
                    lbl_1_bss_C98[i].x += 155.0f * scale * sin(3.141592653589793 * (lbl_1_bss_F14[1] * (f32)i) / 180.0);
                    lbl_1_bss_C98[i].y += 155.0f * scale * cos(3.141592653589793 * (lbl_1_bss_F14[1] * (f32)i) / 180.0);
                    lbl_1_bss_C98[i].x += 7.0f;
                    lbl_1_bss_1056[i] = Hu3DLLightCreate(lbl_1_bss_102A[i], lbl_1_bss_C98[i].x, lbl_1_bss_C98[i].y, lbl_1_bss_C98[i].z, 0.0f, 0.0f, -1.0f, 0x80, 0x80, 0x80);
                    Hu3DLLightStaticSet(lbl_1_bss_102A[i], lbl_1_bss_1056[i], 1);
                    Hu3DLLightInfinitytSet(lbl_1_bss_102A[i], lbl_1_bss_1056[i]);
                    Hu3D3Dto2D(&lbl_1_bss_C98[i], 1, &lbl_1_bss_D70[i]);
                    fn_1_4F144(i, lbl_1_bss_E9C[0], lbl_1_bss_D70[i], 0x28, 0.0f, 0x21);
                }
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_F14[2] = 0.13f * scale;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 4:
            lbl_1_bss_F14[2] += 0.02f * scale;
            if (lbl_1_bss_F14[2] > 0.2f * scale) {
                lbl_1_bss_F14[2] = 0.2f * scale;
            }
            for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                fn_1_4F1EC(i, &pos);
                fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_C98[i], pos.x, pos.y);
                Hu3DModelPosSetV(lbl_1_bss_102A[i], lbl_1_bss_E9C);
                Hu3DModelAttrReset(lbl_1_bss_102A[i], 1);
                Hu3DModelScaleSet(lbl_1_bss_102A[i], lbl_1_bss_F14[2], lbl_1_bss_F14[2], lbl_1_bss_F14[2]);
            }
            lbl_1_bss_F3C[2]++;
            if (lbl_1_bss_F3C[2] > 0x32) {
                lbl_1_bss_F3C[2] = 1;
                lbl_1_bss_F3C[3] = 0;
                lbl_1_bss_F14[2] = 0.0f;
                lbl_1_bss_1168[1]++;
                HuAudFXPlay(0x2FF);
            }
            break;
        case 5:
            lbl_1_bss_F14[2] += lbl_1_bss_F14[1] / 10.0f;
            if (lbl_1_bss_F14[2] > 360.0f) {
                lbl_1_bss_F14[2] = lbl_1_bss_F14[1] / 10.0f;
                lbl_1_bss_F3C[2] = 1;
            }
            if (lbl_1_bss_F14[2] > lbl_1_bss_F14[1] * (f32)lbl_1_bss_F3C[2]) {
                if (lbl_1_bss_F3C[3] != 0) {
                    slot = 0;
                    while (1) {
                        if (arg1->g.idx[slot] == arg1->g.idx[lbl_1_bss_F3C[0]]) {
                            break;
                        }
                        slot++;
                    }
                    for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                        if (i == lbl_1_bss_F3C[1] - lbl_1_bss_F3C[2]) {
                            lbl_1_bss_E9C[0].x = lbl_1_data_528[arg1->g.curPlayer][0] - 12.0f;
                            lbl_1_bss_E9C[0].y = lbl_1_data_528[arg1->g.curPlayer][1] - 13.0f;
                            if (lbl_1_bss_C50[i] == 0) {
                                player->unk44++;
                                arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk44--;
                            } else if (lbl_1_bss_C50[i] == 1) {
                                player->unk48++;
                                arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk48--;
                            } else if (lbl_1_bss_C50[i] == 2) {
                                player->unk4C++;
                                arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk4C--;
                            }
                            player->unk40 = player->unk44 + (player->unk48 * 2 + player->unk4C * -1);
                            arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk40 = arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk44 + (arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk48 * 2 + arg1->player[arg1->g.idx[lbl_1_bss_F3C[0]]].unk4C * -1);
                            lbl_1_bss_BEC = arg1->g.idx[lbl_1_bss_F3C[0]];
                            lbl_1_bss_BF0 = lbl_1_bss_C50[i];
                        } else {
                            lbl_1_bss_E9C[0].x = lbl_1_data_528[slot][0] - 12.0f;
                            lbl_1_bss_E9C[0].y = lbl_1_data_528[slot][1] - 13.0f;
                        }
                        lbl_1_bss_E9C[0].z = 100.0f + pos.z;
                        Hu3D3Dto2D(&lbl_1_bss_C98[i], 1, &lbl_1_bss_D70[i]);
                        fn_1_4F144(i, lbl_1_bss_D70[i], lbl_1_bss_E9C[0], 0x28, 0.0f, 0x21);
                    }
                    lbl_1_bss_F14[2] = 0.0f;
                    lbl_1_bss_1168[1]++;
                    break;
                }
                lbl_1_bss_F3C[2]++;
            }
            for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                lbl_1_bss_C98[i] = pos;
                lbl_1_bss_C98[i].z += 100.0f;
                lbl_1_bss_C98[i].x += 155.0f * scale * sin(3.141592653589793 * (lbl_1_bss_F14[2] + lbl_1_bss_F14[1] * (f32)i) / 180.0);
                lbl_1_bss_C98[i].y += 155.0f * scale * cos(3.141592653589793 * (lbl_1_bss_F14[2] + lbl_1_bss_F14[1] * (f32)i) / 180.0);
                lbl_1_bss_C98[i].x += 7.0f;
                Hu3DModelPosSetV(lbl_1_bss_102A[i], &lbl_1_bss_C98[i]);
            }
            if (lbl_1_bss_F3C[3] == 0) {
                if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].type == 0) {
                    fn_1_502E0(0x12);
                }
                fn_1_25518(arg1->g.idx[arg1->g.curPlayer]);
                if (HuPadBtnDown[arg1->g.idx[arg1->g.curPlayer]] & 0x100) {
                    fn_1_50460();
                    lbl_1_bss_F3C[3] = 1;
                    HuAudFXPlay(0x301);
                }
            }
            break;
        case 6:
            lbl_1_bss_F14[2] += 5.0f;
            if (lbl_1_bss_F14[2] > 180.0f) {
                lbl_1_bss_F14[2] = 180.0f;
                lbl_1_bss_F14[3] = 0.2f * scale;
                lbl_1_bss_F3C[2] = 0;
                lbl_1_bss_1168[1]++;
            }
            CARD_ROT_INIT(90.0f, 0.0f, -4.0f);
            rot.y += lbl_1_bss_F14[2];
            fn_1_25444(&rot, &out);
            Hu3DModelRotSetV(lbl_1_bss_1050[2], &out);
            break;
        case 7:
            if (lbl_1_bss_F3C[2] >= 0x1E) {
                lbl_1_bss_F14[3] -= 0.02f * scale;
                if (lbl_1_bss_F14[3] < 0.13f * scale) {
                    lbl_1_bss_F14[3] = 0.13f * scale;
                }
            }
            for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                fn_1_4F1EC(i, &pos);
                fn_1_4EDB8(lbl_1_bss_E9C, lbl_1_bss_C98[i], pos.x, pos.y);
                Hu3DModelPosSetV(lbl_1_bss_102A[i], lbl_1_bss_E9C);
                Hu3DModelScaleSet(lbl_1_bss_102A[i], lbl_1_bss_F14[3], lbl_1_bss_F14[3], lbl_1_bss_F14[3]);
            }
            lbl_1_bss_F3C[2]++;
            if (lbl_1_bss_F3C[2] > 0x28) {
                lbl_1_bss_F3C[2] = 0;
                if (lbl_1_bss_BF0 >= 0) {
                    if (lbl_1_bss_BF0 != 2) {
                        Hu3DMotionShiftSet(lbl_1_bss_468[arg1->g.idx[arg1->g.curPlayer]], lbl_1_bss_430[arg1->g.idx[arg1->g.curPlayer]][0], 0.0f, 10.0f, 0);
                        Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_BEC], lbl_1_bss_430[lbl_1_bss_BEC][1], 0.0f, 10.0f, 0);
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 0) {
                            lbl_1_bss_20[1] = 0x1F6;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 1) {
                            lbl_1_bss_20[1] = 0x1E2;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 2) {
                            lbl_1_bss_20[1] = 0x25A;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 3) {
                            lbl_1_bss_20[1] = 0x2AA;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 4) {
                            lbl_1_bss_20[1] = 0x282;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 5) {
                            lbl_1_bss_20[1] = 0x1BA;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 6) {
                            lbl_1_bss_20[1] = 0x296;
                        }
                        fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg1->g.idx[arg1->g.curPlayer]], 1);
                        lbl_1_bss_20[1] = 0;
                    } else {
                        Hu3DMotionShiftSet(lbl_1_bss_468[arg1->g.idx[arg1->g.curPlayer]], lbl_1_bss_430[arg1->g.idx[arg1->g.curPlayer]][1], 0.0f, 10.0f, 0);
                        Hu3DMotionShiftSet(lbl_1_bss_468[lbl_1_bss_BEC], lbl_1_bss_430[lbl_1_bss_BEC][0], 0.0f, 10.0f, 0);
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 0) {
                            lbl_1_bss_20[1] = 0x200;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 1) {
                            lbl_1_bss_20[1] = 0x1EC;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 2) {
                            lbl_1_bss_20[1] = 0x264;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 3) {
                            lbl_1_bss_20[1] = 0x2B4;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 4) {
                            lbl_1_bss_20[1] = 0x28C;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 5) {
                            lbl_1_bss_20[1] = 0x1C4;
                        }
                        if (GwPlayerConf[arg1->g.idx[arg1->g.curPlayer]].charNo == 6) {
                            lbl_1_bss_20[1] = 0x2A0;
                        }
                        fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[arg1->g.idx[arg1->g.curPlayer]], 1);
                        lbl_1_bss_20[1] = 0;
                    }
                    HuAudFXPlay(8);
                }
                fn_1_2FFAC(arg1);
                lbl_1_bss_1168[1]++;
            }
            break;
        case 8:
            lbl_1_bss_F3C[2]++;
            if (lbl_1_bss_F3C[2] == 1) {
                for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                    Hu3DModelAttrSet(lbl_1_bss_102A[i], 1);
                }
            }
            if (lbl_1_bss_F3C[2] == 0x14) {
                if (lbl_1_bss_BF0 == 1) {
                    HuAudFXPlay(8);
                }
                Hu3DModelAttrReset(lbl_1_bss_BE8, 1);
                fn_1_3FD5C();
            }
            if (lbl_1_bss_F3C[2] > 0x1E) {
                Hu3DAnimModelKill(lbl_1_bss_1050[1]);
                Hu3DModelKill(lbl_1_bss_1050[0]);
                Hu3DModelKill(lbl_1_bss_1050[1]);
                Hu3DModelKill(lbl_1_bss_1050[2]);
                if (lbl_1_bss_102A[0] != -1) {
                    for (i = 0; i < lbl_1_bss_F3C[1]; i++) {
                        Hu3DLLightKill(lbl_1_bss_1050[0], lbl_1_bss_1056[i]);
                        Hu3DModelKill(lbl_1_bss_102A[i]);
                    }
                    ret = 1;
                } else {
                    ret = (lbl_1_bss_F3C[1] != 0) ? 1 : 2;
                }
                Hu3DLLightKill(lbl_1_bss_1050[0], lbl_1_bss_1056[0x12]);
                Hu3DLLightKill(lbl_1_bss_1050[1], lbl_1_bss_1056[0x13]);
                Hu3DLLightKill(lbl_1_bss_1050[2], lbl_1_bss_1056[0x14]);
                lbl_1_bss_1168[1] = 0;
            }
            break;
        case 0x63:
            CARD_ROT_INIT(90.0f, -10.0f, -4.0f);
            rot.y -= (f32)lbl_1_bss_F3C[1];
            fn_1_25444(&rot, &out);
            Hu3DModelRotSetV(lbl_1_bss_1050[1], &out);
            lbl_1_bss_F3C[1] = (lbl_1_bss_F3C[1] < 0x159) ? lbl_1_bss_F3C[1] + 0xF : 0;
            if (Hu3DMotionEndCheck(lbl_1_bss_BE8) != 0) {
                Hu3DModelAttrSet(lbl_1_bss_BE8, 1);
                lbl_1_bss_1168[1] = 1;
            }
            break;
    }
    return ret;
}

#define CARD_TILE_MDL(v) \
    ((((v) & 0xF) == 0xF) ? 0xD : (((v) & 0xF) == 0xC) ? 0xE : (((v) & 0xF) == 3) ? 0xF : (((v) & 0xF) == 0xB) ? 0x10 : (((v) & 0xF) == 0xD) ? 0x11 : (((v) & 0xF) == 7) ? 0x12 : (((v) & 0xF) == 0xE) ? 0x13 : (((v) & 0xF) == 0xA) ? 0x14 : (((v) & 0xF) == 9) ? 0x15 : (((v) & 0xF) == 5) ? 0x16 : 0x17)

#define CARD_BLOCKED2(bit, cond) \
    if (cond) { \
        arg0->g.unk1A8 |= (bit); \
    } else if ((lbl_1_bss_8C4[row][col] & 0x700) != 0) { \
        arg0->g.unk1A8 |= (bit); \
    } else { \
        for (i = 0; i < 4; i++) { \
            if (row == arg0->player[i].row && col == arg0->player[i].col) { \
                arg0->g.unk1A8 |= (bit); \
                break; \
            } \
        } \
    }

#define CARD_SPAWN(n, nx, ny, dx, dz) \
    lbl_1_bss_F96[n] = -1; \
    if ((lbl_1_bss_8C4[row + (nx)][col + (ny)] & 0x40) == 0 && (arg0->g.unk1AC & (1 << (n))) != 0) { \
        lbl_1_bss_F96[n] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[CARD_TILE_MDL(lbl_1_bss_8C4[row + (nx)][col + (ny)])], 0x10000000, HEAP_MODEL)); \
        Hu3DModelCameraSet(lbl_1_bss_F96[n], 1); \
        Hu3DModelRotSet(lbl_1_bss_F96[n], 0.0f, 0.0f, 0.0f); \
        Hu3DModelAttrSet(lbl_1_bss_F96[n], 1); \
        pos.x = (dx); \
        pos.y = lbl_1_bss_E68[0].y - 75.0f; \
        pos.z = (dz); \
        Hu3DModelPosSetV(lbl_1_bss_F96[n], &pos); \
        fn_1_3ED3C(0x11, pos); \
    }

s32 fn_1_258E4(CARDWORK *arg0) {
    s32 ret = 0;
    CARDPLAYER *player = &arg0->player[arg0->g.idx[arg0->g.curPlayer]];
    s32 row = player->row;
    s32 col = player->col;
    Vec pos;
    s32 i;

    fn_1_9C74(&pos, row, col, 1, 1);
    switch (lbl_1_bss_1168[1]) {
        case 0:
            pos.x += -50.0f;
            if (fn_1_30FA4(0xB, &pos) != 0) {
                lbl_1_bss_1168[1]++;
                lbl_1_bss_12A8[10] = 0x3C;
                fn_1_4FBC8(arg0, 0xF);
            }
            break;
        case 1:
            lbl_1_bss_111E[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].charNo + 0x50], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_111E[0], 1);
            Hu3DModelRotSet(lbl_1_bss_111E[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelShadowSet(lbl_1_bss_111E[0]);
            arg0->g.unk1A8 = 0;
            row = player->row - 1;
            col = player->col;
            CARD_BLOCKED2(1, row < 0);
            row = player->row + 1;
            col = player->col;
            CARD_BLOCKED2(2, row > arg0->g.boardEnd - 1);
            row = player->row;
            col = player->col - 1;
            CARD_BLOCKED2(4, col < 0);
            row = player->row;
            col = player->col + 1;
            CARD_BLOCKED2(8, col > arg0->g.boardEnd - 1);
            if ((arg0->g.unk1A8 & 1) == 0) {
                pos.z -= 300.0f;
                arg0->g.unk1AC = 0;
            } else if ((arg0->g.unk1A8 & 2) == 0) {
                pos.z += 300.0f;
                arg0->g.unk1AC = 1;
            } else if ((arg0->g.unk1A8 & 4) == 0) {
                pos.x -= 300.0f;
                arg0->g.unk1AC = 2;
            } else if ((arg0->g.unk1A8 & 8) == 0) {
                pos.x += 300.0f;
                arg0->g.unk1AC = 3;
            }
            Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 80.0f, 100.0f + pos.y, 100.0f + pos.z);
            row = player->row;
            col = player->col;
            fn_1_9C74(&pos, row, col, 1, 1);
            pos.x += -50.0f;
            pos.y = 0.0f;
            lbl_1_bss_F86[0] = -1;
            if ((arg0->g.unk1A8 & 1) == 0) {
                lbl_1_bss_E9C[0] = pos;
                lbl_1_bss_E9C[0].z -= 300.0f;
                lbl_1_bss_F86[0] = fn_1_3ED3C(0x12, lbl_1_bss_E9C[0]);
            }
            lbl_1_bss_F86[1] = -1;
            if ((arg0->g.unk1A8 & 2) == 0) {
                lbl_1_bss_E9C[0] = pos;
                lbl_1_bss_E9C[0].z += 300.0f;
                lbl_1_bss_F86[1] = fn_1_3ED3C(0x12, lbl_1_bss_E9C[0]);
            }
            lbl_1_bss_F86[2] = -1;
            if ((arg0->g.unk1A8 & 4) == 0) {
                lbl_1_bss_E9C[0] = pos;
                lbl_1_bss_E9C[0].x -= 300.0f;
                lbl_1_bss_F86[2] = fn_1_3ED3C(0x12, lbl_1_bss_E9C[0]);
            }
            lbl_1_bss_F86[3] = -1;
            if ((arg0->g.unk1A8 & 8) == 0) {
                lbl_1_bss_E9C[0] = pos;
                lbl_1_bss_E9C[0].x += 300.0f;
                lbl_1_bss_F86[3] = fn_1_3ED3C(0x12, lbl_1_bss_E9C[0]);
            }
            lbl_1_bss_1168[1]++;
            break;
        case 2:
            if (GwPlayerConf[arg0->g.idx[arg0->g.curPlayer]].type == 0) {
                fn_1_502E0(0x13);
            }
            fn_1_290BC(arg0->g.idx[arg0->g.curPlayer]);
            if (HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 8) {
                if (arg0->g.unk1AC != 0 && (arg0->g.unk1A8 & 1) == 0) {
                    arg0->g.unk1AC = 0;
                    HuAudFXPlay(0);
                }
            } else if (HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 4) {
                if (arg0->g.unk1AC != 1 && (arg0->g.unk1A8 & 2) == 0) {
                    arg0->g.unk1AC = 1;
                    HuAudFXPlay(0);
                }
            } else if (HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 1) {
                if (arg0->g.unk1AC != 2 && (arg0->g.unk1A8 & 4) == 0) {
                    arg0->g.unk1AC = 2;
                    HuAudFXPlay(0);
                }
            } else if ((HuPadDStkRep[arg0->g.idx[arg0->g.curPlayer]] & 2) && arg0->g.unk1AC != 3 && (arg0->g.unk1A8 & 8) == 0) {
                arg0->g.unk1AC = 3;
                HuAudFXPlay(0);
            }
            if (arg0->g.unk1AC == 0) {
                pos.z -= 300.0f;
            } else if (arg0->g.unk1AC == 1) {
                pos.z += 300.0f;
            } else if (arg0->g.unk1AC == 2) {
                pos.x -= 300.0f;
            } else if (arg0->g.unk1AC == 3) {
                pos.x += 300.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_111E[0], -50.0f + pos.x - 80.0f, 100.0f + pos.y, 100.0f + pos.z);
            if (HuPadBtnDown[arg0->g.idx[arg0->g.curPlayer]] & 0x100) {
                fn_1_50460();
                lbl_1_bss_E68[0].x = pos.x;
                lbl_1_bss_E68[0].y = 75.0f + pos.y;
                lbl_1_bss_E68[0].z = pos.z;
                if (arg0->g.unk1AC == 0) {
                    row = player->row - 1;
                    col = player->col;
                } else if (arg0->g.unk1AC == 1) {
                    row = player->row + 1;
                    col = player->col;
                } else if (arg0->g.unk1AC == 2) {
                    row = player->row;
                    col = player->col - 1;
                } else if (arg0->g.unk1AC == 3) {
                    row = player->row;
                    col = player->col + 1;
                }
                fn_1_28CA8(arg0, row, col);
                arg0->g.unk1AC = 0;
                if (row - 1 >= 0) {
                    fn_1_28CA8(arg0, row - 1, col);
                    lbl_1_bss_8C4[row][col] |= 1;
                    lbl_1_bss_8C4[row - 1][col] |= 2;
                    fn_1_AB64(row - 1, col, lbl_1_bss_8C4[row - 1][col]);
                    if ((lbl_1_bss_8C4[row - 1][col] & 0x700) == 0) {
                        arg0->g.unk1AC |= 1;
                    }
                }
                if (row + 1 <= arg0->g.boardEnd - 1) {
                    fn_1_28CA8(arg0, row + 1, col);
                    lbl_1_bss_8C4[row][col] |= 2;
                    lbl_1_bss_8C4[row + 1][col] |= 1;
                    fn_1_AB64(row + 1, col, lbl_1_bss_8C4[row + 1][col]);
                    if ((lbl_1_bss_8C4[row + 1][col] & 0x700) == 0) {
                        arg0->g.unk1AC |= 2;
                    }
                }
                if (col - 1 >= 0) {
                    fn_1_28CA8(arg0, row, col - 1);
                    lbl_1_bss_8C4[row][col] |= 4;
                    lbl_1_bss_8C4[row][col - 1] |= 8;
                    fn_1_AB64(row, col - 1, lbl_1_bss_8C4[row][col - 1]);
                    if ((lbl_1_bss_8C4[row][col - 1] & 0x700) == 0) {
                        arg0->g.unk1AC |= 4;
                    }
                }
                if (col + 1 <= arg0->g.boardEnd - 1) {
                    fn_1_28CA8(arg0, row, col + 1);
                    lbl_1_bss_8C4[row][col] |= 8;
                    lbl_1_bss_8C4[row][col + 1] |= 4;
                    fn_1_AB64(row, col + 1, lbl_1_bss_8C4[row][col + 1]);
                    if ((lbl_1_bss_8C4[row][col + 1] & 0x700) == 0) {
                        arg0->g.unk1AC |= 8;
                    }
                }
                fn_1_AB64(row, col, lbl_1_bss_8C4[row][col]);
                lbl_1_bss_8C4[row][col] |= 0x50;
                lbl_1_bss_F3C[8] = row;
                lbl_1_bss_F3C[9] = col;
                lbl_1_bss_1168[1]++;
                for (i = 0; i < 4; i++) {
                    if (lbl_1_bss_F86[i] != -1) {
                        fn_1_3F278(0x12, lbl_1_bss_F86[i]);
                    }
                }
                HuAudFXPlay(2);
            }
            break;
        case 3:
            lbl_1_bss_1080[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x68], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_1080[0], 1);
            Hu3DModelRotSet(lbl_1_bss_1080[0], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_1080[0], 0.7f, 1.0f, 0.7f);
            lbl_1_bss_E68[0].y += 5000.0f;
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y, lbl_1_bss_E68[0].z);
            Hu3DModelShadowSet(lbl_1_bss_1080[0]);
            Hu3DModelShadowDispOff(lbl_1_bss_1080[0]);
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_1168[1]++;
            break;
        case 4:
            lbl_1_bss_F14[0] += 100.0f;
            if (lbl_1_bss_F14[0] == 5000.0f) {
                omVibrate(0, 0x11, 0xC, 0);
                omVibrate(1, 0x11, 0xC, 0);
                omVibrate(2, 0x11, 0xC, 0);
                omVibrate(3, 0x11, 0xC, 0);
            }
            if (lbl_1_bss_F14[0] > 5000.0f) {
                lbl_1_bss_F14[0] = 5000.0f;
                Hu3DModelShadowReset(lbl_1_bss_111E[0]);
                Hu3DModelKill(lbl_1_bss_111E[0]);
                lbl_1_bss_F3C[0] = 0x64;
                lbl_1_bss_1168[1]++;
            }
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y - lbl_1_bss_F14[0], lbl_1_bss_E68[0].z);
            if (lbl_1_bss_F14[0] >= 4700.0f) {
                Hu3DModelShadowDispOn(lbl_1_bss_1080[0]);
            }
            if (lbl_1_bss_F14[0] >= 4900.0f) {
                Hu3DModelAttrSet(lbl_1_bss_111E[0], 1);
            }
            break;
        case 5:
            if (lbl_1_bss_F3C[0] == 0x64) {
                fn_1_31AC0(&lbl_1_bss_E68[1], &lbl_1_bss_E68[2]);
                fn_1_8D04(0x428, lbl_1_bss_1080[0], 1);
            }
            if (lbl_1_bss_F3C[0] == 0x37) {
                omVibrate(0, 0xF, 4, 2);
                omVibrate(1, 0xF, 4, 2);
                omVibrate(2, 0xF, 4, 2);
                omVibrate(3, 0xF, 4, 2);
            }
            if (lbl_1_bss_F3C[0] == 0xA) {
                omVibrate(0, 0xA, 6, 6);
                omVibrate(1, 0xA, 6, 6);
                omVibrate(2, 0xA, 6, 6);
                omVibrate(3, 0xA, 6, 6);
            }
            pos.x = lbl_1_bss_E68[1].x + (f32)frandmod(lbl_1_bss_F3C[0]);
            pos.y = lbl_1_bss_E68[1].y + (f32)frandmod(lbl_1_bss_F3C[0]);
            pos.z = lbl_1_bss_E68[1].z + (f32)frandmod(lbl_1_bss_F3C[0]);
            fn_1_31710(&pos);
            pos.x = lbl_1_bss_E68[2].x + (f32)frandmod(lbl_1_bss_F3C[0]);
            pos.y = lbl_1_bss_E68[2].y + (f32)frandmod(lbl_1_bss_F3C[0]);
            pos.z = lbl_1_bss_E68[2].z + (f32)frandmod(lbl_1_bss_F3C[0]);
            fn_1_31788(&pos);
            lbl_1_bss_F3C[0] -= 3;
            if (lbl_1_bss_F3C[0] < 3) {
                fn_1_31710(&lbl_1_bss_E68[1]);
                fn_1_31788(&lbl_1_bss_E68[2]);
                lbl_1_bss_F14[0] = 0.7f;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 6:
            lbl_1_bss_F14[0] += 0.01f;
            if (lbl_1_bss_F14[0] > 0.99f) {
                lbl_1_bss_F14[0] = 0.99f;
                lbl_1_bss_F3C[0] = 0;
                fn_1_F2A8(0, 0, 0);
                lbl_1_bss_1168[1]++;
            }
            Hu3DModelScaleSet(lbl_1_bss_1080[0], lbl_1_bss_F14[0], 1.0f, lbl_1_bss_F14[0]);
            break;
        case 7:
            row = lbl_1_bss_F3C[8];
            col = lbl_1_bss_F3C[9];
            if (lbl_1_bss_F3C[0] == 0) {
                    if ((lbl_1_bss_8C4[row - 1][col] & 0x10) == 0) {
                        if ((arg0->g.unk1AC & 1) != 0) {
                            if (fn_1_F2A8(1, row - 1, col) != 0) {
                                fn_1_F2A8(0, 0, 0);
                                lbl_1_bss_F3C[0]++;
                            }
                        } else {
                            fn_1_F2A8(0, 0, 0);
                            lbl_1_bss_F3C[0]++;
                        }
                    } else {
                        fn_1_F2A8(0, 0, 0);
                        lbl_1_bss_F3C[0]++;
                    }
            } else if (lbl_1_bss_F3C[0] == 1) {
                    if ((lbl_1_bss_8C4[row + 1][col] & 0x10) == 0) {
                        if ((arg0->g.unk1AC & 2) != 0) {
                            if (fn_1_F2A8(1, row + 1, col) != 0) {
                                fn_1_F2A8(0, 0, 0);
                                lbl_1_bss_F3C[0]++;
                            }
                        } else {
                            fn_1_F2A8(0, 0, 0);
                            lbl_1_bss_F3C[0]++;
                        }
                    } else {
                        fn_1_F2A8(0, 0, 0);
                        lbl_1_bss_F3C[0]++;
                    }
            } else if (lbl_1_bss_F3C[0] == 2) {
                    if ((lbl_1_bss_8C4[row][col - 1] & 0x10) == 0) {
                        if ((arg0->g.unk1AC & 4) != 0) {
                            if (fn_1_F2A8(1, row, col - 1) != 0) {
                                fn_1_F2A8(0, 0, 0);
                                lbl_1_bss_F3C[0]++;
                            }
                        } else {
                            fn_1_F2A8(0, 0, 0);
                            lbl_1_bss_F3C[0]++;
                        }
                    } else {
                        fn_1_F2A8(0, 0, 0);
                        lbl_1_bss_F3C[0]++;
                    }
            } else {
                    if ((lbl_1_bss_8C4[row][col + 1] & 0x10) == 0) {
                        if ((arg0->g.unk1AC & 8) != 0) {
                            if (fn_1_F2A8(1, row, col + 1) != 0) {
                                fn_1_F2A8(0, 0, 0);
                                lbl_1_bss_F3C[0]++;
                            }
                        } else {
                            fn_1_F2A8(0, 0, 0);
                            lbl_1_bss_F3C[0]++;
                        }
                    } else {
                        fn_1_F2A8(0, 0, 0);
                        lbl_1_bss_F3C[0]++;
                    }
            }
            if (lbl_1_bss_F3C[0] == 4) {
                lbl_1_bss_1168[1]++;
            }
            break;
        case 8:
            lbl_1_bss_E68[0].y -= 5000.0f;
            lbl_1_bss_1080[1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_B0[0x1A], 0x10000000, HEAP_MODEL));
            Hu3DModelCameraSet(lbl_1_bss_1080[1], 1);
            Hu3DModelRotSet(lbl_1_bss_1080[1], 0.0f, 0.0f, 0.0f);
            Hu3DModelPosSet(lbl_1_bss_1080[1], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y - 75.0f, lbl_1_bss_E68[0].z);
            Hu3DModelAttrSet(lbl_1_bss_1080[1], 1);
            pos.x = -50.0f + lbl_1_bss_E68[0].x;
            pos.y = lbl_1_bss_E68[0].y - 75.0f;
            pos.z = lbl_1_bss_E68[0].z;
            fn_1_3ED3C(0x11, pos);
            row = lbl_1_bss_F3C[8];
            col = lbl_1_bss_F3C[9];
            CARD_SPAWN(0, -1, 0, -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].z - 300.0f);
            CARD_SPAWN(1, 1, 0, -50.0f + lbl_1_bss_E68[0].x, 300.0f + lbl_1_bss_E68[0].z);
            CARD_SPAWN(2, 0, -1, -50.0f + lbl_1_bss_E68[0].x - 300.0f, lbl_1_bss_E68[0].z);
            CARD_SPAWN(3, 0, 1, 300.0f + (-50.0f + lbl_1_bss_E68[0].x), lbl_1_bss_E68[0].z);
            lbl_1_bss_F3C[0] = 0;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_1168[1]++;
            fn_1_8D04(0x452, lbl_1_bss_478[row][col], 1);
            break;
        case 9:
            row = lbl_1_bss_F3C[8];
            col = lbl_1_bss_F3C[9];
            lbl_1_bss_F14[0] += 5.0f;
            if (lbl_1_bss_F14[0] > 200.0f) {
                lbl_1_bss_F14[0] = 200.0f;
                lbl_1_bss_1168[1]++;
            }
            Hu3DModelPosSet(lbl_1_bss_1080[0], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y - lbl_1_bss_F14[0], lbl_1_bss_E68[0].z);
            lbl_1_bss_F3C[0]++;
            if (lbl_1_bss_F3C[0] == 0x14) {
                Hu3DModelAttrSet(lbl_1_bss_478[row][col], 1);
                Hu3DModelAttrReset(lbl_1_bss_1080[1], 1);
                if (lbl_1_bss_F96[0] != -1) {
                    Hu3DModelAttrSet(lbl_1_bss_478[row - 1][col], 1);
                    Hu3DModelAttrReset(lbl_1_bss_F96[0], 1);
                }
                if (lbl_1_bss_F96[1] != -1) {
                    Hu3DModelAttrSet(lbl_1_bss_478[row + 1][col], 1);
                    Hu3DModelAttrReset(lbl_1_bss_F96[1], 1);
                }
                if (lbl_1_bss_F96[2] != -1) {
                    Hu3DModelAttrSet(lbl_1_bss_478[row][col - 1], 1);
                    Hu3DModelAttrReset(lbl_1_bss_F96[2], 1);
                }
                if (lbl_1_bss_F96[3] != -1) {
                    Hu3DModelAttrSet(lbl_1_bss_478[row][col + 1], 1);
                    Hu3DModelAttrReset(lbl_1_bss_F96[3], 1);
                }
            }
            break;
        case 10:
            row = lbl_1_bss_F3C[8];
            col = lbl_1_bss_F3C[9];
            Hu3DModelShadowReset(lbl_1_bss_1080[0]);
            Hu3DModelKill(lbl_1_bss_1080[0]);
            Hu3DModelShadowMapObjReset(lbl_1_bss_478[row][col]);
            Hu3DModelKill(lbl_1_bss_478[row][col]);
            lbl_1_bss_478[row][col] = lbl_1_bss_1080[1];
            Hu3DModelShadowMapSet(lbl_1_bss_478[row][col]);
            if (lbl_1_bss_F96[0] != -1) {
                Hu3DModelShadowMapObjReset(lbl_1_bss_478[row - 1][col]);
                Hu3DModelKill(lbl_1_bss_478[row - 1][col]);
                lbl_1_bss_478[row - 1][col] = lbl_1_bss_F96[0];
                Hu3DModelShadowMapSet(lbl_1_bss_478[row - 1][col]);
            }
            if (lbl_1_bss_F96[1] != -1) {
                Hu3DModelShadowMapObjReset(lbl_1_bss_478[row + 1][col]);
                Hu3DModelKill(lbl_1_bss_478[row + 1][col]);
                lbl_1_bss_478[row + 1][col] = lbl_1_bss_F96[1];
                Hu3DModelShadowMapSet(lbl_1_bss_478[row + 1][col]);
            }
            if (lbl_1_bss_F96[2] != -1) {
                Hu3DModelShadowMapObjReset(lbl_1_bss_478[row][col - 1]);
                Hu3DModelKill(lbl_1_bss_478[row][col - 1]);
                lbl_1_bss_478[row][col - 1] = lbl_1_bss_F96[2];
                Hu3DModelShadowMapSet(lbl_1_bss_478[row][col - 1]);
            }
            if (lbl_1_bss_F96[3] != -1) {
                Hu3DModelShadowMapObjReset(lbl_1_bss_478[row][col + 1]);
                Hu3DModelKill(lbl_1_bss_478[row][col + 1]);
                lbl_1_bss_478[row][col + 1] = lbl_1_bss_F96[3];
                Hu3DModelShadowMapSet(lbl_1_bss_478[row][col + 1]);
            }
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            break;
    }
    return ret;
}

#define CARD_CUR_IDX (arg0->g.idx[arg0->g.curPlayer])

#define CARD_FACE_SEL(row, col, s1, s2) \
    if (180.0f == p->angle) { \
        row += 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s1 = 1; \
        } else { \
            s1 = 0; \
        } \
    } else if (0.0f == p->angle) { \
        row -= 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s1 = 1; \
        } else { \
            s1 = 2; \
        } \
    } else if (-90.0f == p->angle) { \
        col += 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s2 = 1; \
        } else { \
            s2 = 0; \
        } \
    } else if (90.0f == p->angle) { \
        col -= 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s2 = 1; \
        } else { \
            s2 = 2; \
        } \
    }

#define CARD_VOICE(mdl) \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 0) { \
        lbl_1_bss_20[1] = 0x1F9; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 1) { \
        lbl_1_bss_20[1] = 0x1E5; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 2) { \
        lbl_1_bss_20[1] = 0x25D; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 3) { \
        lbl_1_bss_20[1] = 0x2AD; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 4) { \
        lbl_1_bss_20[1] = 0x285; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 5) { \
        lbl_1_bss_20[1] = 0x1BD; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 6) { \
        lbl_1_bss_20[1] = 0x299; \
    }

s32 fn_1_2B280(CARDWORK *arg0) {
    CARDPLAYER *p;
    s32 idx2;
    s32 row;
    s32 col;
    s32 sub1;
    s32 sub2;
    CARDPLAYER *q;
    s32 rr;
    s32 rc;
    s32 ret;
    s32 i;
    s32 ok;
    Vec tmp;
    f32 f;

    ret = 0;
    p = &arg0->player[CARD_CUR_IDX];
    switch (lbl_1_bss_1168[1]) {
        case 0:
            if (fn_1_30FA4(7, arg0) != 0) {
                if (arg0->g.unk1A4 == -1) {
                    lbl_1_bss_1168[1] = 10;
                } else {
                    lbl_1_bss_1168[1]++;
                }
            }
            break;
        case 1:
            idx2 = arg0->g.idx[arg0->g.unk1A4];
            row = arg0->player[idx2].row;
            col = arg0->player[idx2].col;
            sub1 = arg0->player[idx2].subRow;
            sub2 = arg0->player[idx2].subCol;
            if (arg0->player[idx2].unk0 == 1) {
                row -= 1;
            } else if (arg0->player[idx2].unk0 == 2) {
                row += 1;
            } else if (arg0->player[idx2].unk0 == 3) {
                col -= 1;
            } else if (arg0->player[idx2].unk0 == 4) {
                col += 1;
            }
            fn_1_9C74(&lbl_1_bss_E68[1], row, col, sub1, sub2);
            lbl_1_bss_E60[1] = arg0->player[idx2].angle;
            row = p->row;
            col = p->col;
            sub1 = p->subRow;
            sub2 = p->subCol;
            CARD_FACE_SEL(row, col, sub1, sub2)
            fn_1_9C74(&lbl_1_bss_E68[0], row, col, sub1, sub2);
            lbl_1_bss_E60[0] = p->angle;
            lbl_1_bss_1138 = 0;
            lbl_1_bss_113C = 0;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_F14[1] = 0.0f;
            lbl_1_bss_F14[2] = 0.0f;
            lbl_1_bss_1168[1] = 5;
            lbl_1_bss_F14[3] = 0.0f;
            break;
        case 2:
            idx2 = arg0->g.idx[arg0->g.unk1A4];
            if (lbl_1_bss_1138 == 0) {
                lbl_1_bss_F14[0] = (lbl_1_bss_F14[0] < 90.0f) ? 5.0f + lbl_1_bss_F14[0] : 90.0f;
                lbl_1_bss_F14[1] += lbl_1_bss_F14[0];
                Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
                Hu3DModelRotSet(lbl_1_bss_468[idx2], 0.0f, lbl_1_bss_E60[1] + lbl_1_bss_F14[1], 0.0f);
                if (lbl_1_bss_F14[1] > 1000.0f) {
                    if (lbl_1_bss_113C == 0) {
                        if ((p->flags & 2) != 0) {
                            fn_1_3F278(3, p->unk56);
                            p->unk56 = -1;
                            p->flags &= ~2;
                        }
                        if ((p->flags & 4) != 0) {
                            fn_1_3F278(4, p->unk56);
                            p->unk56 = -1;
                            p->flags &= ~4;
                        }
                        if ((arg0->player[idx2].flags & 4) != 0) {
                            fn_1_3F278(4, arg0->player[idx2].unk56);
                            arg0->player[idx2].unk56 = -1;
                        }
                    }
                    lbl_1_bss_113C += 20;
                    Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, (f32)lbl_1_bss_113C + (lbl_1_bss_E68[0].y + lbl_1_bss_F14[3]), lbl_1_bss_E68[0].z);
                    Hu3DModelPosSet(lbl_1_bss_468[idx2], -50.0f + lbl_1_bss_E68[1].x, (f32)lbl_1_bss_113C + (lbl_1_bss_E68[1].y + lbl_1_bss_F14[3]), lbl_1_bss_E68[1].z);
                    if (lbl_1_bss_113C == 20) {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[1] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        fn_1_8D04(0x3FF, lbl_1_bss_468[CARD_CUR_IDX], 1);
                        CARD_VOICE()
                        fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[CARD_CUR_IDX], 1);
                        lbl_1_bss_20[1] = 0;
                    } else {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[0], lbl_1_bss_E9C[0]);
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[1], lbl_1_bss_E9C[0]);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    Hu3DModelScaleSet(lbl_1_bss_468[idx2], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    lbl_1_bss_F14[2] += 0.05f;
                    if (lbl_1_bss_F14[2] > 1.0f) {
                        lbl_1_bss_F14[2] = 1.0f;
                    }
                    if (lbl_1_bss_113C == 0x3E8) {
                        fn_1_3F278(8, lbl_1_bss_F92[0]);
                        fn_1_3F278(8, lbl_1_bss_F92[1]);
                        lbl_1_bss_1138 = 1;
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[1]++;
                    }
                }
            } else {
                lbl_1_bss_113C -= 20;
                if (lbl_1_bss_113C < 0) {
                    lbl_1_bss_113C = 0;
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y + (f32)lbl_1_bss_113C, lbl_1_bss_E68[0].z);
                Hu3DModelPosSet(lbl_1_bss_468[idx2], -50.0f + lbl_1_bss_E68[1].x, lbl_1_bss_E68[1].y + (f32)lbl_1_bss_113C, lbl_1_bss_E68[1].z);
                if (lbl_1_bss_113C <= 500) {
                    if (lbl_1_bss_113C == 500) {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[1] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        fn_1_8D04(0x400, lbl_1_bss_468[CARD_CUR_IDX], 1);
                    } else {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[0], lbl_1_bss_E9C[0]);
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[1], lbl_1_bss_E9C[0]);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    Hu3DModelScaleSet(lbl_1_bss_468[idx2], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    lbl_1_bss_F14[2] -= 0.05f;
                    if (lbl_1_bss_F14[2] < 0.0f) {
                        lbl_1_bss_F14[2] = 0.0f;
                    }
                }
                if (lbl_1_bss_F14[1] <= 800.0f) {
                    lbl_1_bss_F14[0] = (lbl_1_bss_F14[0] > 0.0f) ? lbl_1_bss_F14[0] - 5.0f : 0.0f;
                }
                lbl_1_bss_F14[1] -= lbl_1_bss_F14[0];
                if (lbl_1_bss_F14[1] <= 0.0f) {
                    lbl_1_bss_F14[1] = 0.0f;
                    fn_1_3F278(8, lbl_1_bss_F92[0]);
                    fn_1_3F278(8, lbl_1_bss_F92[1]);
                    if ((arg0->player[idx2].flags & 4) != 0) {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        arg0->player[idx2].unk56 = fn_1_3ED3C(4, lbl_1_bss_E9C[0]);
                    }
                    lbl_1_bss_1138 = 0;
                    p->flags |= 8;
                    lbl_1_bss_1168[1] = 4;
                    ret = 1;
                }
                Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
                Hu3DModelRotSet(lbl_1_bss_468[idx2], 0.0f, lbl_1_bss_E60[1] + lbl_1_bss_F14[1], 0.0f);
            }
            break;
        case 3:
            lbl_1_bss_F3C[0] += 1;
            if (lbl_1_bss_F3C[0] == 30) {
                fn_1_3F278(8, lbl_1_bss_F92[0]);
                fn_1_3F278(8, lbl_1_bss_F92[1]);
            }
            if (lbl_1_bss_F3C[0] >= 35) {
                lbl_1_bss_F3C[0] = 35;
                if (fn_1_30FA4(9, &lbl_1_bss_E68[1]) != 0) {
                    tmp = lbl_1_bss_E68[1];
                    lbl_1_bss_E68[1] = lbl_1_bss_E68[0];
                    lbl_1_bss_E68[0] = tmp;
                    f = lbl_1_bss_E60[1];
                    lbl_1_bss_E60[1] = lbl_1_bss_E60[0];
                    lbl_1_bss_E60[0] = f;
                    lbl_1_bss_1168[1] = 2;
                }
            }
            break;
        case 4: {
            s32 t0, t1, t2, t3, t4;
            f32 t5, t6;
            idx2 = arg0->g.idx[arg0->g.unk1A4];
            t0 = arg0->player[idx2].unk0;
            t1 = arg0->player[idx2].row;
            t2 = arg0->player[idx2].col;
            t3 = arg0->player[idx2].subRow;
            t4 = arg0->player[idx2].subCol;
            t5 = arg0->player[idx2].angle;
            t6 = arg0->player[idx2].unk1C;
            arg0->player[idx2].unk0 = p->unk0;
            arg0->player[idx2].row = p->row;
            arg0->player[idx2].col = p->col;
            arg0->player[idx2].subRow = p->subRow;
            arg0->player[idx2].subCol = p->subCol;
            arg0->player[idx2].angle = p->angle;
            arg0->player[idx2].unk1C = p->unk1C;
            p->unk0 = t0;
            p->row = t1;
            p->col = t2;
            p->subRow = t3;
            p->subCol = t4;
            p->angle = t5;
            p->unk1C = t6;
            lbl_1_bss_12A8[10] = 60;
            lbl_1_bss_12A8[2] = GwPlayerConf[CARD_CUR_IDX].charNo;
            lbl_1_bss_12A8[3] = GwPlayerConf[idx2].charNo;
            fn_1_4FBC8(arg0, 0x11);
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            break;
        }
        case 5:
            if (lbl_1_bss_F14[3] == 0.0f) {
                fn_1_8D04(0x44F, lbl_1_bss_468[CARD_CUR_IDX], 1);
            }
            idx2 = arg0->g.idx[arg0->g.unk1A4];
            lbl_1_bss_F14[3] += 1.0f;
            if (lbl_1_bss_F14[3] > 50.0f) {
                lbl_1_bss_F14[3] = 50.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y + lbl_1_bss_F14[3], lbl_1_bss_E68[0].z);
            Hu3DModelPosSet(lbl_1_bss_468[idx2], -50.0f + lbl_1_bss_E68[1].x, lbl_1_bss_E68[1].y + lbl_1_bss_F14[3], lbl_1_bss_E68[1].z);
            lbl_1_bss_F14[1] += 10.0f;
            Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
            Hu3DModelRotSet(lbl_1_bss_468[idx2], 0.0f, lbl_1_bss_E60[1] + lbl_1_bss_F14[1], 0.0f);
            if (lbl_1_bss_F14[1] >= 720.0f) {
                lbl_1_bss_F14[1] = 0.0f;
                lbl_1_bss_1168[1] = 2;
            }
            lbl_1_bss_E9C[8] = lbl_1_bss_E68[0];
            lbl_1_bss_E9C[8].x += -50.0f;
            lbl_1_bss_E9C[8].y += lbl_1_bss_F14[3];
            if ((p->flags & 2) != 0) {
                fn_1_3F3D8(3, p->unk56, lbl_1_bss_E9C[8]);
            }
            if ((p->flags & 4) != 0) {
                fn_1_3F3D8(4, p->unk56, lbl_1_bss_E9C[9]);
            }
            lbl_1_bss_E9C[9] = lbl_1_bss_E68[1];
            lbl_1_bss_E9C[9].x += -50.0f;
            lbl_1_bss_E9C[9].y += lbl_1_bss_F14[3];
            if ((arg0->player[idx2].flags & 2) != 0) {
                fn_1_3F3D8(3, arg0->player[idx2].unk56, lbl_1_bss_E9C[8]);
            }
            if ((arg0->player[idx2].flags & 4) != 0) {
                fn_1_3F3D8(4, arg0->player[idx2].unk56, lbl_1_bss_E9C[9]);
            }
            break;
        case 10:
            lbl_1_bss_1168[1]++;
            break;
        case 11:
            ok = 1;
            while (ok != 0) {
                rr = frandmod(arg0->g.boardEnd);
                rc = frandmod(arg0->g.boardEnd);
                if ((lbl_1_bss_8C4[rr][rc] & 0x10) != 0 && (p->row != rr || p->col != rc)) {
                    for (i = 0; i < 4; i++) {
                        q = &arg0->player[i];
                        if (rr == q->row && rc == q->col && q->subRow == 1 && q->subCol == 1) {
                            break;
                        }
                    }
                    if (i == 4) {
                        ok = 0;
                    }
                }
            }
            fn_1_9C74(&lbl_1_bss_E68[1], rr, rc, 1, 1);
            lbl_1_bss_F3C[8] = rr;
            lbl_1_bss_F3C[9] = rc;
            row = p->row;
            col = p->col;
            sub1 = p->subRow;
            sub2 = p->subCol;
            CARD_FACE_SEL(row, col, sub1, sub2)
            fn_1_9C74(&lbl_1_bss_E68[0], row, col, sub1, sub2);
            lbl_1_bss_E60[0] = p->angle;
            lbl_1_bss_1138 = 0;
            lbl_1_bss_113C = 0;
            lbl_1_bss_F14[0] = 0.0f;
            lbl_1_bss_F14[1] = 0.0f;
            lbl_1_bss_F14[2] = 0.0f;
            lbl_1_bss_1168[1] = 15;
            lbl_1_bss_F14[3] = 0.0f;
            break;
        case 12:
            if (lbl_1_bss_1138 == 0) {
                lbl_1_bss_F14[0] = (lbl_1_bss_F14[0] < 90.0f) ? 5.0f + lbl_1_bss_F14[0] : 90.0f;
                lbl_1_bss_F14[1] += lbl_1_bss_F14[0];
                Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
                if (lbl_1_bss_F14[1] > 1000.0f) {
                    if (lbl_1_bss_113C == 0) {
                        if ((p->flags & 2) != 0) {
                            fn_1_3F278(3, p->unk56);
                            p->unk56 = -1;
                            p->flags &= ~2;
                        }
                        if ((p->flags & 4) != 0) {
                            fn_1_3F278(4, p->unk56);
                            p->unk56 = -1;
                            p->flags &= ~4;
                        }
                    }
                    lbl_1_bss_113C += 20;
                    Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, (f32)lbl_1_bss_113C + (lbl_1_bss_E68[0].y + lbl_1_bss_F14[3]), lbl_1_bss_E68[0].z);
                    if (lbl_1_bss_113C == 20) {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        fn_1_8D04(0x3FF, lbl_1_bss_468[CARD_CUR_IDX], 1);
                        CARD_VOICE()
                        fn_1_8D04(lbl_1_bss_20[1], lbl_1_bss_468[CARD_CUR_IDX], 1);
                        lbl_1_bss_20[1] = 0;
                    } else {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[0], lbl_1_bss_E9C[0]);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    lbl_1_bss_F14[2] += 0.05f;
                    if (lbl_1_bss_F14[2] > 1.0f) {
                        lbl_1_bss_F14[2] = 1.0f;
                    }
                    if (lbl_1_bss_113C == 0x3E8) {
                        fn_1_3F278(8, lbl_1_bss_F92[0]);
                        lbl_1_bss_1138 = 1;
                        lbl_1_bss_F3C[0] = 0;
                        lbl_1_bss_1168[1]++;
                    }
                }
            } else {
                lbl_1_bss_113C -= 20;
                if (lbl_1_bss_113C < 0) {
                    lbl_1_bss_113C = 0;
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y + (f32)lbl_1_bss_113C, lbl_1_bss_E68[0].z);
                if (lbl_1_bss_113C <= 500) {
                    if (lbl_1_bss_113C == 500) {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        lbl_1_bss_F92[0] = fn_1_3ED3C(8, lbl_1_bss_E9C[0]);
                        fn_1_8D04(0x400, lbl_1_bss_468[CARD_CUR_IDX], 1);
                    } else {
                        lbl_1_bss_E9C[0] = lbl_1_bss_E68[0];
                        lbl_1_bss_E9C[0].x += -50.0f;
                        lbl_1_bss_E9C[0].y += (f32)lbl_1_bss_113C;
                        fn_1_3F3D8(8, lbl_1_bss_F92[0], lbl_1_bss_E9C[0]);
                    }
                    Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], 1.0f - lbl_1_bss_F14[2], 1.0f, 1.0f - lbl_1_bss_F14[2]);
                    lbl_1_bss_F14[2] -= 0.05f;
                    if (lbl_1_bss_F14[2] < 0.0f) {
                        lbl_1_bss_F14[2] = 0.0f;
                    }
                }
                if (lbl_1_bss_F14[1] <= 800.0f) {
                    lbl_1_bss_F14[0] = (lbl_1_bss_F14[0] > 0.0f) ? lbl_1_bss_F14[0] - 5.0f : 0.0f;
                }
                lbl_1_bss_F14[1] -= lbl_1_bss_F14[0];
                if (lbl_1_bss_F14[1] <= 0.0f) {
                    lbl_1_bss_F14[1] = 0.0f;
                    fn_1_3F278(8, lbl_1_bss_F92[0]);
                    lbl_1_bss_1138 = 0;
                    p->flags |= 8;
                    lbl_1_bss_1168[1] = 14;
                    ret = 1;
                }
                Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
            }
            break;
        case 13:
            lbl_1_bss_F3C[0] += 1;
            if (lbl_1_bss_F3C[0] == 30) {
                fn_1_3F278(8, lbl_1_bss_F92[0]);
                fn_1_3F278(8, lbl_1_bss_F92[0]);
            }
            if (lbl_1_bss_F3C[0] >= 35) {
                lbl_1_bss_F3C[0] = 35;
                if (fn_1_30FA4(9, &lbl_1_bss_E68[1]) != 0) {
                    lbl_1_bss_E68[0] = lbl_1_bss_E68[1];
                    lbl_1_bss_1168[1] = 12;
                }
            }
            break;
        case 14:
            p->row = lbl_1_bss_F3C[8];
            p->col = lbl_1_bss_F3C[9];
            p->subRow = 1;
            p->subCol = 1;
            lbl_1_bss_12A8[10] = 60;
            lbl_1_bss_12A8[2] = GwPlayerConf[CARD_CUR_IDX].charNo;
            fn_1_4FBC8(arg0, 0x3C);
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            break;
        case 15:
            if (lbl_1_bss_F14[3] == 0.0f) {
                fn_1_8D04(0x44F, lbl_1_bss_468[CARD_CUR_IDX], 1);
            }
            lbl_1_bss_F14[3] += 1.0f;
            if (lbl_1_bss_F14[3] > 50.0f) {
                lbl_1_bss_F14[3] = 50.0f;
            }
            Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x, lbl_1_bss_E68[0].y + lbl_1_bss_F14[3], lbl_1_bss_E68[0].z);
            lbl_1_bss_F14[1] += 10.0f;
            Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, lbl_1_bss_E60[0] + lbl_1_bss_F14[1], 0.0f);
            if (lbl_1_bss_F14[1] >= 720.0f) {
                lbl_1_bss_F14[1] = 0.0f;
                lbl_1_bss_1168[1] = 12;
            }
            lbl_1_bss_E9C[8] = lbl_1_bss_E68[0];
            lbl_1_bss_E9C[8].x += -50.0f;
            lbl_1_bss_E9C[8].y += lbl_1_bss_F14[3];
            if ((p->flags & 2) != 0) {
                fn_1_3F3D8(3, p->unk56, lbl_1_bss_E9C[8]);
            }
            if ((p->flags & 4) != 0) {
                fn_1_3F3D8(4, p->unk56, lbl_1_bss_E9C[9]);
            }
            break;
    }
    return ret;
}

#define CARD_VOICE0() \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 0) { \
        lbl_1_bss_20[0] = 0x1F9; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 1) { \
        lbl_1_bss_20[0] = 0x1E5; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 2) { \
        lbl_1_bss_20[0] = 0x25D; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 3) { \
        lbl_1_bss_20[0] = 0x2AD; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 4) { \
        lbl_1_bss_20[0] = 0x285; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 5) { \
        lbl_1_bss_20[0] = 0x1BD; \
    } \
    if (GwPlayerConf[CARD_CUR_IDX].charNo == 6) { \
        lbl_1_bss_20[0] = 0x299; \
    }

#define CARD_FACE_SEL2(row, col, s1, s2) \
    if (180.0f == p->angle) { \
        row += 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s1 = 1; \
            lbl_1_bss_F14[8] = 300.0f; \
            lbl_1_bss_F14[9] = 201.5625f; \
        } else { \
            s1 = 0; \
            lbl_1_bss_F14[8] = 201.5625f; \
            lbl_1_bss_F14[9] = 103.125f; \
        } \
    } else if (0.0f == p->angle) { \
        row -= 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s1 = 1; \
            lbl_1_bss_F14[8] = 300.0f; \
            lbl_1_bss_F14[9] = 201.5625f; \
        } else { \
            s1 = 2; \
            lbl_1_bss_F14[8] = 201.5625f; \
            lbl_1_bss_F14[9] = 103.125f; \
        } \
    } else if (-90.0f == p->angle) { \
        col += 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s2 = 1; \
            lbl_1_bss_F14[8] = 300.0f; \
            lbl_1_bss_F14[9] = 201.5625f; \
        } else { \
            s2 = 0; \
            lbl_1_bss_F14[8] = 201.5625f; \
            lbl_1_bss_F14[9] = 103.125f; \
        } \
    } else if (90.0f == p->angle) { \
        col -= 1; \
        if ((lbl_1_bss_8C4[row][col] & 0x40) != 0) { \
            s2 = 1; \
            lbl_1_bss_F14[8] = 300.0f; \
            lbl_1_bss_F14[9] = 201.5625f; \
        } else { \
            s2 = 2; \
            lbl_1_bss_F14[8] = 201.5625f; \
            lbl_1_bss_F14[9] = 103.125f; \
        } \
    }

s32 fn_1_2E548(CARDWORK *arg0) {
    s32 ret;
    CARDPLAYER *p;
    Vec pos;
    s32 row;
    s32 col;
    s32 sub1;
    s32 sub2;
    Vec jit;

    ret = 0;
    p = &arg0->player[CARD_CUR_IDX];
    fn_1_9C74(&pos, p->row, p->col, 1, 1);
    switch (lbl_1_bss_1168[1]) {
        case 0:
            row = p->row;
            col = p->col;
            sub1 = p->subRow;
            sub2 = p->subCol;
            CARD_FACE_SEL2(row, col, sub1, sub2)
            fn_1_9C74(&lbl_1_bss_E68[0], row, col, sub1, sub2);
            row = p->unk8;
            col = p->unkC;
            sub1 = 1;
            sub2 = 1;
            if (p->unk4 == 1) {
                row -= 1;
            } else if (p->unk4 == 2) {
                row += 1;
            } else if (p->unk4 == 3) {
                col -= 1;
            } else if (p->unk4 == 4) {
                col += 1;
            }
            fn_1_9C74(&lbl_1_bss_E68[1], row, col, sub1, sub2);
            lbl_1_bss_F3C[0] = 0;
            lbl_1_bss_1168[1]++;
            break;
        case 1:
            if (lbl_1_bss_F3C[0] == 0) {
                fn_1_9C74(&lbl_1_bss_E9C[0], p->row, p->col, 1, 1);
                lbl_1_bss_E9C[0].x += -50.0f;
                lbl_1_bss_F8E[0] = fn_1_3ED3C(5, lbl_1_bss_E9C[0]);
                fn_1_8D04(0x414, lbl_1_bss_478[p->row][p->col], 1);
            }
            lbl_1_bss_F3C[0] += 1;
            if (lbl_1_bss_F3C[0] == 100) {
                if ((p->flags & 2) != 0) {
                    fn_1_3F278(3, p->unk56);
                    p->unk56 = -1;
                    p->flags &= ~2;
                }
                if ((p->flags & 4) != 0) {
                    fn_1_3F278(4, p->unk56);
                    p->unk56 = -1;
                    p->flags &= ~4;
                }
                lbl_1_bss_F8E[1] = fn_1_3ED3C(7, lbl_1_bss_E9C[0]);
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_F14[1] = 0.0f;
                lbl_1_bss_F14[2] = 0.0f;
                lbl_1_bss_1168[1]++;
                omVibrate(CARD_CUR_IDX, 180, 6, 6);
                fn_1_8D04(0x415, lbl_1_bss_478[p->row][p->col], 1);
                CARD_VOICE0()
                fn_1_8D04(lbl_1_bss_20[0], lbl_1_bss_478[p->row][p->col], 1);
                lbl_1_bss_20[0] = 0;
            }
            break;
        case 2:
            jit.x = 0.1f * (f32)(frandmod(20) + 1);
            jit.x = (frandmod(2) != 0) ? jit.x : -jit.x;
            jit.z = 0.1f * (f32)(frandmod(20) + 1);
            jit.z = (frandmod(2) != 0) ? jit.z : -jit.z;
            if (180.0f == p->angle) {
                lbl_1_bss_F14[0] -= lbl_1_bss_F14[8] / 66.66667f;
                if (lbl_1_bss_F14[0] < -lbl_1_bss_F14[8]) {
                    lbl_1_bss_F14[0] = -lbl_1_bss_F14[8];
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x + jit.x, lbl_1_bss_E68[0].y, jit.z + (lbl_1_bss_E68[0].z + lbl_1_bss_F14[0]));
                if (lbl_1_bss_F14[0] < -lbl_1_bss_F14[9]) {
                    lbl_1_bss_F14[1] += 5.0f;
                    lbl_1_bss_F14[2] += 0.015f;
                }
            } else if (0.0f == p->angle) {
                lbl_1_bss_F14[0] += lbl_1_bss_F14[8] / 66.66667f;
                if (lbl_1_bss_F14[0] > lbl_1_bss_F14[8]) {
                    lbl_1_bss_F14[0] = lbl_1_bss_F14[8];
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[0].x + jit.x, lbl_1_bss_E68[0].y, jit.z + (lbl_1_bss_E68[0].z + lbl_1_bss_F14[0]));
                if (lbl_1_bss_F14[0] > lbl_1_bss_F14[9]) {
                    lbl_1_bss_F14[1] += 5.0f;
                    lbl_1_bss_F14[2] += 0.015f;
                }
            } else if (-90.0f == p->angle) {
                lbl_1_bss_F14[0] -= lbl_1_bss_F14[8] / 66.66667f;
                if (lbl_1_bss_F14[0] < -lbl_1_bss_F14[8]) {
                    lbl_1_bss_F14[0] = -lbl_1_bss_F14[8];
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], jit.x + (-50.0f + lbl_1_bss_E68[0].x + lbl_1_bss_F14[0]), lbl_1_bss_E68[0].y, lbl_1_bss_E68[0].z + jit.z);
                if (lbl_1_bss_F14[0] < -lbl_1_bss_F14[9]) {
                    lbl_1_bss_F14[1] += 5.0f;
                    lbl_1_bss_F14[2] += 0.015f;
                }
            } else if (90.0f == p->angle) {
                lbl_1_bss_F14[0] += lbl_1_bss_F14[8] / 66.66667f;
                if (lbl_1_bss_F14[0] > lbl_1_bss_F14[8]) {
                    lbl_1_bss_F14[0] = lbl_1_bss_F14[8];
                }
                Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], jit.x + (-50.0f + lbl_1_bss_E68[0].x + lbl_1_bss_F14[0]), lbl_1_bss_E68[0].y, lbl_1_bss_E68[0].z + jit.z);
                if (lbl_1_bss_F14[0] > lbl_1_bss_F14[9]) {
                    lbl_1_bss_F14[1] += 5.0f;
                    lbl_1_bss_F14[2] += 0.015f;
                }
            }
            if (lbl_1_bss_F14[2] >= 1.0f) {
                lbl_1_bss_F14[2] = 1.0f;
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[1]++;
            }
            Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], lbl_1_bss_F14[1], p->angle + lbl_1_bss_F14[1], lbl_1_bss_F14[1]);
            Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], 1.0f - lbl_1_bss_F14[2], 1.0f - lbl_1_bss_F14[2], 1.0f - lbl_1_bss_F14[2]);
            break;
        case 3:
            if (lbl_1_bss_F3C[0] == 0) {
                fn_1_3F278(5, lbl_1_bss_F8E[0]);
                fn_1_9C74(&lbl_1_bss_E9C[0], p->row, p->col, 1, 1);
                lbl_1_bss_E9C[0].x += -50.0f;
                lbl_1_bss_F8E[0] = fn_1_3ED3C(6, lbl_1_bss_E9C[0]);
                lbl_1_bss_F3C[0] += 1;
                fn_1_8D04(0x418, lbl_1_bss_478[p->row][p->col], 1);
            }
            if (fn_1_3F714(6, lbl_1_bss_F8E[0]) != 0) {
                fn_1_3F278(6, lbl_1_bss_F8E[0]);
                lbl_1_bss_1168[1]++;
            }
            break;
        case 4:
            if (fn_1_30FA4(10, &lbl_1_bss_E68[1]) != 0) {
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[1]++;
            }
            break;
        case 5:
            if (lbl_1_bss_F3C[0] == 0) {
                lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                lbl_1_bss_E9C[0].x += -50.0f;
                lbl_1_bss_F8E[0] = fn_1_3ED3C(5, lbl_1_bss_E9C[0]);
                lbl_1_bss_F3C[0] += 1;
                fn_1_8D04(0x414, lbl_1_bss_470[CARD_CUR_IDX], 1);
            }
            if (fn_1_3F714(5, lbl_1_bss_F8E[0]) != 0) {
                lbl_1_bss_F14[0] = 0.0f;
                lbl_1_bss_1168[1]++;
                fn_1_8D04(0x412, lbl_1_bss_470[CARD_CUR_IDX], 1);
            }
            break;
        case 6:
            lbl_1_bss_F14[0] += 0.05f;
            if (lbl_1_bss_F14[0] > 1.0f) {
                lbl_1_bss_F14[0] = 1.0f;
                lbl_1_bss_F3C[0] = 0;
                lbl_1_bss_1168[1]++;
            }
            Hu3DModelPosSet(lbl_1_bss_468[CARD_CUR_IDX], -50.0f + lbl_1_bss_E68[1].x, lbl_1_bss_E68[1].y, lbl_1_bss_E68[1].z);
            Hu3DModelRotSet(lbl_1_bss_468[CARD_CUR_IDX], 0.0f, 0.0f, 0.0f);
            Hu3DModelScaleSet(lbl_1_bss_468[CARD_CUR_IDX], lbl_1_bss_F14[0], lbl_1_bss_F14[0], lbl_1_bss_F14[0]);
            break;
        case 7:
            if (lbl_1_bss_F3C[0] == 0) {
                fn_1_3F278(5, lbl_1_bss_F8E[0]);
                lbl_1_bss_E9C[0] = lbl_1_bss_E68[1];
                lbl_1_bss_E9C[0].x += -50.0f;
                lbl_1_bss_F8E[0] = fn_1_3ED3C(6, lbl_1_bss_E9C[0]);
                lbl_1_bss_F3C[0] += 1;
                fn_1_8D04(0x418, lbl_1_bss_470[CARD_CUR_IDX], 1);
            }
            if (fn_1_3F714(6, lbl_1_bss_F8E[0]) != 0) {
                fn_1_3F278(6, lbl_1_bss_F8E[0]);
                lbl_1_bss_1168[1]++;
                p->flags |= 0x10;
                ret = 1;
            }
            break;
        case 8:
            p->unk0 = p->unk4;
            p->row = p->unk8;
            p->col = p->unkC;
            p->subRow = 1;
            p->subCol = 1;
            lbl_1_bss_12A8[10] = 60;
            fn_1_4FBC8(arg0, 0x10);
            lbl_1_bss_1168[1] = 0;
            ret = 1;
            break;
    }
    return ret;
}

#pragma dont_inline reset

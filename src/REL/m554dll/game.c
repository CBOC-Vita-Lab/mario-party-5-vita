#include "REL/m554dll.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/hsfex.h"
#include "game/flag.h"
#include <string.h>


#define PI_DEG(x) (3.141592653589793 * (f64) (x) / 180.0)

// Shared prototypes from other units of this REL.
// TODO(shared header): rand8 is declared in m520Dll.c as extern int rand8(void); no game header declares it.
int rand8(void);
void fn_1_A34(void);
s32 fn_1_A54(void);
void fn_1_78A8(void);
void fn_1_7F84(void);

typedef struct M554Pair32 {
    s32 unk0;
    s32 unk4;
} M554Pair32;

typedef struct M554Snd {
    s32 unk0;
    s32 unk4;
} M554Snd;

// Local prototypes for this unit.
void fn_1_3210(s32 arg0);
void fn_1_3518(void);
void fn_1_3578(s32 arg0);
s32 fn_1_38D4(s32 arg0);
void fn_1_3AC8(s32 arg0);
s32 fn_1_3B58(s32 arg0);
void fn_1_3D6C(s32 arg0);
void fn_1_4050(s32 arg0);
void fn_1_4D60(s32 arg0);
s32 fn_1_514C(s32 arg0);
void fn_1_5A5C(void);
void fn_1_5CCC(s32 arg0);
s32 fn_1_5AB0(void);

// Data (.data) of this unit.
static s32 lbl_1_data_238 = -1;
static M554Snd lbl_1_data_23C = { -1, -1 };
static s16 lbl_1_data_244 = 0x7F;
static s16 lbl_1_data_246[3] = { 0, 0, 0 };
static s32 lbl_1_data_24C[2] = { 0, 0 };
static s32 lbl_1_data_254 = -1;

// Work (.bss) of this unit.
static s32 lbl_1_bss_1330[3];
static s16 lbl_1_bss_133C;
static M554Pair32 lbl_1_bss_1340;
static s32 lbl_1_bss_1348;
static s32 lbl_1_bss_134C;
static s32 lbl_1_bss_1350;
static s32 lbl_1_bss_1354;
static M554Pair32 lbl_1_bss_1358;

void fn_1_1F00(void) {
    s32 var_r31;

    fn_1_3210(0);
    fn_1_5A5C();
    if (lbl_1_data_23C.unk0 == -1) {
        lbl_1_data_23C.unk0 = HuAudFXPlay(0x890);
        lbl_1_data_23C.unk4 = HuAudFXPlay(0x892);
        HuAudFXVolSet(lbl_1_data_23C.unk4, lbl_1_data_244);
    }
    if (WipeCheckEnd() == 0) {
        lbl_1_data_238 = HuAudBGMPlay(0x36);
        lbl_1_bss_B1C.unk100++;
        lbl_1_bss_B1C.unk104 = 0;
        omCameraViewMoveSimple(&lbl_1_bss_98[0], 0x3C);
        var_r31 = 0;
        while (var_r31 < 2) {
            if (lbl_1_bss_B1C.rec[var_r31].dif != 0) {
                fn_1_3AC8(var_r31);
            }
            var_r31 += 1;
        }
        var_r31 = 0;
        while (var_r31 < 5) {
            lbl_1_bss_B1C.unk154[0][(var_r31 + 1) * 10] = 1;
            lbl_1_bss_B1C.unk154[1][(var_r31 + 1) * 10] = 1;
            var_r31 += 1;
        }
        lbl_1_bss_134C = lbl_1_bss_1358.unk0 = lbl_1_bss_1354 = lbl_1_bss_1350 = 0;
        lbl_1_bss_1348 = 0;
        lbl_1_bss_1340.unk0 = (rand8() % 20) + 0x14;
        lbl_1_bss_1340.unk4 = (s32) ((rand8() % 20) + 0x14);
    }
}

void fn_1_2118(void) {
    M554Obj *temp_r31;

    temp_r31 = lbl_1_bss_B1C.objs + 2;
    temp_r31->rot.y -= 5.0f;
    if (temp_r31->rot.y <= -360.0f) {
        temp_r31->rot.y = 0.0f;
        lbl_1_bss_B1C.plr[0].shiftMode = 1;
        lbl_1_bss_B1C.plr[0].shiftMot = 2;
        lbl_1_bss_B1C.plr[0].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[0].shiftLen = 20.0f;
        lbl_1_bss_B1C.plr[0].shiftFlags = 0;
        lbl_1_bss_B1C.plr[1].shiftMode = 1;
        lbl_1_bss_B1C.plr[1].shiftMot = 2;
        lbl_1_bss_B1C.plr[1].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[1].shiftLen = 20.0f;
        lbl_1_bss_B1C.plr[1].shiftFlags = 0;
        lbl_1_bss_B1C.unk100++;
        omVibrate(lbl_1_bss_B1C.rec[0].player, 0xF, 0xC, 0);
        omVibrate(lbl_1_bss_B1C.rec[1].player, 0xF, 0xC, 0);
        CharFXPlayPan(lbl_1_bss_B1C.rec[0].chr, 0x1FC, 0x30);
        CharFXPlayPan(lbl_1_bss_B1C.rec[1].chr, 0x1FC, 0x50);
    }
}

void fn_1_22CC(void) {
    if ((lbl_1_bss_B1C.plr[0].shiftMode == 0) && (lbl_1_bss_B1C.plr[0].maxTime == lbl_1_bss_B1C.plr[0].time)) {
        lbl_1_bss_B1C.plr[0].shiftMode = 1;
        lbl_1_bss_B1C.plr[0].shiftMot = 1;
        lbl_1_bss_B1C.plr[0].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[0].shiftLen = 30.0f;
        lbl_1_bss_B1C.plr[0].shiftFlags = 0x40000001;
        lbl_1_bss_B1C.plr[1].shiftMode = 1;
        lbl_1_bss_B1C.plr[1].shiftMot = 1;
        lbl_1_bss_B1C.plr[1].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[1].shiftLen = 30.0f;
        lbl_1_bss_B1C.plr[1].shiftFlags = 0x40000001;
        omCameraViewMoveSimple(&lbl_1_bss_98[1], 0x78);
        lbl_1_bss_134C = 1;
        MgSeqModeNext();
    }
}

void fn_1_240C(void) {
    s32 var_r31;

    fn_1_3518();
    var_r31 = 0;
    while (var_r31 < 2) {
        if (lbl_1_bss_B1C.rec[var_r31].dif != 0) {
            fn_1_3D6C(var_r31);
        }
        fn_1_3578(var_r31);
        var_r31 += 1;
    }
    fn_1_3210(0);
    if ((lbl_1_bss_B1C.unk134[0][0] < 280.0f) || (lbl_1_bss_B1C.unk134[1][0] < 280.0f)) {
        lbl_1_bss_B1C.unk100++;
        lbl_1_bss_B1C.unk104 = 0;
        lbl_1_bss_B1C.unk108 = 0;
        lbl_1_bss_B1C.unk10C = 0;
        if (lbl_1_bss_B1C.unk134[0][0] < lbl_1_bss_B1C.unk134[1][0]) {
            lbl_1_bss_B1C.unk10C = 1;
        }
        if ((lbl_1_bss_B1C.unk134[0][0] < 280.0f) && (lbl_1_bss_B1C.unk134[1][0] < 280.0f)) {
            lbl_1_bss_B1C.unk10C = 2;
            lbl_1_bss_134C = 3;
        }
        if (lbl_1_bss_B1C.unk10C == 2) {
            omVibrate(lbl_1_bss_B1C.rec[0].player, 0x3C, 0xC, 0);
            omVibrate(lbl_1_bss_B1C.rec[1].player, 0x3C, 0xC, 0);
        } else {
            omVibrate(lbl_1_bss_B1C.rec[(lbl_1_bss_B1C.unk10C ^ 1)].player, 0x3C, 0xC, 0);
        }
        var_r31 = 0;
        while (var_r31 < 4) {
            lbl_1_bss_B1C.unk110[var_r31] = 0;
            var_r31 += 1;
        }
        fn_1_7F84();
        HuAudFXPlay(0x88F);
    }
    fn_1_5CCC(0);
}

void fn_1_2654(void) {
    s32 var_r30;
    s32 var_r31;

    var_r31 = 0;
    var_r30 = 0;
    while (var_r31 < 2) {
        if ((lbl_1_bss_B1C.unk10C == 2) || ((lbl_1_bss_B1C.unk10C ^ 1) == var_r31)) {
            fn_1_4050(var_r31);
        } else {
            fn_1_4D60(var_r31);
        }
        if ((lbl_1_bss_B1C.unk110[var_r31] >= 0x78) && (var_r30 == 0)) {
            var_r30 += 1;
        }
        var_r31 += 1;
    }
    if ((lbl_1_bss_B1C.unk10C == 2) && (lbl_1_bss_B1C.unk110[0] >= 0x14)) {
        lbl_1_bss_134C = 3;
        MgSeqModeNext();
        HuAudSStreamFadeOut(lbl_1_data_238, 0x64);
        lbl_1_bss_B1C.unk100 = 0;
        lbl_1_bss_B1C.unk104 = 0;
    }
    if (var_r30 != 0) {
        if (lbl_1_bss_B1C.unk10C != 2) {
            lbl_1_bss_134C = 2;
        } else {
            lbl_1_bss_134C = 3;
        }
        MgSeqModeNext();
        HuAudSStreamFadeOut(lbl_1_data_238, 0x64);
        lbl_1_bss_B1C.unk100 = 0;
        lbl_1_bss_B1C.unk104 = 0;
        lbl_1_bss_B1C.unk110[0] = 0;
    }
    fn_1_5CCC(0);
}

void fn_1_2800(void) {

}

void fn_1_2804(void) {
    s32 var_r31;

    if (lbl_1_bss_B1C.unk10C == 2) {
        var_r31 = 0;
        while (var_r31 < 2) {
            fn_1_4050(var_r31);
            var_r31 += 1;
        }
        lbl_1_bss_B1C.unk100 = 0;
    }
    fn_1_5CCC(0);
}

void fn_1_2870(void) {
    Mtx sp20;
    Vec sp14;
    Vec sp8;
    s32 temp_r29;
    M554Obj *temp_r30;
    M554Obj *temp_r31;

    if (lbl_1_bss_B1C.unk10C == 2) {
        lbl_1_bss_133C = GameMesCreate(2, 2);
        lbl_1_bss_134C = 3;
        lbl_1_bss_B1C.unk110[0] = 0;
        HuAudJinglePlay(0x7B);
    } else {
        temp_r30 = lbl_1_bss_B1C.objs + (lbl_1_bss_B1C.unk10C + 0x4E);
        temp_r31 = lbl_1_bss_B1C.objs + (lbl_1_bss_B1C.unk10C + 3);
        temp_r29 = lbl_1_bss_B1C.rec[lbl_1_bss_B1C.unk10C].player;
        if (_CheckFlag(0x1000FU) == 0) {
            GwPlayer[temp_r29].mgCoinBonus = 0xA;
        }
        lbl_1_bss_133C = GameMesCreate(4, 3, lbl_1_bss_B1C.rec[lbl_1_bss_B1C.unk10C].chr, -1, -1, -1);
        HuAudJinglePlay(0x79);
        lbl_1_bss_98[2].center.x = temp_r30->pos.x;
        lbl_1_bss_98[2].center.y = 150.0f + temp_r30->pos.y;
        lbl_1_bss_98[2].center.z = 350.0f + temp_r30->pos.z;
        lbl_1_bss_98[2].rot.x = -32.0f;
        lbl_1_bss_98[2].rot.y = 0.0f;
        lbl_1_bss_98[2].rot.z = 0.0f;
        lbl_1_bss_98[2].zoom = 495.0f;
        omCameraViewMoveSimple(&lbl_1_bss_98[2], 0x3C);
        lbl_1_bss_134C = 0;
        lbl_1_bss_B1C.plr[lbl_1_bss_B1C.unk10C].shiftMode = 1;
        lbl_1_bss_B1C.plr[lbl_1_bss_B1C.unk10C].shiftMot = 3;
        lbl_1_bss_B1C.plr[lbl_1_bss_B1C.unk10C].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[lbl_1_bss_B1C.unk10C].shiftLen = 45.0f;
        lbl_1_bss_B1C.plr[lbl_1_bss_B1C.unk10C].shiftFlags = 0;
        Hu3DModelObjMtxGet(temp_r30->mdl, CharModelItemHookGet(lbl_1_bss_B1C.rec[lbl_1_bss_B1C.unk10C].chr, 1, 0), sp20);
        Hu3DModelHookReset(temp_r30->mdl);
        Hu3DMtxRotGet(sp20, &sp8);
        sp14.x = sp20[0][3];
        sp14.y = sp20[1][3];
        sp14.z = sp20[2][3];
        Hu3DModelPosSetV(temp_r31->mdl, &sp14);
        Hu3DModelRotSetV(temp_r31->mdl, &sp8);
        temp_r31->pos.x = sp14.x;
        temp_r31->pos.y = sp14.y;
        temp_r31->pos.z = sp14.z;
        temp_r31->rot.x = sp8.x;
        temp_r31->rot.y = sp8.y;
        temp_r31->rot.z = sp8.z;
        fn_1_78A8();
        lbl_1_bss_B1C.unk110[0] = 0;
        lbl_1_data_246[0] = lbl_1_data_246[1];
    }
    lbl_1_bss_B1C.unk100++;
    fn_1_5CCC(1);
}

void fn_1_2C74(void) {
    M554Obj *temp_r31;

    lbl_1_bss_B1C.unk110[0]++;
    if (lbl_1_bss_B1C.unk10C != 2) {
        temp_r31 = lbl_1_bss_B1C.objs + (lbl_1_bss_B1C.unk10C + 0x4E);
        if (lbl_1_bss_B1C.unk10C != 0) {
            temp_r31->rot.y += 8.0f;
            if (temp_r31->rot.y > 360.0f) {
                temp_r31->rot.y = 360.0f;
            }
        } else {
            temp_r31->rot.y -= 8.0f;
            if (temp_r31->rot.y < 0.0f) {
                temp_r31->rot.y = 0.0f;
            }
        }
        temp_r31 = lbl_1_bss_B1C.objs + (lbl_1_bss_B1C.unk10C + 3);
        if (lbl_1_bss_B1C.unk110[0] <= 0x5A) {
            temp_r31->pos.y += (8.0 * cos(PI_DEG((lbl_1_bss_B1C.unk110[0] * 0x5A) / 90)));
            temp_r31->pos.z -= (8.0 * sin(PI_DEG((lbl_1_bss_B1C.unk110[0] * 0x5A) / 90)));
            temp_r31->rot.x += 10.0f;
            Hu3DModelScaleSet(temp_r31->mdl, (90.0f - (f32) lbl_1_bss_B1C.unk110[0]) / 90.0f, (90.0f - (f32) lbl_1_bss_B1C.unk110[0]) / 90.0f, (90.0f - (f32) lbl_1_bss_B1C.unk110[0]) / 90.0f);
        }
        temp_r31 = lbl_1_bss_B1C.objs + (lbl_1_bss_B1C.unk10C + 5);
        if (lbl_1_bss_B1C.unk10C != 0) {
            temp_r31->rot.y -= 0.6428571428571429;
            if (temp_r31->rot.y < 0.0f) {
                temp_r31->rot.y = 0.0f;
            }
        } else {
            temp_r31->rot.y += 0.6428571428571429;
            if (temp_r31->rot.y > 0.0f) {
                temp_r31->rot.y = 0.0f;
            }
        }
        if ((lbl_1_bss_B1C.unk110[0] % 3) == 0) {
            lbl_1_data_244 -= 1;
            if (lbl_1_data_244 >= 0x40) {
                HuAudFXVolSet(lbl_1_data_23C.unk4, lbl_1_data_244);
            }
        }
    } else if (lbl_1_bss_B1C.unk110[0] == 0xB4) {
        HuAudFXFadeOut(lbl_1_data_23C.unk0, 0x14);
        HuAudFXFadeOut(lbl_1_data_23C.unk4, 0x14);
    }
    if ((GameMesStatGet(lbl_1_bss_133C) == 0) && (lbl_1_bss_B1C.unk110[0] >= 0xD2)) {
        GameMesKill(lbl_1_bss_133C);
        MgSeqModeNext();
    }
    fn_1_5CCC(1);
    fn_1_514C(lbl_1_bss_B1C.unk110[0]);
}

void fn_1_31C8(void) {
    lbl_1_bss_B1C.unk110[0]++;
    fn_1_514C(lbl_1_bss_B1C.unk110[0]);
    fn_1_5CCC(1);
}

void fn_1_3210(s32 arg0) {
    f32 temp_f31;
    s32 var_r28;
    s32 var_r31;
    M554Obj *temp_r30;
    M554Obj *temp_r29;

    if (arg0 == 0) {
        var_r31 = 0;
        var_r28 = 2;
    } else {
        var_r31 = arg0 - 1;
        var_r28 = arg0;
    }
    while (var_r31 < var_r28) {
        temp_r30 = lbl_1_bss_B1C.objs + (var_r31 + 0x4E);
        temp_r29 = lbl_1_bss_B1C.objs + (var_r31 + 5);
        temp_r30->pos.x = (f32) ((f64) lbl_1_bss_B1C.unk134[var_r31][0] * sin(PI_DEG(lbl_1_bss_B1C.unk134[var_r31][1])));
        temp_r30->pos.z = (f32) (-600.0 + ((f64) lbl_1_bss_B1C.unk134[var_r31][0] * cos(PI_DEG(lbl_1_bss_B1C.unk134[var_r31][1]))));
        temp_r30->rot.y = (f32) (180.0f + lbl_1_bss_B1C.unk134[var_r31][1]);
        temp_r29->pos.x = (f32) ((f64) (lbl_1_bss_B1C.unk134[var_r31][0] - 40.0f) * sin(PI_DEG(lbl_1_bss_B1C.unk134[var_r31][1])));
        temp_r29->pos.z = (f32) (-600.0 + ((f64) (lbl_1_bss_B1C.unk134[var_r31][0] - 40.0f) * cos(PI_DEG(lbl_1_bss_B1C.unk134[var_r31][1]))));
        temp_r29->rot.y = (f32) (temp_r30->rot.y - 180.0f);
        temp_f31 = (f32) (0.6000000238418579 + ((0.9 * (f64) (lbl_1_bss_B1C.unk134[var_r31][0] - 280.0f)) / 700.0));
        temp_r29->pos.y = (f32) (temp_r30->pos.y - 80.0f);
        Hu3DModelScaleSet(temp_r29->mdl, temp_f31, 1.0f, temp_f31);
        var_r31 += 1;
    }
}

void fn_1_3518(void) {
    M554Obj *temp_r0;

    temp_r0 = lbl_1_bss_B1C.objs + 2;
    if (lbl_1_bss_B1C.unk110[0]++ >= 0x1E) {
        lbl_1_bss_B1C.unk110[0] = 0;
        lbl_1_bss_B1C.unk120++;
    }
}

void fn_1_3578(s32 arg0) {
    s32 sp30[8][6] = {
        { -3, -2, 0, 1, 2, 3 },
        { -3, -1, -1, 0, 2, 2 },
        { -4, -2, -2, -1, 1, 1 },
        { -5, -3, -3, -2, -1, 0 },
        { -6, -4, -4, -3, -2, -1 },
        { -7, -5, -5, -4, -3, -2 },
        { -8, -6, -6, -5, -4, -3 },
        { -9, -7, -7, -6, -5, -4 },
    };
    f32 sp18[6] = { 0.5f, 0.75f, 1.0f, 1.25f, 1.5f, 1.75f };
    Vec spC;
    s32 var_r30;
    s16 temp_r29;
    M554Obj *unused;

    unused = lbl_1_bss_B1C.objs + (arg0 + 0x4E);
    lbl_1_bss_B1C.unk124[arg0][0] = fn_1_38D4(arg0);
    var_r30 = lbl_1_bss_B1C.unk120 / 5;
    if (var_r30 > 7) {
        var_r30 = 7;
    }
    lbl_1_bss_B1C.unk124[arg0][1] = sp30[var_r30][lbl_1_bss_B1C.unk124[arg0][0]];
    lbl_1_bss_B1C.unk134[arg0][0] += (f32) lbl_1_bss_B1C.unk124[arg0][1];
    if (lbl_1_bss_B1C.unk134[arg0][0] >= 1000.0f) {
        lbl_1_bss_B1C.unk134[arg0][0] = 1000.0f;
    }
    lbl_1_bss_B1C.plr[arg0].speed = sp18[lbl_1_bss_B1C.unk124[arg0][0]];
    if ((lbl_1_bss_B1C.plr[arg0].time >= 10.0f) && (lbl_1_data_24C[arg0] == 0)) {
        lbl_1_data_24C[arg0] = 0;
        Hu3D3Dto2D(&(lbl_1_bss_B1C.objs + (arg0 + 0x4E))->pos, 1, &spC);
        temp_r29 = (s16) (32.0f + ((64.0f * spC.x) / 576.0f));
        if (arg0 != 0) {
            HuAudFXPlayPan(0x88D, temp_r29);
        } else {
            HuAudFXPlayPan(0x88E, temp_r29);
        }
    }
    if ((lbl_1_data_24C[arg0] != 0) && (lbl_1_bss_B1C.plr[arg0].time < 2.0f)) {
        lbl_1_data_24C[arg0] = 0;
    }
}

s32 fn_1_38D4(s32 arg0) {
    s32 sp8[6] = { 0, 2, 5, 7, 10, 61 };
    s32 var_r29;
    s32 var_r31;
    s32 var_r30;

    lbl_1_bss_B1C.unk154[arg0][lbl_1_bss_B1C.unk110[0]] = 0;
    if (((lbl_1_bss_B1C.rec[arg0].btnDown & 0x40) != 0) && (lbl_1_data_254 != 0)) {
        lbl_1_data_254 = 0;
        lbl_1_bss_B1C.unk154[arg0][lbl_1_bss_B1C.unk110[0]] = 1;
    } else if (((lbl_1_bss_B1C.rec[arg0].btnDown & 0x20) != 0) && (lbl_1_data_254 != 1)) {
        lbl_1_data_254 = 1;
        lbl_1_bss_B1C.unk154[arg0][lbl_1_bss_B1C.unk110[0]] = 1;
    }
    var_r31 = 0;
    var_r29 = 0;
    while (var_r31 < 0x3C) {
        var_r30 = lbl_1_bss_B1C.unk110[0] - var_r31;
        if (var_r30 < 0) {
            var_r30 += 0x3C;
        }
        if (lbl_1_bss_B1C.unk154[arg0][var_r30] != 0) {
            var_r29 += 1;
        }
        var_r31 += 1;
    }
    var_r31 = 0;
    while (var_r31 < 6) {
        if (var_r29 > sp8[var_r31]) {
            var_r31 += 1;
        } else {
            break;
        }
    }
    return var_r31;
}

void fn_1_3AC8(s32 arg0) {
    memset(&lbl_1_bss_6C[arg0], 0, sizeof(M554Ctl6C));
    lbl_1_bss_6C[arg0].kind = lbl_1_bss_B1C.rec[arg0].dif - 1;
    lbl_1_bss_6C[arg0].count = fn_1_3B58(arg0);
}

s32 fn_1_3B58(s32 arg0) {
    s32 var_r31; // ORIGINAL BUG: not initialized; kind is always 0..3 in practice

    if (lbl_1_bss_6C[arg0].kind == 0) {
        if (lbl_1_bss_B1C.unk120 >= 6) {
            var_r31 = (rand8() % 8) + 0x19;
        } else {
            var_r31 = (rand8() % 5) + 0x14;
        }
    } else if (lbl_1_bss_6C[arg0].kind == 1) {
        if (lbl_1_bss_B1C.unk120 >= 0x12) {
            var_r31 = (rand8() % 8) + 6;
        } else {
            var_r31 = (rand8() % 4) + 6;
        }
    } else if (lbl_1_bss_6C[arg0].kind == 2) {
        if (lbl_1_bss_B1C.unk120 >= 0x14) {
            var_r31 = (rand8() % 3) + 6;
        } else {
            var_r31 = (rand8() % 3) + 5;
        }
    } else if (lbl_1_bss_6C[arg0].kind == 3) {
        if (lbl_1_bss_B1C.unk120 >= 0x19) {
            var_r31 = (rand8() % 4) + 4;
        } else {
            var_r31 = (rand8() % 3) + 3;
        }
    }
    return var_r31;
}

void fn_1_3D6C(s32 arg0) {
    lbl_1_bss_6C[arg0].count--;
    if (lbl_1_bss_6C[arg0].count <= 0) {
        if (lbl_1_bss_6C[arg0].side != 0) {
            lbl_1_bss_B1C.rec[arg0].btnDown = 0x40;
        } else {
            lbl_1_bss_B1C.rec[arg0].btnDown = 0x20;
        }
        lbl_1_bss_6C[arg0].side = lbl_1_bss_6C[arg0].side ^ 1;
        lbl_1_bss_6C[arg0].count = fn_1_3B58(arg0);
    }
}

void fn_1_4050(s32 arg0) {
    Mtx sp20;
    Vec sp14;
    Vec sp8;
    f32 temp_f31;
    M554Obj *temp_r29;
    M554Obj *temp_r30;
    M554Obj *temp_r28;

    temp_r29 = lbl_1_bss_B1C.objs + (arg0 + 0x4E);
    temp_r30 = lbl_1_bss_B1C.objs + (arg0 + 3);
    temp_r28 = lbl_1_bss_B1C.objs + (arg0 + 5);
    if (lbl_1_bss_B1C.unk110[arg0] == 0) {
        Hu3DModelObjMtxGet(temp_r29->mdl, CharModelItemHookGet(lbl_1_bss_B1C.rec[arg0].chr, 1, 0), sp20);
        Hu3DModelHookReset(temp_r29->mdl);
        Hu3DMtxRotGet(sp20, &sp8);
        sp14.x = sp20[0][3];
        sp14.y = sp20[1][3];
        sp14.z = sp20[2][3];
        Hu3DModelPosSetV(temp_r30->mdl, &sp14);
        Hu3DModelRotSetV(temp_r30->mdl, &sp8);
        temp_r30->pos.x = sp14.x;
        temp_r30->pos.y = sp14.y;
        temp_r30->pos.z = sp14.z;
        temp_r30->rot.x = sp8.x;
        temp_r30->rot.y = sp8.y;
        temp_r30->rot.z = sp8.z;
        lbl_1_bss_B1C.unk134[arg0][2] = lbl_1_bss_B1C.unk134[arg0][0];
        lbl_1_bss_B1C.unk134[arg0][3] = lbl_1_bss_B1C.unk134[arg0][1];
        lbl_1_bss_B1C.plr[arg0].shiftMode = 1;
        lbl_1_bss_B1C.plr[arg0].shiftMot = 4;
        lbl_1_bss_B1C.plr[arg0].shiftStart = 0.0f;
        lbl_1_bss_B1C.plr[arg0].shiftLen = 10.0f;
        lbl_1_bss_B1C.plr[arg0].shiftFlags = 0x40000001;
    }
    lbl_1_bss_B1C.unk110[arg0]++;
    if (lbl_1_bss_B1C.unk110[arg0] < 0x1E) {
        lbl_1_bss_B1C.unk134[arg0][0] -= 7.5;
        if (lbl_1_bss_B1C.unk10C == 2) {
            if (arg0 != 0) {
                lbl_1_bss_B1C.unk134[arg0][1] -= 17.75f;
            } else {
                lbl_1_bss_B1C.unk134[arg0][1] -= 22.25f;
            }
        } else {
            lbl_1_bss_B1C.unk134[arg0][1] -= 20.0f;
        }
        temp_r29->pos.y += (f32) (lbl_1_bss_B1C.unk110[arg0] / 4);
        temp_r29->rot.y += 15.0f;
    } else if (lbl_1_bss_B1C.unk110[arg0] < 0x3C) {
        lbl_1_bss_B1C.unk134[arg0][0] += 8.5;
        lbl_1_bss_B1C.unk134[arg0][1] -= 20.0f;
        temp_r29->pos.y += (f32) (lbl_1_bss_B1C.unk110[arg0] / 4);
        temp_r29->rot.z += 5.0f;
        temp_r29->rot.y += 15.0f;
        temp_r29->rot.x += 5.0f;
    } else {
        lbl_1_bss_B1C.unk134[arg0][0] += (30.0 + (f64) ((lbl_1_bss_B1C.unk110[arg0] - 0x3C) * 4));
        lbl_1_bss_B1C.unk134[arg0][1] -= 20.0f;
        temp_r29->pos.y += (f32) lbl_1_bss_B1C.unk110[arg0];
        temp_r29->rot.x += 5.0f;
        temp_r29->rot.y += 15.0f;
        temp_r29->rot.z += 5.0f;
    }
    temp_r29->pos.x = (f32) ((f64) lbl_1_bss_B1C.unk134[arg0][0] * sin(PI_DEG(lbl_1_bss_B1C.unk134[arg0][1])));
    temp_r29->pos.z = (f32) (-600.0 + ((f64) lbl_1_bss_B1C.unk134[arg0][0] * cos(PI_DEG(lbl_1_bss_B1C.unk134[arg0][1]))));
    if (lbl_1_bss_B1C.unk110[arg0] < 0xF) {
        if ((lbl_1_bss_B1C.unk110[arg0] % 4) != 0) {
            Hu3DModelAttrReset(temp_r28->mdl, 1U);
        } else {
            Hu3DModelAttrSet(temp_r28->mdl, 1U);
        }
        temp_f31 = 0.6f - (0.02f * (f32) lbl_1_bss_B1C.unk110[arg0]);
        Hu3DModelScaleSet(temp_r28->mdl, temp_f31, temp_f31, temp_f31);
    } else if (lbl_1_bss_B1C.unk110[arg0] < 0x1E) {
        if ((lbl_1_bss_B1C.unk110[arg0] % 2) != 0) {
            Hu3DModelAttrReset(temp_r28->mdl, 1U);
        } else {
            Hu3DModelAttrSet(temp_r28->mdl, 1U);
        }
        temp_f31 = 0.6f - (0.02f * (f32) lbl_1_bss_B1C.unk110[arg0]);
        Hu3DModelScaleSet(temp_r28->mdl, temp_f31, temp_f31, temp_f31);
    } else if (lbl_1_bss_B1C.unk110[arg0] == 0x1E) {
        Hu3DModelAttrSet(temp_r28->mdl, 1U);
    }
    if (lbl_1_bss_B1C.unk110[arg0] < 0x1E) {
        lbl_1_bss_B1C.unk134[arg0][2] -= 7.5;
        if (lbl_1_bss_B1C.unk10C == 2) {
            if (arg0 != 0) {
                lbl_1_bss_B1C.unk134[arg0][3] -= 12.75f;
            } else {
                lbl_1_bss_B1C.unk134[arg0][3] -= 17.25;
            }
        } else {
            lbl_1_bss_B1C.unk134[arg0][3] -= 15.0f;
        }
        temp_r30->pos.y += (f32) (lbl_1_bss_B1C.unk110[arg0] / 6);
    } else if (lbl_1_bss_B1C.unk110[arg0] < 0x3C) {
        lbl_1_bss_B1C.unk134[arg0][2] += 8.5;
        lbl_1_bss_B1C.unk134[arg0][3] -= 15.0f;
        temp_r30->pos.y += (f32) (lbl_1_bss_B1C.unk110[arg0] / 6);
    } else if (lbl_1_bss_B1C.unk110[arg0] < 0x5A) {
        lbl_1_bss_B1C.unk134[arg0][2] += 8.5;
        lbl_1_bss_B1C.unk134[arg0][3] -= 20.0f;
        temp_r30->pos.y += (f32) (lbl_1_bss_B1C.unk110[arg0] / 4);
    } else {
        lbl_1_bss_B1C.unk134[arg0][2] += (30.0 + (f64) ((lbl_1_bss_B1C.unk110[arg0] - 0x3C) * 4));
        lbl_1_bss_B1C.unk134[arg0][3] -= 20.0f;
        temp_r30->pos.y += (f32) lbl_1_bss_B1C.unk110[arg0];
    }
    temp_r30->pos.x = (f32) ((f64) lbl_1_bss_B1C.unk134[arg0][2] * sin(PI_DEG(lbl_1_bss_B1C.unk134[arg0][3])));
    temp_r30->pos.z = (f32) (-600.0 + ((f64) lbl_1_bss_B1C.unk134[arg0][2] * cos(PI_DEG(lbl_1_bss_B1C.unk134[arg0][3]))));
    temp_r30->rot.x -= 5.0f;
    temp_r30->rot.y += 10.0f;
    temp_r30->rot.z += 5.0f;
}

void fn_1_4D60(s32 arg0) {
    lbl_1_bss_B1C.unk134[arg0][0] += 4.0f;
    if (lbl_1_bss_B1C.unk134[arg0][0] > 1000.0f) {
        lbl_1_bss_B1C.unk134[arg0][0] = 1000.0f;
    }
    fn_1_3210(arg0 + 1);
    lbl_1_bss_B1C.plr[arg0].speed += 0.05f;
    if (lbl_1_bss_B1C.plr[arg0].speed > 1.5f) {
        lbl_1_bss_B1C.plr[arg0].speed = 1.5f;
    }
}

s32 fn_1_514C(s32 arg0) {
    f32 var_f31;
    s32 var_r29;
    s32 var_r28;
    M554Obj *temp_r30;

    var_r29 = 0;
    temp_r30 = lbl_1_bss_B1C.objs + 2;
    if (lbl_1_bss_B1C.unk10C != 2) {
        if (arg0 >= 0xF0) {
            arg0 = 0xF0;
        }
        var_f31 = 1.0f + (0.3f * (f32) arg0);
        if (var_f31 >= 50.0f) {
            var_f31 = 50.0f;
        }
        temp_r30->pos.y -= (1.0 + (6.0 * sin(PI_DEG((arg0 * 0x5A) / 240))));
    } else {
        arg0 -= 0x7D;
        if (arg0 > 0) {
            if (arg0 >= 0x3C) {
                arg0 = 0x3C;
            }
            var_f31 = (f32) -(1.0 + (100.0 * sin(PI_DEG((arg0 * 0x5A) / 60))));
            var_r28 = fn_1_A54();
            if (var_r28 > 1) {
                fn_1_A34();
            }
        } else {
            var_f31 = 0.0f;
        }
    }
    temp_r30->pos.z -= var_f31;
    return var_r29;
}

void fn_1_53B0(OMOBJ *obj) {
    s32 sp8[6] = { 300, 600, 900, 1200, 1800, 2400 };
    s32 sp20[12] = { 0, 1, 3, 2, 0, 2, 3, 1, 0, 1, 3, 1 };
    s32 var_r31;
    f32 temp_f31;
    f32 temp_f30;

    if (lbl_1_bss_134C != 0) {
        lbl_1_bss_1354 += 1;
        switch (lbl_1_bss_134C) {
        case 0:
            return;
        case 1:
            for (var_r31 = 0; var_r31 < 6; var_r31++) {
                if (lbl_1_bss_1354 == sp8[var_r31]) {
                    lbl_1_bss_1358.unk0 = lbl_1_bss_1358.unk0 + 2;
                    Hu3DMotionSpeedSet(lbl_1_bss_B1C.objs[0x4D].mdl, (f32) (1.0 + (0.1 * (f64) lbl_1_bss_1358.unk0)));
                    lbl_1_data_246[1] += 0x1F4;
                }
            }
            break;
        case 2:
            lbl_1_bss_1350 = lbl_1_bss_1350 + 1;
            if ((lbl_1_bss_1358.unk0 > -1) && (lbl_1_bss_1350 >= 5)) {
                lbl_1_bss_1358.unk0 = lbl_1_bss_1358.unk0 - 1;
                lbl_1_bss_1350 = 0;
            }
            break;
        case 3:
            lbl_1_bss_1350 = lbl_1_bss_1350 + 1;
            if (lbl_1_bss_1350 >= 5) {
                if (lbl_1_bss_1358.unk0 < 0x12) {
                    lbl_1_bss_1358.unk0 = lbl_1_bss_1358.unk0 + 1;
                }
                lbl_1_bss_1350 = 0;
            }
            break;
        }
        if (sp20[lbl_1_bss_1354 % 12] == 0) {
            Center.y = (f32) (290.0 - (0.8 * (f64) (lbl_1_bss_1358.unk0 + 1)));
        }
        if (sp20[lbl_1_bss_1354 % 12] == 1) {
            Center.y = 290.0f;
        }
        if (sp20[lbl_1_bss_1354 % 12] == 2) {
            Center.y = (f32) (290.0 + (0.8 * (f64) (lbl_1_bss_1358.unk0 + 1)));
        }
        if (sp20[lbl_1_bss_1354 % 12] == 3) {
            Center.y = (f32) (290.0 + (1.2 * (f64) (lbl_1_bss_1358.unk0 + 1)));
        }
        if (lbl_1_bss_1348 == 0) {
            temp_f31 = Hu3DMotionTimeGet(lbl_1_bss_B1C.objs[0x4D].mdl);
            temp_f30 = (f32) (1.0 + (0.1 * (f64) lbl_1_bss_1358.unk0));
            if ((temp_f31 + temp_f30) > 99.0f) {
                Hu3DMotionTimeSet(lbl_1_bss_B1C.objs[0x4D].mdl, (50.0f + (temp_f31 + temp_f30)) - 99.0f);
            }
        }
        if (lbl_1_data_246[0] != lbl_1_data_246[1]) {
            lbl_1_data_246[0] += 0xA;
            if (lbl_1_data_246[0] > lbl_1_data_246[1]) {
                lbl_1_data_246[0] = lbl_1_data_246[1];
            }
            HuAudFXPitchSet(lbl_1_data_23C.unk4, lbl_1_data_246[0]);
        }
    }
}

void fn_1_5A5C(void) {
    s32 var_r31;

    var_r31 = 0;
    while (var_r31 < 7) {
        memset(&lbl_1_bss_14[var_r31], 0, sizeof(M554Ctl14));
        var_r31 += 1;
    }
}

s32 fn_1_5AB0(void) {
    s32 var_r31;

    if (lbl_1_bss_B1C.unk120 <= 0xF) {
        var_r31 = (rand8() % 5) * 8;
        return 0x28 + var_r31 + (rand8() % 10);
    }
    if (lbl_1_bss_B1C.unk120 <= 0x14) {
        var_r31 = (rand8() % 5) * 7;
        return 0x23 + var_r31 + (rand8() % 9);
    }
    if (lbl_1_bss_B1C.unk120 <= 0x19) {
        var_r31 = (rand8() % 5) * 6;
        return 0x1E + var_r31 + (rand8() % 8);
    }
    if (lbl_1_bss_B1C.unk120 <= 0x1E) {
        var_r31 = (rand8() % 5) * 5;
        return 0x19 + var_r31 + (rand8() % 7);
    }
    var_r31 = (rand8() % 5) * 4;
    return 0x14 + var_r31 + (rand8() % 6);
}

void fn_1_5CCC(s32 arg0) {
    s32 var_r31;
    s32 var_r29;
    s32 var_r28;
    M554Obj *temp_r30;
    f32 var_f31;

    var_r31 = 0;
    while (var_r31 < 7) {
        temp_r30 = lbl_1_bss_B1C.objs + (var_r31 + 7);
        switch (lbl_1_bss_14[var_r31].state) {
        case 0:
            lbl_1_bss_14[var_r31].state = 1;
            if (lbl_1_bss_B1C.unk120 <= 0xF) {
                var_r29 = 0x28 + ((rand8() % 5) * 8) + (rand8() % 10);
            } else if (lbl_1_bss_B1C.unk120 <= 0x14) {
                var_r29 = 0x23 + ((rand8() % 5) * 7) + (rand8() % 9);
            } else if (lbl_1_bss_B1C.unk120 <= 0x19) {
                var_r29 = 0x1E + ((rand8() % 5) * 6) + (rand8() % 8);
            } else if (lbl_1_bss_B1C.unk120 <= 0x1E) {
                var_r29 = 0x19 + ((rand8() % 5) * 5) + (rand8() % 7);
            } else {
                var_r29 = 0x14 + ((rand8() % 5) * 4) + (rand8() % 6);
            }
            lbl_1_bss_14[var_r31].timer = var_r29;
            break;
        case 1:
            lbl_1_bss_14[var_r31].timer -= 1;
            if (lbl_1_bss_14[var_r31].timer <= 0) {
                Hu3DMotionTimeSet(temp_r30->mdl, 0.0f);
                Hu3DMotionSpeedSet(temp_r30->mdl, 1.0f);
                Hu3DModelAttrReset(temp_r30->mdl, 1U);
                lbl_1_bss_14[var_r31].state = 2;
                if (arg0 != 0) {
                    lbl_1_bss_14[var_r31].state = 3;
                }
                lbl_1_bss_14[var_r31].maxTime = Hu3DMotionMaxTimeGet(temp_r30->mdl);
            }
            break;
        case 2:
            var_f31 = Hu3DMotionTimeGet(temp_r30->mdl);
            if (var_f31 >= lbl_1_bss_14[var_r31].maxTime) {
                Hu3DModelAttrSet(temp_r30->mdl, 1U);
                lbl_1_bss_14[var_r31].state = 1;
                if (arg0 != 0) {
                    lbl_1_bss_14[var_r31].state = 3;
                }
                if (lbl_1_bss_B1C.unk120 <= 0xF) {
                    var_r28 = 0x28 + ((rand8() % 5) * 8) + (rand8() % 10);
                } else if (lbl_1_bss_B1C.unk120 <= 0x14) {
                    var_r28 = 0x23 + ((rand8() % 5) * 7) + (rand8() % 9);
                } else if (lbl_1_bss_B1C.unk120 <= 0x19) {
                    var_r28 = 0x1E + ((rand8() % 5) * 6) + (rand8() % 8);
                } else if (lbl_1_bss_B1C.unk120 <= 0x1E) {
                    var_r28 = 0x19 + ((rand8() % 5) * 5) + (rand8() % 7);
                } else {
                    var_r28 = 0x14 + ((rand8() % 5) * 4) + (rand8() % 6);
                }
                lbl_1_bss_14[var_r31].timer = var_r28;
            }
            break;
        }
        var_r31 += 1;
    }
    if (arg0 != 0) {
        lbl_1_bss_1348 = 1;
    }
}

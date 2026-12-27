#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/wipe.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/frand.h"
#include "game/window.h"
#include "datanum/char.h"

#include "REL/m548dll.h"

typedef struct M548Vec3 {
    f32 x;
    f32 y;
    f32 z;
} M548Vec3;




s32 lbl_1_data_398 = -1;

M548Pair lbl_1_data_39C[0x11] = {
    { -0.75f, -0.125f },
    { -0.75f, 0.125f },
    { -0.75f, 0.375f },
    { -0.75f, 0.625f },
    { -0.5f, 0.0f },
    { -0.5f, 0.25f },
    { -0.5f, 0.5f },
    { -0.25f, -0.125f },
    { -0.25f, 0.0f },
    { -0.25f, 0.125f },
    { -0.25f, 0.25f },
    { -0.25f, 0.375f },
    { -0.25f, 0.5f },
    { -0.25f, 0.625f },
    { -0.25f, 0.75f },
    { 0.0f, -0.125f },
    { 0.0f, 0.0f },
};

f32 lbl_1_data_424[0xD] = {
    24.0f, 24.0f, 24.0f, 20.0f, 28.0f, 24.0f, 24.0f, 28.0f, 28.0f, 28.0f, 28.0f, 28.0f, 28.0f,
};

M548Vec3 lbl_1_data_458[3] = { { 0.0f, 185.0f, 0.0f }, { -85.0f, 185.0f, 0.0f }, { 85.0f, 185.0f, 0.0f } };
M548Vec3 lbl_1_data_47C[3] = { { -20.0f, 0.0f, 0.0f }, { -20.0f, -21.0f, 0.0f }, { -20.0f, 21.0f, 0.0f } };
f32 lbl_1_data_4A0[3] = { 550.0f, 420.0f, 420.0f };
char lbl_1_data_4AC[0x1C] = "test11_tex_we-itemhook-r";
f32 lbl_1_data_4C8[4] = { 0.0f, 80.0f, -80.0f, 0.0f };
f32 lbl_1_data_4D8[4] = { 240.0f, 160.0f, 240.0f, 200.0f };
f32 lbl_1_data_4E8[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 lbl_1_data_4F8[4] = { 2.0f, 2.0f, 1.5f, 1.0f };

f32 lbl_1_bss_5D8;
M548Counter lbl_1_bss_5DC;
u8 lbl_1_bss_5EC;
s32 lbl_1_bss_5F0[2]; // only [0] is used

static const HuVecF lbl_1_rodata_118 = { 0.0f, 50.0f, 70.0f };

void fn_1_194C(void);
s32 fn_1_196C(void);
void fn_1_4FC4(HuVecF arg0);
void fn_1_5014(s32 arg0);
void fn_1_1D84(OMOBJ *obj);

void fn_1_1D84(OMOBJ *obj)
{
    s32 var_r30;
    s32 i;

    if (lbl_1_bss_3D0.unk4 != 9) {
        for (i = 0; i < 2; i++) {
            if ((i != 0 || lbl_1_bss_3D0.unk0 != 0) && lbl_1_bss_3F0.rec[i].motion == 1) {
                if (lbl_1_bss_3F0.rec[i].time >= 24.0f && lbl_1_bss_3F0.rec[i].time < 80.0f) {
                    lbl_1_bss_0[i].unk4 += 1;
                    if (lbl_1_bss_0[i].unk4 == lbl_1_bss_0[i].unk8) {
                        lbl_1_bss_0[i].unk4 = 0;
                        for (var_r30 = 0; var_r30 < lbl_1_bss_0[i].unkC; var_r30++) {
                            CharModelCryCreate(lbl_1_bss_3F0.chara[i].charNo, lbl_1_data_288[lbl_1_bss_3F0.chara[i].charNo].x, lbl_1_data_288[lbl_1_bss_3F0.chara[i].charNo].y);
                        }
                        if (lbl_1_bss_0[i].unk0 != 0) {
                            lbl_1_bss_0[i].unk8 = (rand8() % 10) + 0x3C;
                            lbl_1_bss_0[i].unk0 = 0;
                        } else {
                            lbl_1_bss_0[i].unk8 = 0xA;
                            lbl_1_bss_0[i].unk0 += 1;
                        }
                        lbl_1_bss_0[i].unkC = (rand8() % 2) + 6;
                    }
                }
            }
        }
    }
}

void fn_1_202C(void)
{
    s16 i;

    for (i = 1; i < 0xC; i++) {
        Hu3DModelPosSet(lbl_1_bss_3F0.slots->stage[i].model, lbl_1_bss_3F0.slots->stage[i].pos[0], lbl_1_bss_3F0.slots->stage[i].pos[1], lbl_1_bss_3F0.slots->stage[i].pos[2]);
        Hu3DModelRotSet(lbl_1_bss_3F0.slots->stage[i].model, lbl_1_bss_3F0.slots->stage[i].rot[0], lbl_1_bss_3F0.slots->stage[i].rot[1], lbl_1_bss_3F0.slots->stage[i].rot[2]);
    }
}

void fn_1_2148(void)
{
    s32 i;

    lbl_1_bss_3D0.unk0 = 0;
    lbl_1_bss_3D0.unk2 = 0;
    lbl_1_bss_3D0.unk4 = 9;
    lbl_1_bss_3D0.unk6 = 0;
    lbl_1_bss_3D0.unk8 = 0;
    lbl_1_bss_3D0.unkA = 0;
    lbl_1_bss_3D0.unkC = 0;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_3D0.unk10[i] = lbl_1_data_424[lbl_1_bss_3F0.chara[i].charNo] - 8.0f;
        lbl_1_bss_3D0.unk18[i] = lbl_1_data_424[lbl_1_bss_3F0.chara[i].charNo] - 8.0f;
    }
    for (i = 0; i < 3; i++) {
        lbl_1_bss_58[i].center.x = lbl_1_data_458[i].x;
        lbl_1_bss_58[i].center.y = lbl_1_data_458[i].y;
        lbl_1_bss_58[i].center.z = lbl_1_data_458[i].z;
        lbl_1_bss_58[i].rot.x = lbl_1_data_47C[i].x;
        lbl_1_bss_58[i].rot.y = lbl_1_data_47C[i].y;
        lbl_1_bss_58[i].rot.z = lbl_1_data_47C[i].z;
        lbl_1_bss_58[i].zoom = lbl_1_data_4A0[i];
    }
}

void fn_1_23A4(void)
{
    u8 var_r31;

    var_r31 = rand8() % 10;
    if (lbl_1_bss_5EC == var_r31) {
        var_r31 = (var_r31 + 1) % 10;
    }
    lbl_1_bss_5EC = var_r31;
    var_r31 += 7;
    if (lbl_1_bss_3F0.frame++ % 4 == 0) {
        Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[var_r31].x, lbl_1_data_39C[var_r31].y, 0.0f);
        HuAudFXPlay(0x83B);
    }
    if (WipeCheckEnd() == 0 && lbl_1_bss_3F0.frame > 0x78) {
        lbl_1_bss_3F0.frame = 0;
        lbl_1_bss_3F0.state++;
        var_r31 = 6;
        Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[var_r31].x, lbl_1_data_39C[var_r31].y, 0.0f);
        HuAudFXPlay(0x83C);
        lbl_1_bss_5F0[0] = 0;
    }
}

void fn_1_257C(void)
{
    s32 i;

    if (fn_1_4658(0) != 0) {
        lbl_1_bss_3D0.unk0 = 0;
        lbl_1_bss_3D0.unk2 = 0;
        lbl_1_bss_3D0.unk4 = 9;
        lbl_1_bss_3D0.unk6 = 0;
        lbl_1_bss_3D0.unk8 = 0;
        lbl_1_bss_3D0.unkA = 0;
        lbl_1_bss_3D0.unkC = 0;
        for (i = 0; i < 2; i++) {
            lbl_1_bss_3D0.unk10[i] = lbl_1_data_424[lbl_1_bss_3F0.chara[i].charNo] - 8.0f;
            lbl_1_bss_3D0.unk18[i] = lbl_1_data_424[lbl_1_bss_3F0.chara[i].charNo] - 8.0f;
        }
        for (i = 0; i < 3; i++) {
            lbl_1_bss_58[i].center.x = lbl_1_data_458[i].x;
            lbl_1_bss_58[i].center.y = lbl_1_data_458[i].y;
            lbl_1_bss_58[i].center.z = lbl_1_data_458[i].z;
            lbl_1_bss_58[i].rot.x = lbl_1_data_47C[i].x;
            lbl_1_bss_58[i].rot.y = lbl_1_data_47C[i].y;
            lbl_1_bss_58[i].rot.z = lbl_1_data_47C[i].z;
            lbl_1_bss_58[i].zoom = lbl_1_data_4A0[i];
        }
        lbl_1_bss_3F0.state++;
        lbl_1_bss_3F0.frame = 0;
        omCameraViewMoveSimple(&lbl_1_bss_58[0], 0x3C);
    }
}

void fn_1_282C(void)
{
    if (omCameraViewCheck(1) != 0) {
        lbl_1_bss_3F0.state++;
        lbl_1_bss_3F0.substate = 0;
        omCameraViewMoveSimple(&lbl_1_bss_58[1], 0x3C);
        MgSeqModeNext();
    }
}

void fn_1_2894(void)
{
    lbl_1_bss_54 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_54, 0x12C, 0, 0);
    MgTimerPosSet(lbl_1_bss_54, 288.0f, 64.0f);
}

void fn_1_2908(void)
{
    s32 wait;

    if (lbl_1_bss_5DC.unk0 == 0) {
        wait = (rand8() % 4) * 0x1E;
        lbl_1_bss_5DC.unk8 = wait + 0x1E + (rand8() % 30);
        lbl_1_bss_5DC.unk0++;
        return;
    }
    if (lbl_1_bss_5DC.unk8-- <= 0) {
        if (lbl_1_bss_3D0.unk2 != 0) {
            if ((rand8() % 3) != 0) {
                lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x100;
                return;
            }
            lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x200;
            return;
        }
        if ((rand8() % 3) != 0) {
            lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x200;
            return;
        }
        lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x100;
    }
}

void fn_1_2AD4(void)
{
    s16 prevCount = lbl_1_bss_3D0.unk4;
    s32 states[4] = { 1, 3, 5, 6 };

    if (omCameraViewCheck(1) != 0) {
        if (lbl_1_bss_3F0.substate == 0) {
            lbl_1_bss_54 = MgTimerCreate(0);
            MgTimerParamSet(lbl_1_bss_54, 0x12C, 0, 0);
            MgTimerPosSet(lbl_1_bss_54, 288.0f, 64.0f);
            MgTimerModeOnSet(lbl_1_bss_54, 1);
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_5DC.unk0 = 0;
            return;
        }
        if (lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].dif != 0) {
            if (lbl_1_bss_5DC.unk0 == 0) {
                lbl_1_bss_5DC.unk8 = (rand8() % 4) * 0x1E + 0x1E + (rand8() % 30);
                lbl_1_bss_5DC.unk0++;
            } else {
                if (lbl_1_bss_5DC.unk8-- <= 0) {
                    if (lbl_1_bss_3D0.unk2 != 0) {
                        if ((rand8() % 3) != 0) {
                            lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x100;
                        } else {
                            lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x200;
                        }
                    } else if ((rand8() % 3) != 0) {
                        lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x200;
                    } else {
                        lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown = 0x100;
                    }
                }
            }
        }
        if ((lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown & 0x100) != 0) {
            lbl_1_bss_3D0.unk4 -= 1;
        } else if ((lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].btnDown & 0x200) != 0) {
            lbl_1_bss_3D0.unk4 -= 2;
        }
        if (prevCount != lbl_1_bss_3D0.unk4) {
            lbl_1_bss_3F0.substate = 0;
            MgTimerKill(lbl_1_bss_54);
            lbl_1_bss_54 = NULL;
            if (lbl_1_bss_3D0.unk4 > 0) {
                lbl_1_bss_3D0.unkC = 0;
                if (lbl_1_bss_3D0.unk2 != 0) {
                    lbl_1_bss_3F0.state = states[lbl_1_bss_3D0.unk6];
                    lbl_1_bss_3D0.unkA = 0;
                    lbl_1_bss_3D0.unk8 = 0;
                    if (lbl_1_bss_3F0.count > 3) {
                        if ((rand8() % 2) != 0) {
                            lbl_1_bss_3F0.state = states[2];
                            return;
                        }
                    }
                    HuAudFXPlay(0x83F);
                    if (fn_1_196C() != 0) {
                        lbl_1_bss_3F0.state = 7;
                    }
                } else {
                    if (lbl_1_bss_3F0.count >= 2) {
                        lbl_1_bss_3D0.unk2 = 1;
                    }
                    HuAudFXPlay(0x83E);
                    lbl_1_bss_3D0.unk8 = prevCount - lbl_1_bss_3D0.unk4;
                    lbl_1_bss_3D0.unkA = 0;
                    lbl_1_bss_3F0.state = states[3];
                    lbl_1_bss_3F0.substate = 0;
                }
            } else {
                lbl_1_bss_3D0.unk4 = 0;
                lbl_1_bss_3F0.state = 4;
                lbl_1_bss_3D0.unkA = 0;
                lbl_1_bss_3D0.unk8 = 0;
            }
        } else if (MgTimerDoneCheck(lbl_1_bss_54) != 0) {
            lbl_1_bss_3D0.unk4 = 0;
            lbl_1_bss_3F0.state = 4;
            lbl_1_bss_3F0.substate = 0;
            lbl_1_bss_3D0.unkA = 0;
            lbl_1_bss_3D0.unk8 = 0;
        }
    }
}

// Model slot idx + 12 of the models block (0/1: characters, 2: shadow, 3..7: extras)
#define MODEL_AT(idx) (((M548Slot *) lbl_1_bss_3F0.slots)[(idx) + 12].model)

void fn_1_309C(void)
{
    s32 tbl[2] = { 0, 2 };
    M548Vec3 sp10;

    switch (lbl_1_bss_3F0.substate) {
    case 0:
        fn_1_194C();
        lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].speed = 1.0f;
        lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attrReset = 0x40000001;
        lbl_1_bss_3F0.substate++;
        lbl_1_bss_3D0.unkC = 0;
        return;
    case 1:
        lbl_1_bss_3D0.unkC++;
        Hu3DModelObjPosGet(MODEL_AT(lbl_1_bss_3D0.unk6), lbl_1_data_4AC, (HuVecF *) &sp10);
        sp10.y -= lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk4;
        lbl_1_bss_44.y = sp10.y + lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk14;
        if (lbl_1_bss_3D0.unk6 != 0) {
            lbl_1_bss_44.x = sp10.x + (lbl_1_bss_384[1].unk10 - lbl_1_bss_384[1].unk0);
        } else {
            lbl_1_bss_44.x = sp10.x + -(lbl_1_bss_384[0].unk10 - lbl_1_bss_384[0].unk0);
        }
        if (lbl_1_bss_3D0.unkC == 0x14) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_3D0.unkC = 0;
            lbl_1_bss_38.y = 300.0f - lbl_1_bss_44.y;
            lbl_1_bss_38.z = lbl_1_bss_44.y;
            lbl_1_bss_38.x = lbl_1_bss_44.x;
            omCameraViewMoveSimple(&lbl_1_bss_58[((lbl_1_bss_3D0.unk6 ^ 1) + 1)], 0x18);
            HuAudFXPanning(HuAudFXPlay(0x842), (s16) (0x50 - (lbl_1_bss_3D0.unk6 << 5)));
        }
        break;
    case 2:
        lbl_1_bss_3D0.unkC++;
        if (lbl_1_bss_3D0.unkC == 4) {
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].motion = 1;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].time = 1.0f;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].speed = 1.0f;
        }
        lbl_1_bss_44.x = lbl_1_bss_44.x - (lbl_1_bss_38.x / 12.0f);
        lbl_1_bss_44.y = (f32) ((f64) lbl_1_bss_38.z + ((f64) lbl_1_bss_38.y * sin((3.141592653589793 * (f64) ((lbl_1_bss_3D0.unkC * 0x5A) / 12)) / 180.0)));
        if (lbl_1_bss_3D0.unkC == 0xC) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_44.x = 0.0f;
            lbl_1_bss_44.y = 300.0f;
            lbl_1_bss_3D0.unkC = 0;
            lbl_1_bss_38.x = lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk8 + (lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk10 - lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk0);
            lbl_1_bss_38.y = (300.0f - lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unkC) - (lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk14 - lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk4);
        }
        break;
    case 3:
        lbl_1_bss_3D0.unkC++;
        if (lbl_1_bss_3D0.unk6 != 0) {
            lbl_1_bss_44.x = lbl_1_bss_44.x - (lbl_1_bss_38.x / lbl_1_bss_3D0.unk10[(lbl_1_bss_3D0.unk6 ^ 1)]);
        } else {
            lbl_1_bss_44.x = lbl_1_bss_44.x + (lbl_1_bss_38.x / lbl_1_bss_3D0.unk10[(lbl_1_bss_3D0.unk6 ^ 1)]);
        }
        lbl_1_bss_44.y = (f32) ((f64) (lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk14 - lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk4)
                                + ((f64) lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unkC
                                   + ((f64) lbl_1_bss_38.y * sin((3.141592653589793 * (f64) (90.0f + ((f32) (lbl_1_bss_3D0.unkC * 0x5A) / lbl_1_bss_3D0.unk10[(lbl_1_bss_3D0.unk6 ^ 1)]))) / 180.0))));
        if ((f32) lbl_1_bss_3D0.unkC == lbl_1_bss_3D0.unk18[(lbl_1_bss_3D0.unk6 ^ 1)]) {
            lbl_1_bss_3D0.unkC = 0;
            lbl_1_bss_3F0.substate++;
            if (lbl_1_bss_3D0.unk6 != 0) {
                lbl_1_bss_44.x = -lbl_1_bss_38.x;
            } else {
                lbl_1_bss_44.x = lbl_1_bss_38.x;
            }
            lbl_1_bss_44.y = lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unkC + (lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk14 - lbl_1_bss_384[(lbl_1_bss_3D0.unk6 ^ 1)].unk4);
            HuAudFXPlay(0x841);
        }
        break;
    case 4:
        lbl_1_bss_3D0.unkC++;
        Hu3DModelObjPosGet(MODEL_AT(lbl_1_bss_3D0.unk6 ^ 1), lbl_1_data_4AC, (HuVecF *) &sp10);
        if (lbl_1_bss_3D0.unk6 != 0) {
            lbl_1_bss_44.x = sp10.x - (lbl_1_bss_384[0].unk10 - lbl_1_bss_384[0].unk0);
            lbl_1_bss_44.y = sp10.y + (lbl_1_bss_384[0].unk14 - lbl_1_bss_384[0].unk4);
        } else {
            lbl_1_bss_44.x = sp10.x + (lbl_1_bss_384[1].unk10 - lbl_1_bss_384[1].unk0);
            lbl_1_bss_44.y = sp10.y + (lbl_1_bss_384[1].unk14 - lbl_1_bss_384[1].unk4);
        }
        if (lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].time == 49.0f) {
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].speed = 0.0f;
        }
        if (lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].time >= 50.0f) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_3F0.state = tbl[lbl_1_bss_3D0.unk6 ^ 1];
            lbl_1_bss_3F0.substate = 0;
            lbl_1_bss_3F0.count++;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].time = 50.0f;
            lbl_1_bss_3D0.unk6 = lbl_1_bss_3D0.unk6 ^ 1;
        }
        if (lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].time == 110.0f) {
            lbl_1_bss_3D0.unk0 = 1;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].motion = 0;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].motionPrev = 0;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].speed = 1.0f;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attr = 0x40000001;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attrPrev = 0x40000001;
            Hu3DMotionShiftSet(MODEL_AT(lbl_1_bss_3D0.unk6), lbl_1_bss_3F0.motions[lbl_1_bss_3D0.unk6][0], 0.0f, 10.0f, 0x40000001);
        }
        break;
    }
}

// NONMATCHING: stack slot order of vec vs the by-value HuVecF temp is swapped, and the original reads vec through a pointer register (r31)
void fn_1_3DCC(void)
{
    HuVecF vec;
    HuVecF *vecp;

    switch (lbl_1_bss_3F0.substate) {
    case 0:
        memcpy(&lbl_1_bss_58[0], &lbl_1_bss_58[lbl_1_bss_3D0.unk6 + 1], sizeof(OMCAMERAVIEW));
        if (lbl_1_bss_3D0.unk6 != 0) {
            lbl_1_bss_58[0].center.x = lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk10;
        } else {
            lbl_1_bss_58[0].center.x = -lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk10;
        }
        lbl_1_bss_58[0].zoom = 250.0f;
        if (lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].charNo == 8) {
            lbl_1_bss_58[0].zoom = 400.0f;
        }
        lbl_1_bss_58[0].rot.y = 0.0f;
        omCameraViewMoveSimple(&lbl_1_bss_58[0], 0xF);
        lbl_1_bss_3F0.substate++;
        return;
    case 1:
        if (omCameraViewCheck(1) != 0) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_3F0.frame = 0;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].motion = 4;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6 ^ 1].attrReset = 0x40000001;
            Hu3DModelRotSet(lbl_1_bss_3F0.slots->chara[lbl_1_bss_3D0.unk6 ^ 1].model, 0.0f, 0.0f, 0.0f);
            return;
        }
        return;
    case 2:
        if (lbl_1_bss_3F0.frame++ > 0x14) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_3F0.frame = 0;
            lbl_1_bss_5F0[0] = 0;
            Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, -0.015625f, 0.0f);
            return;
        }
        break;
    case 3:
        lbl_1_bss_3F0.frame++;
        if (lbl_1_bss_3F0.frame == 8) {
            Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[0].x, 0.0f, 0.0f);
            Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, -0.015625f, 0.0f);
        }
        if (lbl_1_bss_3F0.frame == 0x10) {
            Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[0].x, lbl_1_data_39C[0].y, 0.0f);
            HuAudFXPlay(0x83D);
            HuAudSStreamFadeOut(lbl_1_data_398, 0x64);
        }
        if (lbl_1_bss_3F0.frame >= 0xC && fn_1_4658(0) != 0) {
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_58[0].zoom = 750.0f;
            lbl_1_bss_58[0].rot.x = -25.0f;
            lbl_1_bss_3F0.unkCC = (f32) ((lbl_1_bss_3D0.unk6 * 0x12C) - 0x96);
            lbl_1_bss_3F0.unkD0 = (f32) (100.0 + (0.85 * (750.0 * sin(0.4363323129985824))));
            lbl_1_bss_3F0.unkD4 = (f32) (0.85 * (750.0 * cos(0.4363323129985824)));
            lbl_1_bss_3F0.unkD8 = 0.0f;
            lbl_1_bss_3F0.frame = 0;
            lbl_1_bss_3F0.unkB4 = 0;
            vec = lbl_1_rodata_118;
            vec.x = -120.0f + (f32) (lbl_1_bss_3D0.unk6 * 0xF0);
            vecp = &vec;
            fn_1_4FC4(*vecp);
            omCameraViewMoveSimple(&lbl_1_bss_58[0], 0x14);
            omVibrate(lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].player, 0x28, 4, 2);
            return;
        }
        break;
    case 4:
        if (omCameraViewCheck(1) != 0) {
            lbl_1_bss_3F0.frame++;
            if (lbl_1_bss_3F0.frame == 0x14) {
                omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_5098);
                HuAudFXPanning(HuAudFXPlay(0x843), (s16) (0x50 - (lbl_1_bss_3D0.unk6 << 5)));
            }
            if (lbl_1_bss_3F0.frame == 0x1A) {
                omVibrate(lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].player, 0x78, 0xC, 0);
                Hu3DModelAttrSet(lbl_1_bss_3F0.slots->shadow.model, 1);
                omAddObjEx(lbl_1_bss_3F0.chara[0].objMan, 0x7FDA, 0, 0, -1, fn_1_4AA0);
                lbl_1_bss_3F0.unkC0 = 1.0f;
                lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].motion = 2;
                lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].speed = 0.0f;
                lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].time = 0.0f;
                lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attrReset = 0x40000001;
                Hu3DModelRotSet(lbl_1_bss_3F0.slots->chara[lbl_1_bss_3D0.unk6].model, 0.0f, 0.0f, 0.0f);
            }
            if (lbl_1_bss_3F0.frame > 0x78) {
                MgSeqModeNext();
                lbl_1_bss_3F0.state = 0;
                lbl_1_bss_3F0.substate = 0;
            }
        }
        break;
    }
}

s32 fn_1_4658(s16 arg0)
{
    f32 sp28[7] = { 5.0f, 0.0f, -5.0f, 0.0f, 5.0f, 0.0f, -5.0f };
    f32 spC[7] = { -5.0f, 5.0f, -5.0f, 5.0f, -5.0f, 5.0f, 5.0f };
    s32 var_r31;

    switch (lbl_1_bss_5F0[0]) {
    case 0:
        for (var_r31 = 0; var_r31 < 7; var_r31++) {
            memcpy(&lbl_1_bss_58[var_r31 + 1], &lbl_1_bss_58[0], sizeof(OMCAMERAVIEW));
            if (arg0 != 0) {
                lbl_1_bss_58[var_r31 + 1].zoom += 5.0f * spC[var_r31];
                lbl_1_bss_58[0].rot.z = (f32) ((lbl_1_bss_3D0.unk6 * 0x32) - 0x19);
                if (var_r31 == 3) {
                    lbl_1_bss_58[var_r31 + 1].rot.z = (f32) ((lbl_1_bss_3D0.unk6 * 0x50) - 0x2D);
                }
                if (var_r31 == 4) {
                    lbl_1_bss_58[var_r31 + 1].rot.z = (f32) ((lbl_1_bss_3D0.unk6 * 0x32) - 0x19);
                }
                if (var_r31 == 5) {
                    lbl_1_bss_58[var_r31 + 1].rot.z = (f32) ((lbl_1_bss_3D0.unk6 * 0x46) - 0x23);
                }
                if (var_r31 >= 6) {
                    lbl_1_bss_58[var_r31 + 1].rot.z = (f32) ((lbl_1_bss_3D0.unk6 * 0x32) - 0x19);
                }
            } else {
                lbl_1_bss_58[var_r31 + 1].zoom += 3.0f * spC[var_r31];
            }
        }
        lbl_1_bss_5F0[0] += 1;
        lbl_1_bss_3F0.unkB4 = 0;
        break;
    case 1:
        omCameraViewMoveSimple(&lbl_1_bss_58[lbl_1_bss_3F0.unkB4], 1);
        lbl_1_bss_3F0.unkB4 = (lbl_1_bss_3F0.unkB4 + 1) & 7;
        lbl_1_bss_5F0[0] += 1;
        break;
    case 2:
        if (omCameraViewCheck(1) != 0) {
            if (lbl_1_bss_3F0.unkB4 != 0) {
                omCameraViewMoveSimple(&lbl_1_bss_58[lbl_1_bss_3F0.unkB4], 1);
                lbl_1_bss_3F0.unkB4 = (lbl_1_bss_3F0.unkB4 + 1) & 7;
            } else {
                return 1;
            }
        }
        break;
    }
    return 0;
}

void fn_1_4AA0(OMOBJ *obj)
{
    s32 sp8;
    HSFMATERIAL *var_r31;
    s32 temp_r30;
    HU3DMODEL *temp_r29;
    s16 temp_r28;
    s32 var_r27;
    HSFDATA *temp_r26;
    f32 var_f31;

    temp_r28 = lbl_1_bss_3D0.unk6;
    sp8 = 1;
    temp_r29 = &Hu3DData[lbl_1_bss_3F0.slots->chara[temp_r28].model];
    temp_r26 = temp_r29->hsf;
    var_r31 = temp_r26->material;
    if (0.0f == lbl_1_bss_3F0.unkC0) {
        lbl_1_bss_3F0.unkB8++;
        temp_r30 = lbl_1_bss_3F0.unkB8;
        if (temp_r30 == 0x19) {
            HuAudFXPlay(0x844);
        }
        if (temp_r30 <= 0x19) {
            lbl_1_bss_5F0[0] = 0;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].time = (f32) ((10.0f * (f32) temp_r30) / 25.0f);
            Hu3DModelPosSet(lbl_1_bss_3F0.slots->chara[temp_r28].model, lbl_1_bss_3F0.unkCC, (lbl_1_bss_3F0.unkD0 * (f32) temp_r30) / 25.0f, (lbl_1_bss_3F0.unkD4 * (f32) temp_r30) / 25.0f);
        } else if (lbl_1_bss_3F0.unkD8 == 0.0f) {
            if (fn_1_4658(1) != 0) {
                lbl_1_bss_3F0.unkD8 = 1.0f;
            }
        } else if (lbl_1_bss_3F0.unkD8 < 60.0f) {
            lbl_1_bss_3F0.unkD0 -= 10.0 * sin((3.141592653589793 * lbl_1_bss_3F0.unkD8) / 180.0);
            Hu3DModelPosSet(lbl_1_bss_3F0.slots->chara[temp_r28].model, lbl_1_bss_3F0.unkCC, lbl_1_bss_3F0.unkD0, lbl_1_bss_3F0.unkD4);
            lbl_1_bss_3F0.unkD8 += 1.0f;
        } else {
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attr = 1;
        }
        return;
    }
    lbl_1_bss_3F0.unkC0 -= 0.2;
    if (lbl_1_bss_3F0.unkC0 < 0.0f) {
        lbl_1_bss_3F0.unkC0 = 0.0f;
    }
    var_f31 = lbl_1_bss_3F0.unkC0;
    if (var_f31 >= 0.4) {
        for (var_r27 = 0; var_r27 < temp_r29->hsf->materialNum; var_r27++, var_r31++) {
            var_r31->color[0] = var_r31->color[0] * var_f31;
            var_r31->color[1] = var_r31->color[1] * var_f31;
            var_r31->color[2] = var_r31->color[2] * var_f31;
        }
    }
}

static const M548Vec3F lbl_1_rodata_1C8 = { 0.0f, 0.0f, 0.0f };

void fn_1_4F44(void)
{
    M548Vec3F sp8;
    M548Vec3F *var_r31;

    sp8 = lbl_1_rodata_1C8;
    var_r31 = &sp8;
    lbl_1_bss_3B8.pos = *var_r31;
    lbl_1_bss_3B8.unk0 = lbl_1_bss_3B8.unk4 = lbl_1_bss_3B8.unk8 = 0;
}

void fn_1_4FC4(HuVecF arg0)
{
    lbl_1_bss_3B8.unk0 = 1;
    lbl_1_bss_3B8.unk4 = lbl_1_bss_3B8.unk8 = 0;
    lbl_1_bss_3B8.pos = *(M548Vec3F *) &arg0;
}

void fn_1_5014(s32 arg0)
{
    s32 var_r31;

    for (var_r31 = 0; var_r31 < 4; var_r31++) {
        s16 temp_r30 = MODEL_AT(var_r31 + 3);
        if (arg0 != 0) {
            Hu3DModelAttrReset(temp_r30, 0x400000U);
        } else {
            Hu3DModelAttrSet(temp_r30, 0x400000U);
        }
    }
}

void fn_1_5098(OMOBJ *obj)
{
    s32 var_r30;
    s16 temp_r31;
    f32 temp_f31;
    f32 temp_f30;

    switch (lbl_1_bss_3B8.unk0) {
    case 0:
        return;
    case 1:
        temp_r31 = lbl_1_bss_3F0.slots->extra[0].model;
        Hu3DModelPosSet(temp_r31, lbl_1_bss_3B8.pos.x, lbl_1_bss_3B8.pos.y, lbl_1_bss_3B8.pos.z);
        Hu3DModelScaleSet(temp_r31, 1.5f, 1.5f, 1.0f);
        Hu3DModelAttrReset(temp_r31, 1);
        Hu3DMotionTimeSet(temp_r31, 0.0f);
        lbl_1_bss_3B8.unk8 = 0;
        lbl_1_bss_3B8.unk0++;
        break;
    case 2:
        temp_r31 = MODEL_AT((lbl_1_bss_3B8.unk8 % 4) + 4);
        Hu3DModelPosSet(temp_r31, lbl_1_bss_3B8.pos.x + lbl_1_data_4C8[lbl_1_bss_3B8.unk8 % 4],
                        lbl_1_bss_3B8.pos.y + lbl_1_data_4D8[lbl_1_bss_3B8.unk8 % 4],
                        lbl_1_bss_3B8.pos.z + lbl_1_data_4E8[lbl_1_bss_3B8.unk8 % 4]);
        Hu3DModelScaleSet(temp_r31, 1.25f, 1.25f, 1.0f);
        Hu3DModelAttrReset(temp_r31, 1);
        Hu3DMotionTimeSet(temp_r31, 0.0f);
        Hu3DMotionSpeedSet(temp_r31, lbl_1_data_4F8[lbl_1_bss_3B8.unk8 % 4]);
        lbl_1_bss_3B8.unk4 = 0;
        lbl_1_bss_3B8.unk0++;
        break;
    case 3:
        if (++lbl_1_bss_3B8.unk4 >= 6) {
            lbl_1_bss_3B8.unk8++;
            if (lbl_1_bss_3B8.unk8 == 4) {
                lbl_1_bss_3B8.unk0++;
            } else {
                lbl_1_bss_3B8.unk0--;
            }
        }
        break;
    case 4:
        temp_f31 = Hu3DMotionTimeGet(lbl_1_bss_3F0.slots->extra[4].model);
        temp_f30 = Hu3DMotionMaxTimeGet(lbl_1_bss_3F0.slots->extra[4].model);
        if (!(temp_f31 < temp_f30)) {
            lbl_1_bss_3B8.unk0 = 0;
        }
        break;
    }
    for (var_r30 = 0; var_r30 < 4; var_r30++) {
        temp_r31 = MODEL_AT(var_r30 + 3);
        temp_f31 = Hu3DMotionTimeGet(temp_r31);
        temp_f30 = Hu3DMotionMaxTimeGet(temp_r31);
        if (!(temp_f31 < temp_f30)) {
            Hu3DModelAttrSet(temp_r31, 1);
        }
    }
}

void fn_1_54C0(void)
{
    s32 sp18[3] = { 1, 3, 0 };
    s32 sp8[4] = { 1, 3, 4, 7 };

    switch (lbl_1_bss_3F0.substate) {
    case 0:
        lbl_1_bss_3F0.substate = sp8[rand8() % 4];
        HuAudFXPlay(0x840);
        lbl_1_bss_3F0.frame = 0;
        break;
    case 1:
        lbl_1_bss_3F0.substate++;
        lbl_1_bss_3F0.frame = -0x1E;
        break;
    case 2:
        
        if (lbl_1_bss_3F0.frame++ > 0x1E) {
            lbl_1_bss_3F0.substate = 0;
        }
        break;
    case 3:
        omVibrate(lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].player, 0x14, 0xC, 0);
        lbl_1_bss_3F0.frame = -0x1E;
        lbl_1_bss_3F0.substate = 2;
        break;
    case 4:
        memcpy(&lbl_1_bss_58[0], &lbl_1_bss_58[lbl_1_bss_3D0.unk6 + 1], sizeof(OMCAMERAVIEW));
        if (lbl_1_bss_3D0.unk6 != 0) {
            lbl_1_bss_58[0].center.x = lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk10;
        } else {
            lbl_1_bss_58[0].center.x = -lbl_1_bss_384[lbl_1_bss_3D0.unk6].unk10;
        }
        lbl_1_bss_58[0].zoom = 250.0f;
        lbl_1_bss_58[0].rot.y = 0.0f;
        if (lbl_1_bss_3F0.chara[lbl_1_bss_3D0.unk6].charNo == 8) {
            lbl_1_bss_58[0].zoom = 400.0f;
        }
        omCameraViewMoveSimple(&lbl_1_bss_58[0], 0xF);
        lbl_1_bss_3F0.substate++;
        break;
    case 5:
        if (omCameraViewCheck(1) != 0) {
            
            if (lbl_1_bss_3F0.frame++ > 0x14) {
                memcpy(&lbl_1_bss_58[0], &lbl_1_bss_58[lbl_1_bss_3D0.unk6 + 1], sizeof(OMCAMERAVIEW));
                omCameraViewMoveSimple(&lbl_1_bss_58[0], 0xF);
                lbl_1_bss_3F0.substate++;
            }
        }
        break;
    case 6:
        if (omCameraViewCheck(1) != 0) {
            lbl_1_bss_3F0.substate = 0;
        }
        break;
    case 7:
        Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, -0.0078125f, 0.0f);
        lbl_1_bss_3F0.substate++;
        lbl_1_bss_3F0.frame = 0;
        break;
    case 8:
        
        if (lbl_1_bss_3F0.frame++ > 0xE) {
            Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[1].x, 0.125f + lbl_1_data_39C[1].y, 0.0f);
            Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, -0.0078125f, 0.0f);
            lbl_1_bss_3F0.substate++;
            lbl_1_bss_3F0.frame = 0;
        }
        break;
    case 9:
        
        if (lbl_1_bss_3F0.frame++ > 0xE) {
            Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[1].x, lbl_1_data_39C[1].y, 0.0f);
            lbl_1_bss_3F0.frame = 0;
            lbl_1_bss_3F0.substate = 2;
        }
        break;
    }
    if (lbl_1_bss_3F0.substate == 0) {
        lbl_1_bss_3F0.state = sp18[lbl_1_bss_3D0.unk6];
        lbl_1_bss_3F0.frame = 0;
    }
}

void fn_1_59FC(void)
{
    s32 sp0C[2] = { 1, 3 };
    s32 sp8 = 0;

    switch (lbl_1_bss_3F0.substate) {
    case 0:
        lbl_1_bss_3F0.substate++;
        lbl_1_bss_5D2.unk2 = lbl_1_bss_3D0.unk8 * 0x10;
        lbl_1_bss_5D2.unk0 = -1;
        if (lbl_1_bss_3D0.unk4 == 6) {
            if (lbl_1_bss_3D0.unk8 == 1) {
                lbl_1_bss_5D2.unk0 = 8;
            } else {
                lbl_1_bss_5D2.unk0 = 0x18;
            }
        }
        if (lbl_1_bss_3D0.unk4 == 5 && lbl_1_bss_3D0.unk8 == 2) {
            lbl_1_bss_5D2.unk0 = 8;
        }
        if (lbl_1_bss_3D0.unk4 == 3) {
            lbl_1_bss_5D2.unk2 = 0x10;
        }
        if (lbl_1_bss_3D0.unk2 != 0) {
            lbl_1_bss_5D2.unk0 = 8;
            lbl_1_bss_5D2.unk2 = 0x10;
        }
        lbl_1_bss_5D8 = -0.015625f;
        Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, lbl_1_bss_5D8, 0.0f);
        return;
    case 1:
        lbl_1_bss_3D0.unkA++;
        if (lbl_1_bss_3D0.unkA == lbl_1_bss_5D2.unk0) {
            if (lbl_1_bss_3D0.unk2 != 0) {
                Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[1].x, 0.125f + lbl_1_data_39C[1].y, 0.0f);
            } else {
                Hu3DTexScrollPosSet(lbl_1_bss_3B4, lbl_1_data_39C[3].x, 0.125f + lbl_1_data_39C[3].y, 0.0f);
            }
            Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, lbl_1_bss_5D8, 0.0f);
        }
        if (lbl_1_bss_3D0.unkA == lbl_1_bss_5D2.unk2) {
            Hu3DTexScrollPosMoveSet(lbl_1_bss_3B4, 0.0f, 0.0f, 0.0f);
            lbl_1_bss_3F0.state = sp0C[lbl_1_bss_3D0.unk6];
            lbl_1_bss_3F0.substate = 0;
            lbl_1_bss_3D0.unkA = 0;
            lbl_1_bss_3D0.unk8 = 0;
        }
        break;
    }
}

void fn_1_5D84(void)
{
    s32 states[2] = { 1, 3 };
    s32 var_r31;

    var_r31 = fn_1_196C();
    if (var_r31 == 0) {
        lbl_1_bss_3F0.state = states[lbl_1_bss_3D0.unk6];
    }
}

void fn_1_5DF4(void)
{
    s32 temp_r30;
    s32 temp_r31;

    temp_r31 = lbl_1_bss_3D0.unk6 ^ 1;
    switch (lbl_1_bss_3F0.substate) {
    case 0:
        lbl_1_bss_58[0].zoom = 400.0f;
        lbl_1_bss_58[0].center.x = (f32) ((temp_r31 * 0x12C) - 0x96);
        lbl_1_bss_58[0].rot.x = -25.0f;
        lbl_1_bss_58[0].rot.y = 0.0f;
        lbl_1_bss_58[0].center.y = 200.0f;
        omCameraViewMoveSimple(&lbl_1_bss_58[0], 0x1E);
        lbl_1_bss_3F0.substate++;
        break;
    case 1:
        if (omCameraViewCheck(1) != 0) {
            lbl_1_bss_3F0.rec[temp_r31].motion = 3;
            lbl_1_bss_3F0.rec[temp_r31].motionPrev = 3;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attr = 0;
            lbl_1_bss_3F0.rec[lbl_1_bss_3D0.unk6].attrPrev = 0;
            Hu3DMotionShiftSet(MODEL_AT(temp_r31), lbl_1_bss_3F0.motions[temp_r31][3], 0.0f, 10.0f, 0U);
            lbl_1_bss_5D0 = GameMesCreate(4, 3, lbl_1_bss_3F0.chara[temp_r31].charNo, -1, -1, -1);
            lbl_1_bss_3F0.substate++;
            HuAudJinglePlay(0x79);
            temp_r30 = lbl_1_bss_3F0.chara[temp_r31].player;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[temp_r30].mgCoinBonus = 0xA;
            }
            lbl_1_bss_5D2.unk0 = 0;
        }
        break;
    case 2:
        lbl_1_bss_5D2.unk0++;
        if (GameMesStatGet(lbl_1_bss_5D0) == 0 && lbl_1_bss_5D2.unk0 >= 0xD0) {
            GameMesKill(lbl_1_bss_5D0);
            MgSeqModeNext();
        }
        break;
    }
}

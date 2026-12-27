#define _MATH_H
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
#include "datanum/char.h"

#include "REL/m547dll.h"

#include <string.h>

double sin(double);
double cos(double);

// Engine random generator (src/game/main.c); signed, so % compiles as in the original.
int rand8(void); // TODO(shared header): include/game/ has no rand8 declaration

typedef struct M547UV {
    f32 x;
    f32 y;
} M547UV;

static void fn_1_670C(s32 arg0);
static void fn_1_6A88(s32 arg0);

HuVecF lbl_1_data_280 = { 0.0f, 200.0f, 200.0f };
HuVecF lbl_1_data_28C = { 0.0f, 1.0f, 0.0f };
HuVecF lbl_1_data_298 = { 0.0f, 200.0f, 0.0f };
s32 lbl_1_data_2A4[2] = { -1, -1 };
static s32 lbl_1_data_2AC[4] = { 0, 0, 0, 0 };
static M547UV lbl_1_data_2BC[13] = {
    { 0.0f, 0.0f }, { 0.25f, 0.0f }, { 0.5f, 0.0f }, { 0.75f, 0.0f },
    { 0.0f, 0.25f }, { 0.25f, 0.25f }, { 0.5f, 0.25f }, { 0.75f, 0.25f },
    { 0.0f, 0.5f }, { 0.25f, 0.5f }, { 0.25f, 0.5f }, { 0.25f, 0.5f },
    { 0.25f, 0.5f },
};
static s32 lbl_1_data_324 = -1;
static s32 lbl_1_data_328[2] = { 0, 0 };
static s16 lbl_1_data_330[2] = { 0, 0 };
static s32 lbl_1_data_334[2] = { 0, 0 };
static f32 lbl_1_data_33C = 5.0f;
static s32 lbl_1_data_340 = -1;
static HuVecF lbl_1_data_344 = { 0.0f, 0.0f, 0.0f };

static f32 lbl_1_bss_698;
static f32 lbl_1_bss_69C;
static s32 lbl_1_bss_6A0;
static s16 lbl_1_bss_6A4;
static MGTIMER *lbl_1_bss_6A8;
static f32 lbl_1_bss_6AC[4];
static s16 lbl_1_bss_6BC[4];
static s32 lbl_1_bss_6C4[4];
s32 lbl_1_bss_6D4[5];

// Scrolls the sky texture (written inline in the original: the float lives in a callee-saved register)
#define ScrollSky(a, b)                                                                  \
    {                                                                                    \
        f32 sy = 0.5f - ((0.5f * (a)) / (b));                                            \
        Hu3DTexScrollPosSet(lbl_1_bss_480[0], 0.0f, sy, 0.0f);                           \
    }

void fn_1_4094(void)
{
    s16 i;

    for (i = 1; i < 9; i++) {
        Hu3DModelPosSet(lbl_1_bss_488.slots->slot[i].model, lbl_1_bss_488.slots->slot[i].pos[0], lbl_1_bss_488.slots->slot[i].pos[1], lbl_1_bss_488.slots->slot[i].pos[2]);
        Hu3DModelRotSet(lbl_1_bss_488.slots->slot[i].model, lbl_1_bss_488.slots->slot[i].rot[0], lbl_1_bss_488.slots->slot[i].rot[1], lbl_1_bss_488.slots->slot[i].rot[2]);
    }
}

void fn_1_41B0(void)
{
    s32 i;
    s32 j;

    lbl_1_bss_488.cnt[0]++;
    for (i = 0; i < 2; i++) {
        lbl_1_bss_488.pos[i].y = 800.0f - ((600.0f * (f32) lbl_1_bss_488.cnt[0]) / 30.0f);
        if (lbl_1_bss_488.cnt[0] == 0x1E) {
            lbl_1_bss_488.pos[i].y = 200.0f;
            lbl_1_bss_488.rec[i].speed = 1.0f;
            if (i != 0) {
                lbl_1_bss_488.state++;
                lbl_1_bss_488.substate = 0;
                lbl_1_bss_488.cnt[0] = 0;
                omCameraViewMoveSimpleMulti(1, &lbl_1_bss_78[0], 0x3C);
                HuAudFXPlay(0x835);
                for (j = 0; j < 4; j++) {
                    lbl_1_bss_6C4[j] = 0;
                    lbl_1_bss_6D4[j] = 0;
                }
            }
        }
    }
    if (WipeCheckEnd() == 0 && lbl_1_data_324 < 0) {
        lbl_1_data_324 = HuAudBGMPlay(0x3B);
    }
}

void fn_1_43A0(void)
{
    s32 i;

    lbl_1_bss_488.cnt[0]++;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_488.cnt[0] <= 0xF) {
            lbl_1_bss_488.pos[i].y = 180.0 + (20.0 * cos((3.141592653589793 * (f64) ((lbl_1_bss_488.cnt[0] * 0x168) / 15)) / 180.0));
        } else if (lbl_1_bss_488.cnt[0] <= 0x1E) {
            lbl_1_bss_488.pos[i].y = 185.0 + (15.0 * cos((3.141592653589793 * (f64) (((lbl_1_bss_488.cnt[0] - 0xF) * 0x168) / 15)) / 180.0));
        } else if (lbl_1_bss_488.cnt[0] <= 0x2D) {
            lbl_1_bss_488.pos[i].y = 195.0 + (5.0 * cos((3.141592653589793 * (f64) (((lbl_1_bss_488.cnt[0] - 0x1E) * 0x168) / 15)) / 180.0));
        } else if (lbl_1_bss_488.cnt[0] <= 0x3C) {
            lbl_1_bss_488.pos[i].y = 198.0 + (2.0 * cos((3.141592653589793 * (f64) (((lbl_1_bss_488.cnt[0] - 0x2D) * 0x168) / 15)) / 180.0));
        }
        if (lbl_1_bss_488.cnt[0] == 0x3C) {
            Hu3DMotionShiftSet(lbl_1_bss_488.slots->slot[i + 13].model, lbl_1_bss_488.motions[i][0], 0.0f, 20.0f, 0x40000001);
            if (i != 0) {
                lbl_1_bss_488.state = 0;
                lbl_1_bss_488.substate = 0;
                lbl_1_bss_488.cnt[0] = 0;
                MgSeqModeNext();
            }
        }
    }
    if (WipeCheckEnd() == 0 && lbl_1_data_324 < 0) {
        lbl_1_data_324 = HuAudBGMPlay(0x3B);
    }
}

void fn_1_47E0(void)
{
    lbl_1_bss_6A8 = MgTimerCreate(0);
    MgTimerParamSet(lbl_1_bss_6A8, 0x258, 0, 0);
    MgTimerPosSet(lbl_1_bss_6A8, 288.0f, 416.0f);
    MgTimerModeOnSet(lbl_1_bss_6A8, 1);
    lbl_1_bss_488.cnt[0] = 1;
    lbl_1_bss_488.state++;
    lbl_1_bss_6BC[0] = 0;
    lbl_1_bss_6BC[1] = 0;
    lbl_1_bss_6AC[0] = 0.0f;
    lbl_1_bss_6AC[1] = 3.0f;
    lbl_1_bss_6AC[2] = 600.0f;
    lbl_1_bss_6AC[3] = 200.0f;
}

void fn_1_490C(void)
{
    lbl_1_bss_6AC[0] += lbl_1_bss_6AC[1];
    lbl_1_bss_6AC[1] *= 0.985;
    lbl_1_bss_6AC[2] *= 0.985;
    lbl_1_bss_6AC[3] *= 0.985;
    lbl_1_bss_464.x = -100.0 + ((f64) lbl_1_bss_6AC[2] * cos((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
    lbl_1_bss_464.y = 300.0 - ((f64) lbl_1_bss_6AC[3] * sin((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
    lbl_1_bss_464.z = -500.0f;
}

void fn_1_4A94(void)
{
    s32 i;
    s32 temp;
    s32 gap;
    s32 pcount;
    s32 j;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_488.cnt[i + 1] == 1) {
            lbl_1_bss_488.cnt[i + 1] = 2;
            Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][3], 0.0f, 20.0f, 0x40000001);
        }
        if (lbl_1_bss_488.chara[i].dif == 0 && lbl_1_bss_488.cnt[i + 1] >= 2) {
            if (lbl_1_data_2AC[(i * 2) + 1] < 0) {
                lbl_1_data_2AC[(i * 2) + 1]--;
            }
            if (lbl_1_bss_488.cnt[i + 1] == lbl_1_data_2AC[i * 2]) {
                if (lbl_1_data_2AC[(i * 2) + 1] >= 0) {
                    lbl_1_data_2AC[(i * 2) + 1]++;
                }
                if (lbl_1_data_2AC[(i * 2) + 1] >= 0x1E && MgTimerValueGet(lbl_1_bss_6A8) >= 0x2D) {
                    Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][0], 0.0f, 20.0f, 0x40000001);
                    lbl_1_data_2AC[(i * 2) + 1] = -1;
                    lbl_1_data_2AC[i * 2] = lbl_1_bss_488.cnt[i + 1];
                }
            } else if (lbl_1_data_2AC[(i * 2) + 1] >= 0) {
                lbl_1_data_2AC[i * 2] = lbl_1_bss_488.cnt[i + 1];
                lbl_1_data_2AC[(i * 2) + 1] = 0;
            } else if (lbl_1_data_2AC[(i * 2) + 1] < -0x14) {
                Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][3], 0.0f, 20.0f, 0x40000001);
                lbl_1_data_2AC[i * 2] = lbl_1_bss_488.cnt[i + 1];
                lbl_1_data_2AC[(i * 2) + 1] = 0;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_488.cnt[i + 1] >= 0x50) {
            lbl_1_bss_488.pos[i].y = 150.0f;
            lbl_1_data_330[i] = 0x2000;
            gap = 3;
        } else {
            lbl_1_bss_488.pos[i].y = (f32) (0xC8 - ((lbl_1_bss_488.cnt[i + 1] * 0x32) / 80));
            lbl_1_data_330[i] = (s16) ((lbl_1_bss_488.cnt[i + 1] << 0xD) / 80);
            gap = 3;
        }
        if (lbl_1_bss_488.cnt[i + 1] - lbl_1_data_328[i] >= gap) {
            lbl_1_data_328[i] = lbl_1_bss_488.cnt[i + 1];
            temp = HuAudFXPlay(0x83A);
            HuAudFXPanning(temp, (s16) ((i << 5) + 0x30));
            HuAudFXPitchSet(temp, lbl_1_data_330[i]);
            lbl_1_data_334[i] = 0;
        } else {
            lbl_1_data_334[i]++;
            if (lbl_1_bss_488.chara[i].dif != 0 && lbl_1_data_334[i] >= 0xF) {
                lbl_1_data_328[i] = lbl_1_bss_488.cnt[i + 1];
                temp = HuAudFXPlay(0x83A);
                HuAudFXPanning(temp, (s16) ((i << 5) + 0x30));
                HuAudFXPitchSet(temp, lbl_1_data_330[i]);
                lbl_1_data_334[i] = 0;
            }
        }
    }
    if (lbl_1_bss_6BC[0] < 0xB4) {
        lbl_1_bss_6BC[0]++;
    } else {
        lbl_1_bss_6AC[0] += lbl_1_bss_6AC[1];
        lbl_1_bss_6AC[1] *= 0.985;
        lbl_1_bss_6AC[2] *= 0.985;
        lbl_1_bss_6AC[3] *= 0.985;
        lbl_1_bss_464.x = -100.0 + ((f64) lbl_1_bss_6AC[2] * cos((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
        lbl_1_bss_464.y = 300.0 - ((f64) lbl_1_bss_6AC[3] * sin((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
        lbl_1_bss_464.z = -500.0f;
    }
    if (MgTimerDoneCheck(lbl_1_bss_6A8) != 0) {
        for (i = 0; i < 2; i++) {
            if (lbl_1_bss_488.cnt[i + 1] != 0) {
                lbl_1_bss_488.cnt[i + 1]--;
            }
        }
        i = 0;
        pcount = 0;
        for (; i < 2; i++) {
            if (lbl_1_bss_488.chara[i].dif != 0) {
                fn_1_2648(i);
            }
        }
        lbl_1_bss_488.cnt[0] = 0;
        if (lbl_1_bss_488.cnt[1] + lbl_1_bss_488.cnt[1] != 0 && lbl_1_bss_488.cnt[1] == lbl_1_bss_488.cnt[2]) {
            lbl_1_bss_488.cnt[(rand8() % 2) + 1]--;
        }
        lbl_1_bss_488.state++;
        lbl_1_bss_488.substate = 0;
        lbl_1_bss_488.pos[3].z = 30.0f;
        i = 0;
        pcount = 0;
        for (; i < 2; i++) {
            if (lbl_1_bss_488.cnt[i + 1] != 0) {
                lbl_1_bss_488.pos[i + 2].y = 10000.0f;
            } else {
                lbl_1_bss_488.pos[i + 2].y = 0.0f;
                pcount++;
            }
            Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][1], 0.0f, 10.0f, 0);
            lbl_1_bss_488.rec[i].attrReset = 0x40000001;
        }
        HuAudSStreamFadeOut(lbl_1_data_324, 0x64);
        if (pcount == 2) {
            lbl_1_bss_488.state = 4;
            lbl_1_bss_488.substate = 0;
            lbl_1_bss_488.cnt[1] = 0;
            lbl_1_bss_488.cnt[2] = 0;
            return;
        }
        HuAudFXPlay(0x836);
        lbl_1_bss_24[0] = 1;
        lbl_1_bss_484->work[0] = 0;
        Hu3DCameraPosGet(1, &lbl_1_bss_38[0], &lbl_1_bss_38[1], &lbl_1_bss_38[2]);
        for (j = 0; j < 4; j++) {
            lbl_1_bss_6BC[j] = 0;
            lbl_1_bss_6AC[j] = 0.0f;
        }
        lbl_1_bss_6AC[1] = 9.0f;
        if (pcount == 1) {
            if (lbl_1_bss_488.cnt[1] != 0) {
                lbl_1_bss_488.pos[3].y = 10000.0f;
                return;
            }
            lbl_1_bss_488.pos[2].y = 10000.0f;
        }
    }
}

void fn_1_56D0(void)
{
    lbl_1_bss_6AC[0] += lbl_1_bss_6AC[1];
    if (lbl_1_bss_6AC[0] > 180.0f) {
        lbl_1_bss_6AC[0] = 180.0f;
    }
    lbl_1_bss_464.x = -100.0 + (500.0 * sin((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
    if (lbl_1_bss_6AC[0] >= 90.0f && lbl_1_bss_464.x < 0.0f) {
        lbl_1_bss_464.x = 0.0f;
    }
    lbl_1_bss_464.y += lbl_1_bss_488.pos[3].z;
    lbl_1_bss_464.z = -500.0 * cos((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0);
    lbl_1_bss_458.y = -lbl_1_bss_6AC[0];
}

void fn_1_5894(void)
{
    s32 i;
    s32 done;

    i = 0;
    done = 0;
    for (; i < 2; i++) {
        if (lbl_1_bss_488.pos[i + 2].y > lbl_1_bss_488.pos[i].y + lbl_1_bss_488.pos[3].z) {
            lbl_1_bss_488.pos[i].y += lbl_1_bss_488.pos[3].z;
        } else {
            lbl_1_bss_488.pos[i].y = lbl_1_bss_488.pos[i + 2].y;
            done++;
        }
    }
    lbl_1_bss_488.pos[3].z *= 1.06;
    lbl_1_bss_6AC[0] += lbl_1_bss_6AC[1];
    if (lbl_1_bss_6AC[0] > 180.0f) {
        lbl_1_bss_6AC[0] = 180.0f;
    }
    lbl_1_bss_464.x = -100.0 + (500.0 * sin((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0));
    if (lbl_1_bss_6AC[0] >= 90.0f && lbl_1_bss_464.x < 0.0f) {
        lbl_1_bss_464.x = 0.0f;
    }
    lbl_1_bss_464.y += lbl_1_bss_488.pos[3].z;
    lbl_1_bss_464.z = -500.0 * cos((3.141592653589793 * (f64) lbl_1_bss_6AC[0]) / 180.0);
    lbl_1_bss_458.y = -lbl_1_bss_6AC[0];
    if (lbl_1_bss_488.substate++ >= 5 && lbl_1_bss_38[2].y < 4000.0f) {
        lbl_1_bss_38[2].y += 25.0f;
    }
    if (lbl_1_bss_488.substate >= 0xA) {
        lbl_1_bss_38[0].z -= 20.0f;
        if (lbl_1_bss_38[0].z < 0.0f) {
            lbl_1_bss_38[0].z = 0.1f;
        }
        lbl_1_bss_38[0].y -= 4.0f;
        if (lbl_1_bss_38[0].y < 250.0f) {
            lbl_1_bss_38[0].y = 250.0f;
        }
    }
    lbl_1_bss_38[1].y = lbl_1_bss_38[2].y;
    lbl_1_bss_38[1].z = lbl_1_bss_38[2].z;
    Hu3DCameraPosSetV(1, &lbl_1_bss_38[0], &lbl_1_bss_38[1], &lbl_1_bss_38[2]);
    if (done == 2) {
        memcpy(&lbl_1_bss_488.pos[2], &lbl_1_bss_488.pos[0], sizeof(HuVecF));
        memcpy(&lbl_1_bss_488.pos[3], &lbl_1_bss_488.pos[1], sizeof(HuVecF));
        lbl_1_bss_488.state++;
        lbl_1_bss_488.substate = 0;
        Hu3DModelAttrSet(lbl_1_bss_488.slots->chara[0].model, 1);
        Hu3DModelAttrSet(lbl_1_bss_488.slots->chara[1].model, 1);
        Hu3DCameraPosSetV(2, &lbl_1_data_280, &lbl_1_data_28C, &lbl_1_data_298);
        lbl_1_bss_488.tick = 0;
        lbl_1_bss_488.count = 0;
        lbl_1_bss_488.mask = 3;
        HuAudFXPlay(0x839);
        lbl_1_data_324 = HuAudBGMPlay(0x4B);
    }
}

// NONMATCHING: the empty `case 4` costs one redundant beq (to the same end label); no behaviour difference
void fn_1_5DC4(void)
{
    s32 i;

    if (lbl_1_bss_2 < 0x64) {
        lbl_1_bss_2++;
    }
    switch (lbl_1_bss_488.substate) {
    case 0:
        if (lbl_1_bss_2 == 0xA) {
            for (i = 0; i < 2; i++) {
                Hu3DModelCameraSet(lbl_1_bss_488.slots->chara[i].model, 2);
                Hu3DModelAttrReset(lbl_1_bss_488.slots->chara[i].model, 1);
                lbl_1_bss_488.pos[i].x = (f32) ((i * 0xF0) - 0x78);
                lbl_1_bss_488.pos[i].y = 80.0f;
                lbl_1_bss_488.pos[i].z = -400.0f;
            }
            lbl_1_bss_488.substate++;
        }
        break;
    case 1:
        lbl_1_bss_488.tick++;
        if (lbl_1_bss_488.tick % 4 == 0) {
            for (i = 0; i < 2; i++) {
                lbl_1_bss_488.cnt[i + 1]--;
                if (lbl_1_bss_488.cnt[i + 1] < 0) {
                    lbl_1_bss_488.mask -= i + 1;
                    lbl_1_bss_488.substate++;
                    lbl_1_data_2A4[1] = i;
                    Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][4], 0.0f, 10.0f, 0x40000001);
                }
            }
        }
        break;
    case 2:
        lbl_1_bss_488.tick++;
        if (lbl_1_bss_488.tick % 4 == 0) {
            for (i = 0; i < 2; i++) {
                if (lbl_1_bss_488.cnt[i + 1] >= 0) {
                    lbl_1_bss_488.cnt[i + 1]--;
                    if (lbl_1_bss_488.cnt[i + 1] <= 0) {
                        lbl_1_bss_488.mask -= i + 1;
                        lbl_1_data_2A4[0] = i;
                        Hu3DTexScrollPosSet(lbl_1_bss_480[1], lbl_1_data_2BC[lbl_1_bss_488.chara[i].charNo].x, lbl_1_data_2BC[lbl_1_bss_488.chara[i].charNo].y, 0.0f);
                        lbl_1_bss_488.count = 1;
                        lbl_1_bss_488.substate++;
                        lbl_1_bss_24[3] = 1;
                    }
                }
            }
        }
        break;
    case 4:
        break;
    }
    if (lbl_1_bss_488.count == 0) {
        {
            f32 sy = (f32) (lbl_1_bss_488.tick % 25);
            sy = 0.5f - ((0.5f * sy) / 25.0f);
            Hu3DTexScrollPosSet(lbl_1_bss_480[0], 0.0f, sy, 0.0f);
        }
    }
    for (i = 0; i < 2; i++) {
        if (i != lbl_1_data_2A4[1] && lbl_1_bss_488.pos[i + 2].y < 23000.0f) {
            lbl_1_bss_488.pos[i + 2].y += 80.0f;
        }
    }
    if (lbl_1_bss_488.substate < 3 && lbl_1_bss_464.y < 23000.0f) {
        lbl_1_bss_464.y += 80.0f;
    }
    if ((lbl_1_bss_488.mask & 1) != 0) {
        lbl_1_bss_488.pos[0].y = 80.0 + (15.0 * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 80) * 0x168) / 80)) / 180.0));
        lbl_1_bss_488.pos[0].z = -400.0 + (35.0 * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
    }
    if ((lbl_1_bss_488.mask & 2) != 0) {
        lbl_1_bss_488.pos[1].y = 80.0 - (15.0 * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 80) * 0x168) / 80)) / 180.0));
        lbl_1_bss_488.pos[1].z = -400.0 - (35.0 * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_data_2A4[i] >= 0) {
            if (i != 0) {
                fn_1_670C(lbl_1_data_2A4[1]);
            } else {
                fn_1_6A88(lbl_1_data_2A4[0]);
            }
        }
    }
}

static void fn_1_670C(s32 arg0)
{
    HuVecF sp8;
    f32 t;

    switch (lbl_1_bss_6D4[0]) {
    case 0:
        lbl_1_bss_488.pos[arg0].y -= lbl_1_data_33C;
        lbl_1_data_33C *= 1.05;
        if (lbl_1_bss_488.pos[arg0].y < -250.0f) {
            lbl_1_bss_6D4[0]++;
            t = (lbl_1_bss_488.pos[arg0 + 2].y - 11040.0f) / 12000.0f;
            Hu3DModelCameraSet(lbl_1_bss_488.slots->chara[arg0].model, 1);
            Hu3DModelLayerSet(lbl_1_bss_488.slots->chara[arg0].model, 6);
            memcpy(&lbl_1_bss_488.pos[arg0], &lbl_1_bss_488.pos[arg0 + 2], sizeof(HuVecF));
            lbl_1_bss_6D4[1] = 0;
            lbl_1_data_344.x = 0.0f;
            lbl_1_data_344.y = 0.5 + (0.5 * (f64) t);
            lbl_1_data_344.z = 75.0f + (75.0f * t);
            PSVECSubtract(&lbl_1_bss_38[2], &lbl_1_bss_38[0], &sp8);
            PSVECNormalize(&sp8, &sp8);
            HuAudFXListnerSet(&lbl_1_bss_38[0], &sp8, 30000.0f, 1000.0f);
            lbl_1_data_340 = HuAudFXEmiterPlay(0x837, &lbl_1_bss_488.pos[arg0]);
        }
        break;
    case 1:
        if (lbl_1_bss_488.pos[arg0].y > -2000.0f) {
            lbl_1_data_344.x += lbl_1_data_344.y;
            lbl_1_bss_488.pos[arg0].y -= lbl_1_data_344.z;
            lbl_1_bss_488.pos[arg0].z = lbl_1_data_344.x;
            HuAudFXEmiterUpDate(lbl_1_data_340, &lbl_1_bss_488.pos[arg0]);
            return;
        }
        lbl_1_bss_6D4[0]++;
        break;
    }
}

static void fn_1_6A88(s32 arg0)
{

    switch (lbl_1_bss_6C4[0]) {
    case 0:
        Hu3DModelAttrReset(lbl_1_bss_488.slots->para.model, 1);
        lbl_1_bss_6C4[0]++;
        lbl_1_bss_698 = (f32) (lbl_1_bss_488.tick % 25);
        lbl_1_bss_698 += 1.0f;
        lbl_1_bss_69C = 25.0f;
        lbl_1_bss_6C4[1] = 0;
        lbl_1_bss_6C4[2] = 0;
        break;
    case 1:
        lbl_1_bss_6A0++;
        lbl_1_bss_698 = (f64) lbl_1_bss_698 + cos((3.141592653589793 * (f64) ((lbl_1_bss_6A0 * 0x5A) / 60)) / 180.0);
        if (lbl_1_bss_6A0 >= 0x3C) {
            Hu3DMotionSpeedSet(lbl_1_bss_488.slots->para.model, 2.0f);
            Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[arg0].model, lbl_1_bss_488.motions[arg0][5], 0.0f, 10.0f, 0x40000001);
            lbl_1_bss_6C4[0]++;
            HuAudSStreamFadeOut(lbl_1_data_324, 0x64);
        }
        break;
    case 2:
        lbl_1_bss_698 -= 0.046875004f;
        if (lbl_1_bss_698 < 0.0f) {
            lbl_1_bss_698 += lbl_1_bss_69C;
        }
        if (lbl_1_bss_6C4[2]++ == 0x19) {
            Hu3DMotionSpeedSet(lbl_1_bss_488.slots->para.model, 6.0f);
            HuAudFXPlay(0x838);
        }
        if (lbl_1_bss_6D4[0] >= 2) {
            lbl_1_bss_6C4[1]++;
            if (lbl_1_bss_6C4[1] >= 0x64) {
                MgSeqModeNext();
            }
        }
        break;
    }
    lbl_1_bss_488.tick++;
    if (lbl_1_bss_698 >= lbl_1_bss_69C) {
        lbl_1_bss_698 -= lbl_1_bss_69C;
    }
    ScrollSky(lbl_1_bss_698, lbl_1_bss_69C)
    lbl_1_bss_488.pos[arg0].z = -400.0 + ((f64) (0x23 - (arg0 * 0x46)) * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
}

void fn_1_6FF4(void)
{
    s32 i;

    switch (lbl_1_bss_488.substate) {
    case 0:
        for (i = 0; i < 2; i++) {
            Hu3DMotionSpeedSet(lbl_1_bss_488.slots->frame[i].model, 1.0f);
            Hu3DModelAttrReset(lbl_1_bss_488.slots->frame[i].model, 1);
        }
        lbl_1_bss_488.substate++;
        return;
    case 1:
        lbl_1_bss_488.cnt[0]++;
        lbl_1_bss_488.pos[0].y = (f64) lbl_1_bss_488.pos[0].y + (20.0 * cos((3.141592653589793 * (f64) ((lbl_1_bss_488.cnt[0] * 0x5A) / 12)) / 180.0));
        lbl_1_bss_488.pos[1].y = (f64) lbl_1_bss_488.pos[1].y + (20.0 * cos((3.141592653589793 * (f64) ((lbl_1_bss_488.cnt[0] * 0x5A) / 12)) / 180.0));
        if (lbl_1_bss_488.cnt[0] == 0xC) {
            for (i = 0; i < 2; i++) {
                Hu3DModelAttrSet(lbl_1_bss_488.slots->spot[i].model, 1);
            }
            lbl_1_bss_488.substate++;
            return;
        }
        return;
    case 2:
        lbl_1_bss_488.cnt[0]++;
        if (lbl_1_bss_488.cnt[0] > 0x18) {
            lbl_1_bss_488.cnt[0] = 0x18;
        }
        lbl_1_bss_488.pos[0].y = (f64) lbl_1_bss_488.pos[0].y + (20.0 * cos((3.141592653589793 * (f64) ((lbl_1_bss_488.cnt[0] * 0x5A) / 12)) / 180.0));
        lbl_1_bss_488.pos[1].y = (f64) lbl_1_bss_488.pos[1].y + (20.0 * cos((3.141592653589793 * (f64) ((lbl_1_bss_488.cnt[0] * 0x5A) / 12)) / 180.0));
        if (lbl_1_bss_488.pos[0].y < 100.0f) {
            for (i = 0; i < 2; i++) {
                lbl_1_bss_488.pos[i].y = 100.0f;
                lbl_1_bss_488.rec[i].motion = 2;
                lbl_1_bss_488.rec[i].motionPrev = 0;
            }
            lbl_1_bss_488.cnt[0] = 0;
            lbl_1_bss_488.substate++;
            return;
        }
        break;
    case 3:
        lbl_1_bss_488.cnt[0]++;
        if (lbl_1_bss_488.cnt[0] >= 0x18) {
            for (i = 0; i < 2; i++) {
                Hu3DMotionShiftSet(lbl_1_bss_488.slots->chara[i].model, lbl_1_bss_488.motions[i][0], 0.0f, 30.0f, 0x40000001);
            }
            MgSeqModeNext();
        }
        break;
    }
}

void fn_1_750C(void)
{
    lbl_1_bss_698 -= 0.046875004f;
    if (lbl_1_bss_698 < 0.0f) {
        lbl_1_bss_698 += lbl_1_bss_69C;
    }
    ScrollSky(lbl_1_bss_698, lbl_1_bss_69C)
    lbl_1_bss_488.tick++;
    lbl_1_bss_488.pos[lbl_1_data_2A4[0]].z = -400.0 + ((f64) (0x23 - (lbl_1_data_2A4[0] * 0x46)) * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
}

void fn_1_7724(void)
{
    if (lbl_1_data_2A4[0] >= 0) {
        lbl_1_bss_698 -= 0.046875004f;
        if (lbl_1_bss_698 < 0.0f) {
            lbl_1_bss_698 += lbl_1_bss_69C;
        }
        ScrollSky(lbl_1_bss_698, lbl_1_bss_69C)
        lbl_1_bss_488.tick++;
        lbl_1_bss_488.pos[lbl_1_data_2A4[0]].z = -400.0 + ((f64) (0x23 - (lbl_1_data_2A4[0] * 0x46)) * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
        lbl_1_bss_2++;
        lbl_1_bss_488.state = 0;
        if (lbl_1_bss_488.chara[lbl_1_data_2A4[0]].dif == 0 && lbl_1_bss_24[1] > (s32) lbl_1_bss_34) {
            lbl_1_bss_488.state = 2;
        }
    } else {
        lbl_1_bss_488.state = 1;
    }
    lbl_1_bss_488.substate = 0;
    lbl_1_bss_488.cnt[0] = 0;
}

void fn_1_7A08(void)
{
    s32 player;

    lbl_1_bss_698 -= 0.046875004f;
    if (lbl_1_bss_698 < 0.0f) {
        lbl_1_bss_698 += lbl_1_bss_69C;
    }
    ScrollSky(lbl_1_bss_698, lbl_1_bss_69C)
    lbl_1_bss_488.tick++;
    lbl_1_bss_488.pos[lbl_1_data_2A4[0]].z = -400.0 + ((f64) (0x23 - (lbl_1_data_2A4[0] * 0x46)) * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
    lbl_1_bss_2++;
    lbl_1_bss_488.cnt[0]++;
    if (lbl_1_bss_488.substate == 0 && lbl_1_bss_488.cnt[0] > 0x1E) {
        lbl_1_bss_6A4 = GameMesCreate(4, 3, lbl_1_bss_488.chara[lbl_1_data_2A4[0]].charNo, -1, -1, -1);
        HuAudJinglePlay(0x79);
        CharFXPlay(lbl_1_bss_488.chara[lbl_1_data_2A4[0]].charNo, 0x1FA);
        lbl_1_bss_488.substate = 1;
        lbl_1_bss_488.cnt[0] = 0;
        player = lbl_1_bss_488.chara[lbl_1_data_2A4[0]].player;
        if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
            GwPlayer[player].mgCoinBonus = 0xA;
        }
    } else if (GameMesStatGet(lbl_1_bss_6A4) == 0 && lbl_1_bss_488.cnt[0] >= 0xD2) {
        GameMesKill(lbl_1_bss_6A4);
        MgSeqModeNext();
    }
}

void fn_1_7DAC(void)
{
    s32 i;

    lbl_1_bss_488.cnt[0]++;
    if (lbl_1_bss_488.substate == 0 && lbl_1_bss_488.cnt[0] > 0x1E) {
        for (i = 0; i < 2; i++) {
            lbl_1_bss_488.rec[i].motion = 6;
            lbl_1_bss_488.rec[i].motionPrev = 0;
            lbl_1_bss_488.rec[i].attrReset = 0x40000001;
        }
        lbl_1_bss_6A4 = GameMesCreate(2, 2);
        HuAudJinglePlay(0x7B);
        lbl_1_bss_488.substate++;
        lbl_1_bss_488.cnt[0] = 0;
        CharFXPlayPan(lbl_1_bss_488.chara[0].charNo, 0x200, 0x30);
        CharFXPlayPan(lbl_1_bss_488.chara[1].charNo, 0x200, 0x50);
        return;
    }
    if (GameMesStatGet(lbl_1_bss_6A4) == 0 && lbl_1_bss_488.cnt[0] >= 0xD2) {
        GameMesKill(lbl_1_bss_6A4);
        MgSeqModeNext();
    }
}

void fn_1_7F2C(void)
{
    lbl_1_bss_488.cnt[0]++;
    lbl_1_bss_698 -= 0.046875004f;
    if (lbl_1_bss_698 < 0.0f) {
        lbl_1_bss_698 += lbl_1_bss_69C;
    }
    ScrollSky(lbl_1_bss_698, lbl_1_bss_69C)
    lbl_1_bss_488.tick++;
    lbl_1_bss_488.pos[lbl_1_data_2A4[0]].z = -400.0 + ((f64) (0x23 - (lbl_1_data_2A4[0] * 0x46)) * sin((3.141592653589793 * (f64) (((lbl_1_bss_488.tick % 160) * 0x168) / 160)) / 180.0));
    lbl_1_bss_2++;
    if (lbl_1_bss_488.substate == 0 && lbl_1_bss_488.cnt[0] > 0x1E) {
        lbl_1_bss_6A4 = GameMesCreate(0xE, lbl_1_bss_24[1]);
        GWMgRecordSet(7, lbl_1_bss_24[1]);
        lbl_1_bss_488.substate++;
        lbl_1_bss_24[0]++;
        if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
            HuAudJinglePlay(0x86);
            return;
        }
        lbl_1_bss_488.cnt[0] = 0x96;
        return;
    }
    if (GameMesStatGet(lbl_1_bss_6A4) == 0 && lbl_1_bss_488.cnt[0] >= 0x96) {
        GameMesKill(lbl_1_bss_6A4);
        lbl_1_bss_488.state = 0;
        lbl_1_bss_488.substate = 0;
    }
}

void fn_1_8298(void)
{
    f32 t;
    s32 i;
    s32 pcnt;

    i = 0;
    pcnt = 0;
    for (; i < 2; i++) {
        if (lbl_1_bss_488.cnt[i + 1] > 0xA) {
            pcnt++;
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_430[i] == 0) {
            if (lbl_1_bss_430[2] <= 0) {
                lbl_1_bss_430[2] = (rand8() % 50) + 0x64;
                lbl_1_bss_440[i].y = 1000.0f;
                Hu3DModelAttrReset(lbl_1_bss_488.slots->light[i].model, 1);
                lbl_1_bss_440[i].z = (f32) (-0x28 - (rand8() % 20));
                lbl_1_bss_430[i] = 1;
                t = (f32) (rand8() % 10);
                Hu3DModelScaleSet(lbl_1_bss_488.slots->light[i].model, 0.5 + ((0.5 * (f64) t) / 10.0), 0.5 + ((0.5 * (f64) t) / 10.0), 0.5 + ((0.5 * (f64) t) / 10.0));
                if (i != 0) {
                    lbl_1_bss_440[i].x = (f32) ((rand8() % 40) + 0x3C);
                } else {
                    lbl_1_bss_440[i].x = (f32) (-0x3C - (rand8() % 40));
                }
            } else if (pcnt != 0) {
                lbl_1_bss_430[2]--;
            }
        } else {
            lbl_1_bss_440[i].y -= 40.0f;
            if (lbl_1_bss_440[i].y < -600.0f) {
                lbl_1_bss_430[i] = 0;
                Hu3DModelAttrSet(lbl_1_bss_488.slots->light[i].model, 1);
            }
        }
    }
}

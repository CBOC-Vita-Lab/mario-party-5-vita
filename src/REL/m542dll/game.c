#define _MATH_H
#include "REL/m542dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/mg/seqman.h"
#include "game/object.h"
#include "game/wipe.h"
#include "game/flag.h"

// math.h is not included (its inline sqrtf emits weak rodata that shifts the labels).
double sin(double x);
double cos(double x);

// TODO(shared header): rand8 is an engine symbol with no declaration in include/game.
int rand8(void);

typedef struct M542Snd_s {
    s32 unk0;
    s32 unk4;
} M542Snd;

typedef struct M542Tex14_s {
    f32 x;
    f32 y;
} M542Tex14;

// Shorthands for the main work struct lbl_1_bss_1954 (see include/REL/m542dll.h).
#define G_MDLS (lbl_1_bss_1954.models)
#define G_MDL(i) (G_MDLS[i].modelId)
#define DONE(i) (lbl_1_bss_1954.flow[(i) + 2])
#define G_REC14(arg) (((M542Rec14 *) lbl_1_bss_14) + (arg))

// Module data (game range of the REL)
s32 lbl_1_data_330 = -1;
M542Snd lbl_1_data_334 = { -1, -1 };
// Digit texture-scroll offsets (14 entries) followed by one unused float.
struct {
    M542Tex14 e[0xE];
    f32 pad;
} lbl_1_data_33C = {
    {
    { 0.0f, 0.0f },
    { 0.0f, 0.25f },
    { 0.0f, 0.5f },
    { 0.0f, 0.75f },
    { 0.25f, 0.0f },
    { 0.25f, 0.25f },
    { 0.25f, 0.5f },
    { 0.25f, 0.75f },
    { 0.5f, 0.0f },
    { 0.5f, 0.25f },
    { 0.5f, 0.5f },
    { 0.0f, 0.0f },
    { 0.25f, 0.0f },
    { 0.75f, 0.75f },
    },
    0.0f
};
Vec lbl_1_data_3B0[6] = {
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -100.0f, 0.0f },
};

// Bss owned by this unit
M542Obj lbl_1_bss_E8[4][30];
M542Model lbl_1_bss_1588[0x22];
HU3DTEXSCRID lbl_1_bss_1940[2][5];
M542Work lbl_1_bss_1954;
M542Vis lbl_1_bss_1AA8[4];
s16 lbl_1_bss_1B28[8];

void fn_1_2858(void);
void fn_1_2978(void);
void fn_1_2A14(void);
void fn_1_2AD0(void);
void fn_1_2BDC(void);
void fn_1_2DAC(void);
void fn_1_2F90(void);
void fn_1_2FD8(s32 arg0, s32 arg1);
void fn_1_3178(void);
void fn_1_328C(void);
void fn_1_3700(void);
void fn_1_37B0(s32 arg0);
void fn_1_39E0(void);
void fn_1_4008(s32 arg0);
void fn_1_4994(void);
s32 fn_1_4B50(s32 arg0);
void fn_1_4D48(s32 arg0);
void fn_1_5120(void);
void fn_1_5420(void);
void fn_1_5D30(void);
void fn_1_6A30(void);
void fn_1_737C(void);
void fn_1_771C(s32 arg0);
void fn_1_7778(s32 arg0);
void fn_1_77EC(void);
void fn_1_7848(s32 arg0);
void fn_1_7E90(s32 arg0);
s32 fn_1_800C(s32 arg0);
void fn_1_8180(s32 arg0);
s32 fn_1_835C(s32 arg0);

void fn_1_2858(void)
{
    if (WipeCheckEnd() == 0) {
        fn_1_3178();
        Hu3DMotionSpeedSet(G_MDL(7), 2.0f);
        Hu3DMotionSpeedSet(G_MDL(8), 2.0f);
        Hu3DMotionSpeedSet(G_MDL(9), 2.0f);
        Hu3DMotionSpeedSet(G_MDL(10), 2.0f);
        HuAudFXPlay(0x815);
        HuAudFXPlay(0x816);
        lbl_1_data_330 = HuAudBGMPlay(0x3E);
        lbl_1_bss_1954.flow[0] += 1;
        lbl_1_bss_1954.flow[1] = 0;
        CharModelVoicePanSet(lbl_1_bss_1954.pl[0].charNo, 0x30);
        CharModelVoicePanSet(lbl_1_bss_1954.pl[1].charNo, 0x50);
    }
}

void fn_1_2978(void)
{
    if (lbl_1_bss_1954.flow[1]++ >= 0x2D) {
        lbl_1_bss_1954.flow[0]++;
        lbl_1_bss_1954.flow[1] = 0;
        Hu3DMotionSpeedSet(G_MDL(0xF), 1.0f);
        Hu3DMotionSpeedSet(G_MDL(0x10), 1.0f);
    }
}

void fn_1_2A14(void)
{
    lbl_1_bss_1954.flow[1] += 1;
    if (lbl_1_bss_1954.flow[1] >= 0xA) {
        Hu3DMotionSpeedSet(G_MDL(0xF + 0), 0.0f);
        Hu3DMotionSpeedSet(G_MDL(0xF + 1), 0.0f);
    }
    if (lbl_1_bss_1954.flow[1] >= 0x14) {
        omCameraViewMoveSimple(&lbl_1_bss_78[0], 0x3C);
        lbl_1_bss_1954.flow[0] += 1;
    }
}

void fn_1_2AD0(void)
{
    if (omCameraViewCheck(1)) {
        lbl_1_bss_1954.flow[0] = 0;
        MgSeqModeNext();
        fn_1_3178();
        lbl_1_bss_1954.unkE4[0] = 0x3C + (rand8() % 3) * 0x1E + (rand8() % 60);
        lbl_1_bss_1954.unkE4[1] = 0x3C + (rand8() % 3) * 0x1E + (rand8() % 60);
    }
}

void fn_1_2BDC(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        Hu3DMotionTimeSet(G_MDL(i + 7), 0.0f);
        Hu3DMotionSpeedSet(G_MDL(i + 7), 2.0f);
        Hu3DMotionTimeSet(G_MDL(i + 9), 0.0f);
        Hu3DMotionSpeedSet(G_MDL(i + 9), 2.0f);
        lbl_1_bss_1954.unkEC[i] = 0;
        lbl_1_bss_1954.unkF4[i] = 10.0f;
        lbl_1_bss_1954.unkFC[i][0] = (rand8() % 2) * 0xB4;
        lbl_1_bss_1954.unkFC[i][1] = (rand8() % 2) * 0xB4;
        Hu3DMotionSpeedSet(G_MDL(i * 5 + 0x15), 1.0f);
        fn_1_771C(-1);
    }
    HuAudFXPlay(0x815);
    HuAudFXPlay(0x816);
    lbl_1_bss_1954.flow[0]++;
    lbl_1_bss_4 = 1;
}

void fn_1_2DAC(void)
{
    s32 i;
    s32 side;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1954.pl[i].dif != 0) {
            fn_1_4D48(i);
        }
        fn_1_4008(i);
        if (DONE(i) == 0) {
            if (lbl_1_bss_1954.unkE4[i]-- <= 0) {
                side = rand8() % 2;
                fn_1_7778(side + i * 2);
                if (rand8() % 3 != 0) {
                    fn_1_7778((side ^ 1) + i * 2);
                }
                lbl_1_bss_1954.unkE4[i] = (rand8() % 3) * 0xF + 0x42;
                if (i == 0) {
                    HuAudFXPlay(0x813);
                } else {
                    HuAudFXPlay(0x814);
                }
            }
        }
    }
    if (lbl_1_bss_1954.flow[2] != 0 && lbl_1_bss_1954.flow[3] != 0) {
        lbl_1_bss_1954.flow[0]++;
        MgSeqModeNext();
        HuAudSStreamFadeOut(lbl_1_data_330, 0x3E8);
        lbl_1_bss_4 = 0;
    }
    fn_1_39E0();
    lbl_1_bss_C++;
}

void fn_1_2F90(void)
{
    lbl_1_bss_1954.flow[0] = 0;
    MgSeqModeNext();
    HuAudSStreamFadeOut(lbl_1_data_330, 0x64);
    fn_1_39E0();
}

void fn_1_2FD8(s32 arg0, s32 arg1)
{
    s32 digit[4];
    s32 i;

    if (arg1 != 9999) {
        digit[0] = arg1 / 1000;
        digit[1] = (arg1 % 1000) / 100;
        digit[2] = (arg1 % 100) / 10;
        digit[3] = arg1 % 10;
    } else {
        for (i = 0; i < 4; i++) {
            digit[i] = 0xA;
        }
    }
    for (i = 0; i < 4; i++) {
        Hu3DTexScrollPosSet(lbl_1_bss_1940[arg0][i], lbl_1_data_33C.e[digit[i]].x, lbl_1_data_33C.e[digit[i]].y, 0.0f);
    }
}

void fn_1_3178(void)
{
    s32 digit[4];
    s32 j;
    s32 i;

    for (i = 0; i < 2; i++) {
        digit[0] = 1;
        digit[1] = 0;
        digit[2] = 0;
        digit[3] = 0;
        for (j = 0; j < 4; j++) {
            Hu3DTexScrollPosSet(lbl_1_bss_1940[i][j], lbl_1_data_33C.e[digit[j]].x, lbl_1_data_33C.e[digit[j]].y, 0.0f);
        }
        DONE(i) = 0;
        lbl_1_bss_1954.cnt[i] = 0;
    }
}

void fn_1_328C(void)
{
    s32 i;
    s32 j;
    s32 m;
    s32 k;
    s32 value;
    s32 digitA[4];
    s32 digitB[4];
    s32 digitC[4];

    for (i = 0; i < 2; i++) {
        if (DONE(i) == 0) {
            lbl_1_bss_1954.cnt[i]++;
            if (lbl_1_bss_1954.cnt[i] > 0x258) {
                lbl_1_bss_1954.cnt[i] = 0x259;
                DONE(i) = 1;
                if (i == 0) {
                    HuAudFXPlay(0x80E);
                } else {
                    HuAudFXPlay(0x80F);
                }
                Hu3DMotionSpeedSet(G_MDL(i * 5 + 0x15), 0.0f);
                Hu3DMotionTimeSet(G_MDL(i * 5 + 0x15), 30.0f);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1954.cnt[i] == 0x258) {
            digitA[0] = 0;
            digitA[1] = 0;
            digitA[2] = 0;
            digitA[3] = 1;
            for (j = 0; j < 4; j++) {
                Hu3DTexScrollPosSet(lbl_1_bss_1940[i][j], lbl_1_data_33C.e[digitA[j]].x, lbl_1_data_33C.e[digitA[j]].y, 0.0f);
            }
        } else if (lbl_1_bss_1954.cnt[i] < 0x258) {
            value = 1000 - (lbl_1_bss_1954.cnt[i] * 1000) / 600;
            if (value != 9999) {
                digitB[0] = value / 1000;
                digitB[1] = (value % 1000) / 100;
                digitB[2] = (value % 100) / 10;
                digitB[3] = value % 10;
            } else {
                for (k = 0; k < 4; k++) {
                    digitB[k] = 10;
                }
            }
            for (k = 0; k < 4; k++) {
                Hu3DTexScrollPosSet(lbl_1_bss_1940[i][k], lbl_1_data_33C.e[digitB[k]].x, lbl_1_data_33C.e[digitB[k]].y, 0.0f);
            }
        } else {
            for (m = 0; m < 4; m++) {
                digitC[m] = 10;
            }
            for (m = 0; m < 4; m++) {
                Hu3DTexScrollPosSet(lbl_1_bss_1940[i][m], lbl_1_data_33C.e[digitC[m]].x, lbl_1_data_33C.e[digitC[m]].y, 0.0f);
            }
        }
    }
}

void fn_1_3700(void)
{
    s32 i;
    M542Model *a;
    M542Model *b;

    for (i = 0; i < 2; i++) {
        a = &G_MDLS[i + 0x20];
        b = &G_MDLS[i + 0xB];
        if (a->pos.y >= 170.0f) {
            b->pos.y = 0.0f;
        } else {
            b->pos.y = a->pos.y - 170.0f;
        }
    }
}

// ORIGINAL BUG (all wobble blocks below, here and in fn_1_39E0/5120/5420/5D30/6A30/737C):
// rot.z is computed from unkFC[i][0] (the x phase), not from the unkFC[i][1] phase that was just advanced.
void fn_1_37B0(s32 arg0)
{
    lbl_1_bss_1954.unkFC[arg0][0] = (2 + lbl_1_bss_1954.unkFC[arg0][0] + (rand8() % 10)) % 360;
    G_MDLS[arg0 + 0xF].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[arg0][0] / 180.0);
    lbl_1_bss_1954.unkFC[arg0][1] = (2 + lbl_1_bss_1954.unkFC[arg0][1] + (rand8() % 10)) % 360;
    G_MDLS[arg0 + 0xF].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[arg0][0] / 180.0);
}

void fn_1_39E0(void)
{
    s32 i;
    s32 j;
    M542Model *b;
    M542Model *a;

    for (j = 0; j < 2; j++) {
        a = &G_MDLS[j + 0x20];
        b = &G_MDLS[j + 0xB];
        if (a->pos.y >= 170.0f) {
            b->pos.y = 0.0f;
        } else {
            b->pos.y = a->pos.y - 170.0f;
        }
    }
    fn_1_328C();
    lbl_1_bss_1954.unkFC[0][0] = (2 + lbl_1_bss_1954.unkFC[0][0] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[0][1] = (2 + lbl_1_bss_1954.unkFC[0][1] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][0] = (2 + lbl_1_bss_1954.unkFC[1][0] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][1] = (2 + lbl_1_bss_1954.unkFC[1][1] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    fn_1_77EC();
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1954.unkEC[i]++ >= 0x32) {
            lbl_1_bss_1954.unkEC[i] = 0;
            if (DONE(i) == 0) {
                Hu3DMotionTimeSet(G_MDL(i + 7), 0.0f);
                Hu3DMotionTimeSet(G_MDL(i + 9), 0.0f);
                if (i == 0) {
                    HuAudFXPlay(0x815);
                } else {
                    HuAudFXPlay(0x816);
                }
            }
        }
        if ((DONE(i) == 0) | (lbl_1_bss_1954.cnt[i] > 0x258)) {
            lbl_1_bss_1954.unkF4[i] += 0.1;
            if (lbl_1_bss_1954.unkF4[i] > 85.0f) {
                lbl_1_bss_1954.unkF4[i] = 85.0f;
            }
            Hu3DMotionTimeSet(G_MDL(i + 0xF), lbl_1_bss_1954.unkF4[i]);
        }
    }
}

void fn_1_4008(s32 arg0)
{
    M542Model *m;

    m = &G_MDLS[arg0 + 0x20];
    switch (lbl_1_bss_1954.st[arg0].state) {
    case 0:
        if (DONE(arg0) == 0 && (lbl_1_bss_1954.pl[arg0].btnDown & 0x100) != 0) {
            lbl_1_bss_1954.st[arg0].state = 1;
            lbl_1_bss_1954.st[arg0].cnt = 0;
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][1], 0.0f, 2.0f, 0);
            lbl_1_bss_1954.vel[arg0][0] = 25.0f;
        }
        break;
    case 1:
        lbl_1_bss_1954.st[arg0].cnt++;
        m->pos.y += lbl_1_bss_1954.vel[arg0][0];
        lbl_1_bss_1954.vel[arg0][0] *= 0.85;
        if (lbl_1_bss_1954.vel[arg0][0] < 1.0f) {
            lbl_1_bss_1954.vel[arg0][0] = 1.0f;
        }
        if ((lbl_1_bss_1954.pl[arg0].btn & 0x100) == 0 && lbl_1_bss_1954.st[arg0].cnt > 4) {
            lbl_1_bss_1954.st[arg0].state = 2;
            lbl_1_bss_1954.vel[arg0][0] *= 0.5f;
        }
        if (lbl_1_bss_1954.st[arg0].cnt > 0x10) {
            lbl_1_bss_1954.st[arg0].state = 2;
            lbl_1_bss_1954.vel[arg0][0] *= 0.5f;
        }
        if (lbl_1_bss_1954.st[arg0].cnt > 3 && DONE(arg0) == 0
            && ((lbl_1_bss_1954.pl[arg0].btnDown & 0x100) != 0 || (lbl_1_bss_1954.pl[arg0].btnDown & 0x40) != 0)) {
            lbl_1_bss_1954.st[arg0].state = 3;
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][3], 0.0f, 8.0f, 0);
            lbl_1_bss_1954.st[arg0].cnt = 0;
            lbl_1_bss_1954.vel[arg0][0] *= 0.5f;
        }
        break;
    case 2:
        m->pos.y -= lbl_1_bss_1954.vel[arg0][0];
        lbl_1_bss_1954.vel[arg0][0] *= 1.1764705f;
        if (lbl_1_bss_1954.vel[arg0][0] > 30.0f) {
            lbl_1_bss_1954.vel[arg0][0] = 30.0f;
        }
        if (m->pos.y <= 170.0f) {
            m->pos.y = 170.0f;
            lbl_1_bss_1954.st[arg0].state = 0;
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][0], 0.0f, 5.0f, 0);
            lbl_1_bss_1954.vel[arg0][0] = 25.0f;
            lbl_1_bss_1954.st[arg0].cnt = 0;
            CharModelLandDustCreate(lbl_1_bss_1954.pl[arg0].charNo, &m->pos);
            break;
        }
        if (DONE(arg0) == 0 && ((lbl_1_bss_1954.pl[arg0].btnDown & 0x100) != 0 || (lbl_1_bss_1954.pl[arg0].btnDown & 0x40) != 0)) {
            lbl_1_bss_1954.st[arg0].state = 3;
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][3], 0.0f, 8.0f, 0);
            lbl_1_bss_1954.st[arg0].cnt = 0;
            lbl_1_bss_1954.vel[arg0][0] *= 0.5f;
        }
        break;
    case 3:
        if (lbl_1_bss_1954.st[arg0].cnt++ > 0xF) {
            m->pos.y -= lbl_1_bss_1954.vel[arg0][0];
            lbl_1_bss_1954.vel[arg0][0] *= 1.1764705f;
            if (lbl_1_bss_1954.vel[arg0][0] > 45.0f) {
                lbl_1_bss_1954.vel[arg0][0] = 45.0f;
            }
            if (m->pos.y <= 150.0f) {
                m->pos.y = 150.0f;
                if (DONE(arg0) == 0) {
                    if (arg0 == 0) {
                        HuAudFXPlay(0x80C);
                    } else {
                        HuAudFXPlay(0x80D);
                    }
                }
                Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][5], 0.0f, 4.0f, 0);
                DONE(arg0) = 1;
                Hu3DMotionSpeedSet(G_MDL(arg0 * 5 + 0x15), 0.0f);
                Hu3DMotionTimeSet(G_MDL(arg0 * 5 + 0x15), 30.0f);
                lbl_1_bss_1954.st[arg0].state = 4;
                lbl_1_bss_1954.st[arg0].cnt = 0;
                omVibrate(lbl_1_bss_1954.pl[arg0].plIdx, 0x14, 4, 2);
            }
        }
        break;
    case 4:
        if (lbl_1_bss_1954.st[arg0].cnt++ > 0xF) {
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][4], 0.0f, 4.0f, 0);
            lbl_1_bss_1954.st[arg0].state = 5;
            lbl_1_bss_1954.st[arg0].cnt = 0;
        }
        // fallthrough
    case 5:
        if (lbl_1_bss_1954.st[arg0].cnt++ > 0x1E) {
            Hu3DMotionShiftSet(m->modelId, lbl_1_bss_1954.motId[arg0][0], 0.0f, 2.0f, 0x40000001);
            lbl_1_bss_1954.st[arg0].state = 6;
        }
        break;
    }
}

void fn_1_4994(void)
{
    s32 i;
    s32 sp8[4] = { 0x1B6, 0x1F8, 0x210, 0x21C };

    for (i = 0; i < 2; i++) {
        memset(&lbl_1_bss_14[i * 0x1C], 0, 0x1C);
        G_REC14(i)->kind = lbl_1_bss_1954.pl[i].dif - 1;
#ifdef TARGET_PC /* easy gives -1, which read in front of the array */
        G_REC14(i)->unk14 = sp8[(G_REC14(i)->kind < 0) ? 0 : G_REC14(i)->kind];
#else
        G_REC14(i)->unk14 = sp8[G_REC14(i)->kind];
#endif
        if (G_REC14(i)->kind == 3) {
            G_REC14(i)->unk14 -= rand8() % 3;
        } else {
            G_REC14(i)->unk14 -= rand8() % 18;
        }
        G_REC14(i)->unk18 = (rand8() % 120) + 0x78;
    }
}

s32 fn_1_4B50(s32 arg0)
{
    s32 ret;

    ret = 0;
    if (lbl_1_bss_1954.cnt[arg0] >= G_REC14(arg0)->unk14) {
        G_REC14(arg0)->unkC = 0xF - (rand8() % 6);
        G_REC14(arg0)->unk10 = 5 + G_REC14(arg0)->unkC + (rand8() % 3);
        ret = 1;
    } else if (lbl_1_bss_1954.cnt[arg0] < G_REC14(arg0)->unk14 - 0x2D) {
        G_REC14(arg0)->unk18--;
        if (G_REC14(arg0)->unk18 <= 0) {
            G_REC14(arg0)->unkC = (rand8() % 6) + 0xA;
            G_REC14(arg0)->unk10 = 0;
            G_REC14(arg0)->unk18 = (rand8() % 60) + 0x3C;
            ret = 1;
        }
    }
    return ret;
}

void fn_1_4D48(s32 arg0)
{
    s32 ret;

    switch (G_REC14(arg0)->state) {
    case 0:
        ret = 0;
        if (lbl_1_bss_1954.cnt[arg0] >= G_REC14(arg0)->unk14) {
            G_REC14(arg0)->unkC = 0xF - (rand8() % 6);
            G_REC14(arg0)->unk10 = 5 + G_REC14(arg0)->unkC + (rand8() % 3);
            ret = 1;
        } else if (lbl_1_bss_1954.cnt[arg0] < G_REC14(arg0)->unk14 - 0x2D) {
            G_REC14(arg0)->unk18--;
            if (G_REC14(arg0)->unk18 <= 0) {
                G_REC14(arg0)->unkC = (rand8() % 6) + 0xA;
                G_REC14(arg0)->unk10 = 0;
                G_REC14(arg0)->unk18 = (rand8() % 60) + 0x3C;
                ret = 1;
            }
        }
        if (ret != 0) {
            G_REC14(arg0)->cnt8 = 0;
            G_REC14(arg0)->state++;
            lbl_1_bss_1954.pl[arg0].btnDown = 0x100;
            lbl_1_bss_1954.pl[arg0].btn = 0x100;
        }
        break;
    case 1:
        lbl_1_bss_1954.pl[arg0].btn = 0x100;
        G_REC14(arg0)->cnt8++;
        if (G_REC14(arg0)->cnt8 >= G_REC14(arg0)->unkC) {
            if (G_REC14(arg0)->unk10 != 0) {
                G_REC14(arg0)->state++;
            } else {
                G_REC14(arg0)->state = 0;
            }
        }
        break;
    case 2:
        G_REC14(arg0)->cnt8++;
        if (G_REC14(arg0)->cnt8 == G_REC14(arg0)->unk10) {
            lbl_1_bss_1954.pl[arg0].btnDown = 0x100;
            G_REC14(arg0)->state++;
        }
        break;
    }
}

void fn_1_5120(void)
{
    s32 i;
    s32 j;
    M542Model *b;
    M542Model *a;

    for (i = 0; i < 2; i++) {
        fn_1_4008(i);
        lbl_1_bss_1954.unkFC[i][0] = (2 + lbl_1_bss_1954.unkFC[i][0] + (rand8() % 10)) % 360;
        G_MDLS[i + 0xF].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[i][0] / 180.0);
        lbl_1_bss_1954.unkFC[i][1] = (2 + lbl_1_bss_1954.unkFC[i][1] + (rand8() % 10)) % 360;
        G_MDLS[i + 0xF].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[i][0] / 180.0);
        for (j = 0; j < 2; j++) {
            a = &G_MDLS[j + 0x20];
            b = &G_MDLS[j + 0xB];
            if (a->pos.y >= 170.0f) {
                b->pos.y = 0.0f;
            } else {
                b->pos.y = a->pos.y - 170.0f;
            }
        }
    }
    lbl_1_bss_1954.flow[0] = 0;
    fn_1_77EC();
}

void fn_1_5420(void)
{
    s32 i;
    s32 n;

    for (i = 0, n = 0; i < 2; i++) {
        fn_1_4008(i);
        if (lbl_1_bss_1954.st[i].state == 0) {
            n++;
        }
        if (lbl_1_bss_1954.st[i].state == 6) {
            n++;
        }
    }
    if (n == 2) {
        if (lbl_1_bss_1954.cnt[0] == lbl_1_bss_1954.cnt[1]) {
            lbl_1_bss_1954.flow[0] = 2;
            lbl_1_bss_1954.flow[1] = 0;
            if (lbl_1_bss_1954.cnt[0] > 0x258) {
                lbl_1_bss_1954.flow[1] = 1;
            }
            for (i = 0; i < 2; i++) {
                lbl_1_bss_1954.unkEC[i] = 0;
                Hu3DMotionTimeSet(G_MDL(i + 7), 0.0f);
                Hu3DMotionSpeedSet(G_MDL(i + 7), 3.0f);
                Hu3DMotionTimeSet(G_MDL(i + 9), 0.0f);
                Hu3DMotionSpeedSet(G_MDL(i + 9), 3.0f);
                DONE(i) = 0;
                Hu3DMotionSpeedSet(G_MDL(i * 5 + 0x15), 2.0f);
                Hu3DMotionShiftSet(G_MDL(i + 0x20), lbl_1_bss_1954.motId[i][8], 0.0f, 10.0f, 0);
            }
            HuAudFXPlay(0x815);
            HuAudFXPlay(0x816);
            lbl_1_data_334.unk0 = HuAudFXPlay(0x817);
            lbl_1_data_334.unk4 = HuAudFXPlay(0x818);
            HuAudFXPlay(0x1D);
        } else {
            lbl_1_bss_1954.flow[0] = 1;
            if (lbl_1_bss_1954.cnt[0] > lbl_1_bss_1954.cnt[1]) {
                if (lbl_1_bss_1954.cnt[0] > 0x258) {
                    lbl_1_bss_1954.flow[1] = 1;
                } else {
                    lbl_1_bss_1954.flow[1] = 0;
                }
            } else if (lbl_1_bss_1954.cnt[1] > 0x258) {
                lbl_1_bss_1954.flow[1] = 0;
            } else {
                lbl_1_bss_1954.flow[1] = 1;
            }
            lbl_1_bss_1954.unkEC[lbl_1_bss_1954.flow[1] ^ 1] = 0;
            Hu3DMotionTimeSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) + 7), 0.0f);
            Hu3DMotionSpeedSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) + 7), 3.0f);
            Hu3DMotionTimeSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) + 9), 0.0f);
            Hu3DMotionSpeedSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) + 9), 3.0f);
            if (lbl_1_bss_1954.flow[1] == 0) {
                HuAudFXPlay(0x816);
                lbl_1_data_334.unk4 = HuAudFXPlay(0x818);
            } else {
                HuAudFXPlay(0x815);
                lbl_1_data_334.unk0 = HuAudFXPlay(0x817);
            }
            HuAudFXPlay(0x1D);
            DONE(lbl_1_bss_1954.flow[1] ^ 1) = 0;
            Hu3DMotionSpeedSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) * 5 + 0x15), 2.0f);
            Hu3DMotionShiftSet(G_MDL((lbl_1_bss_1954.flow[1] ^ 1) + 0x20), lbl_1_bss_1954.motId[lbl_1_bss_1954.flow[1] ^ 1][8], 0.0f, 10.0f, 0);
        }
        lbl_1_bss_1954.unkB0 = 0;
    }
    lbl_1_bss_1954.unkFC[0][0] = (2 + lbl_1_bss_1954.unkFC[0][0] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[0][1] = (2 + lbl_1_bss_1954.unkFC[0][1] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][0] = (2 + lbl_1_bss_1954.unkFC[1][0] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][1] = (2 + lbl_1_bss_1954.unkFC[1][1] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
}

void fn_1_5D30(void)
{
    s32 loser;
    s32 t;
    s32 plIdx;

    loser = lbl_1_bss_1954.flow[1] ^ 1;
    if (lbl_1_bss_1954.unkEC[loser]++ >= 0x21) {
        lbl_1_bss_1954.unkEC[loser] = 0;
        Hu3DMotionTimeSet(G_MDL(loser + 7), 0.0f);
        Hu3DMotionTimeSet(G_MDL(loser + 9), 0.0f);
        if (lbl_1_bss_1954.unkB0 < 1) {
            if (loser == 0) {
                HuAudFXPlay(0x815);
            } else {
                HuAudFXPlay(0x816);
            }
        }
    }
    switch (lbl_1_bss_1954.unkB0) {
    case 0:
        lbl_1_bss_1954.unkF4[loser] += 0.2;
        Hu3DMotionTimeSet(G_MDL(loser + 0xF), lbl_1_bss_1954.unkF4[loser]);
        if (lbl_1_bss_1954.unkF4[loser] > 99.0f) {
            lbl_1_bss_1954.unkF4[loser] = 99.0f;
            lbl_1_bss_1954.unkB0++;
            Hu3DMotionShiftSet(G_MDL(loser + 0x20), lbl_1_bss_1954.motId[loser][7], 0.0f, 4.0f, 0);
            omVibrate(lbl_1_bss_1954.pl[loser].plIdx, 0x50, 0xC, 0);
            Hu3DModelAttrSet(G_MDL(loser + 0xF), 1);
            Hu3DModelAttrReset(G_MDL(loser + 0x1B), 1);
            Hu3DMotionTimeSet(G_MDL(loser + 0x1B), 0.0f);
            Hu3DMotionSpeedSet(G_MDL(loser + 0x1B), 4.0f);
            Hu3DModelAttrReset(G_MDL(loser + 0x1B), 0x40000001);
            Hu3DModelAttrSet(G_MDL(loser + 0xF), 1);
            Hu3DModelAttrReset(G_MDL(loser + 0x1E), 1);
            Hu3DMotionTimeSet(G_MDL(loser + 0x1E), 0.0f);
            Hu3DMotionSpeedSet(G_MDL(loser + 0x1E), 4.0f);
            HuAudFXPlay(0x1E);
            if (loser == 0) {
                HuAudFXStop(lbl_1_data_334.unk0);
                HuAudFXPlay(0x810);
            } else {
                HuAudFXStop(lbl_1_data_334.unk4);
                HuAudFXPlay(0x811);
            }
            fn_1_7778(loser + 4);
        }
        break;
    case 1:
        G_MDLS[loser + 0x20].pos.z += 30.0f;
        G_MDLS[loser + 0x20].pos.y += 6.0;
        G_MDLS[loser + 0x20].pos.x += (f32) (6 - loser * 0xC);
        if (G_MDLS[loser + 0x20].pos.z >= 2000.0f) {
            lbl_1_bss_1954.unkB0++;
            lbl_1_bss_78[0].center.x = (f32) (lbl_1_bss_1954.flow[1] * 0x1A4 - 0xD2);
            lbl_1_bss_78[0].center.z = 254.0f;
            lbl_1_bss_78[0].rot.x = -5.0f;
            lbl_1_bss_78[0].zoom = 600.0f;
            omCameraViewMoveSimple(&lbl_1_bss_78[0], 0x3C);
        }
        break;
    case 2:
        if (omCameraViewCheck(1) != 0) {
            CharModelVoicePanSet(lbl_1_bss_1954.pl[0].charNo, 0x40);
            CharModelVoicePanSet(lbl_1_bss_1954.pl[1].charNo, 0x40);
            lbl_1_bss_1B28[0] = GameMesCreate(4, 3, lbl_1_bss_1954.pl[lbl_1_bss_1954.flow[1]].charNo, -1, -1, -1);
            Hu3DMotionShiftSet(G_MDL(lbl_1_bss_1954.flow[1] + 0x20), lbl_1_bss_1954.motId[lbl_1_bss_1954.flow[1]][6], 0.0f, 8.0f, 0);
            plIdx = lbl_1_bss_1954.pl[lbl_1_bss_1954.flow[1]].plIdx;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[plIdx].mgCoinBonus = 0xA;
            }
            HuAudJinglePlay(0x79);
            lbl_1_bss_1954.unkB0++;
            lbl_1_bss_1954.st[0].unk0 = 0;
        }
        break;
    case 3:
        lbl_1_bss_1954.st[0].unk0++;
        if (GameMesStatGet(lbl_1_bss_1B28[0]) == 0 && lbl_1_bss_1954.st[0].unk0 >= 0xD2) {
            GameMesKill(lbl_1_bss_1B28[0]);
            MgSeqModeNext();
        }
        break;
    }
    lbl_1_bss_1954.unkFC[0][0] = (2 + lbl_1_bss_1954.unkFC[0][0] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[0][1] = (2 + lbl_1_bss_1954.unkFC[0][1] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][0] = (2 + lbl_1_bss_1954.unkFC[1][0] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][1] = (2 + lbl_1_bss_1954.unkFC[1][1] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    t = lbl_1_bss_1954.flow[1] ^ 1;
    lbl_1_bss_1954.unkFC[t][0] = (2 + lbl_1_bss_1954.unkFC[t][0] + (rand8() % 10)) % 360;
    G_MDLS[t + 0xF].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[t][0] / 180.0);
    lbl_1_bss_1954.unkFC[t][1] = (2 + lbl_1_bss_1954.unkFC[t][1] + (rand8() % 10)) % 360;
    G_MDLS[t + 0xF].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[t][0] / 180.0);
    fn_1_328C();
    fn_1_328C();
    fn_1_77EC();
}

void fn_1_6A30(void)
{
    s32 i;
    s32 n;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_1954.unkEC[i]++ >= 0x21) {
            lbl_1_bss_1954.unkEC[i] = 0;
            Hu3DMotionTimeSet(G_MDL(i + 7), 0.0f);
            Hu3DMotionTimeSet(G_MDL(i + 9), 0.0f);
            if (lbl_1_bss_1954.unkB0 < 1) {
                if (i == 0) {
                    HuAudFXPlay(0x815);
                } else {
                    HuAudFXPlay(0x816);
                }
            }
        }
    }
    switch (lbl_1_bss_1954.unkB0) {
    case 0:
        for (i = 0, n = 0; i < 2; i++) {
            lbl_1_bss_1954.unkF4[i] += 0.2;
            if (lbl_1_bss_1954.unkF4[i] > 99.0f) {
                lbl_1_bss_1954.unkF4[i] = 99.0f;
                n++;
            }
            Hu3DMotionTimeSet(G_MDL(i + 0xF), lbl_1_bss_1954.unkF4[i]);
        }
        if (n == 2) {
            lbl_1_bss_1954.unkB0++;
            for (i = 0; i < 2; i++) {
                Hu3DMotionShiftSet(G_MDL(i + 0x20), lbl_1_bss_1954.motId[i][7], 0.0f, 8.0f, 0);
                omVibrate(lbl_1_bss_1954.pl[i].plIdx, 0x50, 0xC, 0);
                Hu3DModelAttrSet(G_MDL(i + 0xF), 1);
                Hu3DModelAttrReset(G_MDL(i + 0x1B), 1);
                Hu3DMotionTimeSet(G_MDL(i + 0x1B), 0.0f);
                Hu3DMotionSpeedSet(G_MDL(i + 0x1B), 4.0f);
                Hu3DModelAttrReset(G_MDL(i + 0x1B), 0x40000001);
                Hu3DModelAttrReset(G_MDL(i + 0x1E), 1);
                Hu3DMotionTimeSet(G_MDL(i + 0x1E), 0.0f);
                Hu3DMotionSpeedSet(G_MDL(i + 0x1E), 4.0f);
                fn_1_7778(i + 4);
            }
            HuAudFXPlay(0x1E);
            HuAudFXStop(lbl_1_data_334.unk0);
            HuAudFXStop(lbl_1_data_334.unk4);
            HuAudFXPlay(0x810);
            HuAudFXPlay(0x811);
        }
        break;
    case 1:
        for (i = 0; i < 2; i++) {
            G_MDLS[i + 0x20].pos.z += 30.0f;
            G_MDLS[i + 0x20].pos.y += 6.0;
            G_MDLS[i + 0x20].pos.x += (f32) (6 - i * 0xC);
        }
        if (G_MDLS[0x20].pos.z >= 2000.0f) {
            lbl_1_bss_1954.unkB0++;
        }
        break;
    case 2:
        lbl_1_bss_1B28[0] = GameMesCreate(2, 2);
        HuAudJinglePlay(0x7B);
        lbl_1_bss_1954.unkB0++;
        lbl_1_bss_1954.st[0].unk0 = 0;
        break;
    case 3:
        lbl_1_bss_1954.st[0].unk0++;
        if (GameMesStatGet(lbl_1_bss_1B28[0]) == 0 && lbl_1_bss_1954.st[0].unk0 >= 0xD2) {
            GameMesKill(lbl_1_bss_1B28[0]);
            MgSeqModeNext();
        }
        break;
    }
    for (i = 0; i < 2; i++) {
        lbl_1_bss_1954.unkFC[0][0] = (2 + lbl_1_bss_1954.unkFC[0][0] + (rand8() % 10)) % 360;
        G_MDLS[15].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
        lbl_1_bss_1954.unkFC[0][1] = (2 + lbl_1_bss_1954.unkFC[0][1] + (rand8() % 10)) % 360;
        G_MDLS[15].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
        lbl_1_bss_1954.unkFC[1][0] = (2 + lbl_1_bss_1954.unkFC[1][0] + (rand8() % 10)) % 360;
        G_MDLS[16].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
        lbl_1_bss_1954.unkFC[1][1] = (2 + lbl_1_bss_1954.unkFC[1][1] + (rand8() % 10)) % 360;
        G_MDLS[16].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    }
    fn_1_328C();
    fn_1_328C();
    fn_1_77EC();
}

void fn_1_737C(void)
{
    fn_1_77EC();
    lbl_1_bss_1954.unkFC[0][0] = (2 + lbl_1_bss_1954.unkFC[0][0] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[0][1] = (2 + lbl_1_bss_1954.unkFC[0][1] + (rand8() % 10)) % 360;
    G_MDLS[15].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[0][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][0] = (2 + lbl_1_bss_1954.unkFC[1][0] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.x = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
    lbl_1_bss_1954.unkFC[1][1] = (2 + lbl_1_bss_1954.unkFC[1][1] + (rand8() % 10)) % 360;
    G_MDLS[16].rot.z = 2.0 * sin(3.141592653589793 * (f64) lbl_1_bss_1954.unkFC[1][0] / 180.0);
}

void fn_1_771C(s32 arg0)
{
    s32 i;
    s32 end;

    i = arg0;
    end = i + 1;
    if (i < 0) {
        i = 0;
        end = 4;
    }
    for (; i < end; i++) {
        // ORIGINAL BUG: indexes with arg0 instead of i (arg0 == -1 writes lbl_1_bss_1AA8[-1])
#ifdef TARGET_PC
        if (arg0 >= 0)
#endif
        lbl_1_bss_1AA8[arg0].unk4 = 0;
    }
}

void fn_1_7778(s32 arg0)
{
    if (arg0 < 4) {
        lbl_1_bss_1AA8[arg0].unk0 = 1;
        lbl_1_bss_1AA8[arg0].unk4 = 0;
        return;
    }
    lbl_1_bss_1AA8[arg0 - 4].unk0 = 1;
    lbl_1_bss_1AA8[arg0 - 4].unk4 = arg0;
}

void fn_1_77EC(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (lbl_1_bss_1AA8[i].unk0 != 0) {
            fn_1_7848(i);
        }
    }
}

void fn_1_7848(s32 arg0)
{
    switch (lbl_1_bss_1AA8[arg0].unk4) {
    case 0:
        lbl_1_bss_1AA8[arg0].unkC = 0;
        lbl_1_bss_1AA8[arg0].unk8 = 0;
        lbl_1_bss_1AA8[arg0].unk4 += 1;
        switch (arg0) {
        case 0:
        case 2:
            lbl_1_bss_1AA8[arg0].unk14 = (f32) (-0x190 - ((rand8() * 0x10) % 6));
            lbl_1_bss_1AA8[arg0].unk18 = (f32) (0xAA - (rand8() % 40));
            lbl_1_bss_1AA8[arg0].unk1C = 400.0f;
            lbl_1_bss_1AA8[arg0].unk10 = (f32) (0x32 - (rand8() % 30));
            break;
        case 1:
        case 3:
            lbl_1_bss_1AA8[arg0].unk14 = (f32) (-0x1F4 - ((rand8() * 0x10) % 6));
            lbl_1_bss_1AA8[arg0].unk18 = (f32) ((rand8() % 20) + 0x12C);
            lbl_1_bss_1AA8[arg0].unk1C = 200.0f;
            lbl_1_bss_1AA8[arg0].unk10 = (f32) -(0x14 - (rand8() % 10));
            break;
        }
        if (arg0 >= 2) {
            lbl_1_bss_1AA8[arg0].unk14 = -lbl_1_bss_1AA8[arg0].unk14;
            if (arg0 == 2) {
                lbl_1_bss_1AA8[arg0].unk10 = 180.0f - lbl_1_bss_1AA8[arg0].unk10;
            } else {
                lbl_1_bss_1AA8[arg0].unk10 = -180.0f - lbl_1_bss_1AA8[arg0].unk10;
            }
        }
        break;
    case 1:
        lbl_1_bss_1AA8[arg0].unkC += 1;
        if (lbl_1_bss_1AA8[arg0].unkC >= 0x1E) {
            lbl_1_bss_1AA8[arg0].unk4 += 1;
            return;
        }
        fn_1_7E90(arg0);
        fn_1_800C(arg0);
        return;
    case 2:
        if (fn_1_800C(arg0) == 0) {
            lbl_1_bss_1AA8[arg0].unk4 += 1;
            return;
        }
        break;
    case 3:
        lbl_1_bss_1AA8[arg0].unk0 = 0;
        return;
    case 4:
    case 5:
        lbl_1_bss_1AA8[arg0].unkC = 0;
        lbl_1_bss_1AA8[arg0].unk8 = 0;
        lbl_1_bss_1AA8[arg0].unk14 = (f32) (((lbl_1_bss_1AA8[arg0].unk4 - 4) * 0x244) - 0x122);
        lbl_1_bss_1AA8[arg0].unk18 = 132.0f;
        lbl_1_bss_1AA8[arg0].unk1C = -128.0f;
        lbl_1_bss_1AA8[arg0].unk10 = 90.0f;
        lbl_1_bss_1AA8[arg0].unk4 = 6;
        return;
    case 6:
        lbl_1_bss_1AA8[arg0].unkC += 1;
        if ((lbl_1_bss_1AA8[arg0].unkC % 5) == 0) {
            fn_1_8180(arg0);
        }
        fn_1_835C(arg0);
        break;
    }
}

#define VIS(f) (lbl_1_bss_1AA8[arg0].f)

void fn_1_7E90(s32 arg0)
{
    M542Obj *o;

    o = lbl_1_bss_E8[arg0] + VIS(unk8);
    o->active = o->active + 1;
    o->unkC = (f32) (((rand8() % 48) - 0x18) / 4);
    o->unk4 = 0;
    Hu3DModelAttrReset(o->modelId, 1);
    Hu3DMotionTimeSet(o->modelId, 0.0f);
    Hu3DMotionSpeedSet(o->modelId, 3.33f);
    Hu3DModelPosSetV(o->modelId, (Point3d *) &VIS(unk14));
    o->pos.x = VIS(unk14);
    o->pos.y = VIS(unk18);
    o->pos.z = VIS(unk1C);
    VIS(unk8) += 1;
}

s32 fn_1_800C(s32 arg0)
{
    s32 i;
    s32 count;
    M542Obj *o;
    f32 spd;

    count = 0;
    spd = 13.5f;
    o = lbl_1_bss_E8[arg0];
    for (i = 0; i < 0x1E; i++, o++) {
        if (o->active != 0) {
            if (o->unk4 < 0x1D) {
                o->pos.x = o->pos.x + spd * cos(3.141592653589793 * (f64) (o->unkC + VIS(unk10)) / 180.0);
                o->pos.y = o->pos.y + spd * sin(3.141592653589793 * (f64) (o->unkC + VIS(unk10)) / 180.0);
                o->unk4 += 1;
            } else {
                o->active = 0;
                Hu3DModelAttrSet(o->modelId, 1);
            }
            count += 1;
        }
    }
    return count;
}

void fn_1_8180(s32 arg0)
{
    M542Obj *o;

    o = lbl_1_bss_E8[arg0] + VIS(unk8);
    o->active = o->active + 1;
    o->unkC = (f32) (((rand8() % 24) - 0xC) / 4);
    o->unk4 = 0;
    Hu3DModelAttrReset(o->modelId, 1);
    Hu3DMotionTimeSet(o->modelId, 0.0f);
    Hu3DMotionSpeedSet(o->modelId, 3.3f);
    Hu3DModelScaleSet(o->modelId, 0.3f, 0.3f, 1.0f);
    Hu3DModelPosSetV(o->modelId, (Point3d *) &VIS(unk14));
    o->pos.x = VIS(unk14);
    o->pos.y = VIS(unk18);
    o->pos.z = VIS(unk1C);
    VIS(unk8) = (VIS(unk8) + 1) % 30;
}

s32 fn_1_835C(s32 arg0)
{
    s32 i;
    s32 count;
    M542Obj *o;
    f32 spd;

    count = 0;
    spd = 4.0f;
    o = lbl_1_bss_E8[arg0];
    for (i = 0; i < 0x1E; i++, o++) {
        if (o->active != 0) {
            if (o->unk4 < 0x1E) {
                o->pos.x = o->pos.x + spd * cos(3.141592653589793 * (f64) (o->unkC + VIS(unk10)) / 180.0);
                o->pos.y = o->pos.y + spd * sin(3.141592653589793 * (f64) (o->unkC + VIS(unk10)) / 180.0);
                o->unk4 += 1;
            } else {
                o->active = 0;
                Hu3DModelAttrSet(o->modelId, 1);
            }
            count += 1;
        }
    }
    return count;
}

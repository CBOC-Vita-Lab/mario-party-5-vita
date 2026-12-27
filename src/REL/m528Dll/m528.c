#include "game/hu3d.h"
#include "game/hsfex.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/process.h"
#include "game/mg/seqman.h"
#include "game/data.h"
#include "game/gamework.h"
#include "game/charman.h"
#include "game/audio.h"
#include "game/frand.h"
#include "game/flag.h"
#include "datanum/char.h"

#include "REL/m528Dll.h"

#include <math.h>

typedef void (*M528VoidFunc)(void);
extern M528VoidFunc _ctors[];
extern M528VoidFunc _dtors[];

void ObjectSetup(void);
void fn_1_1E8(s16 mode, s16 frameNo);
void fn_1_238(s16 mode, s16 frameNo);
void fn_1_8E4(s16 mode, s16 frameNo);
void fn_1_954(s16 mode, s16 frameNo);
void fn_1_9CC(s16 mode, s16 frameNo);
void fn_1_B10(s16 mode, s16 frameNo);
void fn_1_ED0(s16 mode, s16 frameNo);
void fn_1_1118(s16 mode, s16 frameNo);
void fn_1_111C(s16 mode, s16 frameNo);
void fn_1_113C(OMOBJ *obj);
void fn_1_1368(OMOBJ *obj);
void fn_1_13CC(void);
void fn_1_13D0(OMOBJ *obj);
void fn_1_1458(OMOBJ *obj);
void fn_1_1534(void);
void fn_1_1538(M528Work *work);
void fn_1_15EC(M528Work *work);
void fn_1_16C4(M528Work *work);
void fn_1_17B0(M528Work *work);
void fn_1_1874(M528Work *work);
void fn_1_18E0(M528Work *work);
void fn_1_1918(M528Cam *cam);
void fn_1_198C(M528Cam *cam, s32 idx);
void fn_1_1A20(M528Cam *cam);
void fn_1_1CAC(M528Work *work);
s32 fn_1_1DFC(M528Player *player);
s32 fn_1_1ECC(M528Player *player);
s32 fn_1_1F8C(M528Player *player);
s32 fn_1_2080(M528Player *player);
s32 fn_1_22B4(M528Player *player);
s32 fn_1_237C(M528Player *player);
s32 fn_1_2488(M528Player *player);
s32 fn_1_2564(M528Player *player);
s32 fn_1_25FC(M528Player *player);
s32 fn_1_2680(M528Player *player);
s32 fn_1_2704(M528Player *player);
s32 fn_1_2758(M528Player *player);
s32 fn_1_27AC(M528Player *player);
s32 fn_1_2A00(M528Player *player);
s16 fn_1_2C40(s16 arg0, s32 dif);
s16 fn_1_2D7C(M528Player *player);
s16 fn_1_2E3C(M528Player *player);
s32 fn_1_2EC0(M528Team *team);
void fn_1_32D0(M528Slot *slot);
void fn_1_3330(M528Work *work);
void fn_1_36DC(M528Pole *pole);
s32 fn_1_3750(M528Pole *pole, f32 speed);
void fn_1_38F8(M528Work *work);
void fn_1_3A00(M528Work *work);
s32 fn_1_3CA0(M528Cam *cam);
s32 fn_1_3EFC(M528Cam *cam);
s32 fn_1_4158(M528Cam *cam);
s32 fn_1_43B4(M528Cam *cam);
s32 fn_1_4540(M528Cam *cam);
void fn_1_46CC(M528Work *work);
s32 fn_1_47F0(M528Team *team);
s32 fn_1_495C(M528Team *team);
s32 fn_1_4B04(M528Pole *pole);
s32 fn_1_4C84(M528Pole *pole);
void fn_1_4E80(M528Work *work);
void fn_1_4F30(M528Work *work);
M528Node *fn_1_4FF4(M528Work *work, s32 (*func)(M528Node *), void *data);
void fn_1_5048(M528Work *work, M528Node *node);
void fn_1_50B0(M528Work *work);
void fn_1_5194(void *arg0);
void fn_1_51A8(M528Work *work);
void fn_1_5BF8(M528Work *work);
void fn_1_6320(M528Work *work);
void fn_1_6410(M528Work *work);
void fn_1_654C(M528Work *work);
void fn_1_6688(M528Work *work);
void fn_1_67C4(M528Work *work);
void fn_1_6900(M528Work *work);
void fn_1_6A3C(M528Work *work);
void fn_1_6B78(M528Work *work);
void fn_1_6CB4(M528Work *work);
void fn_1_B384(M528Work *work);
void fn_1_C314(M528Work *work);
void fn_1_C3DC(M528Work *work);
void fn_1_C530(M528Work *work);
void fn_1_C728(M528Work *work);
void fn_1_C8B4(M528Work *work);
void fn_1_CA34(M528Work *work);
void fn_1_CAEC(M528Work *work);
void fn_1_CC40(M528Work *work);
void fn_1_B528(M528Mover *mv, s16 wait);
void fn_1_B6D4(M528Mover *mv);

MGSEQ_PARAM lbl_1_data_0 = {
    0x12C,
    0,
    fn_1_1E8,
    fn_1_238,
    fn_1_8E4,
    fn_1_954,
    fn_1_9CC,
    fn_1_B10,
    fn_1_ED0,
    fn_1_1118,
    fn_1_111C,
};

s32 lbl_1_data_28[13][8] = {
    { 0x008C0000, 0x008C0003, 0x008C0004, 0x008C0008, 0x008C000A, 0x008C0009, 0x008C0006, 0x008C0007 },
    { 0x00330000, 0x00330003, 0x00330004, 0x00330008, 0x0033000A, 0x00330009, 0x00330006, 0x00330007 },
    { 0x00B70000, 0x00B70003, 0x00B70004, 0x00B70008, 0x00B7000A, 0x00B70009, 0x00B70006, 0x00B70007 },
    { 0x00ED0000, 0x00ED0003, 0x00ED0004, 0x00ED0008, 0x00ED000A, 0x00ED0009, 0x00ED0006, 0x00ED0007 },
    { 0x00E60000, 0x00E60003, 0x00E60004, 0x00E60008, 0x00E6000A, 0x00E60009, 0x00E60006, 0x00E60007 },
    { 0x00170000, 0x00170003, 0x00170004, 0x00170008, 0x0017000A, 0x00170009, 0x00170006, 0x00170007 },
    { 0x00E00000, 0x00E00003, 0x00E00004, 0x00E00008, 0x00E0000A, 0x00E00009, 0x00E00006, 0x00E00007 },
    { 0x002D0000, 0x002D0003, 0x002D0004, 0x002D0008, 0x002D000A, 0x002D0009, 0x002D0006, 0x002D0007 },
    { 0x00C90000, 0x00C90003, 0x00C90004, 0x00C90008, 0x00C9000A, 0x00C90009, 0x00C90006, 0x00C90007 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B0000A, 0x00B00009, 0x00B00006, 0x00B00007 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B0000A, 0x00B00009, 0x00B00006, 0x00B00007 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B0000A, 0x00B00009, 0x00B00006, 0x00B00007 },
    { 0x00B00000, 0x00B00003, 0x00B00004, 0x00B00008, 0x00B0000A, 0x00B00009, 0x00B00006, 0x00B00007 },
};

s32 lbl_1_data_1C8[54] = {
    0x00560000, 0x00560001, 0x00560002, 0x00560003,
    0x00560004, 0x00560005, 0x00560006, 0x00560007,
    0x00560008, 0x00560009, 0x0056000A, 0x0056000D,
    0x0056000E, 0x00560011, 0x00560012, 0x00560013,
    0x00560014, 0x00560015, 0x00560016, 0x00560017,
    0x00560018, 0x00560019, 0x0056001A, 0x0056001B,
    0x0056001C, 0x0056001D, 0x0056001E, 0x0056001F,
    0x00560020, 0x00560021, 0x00560022, 0x00560023,
    0x00560024, 0x00560025, 0x00560026, 0x00560027,
    0x00560028, 0x00560029, 0x0056002A, 0x0056002B,
    0x0056002C, 0x0056002D, 0x0056002E, 0x0056002F,
    0x00560030, 0x00560031, 0x00560033, 0x00560035,
    0x00560037, 0x00560038, 0x00560039, 0x0056003A,
    0x0056003B, 0x0056003C,
};

s32 lbl_1_data_2A0[7] = { 0x0056000B, 0x0056000C, 0x0056000F, 0x00560010, 0x00560032, 0x00560034, 0x00560036 };

f32 lbl_1_data_2BC[4][6] = {
    { 0.0f, 717.0f, 0.0f, 90.0f, 37.0f, 8680.0f },
    { 0.0f, 124.0f, 0.0f, 90.0f, 26.0f, 3810.0f },
    { -300.0f, 124.0f, 0.0f, 90.0f, 21.0f, 3810.0f },
    { 300.0f, 124.0f, 0.0f, 90.0f, 21.0f, 3810.0f },
};

Vec lbl_1_data_31C[0x37] = {
    { 76.3527f, -28.65594f, 303.8886f },
    { 89.36818f, -20.12116f, 627.3725f },
    { 132.45467f, -7.8856f, 617.07947f },
    { 175.47755f, 5.14328f, 603.90344f },
    { 213.52226f, 19.1923f, 583.2219f },
    { 258.0741f, 35.48818f, 558.334f },
    { 307.4178f, 53.50759f, 528.4491f },
    { 351.7477f, 71.07372f, 488.91357f },
    { 387.29947f, 86.45116f, 453.47565f },
    { 423.9798f, 102.31677f, 416.9127f },
    { 453.92682f, 114.74768f, 374.23383f },
    { 482.55255f, 128.153f, 327.6315f },
    { 506.63617f, 140.91176f, 280.20404f },
    { 523.21515f, 149.26572f, 234.10138f },
    { 536.4226f, 157.65977f, 186.78319f },
    { 545.4938f, 165.1289f, 144.12125f },
    { 550.5082f, 169.3213f, 99.43111f },
    { 555.52264f, 173.5137f, 54.74098f },
    { 554.31415f, 178.93967f, 10.26389f },
    { 548.245f, 182.21725f, -43.50827f },
    { 540.7429f, 184.87166f, -94.25285f },
    { 526.2494f, 189.22081f, -148.9162f },
    { 508.16705f, 190.19507f, -199.4755f },
    { 485.3958f, 191.22429f, -246.7632f },
    { 455.54944f, 191.06044f, -297.0153f },
    { 422.8942f, 189.8421f, -342.977f },
    { 387.02106f, 188.64108f, -381.5805f },
    { 347.565f, 184.92625f, -416.4199f },
    { 297.2428f, 181.25046f, -457.2818f },
    { 241.78398f, 175.96623f, -490.8356f },
    { 182.54707f, 170.04622f, -518.3706f },
    { 126.37634f, 165.11037f, -538.3222f },
    { 64.86789f, 158.29259f, -552.0461f },
    { 5.82033f, 152.42786f, -559.9274f },
    { -56.36307f, 144.40205f, -559.3981f },
    { -127.3225f, 136.82695f, -552.8494f },
    { -175.3741f, 132.81107f, -542.1f },
    { -219.185f, 128.13605f, -528.8677f },
    { -271.0152f, 123.20982f, -509.1224f },
    { -328.317f, 119.05633f, -478.0202f },
    { -383.0389f, 115.4856f, -437.4594f },
    { -429.5695f, 112.6725f, -396.8103f },
    { -477.0712f, 112.08831f, -339.5657f },
    { -511.2278f, 113.79501f, -290.2382f },
    { -544.9306f, 114.67406f, -219.9456f },
    { -565.2117f, 118.71691f, -148.9897f },
    { -576.6864f, 124.72604f, -55.24234f },
    { -571.7904f, 132.87604f, 20.97713f },
    { -559.52f, 138.74858f, 81.16179f },
    { -541.5015f, 145.87262f, 143.0994f },
    { -516.2133f, 150.99301f, 190.12534f },
    { -486.0693f, 159.3626f, 235.53607f },
    { -453.4974f, 169.35678f, 280.1392f },
    { -419.3569f, 178.96738f, 310.31488f },
    { -205.5353f, 173.01883f, 111.80605f },
};

s32 lbl_1_bss_0;
Vec lbl_1_bss_4[0x37];
OMOBJ *lbl_1_bss_298;
OMOBJMAN *lbl_1_bss_29C;

const u16 lbl_1_rodata_10[4] = { 1, 2, 4, 8 };

int _prolog(void)
{
    M528VoidFunc *ctors = _ctors;

    while (*ctors != 0) {
        (**ctors)();
        ctors++;
    }
    ObjectSetup();
    return 0;
}

void _epilog(void)
{
    M528VoidFunc *dtors = _dtors;

    while (*dtors != 0) {
        (**dtors)();
        dtors++;
    }
}

void ObjectSetup(void)
{
    OMOBJ *obj;
    s32 i;
    M528Work *work;

    lbl_1_bss_29C = omInitObjMan(10, 0x2000);
    omGameSysInit(lbl_1_bss_29C);
    obj = omAddObjEx(lbl_1_bss_29C, 0x65, 0, 0, -1, fn_1_13D0);
    lbl_1_bss_298 = obj;
    obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x4D70, 0x10000000);
    work = obj->data;
    fn_1_16C4(work);
    fn_1_15EC(work);
    fn_1_17B0(work);
    for (i = 0; i < 4; i++) {
        obj = omAddObjEx(lbl_1_bss_29C, 0x64, 1, 8, 0, fn_1_113C);
        obj->data = HuMemDirectMallocNum(HEAP_HEAP, 0x5C, 0x10000000);
        obj->work[0] = i;
    }
    fn_1_1538(work);
    Hu3DBGColorSet(0, 0, 0);
    Hu3DNoSyncSet(1);
    MgSeqCreate(&lbl_1_data_0);
}

void fn_1_1E8(s16 mode, s16 frameNo)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    work->mode = 0;
    work->pick[0] = -1;
    work->pick[1] = -1;
    MgSeqModeNext();
}

void fn_1_238(s16 mode, s16 frameNo)
{
    s16 sp8[4] = { 2, 0xD, 0x19, 0x27 };
    M528Work *work;
    M528Player *player;
    s32 i;
    s32 ang1;
    s32 ang2;

    work = lbl_1_bss_298->data;
    switch (work->mode) {
        case 0:
            MgSeqModeChangeOff();
            work->angle = 0.0f;
            work->timer = 0;
            work->mode++;
        case 1:
            work->timer++;
            if (work->timer >= 60) {
                work->spinMax = 3.0f + (f32)(s32)frandmod(100) / 100.0f;
                work->timer = 0;
                HuAudFXPlay(0x786);
                HuAudFXPlay(0x78E);
                work->mode++;
            }
            break;
        case 2:
            work->speed = 0.5 * (work->spinMax * (1.0 + cos(M_PI * ((180.0f * ((f32)work->timer / 60.0f)) - 180.0f) / 180.0)));
            work->angle -= work->speed;
            if (work->angle < 0.0f) {
                work->angle += 360.0f;
            }
            if (work->timer == 50) {
                work->camFunc = fn_1_3CA0;
            }
            work->timer++;
            if (work->timer > 60) {
                work->timer = 0;
                work->mode++;
            }
            break;
        case 3:
            work->speed = 0.2f + (0.5 * (work->spinMax * (1.0 + cos(M_PI * (180.0f * ((f32)work->timer / 120.0f)) / 180.0))));
            work->angle -= work->speed;
            if (work->angle < 0.0f) {
                work->angle += 360.0f;
            }
            work->timer++;
            if (work->timer >= 120) {
                work->mode++;
                ang1 = work->angle / 22.5f;
                work->target = 22.5f * (f32)ang1;
            }
            break;
        case 4:
            work->angle -= work->speed;
            if (work->angle <= work->target) {
                work->angle = work->target;
                work->mode++;
            }
            break;
        case 5:
            if (work->angle < 0.0f) {
                work->angle += 360.0f;
            }
            ang2 = work->angle / 22.5f;
            work->pick[0] = (16 - ang2) % 16;
            work->pick[1] = (work->pick[0] + 1) % 16;
            work->mode++;
            work->timer = 0;
            fn_1_46CC(work);
            break;
        case 6:
            work->timer++;
            if (work->timer == 1) {
                work->teamFunc[0] = fn_1_47F0;
            }
            if (work->timer == 5) {
                work->teamFunc[1] = fn_1_47F0;
            }
            if (work->timer >= 8) {
                fn_1_B384(work);
                work->fx[0].state++;
                work->fx[1].state++;
                work->fx[2].state++;
                work->fx[3].state++;
                work->timer = 0;
                work->mode++;
            }
            break;
        case 7:
            work->timer++;
            for (i = 0; i < 4; i++) {
                if (work->timer == sp8[i]) {
                    player = work->players[i];
                    player->state = 0;
                    player->func = fn_1_1ECC;
                }
            }
            if (work->timer >= 40) {
                work->timer = 0;
                work->mode++;
            }
            break;
        case 8:
            lbl_1_bss_0 = HuAudBGMPlay(0x3C);
            MgSeqModeNext();
            break;
    }
    fn_1_3A00(work);
    if (work->camFunc != 0 && work->camFunc(&work->cam) != 0) {
        work->camFunc = NULL;
    }
    if (work->teamFunc[0] != 0 && work->teamFunc[0](&work->team[0]) != 0) {
        HuAudFXPlay(0x787);
        work->camFunc = fn_1_43B4;
        work->cam.unk18 = 0;
        work->teamFunc[0] = NULL;
    }
    if (work->teamFunc[1] != 0 && work->teamFunc[1](&work->team[1]) != 0) {
        HuAudFXPlay(0x788);
        work->teamFunc[1] = NULL;
    }
}

void fn_1_8E4(s16 mode, s16 frameNo)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    if (work->camFunc != 0 && work->camFunc(&work->cam) != 0) {
        work->camFunc = NULL;
    }
    work->mode = 0;
    work->unk4D6E = 0;
}

void fn_1_954(s16 mode, s16 frameNo)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    work->playing = 1;
    if (work->winner >= 0) {
        work->poleFunc = fn_1_4C84;
        work->team[work->winner].pole->state = 0;
        work->playing = 0;
        MgSeqModeNext();
    }
}

void fn_1_9CC(s16 mode, s16 frameNo)
{
    M528Work *work;

    M528Player *p0;
    M528Player *p1;

    work = lbl_1_bss_298->data;
    work->playing = 0;
    if (work->unk4D6E == 0) {
        HuAudSStreamFadeOut(lbl_1_bss_0, 1000);
        work->unk4D6E++;
    }
    if (work->winner < 0) {
        MgSeqWinnerSet(-1, -1, -1, -1);
    } else {
        p0 = work->teamPlayers[work->winner][0];
        p1 = work->teamPlayers[work->winner][1];
        MgSeqWinnerSet(p0->charNo, p1->charNo, -1, -1);
        fn_1_4E80(work);
        work->teamFunc[work->winner ^ 1] = fn_1_495C;
        work->team[work->winner ^ 1].unk62 = 0;
    }
    if (work->poleFunc != 0 && work->poleFunc(work->team[work->winner].pole) != 0) {
        work->poleFunc = NULL;
    }
}

void fn_1_B10(s16 mode, s16 frameNo)
{
    void (*sp28[8])(M528Work *) = { fn_1_C314, fn_1_C3DC, fn_1_C530, fn_1_C728, fn_1_C8B4, fn_1_CA34, fn_1_CAEC, fn_1_CC40 };
    s32 sp8[8] = { 1, 1, 1, 1, 1, 0, 1, 0 };
    M528Work *work;
    s32 i;
    s32 team;
    M528Player *player;

    work = lbl_1_bss_298->data;
    switch (work->mode) {
        case 0:
            MgSeqModeChangeOff();
            if (work->winner >= 0) {
                work->camFunc = work->winner != 0 ? fn_1_4158 : fn_1_3EFC;
            }
            work->mode++;
        case 1:
            if (work->camFunc == NULL) {
                work->mode++;
            }
            break;
        case 2:
            for (i = 0; i < 4; i++) {
                player = work->players[i];
                if (player->func != fn_1_1F8C) {
                    break;
                }
            }
            if (i == 4) {
                work->mode++;
            }
            break;
        case 3:
            if (work->winner >= 0) {
                work->poleFunc = fn_1_4B04;
                work->team[work->winner].pole->state = 0;
                omVibrate(work->teamPlayers[work->winner][0]->gIdx, 12, 12, 0);
                omVibrate(work->teamPlayers[work->winner][1]->gIdx, 12, 12, 0);
            }
            work->mode++;
            break;
        case 4:
            if (work->winner >= 0) {
                sp28[work->team[work->winner].pole->kind](work);
                if (sp8[work->team[work->winner].pole->kind] != 0) {
                    HuAudFXPlay(0x78C);
                }
                if (work->team[work->winner].pole->kind == 7) {
                    HuAudFXPlay(0x78D);
                }
            }
            work->timer = 0;
            work->mode++;
            break;
        case 5:
            work->timer++;
            if (work->timer > 30) {
                MgSeqModeNext();
                work->mode = 0;
            }
            break;
    }
    if (work->camFunc != 0 && work->camFunc(&work->cam) != 0) {
        work->camFunc = NULL;
    }
    if (work->poleFunc != 0 && work->poleFunc(work->team[work->winner].pole) != 0) {
        work->poleFunc = NULL;
    }
    if (work->winner >= 0) {
        team = work->winner ^ 1;
        if (work->teamFunc[team] != 0) {
            if (work->teamFunc[team](&work->team[team]) != 0) {
                work->teamFunc[team] = NULL;
            }
        }
    }
}

void fn_1_ED0(s16 mode, s16 frameNo)
{
    M528Work *work;
    M528Player *player;
    s32 gIdx;
    s32 gIdx2;
    s32 i;

    work = lbl_1_bss_298->data;
    switch (work->mode) {
        case 1:
            break;
        case 0:
            if (work->winner < 0) {
                CharLoseVoicePlay(work->players[0]->charNo, work->players[1]->charNo, work->players[2]->charNo, work->players[3]->charNo);
                for (i = 0; i < 4; i++) {
                    player = work->players[i];
                    player->func = fn_1_25FC;
                    player->state = 0;
                }
            } else {
                for (i = 0; i < 2; i++) {
                    if (i == work->winner) {
                        player = work->teamPlayers[i][0];
                        player->func = fn_1_2680;
                        player->state = 0;
                        gIdx = player->gIdx;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[gIdx].mgCoinBonus = 10;
                        }
                        CharModelVoicePanSet(player->charNo, 0x40);
                        player = work->teamPlayers[i][1];
                        player->func = fn_1_2680;
                        player->state = 0;
                        gIdx2 = player->gIdx;
                        if (_CheckFlag(0x1000F) == 0) {
                            GwPlayer[gIdx2].mgCoinBonus = 10;
                        }
                        CharModelVoicePanSet(player->charNo, 0x40);
                    } else {
                        player = work->teamPlayers[i][0];
                        player->func = fn_1_25FC;
                        player->state = 0;
                        player = work->teamPlayers[i][1];
                        player->func = fn_1_25FC;
                        player->state = 0;
                    }
                }
            }
            work->mode++;
            break;
    }
    if (work->poleFunc != 0 && work->poleFunc(work->team[work->winner].pole) != 0) {
        work->poleFunc = NULL;
    }
    if (work->camFunc != 0 && work->camFunc(&work->cam) != 0) {
        work->camFunc = NULL;
    }
}

void fn_1_1118(s16 mode, s16 frameNo)
{
}

void fn_1_111C(s16 mode, s16 frameNo)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
}

void fn_1_113C(OMOBJ *obj)
{
    M528Player *player;
    M528Work *work;
    s32 slot;

    player = obj->data;
    work = lbl_1_bss_298->data;
    player->gIdx = obj->work[0];
    player->charNo = GwPlayerConf[player->gIdx].charNo;
    player->grp = GwPlayerConf[player->gIdx].grp;
    player->padNo = GwPlayerConf[player->gIdx].padNo;
    player->type = GwPlayerConf[player->gIdx].type;
    player->dif = GwPlayerConf[player->gIdx].dif;
    player->obj = obj;
    work->players[player->gIdx] = player;
    slot = work->teamPlayers[player->grp][0] != NULL;
    work->teamPlayers[player->grp][slot] = player;
    player->slot = &work->team[player->grp].slot[slot];
    obj->mdlId[0] = CharModelCreate(player->charNo, 2);
    for (slot = 0; slot < 8; slot++) {
        obj->mtnId[slot] = CharMotionCreate(player->charNo, lbl_1_data_28[player->charNo][slot]);
    }
    CharMotionSet(player->charNo, obj->mtnId[0]);
    CharModelAttrSet(player->charNo, 0x40000001);
    Hu3DModelLayerSet(obj->mdlId[0], 2);
    Hu3DModelShadowSet(obj->mdlId[0]);
    CharEffectLayerSet(3);
    CharMotionDataClose(player->charNo);
    player->func = fn_1_1DFC;
    player->state = 0;
    player->grounded = 0;
    player->ai.state = 0;
    obj->objFunc = fn_1_1368;
}

void fn_1_1368(OMOBJ *obj)
{
    M528Player *player;
    M528Work *work;

    player = obj->data;
    work = lbl_1_bss_298->data;
    if (player->func != 0) {
        player->func(player);
    }
}

void fn_1_13CC(void)
{
}

void fn_1_13D0(OMOBJ *obj)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    fn_1_51A8(work);
    fn_1_1918(&work->cam);
    fn_1_198C(&work->cam, 0);
    fn_1_1CAC(work);
    fn_1_38F8(work);
    fn_1_4F30(work);
    fn_1_6320(work);
    obj->objFunc = fn_1_1458;
}

void fn_1_1458(OMOBJ *obj)
{
    M528Work *work;
    s32 a;
    s32 b;

    work = lbl_1_bss_298->data;
    a = fn_1_2EC0(&work->team[0]);
    b = fn_1_2EC0(&work->team[1]);
    if (a != 0 && b != 0) {
        work->winner = frandmod(2);
    } else if (a != 0) {
        work->winner = 0;
    } else if (b != 0) {
        work->winner = 1;
    }
    fn_1_1A20(&work->cam);
    fn_1_3330(work);
    fn_1_B6D4(&work->fx[0]);
    fn_1_B6D4(&work->fx[1]);
    fn_1_B6D4(&work->fx[2]);
    fn_1_B6D4(&work->fx[3]);
    fn_1_50B0(work);
}

void fn_1_1534(void)
{
}

void fn_1_1538(M528Work *work)
{
    s32 i;

    work->playing = 0;
    work->winner = -1;
    fn_1_1874(work);
    fn_1_18E0(work);
    for (i = 0; i < 16; i++) {
        fn_1_36DC(&work->pole[i]);
    }
    work->teamPlayers[0][0] = 0;
    work->teamPlayers[0][1] = 0;
    work->teamPlayers[1][0] = 0;
    work->teamPlayers[1][1] = 0;
    work->camFunc = 0;
    work->teamFunc[0] = 0;
    work->teamFunc[1] = 0;
    work->poleFunc = 0;
}

void fn_1_15EC(M528Work *work)
{
    s16 light;

    light = Hu3DGLightCreate(0.0f, 1000.0f, 1000.0f, 0.0f, -1.0f, -0.5f, 0xFF, 0xFF, 0xFF);
    Hu3DGLightPosAimSet(light, 0.0f, 100.0f, 100.0f, 0.0f, 0.0f, 0.0f);
    Hu3DGLightInfinitytSet(light);
}

void fn_1_16C4(M528Work *work)
{
    Hu3DCameraCreate(lbl_1_rodata_10[0]);
    Hu3DCameraPerspectiveSet(lbl_1_rodata_10[0], 15.0f, 20.0f, 20000.0f, 1.2f);
    Hu3DCameraPosSet(lbl_1_rodata_10[0], 0.0f, 300.0f, 1000.0f, 0.0f, 1.0f, 0.0f, 0.0f, 150.0f, 0.0f);
}

void fn_1_17B0(M528Work *work)
{
    Vec up = { 0.0f, 1.0f, 0.0f };
    Vec pos = { 0.0f, 4000.0f, 1000.0f };
    Vec target = { 0.0f, 0.0f, 0.0f };

    Hu3DShadowCreate(15.0f, 20.0f, 20000.0f);
    Hu3DShadowTPLvlSet(0.3f);
    Hu3DShadowPosSet(&pos, &up, &target);
}

void fn_1_1874(M528Work *work)
{
    s32 i;

    for (i = 0; i < 0x36; i++) {
        work->mdl[i] = -1;
    }
    for (i = 0; i < 0x10; i++) {
        work->unk4D2E[i] = -1;
        work->unk4D4E[i] = -1;
    }
}

void fn_1_18E0(M528Work *work)
{
    s32 i;

    for (i = 0; i < 7; i++) {
        work->unk4D20[i] = -1;
    }
}

void fn_1_1918(M528Cam *cam)
{
    cam->rotX = 0.0f;
    cam->rotY = 0.0f;
    cam->dist = 1000.0f;
    cam->target.x = 0.0f;
    cam->target.y = 0.0f;
    cam->target.z = 0.0f;
    cam->unk18 = 0;
    cam->unk1A = 0;
}

void fn_1_198C(M528Cam *cam, s32 idx)
{
    cam->rotX = lbl_1_data_2BC[idx][3];
    cam->rotY = lbl_1_data_2BC[idx][4];
    cam->dist = lbl_1_data_2BC[idx][5];
    cam->target.x = lbl_1_data_2BC[idx][0];
    cam->target.y = lbl_1_data_2BC[idx][1];
    cam->target.z = lbl_1_data_2BC[idx][2];
}

void fn_1_1A20(M528Cam *cam)
{
    f32 x;
    f32 y;
    f32 z;

    if (cam->rotX > 360.0f) {
        cam->rotX -= 360.0f;
    }
    if (cam->rotX < 0.0f) {
        cam->rotX += 360.0f;
    }
    if (cam->rotY > 360.0f) {
        cam->rotY -= 360.0f;
    }
    if (cam->rotY < 0.0f) {
        cam->rotY += 360.0f;
    }
    x = cam->target.x + (cam->dist * cos(M_PI * cam->rotY / 180.0) * cos(M_PI * cam->rotX / 180.0));
    y = cam->target.y + (cam->dist * sin(M_PI * cam->rotY / 180.0));
    z = cam->target.z + (cam->dist * cos(M_PI * cam->rotY / 180.0) * sin(M_PI * cam->rotX / 180.0));
    Hu3DCameraPosSet(lbl_1_rodata_10[0], x, y, z, 0.0f, 1.0f, 0.0f, cam->target.x, cam->target.y, cam->target.z);
}

void fn_1_1CAC(M528Work *work)
{
    s16 pan[2][2] = { { 0x28, 0x38 }, { 0x48, 0x58 } };
    M528Player *player;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            player = work->teamPlayers[i][j];
            player->pos.x = player->slot->x;
            player->pos.y = 2501.0f;
            player->pos.z = 75.0f + player->slot->z;
            player->rot.x = 0.0f;
            player->rot.y = 0.0f;
            player->rot.z = 0.0f;
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            omSetRot(player->obj, player->rot.x, player->rot.y, player->rot.z);
            CharModelVoicePanSet(player->charNo, pan[i][j]);
        }
    }
}

s32 fn_1_1DFC(M528Player *player)
{
    f32 time;

    switch (player->state) {
        case 0:
            CharMotionSet(player->charNo, player->obj->mtnId[1]);
            CharModelAttrReset(player->charNo, 0x40000001);
            CharModelAttrSet(player->charNo, 0x40000002);
            player->state++;
            break;
        case 1:
            time = CharMotionMaxTimeGet(player->charNo);
            CharMotionTimeSet(player->charNo, time);
            CharModelAttrReset(player->charNo, 0x40000002);
            player->state++;
            break;
        case 2:
            break;
    }
    return 0;
}

s32 fn_1_1ECC(M528Player *player)
{
    switch (player->state) {
        case 0:
            player->pos.y = 1000.0f;
            player->baseY = 0.0f;
            player->peakY = 200.0f;
            player->timer = 0;
            player->state++;
        case 1:
            player->timer++;
            player->pos.y -= 2.4f * (f32)player->timer;
            break;
    }
    return 0;
}

s32 fn_1_1F8C(M528Player *player)
{
    s32 done;

    switch (player->state) {
        case 0:
            player->slot->active = 1.0f;
            player->grounded = 1;
            player->holdTimer = 0;
            player->state++;
        case 1:
            if (player->type != 0) {
                done = fn_1_27AC(player);
            } else {
                done = fn_1_2704(player);
            }
            if (done != 0) {
                CharMotionShiftSet(player->charNo, player->obj->mtnId[1], 0.0f, 3.0f, 0);
                player->state = 0;
                player->func = fn_1_2080;
            }
            break;
    }
    return 0;
}

s32 fn_1_2080(M528Player *player)
{
    f32 jump[2] = { 25.0f, 39.0f };
    s32 done;

    switch (player->state) {
        case 0:
            player->timer = 0;
            player->holdTimer = 0;
            player->jumpType = 0;
            player->state++;
        case 1:
            if (player->type != 0) {
                player->jumpType = fn_1_2E3C(player);
            } else {
                player->jumpType = fn_1_2D7C(player);
            }
            player->timer++;
            if (player->timer == 6) {
                player->timer = 0;
                player->state++;
            }
            break;
        case 2:
            player->grounded = 0;
            player->slot->active = 0.0f;
            player->peakY = player->pos.y;
            player->baseY = player->pos.y;
            player->power = 0.0f;
            player->state++;
        case 3:
            player->timer++;
            player->pos.y += jump[player->jumpType] - (2.4f * (f32)player->timer);
            if (player->pos.y > player->peakY) {
                player->peakY = player->pos.y;
            }
            if (player->type != 0) {
                done = fn_1_2A00(player);
            } else {
                done = fn_1_2758(player);
            }
            if (done != 0) {
                player->peakY = player->pos.y;
                CharMotionShiftSet(player->charNo, player->obj->mtnId[3], 0.0f, 3.0f, 0);
                player->state = 0;
                player->func = fn_1_237C;
            }
            break;
    }
    return 0;
}

s32 fn_1_22B4(M528Player *player)
{
    switch (player->state) {
        case 0:
            player->timer = 0;
            player->state++;
        case 1:
            player->timer++;
            if (player->timer == 9) {
                CharMotionShiftSet(player->charNo, player->obj->mtnId[0], 0.0f, 3.0f, 0x40000001);
            }
            if (player->timer >= 12) {
                player->state = 0;
                player->func = fn_1_1F8C;
            }
            break;
    }
    return 0;
}

s32 fn_1_237C(M528Player *player)
{
    switch (player->state) {
        case 0:
            player->timer = 0;
            player->state++;
        case 1:
            player->timer++;
            if (player->timer >= 3) {
                player->timer = 0;
                player->state++;
            }
            break;
        case 2:
            if (CharMotionEndCheck(player->charNo) != 0) {
                player->state++;
            }
            break;
        case 3:
            player->timer++;
            player->pos.y -= 6.3f * (f32)player->timer;
            break;
    }
    return 0;
}

s32 fn_1_2488(M528Player *player)
{
    switch (player->state) {
        case 0:
            player->timer = 0;
            player->state++;
        case 1:
            player->timer++;
            if (player->timer >= 3) {
                player->state++;
            }
            break;
        case 2:
            if (CharMotionEndCheck(player->charNo) != 0) {
                CharMotionSet(player->charNo, player->obj->mtnId[5]);
                CharMotionSpeedSet(player->charNo, 1.5f);
                player->state = 0;
                player->func = fn_1_2564;
            }
            break;
    }
    return 0;
}

s32 fn_1_2564(M528Player *player)
{
    switch (player->state) {
        case 0:
            if (CharMotionEndCheck(player->charNo) != 0) {
                CharMotionSet(player->charNo, player->obj->mtnId[0]);
                CharMotionSpeedSet(player->charNo, 1.0f);
                CharModelAttrSet(player->charNo, 0x40000001);
                player->state = 0;
                player->func = fn_1_1F8C;
            }
            break;
    }
    return 0;
}

s32 fn_1_25FC(M528Player *player)
{
    switch (player->state) {
        case 1:
            break;
        case 0:
            CharMotionShiftSet(player->charNo, player->obj->mtnId[7], 0.0f, 3.0f, 0);
            player->state++;
            break;
    }
    return 0;
}

s32 fn_1_2680(M528Player *player)
{
    switch (player->state) {
        case 1:
            break;
        case 0:
            CharMotionShiftSet(player->charNo, player->obj->mtnId[6], 0.0f, 3.0f, 0);
            player->state++;
            break;
    }
    return 0;
}

s32 fn_1_2704(M528Player *player)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    return HuPadBtnDown[player->padNo] & 0x100;
}

s32 fn_1_2758(M528Player *player)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    return HuPadBtnDown[player->padNo] & 0x140;
}

// NONMATCHING: register allocation of the three int flags only
s32 fn_1_27AC(M528Player *player)
{
    s32 done = 0;
    s32 table1[2][4] = { { 50, 80, 95, 99 }, { 25, 15, 10, 5 } };
    s32 table2[2][4] = { { 10, 5, 0, 0 }, { 10, 5, 0, 0 } };
    M528Work *work;
    M528Ai *ai;
    s32 partnerAny;
    s32 idx;
    s32 partnerJump;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    ai = &player->ai;
    switch (ai->state) {
        case 0:
            partnerAny = 1;
            partnerJump = 1;
            if (player->partner->func != fn_1_1F8C && player->partner->func != fn_1_22B4) {
                partnerJump = 0;
            }
            if (partnerJump == 0 && player->partner->func != fn_1_2488) {
                partnerAny = 0;
            }
            idx = partnerAny;
            if ((s32)frandmod(100) < table1[idx][player->dif]) {
                ai->timer = 0;
                if (partnerAny != 0) {
                    ai->wait = frandmod(18) + 9;
                } else {
                    ai->wait = frandmod(8) + 4;
                }
                ai->state++;
            } else {
                ai->timer = table2[idx][player->dif] <= (s32)frandmod(100);
                done = 1;
            }
            break;
        case 1:
            ai->timer++;
            if (ai->timer > ai->wait) {
                ai->timer = 0;
                ai->state = 0;
            }
            break;
    }
    return done;
}

// NONMATCHING: register allocation of the three int flags only
s32 fn_1_2A00(M528Player *player)
{
    s32 done = 0;
    s32 table1[2][4] = { { 30, 60, 55, 50 }, { 30, 60, 55, 50 } };
    s32 table2[2][4] = { { 80, 85, 90, 95 }, { 80, 85, 90, 95 } };
    M528Work *work;
    M528Ai *ai;
    s32 partnerAny;
    s32 idx;
    s32 partnerJump;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    ai = &player->ai;
    switch (ai->state) {
        case 0:
            partnerAny = 1;
            partnerJump = 1;
            if (player->partner->func != fn_1_1F8C && player->partner->func != fn_1_22B4) {
                partnerJump = 0;
            }
            if (partnerJump == 0 && player->partner->func != fn_1_2488) {
                partnerAny = 0;
            }
            idx = partnerAny;
            if (player->jumpType != 0) {
                if ((s32)frandmod(100) < table2[idx][player->dif]) {
                    ai->wait = fn_1_2C40(player->jumpType, player->dif);
                } else {
                    ai->wait = 0;
                }
            } else if ((s32)frandmod(100) < table1[idx][player->dif]) {
                ai->wait = fn_1_2C40(player->jumpType, player->dif);
            } else {
                ai->wait = 0;
            }
            ai->state++;
        case 1:
            ai->timer++;
            if (ai->timer == ai->wait) {
                ai->timer = 0;
                done = 1;
            }
            break;
    }
    return done;
}

s16 fn_1_2C40(s16 type, s32 dif)
{
    s16 ret;

    ret = 0;
    if (dif != 0) {
        switch (type) {
            case 0:
                ret = frandmod(9) + 13;
                break;
            case 1:
                ret = frandmod(8) + 11;
                break;
            case 2:
                ret = frandmod(7) + 9;
                break;
            case 3:
                ret = frandmod(6) + 7;
                break;
        }
    } else {
        switch (type) {
            case 0:
                ret = frandmod(5) + 5;
                break;
            case 1:
                ret = frandmod(4) + 7;
                break;
            case 2:
                ret = frandmod(3) + 9;
                break;
            case 3:
                ret = frandmod(2) + 11;
                break;
        }
    }
    return ret;
}

s16 fn_1_2D7C(M528Player *player)
{
    M528Work *work;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    if ((HuPadBtnDown[player->padNo] & 0x100) != 0) {
        player->holdTimer = 0;
    } else if ((HuPadBtn[player->padNo] & 0x100) != 0) {
        player->holdTimer++;
    }
    return player->holdTimer > 5;
}

s16 fn_1_2E3C(M528Player *player)
{
    M528Work *work;
    M528Ai *ai;

    work = lbl_1_bss_298->data;
    if (work->playing == 0) {
        return 0;
    }
    ai = &player->ai;
    if (ai->timer != 0) {
        player->holdTimer++;
    }
    return player->holdTimer > 5;
}

s32 fn_1_2EC0(M528Team *team)
{
    s32 result;
    M528Work *work;
    M528Slot *slot0;
    M528Slot *slot1;
    f32 spd;
    f32 cs;
    f32 sn;
    f32 dx;
    f32 dz;
    f32 extra;

    result = 0;
    work = lbl_1_bss_298->data;
    slot0 = &team->slot[0];
    slot1 = &team->slot[1];
    dx = slot0->power - slot1->power;
    dz = slot0->active - slot1->active;
    if (dz == 0.0f) {
        extra = 5.0f * (-team->angle / 25.0f);
    } else {
        extra = 0.0f;
    }
    fn_1_32D0(slot0);
    fn_1_32D0(slot1);
    team->angle += extra + ((6.4f * dx) + (0.5f * dz));
    if ((s32)(slot0->hit - slot1->hit) == 0) {
        spd = 0.0f;
    } else {
        spd = fabsf(slot0->power - slot1->power);
        if (spd > 1.0f) {
            spd = 1.0f;
        }
        if (slot0->flag != 0 || slot1->flag != 0) {
            HuAudFXPlay(team->sfx);
        }
    }
    slot0->flag = 0;
    slot1->flag = 0;
    if (team->angle > 25.0f) {
        spd = 0.0f;
        team->angle = 25.0f;
    }
    if (team->angle < -25.0f) {
        spd = 0.0f;
        team->angle = -25.0f;
    }
    if (work->playing != 0) {
        result = fn_1_3750(team->pole, spd);
    }
    team->rot += 6.0f * spd;
    if (team->rot > 360.0f) {
        team->rot -= 360.0f;
    }
    cs = 150.0 * cos(M_PI * team->angle / 180.0);
    sn = 150.0 * sin(M_PI * team->angle / 180.0);
    Hu3DModelRotSet(team->mdl, 0.0f, 0.0f, team->angle);
    slot0->x = team->cx - cs;
    slot0->y = team->cy - sn;
    slot1->x = team->cx + cs;
    slot1->y = team->cy + sn;
    Hu3DModelPosSet(slot0->mdl, slot0->x, slot0->y, slot0->z);
    Hu3DModelPosSet(slot1->mdl, slot1->x, slot1->y, slot1->z);
    Hu3DModelRotSet(team->mdl40, 0.0f, 0.0f, team->rot);
    return result;
}

void fn_1_32D0(M528Slot *slot)
{
    if (slot->hit != 0) {
        slot->hit--;
        return;
    }
    slot->power *= 0.95f;
    if (slot->power < 0.01f) {
        slot->power = 0.0f;
    }
}

void fn_1_3330(M528Work *work)
{
    f32 unused[2] = { 1.0f, -1.0f };
    M528Player *player;
    f32 pwA;
    f32 pwB;
    s32 hitA;
    s32 hitB;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            player = work->teamPlayers[i][j];
            if (player->grounded != 0) {
                player->pos.x = player->slot->x;
                player->pos.y = player->slot->y;
            } else if (player->pos.y <= player->slot->y) {
                player->power = (player->peakY - player->baseY) / 500.0f;
                player->pos.y = player->slot->y;
                if (player->func == fn_1_2080) {
                    CharMotionSet(player->charNo, player->obj->mtnId[2]);
                    player->state = 0;
                    player->grounded = 1;
                    player->slot->active = 1.0f;
                    if (player->jumpType != 0) {
                        hitA = 6;
                    } else {
                        hitA = 3;
                    }
                    player->slot->hit = hitA;
                    if (player->power > 1.0f) {
                        pwA = 1.0f;
                    } else {
                        pwA = player->power;
                    }
                    player->slot->power = pwA;
                    player->func = fn_1_22B4;
                    player->slot->flag = 1;
                } else if (player->func == fn_1_237C) {
                    omVibrate(player->gIdx, 12, 6, 6);
                    CharMotionShiftSet(player->charNo, player->obj->mtnId[4], 0.0f, 3.0f, 0);
                    CharMotionSpeedSet(player->charNo, 1.5f);
                    player->state = 0;
                    player->power *= 2.0f;
                    player->grounded = 1;
                    player->slot->active = 1.0f;
                    if (player->jumpType != 0) {
                        hitB = 9;
                    } else {
                        hitB = 6;
                    }
                    player->slot->hit = hitB;
                    if (player->power > 1.0f) {
                        pwB = 1.0f;
                    } else {
                        pwB = player->power;
                    }
                    player->slot->power = pwB;
                    player->func = fn_1_2488;
                    player->slot->flag = 1;
                } else if (player->func == fn_1_1ECC) {
                    omVibrate(player->gIdx, 12, 6, 6);
                    CharMotionSet(player->charNo, player->obj->mtnId[2]);
                    player->state = 0;
                    player->grounded = 1;
                    player->slot->active = 1.0f;
                    player->slot->hit = 6;
                    player->slot->power = player->power;
                    player->func = fn_1_22B4;
                    player->slot->flag = 1;
                }
            }
            omSetTra(player->obj, player->pos.x, player->pos.y, player->pos.z);
            Hu3DModelPosSet(player->obj->mdlId[0], player->pos.x, player->pos.y, player->pos.z);
        }
    }
}

void fn_1_36DC(M528Pole *pole)
{
    pole->pos.x = 0.0f;
    pole->pos.y = 0.0f;
    pole->pos.z = 0.0f;
    pole->prog = 0.0f;
    pole->baseAng = 0.0f;
    pole->state = 0;
    pole->mdl[0] = -1;
    pole->mdl[1] = -1;
    pole->mdl[2] = -1;
}

s32 fn_1_3750(M528Pole *pole, f32 speed)
{
    s32 done;
    M528Work *work;
    f32 ang;

    done = 0;
    work = lbl_1_bss_298->data;
    pole->prog += (1.8f * speed) / 360.0f;
    if (pole->prog >= 1.0f) {
        pole->prog = 1.0f;
        done = 1;
    }
    ang = work->angle + (pole->baseAng - (360.0f * pole->prog));
    Hu3DModelRotSet(pole->mdl[0], 0.0f, ang, 0.0f);
    Hu3DModelRotSet(pole->mdl[1], 0.0f, ang, 0.0f);
    Hu3DModelRotSet(pole->mdl[2], 0.0f, ang, 0.0f);
    Hu3DMotionShapeTimeSet(pole->mdl[1], 1198.0f * pole->prog);
    Hu3DMotionShapeTimeSet(pole->mdl[2], 1198.0f * pole->prog);
    Hu3DMotionTimeSet(pole->mdl[2], 1198.0f * pole->prog);
    return done;
}

void fn_1_38F8(M528Work *work)
{
    s32 i;

    work->teamPlayers[0][0]->partner = work->teamPlayers[0][1];
    work->teamPlayers[0][1]->partner = work->teamPlayers[0][0];
    work->teamPlayers[1][0]->partner = work->teamPlayers[1][1];
    work->teamPlayers[1][1]->partner = work->teamPlayers[1][0];
    i = frandmod(2);
    work->teamPlayers[0][i]->ai.timer = 0;
    work->teamPlayers[0][i]->ai.wait = frandmod(15) + 30;
    work->teamPlayers[0][i]->ai.state = 1;
    i = frandmod(2);
    work->teamPlayers[1][i]->ai.timer = 0;
    work->teamPlayers[1][i]->ai.wait = frandmod(15) + 30;
    work->teamPlayers[1][i]->ai.state = 1;
}

void fn_1_3A00(M528Work *work)
{
    s16 m;
    M528Pole *pole;
    f32 ang;
    s32 i;

    for (i = 0; i < 16; i++) {
        pole = &work->pole[i];
        ang = work->angle + pole->baseAng;
        work->pole[i].pos.x = 1480.0 * sin(M_PI * ang / 180.0);
        work->pole[i].pos.y = -620.0f;
        work->pole[i].pos.z = (1480.0 * cos(M_PI * ang / 180.0)) - 1680.0;
        m = pole->mdl[0];
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, ang, 0.0f);
        m = pole->mdl[1];
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, ang, 0.0f);
        m = pole->mdl[2];
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, ang, 0.0f);
    }
    m = work->mdl[4];
    Hu3DModelRotSet(m, 0.0f, work->angle, 0.0f);
    m = work->mdl[5];
    Hu3DModelRotSet(m, 0.0f, work->angle, 0.0f);
    m = work->mdl[7];
    Hu3DModelRotSet(m, 0.0f, work->angle, 0.0f);
}

s32 fn_1_3CA0(M528Cam *cam)
{
    f32 t;
    f32 inv;
    f32 r;
    s32 done;

    done = 0;
    switch (cam->unk18) {
        case 0:
            cam->unk1A = 0;
            cam->unk18++;
        case 1:
            cam->unk1A++;
            if (cam->unk1A >= 100) {
                cam->unk18 = 0;
                done = 1;
            }
            r = (f32)cam->unk1A / 100.0f;
            t = 1.0 - (0.5 + (0.5 * cos(M_PI * (180.0f * r) / 180.0)));
            inv = 1.0f - t;
            cam->rotX = (lbl_1_data_2BC[0][3] * inv) + (lbl_1_data_2BC[1][3] * t);
            cam->rotY = (lbl_1_data_2BC[0][4] * inv) + (lbl_1_data_2BC[1][4] * t);
            cam->dist = (lbl_1_data_2BC[0][5] * inv) + (lbl_1_data_2BC[1][5] * t);
            cam->target.x = (lbl_1_data_2BC[0][0] * inv) + (lbl_1_data_2BC[1][0] * t);
            cam->target.y = (lbl_1_data_2BC[0][1] * inv) + (lbl_1_data_2BC[1][1] * t);
            cam->target.z = (lbl_1_data_2BC[0][2] * inv) + (lbl_1_data_2BC[1][2] * t);
            break;
    }
    return done;
}

s32 fn_1_3EFC(M528Cam *cam)
{
    f32 t;
    f32 inv;
    f32 r;
    s32 done;

    done = 0;
    switch (cam->unk18) {
        case 0:
            cam->unk1A = 0;
            cam->unk18++;
        case 1:
            cam->unk1A++;
            if (cam->unk1A >= 90) {
                cam->unk18 = 0;
                done = 1;
            }
            r = (f32)cam->unk1A / 90.0f;
            t = 1.0 - (0.5 + (0.5 * cos(M_PI * (180.0f * r) / 180.0)));
            inv = 1.0f - t;
            cam->rotX = (lbl_1_data_2BC[1][3] * inv) + (lbl_1_data_2BC[2][3] * t);
            cam->rotY = (lbl_1_data_2BC[1][4] * inv) + (lbl_1_data_2BC[2][4] * t);
            cam->dist = (lbl_1_data_2BC[1][5] * inv) + (lbl_1_data_2BC[2][5] * t);
            cam->target.x = (lbl_1_data_2BC[1][0] * inv) + (lbl_1_data_2BC[2][0] * t);
            cam->target.y = (lbl_1_data_2BC[1][1] * inv) + (lbl_1_data_2BC[2][1] * t);
            cam->target.z = (lbl_1_data_2BC[1][2] * inv) + (lbl_1_data_2BC[2][2] * t);
            break;
    }
    return done;
}

s32 fn_1_4158(M528Cam *cam)
{
    f32 t;
    f32 inv;
    f32 r;
    s32 done;

    done = 0;
    switch (cam->unk18) {
        case 0:
            cam->unk1A = 0;
            cam->unk18++;
        case 1:
            cam->unk1A++;
            if (cam->unk1A >= 90) {
                cam->unk18 = 0;
                done = 1;
            }
            r = (f32)cam->unk1A / 90.0f;
            t = 1.0 - (0.5 + (0.5 * cos(M_PI * (180.0f * r) / 180.0)));
            inv = 1.0f - t;
            cam->rotX = (lbl_1_data_2BC[1][3] * inv) + (lbl_1_data_2BC[3][3] * t);
            cam->rotY = (lbl_1_data_2BC[1][4] * inv) + (lbl_1_data_2BC[3][4] * t);
            cam->dist = (lbl_1_data_2BC[1][5] * inv) + (lbl_1_data_2BC[3][5] * t);
            cam->target.x = (lbl_1_data_2BC[1][0] * inv) + (lbl_1_data_2BC[3][0] * t);
            cam->target.y = (lbl_1_data_2BC[1][1] * inv) + (lbl_1_data_2BC[3][1] * t);
            cam->target.z = (lbl_1_data_2BC[1][2] * inv) + (lbl_1_data_2BC[3][2] * t);
            break;
    }
    return done;
}

s32 fn_1_43B4(M528Cam *cam)
{
    f32 t;
    s32 done;
    s32 ang;

    done = 0;
    switch (cam->unk18) {
        case 0:
            cam->unk1A = 0;
            cam->unk18++;
        case 1:
            cam->unk1A++;
            if (cam->unk1A >= 30) {
                cam->unk18 = 0;
                done = 1;
            }
            t = (f32)cam->unk1A / 30.0f;
            ang = cam->unk1A * 36 % 360;
            cam->target.y = lbl_1_data_2BC[1][1] + ((15.0f * (1.0f - t)) * sin(M_PI * ang / 180.0));
            break;
    }
    return done;
}

s32 fn_1_4540(M528Cam *cam)
{
    f32 t;
    s32 done;
    s32 ang;

    done = 0;
    switch (cam->unk18) {
        case 0:
            cam->unk1A = 0;
            cam->unk18++;
        case 1:
            cam->unk1A++;
            if (cam->unk1A >= 30) {
                cam->unk18 = 0;
                done = 1;
            }
            t = (f32)cam->unk1A / 30.0f;
            ang = cam->unk1A * 36 % 360;
            cam->target.y = lbl_1_data_2BC[1][1] + ((30.0f * (1.0f - t)) * sin(M_PI * ang / 180.0));
            break;
    }
    return done;
}

void fn_1_46CC(M528Work *work)
{
    s32 ab[2];
    s32 i;
    s16 m;

    for (i = 0; i < 2; i++) {
        work->team[i].pole = &work->pole[work->pick[i]];
    }
    ab[0] = (work->pick[0] + 15) % 16;
    ab[1] = (work->pick[1] + 1) % 16;
    for (i = 0; i < 16; i++) {
        if (i != work->pick[0] && i != work->pick[1] && i != ab[0] && i != ab[1]) {
            m = work->pole[i].mdl[1];
            Hu3DModelAttrSet(m, 1);
            m = work->pole[i].mdl[2];
            Hu3DModelAttrSet(m, 1);
        }
    }
}

s32 fn_1_47F0(M528Team *team)
{
    s16 m;
    s32 done;

    done = 0;
    switch (team->unk62) {
        case 0:
            team->cy = 1000.0f;
            team->unk64 = 0;
            team->unk62++;
        case 1:
            team->unk64++;
            team->cy -= 2.4f * (f32)team->unk64;
            if (team->cy < 0.0f) {
                team->cy = 0.0f;
                done = 1;
            }
            team->slot[0].y = team->cy;
            team->slot[1].y = team->cy;
            m = team->mdl;
            Hu3DModelPosSet(m, team->cx, team->cy, team->cz);
            m = team->slot[0].mdl;
            Hu3DModelPosSet(m, team->slot[0].x, team->slot[0].y, team->slot[0].z);
            m = team->slot[1].mdl;
            Hu3DModelPosSet(m, team->slot[1].x, team->slot[1].y, team->slot[1].z);
            m = team->mdl40;
            Hu3DModelPosSet(m, team->cx, team->cy, team->cz);
            break;
    }
    return done;
}

s32 fn_1_495C(M528Team *team)
{
    s16 m;
    s32 done = 0;
    s16 pan[2] = { 0x30, 0x50 };
    M528Work *work;

    work = lbl_1_bss_298->data;
    switch (team->unk62) {
        case 0:
            HuAudFXPlayPan(0x78F, pan[work->winner ^ 1]);
            team->unk64 = 0;
            team->unk62++;
        case 1:
            team->unk64++;
            team->cy += 20.0f - (2.4f * (f32)team->unk64);
            if (team->cy < -1000.0f) {
                done = 1;
            }
            team->slot[0].y = team->cy;
            team->slot[1].y = team->cy;
            m = team->mdl;
            Hu3DModelPosSet(m, team->cx, team->cy, team->cz);
            m = team->slot[0].mdl;
            Hu3DModelPosSet(m, team->slot[0].x, team->slot[0].y, team->slot[0].z);
            m = team->slot[1].mdl;
            Hu3DModelPosSet(m, team->slot[1].x, team->slot[1].y, team->slot[1].z);
            m = team->mdl40;
            Hu3DModelPosSet(m, team->cx, team->cy, team->cz);
            break;
    }
    return done;
}

s32 fn_1_4B04(M528Pole *pole)
{
    s16 m;
    s32 done = 0;
    f32 vx[2] = { -7.0f, 7.0f };
    M528Work *work;

    work = lbl_1_bss_298->data;
    switch (pole->state) {
        case 0:
            pole->pos2 = pole->pos;
            pole->timer = 0;
            pole->state++;
            HuAudFXPlay(0x78B);
        case 1:
            pole->timer++;
            if (pole->timer >= 120) {
                done = 1;
            }
            pole->pos2.y += 100.0 - (2.4 * pole->timer);
            pole->pos2.x += vx[work->winner];
            pole->pos.z += 1.0f;
            m = pole->mdl[1];
            Hu3DModelPosSet(m, pole->pos2.x, pole->pos2.y, pole->pos2.z);
            break;
    }
    return done;
}

// NONMATCHING: original has a dead load of pole->timer after case 1's compare
s32 fn_1_4C84(M528Pole *pole)
{
    s16 m;
    s32 done = 0;
    M528Work *work;

    work = lbl_1_bss_298->data;
    switch (pole->state) {
        case 0:
            pole->timer = 0;
            pole->state++;
        case 1:
            pole->timer++;
            if (pole->timer == 3) {
                // NONMATCHING: the original has a dead `lha` of timer here (no effect on behaviour)
                pole->state++;
            }
            break;
        case 2:
            pole->pos.y -= 5.0f;
            pole->timer++;
            if (pole->timer == 18) {
                pole->pos2 = pole->pos;
                pole->timer = 0;
                pole->state++;
            }
            m = pole->mdl[1];
            Hu3DModelPosSet(m, pole->pos.x, pole->pos.y, pole->pos.z);
            break;
        case 3:
            pole->timer++;
            if (pole->timer >= 5) {
                pole->timer = 0;
            }
            pole->pos2.y += 2.0 * sin(M_PI * ((360.0f * (f32)pole->timer) / 5.0f) / 180.0);
            m = pole->mdl[1];
            Hu3DModelPosSet(m, pole->pos2.x, pole->pos2.y, pole->pos2.z);
            break;
    }
    return done;
}

void fn_1_4E80(M528Work *work)
{
    s32 idx;
    s16 m;

    if (work->winner != 0) {
        idx = (work->pick[1] + 5) % 16;
    } else {
        idx = (work->pick[0] + 11) % 16;
    }
    m = work->pole[idx].mdl[1];
    Hu3DModelAttrReset(m, 1);
    m = work->pole[idx].mdl[2];
    Hu3DModelAttrReset(m, 1);
}

void fn_1_4F30(M528Work *work)
{
    s32 i;

    for (i = 0; i < 0xFF; i++) {
        work->nodes[i].prev = 0;
        work->nodes[i].next = &work->nodes[i + 1];
        work->nodes[i].func = 0;
        work->nodes[i].data = 0;
    }
    work->nodes[i].prev = 0;
    work->nodes[i].next = 0;
    work->nodes[i].func = 0;
    work->nodes[i].data = 0;
    work->used = 0;
    work->free = &work->nodes[0];
}

M528Node *fn_1_4FF4(M528Work *work, s32 (*func)(M528Node *), void *data)
{
    M528Node *node;

    node = work->free;
    if (node != 0) {
        work->free = node->next;
        node->func = func;
        node->data = data;
        node->next = work->used;
        if (node->next != 0) {
            node->next->prev = node;
        }
        work->used = node;
    }
    return node;
}

void fn_1_5048(M528Work *work, M528Node *node)
{
    if (node != 0) {
        if (node->prev != 0) {
            node->prev->next = node->next;
        } else {
            work->used = node->next;
        }
        if (node->next != 0) {
            node->next->prev = node->prev;
        }
        node->prev = 0;
        node->next = work->free;
        node->func = 0;
        work->free = node;
        node = 0;
    }
}

void fn_1_50B0(M528Work *work)
{
    M528Node *node;
    M528Node *next;

    node = work->used;
    while (node != 0) {
        next = node->next;
        if (node->func != 0 && node->func(node) != 0) {
            fn_1_5048(work, node);
        }
        node = next;
    }
}

void fn_1_5194(void *arg0)
{
    ((M528Fx *)arg0)->state = 0;
    ((M528Fx *)arg0)->mdl = -1;
}

void fn_1_51A8(M528Work *work)
{
    s16 m;
    s32 i;
    s32 j;

    if (work->mdl[4] < 0) {
        m = work->mdl[4] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[4], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[4]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000002);
    Hu3DModelLayerSet(m, 0);
    Hu3DModelPosSet(m, 0.0f, -600.0f, -1680.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(m, 1);
    if (work->mdl[8] < 0) {
        m = work->mdl[8] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[8], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[8]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000001);
    Hu3DModelLayerSet(m, 0);
    Hu3DModelPosSet(m, 0.0f, -600.0f, -1680.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(m, 1);
    if (work->mdl[5] < 0) {
        m = work->mdl[5] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[5], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[5]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000002);
    Hu3DModelLayerSet(m, 0);
    Hu3DModelPosSet(m, 0.0f, -600.0f, -1680.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(m, 1);
    if (work->mdl[6] < 0) {
        m = work->mdl[6] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[6], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[6]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000002);
    Hu3DModelLayerSet(m, 0);
    Hu3DModelPosSet(m, 0.0f, -600.0f, -1680.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(m, 1);
    if (work->mdl[7] < 0) {
        m = work->mdl[7] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[7], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[7]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000002);
    Hu3DModelLayerSet(m, 0);
    Hu3DModelPosSet(m, 0.0f, -600.0f, -1680.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelAttrReset(m, 1);
    Hu3DReflectMapSet(HuDataSelHeapReadNum(0x56003D, 0x10000000, HEAP_MODEL));
    fn_1_5BF8(work);
    for (i = 0; i < 2; i++) {
        if (work->mdl[0] < 0) {
            m = work->mdl[0] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[0]);
        }
        work->team[i].mdl = m;
        work->team[i].angle = 0.0f;
        work->team[i].unk5C = 0.0f;
        work->team[i].cx = (600.0f * (f32)i) - 300.0f;
        work->team[i].cy = 2500.0f;
        work->team[i].cz = 0.0f;
        work->team[i].unk62 = 0;
        if (i == 0) {
            work->team[i].sfx = 0x789;
        } else {
            work->team[i].sfx = 0x78A;
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, work->team[i].cx, work->team[i].cy, work->team[i].cz);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(m, 1);
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (work->mdl[i + 1] < 0) {
                m = work->mdl[i + 1] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 1], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->mdl[i + 1]);
            }
            work->team[i].slot[j].mdl = m;
            work->team[i].slot[j].x = (work->team[i].cx + (300.0f * (f32)j)) - 150.0f;
            work->team[i].slot[j].y = work->team[i].cy;
            work->team[i].slot[j].z = work->team[i].cz;
            work->team[i].slot[j].active = 0.0f;
            work->team[i].slot[j].power = 0.0f;
            work->team[i].slot[j].team = &work->team[i];
            work->team[i].slot[j].flag = 0;
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            Hu3DModelPosSet(m, work->team[i].slot[j].x, work->team[i].slot[j].y, work->team[i].slot[j].z);
            Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
            Hu3DModelAttrReset(m, 1);
            Hu3DModelShadowMapSet(m);
        }
    }
    for (i = 0; i < 2; i++) {
        if (work->mdl[3] < 0) {
            m = work->mdl[3] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[3], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[3]);
        }
        work->team[i].mdl40 = m;
        work->team[i].rot = 0.0f;
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, work->team[i].cx, work->team[i].cy, work->team[i].cz);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelAttrReset(m, 1);
    }
    fn_1_6410(work);
    fn_1_654C(work);
    fn_1_6688(work);
    fn_1_67C4(work);
    fn_1_6900(work);
    fn_1_6A3C(work);
    fn_1_6B78(work);
    fn_1_6CB4(work);
    fn_1_B528(&work->fx[0], 0);
    fn_1_B528(&work->fx[1], 0x96);
    fn_1_B528(&work->fx[2], 0x14A);
    fn_1_B528(&work->fx[3], 0x384);
}

void fn_1_5BF8(M528Work *work)
{
    s32 weight[8] = { 20, 20, 15, 15, 10, 10, 7, 3 };
    f32 ang;
    s16 m;
    s16 mot;
    s32 i;
    s32 sum;
    s32 k;
    u32 r;

    for (i = 0; i < 16; i++) {
        r = frandmod(100);
        sum = 0;
        k = 0;
        while (k < 8) {
            if ((s32)r >= sum + weight[k]) {
                sum += weight[k];
                k++;
            } else {
                break;
            }
        }
        if (work->mdl[k + 0xD] < 0) {
            m = work->mdl[k + 0xD] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[k + 0xD], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[k + 0xD]);
        }
        work->pole[i].mdl[0] = m;
        ang = (22.5f * (f32)i) - 11.25f;
        work->pole[i].pos.x = 1480.0 * sin(M_PI * ang / 180.0);
        work->pole[i].pos.y = -620.0f;
        work->pole[i].pos.z = (1480.0 * cos(M_PI * ang / 180.0)) - 1680.0;
        work->pole[i].baseAng = ang;
        work->pole[i].kind = k;
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 1);
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, work->pole[i].baseAng, 0.0f);
        Hu3DModelAttrReset(m, 1);
        if (k == 7) {
            if (work->unk4D2E[i] < 0) {
                m = work->unk4D2E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[11], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->unk4D2E[i]);
            }
            if (work->unk4D20[2] < 0) {
                mot = work->unk4D20[2] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[2], 0x10000000, HEAP_MODEL));
            } else {
                mot = work->unk4D20[2];
            }
            Hu3DMotionSet(m, mot);
        } else {
            if (work->unk4D2E[i] < 0) {
                m = work->unk4D2E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[9], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->unk4D2E[i]);
            }
            if (work->unk4D20[0] < 0) {
                mot = work->unk4D20[0] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[0], 0x10000000, HEAP_MODEL));
            } else {
                mot = work->unk4D20[0];
            }
            Hu3DMotionSet(m, mot);
        }
        work->pole[i].mdl[1] = m;
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelAttrSet(m, 0x40000080);
        Hu3DModelLayerSet(m, 1);
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, work->pole[i].baseAng, 0.0f);
        Hu3DMotionSet(m, mot);
        Hu3DMotionShapeSet(m, mot);
        Hu3DModelAttrReset(m, 1);
        if (k == 7) {
            if (work->unk4D4E[i] < 0) {
                m = work->unk4D4E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[12], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->unk4D4E[i]);
            }
            if (work->unk4D20[3] < 0) {
                mot = work->unk4D20[3] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[3], 0x10000000, HEAP_MODEL));
            } else {
                mot = work->unk4D20[3];
            }
            Hu3DMotionSet(m, mot);
        } else {
            if (work->unk4D4E[i] < 0) {
                m = work->unk4D4E[i] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[10], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->unk4D4E[i]);
            }
            if (work->unk4D20[1] < 0) {
                mot = work->unk4D20[1] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[1], 0x10000000, HEAP_MODEL));
            } else {
                mot = work->unk4D20[1];
            }
            Hu3DMotionSet(m, mot);
        }
        work->pole[i].mdl[2] = m;
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelAttrSet(m, 0x40000080);
        Hu3DModelLayerSet(m, 1);
        Hu3DModelPosSet(m, work->pole[i].pos.x, work->pole[i].pos.y, work->pole[i].pos.z);
        Hu3DModelRotSet(m, 0.0f, work->pole[i].baseAng, 0.0f);
        Hu3DMotionSet(m, mot);
        Hu3DMotionShapeSet(m, mot);
        Hu3DModelAttrReset(m, 1);
    }
}

void fn_1_6320(M528Work *work)
{
    s16 m;

    if (work->mdl[21] < 0) {
        m = work->mdl[21] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[21], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[21]);
    }
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000002);
    Hu3DModelLayerSet(m, 2);
    Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
    Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
}

void fn_1_6410(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (work->mdl[i + 0x16] < 0) {
            m = work->mdl[i + 0x16] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x16], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x16]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_654C(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (work->mdl[i + 0x1E] < 0) {
            m = work->mdl[i + 0x1E] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x1E], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x1E]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_6688(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (work->mdl[i + 0x24] < 0) {
            m = work->mdl[i + 0x24] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x24], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x24]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_67C4(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (work->mdl[i + 0x29] < 0) {
            m = work->mdl[i + 0x29] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x29], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x29]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_6900(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 1; i++) {
        if (work->mdl[i + 0x2E] < 0) {
            m = work->mdl[i + 0x2E] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x2E], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x2E]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_6A3C(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 1; i++) {
        if (work->mdl[i + 0x2F] < 0) {
            m = work->mdl[i + 0x2F] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x2F], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x2F]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_6B78(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (work->mdl[i + 0x30] < 0) {
            m = work->mdl[i + 0x30] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x30], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x30]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

void fn_1_6CB4(M528Work *work)
{
    s16 m;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (work->mdl[i + 0x34] < 0) {
            m = work->mdl[i + 0x34] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[i + 0x34], 0x10000000, HEAP_MODEL));
        } else {
            m = Hu3DModelLink(work->mdl[i + 0x34]);
        }
        Hu3DModelAttrSet(m, 1);
        Hu3DModelAttrSet(m, 0x40000002);
        Hu3DModelLayerSet(m, 2);
        Hu3DModelPosSet(m, 0.0f, 0.0f, 0.0f);
        Hu3DModelRotSet(m, 0.0f, 0.0f, 0.0f);
    }
}

s32 fn_1_6DF0(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s32 idx;
    s16 m;
    s32 tmp;
    f32 dist;
    f32 ang;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                idx = frandmod(8);
                if (work->mdl[idx + 0x16] < 0) {
                    m = work->mdl[idx + 0x16] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[idx + 0x16], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[idx + 0x16]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            tmp = frandmod(70);
            dist = tmp;
            tmp = frandmod(85) - 42;
            ang = tmp;
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 220.0;
            fx->rot.x = 0.0f;
            if (idx < 5) {
                fx->rot.y = (s32)frandmod(180);
                fx->rot.z = (f32)(s32)frandmod(31) - 15.0f;
            } else {
                fx->rot.y = 0.0f;
                fx->rot.z = 0.0f;
            }
            tmp = frandmod(3) + 6;
            dist = tmp;
            tmp = frandmod(40) + 40;
            vy = tmp;
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = 0.1f + dist * cos(M_PI * ang / 180.0);
            fx->timer = 0;
            fx->life = frandmod(30) + 1;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_72E4(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s32 idx;
    s16 m;
    s32 tmp;
    f32 dist;
    f32 ang;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                idx = frandmod(5);
                if (work->mdl[idx + 0x1F] < 0) {
                    m = work->mdl[idx + 0x1F] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[idx + 0x1F], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[idx + 0x1F]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            tmp = frandmod(50);
            dist = tmp;
            tmp = frandmod(85) - 42;
            ang = tmp;
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            fx->rot.x = 0.0f;
            fx->rot.y = (s32)frandmod(180);
            fx->rot.z = (f32)(s32)frandmod(31) - 15.0f;
            tmp = frandmod(4) + 5;
            dist = tmp;
            tmp = frandmod(40) + 40;
            vy = tmp;
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = dist * cos(M_PI * ang / 180.0);
            fx->timer = 0;
            fx->life = frandmod(30) + 1;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_7794(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    s32 tmp;
    f32 spd;
    f32 ang;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x1E] < 0) {
                    m = work->mdl[0x1E] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x1E], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x1E]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            fx->pos.x = 600.0f * work->winner - 300.0f;
            fx->pos.y = -300.0f;
            fx->pos.z = -200.0f;
            fx->rot.x = 0.0f;
            fx->rot.y = (s32)frandmod(180);
            fx->rot.z = (f32)(s32)frandmod(31) - 15.0f;
            tmp = 10;
            spd = tmp;
            tmp = 0;
            ang = tmp;
            tmp = 70;
            vy = tmp;
            fx->vel.x = spd * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = spd * cos(M_PI * ang / 180.0);
            fx->timer = 0;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == 0x50) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 2.4f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_7B44(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s32 idx;
    s16 m;
    s16 mot;
    f32 ang;
    f32 scale;
    f32 spd;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                idx = frandmod(5);
                if (work->mdl[idx + 0x29] < 0) {
                    m = work->mdl[idx + 0x29] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[idx + 0x29], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[idx + 0x29]);
                }
                if (work->unk4D20[4] < 0) {
                    mot = work->unk4D20[4] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[4], 0x10000000, HEAP_MODEL));
                } else {
                    mot = work->unk4D20[4];
                }
                Hu3DMotionSet(m, mot);
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            scale = 1.0f - 0.2f * ((f32)(s32)frandmod(10001) / 10000.0f);
            Hu3DModelScaleSet(m, scale, scale, scale);
            ang = 15.0f * fx->timer;
            fx->pos.x = (600.0f * work->winner + 70.0 * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -200.0f;
            fx->pos.z = (70.0 * cos(M_PI * ang / 180.0)) - 200.0;
            fx->rot.x = 0.0f;
            fx->rot.y = 360.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            spd = 3.0f;
            fx->vel.x = spd * sin(M_PI * ang / 180.0);
            fx->vel.y = 11.0f;
            fx->vel.z = 0.0f;
            fx->timer = 0;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_800C(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    s16 mot;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x2F] < 0) {
                    m = work->mdl[0x2F] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x2F], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x2F]);
                }
                if (work->unk4D20[6] < 0) {
                    mot = work->unk4D20[6] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[6], 0x10000000, HEAP_MODEL));
                } else {
                    mot = work->unk4D20[6];
                }
                Hu3DMotionSet(m, mot);
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            fx->pos.x = 600.0f * work->winner - 300.0f;
            fx->pos.y = -400.0f;
            fx->pos.z = -200.0f;
            fx->rot.x = -10.0f;
            fx->rot.y = 0.0f;
            fx->rot.z = 0.0f;
            fx->vel.x = 0.0f;
            fx->vel.y = 45.0f;
            fx->vel.z = 0.0f;
            fx->timer = 0;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            Hu3DModelAttrReset(fx->mdl, 1);
            fx->state++;
        case 2:
            fx->vel.y -= 1.5f;
            if (fx->vel.y < 0.0f) {
                fx->timer = 0;
                fx->vel.y = 0.0f;
                fx->state++;
            }
            fx->pos.y += fx->vel.y;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            fx->timer++;
            if (fx->timer == 5) {
                fx->state++;
            }
            break;
        case 4:
            fx->vel.y -= 1.5f;
            fx->pos.y += fx->vel.y;
            if (fx->pos.y < -400.0f) {
                HuAudFXPlay(0x2C0);
                work->camFunc = fn_1_4540;
                fx->timer = 0;
                fx->state++;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 5:
            fx->timer++;
            if (fx->timer == 7) {
                fx->timer = 0;
                fx->vel.y = 45.0f;
                fx->state = 2;
            }
            break;
    }
    return ret;
}

s32 fn_1_83E4(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    f32 rotY;
    f32 velX;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x30] < 0) {
                    m = work->mdl[0x30] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x30], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x30]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            fx->pos.x = 600.0f * work->winner - 300.0f;
            fx->pos.y = -200.0f;
            fx->pos.z = -200.0f;
            fx->rot.x = 0.0f;
            if (work->winner != 0) {
                rotY = -20.0f;
            } else {
                rotY = 20.0f;
            }
            fx->rot.y = rotY;
            fx->rot.z = 0.0f;
            if (work->winner != 0) {
                velX = 3.7f;
            } else {
                velX = -3.7f;
            }
            fx->vel.x = velX;
            fx->vel.y = 55.0f;
            fx->vel.z = 1.0f;
            fx->spin = 5.0f;
            fx->timer = 0;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == 5) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 1.2f;
            if (fx->pos.y > 100.0f) {
                fx->vel.x *= 1.5f;
                fx->state++;
            }
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.z += fx->spin;
            if (fx->rot.z > 360.0f) {
                fx->rot.x -= 360.0f; // ORIGINAL BUG: wraps rot.x instead of rot.z
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            fx->vel.y -= 1.2f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.z += fx->spin;
            if (fx->rot.z > 360.0f) {
                fx->rot.z -= 360.0f;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_87F4(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s32 idx;
    s16 m;
    f32 ang;
    f32 spd;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                idx = frandmod(3);
                if (work->mdl[idx + 0x31] < 0) {
                    m = work->mdl[idx + 0x31] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[idx + 0x31], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[idx + 0x31]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            fx->pos.x = 600.0f * work->winner - 300.0f;
            fx->pos.y = -200.0f;
            fx->pos.z = -200.0f;
            ang = 84.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 42.0f;
            fx->rot.x = 0.0f;
            fx->rot.y = ang;
            fx->rot.z = 0.0f;
            spd = 6.1f + 3.3f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = spd * sin(M_PI * ang / 180.0);
            fx->vel.y = 40.0f + 20.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.z = spd * cos(M_PI * ang / 180.0);
            fx->spin = -5.0f - 3.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->timer = 0;
            fx->life = frandmod(60) * 2 + 30;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 1.2f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.z += fx->spin;
            if (fx->rot.z > 360.0f) {
                fx->rot.x -= 360.0f; // ORIGINAL BUG: wraps rot.x instead of rot.z
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_8CD0(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    f32 scale;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            scale = 2.7f;
            if (work->mdl[0x34] < 0) {
                m = work->mdl[0x34] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x34], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->mdl[0x34]);
            }
            fx->mdl = m;
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            Hu3DModelScaleSet(m, scale, scale, scale);
            if (work->mdl[0x35] < 0) {
                m = work->mdl[0x35] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x35], 0x10000000, HEAP_MODEL));
            } else {
                m = Hu3DModelLink(work->mdl[0x35]);
            }
            fx->life = m;
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            Hu3DModelScaleSet(m, scale, scale, scale);
            fx->pos.x = 600.0f * work->winner - 300.0f;
            fx->pos.y = -400.0f;
            fx->pos.z = -200.0f;
            fx->rot.x = 0.0f;
            fx->rot.y = 0.0f;
            fx->rot.z = 0.0f;
            fx->timer = 0;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            Hu3DModelPosSetV(fx->life, &fx->pos);
            Hu3DModelRotSetV(fx->life, &fx->rot);
            Hu3DModelAttrReset(fx->mdl, 1);
            Hu3DModelAttrReset(fx->life, 1);
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == 5) {
                fx->state++;
            }
            break;
        case 2:
            if (fx->pos.y >= -40.0f) {
                fx->state++;
            }
            fx->pos.y += 5.0f;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelPosSetV(fx->life, &fx->pos);
            break;
        case 3:
            break;
    }
    return ret;
}

s32 fn_1_8FFC(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    HSFDATA *hsf;
    HSFMATERIAL *mat;
    s32 ret;
    s32 i;
    s32 matNum;
    s16 m;
    f32 dist;
    f32 ang;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x15] < 0) {
                    m = work->mdl[0x15] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x15], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x15]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            dist = 135.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            ang = 84.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 42.0f;
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            fx->rot.x = 0.0f;
            fx->rot.y = 180.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            fx->timer = 0;
            dist = 4.0f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            vy = 40.0f + 40.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = 0.1f + dist * cos(M_PI * ang / 180.0);
            fx->spinX = 1.0f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->spinY = 1.0f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->spin = 0.0f;
            hsf = Hu3DData[fx->mdl].hsf;
            mat = hsf->material;
            matNum = hsf->materialNum;
            for (i = 0; i < matNum; i++, mat++) {
                mat->color[0] = frandmod(128) + 128;
                mat->color[1] = frandmod(128) + 128;
                mat->color[2] = frandmod(128) + 128;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->life = frandmod(5) + 1;
            fx->state++;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            if (fx->vel.y < 0.0f) {
                fx->state++;
            }
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            fx->vel.y = -3.0f - (30.0f * ((f32)(s32)frandmod(10001) / 10000.0f)) / 10.0f;
            fx->state++;
        case 4:
            fx->vel.x *= 0.9f;
            fx->vel.z *= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.x += fx->spinX;
            fx->rot.y += fx->spinY;
            fx->rot.z += fx->spin;
            if (fx->pos.y < -800.0f) {
                ret = 1;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_97C8(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    s16 mot;
    f32 dist;
    f32 ang;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x2E] < 0) {
                    m = work->mdl[0x2E] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x2E], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x2E]);
                }
                if (work->unk4D20[5] < 0) {
                    mot = work->unk4D20[5] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[5], 0x10000000, HEAP_MODEL));
                } else {
                    mot = work->unk4D20[5];
                }
                Hu3DMotionSet(m, mot);
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            ang = fx->timer;
            dist = 50.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            fx->rot.x = 0.0f;
            fx->rot.y = 360.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            dist = 4.3f + 2.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            if (ang > 90.0f && ang < 270.0f) {
                dist *= 0.7f;
            }
            vy = 45.0f + 40.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = dist * cos(M_PI * ang / 180.0);
            fx->timer = 0;
            fx->life = frandmod(6) * 5 + 1;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            if (fx->pos.y < -700.0f) {
                fx->state++;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            break;
    }
    return ret;
}

s32 fn_1_9D5C(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s32 idx;
    s16 m;
    f32 dist;
    f32 ang;
    f32 scale;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                idx = frandmod(3);
                if (idx == 2) {
                    idx = 4;
                }
                if (work->mdl[idx + 0x24] < 0) {
                    m = work->mdl[idx + 0x24] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[idx + 0x24], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[idx + 0x24]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000001);
            Hu3DModelAttrReset(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            scale = 0.7f + (f32)(s32)frandmod(10001) / 10000.0f;
            Hu3DModelScaleSet(m, scale, scale, 1.0f);
            ang = 84.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 42.0f;
            dist = 40.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            fx->rot.x = 0.0f;
            fx->rot.y = 0.0f;
            fx->rot.z = 0.0f;
            dist = 4.2f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            vy = 35.0f + 28.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = dist * cos(M_PI * ang / 180.0);
            fx->spin = 5.0f + 5.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->timer = 0;
            fx->life = frandmod(6) * 5 + 1;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->state++;
            break;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.z += fx->spin;
            if (fx->rot.z >= 360.0f) {
                fx->rot.z -= 360.0f;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            break;
    }
    return ret;
}

s32 fn_1_A3A0(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    HSFDATA *hsf;
    HSFMATERIAL *mat;
    s32 ret;
    s32 i;
    s32 matNum;
    u32 pick;
    s16 m;
    u8 col[3];
    f32 dist;
    f32 ang;
    f32 scale;
    f32 rnd;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x26] < 0) {
                    m = work->mdl[0x26] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x26], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x26]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            scale = 0.1f + 0.5f * ((f32)(s32)frandmod(10001) / 10000.0f);
            Hu3DModelScaleSet(m, scale, scale, scale);
            dist = 100.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            ang = 84.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 42.0f;
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            rnd = (f32)(s32)frandmod(10001) / 10000.0f;
            fx->rot.x = 350.0f - 60.0f * rnd;
            fx->rot.y = 180.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            fx->timer = 0;
            dist = 4.0f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            vy = 30.0f + 30.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = dist * cos(M_PI * ang / 180.0);
            fx->spinX = rnd;
            fx->spinY = 4.0f + 8.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->spin = 0.0f;
            hsf = Hu3DData[fx->mdl].hsf;
            mat = hsf->material;
            matNum = hsf->materialNum;
            pick = frandmod(3);
            col[0] = 0x60;
            col[1] = 0x60;
            col[2] = 0x60;
            col[pick] += frandmod(128) + 0x20;
            for (i = 0; i < matNum; i++, mat++) {
                mat->color[0] = col[0];
                mat->color[1] = col[1];
                mat->color[2] = col[2];
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->life = frandmod(3) * 3 + 1;
            fx->state++;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            if (fx->vel.y < 0.0f) {
                fx->state++;
            }
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            fx->vel.y = -4.0f - (30.0f * fx->spinX) / 10.0f;
            fx->state++;
        case 4:
            fx->vel.x *= 0.9f;
            fx->vel.z *= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            fx->rot.y += fx->spinY;
            if (fx->pos.y < -800.0f) {
                ret = 1;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

s32 fn_1_ABAC(M528Node *node)
{
    M528Work *work;
    M528Fx *fx;
    s32 ret;
    s16 m;
    f32 dist;
    f32 ang;
    f32 scale;
    f32 rnd;
    f32 vy;

    ret = 0;
    work = lbl_1_bss_298->data;
    fx = node->data;
    switch (fx->state) {
        case 0:
            if (fx->mdl < 0) {
                if (work->mdl[0x27] < 0) {
                    m = work->mdl[0x27] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x27], 0x10000000, HEAP_MODEL));
                } else {
                    m = Hu3DModelLink(work->mdl[0x27]);
                }
                fx->mdl = m;
            } else {
                m = fx->mdl;
            }
            Hu3DModelAttrSet(m, 1);
            Hu3DModelAttrSet(m, 0x40000002);
            Hu3DModelLayerSet(m, 2);
            scale = 0.1f + 0.5f * ((f32)(s32)frandmod(10001) / 10000.0f);
            Hu3DModelScaleSet(m, scale, scale, scale);
            dist = 100.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            ang = 84.0f * ((f32)(s32)frandmod(10001) / 10000.0f) - 42.0f;
            fx->pos.x = (600.0f * work->winner + dist * sin(M_PI * ang / 180.0)) - 300.0;
            fx->pos.y = -300.0f;
            fx->pos.z = (dist * cos(M_PI * ang / 180.0)) - 210.0;
            rnd = (f32)(s32)frandmod(10001) / 10000.0f;
            fx->rot.x = 350.0f - 60.0f * rnd;
            fx->rot.y = 180.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->rot.z = 0.0f;
            fx->timer = 0;
            dist = 4.0f + 4.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            vy = 30.0f + 30.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->vel.x = dist * sin(M_PI * ang / 180.0);
            fx->vel.y = vy;
            fx->vel.z = dist * cos(M_PI * ang / 180.0);
            fx->spinX = rnd;
            fx->spinY = 4.0f + 8.0f * ((f32)(s32)frandmod(10001) / 10000.0f);
            fx->spin = 0.0f;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            fx->timer = 0;
            fx->life = frandmod(3) * 3 + 1;
            fx->state++;
        case 1:
            fx->timer++;
            if (fx->timer == fx->life) {
                Hu3DModelAttrReset(fx->mdl, 1);
                fx->state++;
            }
            break;
        case 2:
            fx->vel.y -= 0.9f;
            if (fx->vel.y < 0.0f) {
                fx->state++;
            }
            fx->pos.x += fx->vel.x;
            fx->pos.y += fx->vel.y;
            fx->pos.z += fx->vel.z;
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
        case 3:
            fx->vel.y = -4.0f - (30.0f * fx->spinX) / 10.0f;
            fx->state++;
        case 4:
            fx->vel.x *= 0.9f;
            fx->vel.z *= 0.9f;
            fx->pos.x += fx->vel.x;
            fx->rot.y += fx->spinY;
            // ORIGINAL BUG?: z uses vel.x (not vel.z) plus a sin/cos wobble
            fx->pos.z += fx->vel.x + sin(M_PI * fx->rot.y / 180.0);
            fx->pos.y += fx->vel.y + cos(M_PI * fx->rot.y / 180.0);
            if (fx->pos.y < -800.0f) {
                ret = 1;
            }
            Hu3DModelPosSetV(fx->mdl, &fx->pos);
            Hu3DModelRotSetV(fx->mdl, &fx->rot);
            break;
    }
    return ret;
}

void fn_1_B384(M528Work *work)
{
    f32 s;
    f32 c;
    s32 i;
    s32 n;

    s = sin(M_PI * work->angle / 180.0);
    c = cos(M_PI * work->angle / 180.0);
    n = 0x37;
    for (i = 0; i < n; i++) {
        lbl_1_bss_4[i].x = c * lbl_1_data_31C[i].x + s * lbl_1_data_31C[i].z;
        lbl_1_bss_4[i].z = (s * -lbl_1_data_31C[i].x + c * lbl_1_data_31C[i].z) - 1680.0f;
        lbl_1_bss_4[i].y = lbl_1_data_31C[i].y - 600.0f;
    }
}

void fn_1_B528(M528Mover *mv, s16 wait)
{
    M528Work *work;
    s16 m;
    s16 mot;

    work = lbl_1_bss_298->data;
    if (work->mdl[0x2E] < 0) {
        m = work->mdl[0x2E] = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_data_1C8[0x2E], 0x10000000, HEAP_MODEL));
    } else {
        m = Hu3DModelLink(work->mdl[0x2E]);
    }
    if (work->unk4D20[5] < 0) {
        mot = work->unk4D20[5] = Hu3DJointMotion(m, HuDataSelHeapReadNum(lbl_1_data_2A0[5], 0x10000000, HEAP_MODEL));
    } else {
        mot = work->unk4D20[5];
    }
    Hu3DMotionSet(m, mot);
    Hu3DModelAttrSet(m, 1);
    Hu3DModelAttrSet(m, 0x40000001);
    Hu3DModelAttrReset(m, 0x40000002);
    Hu3DModelLayerSet(m, 0);
    mv->mdl = m;
    mv->pos = lbl_1_bss_4[0];
    mv->rot.x = 0.0f;
    mv->rot.y = 0.0f;
    mv->rot.z = 0.0f;
    mv->state = 0;
    mv->timer = 0;
    mv->seg = 0;
    mv->wait = wait;
    mv->count = 0x37;
    Hu3DModelPosSetV(m, &mv->pos);
    Hu3DModelRotSetV(m, &mv->rot);
}

static inline f32 M528Atan(f32 x0, f32 z0, f32 x1, f32 z1)
{
    f32 a;
    f32 t;

    if (0.0f == z1 - z0) {
        if (x1 - x0 >= 0.0f) {
            a = 1.5707964f;
        } else {
            a = -1.5707964f;
        }
    } else {
        t = atan2(x1 - x0, z1 - z0);
        a = t;
    }
    return a;
}

#define M528_ANGDEG(x0, z0, x1, z1) (180.0f * M528Atan(x0, z0, x1, z1) / acos(-1.0))

#define M528_ANGDELTA(p, out)                                  \
    do {                                                       \
        f32 dz_ = (p)[1].z - (p)->z;                           \
        f32 dx_ = (p)[1].x - (p)->x;                           \
        f32 a_;                                                \
        if (dz_ == 0.0f) {                                     \
            if (dx_ >= 0.0f) {                                 \
                a_ = 1.5707964f;                               \
            } else {                                           \
                a_ = -1.5707964f;                              \
            }                                                  \
        } else {                                               \
            f32 t_ = atan2(dx_, dz_);                          \
            a_ = t_;                                           \
        }                                                      \
        (out) = 180.0f * a_ / acos(-1.0);                      \
    } while (0)

// NONMATCHING: stack/register layout of the inlined atan2 helpers (cases 6/7/9 spill dz); logic is the same
// NONMATCHING: verified same logic (structdiff only shows extra float spills/pointer temps: the original keeps the
// segment endpoints in FPRs and uses a `p0 + 1` pointer; this version re-reads/spills them). No behavioural difference.
void fn_1_B6D4(M528Mover *mv)
{
    f32 ang;
    f32 t;
    Vec *p0;
    Vec *p1;
    s16 idx;

    switch (mv->state) {
        case 1:
            mv->timer = 0;
            mv->state++;
        case 2:
            mv->timer++;
            if (mv->timer >= mv->wait) {
                mv->timer = 0;
                mv->state++;
                return;
            }
            break;
        case 3:
            mv->timer = 0;
            mv->seg = 0;
            mv->pos = lbl_1_bss_4[0];
            ang = M528_ANGDEG(lbl_1_bss_4[0].x, lbl_1_bss_4[0].z, lbl_1_bss_4[1].x, lbl_1_bss_4[1].z);
            if (ang < 0.0f) {
                ang += 360.0f;
            }
            mv->rot.y = ang;
            mv->angA = ang;
            ang = M528_ANGDEG(lbl_1_bss_4[1].x, lbl_1_bss_4[1].z, lbl_1_bss_4[2].x, lbl_1_bss_4[2].z);
            if (ang < 0.0f) {
                ang += 360.0f;
            }
            mv->angB = ang;
            if (mv->angB < mv->angA) {
                mv->angB += 360.0f;
            }
            Hu3DModelAttrReset(mv->mdl, 1);
            mv->state++;
        case 4:
            mv->timer++;
            t = (f32)mv->timer / 120.0f;
            idx = mv->seg;
            p0 = &lbl_1_bss_4[idx];
            p1 = &lbl_1_bss_4[idx] + 1;
            mv->pos.x = p0->x * (1.0f - t) + p1->x * t;
            mv->pos.y = p0->y * (1.0f - t) + p1->y * t;
            mv->pos.z = p0->z * (1.0f - t) + p1->z * t;
            Hu3DModelPosSetV(mv->mdl, &mv->pos);
            Hu3DModelRotSetV(mv->mdl, &mv->rot);
            if (mv->timer == 0x78) {
                mv->timer = 0;
                mv->seg++;
                mv->state++;
                return;
            }
            break;
        case 5:
            mv->angA = mv->rot.y;
            mv->state++;
        case 6:
            mv->timer++;
            t = (f32)mv->timer / 60.0f;
            mv->rot.y = mv->angA * (1.0f - t) + mv->angB * t;
            Hu3DModelPosSetV(mv->mdl, &mv->pos);
            Hu3DModelRotSetV(mv->mdl, &mv->rot);
            if (mv->timer == 0x3C) {
                mv->angA = mv->rot.y;
                p0 = &lbl_1_bss_4[mv->seg];
                M528_ANGDELTA(p0, ang);
                while (ang < mv->angA) {
                    ang += 360.0f;
                }
                mv->angB = ang;
                mv->timer = 0;
                mv->state++;
                return;
            }
            break;
        case 7:
            mv->angA = mv->rot.y;
            p0 = &lbl_1_bss_4[mv->seg];
            M528_ANGDELTA(p0, ang);
            while (ang < mv->angA) {
                ang += 360.0f;
            }
            if (ang - mv->angA > 180.0f) {
                ang = mv->angA;
            }
            mv->angB = ang;
            mv->state++;
        case 8:
            mv->timer++;
            t = (f32)mv->timer / 30.0f;
            idx = mv->seg;
            p0 = &lbl_1_bss_4[idx];
            p1 = &lbl_1_bss_4[idx] + 1;
            mv->pos.x = p0->x * (1.0f - t) + p1->x * t;
            mv->pos.y = p0->y * (1.0f - t) + p1->y * t;
            mv->pos.z = p0->z * (1.0f - t) + p1->z * t;
            mv->rot.y = mv->angA * (1.0f - t) + mv->angB * t;
            Hu3DModelPosSetV(mv->mdl, &mv->pos);
            Hu3DModelRotSetV(mv->mdl, &mv->rot);
            if (mv->timer == 0x1E) {
                mv->seg++;
                mv->timer = 0;
                if (mv->seg == mv->count - 2) {
                    mv->state++;
                    return;
                }
                mv->state--;
                return;
            }
            break;
        case 9:
            mv->angA = mv->rot.y;
            p0 = &lbl_1_bss_4[mv->seg];
            M528_ANGDELTA(p0, ang);
            while (ang < mv->angA) {
                ang += 360.0f;
            }
            mv->angB = ang;
            mv->state++;
        case 10:
            mv->timer++;
            t = (f32)mv->timer / 60.0f;
            mv->rot.y = mv->angA * (1.0f - t) + mv->angB * t;
            Hu3DModelPosSetV(mv->mdl, &mv->pos);
            Hu3DModelRotSetV(mv->mdl, &mv->rot);
            if (mv->timer == 0x3C) {
                mv->timer = 0;
                mv->state++;
                return;
            }
            break;
        case 11:
            mv->timer++;
            t = (f32)mv->timer / 120.0f;
            idx = mv->seg;
            p0 = &lbl_1_bss_4[idx];
            p1 = &lbl_1_bss_4[idx] + 1;
            mv->pos.x = p0->x * (1.0f - t) + p1->x * t;
            mv->pos.y = p0->y * (1.0f - t) + p1->y * t;
            mv->pos.z = p0->z * (1.0f - t) + p1->z * t;
            Hu3DModelPosSetV(mv->mdl, &mv->pos);
            Hu3DModelRotSetV(mv->mdl, &mv->rot);
            if (mv->timer == 0x78) {
                mv->timer = 0;
                mv->seg++;
                mv->state++;
                return;
            }
            break;
        case 12:
            mv->timer++;
            if (mv->timer == 0x5A) {
                mv->timer = 0;
                mv->state = 3;
            }
            break;
    }
}

#define M528_FXINIT(work, i)                                   \
    do {                                                       \
        *(s16 *)((u8 *)&(work)->fxs[i] + 0x30) = 0;           \
        *(s16 *)((u8 *)&(work)->fxs[i] + 0x36) = -1;          \
    } while (0)

void fn_1_C314(M528Work *work)
{
    M528Node *node;
    s32 i;

    for (i = 0; i < 0x80; i++) {
        node = fn_1_4FF4(work, fn_1_6DF0, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
}

void fn_1_C3DC(M528Work *work)
{
    M528Node *node;
    s32 i;

    i = 0;
    node = fn_1_4FF4(work, fn_1_7794, &work->fxs[i]);
    if (node != 0) {
        M528_FXINIT(work, i);
    }
    for (i++; i < 0x80; i++) {
        node = fn_1_4FF4(work, fn_1_72E4, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
}

void fn_1_C530(M528Work *work)
{
    M528Node *node;
    s32 i;

    for (i = 0; i < 0xA; i++) {
        node = fn_1_4FF4(work, fn_1_9D5C, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
    for (; i < 0x5A; i++) {
        node = fn_1_4FF4(work, fn_1_A3A0, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
    for (; i < 0x5F; i++) {
        node = fn_1_4FF4(work, fn_1_ABAC, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
}

void fn_1_C728(M528Work *work)
{
    M528Node *node;
    s16 order[0x18];
    s32 i;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 0; i < 0x18; i++) {
        order[i] = i;
    }
    for (i = 0; i < 0xC; i++) {
        a = frandmod(0x18);
        b = frandmod(0x18);
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    for (i = 0; i < 0x18; i++) {
        node = fn_1_4FF4(work, fn_1_7B44, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
            work->fxs[i].timer = order[i];
            work->fxs[i].life = i * 10 + 10;
        }
    }
}

void fn_1_C8B4(M528Work *work)
{
    M528Node *node;
    s16 order[0x18];
    s32 i;
    s16 a;
    s16 b;
    s16 tmp;

    for (i = 0; i < 0x18; i++) {
        order[i] = i;
    }
    for (i = 0; i < 0xC; i++) {
        a = frandmod(0x18);
        b = frandmod(0x18);
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    for (i = 0; i < 0x18; i++) {
        node = fn_1_4FF4(work, fn_1_97C8, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
            work->fxs[i].timer = order[i] * 4 - 0x2E;
        }
    }
}

void fn_1_CA34(M528Work *work)
{
    M528Node *node;
    s32 i;

    i = 0;
    node = fn_1_4FF4(work, fn_1_800C, &work->fxs[i]);
    if (node != 0) {
        M528_FXINIT(work, i);
    }
}

void fn_1_CAEC(M528Work *work)
{
    M528Node *node;
    s32 i;

    i = 0;
    node = fn_1_4FF4(work, fn_1_83E4, &work->fxs[i]);
    if (node != 0) {
        M528_FXINIT(work, i);
    }
    for (i++; i < 0x23; i++) {
        node = fn_1_4FF4(work, fn_1_87F4, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
}

void fn_1_CC40(M528Work *work)
{
    M528Node *node;
    s32 i;

    i = 0;
    node = fn_1_4FF4(work, fn_1_8CD0, &work->fxs[i]);
    if (node != 0) {
        M528_FXINIT(work, i);
    }
    for (i++; i < 0x80; i++) {
        node = fn_1_4FF4(work, fn_1_8FFC, &work->fxs[i]);
        if (node != 0) {
            M528_FXINIT(work, i);
        }
    }
}

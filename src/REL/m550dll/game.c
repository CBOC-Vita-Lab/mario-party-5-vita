#include "game/hu3d.h"
#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "game/object.h"
#include "game/wipe.h"
#include "dolphin/mtx.h"
#include "math.h"

#include "REL/m550dll.h"

#include "datanum/mgconst.h"

typedef struct M550Vec_s {
    f32 x;
    f32 y;
    f32 z;
} M550Vec;

// Forward declarations of functions in other units of this module
void fn_1_A00(s32 playerNo, Point3d *pos, Point3d *rot);
void fn_1_D64(void);
void fn_1_F7C(void);
void fn_1_10BC(s32 playerNo);
void fn_1_984(s32 slotNo, f32 alpha);

// Stage functions (stage.c)
void fn_1_6D8C(void);
void fn_1_7C00(void);
void fn_1_7E94(void);
void fn_1_8190(void);

void fn_1_1C84(void);
void fn_1_1D88(void);
void fn_1_1DCC(void);
void fn_1_1E34(void);
void fn_1_1E38(void);
void fn_1_235C(void);
void fn_1_2360(void);
void fn_1_2364(void);
void fn_1_2618(void);
void fn_1_2670(void);
void fn_1_2D98(void);
void fn_1_3088(void);
void fn_1_3174(void);
void fn_1_3324(void);
void fn_1_3904(s32 arg0);
s32 fn_1_3BB0(s32 arg0);
void fn_1_3DD8(s32 arg0);
s32 fn_1_4308(s32 arg0);
void fn_1_4494(s32 arg0);
void fn_1_4688(s32 arg0);
void fn_1_4898(s32 arg0, s32 arg1);
s32 fn_1_4990(s32 arg0);
void fn_1_49F0(s32 arg0, s32 arg1);
void fn_1_4C00(void);
void fn_1_4D94(void);
void fn_1_4E88(void);



static s32 lbl_1_bss_1ECC[0x3D];   // 2 rows of 0x1E ints (+1 trailing word)
static s16 lbl_1_bss_1EC8;
static s32 lbl_1_bss_1EC0[2];
#define M550_ECC ((s32 (*)[0x1E]) lbl_1_bss_1ECC)


static M550Vec lbl_1_data_250[0x1E] = {
    { -35.0f, 220.0f, 75.0f },
    { 80.0f, 145.0f, 0.0f },
    { -80.0f, 145.0f, 0.0f },
    { -29.0f, 165.0f, 90.0f },
    { 29.0f, 165.0f, 90.0f },
    { 70.0f, 190.0f, 55.0f },
    { 50.0f, 190.0f, -50.0f },
    { -50.0f, 190.0f, -50.0f },
    { -70.0f, 190.0f, 55.0f },
    { 0.0f, 260.0f, 0.0f },
    { 30.0f, 235.0f, -28.0f },
    { -30.0f, 235.0f, -28.0f },
    { -30.0f, 235.0f, 28.0f },
    { 30.0f, 235.0f, 28.0f },
    { 60.0f, 190.0f, 0.0f },
    { 0.0f, 200.0f, -60.0f },
    { -60.0f, 190.0f, 0.0f },
    { 0.0f, 200.0f, 60.0f },
    { 0.0f, 210.0f, 0.0f },
    { 29.0f, 180.0f, 28.0f },
    { 29.0f, 180.0f, -28.0f },
    { -29.0f, 180.0f, -28.0f },
    { -29.0f, 180.0f, 28.0f },
    { 50.0f, 135.0f, 30.0f },
    { 50.0f, 135.0f, -30.0f },
    { 0.0f, 135.0f, -55.0f },
    { -50.0f, 135.0f, -30.0f },
    { -50.0f, 135.0f, 30.0f },
    { 0.0f, 135.0f, 55.0f },
    { 0.0f, 120.0f, 0.0f },
};

static s32 lbl_1_data_3B8 = -1;

void fn_1_1C84(void)
{
    s32 i;

    lbl_1_bss_14AC.ctr[0] += 1;
    lbl_1_bss_14AC.ctr[1] = 0;
    lbl_1_bss_14AC.timer = 0x3F48;
    lbl_1_bss_0 = 0;
    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_14AC.player[i].cpuLvl != 0) {
            fn_1_4494(i);
        }
    }
    for (i = 0; i < 0x1E; i++) {
        M550_ECC[0][i] = 0;
        M550_ECC[1][i] = 0;
    }
    omCameraViewMoveSimple((OMCAMERAVIEW *) &lbl_1_bss_38.unk1C, 0xB4);
    HuAudFXPlay(0x860);
    fn_1_D64();
}

void fn_1_1D88(void)
{
    fn_1_D64();
    if (WipeCheckEnd() == 0) {
        lbl_1_bss_14AC.ctr[0] += 1;
    }
}

void fn_1_1DCC(void)
{
    if (omCameraViewCheck(1U) != 0) {
        lbl_1_bss_14AC.ctr[0] = 0;
        lbl_1_bss_14AC.ctr[1] = 0;
        MgSeqModeNext();
        lbl_1_data_3B8 = HuAudBGMPlay(0x4B);
    }
    fn_1_D64();
}

void fn_1_1E34(void)
{
}

void fn_1_1E38(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (lbl_1_bss_14AC.player[i].cpuLvl != 0) {
            fn_1_4688(i);
        }
        fn_1_3904(i);
    }
    if (lbl_1_bss_14AC.winner == 0) {
        if (lbl_1_bss_14AC.score[0] >= 0x1E || lbl_1_bss_14AC.score[1] >= 0x1E) {
            if (lbl_1_bss_14AC.score[0] == lbl_1_bss_14AC.score[1]) {
                i = rand8() % 2;
                lbl_1_bss_14AC.score[i] -= 1;
            }
            i = 0;
            if (lbl_1_bss_14AC.score[1] >= 0x1E) {
                i = 1;
            }
            lbl_1_bss_14AC.winner = i + 1;
            if (lbl_1_bss_0 != 0) {
                MgTimerKill(lbl_1_bss_0);
                lbl_1_bss_0 = 0;
            }
        }
        if (lbl_1_bss_14AC.timer > 0) {
            lbl_1_bss_14AC.timer -= 1;
        } else if (lbl_1_bss_0 != 0) {
            if (MgTimerDoneCheck(lbl_1_bss_0) != 0) {
                lbl_1_bss_14AC.ctr[0] = 1;
                lbl_1_bss_14AC.score[0] = lbl_1_bss_14AC.score[2];
                lbl_1_bss_14AC.score[1] = lbl_1_bss_14AC.score[3];
                MgSeqModeNext();
                HuAudSStreamFadeOut(lbl_1_data_3B8, 0x3E8);
            }
        } else if (lbl_1_bss_14AC.timer == 0) {
            lbl_1_bss_0 = MgTimerCreate(0);
            MgTimerParamSet(lbl_1_bss_0, 0x708, 0, 0);
            MgTimerPosSet(lbl_1_bss_0, 288.0f, 64.0f);
            MgTimerModeOnSet(lbl_1_bss_0, 1);
            lbl_1_bss_14AC.timer -= 1;
        }
    }
    if (lbl_1_bss_14AC.winner != 0) {
        M550Slot *s;
        s32 other;

        other = (lbl_1_bss_14AC.winner - 1) ^ 1;
        {
            switch (lbl_1_bss_14AC.phase) {
            case 2:
                break;
            case 0:
                if (lbl_1_bss_14AC.score[lbl_1_bss_14AC.winner - 1] == lbl_1_bss_14AC.score[lbl_1_bss_14AC.winner + 1]) {
                    lbl_1_bss_14AC.phase += 1;
                }
                break;
            case 1:
                if (lbl_1_bss_14AC.ctr[lbl_1_bss_14AC.winner] == 0) {
                    lbl_1_bss_14AC.phase += 1;
                    lbl_1_bss_14AC.unk148[0].y = 1.0f;
                    lbl_1_bss_14AC.unk148[0].z = 0.0f;
                }
                break;
            case 3:
                s = &lbl_1_bss_14AC.slots[other + 4];
                s->rot.z += (f32) ((other * 0x28) - 0x14);
                s->pos.x -= lbl_1_bss_14AC.unk148[0].y * (f32) (3 - (other * 6));
                s->pos.y += 6.0f * lbl_1_bss_14AC.unk148[0].y;
                lbl_1_bss_14AC.unk148[0].y *= 0.95;
                Hu3DModelScaleSet(lbl_1_bss_14AC.slots[other + 4].model, lbl_1_bss_14AC.unk148[0].y, lbl_1_bss_14AC.unk148[0].y, lbl_1_bss_14AC.unk148[0].y);
                break;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        fn_1_3DD8(i);
    }
    fn_1_4C00();
    fn_1_D64();
}

void fn_1_235C(void)
{
}

void fn_1_2360(void)
{
}

void fn_1_2364(void)
{
    M550Slot *s;
    s32 i;
    s32 other;

    other = (lbl_1_bss_14AC.winner - 1) ^ 1;
    if (lbl_1_bss_14AC.winner != 0) {
        switch (lbl_1_bss_14AC.phase) {
        case 2:
        case 4:
            break;
        case 0:
            if (lbl_1_bss_14AC.score[lbl_1_bss_14AC.winner - 1] != lbl_1_bss_14AC.score[lbl_1_bss_14AC.winner + 1]) {
                lbl_1_bss_14AC.phase += 1;
            }
            break;
        case 1:
            if (lbl_1_bss_14AC.ctr[lbl_1_bss_14AC.winner] == 0) {
                lbl_1_bss_14AC.phase += 1;
                lbl_1_bss_14AC.unk148[0].y = 1.0f;
                lbl_1_bss_14AC.unk148[0].z = 0.0f;
            }
            break;
        case 3:
            s = &lbl_1_bss_14AC.slots[other + 4];
            s->rot.z += (f32) ((other * 0x28) - 0x14);
            s->pos.x -= lbl_1_bss_14AC.unk148[0].y * (f32) (3 - (other * 6));
            s->pos.y += 6.0f * lbl_1_bss_14AC.unk148[0].y;
            lbl_1_bss_14AC.unk148[0].y *= 0.95;
            Hu3DModelScaleSet(lbl_1_bss_14AC.slots[other + 4].model, lbl_1_bss_14AC.unk148[0].y, lbl_1_bss_14AC.unk148[0].y, lbl_1_bss_14AC.unk148[0].y);
            break;
        default:
            break;
        }
    }
    for (i = 0; i < 2; i++) {
        fn_1_3DD8(i);
    }
    fn_1_4C00();
    fn_1_D64();
}

void fn_1_2618(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_1_3DD8(i);
    }
    lbl_1_bss_14AC.ctr[0] = 4;
    fn_1_4C00();
    fn_1_D64();
}

void fn_1_2670(void)
{
    s32 cur;
    s32 other;

    Center.x = 0.0f;
    Center.y = 2000.0f;
    Center.z = 0.0f;
    CRot.x = -90.0f;
    CRot.y = 0.0f;
    CRot.z = 0.0f;
    CZoom = 300.0f;
    omOutView(NULL);
    cur = lbl_1_bss_14AC.winner - 1;
    other = cur ^ 1;
    Hu3DModelHookReset(lbl_1_bss_14AC.slots[cur + 2].model);
    Hu3DModelAttrSet(lbl_1_bss_14AC.slots[cur + 4].model, 1U);
    Hu3DModelPosSet(lbl_1_bss_14AC.slots[cur + 2].model, -200.0f + (400.0f * (f32) cur), 2300.0f, 300.0f);
    lbl_1_bss_14AC.slots[cur + 2].pos.x = -200.0f + (400.0f * (f32) cur);
    lbl_1_bss_14AC.slots[cur + 2].pos.y = 2300.0f;
    lbl_1_bss_14AC.slots[cur + 2].pos.z = 300.0f;
    Hu3DModelRotSet(lbl_1_bss_14AC.slots[cur + 2].model, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_14AC.slots[cur + 2].rot.x = 0.0f;
    lbl_1_bss_14AC.slots[cur + 2].rot.y = 0.0f;
    lbl_1_bss_14AC.slots[cur + 2].rot.z = 0.0f;
    lbl_1_bss_38.unk1C = -200.0f + (400.0f * (f32) cur);
    lbl_1_bss_38.unk20 = 2400.0f;
    lbl_1_bss_38.unk24 = 300.0f;
    lbl_1_bss_38.unk28 = -15.0f;
    lbl_1_bss_38.unk2C = 0.0f;
    lbl_1_bss_38.unk30 = 0.0f;
    lbl_1_bss_38.unk34 = 600.0f;
    Hu3DMotionSet(lbl_1_bss_14AC.slots[cur + 2].model, lbl_1_bss_14AC.motIds[cur][2]);
    Hu3DMotionTimeSet(lbl_1_bss_14AC.slots[cur + 2].model, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_14AC.slots[cur + 2].model, 1.0f);
    Hu3DModelAttrSet(lbl_1_bss_14AC.slots[cur + 2].model, 0x40000001U);
    Hu3DMotionAttrSet(lbl_1_bss_14AC.motIds[cur][2], 1);
    Hu3DModelAttrSet(lbl_1_bss_14AC.slots[other + 4].model, 1U);
    Hu3DModelPosSet(lbl_1_bss_14AC.slots[other + 2].model, 0.0f, 1900.0f, 0.0f);
    lbl_1_bss_14AC.slots[other + 2].pos.x = 0.0f;
    lbl_1_bss_14AC.slots[other + 2].pos.y = 1900.0f;
    lbl_1_bss_14AC.slots[other + 2].pos.z = 0.0f;
    Hu3DModelRotSet(lbl_1_bss_14AC.slots[other + 2].model, 0.0f, 0.0f, 0.0f);
    lbl_1_bss_14AC.slots[other + 2].rot.x = 0.0f;
    lbl_1_bss_14AC.slots[other + 2].rot.y = 0.0f;
    lbl_1_bss_14AC.slots[other + 2].rot.z = 0.0f;
    Hu3DMotionSet(lbl_1_bss_14AC.slots[other + 2].model, lbl_1_bss_14AC.motIds[other][4]);
    Hu3DModelAttrSet(lbl_1_bss_14AC.slots[other + 2].model, 0x40000001U);
    Hu3DMotionTimeSet(lbl_1_bss_14AC.slots[other + 2].model, 0.0f);
    Hu3DMotionSpeedSet(lbl_1_bss_14AC.slots[other + 2].model, 1.0f);
    lbl_1_bss_14AC.ctr[0] += 1;
    lbl_1_bss_14AC.unk148[0].x = 1.0f;
    fn_1_D64();
    fn_1_7C00();
    fn_1_7E94();
    fn_1_8190();
}

void fn_1_2D98(void)
{
    s32 sfx[13] = {
        0x85C, 0x85D, 0x85A, 0x856, 0x858, 0x85F, 0x857,
        0x85E, 0x859, 0x85B, 0x85B, 0x85B, 0x85B,
    };
    s32 other;
    s32 cur;

    cur = lbl_1_bss_14AC.winner - 1;
    other = cur ^ 1;
    if (lbl_1_bss_14AC.unk148[0].x == 1.0f) {
        HuAudFXPlay(sfx[lbl_1_bss_14AC.player[other].charNo]);
    }
    lbl_1_bss_14AC.slots[other + 2].pos.y -= 8.0f;
    lbl_1_bss_14AC.slots[other + 2].rot.y -= 1.0f;
    lbl_1_bss_14AC.unk148[0].x *= 0.96f;
    if (lbl_1_bss_14AC.unk148[0].x < 0.03f) {
        lbl_1_bss_14AC.unk148[0].x = 0.0f;
    }
    Hu3DModelScaleSet(lbl_1_bss_14AC.slots[other + 2].model, lbl_1_bss_14AC.unk148[0].x, 1.0f, lbl_1_bss_14AC.unk148[0].x);
    if (lbl_1_bss_14AC.slots[other + 2].pos.y < -100.0f || lbl_1_bss_14AC.unk148[0].x <= 0.0f) {
        Hu3DModelAttrSet(lbl_1_bss_14AC.slots[other + 2].model, 1U);
        lbl_1_bss_14AC.ctr[0] += 1;
        lbl_1_bss_14AC.ctr[1] = 0;
        lbl_1_bss_14AC.score[0] = lbl_1_bss_14AC.score[1] = 0;
        lbl_1_bss_14AC.timer = lbl_1_bss_14AC.unk114 = 0;
        fn_1_4D94();
        omVibrate(lbl_1_bss_14AC.player[other].idx, 0x1E, 6, 6);
        HuAudFXPlay(0x855);
    }
    fn_1_D64();
}

void fn_1_3088(void)
{
    M550Slot *s;

    s = &lbl_1_bss_14AC.slots[148];
    s->pos.x += 5.5 * sin(0.39269908169872414);
    s->pos.z += 5.5 * cos(0.39269908169872414);
    if (lbl_1_bss_14AC.timer++ > 0x3C) {
        omCameraViewMoveSimple((OMCAMERAVIEW *) &lbl_1_bss_38.unk1C, 0xB4);
        lbl_1_bss_14AC.ctr[0] += 1;
        lbl_1_bss_14AC.unk118 = 0;
    }
    fn_1_D64();
}

void fn_1_3174(void)
{
    s32 cur;
    s32 coinPlayer;

    cur = lbl_1_bss_14AC.winner - 1;
    switch (lbl_1_bss_14AC.ctr[1]) {
    case 0:
        if (lbl_1_bss_14AC.unk118++ > 0x78) {
            lbl_1_bss_14AC.ctr[1] += 1;
            lbl_1_bss_1EC8 = GameMesCreate(4, 3, lbl_1_bss_14AC.player[cur].charNo, -1, -1, -1);
            coinPlayer = lbl_1_bss_14AC.player[cur].idx;
            if (_CheckFlag(0x1000FU) == 0) {
                GwPlayer[coinPlayer].mgCoinBonus = 0xA;
            }
            lbl_1_bss_14AC.timer = 0;
            HuAudJinglePlay(0x79);
            CharFXPlay(lbl_1_bss_14AC.player[cur].charNo, 0x1FA);
        }
        break;
    case 1:
        lbl_1_bss_14AC.timer += 1;
        if (GameMesStatGet(lbl_1_bss_1EC8) == 0 && lbl_1_bss_14AC.timer >= 0xD0) {
            GameMesKill(lbl_1_bss_1EC8);
            lbl_1_bss_14AC.ctr[0] = 0;
            MgSeqModeNext();
        }
        break;
    }
    fn_1_D64();
}

void fn_1_3324(void)
{
    s32 i;
    Point3d pos;
    Point3d rot;
    Mtx mtx;
    M550Slot *hook;
    M550Slot *s;

    switch (lbl_1_bss_14AC.ctr[1]) {
    case 0:
        lbl_1_bss_1EC8 = GameMesCreate(2, 2);
        lbl_1_bss_14AC.timer = 0;
        lbl_1_bss_14AC.ctr[1] += 1;
        fn_1_10BC(0);
        fn_1_10BC(1);
        omVibrate(lbl_1_bss_14AC.player[0].idx, 0x28, 0xC, 0);
        omVibrate(lbl_1_bss_14AC.player[1].idx, 0x28, 0xC, 0);
        HuAudJinglePlay(0x7B);
        break;
    case 1:
        lbl_1_bss_14AC.timer += 1;
        if (GameMesStatGet(lbl_1_bss_1EC8) == 0 && lbl_1_bss_14AC.timer >= 0xD0) {
            GameMesKill(lbl_1_bss_1EC8);
            MgSeqModeNext();
            lbl_1_bss_14AC.ctr[0] = 1;
        }
        break;
    }
    if (lbl_1_bss_14AC.timer == 8) {
        for (i = 0; i < 2; i++) {
            lbl_1_bss_14AC.mot[i].shiftState = 1;
            lbl_1_bss_14AC.mot[i].shiftMot = 3;
            lbl_1_bss_14AC.mot[i].shiftTime = 0.0f;
            lbl_1_bss_14AC.mot[i].shiftFrames = 8.0f;
            lbl_1_bss_14AC.mot[i].shiftAttr = 0x40000001;
            Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[i + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[i].charNo, 1, 0), mtx);
            Hu3DModelHookReset(lbl_1_bss_14AC.slots[i + 2].model);
            s = &lbl_1_bss_14AC.slots[i + 4];
            Hu3DMtxRotGet(mtx, &rot);
            pos.x = mtx[0][3];
            pos.y = mtx[1][3];
            pos.z = mtx[2][3];
            Hu3DModelPosSetV(s->model, &pos);
            Hu3DModelRotSetV(s->model, &rot);
            s->pos.x = pos.x;
            s->pos.y = pos.y;
            s->pos.z = pos.z;
            s->rot.x = rot.x;
            s->rot.y = rot.y;
            s->rot.z = rot.z;
            fn_1_F7C();
            lbl_1_bss_14AC.unk138[0] = 1.0f;
            lbl_1_bss_14AC.unk138[1] = 1.0f;
        }
    }
    if (lbl_1_bss_14AC.timer > 8) {
        for (i = 0; i < 2; i++) {
            fn_1_A00(i, &lbl_1_bss_14AC.unk148[i * 2], &lbl_1_bss_14AC.unk148[(i * 2) + 1]);
            lbl_1_bss_14AC.unk148[i * 2].y += 3.0 + (0.1 * (f64) (lbl_1_bss_14AC.timer - 8));
            lbl_1_bss_14AC.unk148[(i * 2) + 1].y += 2.0 - (f64) (i * 4);
            s = &lbl_1_bss_14AC.slots[i + 4];
            s->rot.z += (f32) ((i * 0x28) - 0x14);
            s->pos.x -= lbl_1_bss_14AC.unk138[i] * (f32) (3 - (i * 6));
            s->pos.y += 6.0f * lbl_1_bss_14AC.unk138[i];
            lbl_1_bss_14AC.unk138[i] *= 0.95;
            Hu3DModelScaleSet(lbl_1_bss_14AC.slots[i + 4].model, lbl_1_bss_14AC.unk138[i], lbl_1_bss_14AC.unk138[i], lbl_1_bss_14AC.unk138[i]);
            lbl_1_bss_14AC.slots[i + 2].pos.y -= 20.0f;
        }
        return;
    }
    fn_1_D64();
}

void fn_1_3904(s32 arg0)
{
    lbl_1_bss_14AC.player[arg0].btnDown &= 0x300;
    if (lbl_1_bss_14AC.player[arg0].btnDown == 0x300) {
        lbl_1_bss_1EC0[arg0] = 0;
        if (lbl_1_bss_14AC.winner == 0) {
            lbl_1_bss_14AC.score[arg0] += 1;
            return;
        }
        if (lbl_1_bss_14AC.score[arg0] < 0x1D) {
            lbl_1_bss_14AC.score[arg0] += 1;
        }
    } else {
        switch (lbl_1_bss_1EC0[arg0]) {
        case 0:
            if (lbl_1_bss_14AC.player[arg0].btnDown == 0x100) {
                lbl_1_bss_1EC0[arg0] = 1;
            }
            if (lbl_1_bss_14AC.player[arg0].btnDown == 0x200) {
                lbl_1_bss_1EC0[arg0] = 2;
            }
            break;
        case 1:
            if (lbl_1_bss_14AC.player[arg0].btnDown == 0x200) {
                if (lbl_1_bss_14AC.winner == 0) {
                    lbl_1_bss_14AC.score[arg0] += 1;
                } else if (lbl_1_bss_14AC.score[arg0] < 0x1D) {
                    lbl_1_bss_14AC.score[arg0] += 1;
                }
            }
            lbl_1_bss_1EC0[arg0] = 0;
            return;
        case 2:
            if (lbl_1_bss_14AC.player[arg0].btnDown == 0x100) {
                if (lbl_1_bss_14AC.winner == 0) {
                    lbl_1_bss_14AC.score[arg0] += 1;
                } else if (lbl_1_bss_14AC.score[arg0] < 0x1D) {
                    lbl_1_bss_14AC.score[arg0] += 1;
                }
            }
            lbl_1_bss_1EC0[arg0] = 0;
            break;
        }
    }
}

s32 fn_1_3BB0(s32 arg0)
{
    Point3d pos;
    Point3d rot;
    Mtx mtx;
    M550Slot *s;
    s32 ret;

    ret = 0;
    if (lbl_1_bss_14AC.phase > 1 && arg0 != lbl_1_bss_14AC.winner - 1) {
        lbl_1_bss_14AC.ctr[arg0 + 1] = 5;
        lbl_1_bss_14AC.mot[arg0].shiftState = 1;
        lbl_1_bss_14AC.mot[arg0].shiftMot = 3;
        lbl_1_bss_14AC.mot[arg0].shiftTime = 0.0f;
        lbl_1_bss_14AC.mot[arg0].shiftFrames = 8.0f;
        lbl_1_bss_14AC.mot[arg0].shiftAttr = 0x40000001;
        Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[arg0 + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[arg0].charNo, 1, 0), mtx);
        Hu3DModelHookReset(lbl_1_bss_14AC.slots[arg0 + 2].model);
        s = &lbl_1_bss_14AC.slots[arg0 + 4];
        Hu3DMtxRotGet(mtx, &rot);
        pos.x = mtx[0][3];
        pos.y = mtx[1][3];
        pos.z = mtx[2][3];
        Hu3DModelPosSetV(s->model, &pos);
        Hu3DModelRotSetV(s->model, &rot);
        s->pos.x = pos.x;
        s->pos.y = pos.y;
        s->pos.z = pos.z;
        s->rot.x = rot.x;
        s->rot.y = rot.y;
        s->rot.z = rot.z;
        lbl_1_bss_14AC.phase = 3;
        ret = 1;
        if (arg0 != 0) {
            HuAudFXPlay(0x853);
        } else {
            HuAudFXPlay(0x854);
        }
    }
    return ret;
}

void fn_1_3DD8(s32 arg0)
{
    M550Slot *s;

    s = &lbl_1_bss_14AC.slots[arg0 + 4];
    switch (lbl_1_bss_14AC.ctr[arg0 + 1]) {
    case 0:
        if (fn_1_3BB0(arg0) == 0 && lbl_1_bss_14AC.score[arg0] > lbl_1_bss_14AC.score[arg0 + 2]) {
            lbl_1_bss_14AC.score[arg0 + 2] += 1;
            lbl_1_bss_14AC.mot[arg0].shiftState = 1;
            lbl_1_bss_14AC.mot[arg0].shiftMot = 1;
            lbl_1_bss_14AC.mot[arg0].shiftTime = 0.0f;
            lbl_1_bss_14AC.mot[arg0].shiftFrames = 4.0f;
            lbl_1_bss_14AC.mot[arg0].shiftAttr = 0;
            lbl_1_bss_14AC.ctr[arg0 + 1] = 1;
            return;
        }
        break;
    case 1:
        if (lbl_1_bss_14AC.mot[arg0].shiftState == 0) {
            lbl_1_bss_14AC.ctr[arg0 + 1] = 2;
            return;
        }
        break;
    case 2:
        if (fn_1_3BB0(arg0) == 0) {
            if (lbl_1_bss_14AC.mot[arg0].timeReq >= 8.0f) {
                lbl_1_bss_14AC.ctr[arg0 + 1] = 3;
                Hu3DMotionTimeSet(s->model, 0.0f);
                if (arg0 != 0) {
                    HuAudFXPlay(0x84F);
                    return;
                }
                HuAudFXPlay(0x850);
                return;
            }
        }
        break;
    case 3:
        if (fn_1_3BB0(arg0) == 0) {
            if (lbl_1_bss_14AC.mot[arg0].timeReq >= 10.0f) {
                Hu3DMotionSpeedSet(s->model, 1.0f);
            }
            if (lbl_1_bss_14AC.mot[arg0].timeReq >= 14.0f) {
                fn_1_4898(arg0, lbl_1_bss_14AC.score[arg0 + 2]);
                Hu3DMotionTimeSet(s->model, 0.0f);
                Hu3DMotionSpeedSet(s->model, 0.0f);
                if (lbl_1_bss_14AC.score[arg0] != lbl_1_bss_14AC.score[arg0 + 2]) {
                    lbl_1_bss_14AC.mot[arg0].timeReq = 8.0f;
                    lbl_1_bss_14AC.ctr[arg0 + 1] = 2;
                    lbl_1_bss_14AC.score[arg0 + 2] += 1;
                    return;
                }
                lbl_1_bss_14AC.mot[arg0].shiftState = 1;
                lbl_1_bss_14AC.mot[arg0].shiftMot = 0;
                lbl_1_bss_14AC.mot[arg0].shiftTime = 0.0f;
                lbl_1_bss_14AC.mot[arg0].shiftFrames = 6.0f;
                lbl_1_bss_14AC.mot[arg0].shiftAttr = 0x40000001;
                lbl_1_bss_14AC.ctr[arg0 + 1] = 4;
                return;
            }
        }
        break;
    case 4:
        if (lbl_1_bss_14AC.mot[arg0].shiftState == 0) {
            lbl_1_bss_14AC.ctr[arg0 + 1] = 0;
            return;
        }
        break;
    case 5:
        if (lbl_1_bss_14AC.mot[arg0].shiftState == 0) {
            lbl_1_bss_14AC.ctr[arg0 + 1] = 6;
        }
        lbl_1_bss_14AC.slots[arg0 + 2].pos.y -= 20.0f;
        return;
    case 6:
        lbl_1_bss_14AC.slots[arg0 + 2].pos.y -= 20.0f;
        break;
    }
}

s32 fn_1_4308(s32 arg0)
{
    s32 n;

    n = 0;
    switch (lbl_1_bss_4[arg0].mode) {
    case 0:
        n = 13;
        n += rand8() % 5;
        break;
    case 1:
        n = 9;
        n += rand8() % 4;
        break;
    case 2:
        n = 7;
        lbl_1_bss_4[arg0].unkC += 1;
        n += rand8() % 4;
        break;
    case 3:
        n = 4;
        lbl_1_bss_4[arg0].unkC += 1;
        if (lbl_1_bss_4[arg0].unkC % 5 == 0) {
            n -= 1;
        }
        n += rand8() % 3;
        break;
    }
    return n;
}

void fn_1_4494(s32 arg0)
{
    memset(&lbl_1_bss_4[arg0], 0, 0x10);
    lbl_1_bss_4[arg0].mode = lbl_1_bss_14AC.player[arg0].cpuLvl - 1;
    lbl_1_bss_4[arg0].unk8 = fn_1_4308(arg0);
}

void fn_1_4688(s32 arg0)
{
    lbl_1_bss_4[arg0].unk8 -= 1;
    if (lbl_1_bss_4[arg0].unk8 <= 0) {
        lbl_1_bss_14AC.player[arg0].btnDown = 0x300;
        lbl_1_bss_14AC.player[arg0].btn = 0x300;
        lbl_1_bss_4[arg0].unk8 = fn_1_4308(arg0);
    }
}

void fn_1_4898(s32 arg0, s32 arg1)
{
    M550Slot *s;

    s = &lbl_1_bss_14AC.slots[6 + ((arg0 ^ 1) * 0x1E) + (0x1D - (arg1 - 1))];
    Hu3DModelAttrSet(s->model, 1U);
    if (arg1 > 0x13) {
        s = &lbl_1_bss_14AC.slots[0x7E + ((arg0 ^ 1) * 0xB) + (0xA - (arg1 - 0x14))];
        Hu3DMotionSpeedSet(s->model, 1.0f);
    }
    fn_1_49F0(arg0 ^ 1, arg1 - 1);
    if (arg1 == 0x1E) {
        omVibrate(lbl_1_bss_14AC.player[arg0 ^ 1].idx, 0x32, 0xC, 0);
    }
}

s32 fn_1_4990(s32 arg0)
{
    s32 i;

    i = 0;
    while (i < 0x1E) {
        if (M550_ECC[arg0][i] != 0) {
            i += 1;
            continue;
        }
        break;
    }
    if (i == 0x1E) {
        return -1;
    }
    return i;
}

void fn_1_49F0(s32 arg0, s32 arg1)
{
    Mtx mtx2;
    Mtx mtx;
    f32 x;
    f32 y;
    f32 z;
    s32 idx;
    M550Slot *s;

    idx = fn_1_4990(arg0);
    if (idx >= 0) {
        M550_ECC[arg0][idx] = 1;
        Hu3DModelObjMtxGet(lbl_1_bss_14AC.slots[arg0 + 2].model, CharModelItemHookGet(lbl_1_bss_14AC.player[arg0].charNo, 1, 4), mtx);
        PSMTXTrans(mtx2, lbl_1_data_250[arg1].x, lbl_1_data_250[arg1].y, lbl_1_data_250[arg1].z);
        PSMTXConcat(mtx, mtx2, mtx2);
        x = mtx2[0][3];
        y = mtx2[1][3];
        z = mtx2[2][3];
        s = &lbl_1_bss_14AC.slots[0x42 + (arg0 * 0x1E) + idx];
        Hu3DModelAttrReset(s->model, 1U);
        Hu3DModelPosSet(s->model, x, y, z);
        s->pos.x = x;
        s->pos.y = y;
        s->pos.z = z;
        Hu3DMotionTimeSet(s->model, 0.0f);
        Hu3DMotionSpeedSet(s->model, 1.0f);
        if (arg0 != 0) {
            HuAudFXPlay(0x851);
            return;
        }
        HuAudFXPlay(0x852);
    }
}

void fn_1_4C00(void)
{
    s32 p;
    s32 k;
    s32 count;
    M550Slot *s;
    f32 time = -1.0f;

    for (p = 0; p < 2; p++) {
        count = 0;
        for (k = 0; k < 0x1E; k++) {
            if (M550_ECC[p][k] != 0) {
                s = &lbl_1_bss_14AC.slots[0x42 + (p * 0x1E) + k];
                time = Hu3DMotionTimeGet(s->model);
                if (time >= 18.0f) {
                    M550_ECC[p][k] = 0;
                    Hu3DModelAttrSet(s->model, 1U);
                }
                count += 1;
            }
        }
        if (count == 0 && lbl_1_bss_14AC.score[(p ^ 1) + 2] == 0x1E) {
            count = MgSeqModeGet();
            if (count == 5 && lbl_1_bss_14AC.ctr[(p ^ 1) + 1] == 0) {
                MgSeqModeNext();
                HuAudSStreamFadeOut(lbl_1_data_3B8, 0x3E8);
            }
        }
    }
}

void fn_1_4D94(void)
{
    M550Slot *s;

    s = (M550Slot *) ((u8 *) lbl_1_bss_14AC.slots + 0x1030);
    Hu3DModelAttrReset(s->model, 1U);
    Hu3DMotionTimeSet(s->model, 0.0f);
    Hu3DMotionSpeedSet(s->model, 1.5f);
    Hu3DModelPosSet(s->model, 0.0f, 20.0f, 0.0f);
    s->pos.x = 0.0f;
    s->pos.y = 20.0f;
    s->pos.z = 0.0f;
    Hu3DModelScaleSet(s->model, 0.3f, 0.3f, 0.3f);
    fn_1_6D8C();
}

void fn_1_4E88(void)
{
}

#include "REL/m516Dll.h"

#include "game/gamework.h"
#include "game/audio.h"

typedef struct M516CamPose_s {
    /* 0x00 */ HuVecF center;
    /* 0x0C */ HuVecF rot; // x, y rotation; z = zoom
} M516CamPose; // size 0x18

static inline s32 M516MgCoinGet(s32 playerNo)
{
    return GwPlayer[playerNo].mgCoin;
}

static void fn_1_1F90(OMOBJ *obj);
static void fn_1_21C4(OMOBJ *obj);
static void fn_1_23EC(s32 from, s32 to, float t);

static M516CamPose lbl_1_data_50[3] = {
    { { 0.0f, 230.0f, 0.0f }, { -2.0f, 0.0f, 250.0f } },
    { { 0.0f, 600.0f, 0.0f }, { -2.5f, 0.0f, 1950.0f } },
    { { 0.0f, 800.0f, 0.0f }, { -2.5f, 0.0f, 2500.0f } },
};

static s32 lbl_1_bss_20;

OMOBJFUNC fn_1_1F04(HUPROCESS *proc)
{
    M516CamPose *pose = lbl_1_data_50;

    Center = pose->center;
    CRot.x = pose->rot.x;
    CRot.y = pose->rot.y;
    CRot.z = 0.0f;
    CZoom = pose->rot.z;
    return fn_1_1F90;
}

// NONMATCHING: original has an extra branch after the final switch case (default/end label layout); logic identical
static void fn_1_1F90(OMOBJ *obj)
{
    float t;
    M516Work *work = obj->data;

    fn_1_410(obj);
    switch (work->introState) {
        case 0:
            work->introState = 1;
            work->timer14 = 0;
            break;
        case 1:
            if (!(work->timer14 < 102.0)) {
                work->introState = 2;
                work->timer14 = 0;
            }
            break;
        case 2:
            t = 0.007246376811594203 * (float)work->timer14;
            if (t >= 1.0) {
                t = 1.0f;
            }
            fn_1_23EC(0, 1, t);
            if (!(t < 1.0)) {
                work->introState = 3;
                work->timer14 = 0;
            }
            break;
        case 3:
            fn_1_524(obj);
        default:
            break;
    }
}

OMOBJFUNC fn_1_2108(HUPROCESS *proc, OMOBJ *obj)
{
    s32 unused;
    s32 i;
    M516Work *work = obj->data;

    unused = 0;
    for (i = 0; i < 4; i++) {
        if (fn_1_8088(i) != 0) {
            work->coinPlayer[i] = work->charNo[i];
        } else {
            work->coinPlayer[i] = -1;
        }
    }
    work->unk58 = 0;
    work->outroState = 1;
    lbl_1_bss_20 = -1;
    return fn_1_21C4;
}

static void fn_1_21C4(OMOBJ *obj)
{
    float t;
    s32 i;
    s32 total;
    s32 coin;
    M516Work *work = obj->data;

    fn_1_410(obj);
    switch (work->outroState) {
        case 1:
            work->timer24 = 0;
            work->outroState = 2;
            break;
        case 2:
            t = 0.05555555555555555 * (float)work->timer24;
            if (t >= 1.0) {
                t = 1.0f;
                work->outroState = 3;
                work->timer24 = 0;
            }
            fn_1_23EC(1, 2, t);
            break;
        case 3:
            if (!(work->timer24 < 12.0)) {
                work->outroState = 4;
                work->timer24 = 0;
                total = 0;
                for (i = 0; i < 4; i++) {
                    if (work->coinPlayer[i] >= 0) {
                        coin = fn_1_8088(i);
                        total += coin;
                        GWMgCoinSet(i, coin + M516MgCoinGet(i));
                    }
                }
                if (total > 0) {
                    HuAudJinglePlay(0x79);
                } else {
                    HuAudJinglePlay(0x7B);
                }
            }
            break;
        case 4:
            if (!(work->timer24 < 210.0)) {
                work->outroState = 5;
                fn_1_524(obj);
            }
            break;
    }
}

static void fn_1_23EC(s32 from, s32 to, float t)
{
    HuVecF tmp;
    M516CamPose *a;
    M516CamPose *b;

    if (from < 0) {
        if (to >= 0) {
            from = to;
            goto have_from;
        }
    } else {
have_from:
        if (to < 0) {
            to = from;
        }
        a = &lbl_1_data_50[from];
        b = &lbl_1_data_50[to];
        PSVECSubtract(&b->center, &a->center, &tmp);
        PSVECScale(&tmp, &tmp, t);
        PSVECAdd(&a->center, &tmp, &tmp);
        Center = tmp;
        PSVECSubtract(&b->rot, &a->rot, &tmp);
        PSVECScale(&tmp, &tmp, t);
        PSVECAdd(&a->rot, &tmp, &tmp);
        CRot.x = tmp.x;
        CRot.y = tmp.y;
        CRot.z = 0.0f;
        CZoom = tmp.z;
    }
}

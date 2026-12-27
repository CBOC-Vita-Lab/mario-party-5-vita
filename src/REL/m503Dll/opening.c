#include "game/audio.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/gamemes.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/object.h"
#include "game/process.h"

#include "REL/m503Dll.h"

typedef struct M503OpeningCamera_s {
    HuVecF pos; //0x00
    HuVecF rot; //0x0C (x, y rotation, z zoom)
} M503_OPENING_CAMERA;

void fn_1_2DD8(OMOBJ *obj);
void fn_1_2FC0(OMOBJ *obj);
void fn_1_32E0(s32 from, s32 to, float t);

static M503_OPENING_CAMERA lbl_1_data_60[3] = {
    { { 0.0f, 0.0f, 0.0f }, { -50.0f, 0.0f, 1500.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 100.0f } },
    { { 0.0f, 0.0f, 100.0f }, { -35.0f, 0.0f, 1200.0f } },
};

static s32 lbl_1_bss_28;

void (*fn_1_2D4C(HUPROCESS *process))(OMOBJ *)
{
    M503_OPENING_CAMERA *cam = lbl_1_data_60;

    Center = cam->pos;
    CRot.x = cam->rot.x;
    CRot.y = cam->rot.y;
    CRot.z = 0.0f;
    CZoom = cam->rot.z;
    return fn_1_2DD8;
}

void fn_1_2DD8(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;

    fn_1_430(obj);
    switch (work->openingState) {
        case 0:
            fn_1_2AD4(HuDataSelHeapReadNum(0x3D0004, HU_MEMNUM_OVL, HEAP_MODEL));
            work->openingState = 1;
            break;
        case 1:
            if (fn_1_2B4C() != 0) {
                break;
            }
            work->openingState = 2;
            // fall through
        case 2:
            fn_1_5B0(obj);
        default:
            break;
    }
}

void (*fn_1_2E80(HUPROCESS *process, OMOBJ *obj))(OMOBJ *)
{
    M503_MAIN_WORK *work = obj->data;
    s32 scores[4];
    s32 maxScore = 0;
    s32 i;
    s32 score;

    for (i = 0; i < 4; i++) {
        score = fn_1_D778(i);
        if (score > maxScore) {
            maxScore = score;
        }
        scores[i] = score;
    }
    work->winCount = 0;
    work->loseCount = 0;
    for (i = 0; i < 4; i++) {
        work->winChar[i] = -1;
        if (maxScore == scores[i]) {
            work->winChar[i] = work->charNo[i];
            work->rank[i] = work->winCount++;
        } else {
            work->rank[i] = work->loseCount++;
        }
    }
    if (maxScore == 0) {
        work->resultType = 0;
    } else {
        work->resultType = 1;
    }
    work->resultState = 1;
    lbl_1_bss_28 = -1;
    return fn_1_2FC0;
}

void fn_1_2FC0(OMOBJ *obj)
{
    M503_MAIN_WORK *work = obj->data;
    float t;
    s32 i;
    s16 bonus;
    s16 cur;

    fn_1_430(obj);
    switch (work->resultState) {
        case 1:
            work->resultTime = 0;
            work->resultState = 2;
            break;
        case 2:
            if (fn_1_1BFC(2) != 0) {
                lbl_1_data_60[1].pos = Center;
                lbl_1_data_60[1].rot.x = CRot.x;
                lbl_1_data_60[1].rot.y = CRot.y;
                lbl_1_data_60[1].rot.z = CZoom;
                work->resultState = 3;
                work->resultTime = 0;
            }
            break;
        case 3:
            t = 0.05555555555555555 * (float)work->resultTime;
            if (t >= 1.0) {
                t = 1.0f;
                work->resultState = 4;
                work->resultTime = 0;
            }
            if (work->resultType != 0) {
                fn_1_32E0(1, 2, t);
            }
            break;
        case 4:
            if (work->resultTime < 12.0) {
                break;
            }
            {
                if (work->resultType == 0) {
                    lbl_1_bss_28 = GameMesCreate(GAMEMES_MES_MG, GAMEMES_MG_TYPE_DRAW);
                    HuAudJinglePlay(0x7B);
                } else {
                    lbl_1_bss_28 = GameMesCreate(GAMEMES_MES_MG_WINNER, GAMEMES_MG_TYPE_WIN, work->winChar[0], work->winChar[1], work->winChar[2], work->winChar[3]);
                    HuAudJinglePlay(0x79);
                    for (i = 0; i < 4; i++) {
                        if (work->winChar[i] >= 0) {
                            cur = GwPlayer[i].mgCoinBonus;
                            bonus = cur + 10;
                            if (_CheckFlag(FLAG_MG_PRACTICE) == 0) {
                                GwPlayer[i].mgCoinBonus = bonus;
                            }
                        }
                    }
                }
                work->resultState = 5;
                work->resultTime = 0;
            }
            break;
        case 5:
            if (work->resultTime < 210.0) {
                break;
            }
            work->resultState = 6;
            fn_1_5B0(obj);
            break;
    }
}

void fn_1_32E0(s32 from, s32 to, float t)
{
    HuVecF delta;
    M503_OPENING_CAMERA *camFrom;
    M503_OPENING_CAMERA *camTo;

    if (from < 0) {
        if (to < 0) {
            return;
        }
        from = to;
    }
    if (to < 0) {
        to = from;
    }
    camFrom = &lbl_1_data_60[from];
    camTo = &lbl_1_data_60[to];
    VECSubtract(&camTo->pos, &camFrom->pos, &delta);
    VECScale(&delta, &delta, t);
    VECAdd(&camFrom->pos, &delta, &delta);
    Center = delta;
    VECSubtract(&camTo->rot, &camFrom->rot, &delta);
    VECScale(&delta, &delta, t);
    VECAdd(&camFrom->rot, &delta, &delta);
    CRot.x = delta.x;
    CRot.y = delta.y;
    CRot.z = 0.0f;
    CZoom = delta.z;
}

#include "REL/m580Dll.h"

#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/mg/seqman.h"
#include "game/mgdata.h"
#include "game/audio.h"
#include "math.h"
#include "string.h"

void fn_1_EEC0(OMOBJ *obj);
void fn_1_EF0C(OMOBJ *obj);
void fn_1_EF4C(OMOBJ *obj);
void fn_1_F0B8(OMOBJ *obj);
void fn_1_F254(OMOBJ *obj);
void fn_1_F4E8(M580ScoreSpr *spr);
void fn_1_F640(s32 (*ids)[4], M580ScoreSpr *spr, u32 value);
void fn_1_F758(OMOBJ *obj);
void fn_1_108DC(OMOBJ *obj);
void fn_1_10C44(OMOBJ *obj);

static float lbl_1_data_7E0[2][2] = { { 47.0f, 59.0f }, { 529.0f, 59.0f } };

static float lbl_1_data_7F0[2] = { 288.0f, 55.0f };

static s32 lbl_1_data_7F8[11][4] = {
    { 0x230010 }, { 0x230011 }, { 0x230012 }, { 0x230013 }, { 0x230014 },
    { 0x230015 }, { 0x230016 }, { 0x230017 }, { 0x230018 }, { 0x230019 },
    { 0x23004E },
};

OMOBJ *lbl_1_bss_250;

void fn_1_EE34(HUPROCESS *process)
{
    OMOBJ *obj;
    M580ScoreWork *work;

    obj = omAddObjEx(process, 0x50, 0, 0, -1, fn_1_EEC0);
    lbl_1_bss_250 = obj;
    work = HuMemDirectMallocNum(HEAP_HEAP, sizeof(M580ScoreWork), HU_MEMNUM_OVL);
    obj->data = work;
    memset(work, 0, sizeof(M580ScoreWork));
}

void fn_1_EEBC(void)
{
}

void fn_1_EEC0(OMOBJ *obj)
{
    fn_1_EF4C(obj);
    fn_1_F254(obj);
    fn_1_108DC(obj);
    obj->objFunc = fn_1_EF0C;
}

void fn_1_EF0C(OMOBJ *obj)
{
    fn_1_F0B8(obj);
    fn_1_F758(obj);
    fn_1_10C44(obj);
}

void fn_1_EF4C(OMOBJ *obj)
{
    M580ScoreWork *work = obj->data;
    s32 i;
    MGSCORE *score;
    s16 win;

    for (i = 0; i < 2; i++) {
        win = MgScoreWinCreate(0x40, 0x28);
        work->player[i].win = win;
        MgScoreWinPosSet(win, lbl_1_data_7E0[i][0], lbl_1_data_7E0[i][1]);
        MgScoreWinDispSet(win, 0);
        if (i == 0) {
            MgScoreWinColorSet(win, 0xA0, 0x40, 0x40);
        } else {
            MgScoreWinColorSet(win, 0x40, 0x40, 0xA0);
        }
        score = MgScoreCreate(0x960031, -1, 1);
        work->player[i].score = score;
        MgScoreMaxDigitSet(score, 2);
        MgScoreDispOff(score);
        MgScorePosSet(score, lbl_1_data_7E0[i][0] - 10.0f, lbl_1_data_7E0[i][1]);
        MgScoreColorSet(score, 0xFF, 0xD8, 0x15);
        MgScorePriSet(score, 0xA);
    }
}

void fn_1_F0B8(OMOBJ *obj)
{
    M580ScoreWork *work = obj->data;
    s32 i;
    s32 value;
    s16 win;
    MGSCORE *score;

    switch (work->state) {
        case 0:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->state++;
            work->alpha = 0.0f;
            for (i = 0; i < 2; i++) {
                win = work->player[i].win;
                MgScoreWinDispSet(win, 1);
                score = work->player[i].score;
                MgScoreDispOn(score);
            }
        case 1:
            if ((work->alpha += 0.1) >= 1.0) {
                work->state++;
            }
            for (i = 0; i < 2; i++) {
                win = work->player[i].win;
                MgScoreWinTPLvlSet(win, 0.7 * work->alpha);
                score = work->player[i].score;
                MgScoreTPLvlSet(score, work->alpha);
            }
            break;        case 2:
            break;
    }
    for (i = 0; i < 2; i++) {
        value = work->player[i].value;
        if (value > 99) {
            value = 99;
        }
        score = work->player[i].score;
        MgScoreValueSet(score, value);
    }
}

void fn_1_F254(OMOBJ *obj)
{
    M580ScoreWork *work = obj->data;
    M580ScoreAnim *anim = &work->anim;
    s32 i, j, k;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 20; j++) {
            for (k = 0; k < 2; k++) {
                if (lbl_1_data_7F8[j % 10][k] != 0) {
                    anim->sprIds[i][j][k] = espEntry(lbl_1_data_7F8[j % 10][k], 0x31, 0);
                    espAttrSet(anim->sprIds[i][j][k], 8);
                    espDispOff(anim->sprIds[i][j][k]);
                } else {
                    anim->sprIds[i][j][k] = -1;
                }
            }
        }
    }
    for (k = 0; k < 2; k++) {
        if (lbl_1_data_7F8[10][k] != 0) {
            anim->sprIdsExtra[k] = espEntry(lbl_1_data_7F8[10][k], 0x31, 0);
            espAttrSet(anim->sprIdsExtra[k], 8);
            espDispOff(anim->sprIdsExtra[k]);
        } else {
            anim->sprIdsExtra[k] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        anim->spr[i].id[0] = -1;
        anim->spr[i].id[1] = -1;
    }
    anim->spr[2].id[0] = -1;
    anim->spr[2].id[1] = -1;
    anim->spr[3].id[0] = -1;
    anim->spr[3].id[1] = -1;
    HuDataDirClose(lbl_1_data_7F8[0][0]);
}

void fn_1_F4E8(M580ScoreSpr *spr)
{
    s32 i;
    float x;
    float y;

    for (i = 0; i < 2; i++) {
        if (spr->id[i] >= 0) {
            espDispOn(spr->id[i]);
            x = spr->ofs[i] * spr->scaleX * cos(M_PI * spr->rot / 180.0);
            y = spr->ofs[i] * spr->scaleX * sin(M_PI * spr->rot / 180.0);
            espPosSet(spr->id[i], spr->x + x, spr->y + y);
            espZRotSet(spr->id[i], spr->rot);
            espScaleSet(spr->id[i], spr->scaleX, spr->scaleY);
            espTPLvlSet(spr->id[i], spr->tpLvl);
        }
    }
}

void fn_1_F640(s32 (*ids)[4], M580ScoreSpr *spr, u32 value)
{
    s32 ones = value % 10;
    u32 tens = value / 10;

    if (tens == 0) {
        spr->id[0] = ids[ones][0];
        spr->id[1] = -1;
        spr->ofs[0] = 0.0f;
    } else {
        spr->id[0] = ids[tens + 10][0];
        spr->id[1] = ids[ones][0];
        spr->ofs[0] = -23.039999f;
        spr->ofs[1] = 23.039999f;
    }
    spr->y = spr->x = 0.0f;
    spr->vy = spr->vx = 0.0f;
    spr->scaleY = spr->scaleX = 1.5f;
    spr->tpLvl = 1.0f;
    spr->rot = 0.0f;
}

void fn_1_F758(OMOBJ *obj)
{
    M580ScoreWork *work = obj->data;
    M580ScoreAnim *anim = &work->anim;
    M580ScoreSpr *spr;
    float vx;
    float t;
    float dy;
    float f;
    s32 i, j;
    s32 *ids;

    vx = 2.88f;
    if (anim->side == 0) {
        spr = &anim->spr[0];
    } else {
        spr = &anim->spr[1];
        vx = vx * -1.0f;
    }
    switch (anim->state) {
        case 1: {
            dy = -48.0f;
            fn_1_F640(anim->sprIds[0], &anim->spr[0], anim->prevScore[0]);
            fn_1_F640(anim->sprIds[1], &anim->spr[1], anim->prevScore[1]);
            fn_1_F640((s32 (*)[4])anim->sprIdsExtra, &anim->spr[2], 0);
            fn_1_F640(anim->sprIds[2], &anim->spr[3], anim->newScore[anim->side]);
            anim->spr[0].x = 172.8f;
            anim->spr[0].y = 360.0f - dy;
            anim->spr[1].x = 403.19998f;
            anim->spr[1].y = 360.0f - dy;
            anim->spr[2].x = 288.0f;
            anim->spr[2].y = 360.0f - dy;
            anim->spr[0].tpLvl = anim->spr[1].tpLvl = anim->spr[2].tpLvl = 0.0f;
            dy = dy / 19.199999f;
            anim->spr[0].vy = dy;
            anim->spr[1].vy = dy;
            anim->spr[2].vy = dy;
            anim->spr[3].x = 806.39996f;
            anim->spr[3].y = 144.0f;
            anim->spr[3].scaleX += 0.5f;
            anim->spr[3].scaleY -= 0.5f;
            anim->spr[3].vx = (403.19998f - anim->spr[3].x) / 24.0f;
            anim->spr[3].vy = (360.0f - anim->spr[3].y) / 24.0f;
            if (anim->side == 0) {
                anim->spr[3].x = -230.40001f;
                anim->spr[3].vx = anim->spr[3].vx * -1.0f;
            }
            anim->state++;
            anim->time = 0;
            break;
        }
        case 2: {
            f = anim->spr[0].tpLvl;
            f = f + 0.055555556f;
            if (f > 0.95f) {
                f = 1.0f;
            }
            anim->spr[2].tpLvl = f;
            anim->spr[1].tpLvl = f;
            anim->spr[0].tpLvl = f;
            anim->spr[0].y = anim->spr[0].y + anim->spr[0].vy;
            anim->spr[1].y = anim->spr[1].y + anim->spr[1].vy;
            anim->spr[2].y = anim->spr[2].y + anim->spr[2].vy;
            anim->spr[3].x = anim->spr[3].x + anim->spr[3].vx;
            anim->spr[3].y = anim->spr[3].y + anim->spr[3].vy;
            if (anim->time >= 19.199999f) {
                spr->vx = vx;
                spr->vy = -16.0f;
                anim->state++;
                anim->time2 = 0;
                HuAudFXPlay(0x964);
            }
            break;
        }
        case 3: {
            if (anim->time <= 24.0f) {
                anim->spr[3].x = anim->spr[3].x + anim->spr[3].vx;
                anim->spr[3].y = anim->spr[3].y + anim->spr[3].vy;
            }
            if (anim->time2 < 24.0f) {
                anim->time2++;
                f = 33.75f * anim->time2;
                t = 0.041666668f * anim->time2;
                t = 0.5f * (1.0f - t * t);
                if (anim->time2 == 24.0f) {
                    t = 0.0f;
                }
                anim->spr[3].scaleX = 1.5 + t * cos(M_PI * f / 180.0);
                anim->spr[3].scaleY = 1.5 + t * sin(M_PI * (f - 90.0f) / 180.0);
            }
            spr->scaleX = anim->spr[3].scaleY;
            spr->scaleY = anim->spr[3].scaleX;
            spr->x = spr->x + spr->vx;
            spr->y = spr->y + spr->vy;
            spr->vy += 0.80000013f;
            spr->rot += 8.333334f;
            spr->tpLvl -= 0.017833335f;
            if (spr->tpLvl < 0.0f) {
                spr->tpLvl = 0.0f;
            }
            if (anim->time >= 102.0f) {
                anim->state++;
                anim->time = 0;
            }
            break;
        }
        case 4: {
            f = anim->spr[3].tpLvl;
            f = f - 0.055555556f;
            if (f < 0.05f) {
                f = 0.0f;
                anim->state++;
                anim->time = 0;
            }
            anim->spr[3].tpLvl = f;
            anim->spr[2].tpLvl = f;
            anim->spr[1].tpLvl = f;
            anim->spr[0].tpLvl = f;
            break;
        }
        default:
            for (i = 0; i < 2; i++) {
                anim->spr[i].id[0] = -1;
                anim->spr[i].id[1] = -1;
            }
            anim->spr[2].id[0] = -1;
            anim->spr[2].id[1] = -1;
            anim->spr[3].id[0] = -1;
            anim->spr[3].id[1] = -1;
            anim->state = 0;
            break;
        case 0:
            break;
    }
    for (i = 0; i < 3; i++) {
        ids = anim->sprIds[i][0];
        for (j = 0; j < 20; j++, ids += 4) {
            if (ids[0] >= 0) {
                espDispOff(ids[0]);
            }
            if (ids[1] >= 0) {
                espDispOff(ids[1]);
            }
        }
    }
    ids = anim->sprIdsExtra;
    if (ids[0] >= 0) {
        espDispOff(ids[0]);
    }
    if (ids[1] >= 0) {
        espDispOff(ids[1]);
    }
    fn_1_F4E8(&anim->spr[0]);
    fn_1_F4E8(&anim->spr[1]);
    fn_1_F4E8(&anim->spr[2]);
    fn_1_F4E8(&anim->spr[3]);
    anim->time++;
}

void fn_1_10880(s32 score0, s32 score1, s32 side)
{
    OMOBJ *obj = lbl_1_bss_250;
    M580ScoreWork *work = obj->data;
    M580ScoreAnim *anim = &work->anim;

    anim->state = 1;
    anim->prevScore[0] = anim->newScore[0];
    anim->prevScore[1] = anim->newScore[1];
    anim->newScore[0] = score0;
    anim->newScore[1] = score1;
    anim->side = side;
}

void fn_1_108DC(OMOBJ *obj)
{
    M580ScoreWork *work = obj->data;
    s32 time;
    ANIMDATA *anim;
    s16 win;
    MGSCORE *score;
    s16 grp;
    s32 i;

    switch (mgMatchMaxScore) {
        case 1:
            time = 0xE10;
            break;
        case 2:
            time = 0x2A30;
            break;
        case 3:
            time = 0x4650;
            break;
        default:
            time = 0x2A30;
            break;
    }
    work->time = time;
    win = MgScoreWinCreate(0x88, 0x20);
    work->timerWin = win;
    MgScoreWinPosSet(win, lbl_1_data_7F0[0], lbl_1_data_7F0[1]);
    MgScoreWinDispSet(win, 0);
    score = MgScoreCreate(0x960030, -1, 1);
    work->timerMin = score;
    MgScoreMaxDigitSet(score, 1);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_7F0[0] - 48.0f, lbl_1_data_7F0[1]);
    MgScoreColorSet(score, 0xFF, 0xFF, 0xFF);
    MgScorePriSet(score, 0xA);
    score = MgScoreCreate(0x960030, -1, 1);
    work->timerSec = score;
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, lbl_1_data_7F0[0] - 16.0f, lbl_1_data_7F0[1]);
    MgScoreColorSet(score, 0xFF, 0xFF, 0xFF);
    MgScorePriSet(score, 0xA);
    score = MgScoreCreate(0x960030, -1, 1);
    work->timerFrac = score;
    MgScoreMaxDigitSet(score, 2);
    MgScoreDispOff(score);
    MgScorePosSet(score, 32.0f + lbl_1_data_7F0[0], lbl_1_data_7F0[1]);
    MgScoreColorSet(score, 0xFF, 0xFF, 0xFF);
    MgScorePriSet(score, 0xA);
    grp = HuSprGrpCreate(2);
    work->timerGrp = grp;
    HuSprGrpPosSet(grp, lbl_1_data_7F0[0], lbl_1_data_7F0[1]);
    anim = work->timerMin->digitAnim;
    HuSprGrpMemberSet(grp, 0, HuSprCreate(anim, 0x32, 0xA));
    HuSprPosSet(grp, 0, -32.0f, 0.0f);
    HuSprColorSet(grp, 0, 0xFF, 0xFF, 0xFF);
    HuSprGrpMemberSet(grp, 1, HuSprCreate(anim, 0x32, 0xB));
    HuSprPosSet(grp, 1, 16.0f, 0.0f);
    HuSprColorSet(grp, 1, 0xFF, 0xFF, 0xFF);
    for (i = 0; i < 2; i++) {
        HuSprAttrSet(grp, i, 1);
        HuSprAttrSet(grp, i, 4);
    }
}

void fn_1_10C44(OMOBJ *obj)
{
    s32 rest;
    s16 grp;
    s32 i;
    M580ScoreWork *work = obj->data;
    s32 min;

    switch (work->timerState) {
        case 0:
            if (MgSeqModeGet() != 3) {
                break;
            }
            work->timerState++;
            work->timerAlpha = 0.0f;
            MgScoreWinDispSet(work->timerWin, 1);
            MgScoreDispOn(work->timerMin);
            MgScoreDispOn(work->timerSec);
            MgScoreDispOn(work->timerFrac);
            grp = work->timerGrp;
            for (i = 0; i < 2; i++) {
                HuSprAttrReset(grp, i, 4);
            }
        case 1:
            if ((work->timerAlpha += 0.1) < 1.0) {
                break;
            }
            work->timerState++;
            work->timerAlpha = 1.0f;
        case 2:
            if (MgSeqModeGet() != 5) {
                break;
            }
            work->timerState++;
        case 3:
            if ((work->time = work->time - 1) > 0) {
                break;
            }
            work->timerState++;
        case 4:
            if ((work->timerAlpha -= 0.1) <= 0.0) {
                work->timerState++;
                work->timerAlpha = 0.0f;
                MgScoreWinDispSet(work->timerWin, 0);
                MgScoreDispOff(work->timerMin);
                MgScoreDispOff(work->timerSec);
                MgScoreDispOff(work->timerFrac);
                grp = work->timerGrp;
                for (i = 0; i < 2; i++) {
                    HuSprAttrSet(grp, i, 4);
                }
            }
            break;
        case 5:
            break;
    }
    MgScoreWinTPLvlSet(work->timerWin, 0.7 * work->timerAlpha);
    MgScoreTPLvlSet(work->timerMin, work->timerAlpha);
    MgScoreTPLvlSet(work->timerSec, work->timerAlpha);
    MgScoreTPLvlSet(work->timerFrac, work->timerAlpha);
    grp = work->timerGrp;
    for (i = 0; i < 2; i++) {
        HuSprTPLvlSet(grp, i, work->timerAlpha);
    }
    rest = work->time;
    min = rest / 3600;
    rest -= min * 3600;
    MgScoreValueSet(work->timerMin, min);
    min = rest / 60;
    MgScoreValueSet(work->timerSec, min);
    min = rest % 60;
    MgScoreValueSet(work->timerFrac, (min * 100) / 60);
}

void fn_1_10F58(s32 side, s32 add)
{
    M580ScoreWork *work;
    s32 *value;

    if (MgSeqModeGet() == 5) {
        work = lbl_1_bss_250->data;
        value = &work->player[side].value;
        add = add + *value;
        if (add > 99) {
            add = 99;
        }
        *value = add;
        fn_1_10880(work->player[0].value, work->player[1].value, side);
    }
}

s32 fn_1_1100C(s32 side)
{
    OMOBJ *obj = lbl_1_bss_250;
    M580ScoreWork *work = obj->data;
    return work->player[side].value;
}

s32 fn_1_11044(void)
{
    return 0;
}

s32 fn_1_1104C(void)
{
    OMOBJ *obj = lbl_1_bss_250;
    M580ScoreWork *work = obj->data;

    if (MgSeqModeGet() == 6) {
        work->time = 0;
    }
    return work->time;
}

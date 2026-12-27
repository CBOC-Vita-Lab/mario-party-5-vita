#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/mg/score.h"
#include "string.h"

#include "REL/m510dll.h"

typedef struct M510ScorePos_s {
    float x;
    float y;
    s32 pad;
} M510ScorePos;

static M510ScorePos lbl_1_data_4D8[4] = {
    { 72.0f, 420.0f, 0 },
    { 216.0f, 420.0f, 0 },
    { 360.0f, 420.0f, 0 },
    { 504.0f, 420.0f, 0 },
};

// NONMATCHING: register swap (mgScore / spr)
void fn_1_CE04(M510Score *score, u16 type, s16 slot)
{
    s16 spr;
    MGSCORE *mgScore;
    M510ScorePos pos;

    memset(score, 0, 0x28);
    score->type = type;
    score->value = 0;
    score->slot = slot;
    if (type == 0) {
        score->winId = MgScoreWinCreate(0x70, 0x28);
        MgScoreWinDispSet(score->winId, 0);
        mgScore = MgScoreCreate(0x960031, -1, 1);
        score->mgScore = mgScore;
        MgScoreMaxDigitSet(mgScore, 2);
        MgScoreValueSet(mgScore, 0);
        MgScoreDispOff(mgScore);
        spr = espEntry(0x440033, 0, 0);
        score->espA = spr;
        espDrawNoSet(spr, 0);
        espDispOff(spr);
        spr = espEntry(0x960046, 0, 0);
        score->espB = spr;
        espDrawNoSet(spr, 0);
        espDispOff(spr);
        pos = lbl_1_data_4D8[slot];
        MgScoreWinPosSet(score->winId, pos.x, pos.y);
        MgScorePosSet(mgScore, 14.0f + pos.x, pos.y);
        espPosSet(score->espA, -32.0f + pos.x, pos.y);
        espPosSet(score->espB, -8.0f + pos.x, pos.y);
        return;
    }
    if (type == 1) {
        spr = MgScoreWinCreate(0x48, 0x28);
        score->winId = spr;
        MgScoreWinTPLvlSet(spr, 0.7f);
        MgScoreWinPosSet(spr, 524.0f, 60.0f);
        MgScoreWinDispSet(score->winId, 0);
        spr = espEntry(0x960045, 0, 0);
        score->espC = spr;
        espDrawNoSet(spr, 0);
        espPosSet(spr, 505.0f, 60.0f);
        espDispOff(spr);
        mgScore = MgScoreCreate(0x960030, -1, 1);
        score->mgScore = mgScore;
        MgScoreValueSet(mgScore, 0);
        MgScorePosSet(mgScore, 526.0f, 60.0f);
        MgScoreMaxDigitSet(mgScore, 2);
        MgScoreColorSet(mgScore, 0x42, 0xFF, 0x7A);
        MgScoreDispOff(mgScore);
        score->pulse = 0;
        score->scale = 1.0f;
        return;
    }
    spr = MgScoreWinCreate(0x40, 0x30);
    score->winId = spr;
    MgScoreWinTPLvlSet(spr, 0.7f);
    MgScoreWinPosSet(spr, 288.0f, 64.0f);
    MgScoreWinDispSet(score->winId, 0);
    mgScore = MgScoreCreate(0x960031, -1, 1);
    score->mgScore = mgScore;
    MgScoreValueSet(mgScore, 0);
    MgScorePosSet(mgScore, 278.0f, 64.0f);
    MgScoreMaxDigitSet(mgScore, 2);
    MgScoreDispOff(mgScore);
}

void fn_1_D1AC(M510Score *score)
{
    if (score->type == 0) {
        espKill(score->espB);
        espKill(score->espA);
        MgScoreKill(score->mgScore);
    } else if (score->type == 1) {
        espKill(score->espC);
        MgScoreKill(score->mgScore);
    } else {
        MgScoreKill(score->mgScore);
    }
    memset(score, 0, 0x28);
}

void fn_1_D234(M510Score *score)
{
    MgScoreValueSet(score->mgScore, score->value);
    if (score->pulse != 0 && score->type == 1) {
        if (score->scaleDir == 0) {
            if ((score->scale += 0.02f) >= 1.2f) {
                score->scale = 1.2f;
                score->scaleDir = 1;
            }
        } else {
            if ((score->scale -= 0.04f) <= 1.0f) {
                score->scale = 1.0f;
                score->scaleDir = 0;
            }
        }
    } else {
        score->scale = 1.0f;
    }
    MgScoreDigitScaleSet(score->mgScore, score->scale, score->scale);
    espScaleSet(score->espC, score->scale, score->scale);
}

void fn_1_D354(M510Score *score, s32 show)
{
    if (score->type == 0) {
        if (show != 0) {
            MgScoreWinDispSet(score->winId, 1);
            MgScoreDispOn(score->mgScore);
            espDispOn(score->espA);
            espDispOn(score->espB);
            return;
        }
        MgScoreWinDispSet(score->winId, 0);
        MgScoreDispOff(score->mgScore);
        espDispOff(score->espA);
        espDispOff(score->espB);
        return;
    }
    if (score->type == 1) {
        if (show != 0) {
            MgScoreWinDispSet(score->winId, 1);
            MgScoreDispOn(score->mgScore);
            espDispOn(score->espC);
            return;
        }
        MgScoreWinDispSet(score->winId, 0);
        MgScoreDispOff(score->mgScore);
        espDispOff(score->espC);
        return;
    }
    if (show != 0) {
        MgScoreWinDispSet(score->winId, 1);
        MgScoreDispOn(score->mgScore);
        return;
    }
    MgScoreWinDispSet(score->winId, 0);
    MgScoreDispOff(score->mgScore);
}

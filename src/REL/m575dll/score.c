#define _MATH_H
#include "game/esprite.h"
#include "game/gamemes.h"
#include "game/mg/score.h"
#include "string.h"

#include "REL/m575dll.h"

// NONMATCHING: last two espB calls use sprId reg in original (98.7%); using score->espB gets the reg order right
void fn_1_3A7C(M575Score *score, u16 arg1, volatile s32 arg2)
{
    s16 sprId;
    MGSCORE *mgScore;

    memset(score, 0, 0x14);
    score->unk0 = arg2;
    score->unk4 = arg1;
    score->value = 0;
    score->winId = MgScoreWinCreate(0x70, 0x28);
    MgScoreWinDispSet(score->winId, 0);
    mgScore = MgScoreCreate(0x960031, -1, 1);
    score->mgScore = mgScore;
    MgScoreMaxDigitSet(mgScore, 2);
    MgScoreValueSet(mgScore, 0);
    MgScoreDispOff(mgScore);
    sprId = espEntry(0x820019, 0, 0);
    score->espA = sprId;
    espDrawNoSet(sprId, 0);
    espDispOff(sprId);
    sprId = espEntry(0x960046, 0, 0);
    score->espB = sprId;
    espDrawNoSet(score->espB, 0);
    espDispOff(score->espB);
    if (arg1 == 0) {
        MgScoreWinPosSet(score->winId, 70.0f, 60.0f);
        MgScoreWinColorSet(score->winId, 0xFA, 0, 0x1E);
        MgScorePosSet(mgScore, 84.0f, 60.0f);
        espPosSet(score->espA, 38.0f, 60.0f);
        espPosSet(score->espB, 62.0f, 60.0f);
        return;
    }
    MgScoreWinPosSet(score->winId, 502.0f, 60.0f);
    MgScoreWinColorSet(score->winId, 0, 0x32, 0xFA);
    MgScorePosSet(mgScore, 516.0f, 60.0f);
    espPosSet(score->espA, 470.0f, 60.0f);
    espPosSet(score->espB, 494.0f, 60.0f);
}

void fn_1_3CD8(M575Score *score)
{
    espKill(score->espB);
    espKill(score->espA);
    MgScoreKill(score->mgScore);
    memset(score, 0, 0x14);
}

void fn_1_3D28(M575Score *score)
{
    MgScoreValueSet(score->mgScore, score->value);
}

void fn_1_3D5C(M575Score *score, volatile s32 arg1)
{
    if (arg1 != 0) {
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
}

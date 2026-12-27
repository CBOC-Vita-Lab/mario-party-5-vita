#include "REL/m562dll.h"

#include "game/data.h"
#include "game/memory.h"
#include "game/sprite.h"
#include "string.h"

void fn_1_23ECC(M562Gauge *gauge, s32 idx, s16 count, s32 right, M562Work *work);
void fn_1_24178(M562Gauge *gauge);
void fn_1_241EC(M562Gauge *gauge);

s32 lbl_1_data_BF0[16] = {
    0x960000, 0x960001, 0x960002, 0x960003, 0x960004, 0x960006, 0x960007, 0x960008,
    0x960009, 0x96000A, 0x96000B, 0x96000C, 0x96000D, 0x96000A, 0x96000A, 0x75006F,
};

void fn_1_23ECC(M562Gauge *gauge, s32 idx, s16 count, s32 right, M562Work *work)
{
    s32 i;
    s16 grpId;
    s16 spr;

    memset(gauge, 0, sizeof(M562Gauge));
    gauge->work = work;
    gauge->target = count;
    gauge->value = gauge->target * 5;
    gauge->show = 0;
    gauge->shown = 0;
    gauge->baseAnim = HuSprAnimRead(HuDataSelHeapReadNum(lbl_1_data_BF0[idx], 0x10000000, HEAP_MODEL));
    gauge->iconAnim = HuSprAnimRead(HuDataSelHeapReadNum(0x75006E, 0x10000000, HEAP_MODEL));
    grpId = HuSprGrpCreate(11);
    gauge->grpId = grpId;
    if (right == 0) {
        HuSprGrpPosSet(grpId, 32.0f, 112.0f);
    } else {
        HuSprGrpPosSet(grpId, 544.0f, 112.0f);
    }
    spr = HuSprCreate(gauge->baseAnim, 10, 0);
    gauge->baseSpr = spr;
    HuSprGrpMemberSet(grpId, 0, spr);
    HuSprPosSet(grpId, 0, 0.0f, 0.0f);
    HuSprScaleSet(grpId, 0, 0.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        spr = HuSprCreate(gauge->iconAnim, 10, 0);
        gauge->iconSpr[i] = spr;
        HuSprGrpMemberSet(grpId, i + 1, spr);
        HuSprPosSet(grpId, i + 1, 0.0f, 32.0f + 24.0f * i);
        HuSprBankSet(grpId, i + 1, 0);
        HuSprScaleSet(grpId, i + 1, 0.0f, 0.0f);
        if (i >= count) {
            HuSprScaleSet(grpId, i + 1, 0.0f, 0.0f);
        }
    }
}

void fn_1_24178(M562Gauge *gauge)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        HuSprKill(gauge->iconSpr[i]);
    }
    HuSprKill(gauge->baseSpr);
    HuSprGrpKill(gauge->grpId);
    memset(gauge, 0, sizeof(M562Gauge));
}

void fn_1_241EC(M562Gauge *gauge)
{
    M562Work *work = gauge->work;
    s32 a;
    s32 b;
    s32 i;

    if (gauge->target > 10) {
        a = 10;
    } else {
        if (gauge->target < 0) {
            b = 0;
        } else {
            b = gauge->target;
        }
        a = b;
    }
    gauge->target = a;
    if (gauge->show != 0 && gauge->shown == 0) {
        HuSprScaleSet(gauge->grpId, 0, 1.0f, 1.0f);
        gauge->shown = 1;
    } else if (gauge->show == 0 && gauge->shown != 0) {
        for (i = 0; i < 11; i++) {
            HuSprScaleSet(gauge->grpId, i, 0.0f, 0.0f);
        }
        gauge->shown = 0;
    }
    if (gauge->shown != 0) {
        for (i = 0; i < 10; i++) {
            if (i >= (gauge->value + 4) / 5) {
                HuSprScaleSet(gauge->grpId, i + 1, 0.0f, 0.0f);
            } else {
                HuSprScaleSet(gauge->grpId, i + 1, 0.5f, 0.5f);
                if (i < gauge->value / 5) {
                    HuSprBankSet(gauge->grpId, i + 1, 0);
                } else {
                    HuSprBankSet(gauge->grpId, i + 1, 4 - gauge->value % 5);
                }
            }
        }
        if (work->frameCnt % 2 == 0) {
            if (gauge->value < gauge->target * 5) {
                gauge->value++;
                return;
            }
            if (gauge->value > gauge->target * 5) {
                gauge->value--;
            }
        }
    }
}

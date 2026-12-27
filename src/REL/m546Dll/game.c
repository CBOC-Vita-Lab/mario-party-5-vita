#include "REL/m546Dll.h"

#include "game/audio.h"
#include "game/charman.h"
#include "game/data.h"
#include "game/flag.h"
#include "game/frand.h"
#include "game/gamework.h"
#include "game/hu3d.h"
#include "game/memory.h"
#include "game/object.h"
#include "game/pad.h"
#include "game/sprite.h"
#include "game/mg/seqman.h"
#include "game/mg/timer.h"
#include "dolphin/mtx.h"
#include "math.h"
#include "string.h"

void fn_1_C2A4(void);

void fn_1_7190(void);
s16 fn_1_743C(s16 arg0);
s16 fn_1_765C(s16 arg0);
void fn_1_7C60(s16 arg0);
s16 fn_1_7D70(s16 arg0);
s16 fn_1_8750(s16 arg0);
s16 fn_1_8CE4(s16 arg0);
s16 fn_1_9044(void);
s16 fn_1_9178(void);
s32 fn_1_9250(s16 arg0);
s32 fn_1_9920(s16 arg0);
s32 fn_1_9B7C(s16 arg0);
void fn_1_9F78(void);
s16 fn_1_A0BC(s16 arg0, s8 arg1);
s16 fn_1_A2E4(s16 arg0, f32 farg0);
s32 fn_1_A4EC(void);
s32 fn_1_AC58(void);
void fn_1_AE14(s16 arg0);

// Per-character data (stride 8): x and z offsets.
f32 lbl_1_data_450[0xD][2] = {
    { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f },
    { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f },
    { 34.0f, -42.0f }, { 34.0f, -42.0f }, { 34.0f, -42.0f },
};
f32 lbl_1_data_4B8[3] = { 34.0f, 0.0f, 60.0f };
f32 lbl_1_data_4C4 = 50.0f;

M546Work *lbl_1_bss_15288;
s32 lbl_1_bss_15290;
s32 lbl_1_bss_15294;

#define MODELS (lbl_1_bss_15288->models)

s32 fn_1_58D0(M546Work *work)
{
    s32 ret;
    s16 var_r26;
    s16 var_r28;
    s16 var_r29;
    s16 var_r30;
    s16 var_r31;

    ret = 1;
    memset(&lbl_1_bss_14C40, 0, 0x98);
    memset(lbl_1_bss_14B60, 0, 0xE0);
    memset(&lbl_1_bss_14AB8, 0, 0xA8);
    memset(&lbl_1_bss_14A10, 0, 0xA8);
    memset(lbl_1_bss_1F0, 0, 0x14820);
    memset(lbl_1_bss_4C, 0, 0x1A4);
    lbl_1_bss_15288 = work;
    for (var_r31 = 0; var_r31 < 7; var_r31++) {
        lbl_1_bss_14C40.fxOn[var_r31] = -1;
    }
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        lbl_1_bss_14B60[var_r31].col = 0;
    }
    lbl_1_bss_14B60[0].scale.x = 1.0f;
    lbl_1_bss_14B60[0].scale.y = 1.0f;
    lbl_1_bss_14B60[0].scale.z = 1.0f;
    lbl_1_bss_14B60[1].scale.x = 1.0f;
    lbl_1_bss_14B60[1].scale.y = 1.0f;
    lbl_1_bss_14B60[1].scale.z = 1.0f;
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        lbl_1_bss_14B60[var_r31].hook = (s32) CharModelItemHookGet(lbl_1_bss_15288->pl[var_r31].charNo, 1, 0);
    }
    lbl_1_bss_14C40.f46 = frandmod(4);
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        if (lbl_1_bss_15288->pl[var_r31].dif != 0) {
            lbl_1_bss_14B60[var_r31].f68 = frandmod(4) + 1;
            lbl_1_bss_14B60[var_r31].f6A = frandmod(0x2D) + 0x32;
        }
    }
    for (var_r31 = 0; var_r31 < 3; var_r31++) {
        lbl_1_bss_14C40.order[var_r31] = -1;
    }
    for (var_r31 = 0; var_r31 < 3; var_r31++) {
        do {
            lbl_1_bss_14C40.order[var_r31] = frandmod(3);
            var_r30 = 0;
            var_r29 = 0;
            for (; var_r30 < 3; var_r30++) {
                if (lbl_1_bss_14C40.order[var_r31] == lbl_1_bss_14C40.order[var_r30]) {
                    var_r29++;
                }
            }
        } while (var_r29 > 1);
        if (lbl_1_bss_14C40.order[var_r31] == 0) {
            var_r28 = var_r31;
        }
        if (lbl_1_bss_14C40.order[var_r31] == 2) {
            var_r26 = var_r31;
        }
    }
    MODELS[0].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[4], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MODELS[0].modelId, 1);
    Hu3DModelCameraSet(MODELS[0].modelId, 1);
    Hu3DModelLayerSet(MODELS[0].modelId, 1);
    MODELS[0].pos.x = -300.0f + (300.0f * (f32) var_r28);
    MODELS[0].pos.y = 1000.0f;
    MODELS[0].pos.z = 0.0f;
    MODELS[0].rot.x = 0.0f;
    MODELS[0].rot.y = 0.0f;
    MODELS[0].rot.z = 0.0f;
    MODELS[11].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[7], HU_MEMNUM_OVL, HEAP_MODEL));
    Hu3DModelAttrSet(MODELS[11].modelId, 9);
    Hu3DModelCameraSet(MODELS[11].modelId, 1);
    Hu3DModelLayerSet(MODELS[11].modelId, 6);
    MODELS[11].pos.x = -300.0f + (300.0f * (f32) var_r28);
    MODELS[11].pos.y = 1000.0f;
    MODELS[11].pos.z = 0.0f;
    MODELS[11].rot.x = 0.0f;
    MODELS[11].rot.y = 0.0f;
    MODELS[11].rot.z = 0.0f;
    Hu3DModelShadowSet(MODELS[11].modelId);
    Hu3DModelShadowDispOff(MODELS[11].modelId);
    Hu3DModelAttrReset(MODELS[11].modelId, 1);
    lbl_1_bss_14C40.f48 = 0.0f;
    Hu3DModelTPLvlSet(MODELS[11].modelId, lbl_1_bss_14C40.f48);
    var_r31 = 1;
    var_r30 = 0;
    for (; var_r31 <= 3; var_r31++, var_r30++) {
        MODELS[var_r31].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[5], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODELS[var_r31].modelId, 1);
        Hu3DModelCameraSet(MODELS[var_r31].modelId, 1);
        Hu3DModelLayerSet(MODELS[var_r31].modelId, 1);
        MODELS[var_r31].pos.x = -300.0f + (300.0f * (f32) var_r30);
        MODELS[var_r31].pos.y = 1000.0f;
        MODELS[var_r31].pos.z = 0.0f;
        MODELS[var_r31].rot.x = 0.0f;
        MODELS[var_r31].rot.y = 0.0f;
        MODELS[var_r31].rot.z = 0.0f;
        Hu3DModelAttrReset(MODELS[var_r31].modelId, 1);
    }
    var_r31 = 0xC;
    var_r30 = 0;
    for (; var_r31 <= 0xE; var_r31++, var_r30++) {
        MODELS[var_r31].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[8], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODELS[var_r31].modelId, 9);
        Hu3DModelCameraSet(MODELS[var_r31].modelId, 1);
        Hu3DModelLayerSet(MODELS[var_r31].modelId, 2);
        MODELS[var_r31].pos.x = -300.0f + (300.0f * (f32) var_r30);
        MODELS[var_r31].pos.y = 101.0f;
        MODELS[var_r31].pos.z = 0.0f;
        MODELS[var_r31].rot.x = 0.0f;
        MODELS[var_r31].rot.y = 0.0f;
        MODELS[var_r31].rot.z = 0.0f;
        Hu3DModelShadowSet(MODELS[var_r31].modelId);
        Hu3DModelShadowDispOn(MODELS[var_r31].modelId);
        Hu3DModelAttrReset(MODELS[var_r31].modelId, 1);
        Hu3DModelTPLvlSet(MODELS[var_r31].modelId, 0.0f);
        lbl_1_bss_14C40.fl4C[var_r30] = 0.0f;
    }
    var_r31 = 8;
    var_r30 = 0;
    for (; var_r31 <= 0xA; var_r31++, var_r30++) {
        MODELS[var_r31].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[6], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODELS[var_r31].modelId, 0x40000001);
        Hu3DModelCameraSet(MODELS[var_r31].modelId, 1);
        Hu3DModelLayerSet(MODELS[var_r31].modelId, 1);
        MODELS[var_r31].pos.x = -50.0f + (50.0f * (f32) var_r30);
        MODELS[var_r31].pos.y = 700.0f;
        MODELS[var_r31].pos.z = -42.0f;
        MODELS[var_r31].rot.x = 0.0f;
        MODELS[var_r31].rot.y = 0.0f;
        MODELS[var_r31].rot.z = 0.0f;
        Hu3DModelAttrReset(MODELS[var_r31].modelId, 1);
        lbl_1_bss_14C40.fl34[var_r30] = 0.0f;
        Hu3DModelTPLvlSet(MODELS[var_r31].modelId, lbl_1_bss_14C40.fl34[var_r30]);
        Hu3DMotionTimeSet(MODELS[var_r31].modelId, 20.0f * (f32) var_r30);
    }
    var_r31 = 4;
    var_r30 = 0;
    for (; var_r31 <= 7; var_r31++, var_r30++) {
        MODELS[var_r31].modelId = Hu3DModelCreate(HuDataSelHeapReadNum(lbl_1_bss_15288->data[var_r30], HU_MEMNUM_OVL, HEAP_MODEL));
        Hu3DModelAttrSet(MODELS[var_r31].modelId, 1);
        MODELS[var_r31].pos.x = -300.0f + (300.0f * (f32) var_r26);
        MODELS[var_r31].pos.y = 1000.0f;
        MODELS[var_r31].pos.z = 0.0f;
    }
    for (var_r31 = 0; var_r31 < 2; var_r31++) {
        MODELS[var_r31 + 0x1B].pos.x = -150.0f + (300.0f * (f32) var_r31) + lbl_1_data_4B8[0];
        MODELS[var_r31 + 0x1B].pos.y = 100.0f;
        MODELS[var_r31 + 0x1B].pos.z = -200.0f;
    }
    fn_1_7190();
    fn_1_19DC();
    return ret;
}

s32 fn_1_6A90(void)
{
    s32 ret;

    ret = 0;
    fn_1_A4EC();
    fn_1_7190();
    return ret;
}

s32 fn_1_6AC4(void)
{
    s32 ret;

    ret = 1;
    lbl_1_bss_14C40.f00 = 0;
    if (lbl_1_bss_14C40.f5C == 0) {
        fn_1_557C();
        lbl_1_bss_14C40.f5C = 1;
    }
    fn_1_7190();
    return ret;
}

s32 fn_1_6B2C(void)
{
    s32 plIdx;
    s16 i;
    s32 ret;
    s32 allDone;

    ret = 0;
    allDone = 1;
    switch (lbl_1_bss_15288->phase) {
        case 0:
            for (i = 0; i < 2; i++) {
                allDone *= fn_1_743C(i);
            }
            if (allDone != 0) {
                lbl_1_bss_14B60[0].sub = 0;
                lbl_1_bss_14B60[1].sub = 0;
                lbl_1_bss_15288->phase = 1;
            }
            break;
        case 1:
            if (fn_1_9044() != 0) {
                lbl_1_bss_15288->phase = 2;
            }
            break;
        case 2:
            MgSeqWinnerSet(lbl_1_bss_15288->pl[lbl_1_bss_14C40.f42].charNo, -1, -1, -1);
            plIdx = lbl_1_bss_15288->pl[lbl_1_bss_14C40.f42].plIdx;
            if (_CheckFlag(0x1000F) == 0) {
                GwPlayer[plIdx].mgCoinBonus = 0xA;
            }
            lbl_1_bss_14C40.f5C = 0;
            ret = 1;
            break;
    }
    fn_1_7190();
    return ret;
}

s32 fn_1_6CD4(void)
{
    s32 ret;

    ret = 0;
    if (lbl_1_bss_14C40.f5C == 0) {
        lbl_1_bss_14C40.f5C = 1;
    }
    return ret;
}

s16 fn_1_6D14(void)
{
    s16 ret;

    ret = 0;
    ret = fn_1_AC58();
    fn_1_7190();
    return ret;
}

s32 fn_1_6D4C(void)
{
    s32 ret;
    M546Anim *anim;

    ret = 0;
    if (lbl_1_bss_14C40.f02 == 0) {
        anim = &lbl_1_bss_15288->anim[lbl_1_bss_14C40.f42];
        anim->attrReset = 0x40000013;
        anim->motNo = 7;
        anim->speed = 1.0f;
        anim->time = 0.0f;
        anim->attr = 0;
        anim = &lbl_1_bss_15288->anim[lbl_1_bss_14C40.f44];
        anim->attrReset = 0x40000001;
        anim->motNo = 8;
        anim->speed = 1.0f;
        anim->time = 0.0f;
        anim->attr = 0;
        lbl_1_bss_14C40.f02 = 1;
    }
    fn_1_7190();
    CharModelVoicePanSet(lbl_1_bss_15288->pl[lbl_1_bss_14C40.f42].charNo, 0x40);
    return ret;
}

s32 fn_1_6E94(void)
{
    s32 ret;

    ret = 1;
    fn_1_7190();
    return ret;
}

s32 fn_1_6EC4(void)
{
    s32 ret;

    ret = 1;
    fn_1_58B0();
    if (lbl_1_bss_14AB8.active != 0) {
        fn_1_301C();
    }
    if (lbl_1_bss_14A10.active != 0) {
        fn_1_4010();
    }
    return ret;
}

void fn_1_6F24(void)
{
    HU3DMODEL *model1;
    HU3DMODEL *model2;
    f32 temp;
    s16 pan;
    s16 i;

    model1 = &Hu3DData[MODELS[27].modelId];
    model2 = &Hu3DData[MODELS[28].modelId];
    for (i = 0; i < 0x1D; i++) {
        if (i != 4 && i != 5 && i != 6 && i != 7) {
            Hu3DModelPosSet(MODELS[i].modelId, MODELS[i].pos.x, MODELS[i].pos.y, MODELS[i].pos.z);
            Hu3DModelRotSet(MODELS[i].modelId, MODELS[i].rot.x, MODELS[i].rot.y, MODELS[i].rot.z);
        }
    }
    temp = 0.10666667f * model1->pos.x;
    pan = 64.0f + temp;
    CharModelVoicePanSet(lbl_1_bss_15288->pl[0].charNo, pan);
    temp = 0.10666667f * model2->pos.x;
    pan = 64.0f + temp;
    CharModelVoicePanSet(lbl_1_bss_15288->pl[1].charNo, pan);
}

void fn_1_7190(void)
{
    HU3DMODEL *model2;
    HU3DMODEL *model1;
    f32 temp;
    s16 pan;
    s16 i;

    if (lbl_1_bss_14AB8.active != 0) {
        fn_1_38A0();
    }
    if (lbl_1_bss_14A10.active != 0) {
        fn_1_487C();
    }
    model1 = &Hu3DData[MODELS[27].modelId];
    model2 = &Hu3DData[MODELS[28].modelId];
    for (i = 0; i < 0x1D; i++) {
        if (i != 4 && i != 5 && i != 6 && i != 7) {
            Hu3DModelPosSet(MODELS[i].modelId, MODELS[i].pos.x, MODELS[i].pos.y, MODELS[i].pos.z);
            Hu3DModelRotSet(MODELS[i].modelId, MODELS[i].rot.x, MODELS[i].rot.y, MODELS[i].rot.z);
        }
    }
    temp = 0.10666667f * model1->pos.x;
    pan = 64.0f + temp;
    CharModelVoicePanSet(lbl_1_bss_15288->pl[0].charNo, pan);
    temp = 0.10666667f * model2->pos.x;
    pan = 64.0f + temp;
    CharModelVoicePanSet(lbl_1_bss_15288->pl[1].charNo, pan);
    fn_1_884(0);
    fn_1_102C();
    fn_1_1434();
}

s16 fn_1_743C(s16 arg0)
{
    s16 ret;

    ret = 0;
    switch (lbl_1_bss_14B60[arg0].state) {
        case 0:
            if (lbl_1_bss_14C40.f40 == arg0 && fn_1_765C(arg0) != 0) {
                lbl_1_bss_14B60[arg0].state = 1;
            }
            break;
        case 1:
            if (fn_1_7D70(arg0) != 0) {
                lbl_1_bss_14B60[arg0].state = 2;
            }
            break;
        case 2:
            if (fn_1_8750(arg0) != 0) {
                lbl_1_bss_14B60[arg0].state = 3;
            }
            break;
        case 3:
            if (arg0 == 0) {
                lbl_1_bss_14C40.f40 = 1;
            } else if (arg0 == 1) {
                lbl_1_bss_14B60[0].state = 4;
                lbl_1_bss_14B60[1].state = 4;
                fn_1_9F78();
                fn_1_56EC(0, 0x7F, (s16) ((lbl_1_bss_14C40.f28 << 5) + 0x40));
            }
            break;
        case 4:
            if (arg0 == 0 && fn_1_A0BC(1, (s8) lbl_1_bss_14C40.f28) != 0) {
                lbl_1_bss_14B60[0].state = 5;
                lbl_1_bss_14B60[1].state = 5;
            }
            break;
        case 5:
            if (fn_1_8CE4(arg0) != 0) {
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_765C(s16 arg0)
{
    M546Anim *anim;
    s16 ret;
    s8 mdl;

    anim = &lbl_1_bss_15288->anim[arg0];
    ret = 0;
    mdl = arg0 + 0x1B;
    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            lbl_1_bss_14B60[arg0].baseX = lbl_1_data_4B8[0];
            if (arg0 == 0) {
                lbl_1_bss_14B60[arg0].ang1 = 180.0f;
            } else if (lbl_1_bss_14B60[0].col == 0) {
                lbl_1_bss_14B60[arg0].ang1 = 180.0f;
                lbl_1_bss_14B60[arg0].baseX += 300.0f;
                lbl_1_bss_14B60[arg0].col = 1;
            } else {
                lbl_1_bss_14B60[arg0].ang1 = 0.0f;
            }
            lbl_1_bss_14B60[arg0].sub = 1;
            break;
        case 1:
            MODELS[mdl].pos.x = lbl_1_bss_14B60[arg0].baseX + (150.0 * cos(3.141592653589793 * lbl_1_bss_14B60[arg0].ang1 / 180.0));
            MODELS[mdl].pos.z = -200.0 + ((200.0f + lbl_1_data_4B8[2]) * sin(3.141592653589793 * lbl_1_bss_14B60[arg0].ang1 / 180.0));
            if (arg0 == 0 || lbl_1_bss_14B60[0].col == 0) {
                lbl_1_bss_14B60[arg0].ang1 -= 1.8f;
                MODELS[mdl].rot.y += 1.0f;
            } else {
                lbl_1_bss_14B60[arg0].ang1 += 1.8f;
                MODELS[mdl].rot.y -= 1.0f;
            }
            fn_1_A2E4(arg0, 60.0f);
            if (lbl_1_bss_14B60[arg0].timer++ >= 0x32) {
                MODELS[mdl].pos.x = lbl_1_bss_14B60[arg0].baseX;
                MODELS[mdl].pos.z = lbl_1_data_4B8[2];
                lbl_1_bss_14B60[arg0].sub = 2;
            }
            break;
        case 2:
            if (arg0 == 0 || lbl_1_bss_14B60[0].col == 0) {
                MODELS[mdl].rot.y -= 5.0f;
            } else {
                MODELS[mdl].rot.y += 5.0f;
            }
            if (fn_1_A2E4(arg0, 60.0f) != 0) {
                MODELS[mdl].rot.y = 0.0f;
                lbl_1_bss_14B60[arg0].sub = 3;
            }
            break;
        case 3:
            lbl_1_bss_14C40.timer = (s32) fn_1_18DC(0, 0xA, 0, 292.0f, 64.0f);
            fn_1_1950((MGTIMER *) lbl_1_bss_14C40.timer);
            lbl_1_bss_14B60[arg0].sub = 0;
            lbl_1_bss_14B60[arg0].timer = 0;
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_7C60(s16 arg0)
{
    s16 temp;

    if (fn_1_197C((MGTIMER *) lbl_1_bss_14C40.timer) != 0) {
        if (arg0 == 1 && lbl_1_bss_14B60[0].col == lbl_1_bss_14B60[1].col) {
            do {
                temp = frandmod(3) - 1;
            } while (lbl_1_bss_14B60[0].col == temp);
            if (lbl_1_bss_14B60[1].col > temp) {
                lbl_1_bss_15288->pl[1].stkX = -1;
                return;
            }
            lbl_1_bss_15288->pl[1].stkX = 1;
            return;
        }
        lbl_1_bss_15288->pl[arg0].btnDown = 0x100;
    }
}

s16 fn_1_7D70(s16 arg0)
{
    f32 frames;
    s16 ret;
    s8 mdl;
    s8 moved;
    u8 stick;

    ret = 0;
    mdl = arg0 + 0x1B;
    moved = 0;
    frames = 10.0f;
    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            fn_1_AE14(arg0);
            fn_1_7C60(arg0);
            stick = *(u8 *) &lbl_1_bss_15288->pl[arg0].stkX;
            if ((lbl_1_bss_15288->pl[arg0].btnDown & 0x100) == 0) {
                lbl_1_bss_14B60[arg0].startPos = MODELS[mdl].pos;
                lbl_1_bss_14B60[arg0].endPos = MODELS[mdl].pos;
                lbl_1_bss_14B60[arg0].startRot = MODELS[mdl].rot;
                if ((s8) stick < 0 && lbl_1_bss_14B60[arg0].col != -1) {
                    if (arg0 == 0 || lbl_1_bss_14B60[0].col != lbl_1_bss_14B60[arg0].col - 1) {
                        lbl_1_bss_14B60[arg0].endRot.y = -90.0f;
                        lbl_1_bss_14B60[arg0].endPos.x -= 300.0f;
                        lbl_1_bss_14B60[arg0].f10 = 50.0f;
                        lbl_1_bss_14B60[arg0].col -= 1;
                        moved = 1;
                    } else if (lbl_1_bss_14B60[arg0].col == 1) {
                        lbl_1_bss_14B60[arg0].endRot.y = -90.0f;
                        lbl_1_bss_14B60[arg0].endPos.x -= 600.0f;
                        lbl_1_bss_14B60[arg0].f10 = 100.0f;
                        lbl_1_bss_14B60[arg0].col = -1;
                        moved = 1;
                    }
                }
                if ((s8) stick > 0 && lbl_1_bss_14B60[arg0].col != 1) {
                    if (arg0 == 0 || lbl_1_bss_14B60[0].col != lbl_1_bss_14B60[arg0].col + 1) {
                        lbl_1_bss_14B60[arg0].endRot.y = 90.0f;
                        lbl_1_bss_14B60[arg0].endPos.x += 300.0f;
                        lbl_1_bss_14B60[arg0].f10 = 50.0f;
                        lbl_1_bss_14B60[arg0].col += 1;
                        moved = 1;
                    } else if (lbl_1_bss_14B60[arg0].col == -1) {
                        lbl_1_bss_14B60[arg0].endRot.y = 90.0f;
                        lbl_1_bss_14B60[arg0].endPos.x += 600.0f;
                        lbl_1_bss_14B60[arg0].f10 = 100.0f;
                        lbl_1_bss_14B60[arg0].col = 1;
                        moved = 1;
                    }
                }
                if (moved != 0) {
                    lbl_1_bss_14B60[arg0].sub = 1;
                }
            } else if (arg0 == 0 || (arg0 == 1 && lbl_1_bss_14B60[0].col != lbl_1_bss_14B60[1].col)) {
                lbl_1_bss_14B60[arg0].sub = 0;
                ret = 1;
            }
            break;
        case 1:
            fn_1_A2E4(arg0, 5.0f + lbl_1_bss_14B60[arg0].f10);
            fn_1_17BC(&MODELS[mdl].pos.x, lbl_1_bss_14B60[arg0].f10, lbl_1_bss_14B60[arg0].startPos.x, lbl_1_bss_14B60[arg0].endPos.x);
            if (fn_1_17BC(&MODELS[mdl].rot.y, frames, lbl_1_bss_14B60[arg0].startRot.y, lbl_1_bss_14B60[arg0].endRot.y) == 0) {
                lbl_1_bss_14B60[arg0].sub = 2;
            }
            break;
        case 2:
            fn_1_A2E4(arg0, 5.0f + lbl_1_bss_14B60[arg0].f10);
            if ((f32) fn_1_17BC(&MODELS[mdl].pos.x, lbl_1_bss_14B60[arg0].f10, lbl_1_bss_14B60[arg0].startPos.x, lbl_1_bss_14B60[arg0].endPos.x) <= frames - frames * 0.5f) {
                lbl_1_bss_14B60[arg0].sub = 3;
            }
            break;
        case 3:
            fn_1_17BC(&MODELS[mdl].pos.x, lbl_1_bss_14B60[arg0].f10, lbl_1_bss_14B60[arg0].startPos.x, lbl_1_bss_14B60[arg0].endPos.x);
            fn_1_17BC(&MODELS[mdl].rot.y, frames, lbl_1_bss_14B60[arg0].endRot.y, 0.0f);
            if (fn_1_A2E4(arg0, 5.0f + lbl_1_bss_14B60[arg0].f10) != 0) {
                lbl_1_bss_14B60[arg0].sub = 0;
            }
            break;
    }
    return ret;
}

s16 fn_1_8750(s16 arg0)
{
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_f28;
    M546Anim *anim;
    s16 ret;
    s8 mdl;

    anim = &lbl_1_bss_15288->anim[arg0];
    ret = 0;
    mdl = arg0 + 0x1B;
    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            fn_1_19A4((MGTIMER *) lbl_1_bss_14C40.timer);
            lbl_1_bss_14B60[arg0].ang1 = 90.0f;
            lbl_1_bss_14B60[arg0].ang2 = 90.0f;
            lbl_1_bss_14B60[arg0].sub = 1;
            break;
        case 1:
            temp_f29 = lbl_1_data_4C4;
            temp_f31 = lbl_1_data_450[lbl_1_bss_15288->pl[arg0].charNo][0] + (300.0f * (f32) lbl_1_bss_14B60[arg0].col);
            temp_f28 = lbl_1_data_4B8[2] - lbl_1_data_450[lbl_1_bss_15288->pl[arg0].charNo][1];
            temp_f30 = lbl_1_data_450[lbl_1_bss_15288->pl[arg0].charNo][1];
            MODELS[mdl].pos.x = temp_f31 + (temp_f29 * cos(3.141592653589793 * lbl_1_bss_14B60[arg0].ang2 / 180.0));
            MODELS[mdl].pos.z = temp_f30 + (temp_f28 * sin(3.141592653589793 * lbl_1_bss_14B60[arg0].ang1 / 180.0));
            lbl_1_bss_14B60[arg0].ang1 -= 3.375f;
            lbl_1_bss_14B60[arg0].ang2 -= 2.25f;
            MODELS[mdl].rot.y += 4.5f;
            if (fn_1_A2E4(arg0, 80.0f) != 0) {
                MODELS[mdl].pos.x = lbl_1_data_450[lbl_1_bss_15288->pl[arg0].charNo][0] + (300.0f * (f32) lbl_1_bss_14B60[arg0].col);
                MODELS[mdl].pos.z = lbl_1_data_450[lbl_1_bss_15288->pl[arg0].charNo][1];
                MODELS[mdl].rot.y = 0.0f;
                lbl_1_bss_14B60[arg0].sub = 2;
            }
            break;
        case 2:
            anim->shiftState = 1;
            anim->shiftMot = 5;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 16.0f;
            anim->shiftAttr = 0x40000001;
            lbl_1_bss_14B60[arg0].sub = 3;
            break;
        case 3:
            lbl_1_bss_14B60[arg0].sub = 0;
            ret = 1;
            break;
    }
    return ret;
}

s16 fn_1_8CE4(s16 arg0)
{
    M546Anim *anim;
    s16 pan;
    s16 ret;

    anim = &lbl_1_bss_15288->anim[arg0];
    ret = 0;
    {
        switch (lbl_1_bss_14B60[arg0].sub) {
            case 0:
                lbl_1_bss_14B60[arg0].timer = 0;
                lbl_1_bss_14B60[arg0].sub = 1;
                break;
            case 1:
                if (lbl_1_bss_14B60[arg0].timer++ >= 0x78) {
                    pan = (lbl_1_bss_14B60[arg0].col << 5) + 0x40;
                    fn_1_56EC(1, 0x7F, pan);
                    fn_1_55AC(1, 0x3E8);
                    anim->attrReset = 0x40000001;
                    anim->shiftState = 1;
                    anim->shiftMot = 6;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 4.0f;
                    anim->shiftAttr = 0;
                    lbl_1_bss_14B60[arg0].sub = 2;
                }
                break;
            case 2:
                if (anim->shiftState == 3) {
                    lbl_1_bss_14B60[arg0].sub = 3;
                }
                break;
            case 3:
                if (fn_1_A0BC(3, (s8) lbl_1_bss_14B60[arg0].col) != 0) {
                    lbl_1_bss_14B60[arg0].sub = 4;
                }
                break;
            case 4:
                if (fn_1_A0BC(4, (s8) lbl_1_bss_14B60[arg0].col) != 0) {
                    lbl_1_bss_14B60[arg0].sub = 5;
                }
                break;
            case 5:
                if (lbl_1_bss_14B60[arg0].timer++ >= 0x1E) {
                    anim->shiftState = 1;
                    anim->shiftMot = 0;
                    anim->shiftSpeed = 0.0f;
                    anim->shiftLen = 20.0f;
                    anim->shiftAttr = 0x40000001;
                    fn_1_56EC(0, 0x7F, (s16) ((lbl_1_bss_14B60[arg0].col << 5) + 0x40));
                    lbl_1_bss_14B60[arg0].sub = 6;
                }
                break;
            case 6:
                if (fn_1_A0BC(2, (s8) lbl_1_bss_14B60[arg0].col) != 0) {
                    ret = 1;
                }
                break;
        }
    }
    return ret;
}

s16 fn_1_9044(void)
{
    s16 sp8;
    s16 ret;

    ret = 0;
    sp8 = 0;
    switch (lbl_1_bss_15288->phase2) {
        case 0:
            lbl_1_bss_14B60[0].timer = 0;
            lbl_1_bss_14B60[1].timer = 0;
            lbl_1_bss_14C40.f46 = 0xA;
            if (lbl_1_bss_14C40.f46 == 0) {
                lbl_1_bss_14C40.f46 = 0xB4;
            }
            lbl_1_bss_15288->phase2 = 1;
            break;
        case 1:
            if (lbl_1_bss_14C40.f46-- <= 0) {
                lbl_1_bss_15288->phase2 = 2;
            }
            break;
        case 2:
            if (fn_1_9178() != 0) {
                lbl_1_bss_15288->phase2 = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s16 fn_1_9178(void)
{
    s16 i;
    s16 ret;

    ret = 1;
    for (i = 0; i < 2; i++) {
        switch (lbl_1_bss_14C40.order[lbl_1_bss_14B60[i].col + 1]) {
            case 0:
                ret *= fn_1_9250(i);
                break;
            case 1:
                ret *= fn_1_9920(i);
                break;
            case 2:
                ret *= fn_1_9B7C(i);
                break;
        }
    }
    return ret;
}

s32 fn_1_9250(s16 arg0)
{
    s32 ret = 0;
    s8 mdl = arg0 + 0x1B;
    f32 arr[13] = { 150.0f, 170.0f, 188.0f, 169.0f, 164.0f, 180.0f, 210.0f, 150.0f, 150.0f, 150.0f, 150.0f, 150.0f, 150.0f };

    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            lbl_1_bss_14C40.f2C = -8.259f;
            fn_1_56EC(2, 0x7F, (s16) ((lbl_1_bss_14B60[arg0].col << 5) + 0x40));
            lbl_1_bss_14B60[arg0].timer = 0;
            lbl_1_bss_14B60[arg0].sub = 1;
            break;
        case 1:
            if (lbl_1_bss_14B60[arg0].timer++ >= 0x3C) {
                lbl_1_bss_14B60[arg0].timer = 0;
                lbl_1_bss_14B60[arg0].sub = 2;
            }
            break;
        case 2:
            Hu3DModelAttrReset(MODELS[0].modelId, 1);
            Hu3DModelShadowDispOn(MODELS[11].modelId);
            MODELS[0].pos.x = MODELS[mdl].pos.x;
            MODELS[0].pos.y = 1000.0f;
            MODELS[0].pos.z = MODELS[mdl].pos.z;
            MODELS[11].pos = MODELS[0].pos;
            MODELS[11].pos.y = 101.0f;
            lbl_1_bss_14B60[arg0].sub = 3;
            break;
        case 3:
            lbl_1_bss_14C40.f2C -= 0.753f;
            MODELS[0].pos.y += lbl_1_bss_14C40.f2C;
            if (MODELS[0].pos.y <= 100.0f) {
                MODELS[0].pos.y = 100.0f;
                fn_1_1F4C(&MODELS[0].pos);
                fn_1_5804(2);
                fn_1_56EC(3, 0x7F, (s16) ((lbl_1_bss_14B60[arg0].col << 5) + 0x40));
                omVibrate(lbl_1_bss_15288->pl[arg0].plIdx, 0x20, 0xC, 0);
                lbl_1_bss_14B60[arg0].sub = 4;
            }
            if (100.0f + arr[lbl_1_bss_15288->pl[arg0].charNo] >= MODELS[0].pos.y) {
                if (lbl_1_bss_14B60[arg0].f54 == 0) {
                    CharFXPlayVolPan(lbl_1_bss_15288->pl[arg0].charNo, 0x202, 0x7F, (s16) ((lbl_1_bss_14B60[arg0].col << 5) + 0x40));
                    lbl_1_bss_14B60[arg0].f54 = 1;
                }
                lbl_1_bss_14B60[arg0].scale.y -= 0.2f;
                if (lbl_1_bss_14B60[arg0].scale.y <= 0.1f) {
                    lbl_1_bss_14B60[arg0].scale.x = 0.1f;
                    lbl_1_bss_14B60[arg0].scale.y = 0.1f;
                    lbl_1_bss_14B60[arg0].scale.z = 0.1f;
                }
                Hu3DModelScaleSetV(MODELS[mdl].modelId, &lbl_1_bss_14B60[arg0].scale);
            }
            if ((lbl_1_bss_14C40.f48 += 0.025f) >= 1.0f) {
                lbl_1_bss_14C40.f48 = 1.0f;
            }
            Hu3DModelTPLvlSet(MODELS[11].modelId, lbl_1_bss_14C40.f48);
            break;
        case 4:
            if (lbl_1_bss_14B60[arg0].timer++ >= 0x3C) {
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_9920(s16 arg0)
{
    Vec sp14;
    Vec sp8;
    s16 pan;
    s32 ret;
    Vec *p8;

    ret = 0;
    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            if (lbl_1_bss_14B60[arg0].timer++ > 0x14) {
                lbl_1_bss_14B60[arg0].sub = 1;
            }
            break;
        case 1:
            sp14 = MODELS[arg0 + 0x1B].pos;
            sp14.y = 700.0f;
            sp8 = sp14;
            p8 =&sp8;
            fn_1_3E2C(lbl_1_bss_15288, 4, p8, 5);
            switch (lbl_1_bss_14B60[arg0].col) {
                case -1:
                    pan = 0x28;
                    break;
                case 0:
                    pan = 0x40;
                    break;
                case 1:
                    pan = 0x58;
                    break;
            }
            if (lbl_1_bss_14C40.order[lbl_1_bss_14B60[arg0 ^ 1].col + 1] != 2) {
                fn_1_56EC(4, 0x7F, pan);
            }
            lbl_1_bss_14B60[arg0].timer = 0;
            lbl_1_bss_14B60[arg0].sub = 2;
            break;
        case 2:
            if (lbl_1_bss_14B60[arg0].timer++ > 0x78) {
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_9B7C(s16 arg0)
{
    Vec sp14;
    Vec sp8;
    s16 pan;
    s16 i;
    s32 ret;
    Vec *p8;

    ret = 0;
    switch (lbl_1_bss_14B60[arg0].sub) {
        case 0:
            if (lbl_1_bss_14B60[arg0].timer++ > 0x14) {
                lbl_1_bss_14B60[arg0].sub = 1;
            }
            break;
        case 1:
            sp14 = MODELS[arg0 + 0x1B].pos;
            sp14.y = 700.0f;
            MODELS[8].pos.x = sp14.x - 50.0f;
            MODELS[8].pos.y = 700.0f;
            MODELS[8].pos.z = sp14.z;
            MODELS[9].pos.x = sp14.x;
            MODELS[9].pos.y = 700.0f;
            MODELS[9].pos.z = sp14.z;
            MODELS[10].pos.x = 50.0f + sp14.x;
            MODELS[10].pos.y = 700.0f;
            MODELS[10].pos.z = sp14.z;
            sp8 = sp14;
            p8 = &sp8;
            fn_1_2E18(lbl_1_bss_15288, 4, p8);
            switch (lbl_1_bss_14B60[arg0].col) {
                case -1:
                    pan = 0x28;
                    break;
                case 0:
                    pan = 0x40;
                    break;
                case 1:
                    pan = 0x58;
                    break;
            }
            fn_1_56EC(5, 0x7F, pan);
            lbl_1_bss_14B60[arg0].timer = 0;
            lbl_1_bss_14B60[arg0].sub = 2;
            break;
        case 2:
            if ((lbl_1_bss_14AB8.active & lbl_1_bss_14C40.f30) != 0) {
                for (i = 0; i < 3; i++) {
                    if ((lbl_1_bss_14C40.fl34[i] += 0.01f) >= 1.0f) {
                        lbl_1_bss_14C40.fl34[i] = 1.0f;
                    }
                    Hu3DModelTPLvlSet(MODELS[i + 8].modelId, lbl_1_bss_14C40.fl34[i]);
                }
            }
            if (lbl_1_bss_14B60[arg0].timer++ > 0x78) {
                ret = 1;
            }
            break;
    }
    return ret;
}

void fn_1_9F78(void)
{
    s16 r0;
    s16 r1;

    r0 = lbl_1_bss_14C40.order[lbl_1_bss_14B60[0].col + 1];
    r1 = lbl_1_bss_14C40.order[lbl_1_bss_14B60[1].col + 1];
    if (r0 > r1) {
        lbl_1_bss_14C40.f42 = 0;
        lbl_1_bss_14C40.f44 = 1;
    } else if (r0 < r1) {
        lbl_1_bss_14C40.f42 = 1;
        lbl_1_bss_14C40.f44 = 0;
    }
    r0 = lbl_1_bss_14B60[0].col + lbl_1_bss_14B60[1].col;
    switch (r0) {
        case -1:
            lbl_1_bss_14C40.f28 = 1;
            return;
        case 0:
            lbl_1_bss_14C40.f28 = 0;
            return;
        case 1:
            lbl_1_bss_14C40.f28 = -1;
            break;
    }
}

s16 fn_1_A0BC(s16 arg0, s8 arg1)
{
    s16 ret = 0;
    s8 mdl = arg1 + 2;
    s8 tp = arg1 + 0xD;
    f32 arr[5][3] = {
        { 60.0f, 1000.0f, 125.0f },
        { 30.0f, 125.0f, 800.0f },
        { 30.0f, 125.0f, 800.0f },
        { 18.0f, 125.0f, 100.0f },
        { 18.0f, 100.0f, 125.0f },
    };
    f32 var_f31;

    if ((s16) fn_1_17BC(&MODELS[mdl].pos.y, arr[arg0][0], arr[arg0][1], arr[arg0][2]) == 0) {
        ret = 1;
    }
    var_f31 = (800.0f - MODELS[mdl].pos.y) / 675.0f;
    if (var_f31 <= 0.0f) {
        var_f31 = 0.0f;
    }
    if (var_f31 >= 1.0f) {
        var_f31 = 1.0f;
    }
    lbl_1_bss_14C40.fl4C[arg1 + 1] = var_f31;
    Hu3DModelTPLvlSet(MODELS[tp].modelId, lbl_1_bss_14C40.fl4C[arg1 + 1]);
    return ret;
}

s16 fn_1_A2E4(s16 arg0, f32 farg0)
{
    s16 ret;
    M546Anim *anim;

    ret = 0;
    anim = &lbl_1_bss_15288->anim[arg0];
    lbl_1_bss_14B60[arg0].animTimer += 1.0f;
    switch (lbl_1_bss_14B60[arg0].animState) {
        case 0:
            anim->attrReset = 0x40000001;
            anim->shiftState = 1;
            anim->shiftMot = 2;
            anim->shiftSpeed = 0.0f;
            anim->shiftLen = 8.0f;
            anim->shiftAttr = 0x40000001;
            lbl_1_bss_14B60[arg0].animTimer = 0.0f;
            lbl_1_bss_14B60[arg0].animState = 1;
            break;
        case 1:
            if (10.0f + lbl_1_bss_14B60[arg0].animTimer >= farg0) {
                anim->shiftState = 1;
                anim->shiftMot = 0;
                anim->shiftSpeed = 0.0f;
                anim->shiftLen = 10.0f;
                anim->shiftAttr = 0x40000001;
                lbl_1_bss_14B60[arg0].animState = 2;
            }
            break;
        case 2:
            if (lbl_1_bss_14B60[arg0].animTimer >= farg0) {
                lbl_1_bss_14B60[arg0].animState = 0;
                ret = 1;
            }
            break;
    }
    return ret;
}

s32 fn_1_A4EC(void)
{
    s32 var_r31;
    s8 mdl1;
    s32 ok1;
    s8 mdl2;
    s32 ok2;
    s8 mdl3;
    s32 ok3;
    s32 ret;
    s32 c1;
    s8 tp1;
    s32 c2;
    s8 tp2;
    s32 c3;
    s8 tp3;
    f32 var_f29;
    f32 var_f30;
    f32 var_f31;

    ret = 0;
    var_r31 = 0;
    switch (lbl_1_bss_14C40.f00) {
        case 0:
            fn_1_554C();
            lbl_1_bss_14C40.f00 = 1;
        case 1:
            lbl_1_bss_48->rot.x = -2.0f;
            lbl_1_bss_48->zoom = 1800.0f;
            if (lbl_1_bss_15288->cnt == 0x3C) {
                fn_1_C2A4();
            }
            if (lbl_1_bss_15288->cnt++ > 0xC8) {
                lbl_1_bss_48->rot.x = -2.0f;
                lbl_1_bss_48->zoom = 1800.0f;
                lbl_1_bss_15288->cnt = 0;
                lbl_1_bss_14C40.f00 = 2;
            }
            break;
        case 2:
            var_r31 += fn_1_17BC(&lbl_1_bss_48->rot.x, 60.0f, -2.0f, -6.0f);
            var_r31 += fn_1_17BC(&lbl_1_bss_48->zoom, 60.0f, 1800.0f, 830.0f);
            if ((s16) var_r31 == 0) {
                lbl_1_bss_14C40.f00 = 3;
            }
            break;
        case 3:
            var_r31 = 1;
            ok1 = 0;
            mdl1 = 2;
            tp1 = 0xD;
            {
                f32 arr[15] = { 60.0f, 1000.0f, 125.0f, 30.0f, 125.0f, 800.0f, 30.0f, 125.0f, 800.0f, 18.0f, 125.0f, 100.0f, 18.0f, 100.0f, 125.0f };

                if ((s16) fn_1_17BC(&MODELS[mdl1].pos.y, arr[0], arr[1], arr[2]) == 0) {
                    ok1 = 1;
                }
            }
            var_f31 = (800.0f - MODELS[mdl1].pos.y) / 675.0f;
            if (var_f31 <= 0.0f) {
                var_f31 = 0.0f;
            }
            if (var_f31 >= 1.0f) {
                var_f31 = 1.0f;
            }
            lbl_1_bss_14C40.fl4C[1] = var_f31;
            Hu3DModelTPLvlSet(MODELS[tp1].modelId, lbl_1_bss_14C40.fl4C[1]);
            c1 = ok1;
            var_r31 = (s16) (var_r31 * c1);
            if (lbl_1_bss_14C40.f20++ == 0x1E) {
                fn_1_5674(0);
            }
            if (lbl_1_bss_15288->cnt++ > 0x14) {
                ok2 = 0;
                mdl2 = 1;
                tp2 = 0xC;
                {
                    f32 arr[15] = { 60.0f, 1000.0f, 125.0f, 30.0f, 125.0f, 800.0f, 30.0f, 125.0f, 800.0f, 18.0f, 125.0f, 100.0f, 18.0f, 100.0f, 125.0f };

                    if ((s16) fn_1_17BC(&MODELS[mdl2].pos.y, arr[0], arr[1], arr[2]) == 0) {
                        ok2 = 1;
                    }
                }
                var_f30 = (800.0f - MODELS[mdl2].pos.y) / 675.0f;
                if (var_f30 <= 0.0f) {
                    var_f30 = 0.0f;
                }
                if (var_f30 >= 1.0f) {
                    var_f30 = 1.0f;
                }
                lbl_1_bss_14C40.fl4C[0] = var_f30;
                Hu3DModelTPLvlSet(MODELS[tp2].modelId, lbl_1_bss_14C40.fl4C[0]);
                c2 = ok2;
            var_r31 = (s16) (var_r31 * c2);
                ok3 = 0;
                mdl3 = 3;
                tp3 = 0xE;
                {
                    f32 arr[15] = { 60.0f, 1000.0f, 125.0f, 30.0f, 125.0f, 800.0f, 30.0f, 125.0f, 800.0f, 18.0f, 125.0f, 100.0f, 18.0f, 100.0f, 125.0f };

                    if ((s16) fn_1_17BC(&MODELS[mdl3].pos.y, arr[0], arr[1], arr[2]) == 0) {
                        ok3 = 1;
                    }
                }
                var_f29 = (800.0f - MODELS[mdl3].pos.y) / 675.0f;
                if (var_f29 <= 0.0f) {
                    var_f29 = 0.0f;
                }
                if (var_f29 >= 1.0f) {
                    var_f29 = 1.0f;
                }
                lbl_1_bss_14C40.fl4C[2] = var_f29;
                Hu3DModelTPLvlSet(MODELS[tp3].modelId, lbl_1_bss_14C40.fl4C[2]);
                c3 = ok3;
            var_r31 = (s16) (var_r31 * c3);
            }
            if ((s16) var_r31 != 0) {
                lbl_1_bss_14C40.f00 = 4;
            }
            break;
        case 4:
            lbl_1_bss_15288->cnt = 0;
            break;
    }
    return ret;
}

s32 fn_1_AC58(void)
{
    s32 sum;
    s32 ret;
    s8 idx;

    ret = 0;
    sum = 0;
    idx = lbl_1_bss_14C40.f42 + 0x1B;
    switch (lbl_1_bss_14C40.f00) {
        case 0:
            if (lbl_1_bss_15288->cnt++ > 0x78) {
                lbl_1_bss_15288->cnt = 0;
                lbl_1_bss_14C40.f00 = 1;
            }
            break;
        case 1:
            sum += fn_1_17BC(&lbl_1_bss_48->target.x, 30.0f, lbl_1_data_450[lbl_1_bss_15288->pl[lbl_1_bss_14C40.f42].charNo][0], MODELS[idx].pos.x);
            sum += fn_1_17BC(&lbl_1_bss_48->zoom, 30.0f, 830.0f, 500.0f);
            if ((s16) sum == 0) {
                lbl_1_bss_14C40.f00 = 2;
            }
            break;
        case 2:
            lbl_1_bss_14C40.f68++;
            ret = 1;
            break;
    }
    return ret;
}

void fn_1_AE14(s16 arg0)
{
    s16 rnd;

    switch (lbl_1_bss_14B60[arg0].aiState) {
        case 0:
            lbl_1_bss_14B60[arg0].timer = frandmod(0x3C) + 0x1E;
            lbl_1_bss_14B60[arg0].aiState = 1;
            return;
        case 1:
            if (lbl_1_bss_14B60[arg0].timer-- <= 0) {
                lbl_1_bss_14B60[arg0].aiState = 2;
                return;
            }
            break;
        case 2:
            if (lbl_1_bss_15288->pl[arg0].dif != 0) {
                rnd = frandmod(0x64);
                if (rnd <= lbl_1_bss_14B60[arg0].f6A &&lbl_1_bss_14B60[arg0].f68 > 0) {
                    if (arg0 == 0) {
                        if (lbl_1_bss_14B60[arg0].col == 0) {
                            if (frandmod(2) != 0) {
                                lbl_1_bss_15288->pl[arg0].stkX = 1;
                            } else {
                                lbl_1_bss_15288->pl[arg0].stkX = -1;
                            }
                        } else {
                            lbl_1_bss_15288->pl[arg0].stkX = lbl_1_bss_14B60[arg0].col * -1;
                        }
                    } else {
                        switch (lbl_1_bss_14B60[arg0].col) {
                            case -1:
                                lbl_1_bss_15288->pl[arg0].stkX = 1;
                                break;
                            case 0:
                                lbl_1_bss_15288->pl[arg0].stkX = lbl_1_bss_14B60[0].col * -1;
                                break;
                            case 1:
                                lbl_1_bss_15288->pl[arg0].stkX = -1;
                                break;
                        }
                    }
                    lbl_1_bss_14B60[arg0].f68 -= 1;
                    lbl_1_bss_14B60[arg0].aiState = 0;
                    return;
                }
                lbl_1_bss_15288->pl[arg0].btnDown = 0x100;
            }
            break;
    }
}
